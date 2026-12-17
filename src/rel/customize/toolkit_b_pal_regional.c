/* PAL (GFZP01) regional fragments of rel/customize/toolkit_b.c: the USA blocks with the values the PAL retail object carries (data layout offsets,
   source line numbers of assert calls, symbol names of PAL's own data). USA does not build this file. */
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

struct fn_3_20748_Arg0 { u32 unk_0, unk_4, unk_8; };

/* a customize entry (Car): its pointer slots before 0x390 widen on LP64 */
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
/* PAL's own offsets of the same literals (PAL's pool has extra words in front of them) */
#define TOOLKIT_B_POOL768_unk_234 lbl_3_rodata_994
#define TOOLKIT_B_POOL768_unk_434 lbl_3_rodata_B80
#define TOOLKIT_B_POOL768_unk_694 lbl_3_rodata_DE0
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

/* fzgx:begin fn_3_2C164 noprologue */
#include "types.h"
#include "font.h"
#include "rel/customize/globals.h"
#include "rel/customize/toolkit.h"

struct fn_3_2C164_Pool768 {
    u8 pad_0[0x234];
    f32 unk_234;
    u8 pad_238[0x1FC];
    f32 unk_434;
    u8 pad_438[0x25C];
    f32 unk_694;
};

#ifndef TOOLKIT_B_POOL768_DEFINED
#ifdef __MWERKS__
#define TOOLKIT_B_POOL768(p, m) (p)->m
#else
/* the data unit defines the literals as separate objects: a view of PAL's pool would read past lbl_3_rodata_768 */
extern const f32 lbl_3_rodata_994;
extern const f32 lbl_3_rodata_B80;
extern const f32 lbl_3_rodata_DE0;
#define TOOLKIT_B_POOL768(p, m) TOOLKIT_B_POOL768_##m
#define TOOLKIT_B_POOL768_unk_234 lbl_3_rodata_994
#define TOOLKIT_B_POOL768_unk_434 lbl_3_rodata_B80
#define TOOLKIT_B_POOL768_unk_694 lbl_3_rodata_DE0
#endif
#endif

/* fn_3_2C73C_Pool as the prologue defines it (guarded: the whole-file compile keeps one copy) */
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
#ifndef __MWERKS__
extern void fn_3_2B778(s32 x, s32 y, s16 z, s16 idx, s32 selected);
#endif

void fn_3_2C164(void) {
    /* Caller-side prototype: retail extends x as s16 and passes idx unextended, the reverse of the
       definition fn_3_2B778(s32 x, s32 y, s16 z, s16 idx, s32 selected); it is scoped to this function
       so the definition's prototype stays for the rest of the file. */
#ifdef __MWERKS__
    extern u32 fn_3_2B778(s16, u32, u32, u32, u32);
#endif
    f32 fzgx_live;
    Obj_3_bss_F0 *p_lbl_3_bss_F0;
    struct fn_3_2C164_Pool768 *p_lbl_3_rodata_768;
    s32 v0;
    s32 v1;
    f32 v2;
    f32 v3;
    FontDrawPacket loc_8;
    /* frame */
{
    s32 fzgx_loop_v0_1245;
    fzgx_loop_v0_1245 = 0;
    v1 = 128;
    p_lbl_3_rodata_768 = (struct fn_3_2C164_Pool768 *)&lbl_3_rodata_768;
    p_lbl_3_bss_F0 = &lbl_3_bss_F0;
    while ((s16)fzgx_loop_v0_1245 < 3) {
    fn_3_2B778(v1, 236, 10, fzgx_loop_v0_1245, ((u32)__cntlzw(((s16)fzgx_loop_v0_1245 - p_lbl_3_bss_F0->unk_4)) >> 5));
    v1 += 192;
    fzgx_loop_v0_1245++;
    }
    v0 = fzgx_loop_v0_1245;
}
    fn_1_133DBC(1);
    fn_1_134AD4();
    fn_1_13ABA8(0x24000000);
    loc_8 = *(FontDrawPacket *)&lbl_1_rodata_26F8;
    v2 = TOOLKIT_B_POOL768(p_lbl_3_rodata_768, unk_694);
    fzgx_live = TOOLKIT_B_POOL768(p_lbl_3_rodata_768, unk_434);
    v3 = fzgx_live;
    loc_8.image = (0x10000 - 31485);
    loc_8.x = v2;
    loc_8.y = v3;
    loc_8.z = TOOLKIT_B_POOL768(p_lbl_3_rodata_768, unk_234);
    loc_8.flags = 10;
    fn_1_4F734((FontDrawPacket *)&loc_8);
    fn_1_138120((void *)(&lbl_3_data_4648.unk_0)[294 + lbl_3_bss_F0.unk_A]);
}
/* fzgx:end fn_3_2C164 */

/* fzgx:begin fn_3_1EC2C */
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_3_1EC2C_fzgx_pool_prime1(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.699999988079071f;
}
static const u32 fn_3_1EC2C_fzgx_pool_table2[6] = {0xFFFFFF00, 0xFFFF0000, 0xFF000000, 0x0000FF00, 0xFFF200FF, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_1EC2C_fzgx_pool_keep2(void) { const u32 *volatile cp; cp = fn_3_1EC2C_fzgx_pool_table2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_1EC2C_fzgx_pool_prime3(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.4583333432674408f;
    s = 284.0f;
    s = 329.0f;
    s = 100.0f;
    s = 0.9166666865348816f;
    s = 360.0f;
    s = 0.5416666865348816f;
    s = 446.0f;
    s = 332.0f;
    s = 345.0f;
    s = 358.0f;
    s = 0.40625f;
    s = 390.0f;
    s = 331.0f;
}
static const u32 fn_3_1EC2C_fzgx_pool_prime3_pal_ins1[1] = {0x42580000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_1EC2C_fzgx_pool_prime3_pal_ins1_keep(void) { const u32 *volatile cp; cp = fn_3_1EC2C_fzgx_pool_prime3_pal_ins1; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_1EC2C_fzgx_pool_prime3_pal_part2(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 359.0f;
    s = 320.0f;
    s = 362.0f;
    s = 200.0f;
    s = 323.0f;
    s = 381.0f;
    s = 13.0f;
}
static const u32 fn_3_1EC2C_fzgx_pool_prime3_pal_ins2[1] = {0x42EC0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_1EC2C_fzgx_pool_prime3_pal_ins2_keep(void) { const u32 *volatile cp; cp = fn_3_1EC2C_fzgx_pool_prime3_pal_ins2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_1EC2C_fzgx_pool_prime3_pal_part3(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.007843137718737125f;
    s = 6.0f;
    s = 7.0f;
    s = 0.14901961386203766f;
    s = 0.12941177189350128f;
    s = 132.0f;
    s = 150.0f;
    s = 0.800000011920929f;
    s = 0.30000001192092896f;
}
static const u32 fn_3_1EC2C_fzgx_pool_table4[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_1EC2C_fzgx_pool_keep4(void) { const u32 *volatile cp; cp = fn_3_1EC2C_fzgx_pool_table4; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_1EC2C_fzgx_pool_prime5(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 4503601774854144.0;
}
static const u32 fn_3_1EC2C_fzgx_pool_table6[43] = {0x00004A00, 0x00005400, 0x00003800, 0x00003E00, 0x00003700, 0x00005500, 0x00003000, 0x00003500, 0x00003A00, 0x00004000, 0x00004400, 0x00005000, 0x00003300, 0x00002E00, 0x00003100, 0x00004F00, 0x00003900, 0x00003D00, 0x00004C00, 0x00003F00, 0x00004800, 0x00005200, 0x00004500, 0x00005300, 0x00003C00, 0x00005600, 0x00004300, 0x00004200, 0x00003200, 0x00002F00, 0x00003400, 0x00003600, 0x00004D00, 0x00004600, 0x00004100, 0x00005100, 0x00004E00, 0x00004700, 0x00003B00, 0x00004B00, 0x00004900, 0xFFF200FF, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_1EC2C_fzgx_pool_keep6(void) { const u32 *volatile cp; cp = fn_3_1EC2C_fzgx_pool_table6; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_1EC2C_fzgx_pool_prime7(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 380.0f;
    s = 334.0f;
}
static const u32 fn_3_1EC2C_fzgx_pool_table8[6] = {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_1EC2C_fzgx_pool_keep8(void) { const u32 *volatile cp; cp = fn_3_1EC2C_fzgx_pool_table8; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_1EC2C_fzgx_pool_prime9(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 480.0f;
    s = 640.0f;
    s = 62.0f;
    s = 1.3411765098571777f;
    s = 8.0f;
    s = 0.125f;
    s = 1.0f;
    s = 0.5f;
    s = 215.0f;
    s = 3.0f;
    s = 180.0f;
    s = 90.0f;
    s = 240.0f;
    s = 44.0f;
    s = 89.9000015258789f;
    s = 40.0f;
    s = 16384.0f;
    s = 65536.0f;
    s = 60.0f;
    s = 80.0f;
    s = 460.0f;
    s = 0.6666666865348816f;
    s = 0.6078431606292725f;
    s = -3.0f;
    s = 0.0f;
    s = 0.6196078658103943f;
    s = 0.5058823823928833f;
    s = 216.0f;
    s = 0.20000000298023224f;
    s = 140.0f;
    s = 250.0f;
    s = 400.0f;
    s = 550.0f;
    s = 0.46666666865348816f;
}
static const u32 fn_3_1EC2C_fzgx_pool_prime9_pal_ins3[1] = {0x43050000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_1EC2C_fzgx_pool_prime9_pal_ins3_keep(void) { const u32 *volatile cp; cp = fn_3_1EC2C_fzgx_pool_prime9_pal_ins3; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_1EC2C_fzgx_pool_prime9_pal_part2(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 4503599627370496.0;
}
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


static inline void set_eye(void) {
    fn_3_1EC2C_Vec3 at = {0.0f, 10.0f, -5.0f};
    fn_80008BA8(&(*(BssA2468 *)&lbl_3_bss_A2468).unk_4, &at, 12);
}

static inline void set_target(void) {
    fn_3_1EC2C_Vec3 up = {0.0f, 0.0f, 0.0f};
    fn_80008BA8(&(*(BssA2468 *)&lbl_3_bss_A2468).unk_10, &up, 12);
}

s32 fn_3_1EC2C(void) {
    Light1E5C0 *src;
    Entry7E6F0 *entry;
    Light1E5C0 light;
    f32 k;
    f32 a;
    f32 b;

    entry = &(*(Entry7E6F0 (*)[])&lbl_3_bss_7E6F0)[(*(Bss20 *)&lbl_3_bss_20).unk_C2];
    fn_80008BEC(&(*(BssA2468 *)&lbl_3_bss_A2468).unk_4, 0, 12);
    fn_80008BEC(&(*(BssA2468 *)&lbl_3_bss_A2468).unk_10, 0, 12);
    set_eye();
    set_target();
    fn_8006F038((Vec3 *)&(*(BssA2468 *)&lbl_3_bss_A2468).unk_4, (Vec3 *)&(*(BssA2468 *)&lbl_3_bss_A2468).unk_10, 0);
    lbl_8006DCDC();

    src = &(*(Light1E5C0 *)&lbl_1_data_1E5C0);
    k = 0.7f;
    a = src->unk_C * k;
    b = src->unk_10 * k;
    light = *src;
    light.unk_C = a - b;
    light.unk_10 = a + b;
    light.unk_14 = src->unk_14;
    fn_1_F7870(&light);

    lbl_8006DCA4();
    lbl_8006E0B4(0.0f, -0.5f, 0.0f);
    mathutil_mtxA_rotate_x(0x2000);
    mathutil_mtxA_rotate_y(182.04444885253906f * (360 - lbl_801A66A0 % 360));
    fn_3_1F81C();
    lbl_8006DCA4();
    mathutil_mtxA_rotate_x(0x2000);
    mathutil_mtxA_rotate_y(182.04444885253906f * (lbl_801A66A0 % 360));
    fn_1_55FF0(lbl_3_bss_18 / 10.0f);

    {
    void *out1 = 0;
    void *out0 = 0;
    fn_3_1EC2C_Vec3 color = {0.0f, 0.0f, 0.0f};
    s16 kind = entry->unk_2;
    switch (kind) {
    case 0:
        fn_1_14DE80(&(*(u8 (*)[])&lbl_3_bss_6DE20)[fn_1_14F118(entry->unk_0, kind) * sizeof(StaticDispSet)], &out1, &out0,
                    lbl_3_bss_20848, 1.0f);
        break;
    case 1:
        fn_1_14E054(&(*(u8 (*)[])&lbl_3_bss_6DE20)[fn_1_14F118(entry->unk_0, kind) * sizeof(StaticDispSet)], &color,
                    lbl_3_bss_20848, 1.0f);
        break;
    case 2:
        fn_1_14E198(&(*(u8 (*)[])&lbl_3_bss_6DE20)[fn_1_14F118(entry->unk_0, kind) * sizeof(StaticDispSet)], &color,
                    lbl_3_bss_20848, 1.0f);
        break;
    }
    }
    return 0;
}
/* fzgx:end fn_3_1EC2C */

/* fzgx:begin fn_3_1FF7C */
/* Primer: reproduces the TU literal pool (lbl_3_rodata_768) up to 0x270, where this
   function's own aggregate initializers start. */
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_3_1FF7C_fzgx_pool_prime1(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.699999988079071f;
}
static const u32 fn_3_1FF7C_fzgx_pool_table2[6] = {0xFFFFFF00, 0xFFFF0000, 0xFF000000, 0x0000FF00, 0xFFF200FF, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_1FF7C_fzgx_pool_keep2(void) { const u32 *volatile cp; cp = fn_3_1FF7C_fzgx_pool_table2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_1FF7C_fzgx_pool_prime3(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.4583333432674408f;
    s = 284.0f;
    s = 329.0f;
    s = 100.0f;
    s = 0.9166666865348816f;
    s = 360.0f;
    s = 0.5416666865348816f;
    s = 446.0f;
    s = 332.0f;
    s = 345.0f;
    s = 358.0f;
    s = 0.40625f;
    s = 390.0f;
    s = 331.0f;
}
static const u32 fn_3_1FF7C_fzgx_pool_prime3_pal_ins1[1] = {0x42580000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_1FF7C_fzgx_pool_prime3_pal_ins1_keep(void) { const u32 *volatile cp; cp = fn_3_1FF7C_fzgx_pool_prime3_pal_ins1; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_1FF7C_fzgx_pool_prime3_pal_part2(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 359.0f;
    s = 320.0f;
    s = 362.0f;
    s = 200.0f;
    s = 323.0f;
    s = 381.0f;
    s = 13.0f;
}
static const u32 fn_3_1FF7C_fzgx_pool_prime3_pal_ins2[1] = {0x42EC0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_1FF7C_fzgx_pool_prime3_pal_ins2_keep(void) { const u32 *volatile cp; cp = fn_3_1FF7C_fzgx_pool_prime3_pal_ins2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_1FF7C_fzgx_pool_prime3_pal_part3(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.007843137718737125f;
    s = 6.0f;
    s = 7.0f;
    s = 0.14901961386203766f;
    s = 0.12941177189350128f;
    s = 132.0f;
    s = 150.0f;
    s = 0.800000011920929f;
    s = 0.30000001192092896f;
}
static const u32 fn_3_1FF7C_fzgx_pool_table4[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_1FF7C_fzgx_pool_keep4(void) { const u32 *volatile cp; cp = fn_3_1FF7C_fzgx_pool_table4; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_1FF7C_fzgx_pool_prime5(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 4503601774854144.0;
}
static const u32 fn_3_1FF7C_fzgx_pool_table6[43] = {0x00004A00, 0x00005400, 0x00003800, 0x00003E00, 0x00003700, 0x00005500, 0x00003000, 0x00003500, 0x00003A00, 0x00004000, 0x00004400, 0x00005000, 0x00003300, 0x00002E00, 0x00003100, 0x00004F00, 0x00003900, 0x00003D00, 0x00004C00, 0x00003F00, 0x00004800, 0x00005200, 0x00004500, 0x00005300, 0x00003C00, 0x00005600, 0x00004300, 0x00004200, 0x00003200, 0x00002F00, 0x00003400, 0x00003600, 0x00004D00, 0x00004600, 0x00004100, 0x00005100, 0x00004E00, 0x00004700, 0x00003B00, 0x00004B00, 0x00004900, 0xFFF200FF, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_1FF7C_fzgx_pool_keep6(void) { const u32 *volatile cp; cp = fn_3_1FF7C_fzgx_pool_table6; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_1FF7C_fzgx_pool_prime7(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 380.0f;
    s = 334.0f;
}
static const u32 fn_3_1FF7C_fzgx_pool_table8[6] = {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_1FF7C_fzgx_pool_keep8(void) { const u32 *volatile cp; cp = fn_3_1FF7C_fzgx_pool_table8; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_1FF7C_fzgx_pool_prime9(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 480.0f;
    s = 640.0f;
    s = 62.0f;
    s = 1.3411765098571777f;
    s = 8.0f;
    s = 0.125f;
    s = 1.0f;
    s = 0.5f;
    s = 215.0f;
    s = 3.0f;
    s = 180.0f;
    s = 90.0f;
    s = 240.0f;
    s = 44.0f;
    s = 89.9000015258789f;
    s = 40.0f;
    s = 16384.0f;
    s = 65536.0f;
    s = 60.0f;
    s = 80.0f;
    s = 460.0f;
    s = 0.6666666865348816f;
    s = 0.6078431606292725f;
    s = -3.0f;
    s = 0.0f;
    s = 0.6196078658103943f;
    s = 0.5058823823928833f;
    s = 216.0f;
    s = 0.20000000298023224f;
    s = 140.0f;
    s = 250.0f;
    s = 400.0f;
    s = 550.0f;
    s = 0.46666666865348816f;
}
static const u32 fn_3_1FF7C_fzgx_pool_prime9_pal_ins3[1] = {0x43050000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_1FF7C_fzgx_pool_prime9_pal_ins3_keep(void) { const u32 *volatile cp; cp = fn_3_1FF7C_fzgx_pool_prime9_pal_ins3; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_1FF7C_fzgx_pool_prime9_pal_part2(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 4503599627370496.0;
}
static const u32 fn_3_1FF7C_fzgx_pool_table10[9] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_1FF7C_fzgx_pool_keep10(void) { const u32 *volatile cp; cp = fn_3_1FF7C_fzgx_pool_table10; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_1FF7C_fzgx_pool_prime11(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = -0.5f;
    s = 182.04444885253906f;
    s = 10.0f;
}
static const u32 fn_3_1FF7C_fzgx_pool_table12[6] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_1FF7C_fzgx_pool_keep12(void) { const u32 *volatile cp; cp = fn_3_1FF7C_fzgx_pool_table12; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_1FF7C_fzgx_pool_prime13(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 3.75f;
    s = 3.5f;
    s = 0.05000000074505806f;
}
static const u32 fn_3_1FF7C_fzgx_pool_table14[6] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_1FF7C_fzgx_pool_keep14(void) { const u32 *volatile cp; cp = fn_3_1FF7C_fzgx_pool_table14; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_1FF7C_fzgx_pool_prime15(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.25f;
}
#pragma section code_type ".text"

struct fn_3_1FF7C_Bss38460 {
    uptr pad_0[3];
    u8 *unk_C;
};

s32 fn_3_1FF7C(void) {
    Obj_3_bss_F0 *state = &lbl_3_bss_F0;
    Fn3_1FF7C_Camera cam;
    Fn3_1FF7C_Camera *src;
    f32 k;
    f32 x;
    f32 y;
    Fn3_1FF7C_Entry *entries;
    Fn3_1FF7C_Model *model;
    s16 i;
    s16 idx;

    idx = state->unk_8;

    fn_80008BEC(&lbl_3_bss_A2468.pad_0[4], 0, 12);
    fn_80008BEC(&lbl_3_bss_A2468.pad_0[0x10], 0, 12);
    {
        Vec3 a = {0.0f, 10.0f, -5.0f};
        fn_80008BA8(&lbl_3_bss_A2468.pad_0[4], &a, 12);
    }
    {
        Vec3 b = {0.0f, 0.0f, 0.0f};
        fn_80008BA8(&lbl_3_bss_A2468.pad_0[0x10], &b, 12);
    }
    fn_8006F038((Vec3 *)&lbl_3_bss_A2468.pad_0[4], (Vec3 *)&lbl_3_bss_A2468.pad_0[0x10], 0);

    lbl_8006DCDC();
    src = (Fn3_1FF7C_Camera *)&lbl_1_data_1E5C0;
    k = 0.7f;
    x = src->pos.x * k;
    y = src->pos.y * k;
    cam = *src;
    cam.pos.x = x - y;
    cam.pos.y = x + y;
    cam.pos.z = src->pos.z;
    fn_1_F7870(&cam);

    lbl_8006DCA4();
    lbl_8006E0B4(0.0f, -0.5f, 0.0f);
    mathutil_mtxA_rotate_x(0x2000);
    mathutil_mtxA_rotate_y(182.04444885253906f * (360 - lbl_801A66A0 % 360));

    model = (Fn3_1FF7C_Model *)FZGX_MMU_ADDR(*(u32 *)(*(u8 **)((*(struct fn_3_1FF7C_Bss38460 *)&lbl_1_bss_38460).unk_C + 8)));
    entries = model->entries;
    for (i = 0; i < FZGX_BE16_FIELD(model->count); i++, entries++) {
        if (FZGX_BE32_FIELD(entries->flags) & 0x20000) {
            fn_1_56018(1);
            lbl_8006D784(&(*(Fn3_1FF7C_Mtx **)&lbl_801A6D00)->pos);
            (*(Fn3_1FF7C_Mtx **)&lbl_801A6D00)->unk_6C = 1.0f -
                lbl_8006D188((s32)(182.04444885253906f * (lbl_801A66A0 % 180)) + 0x4000);
            fn_1_560F0(0, &(*(Fn3_1FF7C_Mtx **)&lbl_801A6D00)->pos);
        }
    }
    fn_80072558();
    fn_1_55210(model);

    lbl_8006DCA4();
    mathutil_mtxA_rotate_x(0x2000);
    mathutil_mtxA_rotate_y(182.04444885253906f * (lbl_801A66A0 % 360));
    lbl_8006DB74(&(*(Fn3_1FF7C_Mtx **)&lbl_801A6D00)->pos);
    fn_1_151BDC((u8 *)&lbl_3_bss_140 + idx * 0x81C0);
    fn_1_14E2DC(lbl_3_bss_21960 + idx * STATIC_DISP_SET_STRIDE, lbl_3_bss_20848, 1.0f);
    lbl_8006DBAC(&(*(Fn3_1FF7C_Mtx **)&lbl_801A6D00)->pos);
    fn_80072558();
    fn_1_FCFA4((u8 *)&lbl_3_bss_2C7C0 + state->unk_8 * MACHINE_SLOT_STRIDE);
    return 0;
}
/* fzgx:end fn_3_1FF7C */

/* fzgx:begin fn_3_20374 */
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_3_20374_fzgx_pool_prime1(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.699999988079071f;
}
static const unsigned long fn_3_20374_fzgx_pool_table2[6] = {0xFFFFFF00, 0xFFFF0000, 0xFF000000, 0x0000FF00, 0xFFF200FF, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_20374_fzgx_pool_keep2(void) { const unsigned long *volatile cp; cp = fn_3_20374_fzgx_pool_table2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_20374_fzgx_pool_prime3(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.4583333432674408f;
    s = 284.0f;
    s = 329.0f;
    s = 100.0f;
    s = 0.9166666865348816f;
    s = 360.0f;
    s = 0.5416666865348816f;
    s = 446.0f;
    s = 332.0f;
    s = 345.0f;
    s = 358.0f;
    s = 0.40625f;
    s = 390.0f;
    s = 331.0f;
}
static const u32 fn_3_20374_fzgx_pool_prime3_pal_ins1[1] = {0x42580000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_20374_fzgx_pool_prime3_pal_ins1_keep(void) { const u32 *volatile cp; cp = fn_3_20374_fzgx_pool_prime3_pal_ins1; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_20374_fzgx_pool_prime3_pal_part2(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 359.0f;
    s = 320.0f;
    s = 362.0f;
    s = 200.0f;
    s = 323.0f;
    s = 381.0f;
    s = 13.0f;
}
static const u32 fn_3_20374_fzgx_pool_prime3_pal_ins2[1] = {0x42EC0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_20374_fzgx_pool_prime3_pal_ins2_keep(void) { const u32 *volatile cp; cp = fn_3_20374_fzgx_pool_prime3_pal_ins2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_20374_fzgx_pool_prime3_pal_part3(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.007843137718737125f;
    s = 6.0f;
    s = 7.0f;
    s = 0.14901961386203766f;
    s = 0.12941177189350128f;
    s = 132.0f;
    s = 150.0f;
    s = 0.800000011920929f;
    s = 0.30000001192092896f;
    s = 0.0f;
    d = 4503601774854144.0;
}
static const unsigned long fn_3_20374_fzgx_pool_table4[43] = {0x00004A00, 0x00005400, 0x00003800, 0x00003E00, 0x00003700, 0x00005500, 0x00003000, 0x00003500, 0x00003A00, 0x00004000, 0x00004400, 0x00005000, 0x00003300, 0x00002E00, 0x00003100, 0x00004F00, 0x00003900, 0x00003D00, 0x00004C00, 0x00003F00, 0x00004800, 0x00005200, 0x00004500, 0x00005300, 0x00003C00, 0x00005600, 0x00004300, 0x00004200, 0x00003200, 0x00002F00, 0x00003400, 0x00003600, 0x00004D00, 0x00004600, 0x00004100, 0x00005100, 0x00004E00, 0x00004700, 0x00003B00, 0x00004B00, 0x00004900, 0xFFF200FF, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_20374_fzgx_pool_keep4(void) { const unsigned long *volatile cp; cp = fn_3_20374_fzgx_pool_table4; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_20374_fzgx_pool_prime5(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 380.0f;
    s = 334.0f;
}
static const unsigned long fn_3_20374_fzgx_pool_table6[6] = {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_20374_fzgx_pool_keep6(void) { const unsigned long *volatile cp; cp = fn_3_20374_fzgx_pool_table6; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_20374_fzgx_pool_prime7(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 480.0f;
    s = 640.0f;
    s = 62.0f;
    s = 1.3411765098571777f;
    s = 8.0f;
    s = 0.125f;
    s = 1.0f;
    s = 0.5f;
    s = 215.0f;
    s = 3.0f;
    s = 180.0f;
    s = 90.0f;
    s = 240.0f;
    s = 44.0f;
    s = 89.9000015258789f;
    s = 40.0f;
    s = 16384.0f;
    s = 65536.0f;
    s = 60.0f;
    s = 80.0f;
    s = 460.0f;
    s = 0.6666666865348816f;
    s = 0.6078431606292725f;
    s = -3.0f;
}
static const unsigned long fn_3_20374_fzgx_pool_table8[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_20374_fzgx_pool_keep8(void) { const unsigned long *volatile cp; cp = fn_3_20374_fzgx_pool_table8; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_20374_fzgx_pool_prime9(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.6196078658103943f;
    s = 0.5058823823928833f;
    s = 216.0f;
    s = 0.20000000298023224f;
    s = 140.0f;
    s = 250.0f;
    s = 400.0f;
    s = 550.0f;
    s = 0.46666666865348816f;
}
static const u32 fn_3_20374_fzgx_pool_prime9_pal_ins3[1] = {0x43050000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_20374_fzgx_pool_prime9_pal_ins3_keep(void) { const u32 *volatile cp; cp = fn_3_20374_fzgx_pool_prime9_pal_ins3; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_20374_fzgx_pool_prime9_pal_part2(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    d = 4503599627370496.0;
}
static const unsigned long fn_3_20374_fzgx_pool_table10[9] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_20374_fzgx_pool_keep10(void) { const unsigned long *volatile cp; cp = fn_3_20374_fzgx_pool_table10; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_20374_fzgx_pool_prime11(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = -0.5f;
    s = 182.04444885253906f;
    s = 10.0f;
}
static const unsigned long fn_3_20374_fzgx_pool_table12[6] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_20374_fzgx_pool_keep12(void) { const unsigned long *volatile cp; cp = fn_3_20374_fzgx_pool_table12; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_20374_fzgx_pool_prime13(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 3.75f;
    s = 3.5f;
    s = 0.05000000074505806f;
}
static const unsigned long fn_3_20374_fzgx_pool_table14[6] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_20374_fzgx_pool_keep14(void) { const unsigned long *volatile cp; cp = fn_3_20374_fzgx_pool_table14; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_20374_fzgx_pool_prime15(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.25f;
}
static const unsigned long fn_3_20374_fzgx_pool_table16[6] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_20374_fzgx_pool_keep16(void) { const unsigned long *volatile cp; cp = fn_3_20374_fzgx_pool_table16; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_20374_fzgx_pool_prime17(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 3.5176470279693604f;
    s = 8.79411792755127f;
    s = 10.55294132232666f;
    s = 315.0f;
    s = 2.0f;
    s = 1.2999999523162842f;
    s = 0.6000000238418579f;
    s = 0.6274510025978088f;
    s = 0.7529411911964417f;
    s = 3.5999999046325684f;
}
#pragma section code_type ".text"
typedef struct { s16 unk_0; u16 pad; u32 unk_4; } Entry;
s32 fn_3_20374(struct fn_3_20374_Arg0 *arg0) {
const struct fn_3_20374_lbl_3_rodata_768 *p_lbl_3_rodata_768;
struct fn_3_20374_lbl_1_data_1E5C0 *p_lbl_1_data_1E5C0;
Entry *v14,*v16;
s16 v13,v15,v17;
s32 v20;
u32 v19; uptr v28; u32 v25;
f32 v1,v2,v3,v18;

f32 loc_54[12];
struct fn_3_20374_lbl_1_data_1E5C0 loc_20;
struct fn_3_20374_Arg0 loc_14;
f32 loc_8[3];
loc_14=*arg0;
p_lbl_3_rodata_768=&(*((const struct fn_3_20374_lbl_3_rodata_768 *)&lbl_3_rodata_768));
fn_80008BEC(&lbl_3_bss_A2468.pad_0[4],0,12);
fn_80008BEC(&lbl_3_bss_A2468.pad_0[16],0,12);
lbl_3_bss_A2468.unk_14=*(f32*)&loc_14.unk_4;
fn_8006F038( (Vec3 *)((Sig_fn_8006F038_Vec3*)&lbl_3_bss_A2468.pad_0[4]), (Vec3 *)((Sig_fn_8006F038_Vec3*)&lbl_3_bss_A2468.pad_0[16]),0);
lbl_8006DCDC();
v1=0.7f;
p_lbl_1_data_1E5C0=(struct fn_3_20374_lbl_1_data_1E5C0 *)&lbl_1_data_1E5C0;
v2=(p_lbl_1_data_1E5C0->unk_C*v1);
v3=(p_lbl_1_data_1E5C0->unk_10*v1);
loc_20=*p_lbl_1_data_1E5C0;
loc_20.unk_C=v2-v3;
loc_20.unk_10=v2+v3;
loc_20.unk_14=p_lbl_1_data_1E5C0->unk_14;
fn_1_F7870(&loc_20);
for(v13=0;v13<7;v13++) {
f32 row;
f32 index=v13;
f32 spacing=3.5176470279693604f;
row=(index*spacing)-8.79411792755127f;
v14=(Entry*)((u8*)&lbl_3_bss_2C584+v13*56);
for(v15=0;v15<7;v15++) {
v16=&v14[v15];
v17=v16->unk_0;
v20=0;
if(v17==-1) continue;
v19=v16->unk_4;
if(v19&0x40000000) continue;
if(v19&0x80000000) continue;
if(v19&0x08000000) v20=1;
fn_80008BA8( (u32 *)(loc_8),&loc_14,12);
{
f32 step, column;
step=3.5176470279693604f;
v18=10.55294132232666f;
column=v15;
loc_8[0]+=(column*step)-v18;
loc_8[2]+=row;
}
lbl_8006D7DC(loc_8);
mathutil_mtxA_rotate_x((182.04444885253906f*(315.0f-(2.0f*loc_8[2]))));
if(lbl_3_data_C4==v17 && v20!=1) {
v25=lbl_801A66A0;
mathutil_mtxA_rotate_y((182.04444885253906f*(v25%360)));
lbl_8006E14C(1.2999999523162842f);
} else mathutil_mtxA_rotate_y(0x6000);
lbl_8006E14C(0.6000000238418579f);
lbl_8006DB74(loc_54);
lbl_8006DFE8(loc_54);
fn_80072558();
v28=lbl_3_bss_20854.unk_0+v17*CUSTOMIZE_ENTRY_SIZE;
if(v28==0) return 0;
if(v20==1) {
v18=0.6274510025978088f;
fn_1_5621C(v18,v18,v18,0.7529411911964417f);
}
v18=1.0f;
fn_1_870BC( (Car *)(v28),1, (sptr)(v28),0,4,v18);
v18=1.0f;
fn_1_5621C(v18,v18,v18,v18);
}
}
return 0;
}
/* fzgx:end fn_3_20374 */

/* fzgx:begin fn_3_20748 */
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_3_20748_fzgx_pool_prime1(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.699999988079071f;
}
static const unsigned long fn_3_20748_fzgx_pool_table2[6] = {0xFFFFFF00, 0xFFFF0000, 0xFF000000, 0x0000FF00, 0xFFF200FF, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_20748_fzgx_pool_keep2(void) { const unsigned long *volatile cp; cp = fn_3_20748_fzgx_pool_table2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_20748_fzgx_pool_prime3(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.4583333432674408f;
    s = 284.0f;
    s = 329.0f;
    s = 100.0f;
    s = 0.9166666865348816f;
    s = 360.0f;
    s = 0.5416666865348816f;
    s = 446.0f;
    s = 332.0f;
    s = 345.0f;
    s = 358.0f;
    s = 0.40625f;
    s = 390.0f;
    s = 331.0f;
}
static const u32 fn_3_20748_fzgx_pool_prime3_pal_ins1[1] = {0x42580000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_20748_fzgx_pool_prime3_pal_ins1_keep(void) { const u32 *volatile cp; cp = fn_3_20748_fzgx_pool_prime3_pal_ins1; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_20748_fzgx_pool_prime3_pal_part2(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 359.0f;
    s = 320.0f;
    s = 362.0f;
    s = 200.0f;
    s = 323.0f;
    s = 381.0f;
    s = 13.0f;
}
static const u32 fn_3_20748_fzgx_pool_prime3_pal_ins2[1] = {0x42EC0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_20748_fzgx_pool_prime3_pal_ins2_keep(void) { const u32 *volatile cp; cp = fn_3_20748_fzgx_pool_prime3_pal_ins2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_20748_fzgx_pool_prime3_pal_part3(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.007843137718737125f;
    s = 6.0f;
    s = 7.0f;
    s = 0.14901961386203766f;
    s = 0.12941177189350128f;
    s = 132.0f;
    s = 150.0f;
    s = 0.800000011920929f;
    s = 0.30000001192092896f;
    s = 0.0f;
    d = 4503601774854144.0;
}
static const unsigned long fn_3_20748_fzgx_pool_table4[43] = {0x00004A00, 0x00005400, 0x00003800, 0x00003E00, 0x00003700, 0x00005500, 0x00003000, 0x00003500, 0x00003A00, 0x00004000, 0x00004400, 0x00005000, 0x00003300, 0x00002E00, 0x00003100, 0x00004F00, 0x00003900, 0x00003D00, 0x00004C00, 0x00003F00, 0x00004800, 0x00005200, 0x00004500, 0x00005300, 0x00003C00, 0x00005600, 0x00004300, 0x00004200, 0x00003200, 0x00002F00, 0x00003400, 0x00003600, 0x00004D00, 0x00004600, 0x00004100, 0x00005100, 0x00004E00, 0x00004700, 0x00003B00, 0x00004B00, 0x00004900, 0xFFF200FF, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_20748_fzgx_pool_keep4(void) { const unsigned long *volatile cp; cp = fn_3_20748_fzgx_pool_table4; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_20748_fzgx_pool_prime5(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 380.0f;
    s = 334.0f;
}
static const unsigned long fn_3_20748_fzgx_pool_table6[6] = {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_20748_fzgx_pool_keep6(void) { const unsigned long *volatile cp; cp = fn_3_20748_fzgx_pool_table6; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_20748_fzgx_pool_prime7(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 480.0f;
    s = 640.0f;
    s = 62.0f;
    s = 1.3411765098571777f;
    s = 8.0f;
    s = 0.125f;
    s = 1.0f;
    s = 0.5f;
    s = 215.0f;
    s = 3.0f;
    s = 180.0f;
    s = 90.0f;
    s = 240.0f;
    s = 44.0f;
    s = 89.9000015258789f;
    s = 40.0f;
    s = 16384.0f;
    s = 65536.0f;
    s = 60.0f;
    s = 80.0f;
    s = 460.0f;
    s = 0.6666666865348816f;
    s = 0.6078431606292725f;
    s = -3.0f;
}
static const unsigned long fn_3_20748_fzgx_pool_table8[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_20748_fzgx_pool_keep8(void) { const unsigned long *volatile cp; cp = fn_3_20748_fzgx_pool_table8; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_20748_fzgx_pool_prime9(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.6196078658103943f;
    s = 0.5058823823928833f;
    s = 216.0f;
    s = 0.20000000298023224f;
    s = 140.0f;
    s = 250.0f;
    s = 400.0f;
    s = 550.0f;
    s = 0.46666666865348816f;
}
static const u32 fn_3_20748_fzgx_pool_prime9_pal_ins3[1] = {0x43050000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_20748_fzgx_pool_prime9_pal_ins3_keep(void) { const u32 *volatile cp; cp = fn_3_20748_fzgx_pool_prime9_pal_ins3; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_20748_fzgx_pool_prime9_pal_part2(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    d = 4503599627370496.0;
}
static const unsigned long fn_3_20748_fzgx_pool_table10[9] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_20748_fzgx_pool_keep10(void) { const unsigned long *volatile cp; cp = fn_3_20748_fzgx_pool_table10; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_20748_fzgx_pool_prime11(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = -0.5f;
    s = 182.04444885253906f;
    s = 10.0f;
}
static const unsigned long fn_3_20748_fzgx_pool_table12[6] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_20748_fzgx_pool_keep12(void) { const unsigned long *volatile cp; cp = fn_3_20748_fzgx_pool_table12; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_20748_fzgx_pool_prime13(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 3.75f;
    s = 3.5f;
    s = 0.05000000074505806f;
}
static const unsigned long fn_3_20748_fzgx_pool_table14[6] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_20748_fzgx_pool_keep14(void) { const unsigned long *volatile cp; cp = fn_3_20748_fzgx_pool_table14; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_20748_fzgx_pool_prime15(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.25f;
}
static const unsigned long fn_3_20748_fzgx_pool_table16[6] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_20748_fzgx_pool_keep16(void) { const unsigned long *volatile cp; cp = fn_3_20748_fzgx_pool_table16; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_20748_fzgx_pool_prime17(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 3.5176470279693604f;
    s = 8.79411792755127f;
    s = 10.55294132232666f;
    s = 315.0f;
    s = 2.0f;
    s = 1.2999999523162842f;
    s = 0.6000000238418579f;
    s = 0.6274510025978088f;
    s = 0.7529411911964417f;
    s = 3.5999999046325684f;
}
#pragma section code_type ".text"
typedef struct { s16 unk_0; u16 pad; u32 unk_4; } fn_3_20748_Entry;
s32 fn_3_20748(struct fn_3_20748_Arg0 *arg0) {
const struct fn_3_20374_lbl_3_rodata_768 *p_lbl_3_rodata_768;
struct fn_3_20374_lbl_1_data_1E5C0 *p_lbl_1_data_1E5C0;
fn_3_20748_Entry *v14,*v16;
s16 v13,v15,v17;
u32 v19; uptr v28; u32 v25;
f32 v1,v2,v3,v18;
f32 loc_54[12];
struct fn_3_20374_lbl_1_data_1E5C0 loc_20;
struct fn_3_20748_Arg0 loc_14;
f32 loc_8[3];
s16 lo, hi;
loc_14=*arg0;
p_lbl_3_rodata_768=&(*((const struct fn_3_20374_lbl_3_rodata_768 *)&lbl_3_rodata_768));
fn_80008BEC(&lbl_3_bss_A2468.pad_0[4],0,12);
fn_80008BEC(&lbl_3_bss_A2468.pad_0[16],0,12);
lbl_3_bss_A2468.unk_14=*(f32*)&loc_14.unk_4;
fn_8006F038( (Vec3 *)((Sig_fn_8006F038_Vec3*)&lbl_3_bss_A2468.pad_0[4]), (Vec3 *)((Sig_fn_8006F038_Vec3*)&lbl_3_bss_A2468.pad_0[16]),0);
lbl_8006DCDC();
v1=0.7f;
p_lbl_1_data_1E5C0=(struct fn_3_20374_lbl_1_data_1E5C0 *)&lbl_1_data_1E5C0;
v2=(p_lbl_1_data_1E5C0->unk_C*v1);
v3=(p_lbl_1_data_1E5C0->unk_10*v1);
loc_20=*p_lbl_1_data_1E5C0;
loc_20.unk_C=v2-v3;
loc_20.unk_10=v2+v3;
loc_20.unk_14=p_lbl_1_data_1E5C0->unk_14;
fn_1_F7870(&loc_20);
for(v13=0;v13<7;v13++) {
f32 index=v13;
f32 spacing=3.5999999046325684f;
v14=(fn_3_20748_Entry*)((u8*)&lbl_3_bss_2C584+v13*56);
for(v15=0;v15<7;v15++) {
v16=&v14[v15];
v17=v16->unk_0;
if(v17==-1) continue;
v19=v16->unk_4;
if(v19&0x40000000) continue;
if(v19&0x80000000) continue;
fn_3_7A08(&lo,&hi,3);
if((lbl_3_bss_F0.unk_24&0x80000000) && (lbl_3_bss_F0.unk_24&0x00800000)) {
if(v13<lo-1 || v13>hi+1) continue;
} else {
if(v13<lo || v13>hi) continue;
}
fn_80008BA8( (u32 *)(loc_8),&loc_14,12);
{
f32 step, column;
step=3.5176470279693604f;
v18=10.55294132232666f;
column=v15;
loc_8[0]+=(column*step)-v18;
loc_8[2]+=((index*spacing)-9.0f);
}
lbl_8006D7DC(loc_8);
mathutil_mtxA_rotate_x((182.04444885253906f*(315.0f-(2.0f*loc_8[2]))));
if(lbl_3_data_C4==v17) {
v25=lbl_801A66A0;
mathutil_mtxA_rotate_y((182.04444885253906f*(v25%360)));
lbl_8006E14C(1.2999999523162842f);
} else mathutil_mtxA_rotate_y(0x6000);
lbl_8006E14C(0.6000000238418579f);
lbl_8006DB74(loc_54);
lbl_8006DFE8(loc_54);
fn_80072558();
v28=lbl_3_bss_20854.unk_0+v17*CUSTOMIZE_ENTRY_SIZE;
if(v28==0) return 0;
v18=1.0f;
fn_1_870BC( (Car *)(v28),1, (sptr)(v28),0,4,v18);
}
}
return 0;
}
/* fzgx:end fn_3_20748 */

/* fzgx:begin fn_3_20B3C */
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_3_20B3C_fzgx_pool_prime1(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.699999988079071f;
}
static const u32 fn_3_20B3C__fzgx_pool_table1[20] = {0xFFFFFF00, 0xFFFF0000, 0xFF000000, 0x0000FF00, 0xFFF200FF, 0xFFFF0000, 0x3EEAAAAB, 0x438E0000, 0x43A48000, 0x42C80000, 0x3F6AAAAB, 0x43B40000, 0x3F0AAAAB, 0x43DF0000, 0x43A60000, 0x43AC8000, 0x43B30000, 0x3ED00000, 0x43C30000, 0x43A58000};  /* fzgx-allow: A1 retail pool bytes */
static const u32 fn_3_20B3C__fzgx_pool_table1_pal_ins1[1] = {0x42580000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_20B3C__fzgx_pool_table1_pal_ins1_keep(void) { const u32 *volatile cp; cp = fn_3_20B3C__fzgx_pool_table1_pal_ins1; }  /* fzgx-allow: S2 pool primer sink */
static const u32 fn_3_20B3C__fzgx_pool_table1_pal_part2[7] = {0x43B38000, 0x43A00000, 0x43B50000, 0x43480000, 0x43A18000, 0x43BE8000, 0x41500000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_20B3C__fzgx_pool_table1_pal_part2_keep(void) { const u32 *volatile cp; cp = fn_3_20B3C__fzgx_pool_table1_pal_part2; }  /* fzgx-allow: S2 pool primer sink */
static const u32 fn_3_20B3C__fzgx_pool_table1_pal_ins2[1] = {0x42EC0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_20B3C__fzgx_pool_table1_pal_ins2_keep(void) { const u32 *volatile cp; cp = fn_3_20B3C__fzgx_pool_table1_pal_ins2; }  /* fzgx-allow: S2 pool primer sink */
static const u32 fn_3_20B3C__fzgx_pool_table1_pal_part3[10] = {0x3C008081, 0x40C00000, 0x40E00000, 0x3E189899, 0x3E048485, 0x43040000, 0x43160000, 0x3F4CCCCD, 0x3E99999A, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_20B3C__fzgx_pool_table1_pal_part3_keep(void) { const u32 *volatile cp; cp = fn_3_20B3C__fzgx_pool_table1_pal_part3; }  /* fzgx-allow: S2 pool primer sink */  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep1(void) { const u32 *volatile cp; cp = fn_3_20B3C__fzgx_pool_table1; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime2(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 4503601774854144.0;
}
static const u32 fn_3_20B3C_fzgx_pool_table2[57] = {0x00004A00, 0x00005400, 0x00003800, 0x00003E00, 0x00003700, 0x00005500, 0x00003000, 0x00003500, 0x00003A00, 0x00004000, 0x00004400, 0x00005000, 0x00003300, 0x00002E00, 0x00003100, 0x00004F00, 0x00003900, 0x00003D00, 0x00004C00, 0x00003F00, 0x00004800, 0x00005200, 0x00004500, 0x00005300, 0x00003C00, 0x00005600, 0x00004300, 0x00004200, 0x00003200, 0x00002F00, 0x00003400, 0x00003600, 0x00004D00, 0x00004600, 0x00004100, 0x00005100, 0x00004E00, 0x00004700, 0x00003B00, 0x00004B00, 0x00004900, 0xFFF200FF, 0xFFFF0000, 0x43BE0000, 0x43A70000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x43F00000, 0x44200000, 0x42780000, 0x3FABABAC, 0x41000000, 0x3E000000};  /* fzgx-allow: A1 retail pool bytes */  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_20B3C_fzgx_pool_keep2(void) { const u32 *volatile cp; cp = fn_3_20B3C_fzgx_pool_table2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_20B3C_fzgx_pool_prime3(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 1.0f;
    s = 0.5f;
}
static const u32 fn_3_20B3C__fzgx_pool_table3[16] = {0x43570000, 0x40400000, 0x43340000, 0x42B40000, 0x43700000, 0x42300000, 0x42B3CCCD, 0x42200000, 0x46800000, 0x47800000, 0x42700000, 0x42A00000, 0x43E60000, 0x3F2AAAAB, 0x3F1B9B9C, 0xC0400000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep3(void) { const u32 *volatile cp; cp = fn_3_20B3C__fzgx_pool_table3; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime4(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.0f;
}
static const u32 fn_3_20B3C_fzgx_pool_table4[3] = {0x3F1E9E9F, 0x3F018182, 0x43580000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_20B3C_fzgx_pool_keep4(void) { const u32 *volatile cp; cp = fn_3_20B3C_fzgx_pool_table4; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_20B3C_fzgx_pool_prime5(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.20000000298023224f;
}
static const u32 fn_3_20B3C__fzgx_pool_table5[5] = {0x430C0000, 0x437A0000, 0x43C80000, 0x44098000, 0x3EEEEEEF};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep5(void) { const u32 *volatile cp; cp = fn_3_20B3C__fzgx_pool_table5; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime6(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
}
static const u32 fzgx_pool_prime6_pal_ins3[1] = {0x43050000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_prime6_pal_ins3_keep(void) { const u32 *volatile cp; cp = fzgx_pool_prime6_pal_ins3; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime6_pal_part2(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 4503599627370496.0;
}
static const u32 fn_3_20B3C_fzgx_pool_table6[10] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0xBF000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_20B3C_fzgx_pool_keep6(void) { const u32 *volatile cp; cp = fn_3_20B3C_fzgx_pool_table6; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_20B3C_fzgx_pool_prime7(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 182.04444885253906f;
    s = 10.0f;
}
static const u32 fn_3_20B3C__fzgx_pool_table7[8] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x40700000, 0x40600000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep7(void) { const u32 *volatile cp; cp = fn_3_20B3C__fzgx_pool_table7; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime8(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.05000000074505806f;
}
static const u32 fn_3_20B3C_fzgx_pool_table8[33] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x3E800000, 0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x40612121, 0x410CB4B5, 0x4128D8D9, 0x439D8000, 0x40000000, 0x3FA66666, 0x3F19999A, 0x3F20A0A1, 0x3F40C0C1, 0x40666666, 0x41100000, 0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_20B3C_fzgx_pool_keep8(void) { const u32 *volatile cp; cp = fn_3_20B3C_fzgx_pool_table8; }  /* fzgx-allow: S2 pool primer sink */
#pragma section code_type ".text"

struct fn_3_20B3C_Bss38460 {
    uptr pad_0[3];
    u8 *unk_C;
};

static inline void fn_3_20B3C_model(void) {
    s16 j;
    fn_3_20B3C_Model *model;
    fn_3_20B3C_Entry *entries;

    model = (fn_3_20B3C_Model *)FZGX_MMU_ADDR(*(u32 *)(*(u8 **)((*(struct fn_3_20B3C_Bss38460 *)&lbl_1_bss_38460).unk_C + 8)));
    entries = model->unk_40;
    for (j = 0; j < FZGX_BE16_FIELD(model->unk_18); j++, entries++) {
        if (FZGX_BE32_FIELD(entries->unk_0) & 0x20000) {
            fn_1_56018(1);
            lbl_8006D784(&(*(fn_3_20B3C_Mtx **)&lbl_801A6D00)->unk_60);
            (*(fn_3_20B3C_Mtx **)&lbl_801A6D00)->unk_6C = 1.0f -
                lbl_8006D188((s32)(182.04444885253906f * (lbl_801A66A0 % 180)) + 0x4000);
            fn_1_560F0(0, &(*(fn_3_20B3C_Mtx **)&lbl_801A6D00)->unk_60);
        }
    }
    fn_80072558();
    fn_1_55210(model);
}

s32 fn_3_20B3C(s16 *arg0) {
    s16 order[4] = {0, 3, 2, 1};
    s16 base[4] = {0, 1, 2, 3};
    fn_3_20B3C_Camera *src;
    f32 mtx[12];
    fn_3_20B3C_Camera cam;
    fn_3_20B3C_Vec pos;
    Obj_3_bss_140 *entry;
    f32 k;
    f32 x;
    f32 y;
    f32 r;
    f32 f;
    s16 angle;
    s16 start;
    s16 i;
    Obj_3_bss_2C7C0_At0 *part;
    u8 kind;

    fn_80008BEC(&lbl_3_bss_A2468.pad_0[4], 0, 12);
    fn_80008BEC(&lbl_3_bss_A2468.pad_0[0x10], 0, 12);
    {
        fn_3_20B3C_Vec a = {0.0f, 5.0f, -15.0f};
        fn_80008BA8(&lbl_3_bss_A2468.pad_0[4], &a, 12);
    }
    {
        fn_3_20B3C_Vec b = {0.0f, 0.0f, 0.0f};
        fn_80008BA8(&lbl_3_bss_A2468.pad_0[0x10], &b, 12);
    }
    fn_8006F038((Vec3 *)&lbl_3_bss_A2468.pad_0[4], (Vec3 *)&lbl_3_bss_A2468.pad_0[0x10], 0);

    lbl_8006DCDC();
    src = (fn_3_20B3C_Camera *)&lbl_1_data_1E5C0;
    k = 0.7f;
    x = src->unk_C.x * k;
    y = src->unk_C.y * k;
    cam = *src;
    cam.unk_C.x = x - y;
    cam.unk_C.y = x + y;
    cam.unk_C.z = src->unk_C.z;
    fn_1_F7870(&cam);

    r = 5.211764812469482f;
    for (i = 0; i < 4; i++) {
        if ((lbl_3_bss_F0.unk_24 & 0x80000000) && (lbl_3_bss_F0.unk_24 & 0x40000000)) {
            start = lbl_3_bss_F0.unk_2A;
        } else {
            start = base[*arg0] * 90;
        }
        pos.y = 0.0f;
        angle = start + order[i] * 90;
        angle %= 360;
        f = 182.04444885253906f * angle;
        pos.x = -r * lbl_8006D188(f);
        pos.z = -r * lbl_8006D188((s32)f + 0x4000);
        lbl_8006DCA4();
        pos.y -= 0.5f;
        lbl_8006E0A4(&pos);
        mathutil_mtxA_rotate_y(182.04444885253906f * (360 - lbl_801A66A0 % 360));

        fn_3_20B3C_model();

        lbl_8006DCA4();
        lbl_8006E0A4(&pos);
        entry = (Obj_3_bss_140 *)((u8 *)&lbl_3_bss_140 + i * 0x81C0);
        if (!(entry->unk_0 & 0x80000000)) {
            mathutil_mtxA_rotate_y(0x82D8);
            lbl_8006E14C(1.0f + (0.05f * lbl_8006D188(182.04444885253906f * ((lbl_801A66A0 * 4) % 360))));
            lbl_8006E14C(0.5f);
            lbl_8006E0B4(0.0f, 0.2f * lbl_8006D188(182.04444885253906f * ((lbl_801A66A0 * 4) % 360)), 0.0f);
            fn_80072558();
            fn_1_55210((fn_3_20B3C_Model *)FZGX_MMU_ADDR(*(u32 *)(*(u8 **)((*(struct fn_3_20B3C_Bss38460 *)&lbl_1_bss_38460).unk_C + 8) + 8)));
        } else if (entry->unk_0 & 0x40000000) {
            fn_1_151BDC(entry);
            mathutil_mtxA_rotate_y(182.04444885253906f * (lbl_801A66A0 % 360));
            lbl_8006DB74(mtx);
            fn_1_55FF0(lbl_3_bss_18 / 10.0f);
            fn_1_14E2DC(lbl_3_bss_21960 + i * STATIC_DISP_SET_STRIDE, lbl_3_bss_20848, 1.0f);
            kind = entry->unk_7;
            if (kind != 0 && kind <= 4) {
                part = (Obj_3_bss_2C7C0_At0 *)((CustomizeMachineSlot *)((u8 *)&lbl_3_bss_2C7C0 + i * MACHINE_SLOT_STRIDE))->obj;
                if (part != NULL && part->unk_3A4 != 0) {
                    part->unk_3A0 = CUSTOMIZE_ENTRY_PTR((uptr)(lbl_3_bss_21960 + i * STATIC_DISP_SET_STRIDE));
                    part->unk_390 |= 0x04000000;
                    lbl_8006DBAC((Vec3 *)mtx);
                    fn_1_FCFA4((u8 *)&lbl_3_bss_2C7C0 + i * MACHINE_SLOT_STRIDE);
                    part->unk_390 &= ~0x04000000;
                    part->unk_3A0 = 0;
                }
            }
        } else {
            mathutil_mtxA_rotate_y(182.04444885253906f * (lbl_801A66A0 % 360));
            fn_1_870BC( (Car *)(((u8 *)lbl_3_bss_20860 + i * CUSTOMIZE_ENTRY_SIZE)), 1, (sptr)(((u8 *)lbl_3_bss_20860 + i * CUSTOMIZE_ENTRY_SIZE)), 0, 4, 1.0f);
            kind = entry->unk_7;
            if (kind != 0 && kind <= 4) {
                part = (Obj_3_bss_2C7C0_At0 *)((CustomizeMachineSlot *)((u8 *)&lbl_3_bss_2C7C0 + i * MACHINE_SLOT_STRIDE))->obj;
                if (part != NULL && part->unk_3A4 != 0) {
                    fn_1_FCFA4((u8 *)&lbl_3_bss_2C7C0 + i * MACHINE_SLOT_STRIDE);
                }
            }
        }
    }
    return 0;
}
/* fzgx:end fn_3_20B3C */

/* fzgx:begin fn_3_23524 */
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_3_23524_fzgx_pool_prime1(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.699999988079071f;
}
static const u32 fn_3_23524_fzgx_pool_table2[6] = {0xFFFFFF00, 0xFFFF0000, 0xFF000000, 0x0000FF00, 0xFFF200FF, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_23524_fzgx_pool_keep2(void) { const u32 *volatile cp; cp = fn_3_23524_fzgx_pool_table2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_23524_fzgx_pool_prime3(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.4583333432674408f;
    s = 284.0f;
    s = 329.0f;
    s = 100.0f;
    s = 0.9166666865348816f;
    s = 360.0f;
    s = 0.5416666865348816f;
    s = 446.0f;
    s = 332.0f;
    s = 345.0f;
    s = 358.0f;
    s = 0.40625f;
    s = 390.0f;
    s = 331.0f;
}
static const u32 fn_3_23524_fzgx_pool_prime3_pal_ins1[1] = {0x42580000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_23524_fzgx_pool_prime3_pal_ins1_keep(void) { const u32 *volatile cp; cp = fn_3_23524_fzgx_pool_prime3_pal_ins1; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_23524_fzgx_pool_prime3_pal_part2(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 359.0f;
    s = 320.0f;
    s = 362.0f;
    s = 200.0f;
    s = 323.0f;
    s = 381.0f;
    s = 13.0f;
}
static const u32 fn_3_23524_fzgx_pool_prime3_pal_ins2[1] = {0x42EC0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_23524_fzgx_pool_prime3_pal_ins2_keep(void) { const u32 *volatile cp; cp = fn_3_23524_fzgx_pool_prime3_pal_ins2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_23524_fzgx_pool_prime3_pal_part3(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.007843137718737125f;
    s = 6.0f;
    s = 7.0f;
    s = 0.14901961386203766f;
    s = 0.12941177189350128f;
    s = 132.0f;
    s = 150.0f;
    s = 0.800000011920929f;
    s = 0.30000001192092896f;
}
static const u32 fn_3_23524_fzgx_pool_table4[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_23524_fzgx_pool_keep4(void) { const u32 *volatile cp; cp = fn_3_23524_fzgx_pool_table4; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_23524_fzgx_pool_prime5(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 4503601774854144.0;
}
static const u32 fn_3_23524_fzgx_pool_table6[43] = {0x00004A00, 0x00005400, 0x00003800, 0x00003E00, 0x00003700, 0x00005500, 0x00003000, 0x00003500, 0x00003A00, 0x00004000, 0x00004400, 0x00005000, 0x00003300, 0x00002E00, 0x00003100, 0x00004F00, 0x00003900, 0x00003D00, 0x00004C00, 0x00003F00, 0x00004800, 0x00005200, 0x00004500, 0x00005300, 0x00003C00, 0x00005600, 0x00004300, 0x00004200, 0x00003200, 0x00002F00, 0x00003400, 0x00003600, 0x00004D00, 0x00004600, 0x00004100, 0x00005100, 0x00004E00, 0x00004700, 0x00003B00, 0x00004B00, 0x00004900, 0xFFF200FF, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_23524_fzgx_pool_keep6(void) { const u32 *volatile cp; cp = fn_3_23524_fzgx_pool_table6; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_23524_fzgx_pool_prime7(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 380.0f;
    s = 334.0f;
}
static const u32 fn_3_23524_fzgx_pool_table8[6] = {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_23524_fzgx_pool_keep8(void) { const u32 *volatile cp; cp = fn_3_23524_fzgx_pool_table8; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_23524_fzgx_pool_prime9(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 480.0f;
    s = 640.0f;
    s = 62.0f;
    s = 1.3411765098571777f;
    s = 8.0f;
    s = 0.125f;
    s = 1.0f;
    s = 0.5f;
    s = 215.0f;
    s = 3.0f;
    s = 180.0f;
    s = 90.0f;
    s = 240.0f;
    s = 44.0f;
    s = 89.9000015258789f;
    s = 40.0f;
    s = 16384.0f;
    s = 65536.0f;
    s = 60.0f;
    s = 80.0f;
    s = 460.0f;
    s = 0.6666666865348816f;
    s = 0.6078431606292725f;
    s = -3.0f;
    s = 0.0f;
    s = 0.6196078658103943f;
    s = 0.5058823823928833f;
    s = 216.0f;
    s = 0.20000000298023224f;
    s = 140.0f;
    s = 250.0f;
    s = 400.0f;
    s = 550.0f;
    s = 0.46666666865348816f;
}
static const u32 fn_3_23524_fzgx_pool_prime9_pal_ins3[1] = {0x43050000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_23524_fzgx_pool_prime9_pal_ins3_keep(void) { const u32 *volatile cp; cp = fn_3_23524_fzgx_pool_prime9_pal_ins3; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_23524_fzgx_pool_prime9_pal_part2(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 4503599627370496.0;
}
static const u32 fn_3_23524_fzgx_pool_table10[9] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_23524_fzgx_pool_keep10(void) { const u32 *volatile cp; cp = fn_3_23524_fzgx_pool_table10; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_23524_fzgx_pool_prime11(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = -0.5f;
    s = 182.04444885253906f;
    s = 10.0f;
}
static const u32 fn_3_23524_fzgx_pool_table12[6] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_23524_fzgx_pool_keep12(void) { const u32 *volatile cp; cp = fn_3_23524_fzgx_pool_table12; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_23524_fzgx_pool_prime13(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 3.75f;
    s = 3.5f;
    s = 0.05000000074505806f;
}
static const u32 fn_3_23524_fzgx_pool_table14[6] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_23524_fzgx_pool_keep14(void) { const u32 *volatile cp; cp = fn_3_23524_fzgx_pool_table14; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_23524_fzgx_pool_prime15(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.25f;
}
static const u32 fn_3_23524_fzgx_pool_table16[6] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_23524_fzgx_pool_keep16(void) { const u32 *volatile cp; cp = fn_3_23524_fzgx_pool_table16; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_23524_fzgx_pool_prime17(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 3.5176470279693604f;
    s = 8.79411792755127f;
    s = 10.55294132232666f;
    s = 315.0f;
    s = 2.0f;
    s = 1.2999999523162842f;
    s = 0.6000000238418579f;
    s = 0.6274510025978088f;
    s = 0.7529411911964417f;
    s = 3.5999999046325684f;
    s = 9.0f;
}
static const u32 fn_3_23524_fzgx_pool_table18[2] = {0x00000000, 0x41200000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_23524_fzgx_pool_keep18(void) { const u32 *volatile cp; cp = fn_3_23524_fzgx_pool_table18; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_23524_fzgx_pool_prime19(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = -5.0f;
}
static const u32 fn_3_23524_fzgx_pool_table20[16] = {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000003, 0x00020001, 0x00000001, 0x00020003, 0x00000000, 0x40A00000, 0xC1700000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_23524_fzgx_pool_keep20(void) { const u32 *volatile cp; cp = fn_3_23524_fzgx_pool_table20; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_23524_fzgx_pool_prime21(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 5.211764812469482f;
}
static const u32 fn_3_23524_fzgx_pool_table22[2] = {0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_23524_fzgx_pool_keep22(void) { const u32 *volatile cp; cp = fn_3_23524_fzgx_pool_table22; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_23524_fzgx_pool_prime23(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = -0.21176470816135406f;
}
static const u32 fn_3_23524_fzgx_pool_table24[13] = {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00FFFF00, 0x00FFFF00, 0x00FF0000, 0x00FF0000, 0x00FF0000, 0x00FF0000, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_23524_fzgx_pool_keep24(void) { const u32 *volatile cp; cp = fn_3_23524_fzgx_pool_table24; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_23524_fzgx_pool_prime25(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 266.0f;
    s = 120.0f;
    s = 547.0f;
    s = 173.0f;
    s = 23.0f;
    s = 223.0f;
    s = 257.0f;
}
static const u32 fn_3_23524_fzgx_pool_prime25_pal_ins4[1] = {0x43C58000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_23524_fzgx_pool_prime25_pal_ins4_keep(void) { const u32 *volatile cp; cp = fn_3_23524_fzgx_pool_prime25_pal_ins4; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_23524_fzgx_pool_prime25_pal_part2(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 20.0f;
}
static const u32 fn_3_23524_fzgx_pool_prime25_pal_ins5[1] = {0x42DE0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_23524_fzgx_pool_prime25_pal_ins5_keep(void) { const u32 *volatile cp; cp = fn_3_23524_fzgx_pool_prime25_pal_ins5; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_23524_fzgx_pool_prime25_pal_part3(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 12.0f;
    s = 67.75f;
    s = 2.5f;
    s = 0.3499999940395355f;
    s = 0.15000000596046448f;
    s = 11.0f;
    s = 16.0f;
}
static const u32 fn_3_23524_fzgx_pool_table26[4] = {0x00FFFF00, 0x00FFFF00, 0x00FF0000, 0x00FF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_23524_fzgx_pool_keep26(void) { const u32 *volatile cp; cp = fn_3_23524_fzgx_pool_table26; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_23524_fzgx_pool_prime27(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 286.0f;
    s = 153.0f;
    s = 277.0f;
}
static const u32 fn_3_23524_fzgx_pool_prime27_pal_ins6[1] = {0x42920000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_23524_fzgx_pool_prime27_pal_ins6_keep(void) { const u32 *volatile cp; cp = fn_3_23524_fzgx_pool_prime27_pal_ins6; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_23524_fzgx_pool_prime27_pal_part2(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = -71.0f;
    s = 172.0f;
    s = 63.0f;
}
#pragma section code_type ".text"
#define F(off) ((off)==0x74 ? 6.0f : (off)==0x188 ? 1.0f : (off)==0x18c ? 0.5f : (off)==0x1d0 ? 0.0f : (off)==0x22c ? 10.0f : (off)==0x37c ? 16.0f : (off)==0x39c ? -71.0f : (off)==0x3a0 ? 172.0f : 63.0f)
void fn_3_23524(void) {
    Packet23524 packet;
    s16 a,b;
    f32 scale;
    f32 t;
    f32 *pool = (f32 *)&lbl_3_rodata_768;
    fn_1_133DBC(1);
    lbl_3_bss_241E0.unk_38 = 0;
    lbl_3_bss_241E0.unk_58 = 0;
    lbl_3_bss_241E0.unk_0 = F(0x1d0);
    lbl_3_bss_241E0.unk_4 = F(0x39c);
    lbl_3_bss_241E0.unk_8 = lbl_3_bss_241E0.unk_20;
    lbl_3_bss_241E0.unk_C = lbl_3_bss_241E0.unk_24;
    lbl_3_bss_241E0.unk_48 = fn_1_A6FE8();
    fn_1_8D1EC(&lbl_3_bss_241E0, (s32 (*)(u32))fn_3_1EC2C, 0);
    fn_3_2A2F8(0x228,0x19,5,15,*(s32 *)((u8 *)&lbl_1_bss_7F0C0+0x48f8));
    t = F(0x74)/lbl_3_bss_7EBA0;
    scale = t < F(0x1d0) ? F(0x1d0) : t > F(0x188) ? F(0x188) : t;
    fn_3_7A08(&a,&b,6);
    t = (a+b)/2.0f;
    fn_3_23724(0x252,0xe6,10,F(0x37c),F(0x3a0),
        t/(lbl_3_bss_7EBA0-F(0x188)),scale);
    fn_3_21300(0x12f,0x13c,0xc8);
    fn_1_134AD4();
    fn_1_13ABA8(0x24000000);
    packet = (*((const Packet23524 *)&lbl_1_rodata_26F8));
    packet.id = 0xa310;
    packet.x = F(0x3a4);
    packet.y = F(0x37c);
    packet.z = F(0x22c);
    fn_1_4F734((FontDrawPacket *)&packet);
}
#undef F
/* fzgx:end fn_3_23524 */

/* fzgx:begin fn_3_286BC */
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_prime1(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.699999988079071f;
}
static const unsigned long fn_3_286BC_fzgx_pool_table2[6] = {0xFFFFFF00, 0xFFFF0000, 0xFF000000, 0x0000FF00, 0xFFF200FF, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_keep2(void) { const unsigned long *volatile cp; cp = fn_3_286BC_fzgx_pool_table2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_prime3(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.4583333432674408f;
    s = 284.0f;
    s = 329.0f;
    s = 100.0f;
    s = 0.9166666865348816f;
    s = 360.0f;
    s = 0.5416666865348816f;
    s = 446.0f;
    s = 332.0f;
    s = 345.0f;
    s = 358.0f;
    s = 0.40625f;
    s = 390.0f;
    s = 331.0f;
}
static const u32 fn_3_286BC_fzgx_pool_prime3_pal_ins1[1] = {0x42580000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_prime3_pal_ins1_keep(void) { const u32 *volatile cp; cp = fn_3_286BC_fzgx_pool_prime3_pal_ins1; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_prime3_pal_part2(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 359.0f;
    s = 320.0f;
    s = 362.0f;
    s = 200.0f;
    s = 323.0f;
    s = 381.0f;
    s = 13.0f;
}
static const u32 fn_3_286BC_fzgx_pool_prime3_pal_ins2[1] = {0x42EC0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_prime3_pal_ins2_keep(void) { const u32 *volatile cp; cp = fn_3_286BC_fzgx_pool_prime3_pal_ins2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_prime3_pal_part3(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.007843137718737125f;
    s = 6.0f;
    s = 7.0f;
    s = 0.14901961386203766f;
    s = 0.12941177189350128f;
    s = 132.0f;
    s = 150.0f;
    s = 0.800000011920929f;
    s = 0.30000001192092896f;
}
static const unsigned long fn_3_286BC_fzgx_pool_table4[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_keep4(void) { const unsigned long *volatile cp; cp = fn_3_286BC_fzgx_pool_table4; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_prime5(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    d = 4503601774854144.0;
}
static const unsigned long fn_3_286BC_fzgx_pool_table6[43] = {0x00004A00, 0x00005400, 0x00003800, 0x00003E00, 0x00003700, 0x00005500, 0x00003000, 0x00003500, 0x00003A00, 0x00004000, 0x00004400, 0x00005000, 0x00003300, 0x00002E00, 0x00003100, 0x00004F00, 0x00003900, 0x00003D00, 0x00004C00, 0x00003F00, 0x00004800, 0x00005200, 0x00004500, 0x00005300, 0x00003C00, 0x00005600, 0x00004300, 0x00004200, 0x00003200, 0x00002F00, 0x00003400, 0x00003600, 0x00004D00, 0x00004600, 0x00004100, 0x00005100, 0x00004E00, 0x00004700, 0x00003B00, 0x00004B00, 0x00004900, 0xFFF200FF, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_keep6(void) { const unsigned long *volatile cp; cp = fn_3_286BC_fzgx_pool_table6; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_prime7(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 380.0f;
    s = 334.0f;
}
static const unsigned long fn_3_286BC_fzgx_pool_table8[6] = {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_keep8(void) { const unsigned long *volatile cp; cp = fn_3_286BC_fzgx_pool_table8; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_prime9(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 480.0f;
    s = 640.0f;
    s = 62.0f;
    s = 1.3411765098571777f;
    s = 8.0f;
    s = 0.125f;
    s = 1.0f;
    s = 0.5f;
    s = 215.0f;
    s = 3.0f;
    s = 180.0f;
    s = 90.0f;
    s = 240.0f;
    s = 44.0f;
    s = 89.9000015258789f;
    s = 40.0f;
    s = 16384.0f;
    s = 65536.0f;
    s = 60.0f;
    s = 80.0f;
    s = 460.0f;
    s = 0.6666666865348816f;
    s = 0.6078431606292725f;
    s = -3.0f;
    s = 0.0f;
    s = 0.6196078658103943f;
    s = 0.5058823823928833f;
    s = 216.0f;
    s = 0.20000000298023224f;
    s = 140.0f;
    s = 250.0f;
    s = 400.0f;
    s = 550.0f;
    s = 0.46666666865348816f;
}
static const u32 fn_3_286BC_fzgx_pool_prime9_pal_ins3[1] = {0x43050000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_prime9_pal_ins3_keep(void) { const u32 *volatile cp; cp = fn_3_286BC_fzgx_pool_prime9_pal_ins3; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_prime9_pal_part2(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    d = 4503599627370496.0;
}
static const unsigned long fn_3_286BC_fzgx_pool_table10[9] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_keep10(void) { const unsigned long *volatile cp; cp = fn_3_286BC_fzgx_pool_table10; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_prime11(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = -0.5f;
    s = 182.04444885253906f;
    s = 10.0f;
}
static const unsigned long fn_3_286BC_fzgx_pool_table12[6] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_keep12(void) { const unsigned long *volatile cp; cp = fn_3_286BC_fzgx_pool_table12; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_prime13(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 3.75f;
    s = 3.5f;
    s = 0.05000000074505806f;
}
static const unsigned long fn_3_286BC_fzgx_pool_table14[6] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_keep14(void) { const unsigned long *volatile cp; cp = fn_3_286BC_fzgx_pool_table14; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_prime15(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.25f;
}
static const unsigned long fn_3_286BC_fzgx_pool_table16[6] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_keep16(void) { const unsigned long *volatile cp; cp = fn_3_286BC_fzgx_pool_table16; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_prime17(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 3.5176470279693604f;
    s = 8.79411792755127f;
    s = 10.55294132232666f;
    s = 315.0f;
    s = 2.0f;
    s = 1.2999999523162842f;
    s = 0.6000000238418579f;
    s = 0.6274510025978088f;
    s = 0.7529411911964417f;
    s = 3.5999999046325684f;
    s = 9.0f;
}
static const unsigned long fn_3_286BC_fzgx_pool_table18[2] = {0x00000000, 0x41200000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_keep18(void) { const unsigned long *volatile cp; cp = fn_3_286BC_fzgx_pool_table18; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_prime19(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = -5.0f;
}
static const unsigned long fn_3_286BC_fzgx_pool_table20[16] = {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000003, 0x00020001, 0x00000001, 0x00020003, 0x00000000, 0x40A00000, 0xC1700000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_keep20(void) { const unsigned long *volatile cp; cp = fn_3_286BC_fzgx_pool_table20; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_prime21(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 5.211764812469482f;
}
static const unsigned long fn_3_286BC_fzgx_pool_table22[2] = {0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_keep22(void) { const unsigned long *volatile cp; cp = fn_3_286BC_fzgx_pool_table22; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_prime23(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = -0.21176470816135406f;
}
static const unsigned long fn_3_286BC_fzgx_pool_table24[13] = {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00FFFF00, 0x00FFFF00, 0x00FF0000, 0x00FF0000, 0x00FF0000, 0x00FF0000, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_keep24(void) { const unsigned long *volatile cp; cp = fn_3_286BC_fzgx_pool_table24; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_prime25(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 266.0f;
    s = 120.0f;
    s = 547.0f;
    s = 173.0f;
    s = 23.0f;
    s = 223.0f;
    s = 257.0f;
}
static const u32 fn_3_286BC_fzgx_pool_prime25_pal_ins4[1] = {0x43C58000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_prime25_pal_ins4_keep(void) { const u32 *volatile cp; cp = fn_3_286BC_fzgx_pool_prime25_pal_ins4; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_prime25_pal_part2(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 20.0f;
}
static const u32 fn_3_286BC_fzgx_pool_prime25_pal_ins5[1] = {0x42DE0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_prime25_pal_ins5_keep(void) { const u32 *volatile cp; cp = fn_3_286BC_fzgx_pool_prime25_pal_ins5; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_prime25_pal_part3(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 12.0f;
    s = 67.75f;
    s = 2.5f;
    s = 0.3499999940395355f;
    s = 0.15000000596046448f;
    s = 11.0f;
    s = 16.0f;
}
static const unsigned long fn_3_286BC_fzgx_pool_table26[4] = {0x00FFFF00, 0x00FFFF00, 0x00FF0000, 0x00FF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_keep26(void) { const unsigned long *volatile cp; cp = fn_3_286BC_fzgx_pool_table26; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_prime27(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 286.0f;
    s = 153.0f;
    s = 277.0f;
}
static const u32 fn_3_286BC_fzgx_pool_prime27_pal_ins6[1] = {0x42920000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_prime27_pal_ins6_keep(void) { const u32 *volatile cp; cp = fn_3_286BC_fzgx_pool_prime27_pal_ins6; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_prime27_pal_part2(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = -71.0f;
    s = 172.0f;
    s = 63.0f;
    s = 4.0f;
    s = 24.0f;
    s = 5.0f;
}
static const unsigned long fn_3_286BC_fzgx_pool_table28[4] = {0x00170018, 0x0019001F, 0xFFFFFF00, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_keep28(void) { const unsigned long *volatile cp; cp = fn_3_286BC_fzgx_pool_table28; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_prime29(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.10000000149011612f;
    s = 127.0f;
    s = -2.0f;
    s = 15.0f;
}
static const u32 fn_3_286BC_fzgx_pool_prime29_pal_ins7[1] = {0x42C60000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_prime29_pal_ins7_keep(void) { const u32 *volatile cp; cp = fn_3_286BC_fzgx_pool_prime29_pal_ins7; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_prime29_pal_part2(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.4166666567325592f;
}
static const unsigned long fn_3_286BC_fzgx_pool_table30[6] = {0x19FF1900, 0x19FF1900, 0x19FF1900, 0x00FFFF00, 0x00FFFF00, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_keep30(void) { const unsigned long *volatile cp; cp = fn_3_286BC_fzgx_pool_table30; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_prime31(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 161.0f;
    s = 278.0f;
    s = 184.0f;
    s = 47.0f;
    s = 197.0f;
    s = 269.0f;
}
static const u32 fn_3_286BC_fzgx_pool_prime31_pal_ins8[1] = {0x42480000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_prime31_pal_ins8_keep(void) { const u32 *volatile cp; cp = fn_3_286BC_fzgx_pool_prime31_pal_ins8; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_prime31_pal_part2(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 181.0f;
    s = 152.0f;
    s = 297.0f;
    s = 34.25f;
    s = 38.0f;
    s = 198.0f;
    s = 276.0f;
}
static const unsigned long fn_3_286BC_fzgx_pool_table32[51] = {0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00006500, 0x00006D00, 0x00008000, 0x00005800, 0x00006900, 0x00007500, 0x00006400, 0x00007400, 0x00006300, 0x00006C00, 0x00005A00, 0x00006E00, 0x00008200, 0x00006B00, 0x00007900, 0x00006800, 0x00006A00, 0x00005900, 0x00006F00, 0x00005700, 0x00007200, 0x00007E00, 0x00007300, 0x00007100, 0x00005B00, 0x00008100, 0x00006200, 0x00007A00, 0x00005D00, 0x00007C00, 0x00005C00, 0x00006100, 0x00006000, 0x00005E00, 0x00007F00, 0x00005F00, 0x00007700, 0x00007000, 0x00007600, 0x00007800, 0x00007D00, 0x00006700, 0x00007B00, 0x00006600, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_keep32(void) { const unsigned long *volatile cp; cp = fn_3_286BC_fzgx_pool_table32; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_prime33(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.75f;
    s = 37.0f;
    s = 74.0f;
    s = 26.0f;
    s = 70.0f;
}
static const unsigned long fn_3_286BC_fzgx_pool_table34[4] = {0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_keep34(void) { const unsigned long *volatile cp; cp = fn_3_286BC_fzgx_pool_table34; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_prime35(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 147.0f;
    s = 317.0f;
    s = 122.0f;
    s = 156.0f;
    s = 304.0f;
    s = 600.0f;
    s = 0.10000002384185791f;
    s = 0.3399999737739563f;
    s = -102.0f;
    s = 102.0f;
    s = 0.8999999761581421f;
    s = 0.6600000262260437f;
    s = 95.0f;
    s = 84.0f;
}
static const unsigned long fn_3_286BC_fzgx_pool_table36[5] = {0x00230024, 0x00250000, 0xFFFFFF00, 0xFFFF0000, 0xFFF20000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_keep36(void) { const unsigned long *volatile cp; cp = fn_3_286BC_fzgx_pool_table36; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_prime37(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 116.0f;
    s = 30.0f;
    s = 34.0f;
    s = 195.0f;
    s = 270.0f;
    s = 202.0f;
    s = 14.0f;
    s = 204.0f;
    s = 21.5f;
    s = 1.5f;
    s = 48.0f;
    s = 117.0f;
    s = 166.0f;
    s = 255.0f;
    s = 29.0f;
}
static const unsigned long fn_3_286BC_fzgx_pool_table38[4] = {0x19FF1900, 0x19FF1900, 0x19FF1900, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_keep38(void) { const unsigned long *volatile cp; cp = fn_3_286BC_fzgx_pool_table38; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_prime39(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 27.0f;
    s = 64.0f;
    s = 128.0f;
    s = 199.0f;
    s = 214.0f;
    s = 194.0f;
    s = 249.0f;
}
static const u32 fn_3_286BC_fzgx_pool_prime39_pal_ins9[1] = {0x42500000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_prime39_pal_ins9_keep(void) { const u32 *volatile cp; cp = fn_3_286BC_fzgx_pool_prime39_pal_ins9; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_prime39_pal_part2(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 157.0f;
    s = 282.0f;
}
#pragma section code_type ".text"

typedef struct { f32 x, y, z; } fn_3_286BC_Vec;
struct fn_3_286BC_Copy88 { u32 a[18]; void *pixels; void *secondary; void (*callback)(void); u32 unk_54; };

static inline void fn_3_286BC_SetViewport(s16 x, s16 y, s16 w, s16 h) {
    lbl_3_bss_A2460.unk_4 = w;
    lbl_3_bss_A2460.unk_0 = x;
    lbl_3_bss_A2460.unk_6 = h;
    lbl_3_bss_A2460.unk_2 = y;
}

#define PACKF(p,n) (*(f32 *)&(p).a[(n)])
#define SCROLL (*(s16 *)((u8 *)&lbl_3_bss_20 + 0xC4))

void fn_3_286BC(void) {
    s32 x;
    s32 y;
    s16 col;
    s32 v1;
    s16 edge;
    s16 width;
    s16 sx;
    s16 sy;
    s16 id;
    s16 enabled;
    s16 special;
    s16 level;
    u32 icon;
    s16 row;
    Obj_3_bss_F0 *p_lbl_3_bss_F0;
    s16 v0;
    u32 v2;
    s16 v3;
    s32 v4;
    s16 v5;
    f32 v7;
    f32 v8;
    f32 v9;
    f32 v10;
    f32 v12;
    f32 v13;
    s16 first, last;
    struct fn_3_286BC_Copy88 packet2;
    struct fn_3_286BC_Copy88 packet1;
    s16 maxrows;
    Obj_3_bss_2C584 *entry;
    f32 pulse, scale;
    u16 t2;

    v1 = 0;
    v0 = 0;
    while (v0 < 41) {
        if ((fn_1_8D5F0(v0) & 0x10000000) != 0 && fn_1_F7EDC(v0) != 0) {
            v1 = 1;
            break;
        }
        v0++;
    }
    p_lbl_3_bss_F0 = &lbl_3_bss_F0;
    v2 = p_lbl_3_bss_F0->unk_24;
    if ((v2 & 0x80000000) && (v2 & 0x800000)) {
        v4 = 1;
        if (p_lbl_3_bss_F0->unk_28 > 0) v4 = -1;
        v5 = v4;
        v7 = 76.0f;
        v8 = (v7 * v5);
        v9 = (v7 * (SCROLL - v5));
        v3 = (v9 + (v8 * ((f32)lbl_3_bss_F0.unk_2A / lbl_3_bss_F0.unk_2C)));
    } else {
        v3 = (SCROLL * 76);
    }
    t2 = fn_1_A5DB0();
    v10 = t2 / 480.0f;
    v12 = 229.0f;
    v13 = 74.0f;
    fn_3_286BC_SetViewport(0, v13 * v10, 640, v12 * v10);
    {
    fn_3_286BC_Vec loc_1C = {0.0f, -20.0f, 0.0f};
    packet1 = (*(struct fn_3_286BC_Copy88 *)&lbl_1_rodata_26F8);
    PACKF(packet1,1) = 320.0f;
    PACKF(packet1,2) = 299.0f + v3;
    PACKF(packet1,3) = 80.0f;
    packet1.a[12] = 10;
    packet1.a[12] |= 0x04000000;
    packet1.callback = fn_3_2406C;
    lbl_3_bss_241E0.unk_38 = 1;
    lbl_3_bss_241E0.unk_58 = 1;
    lbl_3_bss_241E0.unk_4 = 0.0f;
    lbl_3_bss_241E0.unk_0 = 0.0f;
    lbl_3_bss_241E0.unk_8 = lbl_3_bss_241E0.unk_20;
    lbl_3_bss_241E0.unk_C = lbl_3_bss_241E0.unk_24;
    lbl_3_bss_241E0.unk_48 = 1.3333333730697632f;
    fn_1_8D3F8(&lbl_3_bss_241E0, &packet1, fn_3_20374, &loc_1C);
    }
    fn_1_133DBC(1);
    fn_1_134AD4();
    fn_1_13ABA8(0x24000000);
    packet2 = (*(struct fn_3_286BC_Copy88 *)&lbl_1_rodata_26F8);
    packet2.a[0] = 0xA310;
    PACKF(packet2,1) = 63.0f;
    PACKF(packet2,2) = 16.0f;
    PACKF(packet2,3) = 10.0f;
    fn_1_4F734((FontDrawPacket *)&packet2);
    maxrows = 3;
    if (v1 == 1) maxrows = 5;
    fn_3_7A08(&first, &last, 3);
    if (first > 0 || ((p_lbl_3_bss_F0->unk_24 & 0x80000000) && (p_lbl_3_bss_F0->unk_24 & 0x800000) && lbl_3_bss_F0.unk_2C < 0)) {
        packet2 = (*(struct fn_3_286BC_Copy88 *)&lbl_1_rodata_26F8);
        packet2.a[0] = 0xA30D;
        PACKF(packet2,1) = 320.0f;
        PACKF(packet2,2) = 69.0f;
        PACKF(packet2,3) = 85.0f;
        PACKF(packet2,4) = PACKF(packet2,5) = 1.0f;
        PACKF(packet2,11) = 1.0f;
        packet2.a[12] = 10;
        fn_1_51678((FontDrawPacket *)&packet2, 0xA30D, 0, 0, 20, 12);
        if ((p_lbl_3_bss_F0->unk_24 & 0x80000000) && (p_lbl_3_bss_F0->unk_24 & 0x800000) && lbl_3_bss_F0.unk_2C < 0) {
            pulse = lbl_8006D188((182.04444885253906f * (180.0f * ((f32)lbl_3_bss_F0.unk_2A / lbl_3_bss_F0.unk_2C))));
            PACKF(packet2,4) *= 1.0f + 0.5f * pulse;
            PACKF(packet2,5) *= 1.0f + 0.5f * pulse;
            PACKF(packet2,11) = 1.0f - 0.5f * pulse;
        }
        fn_1_4F734((FontDrawPacket *)&packet2);
    }
    if (last < maxrows || ((p_lbl_3_bss_F0->unk_24 & 0x80000000) && (p_lbl_3_bss_F0->unk_24 & 0x800000) && lbl_3_bss_F0.unk_2C > 0)) {
        packet2 = (*(struct fn_3_286BC_Copy88 *)&lbl_1_rodata_26F8);
        packet2.a[0] = 0xA30D;
        PACKF(packet2,1) = 320.0f;
        PACKF(packet2,2) = 309.0f;
        PACKF(packet2,3) = 85.0f;
        PACKF(packet2,4) = PACKF(packet2,5) = 1.0f;
        PACKF(packet2,11) = 1.0f;
        packet2.a[12] = 10;
        fn_1_51678((FontDrawPacket *)&packet2, 0xA30D, 20, 0, 20, 12);
        if ((p_lbl_3_bss_F0->unk_24 & 0x80000000) && (p_lbl_3_bss_F0->unk_24 & 0x800000) && lbl_3_bss_F0.unk_2C > 0) {
            pulse = lbl_8006D188((182.04444885253906f * (180.0f * ((f32)lbl_3_bss_F0.unk_2A / lbl_3_bss_F0.unk_2C))));
            PACKF(packet2,4) *= 1.0f + 0.5f * pulse;
            PACKF(packet2,5) *= 1.0f + 0.5f * pulse;
            PACKF(packet2,11) = 1.0f - 0.5f * pulse;
        }
        fn_1_4F734((FontDrawPacket *)&packet2);
    }
    fn_3_2A2F8(552, 25, 5, 15, *(s32 *)((u8 *)&lbl_1_bss_7F0C0 + 0x48F8));
    for (row = 0; row < 7; row++) {
        for (col = 0; col < 7; col++) {
            entry = (Obj_3_bss_2C584 *)((u8 *)&lbl_3_bss_2C584 + row * 56 + col * 8);
            edge = 0;
            id = entry->unk_0;
            enabled = entry->unk_4 >> 31;
            special = (entry->unk_4 >> 27) & 1;
            level = fn_1_F7C48(id);
            icon = 0xA305;
            if (special == 1) level = 0;
            if (fn_1_8D5F0(id) & 0x10000000) icon = 0xA306;
            if (id != -1 && !(entry->unk_4 & 0x40000000)) {
                sx = 74 + col * 82;
                sy = 113 + row * 76;
                if (col == 0) edge = 2;
                if (col == 6) width = 2;
                else if ((v1 == 0 && id == 30) || (v1 == 1 && id == 40)) width = 2;
                else width = 1;
                fn_3_278F8(sx, (sy + v3), 90, fn_1_8D640(id), id, enabled, level, special, icon, edge, width);
                if (id == lbl_3_data_C4) {
                    fn_3_28378(sx, (sy - 10 + v3), 81, 0xA30E);
                }
            }
        }
    }
    fn_3_1C8D0(fn_1_F7EDC(lbl_3_data_C4) != 0 ? lbl_3_data_C4 : -1, 0, 1.0f);
}
#undef PACKF
#undef SCROLL
/* fzgx:end fn_3_286BC */

/* fzgx:begin fn_3_28EBC */
#pragma force_active on
static const u32 fn_3_286BC__fzgx_pool_table_18c[] = {0x3F000000,0x43570000,0x40400000,0x43340000,0x42B40000,0x43700000,0x42300000,0x42B3CCCD,0x42200000,0x46800000,0x47800000,0x42700000,0x42A00000,0x43E60000,0x3F2AAAAB,0x3F1B9B9C,0xC0400000,0x00000000,0x3F1E9E9F,0x3F018182,0x43580000,0x3E4CCCCD,0x430C0000,0x437A0000,0x43C80000,0x44098000,0x3EEEEEEF};  /* fzgx-allow: A1 retail pool bytes */
static const u32 fn_3_28EBC_fzgx_pool_table_200[] = {0x00000000,0x41200000,0xC0A00000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0xBF000000};  /* fzgx-allow: A1 retail pool bytes */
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
static inline void finish_impl(struct fn_3_28EBC_Copy88 *p, void (*cb)(void)) {
    if (cb) {
        p->callback = cb;
        p->flags |= 0x4000000;
    }
    p->alpha = 1.0f;
    fn_1_4F734((FontDrawPacket *)p);
}
#pragma opt_propagation off
void fn_3_28EBC(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, u32 arg7, s16 arg8) {
    struct fn_3_28EBC_lbl_3_rodata_768 *p_lbl_3_rodata_768;
    struct fn_3_28EBC_Copy88 p;
    s16 v0;
    void (*cb)(void);
    f32 back;
    v0 = arg2;
    p_lbl_3_rodata_768 = (struct fn_3_28EBC_lbl_3_rodata_768 *)&(*(struct fn_3_28EBC_lbl_3_rodata_768 *)&lbl_3_rodata_768);
    back = (v0 - 20);
    cb = fn_3_2406C;
    p = (*(struct fn_3_28EBC_Copy88 *)&lbl_1_rodata_26F8);
    p.id = arg6;
    p.x = (s16)arg0;
    p.y = (s16)arg1;
    p.z = (s16)arg2;
    p.flags = 10;
    if (fn_3_2406C) {
        p.callback = cb;
        p.flags |= 0x4000000;
    }
    p.alpha = 1.0f;
    fn_1_4F734((FontDrawPacket *)&p);
    if ((s16)arg4) {
        p = (*(struct fn_3_28EBC_Copy88 *)&lbl_1_rodata_26F8);
        p.id = 0x892a;
        p.x = (s16)arg0;
        p.y = (s16)arg1;
        p.z = v0 + 1;
        p.flags = 10;
        finish(&p, cb, p_lbl_3_rodata_768->one);
    }
    if ((s16)arg5) {
        p = (*(struct fn_3_28EBC_Copy88 *)&lbl_1_rodata_26F8);
        p.id = 0x8908;
        p.x = (s16)arg0;
        p.y = (s16)arg1;
        p.z = v0 + 1;
        p.flags = 10;
        p.angle = (lbl_801A66A0 % 360) * 182.04444885253906f;
        p.sx = p.sy = 1.0f + (0.125f * lbl_8006D188((((lbl_801A66A0 * 2) % 360) * 182.04444885253906f)));
        finish(&p, cb, p_lbl_3_rodata_768->one);
        p = (*(struct fn_3_28EBC_Copy88 *)&lbl_1_rodata_26F8);
        p.id = 0x8907;
        p.x = (s16)arg0;
        p.y = (s16)arg1;
        p.z = back;
        p.flags = 10;
        finish(&p, cb, p_lbl_3_rodata_768->one);
    }
    if ((s16)arg7) {
        s32 arrow_x;
        p = (*(struct fn_3_28EBC_Copy88 *)&lbl_1_rodata_26F8);
        arrow_x = (s16)arg0;
        p.id = 0x8923;
        p.x = arrow_x - 26;
        if ((s16)arg7 > 1) {
            p.id = 0x8922;
            p.x = arrow_x - 28;
        }
        p.y = (s16)arg1 - 36;
        p.z = (s16)arg2;
        p.flags = 7;
        finish(&p, cb, p_lbl_3_rodata_768->one);
    }
    if (arg8) {
        s32 arrow_x;
        p = (*(struct fn_3_28EBC_Copy88 *)&lbl_1_rodata_26F8);
        arrow_x = (s16)arg0;
        p.id = 0x8923;
        p.x = arrow_x + 26;
        if (arg8 > 1) {
            p.id = 0x8922;
            p.x = arrow_x + 28;
        }
        p.y = (s16)arg1 - 36;
        p.z = (s16)arg2;
        p.flags = 0x80005;
        finish(&p, cb, p_lbl_3_rodata_768->one);
    }
}
#undef finish
/* fzgx:end fn_3_28EBC */

/* fzgx:begin fn_3_29508 noprologue */
#include "types.h"
#include "rel/customize/globals.h"
#include "rel/customize/toolkit.h"

#include "font.h"
extern const FontDrawPacket lbl_1_rodata_26F8;

#include "font.h"

#pragma section code_type ".fzgxpool"
static const u32 fn_3_29508_fzgx_pool_table1[21] = {0x3F333333, 0xFFFFFF00, 0xFFFF0000, 0xFF000000, 0x0000FF00, 0xFFF200FF, 0xFFFF0000, 0x3EEAAAAB, 0x438E0000, 0x43A48000, 0x42C80000, 0x3F6AAAAB, 0x43B40000, 0x3F0AAAAB, 0x43DF0000, 0x43A60000, 0x43AC8000, 0x43B30000, 0x3ED00000, 0x43C30000, 0x43A58000};  /* fzgx-allow: A1 retail pool bytes */
static const u32 fn_3_29508_fzgx_pool_table1_pal_ins1[1] = {0x42580000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_table1_pal_ins1_keep(void) { const u32 *volatile cp; cp = fn_3_29508_fzgx_pool_table1_pal_ins1; }  /* fzgx-allow: S2 pool primer sink */
static const u32 fn_3_29508_fzgx_pool_table1_pal_part2[1] = {0x43B38000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_table1_pal_part2_keep(void) { const u32 *volatile cp; cp = fn_3_29508_fzgx_pool_table1_pal_part2; }  /* fzgx-allow: S2 pool primer sink */  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_keep1(void) { const u32 *volatile cp; cp = fn_3_29508_fzgx_pool_table1; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_prime1(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 320.0f;
}
static const u32 fn_3_29508_fzgx_pool_table2[5] = {0x43B50000, 0x43480000, 0x43A18000, 0x43BE8000, 0x41500000};  /* fzgx-allow: A1 retail pool bytes */
static const u32 fn_3_29508_fzgx_pool_table2_pal_ins2[1] = {0x42EC0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_table2_pal_ins2_keep(void) { const u32 *volatile cp; cp = fn_3_29508_fzgx_pool_table2_pal_ins2; }  /* fzgx-allow: S2 pool primer sink */
static const u32 fn_3_29508_fzgx_pool_table2_pal_part2[10] = {0x3C008081, 0x40C00000, 0x40E00000, 0x3E189899, 0x3E048485, 0x43040000, 0x43160000, 0x3F4CCCCD, 0x3E99999A, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_table2_pal_part2_keep(void) { const u32 *volatile cp; cp = fn_3_29508_fzgx_pool_table2_pal_part2; }  /* fzgx-allow: S2 pool primer sink */  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_keep2(void) { const u32 *volatile cp; cp = fn_3_29508_fzgx_pool_table2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_prime2(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 4503601774854144.0;
}
static const u32 fn_3_29508_fzgx_pool_table3[51] = {0x00004A00, 0x00005400, 0x00003800, 0x00003E00, 0x00003700, 0x00005500, 0x00003000, 0x00003500, 0x00003A00, 0x00004000, 0x00004400, 0x00005000, 0x00003300, 0x00002E00, 0x00003100, 0x00004F00, 0x00003900, 0x00003D00, 0x00004C00, 0x00003F00, 0x00004800, 0x00005200, 0x00004500, 0x00005300, 0x00003C00, 0x00005600, 0x00004300, 0x00004200, 0x00003200, 0x00002F00, 0x00003400, 0x00003600, 0x00004D00, 0x00004600, 0x00004100, 0x00005100, 0x00004E00, 0x00004700, 0x00003B00, 0x00004B00, 0x00004900, 0xFFF200FF, 0xFFFF0000, 0x43BE0000, 0x43A70000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_keep3(void) { const u32 *volatile cp; cp = fn_3_29508_fzgx_pool_table3; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_prime3(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 480.0f;
}
static const u32 fn_3_29508_fzgx_pool_table4[5] = {0x44200000, 0x42780000, 0x3FABABAC, 0x41000000, 0x3E000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_keep4(void) { const u32 *volatile cp; cp = fn_3_29508_fzgx_pool_table4; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_prime4(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 1.0f;
    s = 0.5f;
}
static const u32 fn_3_29508_fzgx_pool_table5[2] = {0x43570000, 0x40400000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_keep5(void) { const u32 *volatile cp; cp = fn_3_29508_fzgx_pool_table5; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_prime5(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 180.0f;
}
static const u32 fn_3_29508_fzgx_pool_table6[8] = {0x42B40000, 0x43700000, 0x42300000, 0x42B3CCCD, 0x42200000, 0x46800000, 0x47800000, 0x42700000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_keep6(void) { const u32 *volatile cp; cp = fn_3_29508_fzgx_pool_table6; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_prime6(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 80.0f;
}
static const u32 fn_3_29508_fzgx_pool_table7[4] = {0x43E60000, 0x3F2AAAAB, 0x3F1B9B9C, 0xC0400000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_keep7(void) { const u32 *volatile cp; cp = fn_3_29508_fzgx_pool_table7; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_prime7(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.0f;
}
static const u32 fn_3_29508_fzgx_pool_table8[9] = {0x3F1E9E9F, 0x3F018182, 0x43580000, 0x3E4CCCCD, 0x430C0000, 0x437A0000, 0x43C80000, 0x44098000, 0x3EEEEEEF};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_keep8(void) { const u32 *volatile cp; cp = fn_3_29508_fzgx_pool_table8; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_prime8(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
}
static const u32 fn_3_29508_fzgx_pool_prime8_pal_ins3[1] = {0x43050000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_prime8_pal_ins3_keep(void) { const u32 *volatile cp; cp = fn_3_29508_fzgx_pool_prime8_pal_ins3; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_prime8_pal_part2(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 4503599627370496.0;
}
static const u32 fn_3_29508_fzgx_pool_table9[10] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0xBF000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_keep9(void) { const u32 *volatile cp; cp = fn_3_29508_fzgx_pool_table9; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_prime9(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 182.04444885253906f;
    s = 10.0f;
}
static const u32 fn_3_29508_fzgx_pool_table10[76] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x40700000, 0x40600000, 0x3D4CCCCD, 0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x3E800000, 0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x40612121, 0x410CB4B5, 0x4128D8D9, 0x439D8000, 0x40000000, 0x3FA66666, 0x3F19999A, 0x3F20A0A1, 0x3F40C0C1, 0x40666666, 0x41100000, 0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000003, 0x00020001, 0x00000001, 0x00020003, 0x00000000, 0x40A00000, 0xC1700000, 0x00000000, 0x00000000, 0x00000000, 0x40A6C6C7, 0x00000000, 0x00000000, 0xBE58D8D9, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00FFFF00, 0x00FFFF00, 0x00FF0000, 0x00FF0000, 0x00FF0000, 0x00FF0000, 0xFFFF0000, 0x43850000, 0x42F00000, 0x4408C000, 0x432D0000, 0x41B80000, 0x435F0000, 0x43808000};  /* fzgx-allow: A1 retail pool bytes */
static const u32 fn_3_29508_fzgx_pool_table10_pal_ins4[1] = {0x43C58000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_table10_pal_ins4_keep(void) { const u32 *volatile cp; cp = fn_3_29508_fzgx_pool_table10_pal_ins4; }  /* fzgx-allow: S2 pool primer sink */
static const u32 fn_3_29508_fzgx_pool_table10_pal_part2[1] = {0x41A00000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_table10_pal_part2_keep(void) { const u32 *volatile cp; cp = fn_3_29508_fzgx_pool_table10_pal_part2; }  /* fzgx-allow: S2 pool primer sink */
static const u32 fn_3_29508_fzgx_pool_table10_pal_ins5[1] = {0x42DE0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_table10_pal_ins5_keep(void) { const u32 *volatile cp; cp = fn_3_29508_fzgx_pool_table10_pal_ins5; }  /* fzgx-allow: S2 pool primer sink */
static const u32 fn_3_29508_fzgx_pool_table10_pal_part3[6] = {0x41400000, 0x42878000, 0x40200000, 0x3EB33333, 0x3E19999A, 0x41300000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_table10_pal_part3_keep(void) { const u32 *volatile cp; cp = fn_3_29508_fzgx_pool_table10_pal_part3; }  /* fzgx-allow: S2 pool primer sink */  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_keep10(void) { const u32 *volatile cp; cp = fn_3_29508_fzgx_pool_table10; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_prime10(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 16.0f;
}
static const u32 fn_3_29508_fzgx_pool_table11[7] = {0x00FFFF00, 0x00FFFF00, 0x00FF0000, 0x00FF0000, 0x438F0000, 0x43190000, 0x438A8000};  /* fzgx-allow: A1 retail pool bytes */
static const u32 fn_3_29508_fzgx_pool_table11_pal_ins6[1] = {0x42920000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_table11_pal_ins6_keep(void) { const u32 *volatile cp; cp = fn_3_29508_fzgx_pool_table11_pal_ins6; }  /* fzgx-allow: S2 pool primer sink */
static const u32 fn_3_29508_fzgx_pool_table11_pal_part2[14] = {0xC28E0000, 0x432C0000, 0x427C0000, 0x40800000, 0x41C00000, 0x40A00000, 0x00170018, 0x0019001F, 0xFFFFFF00, 0xFFFF0000, 0x3DCCCCCD, 0x42FE0000, 0xC0000000, 0x41700000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_table11_pal_part2_keep(void) { const u32 *volatile cp; cp = fn_3_29508_fzgx_pool_table11_pal_part2; }  /* fzgx-allow: S2 pool primer sink */
static const u32 fn_3_29508_fzgx_pool_table11_pal_ins7[1] = {0x42C60000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_table11_pal_ins7_keep(void) { const u32 *volatile cp; cp = fn_3_29508_fzgx_pool_table11_pal_ins7; }  /* fzgx-allow: S2 pool primer sink */
static const u32 fn_3_29508_fzgx_pool_table11_pal_part3[13] = {0x3ED55555, 0x19FF1900, 0x19FF1900, 0x19FF1900, 0x00FFFF00, 0x00FFFF00, 0xFFFF0000, 0x43210000, 0x438B0000, 0x43380000, 0x423C0000, 0x43450000, 0x43868000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_table11_pal_part3_keep(void) { const u32 *volatile cp; cp = fn_3_29508_fzgx_pool_table11_pal_part3; }  /* fzgx-allow: S2 pool primer sink */
static const u32 fn_3_29508_fzgx_pool_table11_pal_ins8[1] = {0x42480000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_table11_pal_ins8_keep(void) { const u32 *volatile cp; cp = fn_3_29508_fzgx_pool_table11_pal_ins8; }  /* fzgx-allow: S2 pool primer sink */
static const u32 fn_3_29508_fzgx_pool_table11_pal_part4[60] = {0x43350000, 0x43180000, 0x43948000, 0x42090000, 0x42180000, 0x43460000, 0x438A0000, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00006500, 0x00006D00, 0x00008000, 0x00005800, 0x00006900, 0x00007500, 0x00006400, 0x00007400, 0x00006300, 0x00006C00, 0x00005A00, 0x00006E00, 0x00008200, 0x00006B00, 0x00007900, 0x00006800, 0x00006A00, 0x00005900, 0x00006F00, 0x00005700, 0x00007200, 0x00007E00, 0x00007300, 0x00007100, 0x00005B00, 0x00008100, 0x00006200, 0x00007A00, 0x00005D00, 0x00007C00, 0x00005C00, 0x00006100, 0x00006000, 0x00005E00, 0x00007F00, 0x00005F00, 0x00007700, 0x00007000, 0x00007600, 0x00007800, 0x00007D00, 0x00006700, 0x00007B00, 0x00006600, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x3F400000, 0x42140000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_table11_pal_part4_keep(void) { const u32 *volatile cp; cp = fn_3_29508_fzgx_pool_table11_pal_part4; }  /* fzgx-allow: S2 pool primer sink */  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_keep11(void) { const u32 *volatile cp; cp = fn_3_29508_fzgx_pool_table11; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_prime11(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 74.0f;
}
static const u32 fn_3_29508_fzgx_pool_table12[18] = {0x41D00000, 0x428C0000, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x43130000, 0x439E8000, 0x42F40000, 0x431C0000, 0x43980000, 0x44160000, 0x3DCCCCD0, 0x3EAE147A, 0xC2CC0000, 0x42CC0000, 0x3F666666, 0x3F28F5C3};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_keep12(void) { const u32 *volatile cp; cp = fn_3_29508_fzgx_pool_table12; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_prime12(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 95.0f;
}
static const u32 fn_3_29508_fzgx_pool_table13[32] = {0x42A80000, 0x00230024, 0x00250000, 0xFFFFFF00, 0xFFFF0000, 0xFFF20000, 0x42E80000, 0x41F00000, 0x42080000, 0x43430000, 0x43870000, 0x434A0000, 0x41600000, 0x434C0000, 0x41AC0000, 0x3FC00000, 0x42400000, 0x42EA0000, 0x43260000, 0x437F0000, 0x41E80000, 0x19FF1900, 0x19FF1900, 0x19FF1900, 0xFFFF0000, 0x41D80000, 0x42800000, 0x43000000, 0x43470000, 0x43560000, 0x43420000, 0x43790000};  /* fzgx-allow: A1 retail pool bytes */
static const u32 fn_3_29508_fzgx_pool_table13_pal_ins9[1] = {0x42500000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_table13_pal_ins9_keep(void) { const u32 *volatile cp; cp = fn_3_29508_fzgx_pool_table13_pal_ins9; }  /* fzgx-allow: S2 pool primer sink */
static const u32 fn_3_29508_fzgx_pool_table13_pal_part2[5] = {0x431D0000, 0x438D0000, 0x00000000, 0xC1A00000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_table13_pal_part2_keep(void) { const u32 *volatile cp; cp = fn_3_29508_fzgx_pool_table13_pal_part2; }  /* fzgx-allow: S2 pool primer sink */  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_keep13(void) { const u32 *volatile cp; cp = fn_3_29508_fzgx_pool_table13; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_prime13(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 76.0f;
    s = 229.0f;
}
static const u32 fn_3_29508_fzgx_pool_table14[1] = {0x43958000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_keep14(void) { const u32 *volatile cp; cp = fn_3_29508_fzgx_pool_table14; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_prime14(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 1.3333333730697632f;
    s = 69.0f;
    s = 85.0f;
    s = 309.0f;
}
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
/* the definition types these u32 but casts each to s16 (all but arg6); retail passes y unextended until the call.
   This caller-side prototype is why the block stays noprologue: the retail caller extends arg1 and arg7 as s16. */
#if defined(__MWERKS__) && !defined(TOOLKIT_B_C_PROLOGUE)
extern void fn_3_28EBC(s16, s16, s16, s16, s16, s16, u32, s16, s16);
#endif
#ifndef __MWERKS__
extern void fn_3_28EBC(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, u32 arg7, s16 arg8);
#endif
extern void fn_3_28378(s16, s16, s16, s32);
extern void fn_3_1C8D0(s16 id, void *color, f32 alpha);

static inline void fn_3_29508_SetViewport(s16 x, s16 y, s16 w, s16 h) {
    lbl_3_bss_A2460.unk_4 = w;
    lbl_3_bss_A2460.unk_0 = x;
    lbl_3_bss_A2460.unk_6 = h;
    lbl_3_bss_A2460.unk_2 = y;
}

#define PACKF(p,n) (*(f32 *)&(p).a[(n)])
#define SCROLL (*(s16 *)((u8 *)&lbl_3_bss_20 + 0xC4))

void fn_3_29508(void) {
    s16 col;
    s16 offset;
    s16 limit;
    s16 sx;
    s16 sy;
    s16 id;
    s16 enabled;
    s32 found;
    Obj_3_bss_F0 *p_lbl_3_bss_F0;
    s16 i;
    u32 flags;
    s16 edge;
    s32 dir;
    s16 step;
    f32 rowh;
    f32 base;
    f32 cur;
    f32 scale;
    f32 h;
    f32 y;
    s16 first, last;
    struct fn_3_29508_Copy88 packet2;
    struct fn_3_29508_Copy88 packet1;
    s16 width;
    Obj_3_bss_2C584 *entry;
    f32 pulse;
    u16 height;

    found = 0;
    i = 0;
    while (i < 41) {
        if ((fn_1_8D5F0(i) & 0x10000000) != 0 && fn_1_F7BE4(i) != 0) {
            found = 1;
            break;
        }
        i++;
    }
    p_lbl_3_bss_F0 = &lbl_3_bss_F0;
    flags = p_lbl_3_bss_F0->unk_24;
    if ((flags & 0x80000000) && (flags & 0x800000)) {
        dir = 1;
        if (p_lbl_3_bss_F0->unk_28 > 0) dir = -1;
        step = dir;
        rowh = 76.0f;
        base = (rowh * step);
        cur = (rowh * (SCROLL - step));
        offset = (cur + (base * ((f32)lbl_3_bss_F0.unk_2A / lbl_3_bss_F0.unk_2C)));
    } else {
        offset = (SCROLL * 76);
    }
    height = fn_1_A5DB0();
    scale = height / 480.0f;
    h = 229.0f;
    y = 74.0f;
    fn_3_29508_SetViewport(0, y * scale, 640, h * scale);
    {
    fn_3_29508_Vec loc_14 = {0.0f, -20.0f, 0.0f};
    packet1 = (*(struct fn_3_29508_Copy88 *)&lbl_1_rodata_26F8);
    PACKF(packet1,1) = 320.0f;
    PACKF(packet1,2) = 308.0f + offset;
    PACKF(packet1,3) = 80.0f;
    packet1.a[12] = 10;
    lbl_3_bss_241E0.unk_38 = 1;
    lbl_3_bss_241E0.unk_58 = 1;
    lbl_3_bss_241E0.unk_4 = 0.0f;
    lbl_3_bss_241E0.unk_0 = 0.0f;
    lbl_3_bss_241E0.unk_8 = lbl_3_bss_241E0.unk_20;
    lbl_3_bss_241E0.unk_C = lbl_3_bss_241E0.unk_24;
    packet1.a[12] |= 0x04000000;
    packet1.callback = fn_3_2406C;
    lbl_3_bss_241E0.unk_48 = 1.3333333730697632f;
    fn_1_8D3F8(&lbl_3_bss_241E0, &packet1, fn_3_20748, &loc_14);
    }
    fn_1_133DBC(1);
    fn_1_134AD4();
    fn_1_13ABA8(0x24080000);
    fn_1_138120((void *)fn_3_2B750(0x2A, lbl_3_bss_F0.unk_A));
    packet2 = (*(struct fn_3_29508_Copy88 *)&lbl_1_rodata_26F8);
    packet2.a[0] = 0x890C;
    PACKF(packet2,1) = 95.0f;
    PACKF(packet2,2) = 16.0f;
    PACKF(packet2,3) = 10.0f;
    fn_1_4F734((FontDrawPacket *)&packet2);
    limit = 4;
    if (found == 1) limit = 5;
    fn_3_7A08(&first, &last, 3);
    if (first > 0 || ((p_lbl_3_bss_F0->unk_24 & 0x80000000) && (p_lbl_3_bss_F0->unk_24 & 0x800000) && lbl_3_bss_F0.unk_2C < 0)) {
        packet2 = (*(struct fn_3_29508_Copy88 *)&lbl_1_rodata_26F8);
        packet2.a[0] = 0x8909;
        PACKF(packet2,1) = 320.0f;
        PACKF(packet2,2) = 69.0f;
        PACKF(packet2,3) = 85.0f;
        PACKF(packet2,4) = PACKF(packet2,5) = 1.0f;
        PACKF(packet2,11) = 1.0f;
        packet2.a[12] = 10;
        fn_1_51678((FontDrawPacket *)&packet2, 0x8909, 0, 0, 20, 12);
        if ((p_lbl_3_bss_F0->unk_24 & 0x80000000) && (p_lbl_3_bss_F0->unk_24 & 0x800000) && lbl_3_bss_F0.unk_2C < 0) {
            pulse = lbl_8006D188(182.04444885253906f * (180.0f * ((f32)lbl_3_bss_F0.unk_2A / lbl_3_bss_F0.unk_2C)));
            PACKF(packet2,4) *= 1.0f + 0.5f * pulse;
            PACKF(packet2,5) *= 1.0f + 0.5f * pulse;
            PACKF(packet2,11) = 1.0f - 0.5f * pulse;
        }
        fn_1_4F734((FontDrawPacket *)&packet2);
    }
    if (last < limit || ((p_lbl_3_bss_F0->unk_24 & 0x80000000) && (p_lbl_3_bss_F0->unk_24 & 0x800000) && lbl_3_bss_F0.unk_2C > 0)) {
        packet2 = (*(struct fn_3_29508_Copy88 *)&lbl_1_rodata_26F8);
        packet2.a[0] = 0x8909;
        PACKF(packet2,1) = 320.0f;
        PACKF(packet2,2) = 309.0f;
        PACKF(packet2,3) = 85.0f;
        PACKF(packet2,4) = PACKF(packet2,5) = 1.0f;
        PACKF(packet2,11) = 1.0f;
        packet2.a[12] = 10;
        fn_1_51678((FontDrawPacket *)&packet2, 0x8909, 20, 0, 20, 12);
        if ((p_lbl_3_bss_F0->unk_24 & 0x80000000) && (p_lbl_3_bss_F0->unk_24 & 0x800000) && lbl_3_bss_F0.unk_2C > 0) {
            pulse = lbl_8006D188(182.04444885253906f * (180.0f * ((f32)lbl_3_bss_F0.unk_2A / lbl_3_bss_F0.unk_2C)));
            PACKF(packet2,4) *= 1.0f + 0.5f * pulse;
            PACKF(packet2,5) *= 1.0f + 0.5f * pulse;
            PACKF(packet2,11) = 1.0f - 0.5f * pulse;
        }
        fn_1_4F734((FontDrawPacket *)&packet2);
    }
    for (i = 0; i < 7; i++) {
        for (col = 0; col < 7; col++) {
            entry = (Obj_3_bss_2C584 *)((u8 *)&lbl_3_bss_2C584 + i * 56 + col * 8);
            edge = 0;
            id = entry->unk_0;
            enabled = entry->unk_4 >> 31;
            if (id != -1 && !(entry->unk_4 & 0x40000000)) {
                sx = 74 + col * 82;
                sy = 113 + i * 76;
                if (col == 0) edge = 2;
                if (col == 6) width = 2;
                else if ((found == 0 && id == 30) || (found == 1 && id == 40)) width = 2;
                else width = 1;
                fn_3_28EBC(sx, sy + offset, 90, id, enabled, 0, 0x8905, edge, width);
                if (id == lbl_3_data_C4) {
                    fn_3_28378(sx, sy + offset, 81, 0x890B);
                }
            }
        }
    }
    fn_3_1C8D0(fn_1_F7BE4(lbl_3_data_C4) != 0 ? lbl_3_data_C4 : -1, 0, 1.0f);
}
#undef PACKF
#undef SCROLL
/* fzgx:end fn_3_29508 */

/* fzgx:begin fn_3_29C94 */
/* retail .rodata 0x768-0xD70: the TU's literal pool up to this function's own aggregates, so its constants land at their retail offsets */
#pragma section code_type ".fzgxpool"
static const u32 fn_3_29C94_fzgx_pool_table1[10] = {0x3F333333, 0xFFFFFF00, 0xFFFF0000, 0xFF000000, 0x0000FF00, 0xFFF200FF, 0xFFFF0000, 0x3EEAAAAB, 0x438E0000, 0x43A48000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29C94_fzgx_pool_keep1(void) { const u32 *volatile cp; cp = fn_3_29C94_fzgx_pool_table1; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_29C94_fzgx_pool_prime1(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 100.0f;
}
static const u32 fn_3_29C94_fzgx_pool_table2[10] = {0x3F6AAAAB, 0x43B40000, 0x3F0AAAAB, 0x43DF0000, 0x43A60000, 0x43AC8000, 0x43B30000, 0x3ED00000, 0x43C30000, 0x43A58000};  /* fzgx-allow: A1 retail pool bytes */
static const u32 fn_3_29C94_fzgx_pool_table2_pal_ins1[1] = {0x42580000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29C94_fzgx_pool_table2_pal_ins1_keep(void) { const u32 *volatile cp; cp = fn_3_29C94_fzgx_pool_table2_pal_ins1; }  /* fzgx-allow: S2 pool primer sink */
static const u32 fn_3_29C94_fzgx_pool_table2_pal_part2[1] = {0x43B38000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29C94_fzgx_pool_table2_pal_part2_keep(void) { const u32 *volatile cp; cp = fn_3_29C94_fzgx_pool_table2_pal_part2; }  /* fzgx-allow: S2 pool primer sink */  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29C94_fzgx_pool_keep2(void) { const u32 *volatile cp; cp = fn_3_29C94_fzgx_pool_table2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_29C94_fzgx_pool_prime2(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 320.0f;
    s = 362.0f;
}
static const u32 fn_3_29C94_fzgx_pool_table3[4] = {0x43480000, 0x43A18000, 0x43BE8000, 0x41500000};  /* fzgx-allow: A1 retail pool bytes */
static const u32 fn_3_29C94_fzgx_pool_table3_pal_ins2[1] = {0x42EC0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29C94_fzgx_pool_table3_pal_ins2_keep(void) { const u32 *volatile cp; cp = fn_3_29C94_fzgx_pool_table3_pal_ins2; }  /* fzgx-allow: S2 pool primer sink */
static const u32 fn_3_29C94_fzgx_pool_table3_pal_part2[10] = {0x3C008081, 0x40C00000, 0x40E00000, 0x3E189899, 0x3E048485, 0x43040000, 0x43160000, 0x3F4CCCCD, 0x3E99999A, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29C94_fzgx_pool_table3_pal_part2_keep(void) { const u32 *volatile cp; cp = fn_3_29C94_fzgx_pool_table3_pal_part2; }  /* fzgx-allow: S2 pool primer sink */  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29C94_fzgx_pool_keep3(void) { const u32 *volatile cp; cp = fn_3_29C94_fzgx_pool_table3; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_29C94_fzgx_pool_prime3(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 4503601774854144.0;
}
static const u32 fn_3_29C94_fzgx_pool_table4[51] = {0x00004A00, 0x00005400, 0x00003800, 0x00003E00, 0x00003700, 0x00005500, 0x00003000, 0x00003500, 0x00003A00, 0x00004000, 0x00004400, 0x00005000, 0x00003300, 0x00002E00, 0x00003100, 0x00004F00, 0x00003900, 0x00003D00, 0x00004C00, 0x00003F00, 0x00004800, 0x00005200, 0x00004500, 0x00005300, 0x00003C00, 0x00005600, 0x00004300, 0x00004200, 0x00003200, 0x00002F00, 0x00003400, 0x00003600, 0x00004D00, 0x00004600, 0x00004100, 0x00005100, 0x00004E00, 0x00004700, 0x00003B00, 0x00004B00, 0x00004900, 0xFFF200FF, 0xFFFF0000, 0x43BE0000, 0x43A70000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29C94_fzgx_pool_keep4(void) { const u32 *volatile cp; cp = fn_3_29C94_fzgx_pool_table4; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_29C94_fzgx_pool_prime4(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 480.0f;
}
static const u32 fn_3_29C94_fzgx_pool_table5[5] = {0x44200000, 0x42780000, 0x3FABABAC, 0x41000000, 0x3E000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29C94_fzgx_pool_keep5(void) { const u32 *volatile cp; cp = fn_3_29C94_fzgx_pool_table5; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_29C94_fzgx_pool_prime5(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 1.0f;
    s = 0.5f;
}
static const u32 fn_3_29C94_fzgx_pool_table6[2] = {0x43570000, 0x40400000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29C94_fzgx_pool_keep6(void) { const u32 *volatile cp; cp = fn_3_29C94_fzgx_pool_table6; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_29C94_fzgx_pool_prime6(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 180.0f;
    s = 90.0f;
    s = 240.0f;
}
static const u32 fn_3_29C94_fzgx_pool_table7[11] = {0x42300000, 0x42B3CCCD, 0x42200000, 0x46800000, 0x47800000, 0x42700000, 0x42A00000, 0x43E60000, 0x3F2AAAAB, 0x3F1B9B9C, 0xC0400000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29C94_fzgx_pool_keep7(void) { const u32 *volatile cp; cp = fn_3_29C94_fzgx_pool_table7; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_29C94_fzgx_pool_prime7(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.0f;
}
static const u32 fn_3_29C94_fzgx_pool_table8[9] = {0x3F1E9E9F, 0x3F018182, 0x43580000, 0x3E4CCCCD, 0x430C0000, 0x437A0000, 0x43C80000, 0x44098000, 0x3EEEEEEF};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29C94_fzgx_pool_keep8(void) { const u32 *volatile cp; cp = fn_3_29C94_fzgx_pool_table8; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_29C94_fzgx_pool_prime8(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
}
static const u32 fn_3_29C94_fzgx_pool_prime8_pal_ins3[1] = {0x43050000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29C94_fzgx_pool_prime8_pal_ins3_keep(void) { const u32 *volatile cp; cp = fn_3_29C94_fzgx_pool_prime8_pal_ins3; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_29C94_fzgx_pool_prime8_pal_part2(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 4503599627370496.0;
}
static const u32 fn_3_29C94_fzgx_pool_table9[10] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0xBF000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29C94_fzgx_pool_keep9(void) { const u32 *volatile cp; cp = fn_3_29C94_fzgx_pool_table9; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_29C94_fzgx_pool_prime9(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 182.04444885253906f;
    s = 10.0f;
}
static const u32 fn_3_29C94_fzgx_pool_table10[76] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x40700000, 0x40600000, 0x3D4CCCCD, 0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x3E800000, 0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x40612121, 0x410CB4B5, 0x4128D8D9, 0x439D8000, 0x40000000, 0x3FA66666, 0x3F19999A, 0x3F20A0A1, 0x3F40C0C1, 0x40666666, 0x41100000, 0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000003, 0x00020001, 0x00000001, 0x00020003, 0x00000000, 0x40A00000, 0xC1700000, 0x00000000, 0x00000000, 0x00000000, 0x40A6C6C7, 0x00000000, 0x00000000, 0xBE58D8D9, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00FFFF00, 0x00FFFF00, 0x00FF0000, 0x00FF0000, 0x00FF0000, 0x00FF0000, 0xFFFF0000, 0x43850000, 0x42F00000, 0x4408C000, 0x432D0000, 0x41B80000, 0x435F0000, 0x43808000};  /* fzgx-allow: A1 retail pool bytes */
static const u32 fn_3_29C94_fzgx_pool_table10_pal_ins4[1] = {0x43C58000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29C94_fzgx_pool_table10_pal_ins4_keep(void) { const u32 *volatile cp; cp = fn_3_29C94_fzgx_pool_table10_pal_ins4; }  /* fzgx-allow: S2 pool primer sink */
static const u32 fn_3_29C94_fzgx_pool_table10_pal_part2[1] = {0x41A00000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29C94_fzgx_pool_table10_pal_part2_keep(void) { const u32 *volatile cp; cp = fn_3_29C94_fzgx_pool_table10_pal_part2; }  /* fzgx-allow: S2 pool primer sink */
static const u32 fn_3_29C94_fzgx_pool_table10_pal_ins5[1] = {0x42DE0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29C94_fzgx_pool_table10_pal_ins5_keep(void) { const u32 *volatile cp; cp = fn_3_29C94_fzgx_pool_table10_pal_ins5; }  /* fzgx-allow: S2 pool primer sink */
static const u32 fn_3_29C94_fzgx_pool_table10_pal_part3[6] = {0x41400000, 0x42878000, 0x40200000, 0x3EB33333, 0x3E19999A, 0x41300000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29C94_fzgx_pool_table10_pal_part3_keep(void) { const u32 *volatile cp; cp = fn_3_29C94_fzgx_pool_table10_pal_part3; }  /* fzgx-allow: S2 pool primer sink */  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29C94_fzgx_pool_keep10(void) { const u32 *volatile cp; cp = fn_3_29C94_fzgx_pool_table10; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_29C94_fzgx_pool_prime10(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 16.0f;
}
static const u32 fn_3_29C94_fzgx_pool_table11[7] = {0x00FFFF00, 0x00FFFF00, 0x00FF0000, 0x00FF0000, 0x438F0000, 0x43190000, 0x438A8000};  /* fzgx-allow: A1 retail pool bytes */
static const u32 fn_3_29C94_fzgx_pool_table11_pal_ins6[1] = {0x42920000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29C94_fzgx_pool_table11_pal_ins6_keep(void) { const u32 *volatile cp; cp = fn_3_29C94_fzgx_pool_table11_pal_ins6; }  /* fzgx-allow: S2 pool primer sink */
static const u32 fn_3_29C94_fzgx_pool_table11_pal_part2[14] = {0xC28E0000, 0x432C0000, 0x427C0000, 0x40800000, 0x41C00000, 0x40A00000, 0x00170018, 0x0019001F, 0xFFFFFF00, 0xFFFF0000, 0x3DCCCCCD, 0x42FE0000, 0xC0000000, 0x41700000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29C94_fzgx_pool_table11_pal_part2_keep(void) { const u32 *volatile cp; cp = fn_3_29C94_fzgx_pool_table11_pal_part2; }  /* fzgx-allow: S2 pool primer sink */
static const u32 fn_3_29C94_fzgx_pool_table11_pal_ins7[1] = {0x42C60000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29C94_fzgx_pool_table11_pal_ins7_keep(void) { const u32 *volatile cp; cp = fn_3_29C94_fzgx_pool_table11_pal_ins7; }  /* fzgx-allow: S2 pool primer sink */
static const u32 fn_3_29C94_fzgx_pool_table11_pal_part3[13] = {0x3ED55555, 0x19FF1900, 0x19FF1900, 0x19FF1900, 0x00FFFF00, 0x00FFFF00, 0xFFFF0000, 0x43210000, 0x438B0000, 0x43380000, 0x423C0000, 0x43450000, 0x43868000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29C94_fzgx_pool_table11_pal_part3_keep(void) { const u32 *volatile cp; cp = fn_3_29C94_fzgx_pool_table11_pal_part3; }  /* fzgx-allow: S2 pool primer sink */
static const u32 fn_3_29C94_fzgx_pool_table11_pal_ins8[1] = {0x42480000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29C94_fzgx_pool_table11_pal_ins8_keep(void) { const u32 *volatile cp; cp = fn_3_29C94_fzgx_pool_table11_pal_ins8; }  /* fzgx-allow: S2 pool primer sink */
static const u32 fn_3_29C94_fzgx_pool_table11_pal_part4[79] = {0x43350000, 0x43180000, 0x43948000, 0x42090000, 0x42180000, 0x43460000, 0x438A0000, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00006500, 0x00006D00, 0x00008000, 0x00005800, 0x00006900, 0x00007500, 0x00006400, 0x00007400, 0x00006300, 0x00006C00, 0x00005A00, 0x00006E00, 0x00008200, 0x00006B00, 0x00007900, 0x00006800, 0x00006A00, 0x00005900, 0x00006F00, 0x00005700, 0x00007200, 0x00007E00, 0x00007300, 0x00007100, 0x00005B00, 0x00008100, 0x00006200, 0x00007A00, 0x00005D00, 0x00007C00, 0x00005C00, 0x00006100, 0x00006000, 0x00005E00, 0x00007F00, 0x00005F00, 0x00007700, 0x00007000, 0x00007600, 0x00007800, 0x00007D00, 0x00006700, 0x00007B00, 0x00006600, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x3F400000, 0x42140000, 0x42940000, 0x41D00000, 0x428C0000, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x43130000, 0x439E8000, 0x42F40000, 0x431C0000, 0x43980000, 0x44160000, 0x3DCCCCD0, 0x3EAE147A, 0xC2CC0000, 0x42CC0000, 0x3F666666, 0x3F28F5C3};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29C94_fzgx_pool_table11_pal_part4_keep(void) { const u32 *volatile cp; cp = fn_3_29C94_fzgx_pool_table11_pal_part4; }  /* fzgx-allow: S2 pool primer sink */  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29C94_fzgx_pool_keep11(void) { const u32 *volatile cp; cp = fn_3_29C94_fzgx_pool_table11; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_29C94_fzgx_pool_prime11(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 95.0f;
}
static const u32 fn_3_29C94_fzgx_pool_table12[32] = {0x42A80000, 0x00230024, 0x00250000, 0xFFFFFF00, 0xFFFF0000, 0xFFF20000, 0x42E80000, 0x41F00000, 0x42080000, 0x43430000, 0x43870000, 0x434A0000, 0x41600000, 0x434C0000, 0x41AC0000, 0x3FC00000, 0x42400000, 0x42EA0000, 0x43260000, 0x437F0000, 0x41E80000, 0x19FF1900, 0x19FF1900, 0x19FF1900, 0xFFFF0000, 0x41D80000, 0x42800000, 0x43000000, 0x43470000, 0x43560000, 0x43420000, 0x43790000};  /* fzgx-allow: A1 retail pool bytes */
static const u32 fn_3_29C94_fzgx_pool_table12_pal_ins9[1] = {0x42500000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29C94_fzgx_pool_table12_pal_ins9_keep(void) { const u32 *volatile cp; cp = fn_3_29C94_fzgx_pool_table12_pal_ins9; }  /* fzgx-allow: S2 pool primer sink */
static const u32 fn_3_29C94_fzgx_pool_table12_pal_part2[16] = {0x431D0000, 0x438D0000, 0x00000000, 0xC1A00000, 0x00000000, 0x42980000, 0x43650000, 0x43958000, 0x3FAAAAAB, 0x428A0000, 0x42AA0000, 0x439A8000, 0x00000000, 0xC1A00000, 0x00000000, 0x439A0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29C94_fzgx_pool_table12_pal_part2_keep(void) { const u32 *volatile cp; cp = fn_3_29C94_fzgx_pool_table12_pal_part2; }  /* fzgx-allow: S2 pool primer sink */  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29C94_fzgx_pool_keep12(void) { const u32 *volatile cp; cp = fn_3_29C94_fzgx_pool_table12; }  /* fzgx-allow: S2 pool primer sink */
#pragma section code_type ".text"

typedef struct { u8 r, g, b, a; } fn_3_29C94_Rgba;
#ifndef __MWERKS__
extern void fn_3_0(u32, s32);
#endif


/* lbl_3_bss_140 holds 0x81C0-byte records (as in fn_3_0); retail reads these bytes as (base + field) + offset */
#define REC_BYTE(off, field) (*(u8 *)((uptr)&lbl_3_bss_140 + (field) + (off)))

static inline void draw_slot(s16 idx, f32 alpha) {
    s32 off = idx * 0x81C0;
    u32 flags = *(u32 *)((u8 *)&lbl_3_bss_140 + off);
    if (!(flags & 0x80000000)) {
        fn_3_1C278(-1, -1, -1, -1, 0, alpha);
    } else if (!(flags & 0x40000000)) {
        fn_3_1C278(REC_BYTE(off, 0x81A0), -1, -1, -1, 0, alpha);
    } else {
        fn_3_1C278(REC_BYTE(off, 0x81A0), REC_BYTE(off, 0x81A4), REC_BYTE(off, 0x81AC), REC_BYTE(off, 0x81B4), 0, alpha);
    }
}

/* retail keeps the halving multiplies apart from the subtracts (fmuls; fsubs, no fnmsubs) */
void fn_3_29C94(void) {
    s16 *p8;
    Obj_3_bss_F0 *st;
    Obj_3_bss_F0 *st2;
    u32 flags;
    f32 frac, scale, a, b;
    s16 dir;
    s16 m;
    s16 idx;
    FontDrawPacket pkt;

    fn_1_133DBC(1);
    lbl_3_bss_241E0.unk_38 = 0;
    lbl_3_bss_241E0.unk_58 = 0;
    lbl_3_bss_241E0.unk_0 = 0.0f;
    lbl_3_bss_241E0.unk_4 = -98.0f;
    lbl_3_bss_241E0.unk_8 = lbl_3_bss_241E0.unk_20;
    lbl_3_bss_241E0.unk_C = lbl_3_bss_241E0.unk_24;
    lbl_3_bss_241E0.unk_48 = fn_1_A6FE8();
    fn_1_8D1EC(&lbl_3_bss_241E0, (s32 (*)(u32))fn_3_20B3C, p8 = &lbl_3_bss_F0.unk_8);
    fn_1_134AD4();
    fn_1_13ABA8(0x24000000);
    st2 = &lbl_3_bss_F0;
    fn_1_138120((void *)fn_3_2B750(43, st2->unk_A));
    flags = *(u32 *)((u8 *)&lbl_3_bss_140 + *p8 * 0x81C0);
    if (!(flags & 0x80000000)) {
        if (lbl_3_bss_F0.unk_C == 1 || ((lbl_3_bss_F0.unk_24 & 0x80000000) && (lbl_3_bss_F0.unk_24 & 0x10000000))) {
            fn_3_1D338(0);
        }
    } else {
        st = &lbl_3_bss_F0;
        m = st->unk_C;
        if (m == 1 || ((st->unk_24 & 0x80000000) && (st->unk_24 & 0x10000000))) {
            if (!(flags & 0x40000000)) {
                fn_3_1D338(2);
            } else {
                fn_3_1D338(1);
            }
        } else if (m == 2) {
            s16 ids[2] = {2, 1};
            fn_1_49410();
            fn_1_495C8(1);
            fn_1_496FC(320.0f, 240.0f);
            {
                fn_3_29C94_Rgba c = {0xFF, 0x00, 0x00, 0x00};
                fn_1_49514(FONT_COLOR_BYTES_AT((u32 *)&c));
            }
            fn_1_4AE0C((const char *)fn_3_2B750(0, st2->unk_A));
            {
                fn_3_29C94_Rgba c = {0xFF, 0xFF, 0xFF, 0x00};
                fn_1_49514(FONT_COLOR_BYTES_AT((u32 *)&c));
            }
            for (m = 0; m <= 1; m++) {
                {
                    fn_3_29C94_Rgba c = {0xFF, 0xFF, 0xFF, 0x00};
                    fn_1_49514(FONT_COLOR_BYTES_AT((u32 *)&c));
                }
                if ((&lbl_3_bss_F0.unk_E)[st->unk_C] == m) {
                    fn_3_29C94_Rgba c = {0x00, 0xFF, 0x00, 0x00};
                    fn_1_49514(FONT_COLOR_BYTES_AT((u32 *)&c));
                }
                fn_1_4AE0C((const char *)fn_3_2B750(ids[m], st2->unk_A));
                {
                    fn_3_29C94_Rgba c = {0xFF, 0xFF, 0xFF, 0x00};
                    fn_1_49514(FONT_COLOR_BYTES_AT((u32 *)&c));
                }
            }
        }
    }
    pkt = (*(const FontDrawPacket *)&lbl_1_rodata_26F8);
    pkt.image = 0x890C;
    pkt.x = 95.0f;
    pkt.y = 16.0f;
    pkt.z = 10.0f;
    fn_1_4F734(&pkt);
    scale = fn_1_A5DB0() / 480.0f;
    st = &lbl_3_bss_F0;
    frac = __fabs((f32)(st->unk_2C - st->unk_2A)) / 90.0;
    a = __fabs(lbl_8006D188(((s32)(182.04444885253906f * (180.0f * frac)) + 0x4000)));
    b = __fabs(lbl_8006D188((182.04444885253906f * (90.0f * frac))));
    lbl_3_bss_A248C.unk_4 = 640;
    lbl_3_bss_A248C.unk_0 = 320.0f - lbl_3_bss_A248C.unk_4 / 2.0f;
    lbl_3_bss_A248C.unk_6 = 100.0f * a;
    lbl_3_bss_A248C.unk_2 = (362.0f - lbl_3_bss_A248C.unk_6 / 2.0f) * scale;
    if ((lbl_3_bss_F0.unk_24 & 0x80000000) && (lbl_3_bss_F0.unk_24 & 0x40000000)) {
        dir = 1;
        idx = *p8;
        if (st->unk_2C > st->unk_2A) {
            dir = -1;
        }
        idx = (idx + dir + 4) % 4;
#ifdef __MWERKS__
        fn_3_0(idx);
#else
        fn_3_0(idx, dir);
#endif
        draw_slot(idx, b);
#ifdef __MWERKS__
        fn_3_0(*p8);
#else
        /* retail leaves r4 clobbered by the preceding draw call here */
        fn_3_0(*p8, 0);
#endif
        draw_slot(*p8, 1.0f - b);
    } else {
        draw_slot(*p8, 1.0f);
    }
}
#undef REC_BYTE
/* fzgx:end fn_3_29C94 */

/* fzgx:begin fn_3_2A2F8 */
void fn_3_2A2F8(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s32 arg4) {
    s32 digit;
    s32 value;
    FontDrawPacket loc_8;

    if (arg4 < 0) {
        value = 0;
    } else {
        value = 0x1869F;
        if (arg4 <= 0x1869F) {
            value = arg4;
        }
    }
    if (lbl_3_bss_24370 - 1 > value) {
        value = lbl_3_bss_24370 - 1;
    }
    lbl_3_bss_24370 = value;

    loc_8 = *(const FontDrawPacket *)(&lbl_1_rodata_26F8);
    loc_8.image = 0xA302;
    loc_8.x = (arg0 - 0x32);
    loc_8.y = arg1;
    loc_8.z = (arg2 - 1);
    fn_1_4F734(&loc_8);

    loc_8 = *(const FontDrawPacket *)(&lbl_1_rodata_26F8);
    loc_8.image = 0xA311;
    loc_8.x = (arg0 - 0x3F);
    loc_8.y = (arg1 - 0xF);
    loc_8.z = arg2;
    fn_1_4F734(&loc_8);

    digit = lbl_3_bss_24370 % 10;
    loc_8 = *(const FontDrawPacket *)(&lbl_1_rodata_26F8);
    loc_8.image = 0xA300;
    loc_8.x = ((((arg3 * 3) + arg0) + (3)));
    loc_8.y = arg1;
    loc_8.z = (arg2 - 2);
    fn_1_51564(0, 0, 0x10, 0x14, 0xA, 1);
    fn_1_5158C(&loc_8, loc_8.image, (digit % 10), (digit / 10));
    fn_1_4F734(&loc_8);

    digit = (lbl_3_bss_24370 / 10) % 10;
    loc_8 = *(const FontDrawPacket *)(&lbl_1_rodata_26F8);
    loc_8.image = 0xA300;
    loc_8.x = ((((arg3 * 2) + arg0) + (3)));
    loc_8.y = arg1;
    loc_8.z = (arg2 - 2);
    fn_1_51564(0, 0, 0x10, 0x14, 0xA, 1);
    fn_1_5158C(&loc_8, loc_8.image, (digit % 10), (digit / 10));
    fn_1_4F734(&loc_8);

    digit = (lbl_3_bss_24370 / 100) % 10;
    loc_8 = *(const FontDrawPacket *)(&lbl_1_rodata_26F8);
    loc_8.image = 0xA300;
    loc_8.x = (((((arg0) + arg3)) + (3)));
    loc_8.y = arg1;
    loc_8.z = (arg2 - 2);
    fn_1_51564(0, 0, 0x10, 0x14, 0xA, 1);
    fn_1_5158C(&loc_8, loc_8.image, (digit % 10), (digit / 10));
    fn_1_4F734(&loc_8);

    digit = (lbl_3_bss_24370 / 1000) % 10;
    loc_8 = *(const FontDrawPacket *)(&lbl_1_rodata_26F8);
    loc_8.image = 0xA300;
    loc_8.x = (arg0 + 3);
    loc_8.y = arg1;
    loc_8.z = (arg2 - 2);
    fn_1_51564(0, 0, 0x10, 0x14, 0xA, 1);
    fn_1_5158C(&loc_8, loc_8.image, (digit % 10), (digit / 10));
    fn_1_4F734(&loc_8);

    digit = (lbl_3_bss_24370 / 10000) % 10;
    loc_8 = *(const FontDrawPacket *)(&lbl_1_rodata_26F8);
    loc_8.image = 0xA300;
    loc_8.x = ((arg0 - arg3) + 3);
    loc_8.y = arg1;
    loc_8.z = (arg2 - 2);
    fn_1_51564(0, 0, 0x10, 0x14, 0xA, 1);
    fn_1_5158C(&loc_8, loc_8.image, (digit % 10), (digit / 10));
    fn_1_4F734(&loc_8);
}
/* fzgx:end fn_3_2A2F8 */

/* fzgx:begin fn_3_2B268 */
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_prime1(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.699999988079071f;
}
static const u32 fn_3_2B268_fzgx_pool_table2[6] = {0xFFFFFF00, 0xFFFF0000, 0xFF000000, 0x0000FF00, 0xFFF200FF, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_keep2(void) { const u32 *volatile cp; cp = fn_3_2B268_fzgx_pool_table2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_prime3(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.4583333432674408f;
    s = 284.0f;
    s = 329.0f;
    s = 100.0f;
    s = 0.9166666865348816f;
    s = 360.0f;
    s = 0.5416666865348816f;
    s = 446.0f;
    s = 332.0f;
    s = 345.0f;
    s = 358.0f;
    s = 0.40625f;
    s = 390.0f;
    s = 331.0f;
}
static const u32 fn_3_2B268_fzgx_pool_prime3_pal_ins1[1] = {0x42580000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_prime3_pal_ins1_keep(void) { const u32 *volatile cp; cp = fn_3_2B268_fzgx_pool_prime3_pal_ins1; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_prime3_pal_part2(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 359.0f;
    s = 320.0f;
    s = 362.0f;
    s = 200.0f;
    s = 323.0f;
    s = 381.0f;
    s = 13.0f;
}
static const u32 fn_3_2B268_fzgx_pool_prime3_pal_ins2[1] = {0x42EC0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_prime3_pal_ins2_keep(void) { const u32 *volatile cp; cp = fn_3_2B268_fzgx_pool_prime3_pal_ins2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_prime3_pal_part3(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.007843137718737125f;
    s = 6.0f;
    s = 7.0f;
    s = 0.14901961386203766f;
    s = 0.12941177189350128f;
    s = 132.0f;
    s = 150.0f;
    s = 0.800000011920929f;
    s = 0.30000001192092896f;
}
static const u32 fn_3_2B268_fzgx_pool_table4[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_keep4(void) { const u32 *volatile cp; cp = fn_3_2B268_fzgx_pool_table4; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_prime5(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 4503601774854144.0;
}
static const u32 fn_3_2B268_fzgx_pool_table6[43] = {0x00004A00, 0x00005400, 0x00003800, 0x00003E00, 0x00003700, 0x00005500, 0x00003000, 0x00003500, 0x00003A00, 0x00004000, 0x00004400, 0x00005000, 0x00003300, 0x00002E00, 0x00003100, 0x00004F00, 0x00003900, 0x00003D00, 0x00004C00, 0x00003F00, 0x00004800, 0x00005200, 0x00004500, 0x00005300, 0x00003C00, 0x00005600, 0x00004300, 0x00004200, 0x00003200, 0x00002F00, 0x00003400, 0x00003600, 0x00004D00, 0x00004600, 0x00004100, 0x00005100, 0x00004E00, 0x00004700, 0x00003B00, 0x00004B00, 0x00004900, 0xFFF200FF, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_keep6(void) { const u32 *volatile cp; cp = fn_3_2B268_fzgx_pool_table6; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_prime7(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 380.0f;
    s = 334.0f;
}
static const u32 fn_3_2B268_fzgx_pool_table8[6] = {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_keep8(void) { const u32 *volatile cp; cp = fn_3_2B268_fzgx_pool_table8; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_prime9(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 480.0f;
    s = 640.0f;
    s = 62.0f;
    s = 1.3411765098571777f;
    s = 8.0f;
    s = 0.125f;
    s = 1.0f;
    s = 0.5f;
    s = 215.0f;
    s = 3.0f;
    s = 180.0f;
    s = 90.0f;
    s = 240.0f;
    s = 44.0f;
    s = 89.9000015258789f;
    s = 40.0f;
    s = 16384.0f;
    s = 65536.0f;
    s = 60.0f;
    s = 80.0f;
    s = 460.0f;
    s = 0.6666666865348816f;
    s = 0.6078431606292725f;
    s = -3.0f;
    s = 0.0f;
    s = 0.6196078658103943f;
    s = 0.5058823823928833f;
    s = 216.0f;
    s = 0.20000000298023224f;
    s = 140.0f;
    s = 250.0f;
    s = 400.0f;
    s = 550.0f;
    s = 0.46666666865348816f;
}
static const u32 fn_3_2B268_fzgx_pool_prime9_pal_ins3[1] = {0x43050000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_prime9_pal_ins3_keep(void) { const u32 *volatile cp; cp = fn_3_2B268_fzgx_pool_prime9_pal_ins3; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_prime9_pal_part2(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 4503599627370496.0;
}
static const u32 fn_3_2B268_fzgx_pool_table10[9] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_keep10(void) { const u32 *volatile cp; cp = fn_3_2B268_fzgx_pool_table10; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_prime11(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = -0.5f;
    s = 182.04444885253906f;
    s = 10.0f;
}
static const u32 fn_3_2B268_fzgx_pool_table12[6] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_keep12(void) { const u32 *volatile cp; cp = fn_3_2B268_fzgx_pool_table12; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_prime13(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 3.75f;
    s = 3.5f;
    s = 0.05000000074505806f;
}
static const u32 fn_3_2B268_fzgx_pool_table14[6] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_keep14(void) { const u32 *volatile cp; cp = fn_3_2B268_fzgx_pool_table14; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_prime15(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.25f;
}
static const u32 fn_3_2B268_fzgx_pool_table16[6] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_keep16(void) { const u32 *volatile cp; cp = fn_3_2B268_fzgx_pool_table16; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_prime17(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 3.5176470279693604f;
    s = 8.79411792755127f;
    s = 10.55294132232666f;
    s = 315.0f;
    s = 2.0f;
    s = 1.2999999523162842f;
    s = 0.6000000238418579f;
    s = 0.6274510025978088f;
    s = 0.7529411911964417f;
    s = 3.5999999046325684f;
    s = 9.0f;
}
static const u32 fn_3_2B268_fzgx_pool_table18[2] = {0x00000000, 0x41200000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_keep18(void) { const u32 *volatile cp; cp = fn_3_2B268_fzgx_pool_table18; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_prime19(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = -5.0f;
}
static const u32 fn_3_2B268_fzgx_pool_table20[16] = {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000003, 0x00020001, 0x00000001, 0x00020003, 0x00000000, 0x40A00000, 0xC1700000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_keep20(void) { const u32 *volatile cp; cp = fn_3_2B268_fzgx_pool_table20; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_prime21(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 5.211764812469482f;
}
static const u32 fn_3_2B268_fzgx_pool_table22[2] = {0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_keep22(void) { const u32 *volatile cp; cp = fn_3_2B268_fzgx_pool_table22; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_prime23(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = -0.21176470816135406f;
}
static const u32 fn_3_2B268_fzgx_pool_table24[13] = {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00FFFF00, 0x00FFFF00, 0x00FF0000, 0x00FF0000, 0x00FF0000, 0x00FF0000, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_keep24(void) { const u32 *volatile cp; cp = fn_3_2B268_fzgx_pool_table24; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_prime25(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 266.0f;
    s = 120.0f;
    s = 547.0f;
    s = 173.0f;
    s = 23.0f;
    s = 223.0f;
    s = 257.0f;
}
static const u32 fn_3_2B268_fzgx_pool_prime25_pal_ins4[1] = {0x43C58000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_prime25_pal_ins4_keep(void) { const u32 *volatile cp; cp = fn_3_2B268_fzgx_pool_prime25_pal_ins4; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_prime25_pal_part2(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 20.0f;
}
static const u32 fn_3_2B268_fzgx_pool_prime25_pal_ins5[1] = {0x42DE0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_prime25_pal_ins5_keep(void) { const u32 *volatile cp; cp = fn_3_2B268_fzgx_pool_prime25_pal_ins5; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_prime25_pal_part3(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 12.0f;
    s = 67.75f;
    s = 2.5f;
    s = 0.3499999940395355f;
    s = 0.15000000596046448f;
    s = 11.0f;
    s = 16.0f;
}
static const u32 fn_3_2B268_fzgx_pool_table26[4] = {0x00FFFF00, 0x00FFFF00, 0x00FF0000, 0x00FF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_keep26(void) { const u32 *volatile cp; cp = fn_3_2B268_fzgx_pool_table26; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_prime27(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 286.0f;
    s = 153.0f;
    s = 277.0f;
}
static const u32 fn_3_2B268_fzgx_pool_prime27_pal_ins6[1] = {0x42920000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_prime27_pal_ins6_keep(void) { const u32 *volatile cp; cp = fn_3_2B268_fzgx_pool_prime27_pal_ins6; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_prime27_pal_part2(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = -71.0f;
    s = 172.0f;
    s = 63.0f;
    s = 4.0f;
    s = 24.0f;
    s = 5.0f;
}
static const u32 fn_3_2B268_fzgx_pool_table28[4] = {0x00170018, 0x0019001F, 0xFFFFFF00, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_keep28(void) { const u32 *volatile cp; cp = fn_3_2B268_fzgx_pool_table28; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_prime29(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.10000000149011612f;
    s = 127.0f;
    s = -2.0f;
    s = 15.0f;
}
static const u32 fn_3_2B268_fzgx_pool_prime29_pal_ins7[1] = {0x42C60000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_prime29_pal_ins7_keep(void) { const u32 *volatile cp; cp = fn_3_2B268_fzgx_pool_prime29_pal_ins7; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_prime29_pal_part2(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.4166666567325592f;
}
static const u32 fn_3_2B268_fzgx_pool_table30[6] = {0x19FF1900, 0x19FF1900, 0x19FF1900, 0x00FFFF00, 0x00FFFF00, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_keep30(void) { const u32 *volatile cp; cp = fn_3_2B268_fzgx_pool_table30; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_prime31(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 161.0f;
    s = 278.0f;
    s = 184.0f;
    s = 47.0f;
    s = 197.0f;
    s = 269.0f;
}
static const u32 fn_3_2B268_fzgx_pool_prime31_pal_ins8[1] = {0x42480000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_prime31_pal_ins8_keep(void) { const u32 *volatile cp; cp = fn_3_2B268_fzgx_pool_prime31_pal_ins8; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_prime31_pal_part2(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 181.0f;
    s = 152.0f;
    s = 297.0f;
    s = 34.25f;
    s = 38.0f;
    s = 198.0f;
    s = 276.0f;
}
static const u32 fn_3_2B268_fzgx_pool_table32[51] = {0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00006500, 0x00006D00, 0x00008000, 0x00005800, 0x00006900, 0x00007500, 0x00006400, 0x00007400, 0x00006300, 0x00006C00, 0x00005A00, 0x00006E00, 0x00008200, 0x00006B00, 0x00007900, 0x00006800, 0x00006A00, 0x00005900, 0x00006F00, 0x00005700, 0x00007200, 0x00007E00, 0x00007300, 0x00007100, 0x00005B00, 0x00008100, 0x00006200, 0x00007A00, 0x00005D00, 0x00007C00, 0x00005C00, 0x00006100, 0x00006000, 0x00005E00, 0x00007F00, 0x00005F00, 0x00007700, 0x00007000, 0x00007600, 0x00007800, 0x00007D00, 0x00006700, 0x00007B00, 0x00006600, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_keep32(void) { const u32 *volatile cp; cp = fn_3_2B268_fzgx_pool_table32; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_prime33(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.75f;
    s = 37.0f;
    s = 74.0f;
    s = 26.0f;
    s = 70.0f;
}
static const u32 fn_3_2B268_fzgx_pool_table34[4] = {0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_keep34(void) { const u32 *volatile cp; cp = fn_3_2B268_fzgx_pool_table34; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_prime35(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 147.0f;
    s = 317.0f;
    s = 122.0f;
    s = 156.0f;
    s = 304.0f;
    s = 600.0f;
    s = 0.10000002384185791f;
    s = 0.3399999737739563f;
    s = -102.0f;
    s = 102.0f;
    s = 0.8999999761581421f;
    s = 0.6600000262260437f;
    s = 95.0f;
    s = 84.0f;
}
static const u32 fn_3_2B268_fzgx_pool_table36[5] = {0x00230024, 0x00250000, 0xFFFFFF00, 0xFFFF0000, 0xFFF20000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_keep36(void) { const u32 *volatile cp; cp = fn_3_2B268_fzgx_pool_table36; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_prime37(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 116.0f;
    s = 30.0f;
    s = 34.0f;
    s = 195.0f;
    s = 270.0f;
    s = 202.0f;
    s = 14.0f;
    s = 204.0f;
    s = 21.5f;
    s = 1.5f;
    s = 48.0f;
    s = 117.0f;
    s = 166.0f;
    s = 255.0f;
    s = 29.0f;
}
static const u32 fn_3_2B268_fzgx_pool_table38[4] = {0x19FF1900, 0x19FF1900, 0x19FF1900, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_keep38(void) { const u32 *volatile cp; cp = fn_3_2B268_fzgx_pool_table38; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_prime39(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 27.0f;
    s = 64.0f;
    s = 128.0f;
    s = 199.0f;
    s = 214.0f;
    s = 194.0f;
    s = 249.0f;
}
static const u32 fn_3_2B268_fzgx_pool_prime39_pal_ins9[1] = {0x42500000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_prime39_pal_ins9_keep(void) { const u32 *volatile cp; cp = fn_3_2B268_fzgx_pool_prime39_pal_ins9; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_prime39_pal_part2(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 157.0f;
    s = 282.0f;
}
static const u32 fn_3_2B268_fzgx_pool_table40[3] = {0x00000000, 0xC1A00000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_keep40(void) { const u32 *volatile cp; cp = fn_3_2B268_fzgx_pool_table40; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime41(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 76.0f;
    s = 229.0f;
    s = 299.0f;
    s = 1.3333333730697632f;
    s = 69.0f;
    s = 85.0f;
    s = 309.0f;
}
static const u32 fn_3_2B268__fzgx_pool_table42[3] = {0x00000000, 0xC1A00000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep42(void) { const u32 *volatile cp; cp = fn_3_2B268__fzgx_pool_table42; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime43(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 308.0f;
}
static const u32 fn_3_2B268__fzgx_pool_table44[6] = {0x00020001, 0xFF000000, 0xFFFFFF00, 0xFFFFFF00, 0x00FF0000, 0xFFFFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep44(void) { const u32 *volatile cp; cp = fn_3_2B268__fzgx_pool_table44; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime45(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = -98.0f;
}
static const u32 fn_3_2B268__fzgx_pool_table46[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep46(void) { const u32 *volatile cp; cp = fn_3_2B268__fzgx_pool_table46; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime47(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 90.0;
}
static const u32 fn_3_2B268__fzgx_pool_table48[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep48(void) { const u32 *volatile cp; cp = fn_3_2B268__fzgx_pool_table48; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime49(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 56.35000228881836f;
    s = 9.449999809265137f;
}
static const u32 fn_3_2B268__fzgx_pool_table50[10] = {0x0000A309, 0x0000A307, 0x0000A308, 0x0000A31C, 0x0000A318, 0x0000A31A, 0x0000A31D, 0x0000A319, 0x0000A31B, 0xFFF200FF};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep50(void) { const u32 *volatile cp; cp = fn_3_2B268__fzgx_pool_table50; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime51(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 17.0f;
    s = 131.0f;
    s = 190.0f;
    s = 72.0f;
    s = 167.0f;
    s = 211.0f;
    s = 190.10000610351562f;
    s = 0.48627451062202454f;
    s = 0.6117647290229797f;
}
static const u32 fn_3_2B268__fzgx_pool_table52_pal_ins10[1] = {0x43A10000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2B268__fzgx_pool_table52_pal_ins10_keep(void) { const u32 *volatile cp; cp = fn_3_2B268__fzgx_pool_table52_pal_ins10; }  /* fzgx-allow: S2 pool primer sink */
static const u32 fn_3_2B268__fzgx_pool_table52[1] = {0xFFFFFFFF};  /* fzgx-allow: A1 retail pool bytes */  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep52(void) { const u32 *volatile cp; cp = fn_3_2B268__fzgx_pool_table52; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime53(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 594.0f;
    s = 124.0f;
    s = 148.0f;
    s = 25.0f;
    s = 300.0f;
    s = 0.0010000000474974513f;
}
#pragma section code_type ".text"

struct fn_3_2B268_fn_3_2B268_lbl_1_bss_7F0C0 {
    u8 pad_0[0x48F8];
    u32 unk_48F8;
};


#define clamp(value, min, max) ((value) < (min) ? (min) : (value) > (max) ? (max) : (value))
void fn_3_2B268(void) {
    f32 v0;
    f32 v1;
    f32 v3;
    f64 v4;
    f32 v5;
    f32 v6;
    f32 v7;
    f64 v8;
    u32 v9;
    f32 v10;
    u32 loc_C;
    FontDrawPacket loc_68;
    FontDrawPacket loc_10;
    s16 loc_A;
    s16 loc_8;
    f32 t1;
    f32 width;
    f32 half;
    f32 center;
    f32 fade;
    f32 time;
    fn_1_133DBC(1);
    lbl_3_bss_241E0.unk_38 = 0;
    lbl_3_bss_241E0.unk_58 = 0;
    lbl_3_bss_241E0.unk_0 = 0.0f;
    lbl_3_bss_241E0.unk_4 = -71.0f;
    lbl_3_bss_241E0.unk_8 = lbl_3_bss_241E0.unk_20;
    lbl_3_bss_241E0.unk_C = lbl_3_bss_241E0.unk_24;
    t1 = fn_1_A6FE8();
    lbl_3_bss_241E0.unk_48 = t1;
    fn_1_8D1EC((fn_3_2B268_Sig_fn_1_8D210_fn_1_8D210_car *)&lbl_3_bss_241E0, (fn_3_2B268_Sig_fn_1_8D210_fn_1_8D210_callback)fn_3_1EFE4, (void *)0);
    fn_3_2A2F8(552, 25, 5, 15, (*(struct fn_3_2B268_fn_3_2B268_lbl_1_bss_7F0C0 *)&lbl_1_bss_7F0C0).unk_48F8);
    v4 = 4503601774854144.0;
    v5 = 5.0f;
    v6 = (v5 / lbl_3_bss_7E23C);
    v7 = clamp(v6, 0.0f, 1.0f);
    fn_3_7A08(&loc_A, &loc_8, 5);
    v8 = 4503601774854144.0;
    v0 = (loc_A + loc_8);
    v1 = 0.5f;
    v10 = ((v0 * v1) / (lbl_3_bss_7E23C - 1.0f));
    loc_10 = *(FontDrawPacket *)&lbl_1_rodata_26F8;
    v3 = 7.0f;
    loc_10.image = 0x8921;
    loc_10.x = 594.0f;
    loc_10.y = 250.0f;
    loc_10.z = 10.0f;
    loc_10.flags = 6;
    fn_1_50190(&loc_10, 16.0f, 152.0f, v3, v3, 23.0f, v3);
    width = 124.0f * clamp(v7, 0.0f, 1.0f);
    loc_10 = *(FontDrawPacket *)&lbl_1_rodata_26F8;
    loc_10.image = 0x8902;
    loc_10.x = 594.0f;
    center = clamp(24.0f + (124.0f * clamp(v10, 0.0f, 1.0f)),
                   24.0f + (half = (width * (v0 = 0.5f))), 148.0f - half);
    loc_10.y = 250.0f + center;
    loc_10.z = 9.0f;
    loc_10.flags = 10;
    v3 = 5.0f;
    fn_1_50164(&loc_10, 12.0f, width, v3, v3);
    fn_3_225F8(303, 326, 200);
    fn_1_134AD4();
    fn_1_13ABA8(0x24000000);
    loc_68 = *(FontDrawPacket *)&lbl_1_rodata_26F8;
    loc_68.image = 0xA310;
    loc_68.x = 63.0f;
    loc_68.y = 16.0f;
    loc_68.z = 10.0f;
    fn_1_4F734(&loc_68);
    if (lbl_3_bss_7E23C == 0) {
        fade = 1.0f;
        v9 = lbl_801A66C0[0];
        if (v9 < 25) {
            time = v9 / 25.0f;
            v1 = fade - time;
            fn_1_54278((s32)((320.0f * v1) * v1), 0);
            fade = time * time;
        } else {
            fn_1_54278(0, 0);
        }
        fn_1_5428C(fade);
        loc_C = fn_3_2B268__fzgx_pool_table52[0];
        fn_1_53BD8((u8 *)&loc_C, 320.0f, 240.0f, 300.0f, 100.0f, 0.1f);
        fn_1_49410();
        fn_1_495FC();
        fn_1_495B0(0x80000000);
        fn_1_4965C(2);
        fn_1_495C8(9);
        fn_1_496FC(320.0f, 240.0f);
        fn_1_4954C(0.001f);
        fn_1_495A0(fade);
        v1 = 0.75f;
        fn_1_4955C(v1, v1);
        fn_1_4AE0C((const char *)fn_3_2B750(50, lbl_3_bss_F0.unk_A));
        fn_1_54278(0, 0);
    }
}
#undef clamp
/* fzgx:end fn_3_2B268 */

/* fzgx:begin fn_3_2B750 */
uptr fn_3_2B750(s16 arg0, s16 arg1) {
    return (uptr)*(u8 **)((u8 *)&lbl_3_data_4648 + arg0 * (6 * sizeof(u8 *)) + arg1 * sizeof(u8 *));
}
/* fzgx:end fn_3_2B750 */

/* fzgx:begin fn_3_2B774 */
// fn_3_2B774: empty in retail (single blr).
void fn_3_2B774(void) {
}
/* fzgx:end fn_3_2B774 */

/* fzgx:begin fn_3_2C290 */
#include "psvec.h"
/* begin game/main_rel/shadowmap_types.h (deltawave784/fzgx, CC0) */
#ifndef GAME_MAIN_REL_SHADOWMAP_TYPES_H
#define GAME_MAIN_REL_SHADOWMAP_TYPES_H

// Types (and the externs that name them) of shadowmap.c, hoisted out of its prologue so that
// a block can compile standalone and under the prologue. Hand-owned (librarian).

#endif  // GAME_MAIN_REL_SHADOWMAP_TYPES_H

/* end game/main_rel/shadowmap_types.h */

#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_3_2C290_fzgx_pool_prime1(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.699999988079071f;
}
static const unsigned long fn_3_2C290_fzgx_pool_table2[6] = {0xFFFFFF00, 0xFFFF0000, 0xFF000000, 0x0000FF00, 0xFFF200FF, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2C290_fzgx_pool_keep2(void) { const unsigned long *volatile cp; cp = fn_3_2C290_fzgx_pool_table2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2C290_fzgx_pool_prime3(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.4583333432674408f;
    s = 284.0f;
    s = 329.0f;
    s = 100.0f;
    s = 0.9166666865348816f;
    s = 360.0f;
    s = 0.5416666865348816f;
    s = 446.0f;
    s = 332.0f;
    s = 345.0f;
    s = 358.0f;
    s = 0.40625f;
    s = 390.0f;
    s = 331.0f;
}
static const u32 fn_3_2C290_fzgx_pool_prime3_pal_ins1[1] = {0x42580000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2C290_fzgx_pool_prime3_pal_ins1_keep(void) { const u32 *volatile cp; cp = fn_3_2C290_fzgx_pool_prime3_pal_ins1; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2C290_fzgx_pool_prime3_pal_part2(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 359.0f;
    s = 320.0f;
    s = 362.0f;
    s = 200.0f;
    s = 323.0f;
    s = 381.0f;
    s = 13.0f;
}
static const u32 fn_3_2C290_fzgx_pool_prime3_pal_ins2[1] = {0x42EC0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2C290_fzgx_pool_prime3_pal_ins2_keep(void) { const u32 *volatile cp; cp = fn_3_2C290_fzgx_pool_prime3_pal_ins2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2C290_fzgx_pool_prime3_pal_part3(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.007843137718737125f;
    s = 6.0f;
    s = 7.0f;
    s = 0.14901961386203766f;
    s = 0.12941177189350128f;
    s = 132.0f;
    s = 150.0f;
    s = 0.800000011920929f;
    s = 0.30000001192092896f;
}
static const unsigned long fn_3_2C290_fzgx_pool_table4[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2C290_fzgx_pool_keep4(void) { const unsigned long *volatile cp; cp = fn_3_2C290_fzgx_pool_table4; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2C290_fzgx_pool_prime5(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    d = 4503601774854144.0;
}
static const unsigned long fn_3_2C290_fzgx_pool_table6[43] = {0x00004A00, 0x00005400, 0x00003800, 0x00003E00, 0x00003700, 0x00005500, 0x00003000, 0x00003500, 0x00003A00, 0x00004000, 0x00004400, 0x00005000, 0x00003300, 0x00002E00, 0x00003100, 0x00004F00, 0x00003900, 0x00003D00, 0x00004C00, 0x00003F00, 0x00004800, 0x00005200, 0x00004500, 0x00005300, 0x00003C00, 0x00005600, 0x00004300, 0x00004200, 0x00003200, 0x00002F00, 0x00003400, 0x00003600, 0x00004D00, 0x00004600, 0x00004100, 0x00005100, 0x00004E00, 0x00004700, 0x00003B00, 0x00004B00, 0x00004900, 0xFFF200FF, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2C290_fzgx_pool_keep6(void) { const unsigned long *volatile cp; cp = fn_3_2C290_fzgx_pool_table6; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2C290_fzgx_pool_prime7(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 380.0f;
    s = 334.0f;
}
static const unsigned long fn_3_2C290_fzgx_pool_table8[6] = {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2C290_fzgx_pool_keep8(void) { const unsigned long *volatile cp; cp = fn_3_2C290_fzgx_pool_table8; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2C290_fzgx_pool_prime9(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 480.0f;
    s = 640.0f;
    s = 62.0f;
    s = 1.3411765098571777f;
    s = 8.0f;
    s = 0.125f;
    s = 1.0f;
    s = 0.5f;
    s = 215.0f;
    s = 3.0f;
    s = 180.0f;
    s = 90.0f;
    s = 240.0f;
    s = 44.0f;
    s = 89.9000015258789f;
    s = 40.0f;
    s = 16384.0f;
    s = 65536.0f;
    s = 60.0f;
    s = 80.0f;
    s = 460.0f;
    s = 0.6666666865348816f;
    s = 0.6078431606292725f;
    s = -3.0f;
    s = 0.0f;
    s = 0.6196078658103943f;
    s = 0.5058823823928833f;
    s = 216.0f;
    s = 0.20000000298023224f;
    s = 140.0f;
    s = 250.0f;
    s = 400.0f;
    s = 550.0f;
    s = 0.46666666865348816f;
}
static const u32 fn_3_2C290_fzgx_pool_prime9_pal_ins3[1] = {0x43050000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2C290_fzgx_pool_prime9_pal_ins3_keep(void) { const u32 *volatile cp; cp = fn_3_2C290_fzgx_pool_prime9_pal_ins3; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2C290_fzgx_pool_prime9_pal_part2(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    d = 4503599627370496.0;
}
static const unsigned long fn_3_2C290_fzgx_pool_table10[9] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2C290_fzgx_pool_keep10(void) { const unsigned long *volatile cp; cp = fn_3_2C290_fzgx_pool_table10; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2C290_fzgx_pool_prime11(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = -0.5f;
    s = 182.04444885253906f;
    s = 10.0f;
}
static const unsigned long fn_3_2C290_fzgx_pool_table12[6] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2C290_fzgx_pool_keep12(void) { const unsigned long *volatile cp; cp = fn_3_2C290_fzgx_pool_table12; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2C290_fzgx_pool_prime13(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 3.75f;
    s = 3.5f;
    s = 0.05000000074505806f;
}
static const unsigned long fn_3_2C290_fzgx_pool_table14[6] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2C290_fzgx_pool_keep14(void) { const unsigned long *volatile cp; cp = fn_3_2C290_fzgx_pool_table14; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2C290_fzgx_pool_prime15(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.25f;
}
static const unsigned long fn_3_2C290_fzgx_pool_table16[6] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2C290_fzgx_pool_keep16(void) { const unsigned long *volatile cp; cp = fn_3_2C290_fzgx_pool_table16; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2C290_fzgx_pool_prime17(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 3.5176470279693604f;
    s = 8.79411792755127f;
    s = 10.55294132232666f;
    s = 315.0f;
    s = 2.0f;
    s = 1.2999999523162842f;
    s = 0.6000000238418579f;
    s = 0.6274510025978088f;
    s = 0.7529411911964417f;
    s = 3.5999999046325684f;
    s = 9.0f;
}
static const unsigned long fn_3_2C290_fzgx_pool_table18[2] = {0x00000000, 0x41200000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2C290_fzgx_pool_keep18(void) { const unsigned long *volatile cp; cp = fn_3_2C290_fzgx_pool_table18; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2C290_fzgx_pool_prime19(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = -5.0f;
}
static const unsigned long fn_3_2C290_fzgx_pool_table20[16] = {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000003, 0x00020001, 0x00000001, 0x00020003, 0x00000000, 0x40A00000, 0xC1700000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2C290_fzgx_pool_keep20(void) { const unsigned long *volatile cp; cp = fn_3_2C290_fzgx_pool_table20; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2C290_fzgx_pool_prime21(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 5.211764812469482f;
}
static const unsigned long fn_3_2C290_fzgx_pool_table22[2] = {0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2C290_fzgx_pool_keep22(void) { const unsigned long *volatile cp; cp = fn_3_2C290_fzgx_pool_table22; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2C290_fzgx_pool_prime23(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = -0.21176470816135406f;
}
static const unsigned long fn_3_2C290_fzgx_pool_table24[13] = {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00FFFF00, 0x00FFFF00, 0x00FF0000, 0x00FF0000, 0x00FF0000, 0x00FF0000, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2C290_fzgx_pool_keep24(void) { const unsigned long *volatile cp; cp = fn_3_2C290_fzgx_pool_table24; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2C290_fzgx_pool_prime25(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 266.0f;
    s = 120.0f;
    s = 547.0f;
    s = 173.0f;
    s = 23.0f;
    s = 223.0f;
    s = 257.0f;
}
static const u32 fn_3_2C290_fzgx_pool_prime25_pal_ins4[1] = {0x43C58000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2C290_fzgx_pool_prime25_pal_ins4_keep(void) { const u32 *volatile cp; cp = fn_3_2C290_fzgx_pool_prime25_pal_ins4; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2C290_fzgx_pool_prime25_pal_part2(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 20.0f;
}
static const u32 fn_3_2C290_fzgx_pool_prime25_pal_ins5[1] = {0x42DE0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2C290_fzgx_pool_prime25_pal_ins5_keep(void) { const u32 *volatile cp; cp = fn_3_2C290_fzgx_pool_prime25_pal_ins5; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2C290_fzgx_pool_prime25_pal_part3(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 12.0f;
    s = 67.75f;
    s = 2.5f;
    s = 0.3499999940395355f;
    s = 0.15000000596046448f;
    s = 11.0f;
    s = 16.0f;
}
static const unsigned long fn_3_2C290_fzgx_pool_table26[4] = {0x00FFFF00, 0x00FFFF00, 0x00FF0000, 0x00FF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2C290_fzgx_pool_keep26(void) { const unsigned long *volatile cp; cp = fn_3_2C290_fzgx_pool_table26; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2C290_fzgx_pool_prime27(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 286.0f;
    s = 153.0f;
    s = 277.0f;
}
static const u32 fn_3_2C290_fzgx_pool_prime27_pal_ins6[1] = {0x42920000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2C290_fzgx_pool_prime27_pal_ins6_keep(void) { const u32 *volatile cp; cp = fn_3_2C290_fzgx_pool_prime27_pal_ins6; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2C290_fzgx_pool_prime27_pal_part2(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = -71.0f;
    s = 172.0f;
    s = 63.0f;
    s = 4.0f;
    s = 24.0f;
    s = 5.0f;
}
static const unsigned long fn_3_2C290_fzgx_pool_table28[4] = {0x00170018, 0x0019001F, 0xFFFFFF00, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2C290_fzgx_pool_keep28(void) { const unsigned long *volatile cp; cp = fn_3_2C290_fzgx_pool_table28; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2C290_fzgx_pool_prime29(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.10000000149011612f;
    s = 127.0f;
    s = -2.0f;
    s = 15.0f;
}
static const u32 fn_3_2C290_fzgx_pool_prime29_pal_ins7[1] = {0x42C60000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2C290_fzgx_pool_prime29_pal_ins7_keep(void) { const u32 *volatile cp; cp = fn_3_2C290_fzgx_pool_prime29_pal_ins7; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2C290_fzgx_pool_prime29_pal_part2(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.4166666567325592f;
}
#pragma section code_type ".text"


#pragma opt_propagation off
static inline void fn_3_2C290_place(fn_3_2C290_Vec *pos) {
    f32 angle;
    s32 deg;

    deg = 0;
    pos->y = 0.0f;
    angle = 182.04445f * (s16)(deg % 360);
    {
        f32 radius;
        f32 sine = lbl_8006D188(angle);
        radius = 5.2117648f;
        radius = -radius;
        pos->x = radius * sine;
        pos->z = radius * lbl_8006D188((s32)angle + 0x4000);
    }
    lbl_8006DCA4();
    pos->y -= 0.5f;
    lbl_8006E0A4(pos);
}

/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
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
static void fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fn_3_2C290__fzgx_obj_lbl_3_bss_A2460;
    s = *(u8 *)&fn_3_2C290__fzgx_obj_lbl_3_bss_A2468;
    s = *(u8 *)&fn_3_2C290__fzgx_obj_lbl_3_bss_A248C;
    s = *(u8 *)&fn_3_2C290__lbl_3_bss_A248C__fzgx_offset_8;
    s = *(u8 *)&fn_3_2C290__lbl_3_bss_A248C__fzgx_offset_A;
    s = *(u8 *)&fn_3_2C290__lbl_3_bss_A248C__fzgx_offset_C;
    s = *(u8 *)&fn_3_2C290__lbl_3_bss_A248C__fzgx_offset_18;
    s = *(u8 *)&fn_3_2C290__lbl_3_bss_A248C__fzgx_offset_24;
    s = *(u8 *)&fn_3_2C290__lbl_3_bss_A248C__fzgx_offset_28;
}
#pragma section code_type ".text"

void fn_3_2C290(fn_3_2C290_Arg *arg0) {
    fn_3_2C290_Mtx mtx;
    fn_3_2C290_Entry *entry;
    fn_3_2C290_Model *model;
    s16 i;
    fn_3_2C290_Vec pos;
    f32 angle;
    f32 factor;
    f32 sourceX;
    f32 a;
    f32 b;
    s32 fade;
    fn_3_2C290_Racer *racer;

    racer = arg0->racer;
    fn_8006F038((Vec3 *)&fn_3_2C290__lbl_3_bss_A248C__fzgx_offset_C, (Vec3 *)&fn_3_2C290__lbl_3_bss_A248C__fzgx_offset_18, 0);
    lbl_8006DCDC();

{
    fn_3_2C290_Light light;
    /* rotate the light direction by 45 degrees */
    light = *(fn_3_2C290_Light *)&lbl_1_data_1E5C0;
    {
        factor = 0.7f;
        sourceX = (*(fn_3_2C290_Light *)&lbl_1_data_1E5C0).x;
        a = sourceX * factor;
        b = (*(fn_3_2C290_Light *)&lbl_1_data_1E5C0).y * factor;
    }
    light.x = a - b;
    light.y = a + b;
    light.z = (*(fn_3_2C290_Light *)&lbl_1_data_1E5C0).z;
    fn_1_F7870(&light);
}

    fn_3_2C290_place(&pos);
    mathutil_mtxA_rotate_y(182.04445f * (360 - lbl_801A66A0 % 360));

    fade = -fn_3_2C290__lbl_3_bss_A248C__fzgx_offset_8;
    fade = (fade < 0) ? 0 : ((fade > 15) ? 15 : fade);
    fn_80077B04(1.0f - fade / 15.0f);

    if (fn_3_2C290__lbl_3_bss_A248C__fzgx_offset_8 >= -1) {
        model = (fn_3_2C290_Model *)FZGX_MMU_ADDR(*(*(fn_3_2C290_Bss38460 *)&lbl_1_bss_38460).holder->model);
        entry = model->entries;
        for (i = 0; i < FZGX_BE16_FIELD(model->count); i++, entry++) {
            if (FZGX_BE32_FIELD(entry->flags) & 0x20000) {
                fn_1_56018(1);
                lbl_8006D784((*(fn_3_2C290_Fx **)&lbl_801A6D00)->unk_60);
                (*(fn_3_2C290_Fx **)&lbl_801A6D00)->unk_6C = 1.0f - lbl_8006D188((s32)(182.04445f * (lbl_801A66A0 % 180)) + 0x4000);
                fn_1_560F0(0, (*(fn_3_2C290_Fx **)&lbl_801A6D00)->unk_60);
            }
        }
        fn_80072558();
        fn_1_55210(model);
    }

    fn_80077B04(1.0f);
    lbl_8006DCA4();
    lbl_8006E0A4(&pos);
    if (racer->flags & 0x04000000) {
        mathutil_mtxA_rotate_y(182.04445f * (lbl_801A66A0 % 360));
        lbl_8006DB74(&mtx);
        fn_1_14E2DC((void *)racer->unk_3A0, 0, 1.0f);
        lbl_8006DBAC((Vec3 *)&mtx);
        fn_1_FCFA4(arg0);
    } else {
        mathutil_mtxA_rotate_y(182.04445f * (lbl_801A66A0 % 360));
        fn_1_870BC( (Car *)(racer), 0, (sptr)(racer), 0, 4, 1.0f);
        fn_1_FCFA4(arg0);
    }
}
#pragma opt_dead_assignments reset
/* fzgx:end fn_3_2C290 */

/* fzgx:begin fn_3_1F958 */
struct fn_3_1F958_lbl_1_data_1E5C0 {
 u32 unk_0,unk_4,unk_8; f32 unk_C,unk_10,unk_14;
 u32 unk_18,unk_1C,unk_20,unk_24,unk_28,unk_2C,unk_30;
};
struct fn_3_1F958_lbl_801A66A0 {u32 unk_0;};
struct fn_3_1F958_lbl_1_bss_38460 {uptr pad_0[3]; uptr unk_C;};

static inline f32 uint_float(u32 x, f64 bias) {
 FzgxF64Words v;
 v.w.hi=0x43300000;
 v.w.lo=x;
 return (v.d-bias);
}
#pragma force_active on
/* Preserve the shared retail literal-pool order; volatile keeps these primer reads. */
#pragma section code_type ".fzgxpool"
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_3_1F958_pal_pool_prime1(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.699999988079071f;
}
static const u32 fn_3_1F958_pal_pool_table2[39] = {0xFFFFFF00, 0xFFFF0000, 0xFF000000, 0x0000FF00, 0xFFF200FF, 0xFFFF0000, 0x3EEAAAAB, 0x438E0000, 0x43A48000, 0x42C80000, 0x3F6AAAAB, 0x43B40000, 0x3F0AAAAB, 0x43DF0000, 0x43A60000, 0x43AC8000, 0x43B30000, 0x3ED00000, 0x43C30000, 0x43A58000, 0x42580000, 0x43B38000, 0x43A00000, 0x43B50000, 0x43480000, 0x43A18000, 0x43BE8000, 0x41500000, 0x42EC0000, 0x3C008081, 0x40C00000, 0x40E00000, 0x3E189899, 0x3E048485, 0x43040000, 0x43160000, 0x3F4CCCCD, 0x3E99999A, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_1F958_pal_pool_table2_keep(void) { const u32 *volatile cp; cp = fn_3_1F958_pal_pool_table2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_1F958_pal_pool_prime3(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 4503601774854144.0;
}
static const u32 fn_3_1F958_pal_pool_table4[57] = {0x00004A00, 0x00005400, 0x00003800, 0x00003E00, 0x00003700, 0x00005500, 0x00003000, 0x00003500, 0x00003A00, 0x00004000, 0x00004400, 0x00005000, 0x00003300, 0x00002E00, 0x00003100, 0x00004F00, 0x00003900, 0x00003D00, 0x00004C00, 0x00003F00, 0x00004800, 0x00005200, 0x00004500, 0x00005300, 0x00003C00, 0x00005600, 0x00004300, 0x00004200, 0x00003200, 0x00002F00, 0x00003400, 0x00003600, 0x00004D00, 0x00004600, 0x00004100, 0x00005100, 0x00004E00, 0x00004700, 0x00003B00, 0x00004B00, 0x00004900, 0xFFF200FF, 0xFFFF0000, 0x43BE0000, 0x43A70000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x43F00000, 0x44200000, 0x42780000, 0x3FABABAC, 0x41000000, 0x3E000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_1F958_pal_pool_table4_keep(void) { const u32 *volatile cp; cp = fn_3_1F958_pal_pool_table4; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_1F958_pal_pool_prime5(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 1.0f;
}
static const u32 fn_3_1F958_pal_pool_table6[17] = {0x3F000000, 0x43570000, 0x40400000, 0x43340000, 0x42B40000, 0x43700000, 0x42300000, 0x42B3CCCD, 0x42200000, 0x46800000, 0x47800000, 0x42700000, 0x42A00000, 0x43E60000, 0x3F2AAAAB, 0x3F1B9B9C, 0xC0400000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_1F958_pal_pool_table6_keep(void) { const u32 *volatile cp; cp = fn_3_1F958_pal_pool_table6; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_1F958_pal_pool_prime7(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.0f;
}
static const u32 fn_3_1F958_pal_pool_table8[10] = {0x3F1E9E9F, 0x3F018182, 0x43580000, 0x3E4CCCCD, 0x430C0000, 0x437A0000, 0x43C80000, 0x44098000, 0x3EEEEEEF, 0x43050000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_1F958_pal_pool_table8_keep(void) { const u32 *volatile cp; cp = fn_3_1F958_pal_pool_table8; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_1F958_pal_pool_prime9(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 4503599627370496.0;
}
static const u32 fn_3_1F958_pal_pool_table10[9] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_1F958_pal_pool_table10_keep(void) { const u32 *volatile cp; cp = fn_3_1F958_pal_pool_table10; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_1F958_pal_pool_prime11(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = -0.5f;
    s = 182.04444885253906f;
    s = 10.0f;
}
static const u32 fn_3_1F958_pal_pool_table12[9] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x40700000, 0x40600000, 0x3D4CCCCD};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_1F958_pal_pool_table12_keep(void) { const u32 *volatile cp; cp = fn_3_1F958_pal_pool_table12; }  /* fzgx-allow: S2 pool primer sink */
#pragma section code_type ".text"

#pragma force_active reset
int fn_3_1F958(void) {
 u8 *v25;
 uptr v23;
 s32 v27;
 Obj_3_bss_20 *state;
 s16 v1;
 s32 special;
 u8 *key0;
 u8 *key1;
 u8 *key2;
 u8 *entry;
 struct fn_3_1F958_lbl_1_data_1E5C0 *p_lbl_1_data_1E5C0;
 s32 i;
 s16 v0;
 s32 enabled;
 s32 flag;
 f32 v6;
 f32 v7;
 f32 v8;
 f32 v10;
 f32 v11;
 u32 v12,v13,v14,v15,v16,v17;
 f32 v18;
 u32 v19;
 f32 amount,alpha;
 f32 matrix[12];
 struct fn_3_1F958_lbl_1_data_1E5C0 loc_28;
 void *part1,*part2;
 v0=lbl_3_bss_F0.unk_8;
 v1=lbl_3_bss_F0.unk_6;
 fn_80008BEC((u8 *)&lbl_3_bss_A2468+4,0,12);
 fn_80008BEC((u8 *)&lbl_3_bss_A2468+16,0,12);
 {
  f32 loc_1C[3]={0.0f,10.0f,-5.0f};
  fn_80008BA8((u8 *)&lbl_3_bss_A2468+4,loc_1C,12);
  {
   f32 loc_10[3]={0.0f,0.0f,0.0f};
   fn_80008BA8((u8 *)&lbl_3_bss_A2468+16,loc_10,12);
  }
 }
 fn_8006F038((Vec3 *)((u8 *)&lbl_3_bss_A2468+4),(Vec3 *)((u8 *)&lbl_3_bss_A2468+16),0);
 lbl_8006DCDC();
 v6=0.7f;
 p_lbl_1_data_1E5C0=(struct fn_3_1F958_lbl_1_data_1E5C0 *)&(*(struct fn_3_1F958_lbl_1_data_1E5C0 *)&lbl_1_data_1E5C0);
 v7=p_lbl_1_data_1E5C0->unk_C*v6;
 v8=p_lbl_1_data_1E5C0->unk_10*v6;
 v10=v7-v8;v11=v7+v8;
 loc_28=*p_lbl_1_data_1E5C0;
 loc_28.unk_C=v10;loc_28.unk_10=v11;loc_28.unk_14=p_lbl_1_data_1E5C0->unk_14;
 fn_1_F7870(&loc_28);
 lbl_8006DCA4();
 v18=0.0f;
 lbl_8006E0B4(v18,-0.5f,v18);
 mathutil_mtxA_rotate_x(8192);
 v19=(*(struct fn_3_1F958_lbl_801A66A0 *)&lbl_801A66A0).unk_0;
 mathutil_mtxA_rotate_y((s32)(182.04444885253906f*(360-v19%360)));
 v23=FZGX_MMU_ADDR(*(u32 *)(*(uptr *)((*(struct fn_3_1F958_lbl_1_bss_38460 *)&lbl_1_bss_38460).unk_C+8)));
 v25=(u8 *)(v23+64);
 v27=0;
 while((s16)v27<FZGX_BE16_LOAD((void *)(v23+24))) {
  if((FZGX_BE32_LOAD(v25)&0x20000)!=0) {
   fn_1_56018(1);
   lbl_8006D784((void *)(lbl_801A6D00+96));
   v18=lbl_8006D188(((s32)(182.04444885253906f*((*(struct fn_3_1F958_lbl_801A66A0 *)&lbl_801A66A0).unk_0%180))+0x4000));
   *(f32 *)(lbl_801A6D00+108)=1.0f-v18;
   fn_1_560F0(0,(void *)(lbl_801A6D00+96));
  }
  v27++;v25+=32;
 }
 fn_80072558();
 fn_1_55210((void *)v23);
 lbl_8006DCA4();
 mathutil_mtxA_rotate_x(8192);
 mathutil_mtxA_rotate_y((s32)(182.04444885253906f*((*(struct fn_3_1F958_lbl_801A66A0 *)&lbl_801A66A0).unk_0%360)));
 lbl_8006DB74(matrix);
 state=(Obj_3_bss_20 *)&lbl_3_bss_20;
 entry=(u8 *)&lbl_3_bss_140+v0*0x81C0;
 key0=entry+0x81A4;key1=entry+0x81AC;key2=entry+0x81B4;
 for(i=0;(s16)i<25;i++) {
  if(state->unk_1A==(s16)i) {
   enabled=0;
   amount=lbl_3_bss_18/10.0f;
   flag=0;
   if(((*(u16 *)((*(u8 (*)[])&lbl_1_bss_9F8)+v1*20)>>10)&1)!=0 && (s32)lbl_3_bss_7EC04==0) flag=1;
   special=flag!=0;
   part1=0;part2=0;
   if((*(u32 *)entry&(3U << 30))!=0) enabled=1;
   fn_1_151BDC(0);
   if(enabled==1 && lbl_3_bss_20.unk_0==*key0) fn_1_151BDC(entry);
   if(state->unk_18==0) alpha=amount;
   else if(special) alpha=1.0f;
   else alpha=0.25f;
   fn_1_14DEA4(lbl_3_bss_6DE20+state->unk_1A*STATIC_DISP_SET_STRIDE,&part1,&part2,lbl_3_bss_20848,alpha);
   lbl_8006DAEC();
   fn_1_151BDC(0);
   if(enabled==1 && state->unk_8==*key1) fn_1_151BDC(entry);
   if(state->unk_18==1) alpha=amount;
   else if(special) alpha=1.0f;
   else alpha=0.25f;
   fn_1_14E078(lbl_3_bss_6DE20+state->unk_1C*STATIC_DISP_SET_STRIDE,part1,lbl_3_bss_20848,alpha);
   lbl_8006DB30();
   fn_1_151BDC(0);
   if(enabled==1 && state->unk_10==*key2) fn_1_151BDC(entry);
   if(state->unk_18==2) alpha=amount;
   else if(special) alpha=1.0f;
   else alpha=0.25f;
   fn_1_14E1BC(lbl_3_bss_6DE20+state->unk_1E*STATIC_DISP_SET_STRIDE,part2,lbl_3_bss_20848,alpha);
  }
 }
 if(state->unk_18<3) {
  lbl_8006DBAC((Vec3 *)matrix);fn_80072558();
  fn_1_FCFA4((u8 *)&lbl_3_bss_2C7C0+v0*MACHINE_SLOT_STRIDE);
 }
 return 0;
}
/* fzgx:end fn_3_1F958 */

/* fzgx:begin fn_3_1EFE4 */
/* begin game/main_rel/shadowmap_types.h (deltawave784/fzgx, CC0) */
#ifndef GAME_MAIN_REL_SHADOWMAP_TYPES_H
#define GAME_MAIN_REL_SHADOWMAP_TYPES_H

// Types (and the externs that name them) of shadowmap.c, hoisted out of its prologue so that
// a block can compile standalone and under the prologue. Hand-owned (librarian).








#endif  // GAME_MAIN_REL_SHADOWMAP_TYPES_H

/* end game/main_rel/shadowmap_types.h */




#pragma section code_type ".fzgxpool"
/* Volatile stores preserve the retail shared literal-pool order. */
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_3_1EFE4_pal_pool_prime1(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.699999988079071f;
}
static const u32 fn_3_1EFE4_pal_pool_table2[6] = {0xFFFFFF00, 0xFFFF0000, 0xFF000000, 0x0000FF00, 0xFFF200FF, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_1EFE4_pal_pool_table2_keep(void) { const u32 *volatile cp; cp = fn_3_1EFE4_pal_pool_table2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_1EFE4_pal_pool_prime3(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.4583333432674408f;
    s = 284.0f;
    s = 329.0f;
    s = 100.0f;
    s = 0.9166666865348816f;
    s = 360.0f;
    s = 0.5416666865348816f;
    s = 446.0f;
    s = 332.0f;
    s = 345.0f;
    s = 358.0f;
    s = 0.40625f;
    s = 390.0f;
    s = 331.0f;
}
static const u32 fn_3_1EFE4_pal_pool_table4[1] = {0x42580000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_1EFE4_pal_pool_table4_keep(void) { const u32 *volatile cp; cp = fn_3_1EFE4_pal_pool_table4; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_1EFE4_pal_pool_prime5(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 359.0f;
    s = 320.0f;
    s = 362.0f;
    s = 200.0f;
    s = 323.0f;
    s = 381.0f;
    s = 13.0f;
}
static const u32 fn_3_1EFE4_pal_pool_table6[1] = {0x42EC0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_1EFE4_pal_pool_table6_keep(void) { const u32 *volatile cp; cp = fn_3_1EFE4_pal_pool_table6; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_1EFE4_pal_pool_prime7(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.007843137718737125f;
    s = 6.0f;
    s = 7.0f;
    s = 0.14901961386203766f;
    s = 0.12941177189350128f;
    s = 132.0f;
    s = 150.0f;
    s = 0.800000011920929f;
    s = 0.30000001192092896f;
    d = 4503601774854144.0;
}
static const u32 fn_3_1EFE4_pal_pool_table8[43] = {0x00004A00, 0x00005400, 0x00003800, 0x00003E00, 0x00003700, 0x00005500, 0x00003000, 0x00003500, 0x00003A00, 0x00004000, 0x00004400, 0x00005000, 0x00003300, 0x00002E00, 0x00003100, 0x00004F00, 0x00003900, 0x00003D00, 0x00004C00, 0x00003F00, 0x00004800, 0x00005200, 0x00004500, 0x00005300, 0x00003C00, 0x00005600, 0x00004300, 0x00004200, 0x00003200, 0x00002F00, 0x00003400, 0x00003600, 0x00004D00, 0x00004600, 0x00004100, 0x00005100, 0x00004E00, 0x00004700, 0x00003B00, 0x00004B00, 0x00004900, 0xFFF200FF, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_1EFE4_pal_pool_table8_keep(void) { const u32 *volatile cp; cp = fn_3_1EFE4_pal_pool_table8; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_1EFE4_pal_pool_prime9(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 380.0f;
    s = 334.0f;
}
static const u32 fn_3_1EFE4_pal_pool_table10[6] = {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_1EFE4_pal_pool_table10_keep(void) { const u32 *volatile cp; cp = fn_3_1EFE4_pal_pool_table10; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_1EFE4_pal_pool_prime11(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 480.0f;
    s = 640.0f;
    s = 62.0f;
    s = 1.3411765098571777f;
    s = 8.0f;
    s = 0.125f;
    s = 1.0f;
    s = 0.5f;
    s = 215.0f;
    s = 3.0f;
    s = 180.0f;
    s = 90.0f;
    s = 240.0f;
    s = 44.0f;
    s = 89.9000015258789f;
    s = 40.0f;
    s = 16384.0f;
    s = 65536.0f;
    s = 60.0f;
    s = 80.0f;
    s = 460.0f;
    s = 0.6666666865348816f;
    s = 0.6078431606292725f;
    s = -3.0f;
    s = 0.0f;
    s = 0.6196078658103943f;
    s = 0.5058823823928833f;
    s = 216.0f;
    s = 0.20000000298023224f;
    s = 140.0f;
    s = 250.0f;
    s = 400.0f;
    s = 550.0f;
    s = 0.46666666865348816f;
}
static const u32 fn_3_1EFE4_pal_pool_table12[1] = {0x43050000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_1EFE4_pal_pool_table12_keep(void) { const u32 *volatile cp; cp = fn_3_1EFE4_pal_pool_table12; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_1EFE4_pal_pool_prime13(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 4503599627370496.0;
}
static const u32 fn_3_1EFE4_pal_pool_table14[9] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_1EFE4_pal_pool_table14_keep(void) { const u32 *volatile cp; cp = fn_3_1EFE4_pal_pool_table14; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_1EFE4_pal_pool_prime15(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = -0.5f;
    s = 182.04444885253906f;
    s = 10.0f;
}
#pragma section code_type ".text"

#pragma section code_type ".text"

s32 fn_3_1EFE4(void) {
    struct fn_3_1EFE4_lbl_3_rodata_768 *p_lbl_3_rodata_768;
    struct fn_3_1EFE4_lbl_1_data_1E5C0 *p_lbl_1_data_1E5C0;
    void *v0;
    u32 v1, v2, v3, v4;
    f32 v5, v6, v7;
    f32 v9, v10;
    f32 v17;
    u32 v18;
    s16 v23;
    uptr v24, v25; u32 v26;
    f32 v27;
    u32 v28;
    f32 v30;
    u32 v31;
    f32 v32;
    u32 v33;
    f32 v34;
    u32 v35;
    u32 v38;
    f32 v40;
    u32 v41;
    f32 v43;
    uptr v44;
    s16 part;
    f32 t28;
    struct fn_3_1EFE4_lbl_1_data_1E5C0 loc_20;
    u32 loc_14[3];
    u32 loc_8[3];
    p_lbl_3_rodata_768 = &(*((struct fn_3_1EFE4_lbl_3_rodata_768 *)((f32 *)&lbl_3_rodata_768)));
    v0 = ((u8 *)&lbl_3_bss_7E084 + (*(s16 *)((u8 *)&lbl_3_bss_20 + 0xc2) * 10));
    fn_80008BEC(((u8 *)&lbl_3_bss_A2468 + 4), 0, 12);
    fn_80008BEC(((u8 *)&lbl_3_bss_A2468 + 16), 0, 12);
    {
        fn_3_1EFE4_Sig_fn_8006F038_Vec3 loc_14 = {0.0f, 10.0f, -5.0f};
        fn_80008BA8( (void *)((uptr)((u8 *)&lbl_3_bss_A2468 + 4)), (void *)&loc_14, 12);
    }
    {
        fn_3_1EFE4_Sig_fn_8006F038_Vec3 loc_8 = {0.0f, 0.0f, 0.0f};
        fn_80008BA8( (void *)((uptr)((u8 *)&lbl_3_bss_A2468 + 16)), (void *)&loc_8, 12);
    }
    fn_8006F038( (Vec3 *)((fn_3_1EFE4_Sig_fn_8006F038_Vec3 *)((u8 *)&lbl_3_bss_A2468 + 4)), (Vec3 *)((fn_3_1EFE4_Sig_fn_8006F038_Vec3 *)((u8 *)&lbl_3_bss_A2468 + 16)), 0);
    lbl_8006DCDC();
    v5 = 0.7f;
    p_lbl_1_data_1E5C0 = &(*((struct fn_3_1EFE4_lbl_1_data_1E5C0 *)&lbl_1_data_1E5C0));
    v6 = p_lbl_1_data_1E5C0->unk_C * v5;
    v7 = p_lbl_1_data_1E5C0->unk_10 * v5;
    v9 = v6 - v7;
    v10 = v6 + v7;
    loc_20 = *p_lbl_1_data_1E5C0;
    loc_20.unk_C = v9;
    loc_20.unk_10 = v10;
    loc_20.unk_14 = p_lbl_1_data_1E5C0->unk_14;
    fn_1_F7870(&loc_20);
    lbl_8006DCA4();
    v17 = 0.0f;
    lbl_8006E0B4(v17, -0.5f, v17);
    mathutil_mtxA_rotate_x(8192);
    v18 = (*((struct fn_3_1EFE4_lbl_801A66A0 *)&lbl_801A66A0)).unk_0;
    mathutil_mtxA_rotate_y((s32)(182.04444885253906f * (360 - (v18 % 360))));
    fn_3_1F81C();
    if (lbl_3_bss_7E23C > 0) {
        v23 = *(s16 *)((u8 *)v0 + 2);
        switch (v23) {
        case 0:
            v24 = *(uptr *)((*((struct fn_3_1EFE4_lbl_1_bss_38460 *)&lbl_1_bss_38460)).unk_C + 8);
            v25 = *(u32 *)(v24 + 32);
            fn_1_56018(1);
            lbl_8006D784( (void *)(uptr)((*((struct fn_3_1EFE4_lbl_801A6D00 *)&lbl_801A6D00)).unk_0 + 96));
            v26 = (*((struct fn_3_1EFE4_lbl_801A66A0 *)&lbl_801A66A0)).unk_0;
            v27 = 60.0f;
            *(f32 *)((u8 *)(*((struct fn_3_1EFE4_lbl_801A6D00 *)&lbl_801A6D00)).unk_0 + 108) = (v27 - (f32)(u32)(v26 % 120)) / v27;
            fn_1_560F0(0, (void *)((*((struct fn_3_1EFE4_lbl_801A6D00 *)&lbl_801A6D00)).unk_0 + 96));
            fn_1_56018(1);
            lbl_8006D784( (void *)(uptr)((*((struct fn_3_1EFE4_lbl_801A6D00 *)&lbl_801A6D00)).unk_0 + 96));
            v28 = (*((struct fn_3_1EFE4_lbl_801A66A0 *)&lbl_801A66A0)).unk_0;
            v30 = 3.75f;
            *(f32 *)((u8 *)(*((struct fn_3_1EFE4_lbl_801A6D00 *)&lbl_801A6D00)).unk_0 + 124) = (v30 - (f32)(u32)((v28 % 60) >> 3)) / 3.5f;
            fn_1_560F0(1, (void *)((*((struct fn_3_1EFE4_lbl_801A6D00 *)&lbl_801A6D00)).unk_0 + 96));
            fn_1_56018(1);
            lbl_8006D784( (void *)(uptr)((*((struct fn_3_1EFE4_lbl_801A6D00 *)&lbl_801A6D00)).unk_0 + 96));
            v31 = (*((struct fn_3_1EFE4_lbl_801A66A0 *)&lbl_801A66A0)).unk_0;
            v32 = 60.0f;
            *(f32 *)((u8 *)(*((struct fn_3_1EFE4_lbl_801A6D00 *)&lbl_801A6D00)).unk_0 + 108) = (v32 - (f32)(u32)(v31 % 120)) / v32;
            fn_1_560F0(2, (void *)((*((struct fn_3_1EFE4_lbl_801A6D00 *)&lbl_801A6D00)).unk_0 + 96));
            fn_1_56018(1);
            lbl_8006D784( (void *)(uptr)((*((struct fn_3_1EFE4_lbl_801A6D00 *)&lbl_801A6D00)).unk_0 + 96));
            v33 = (*((struct fn_3_1EFE4_lbl_801A66A0 *)&lbl_801A66A0)).unk_0;
            v34 = 60.0f;
            *(f32 *)((u8 *)(*((struct fn_3_1EFE4_lbl_801A6D00 *)&lbl_801A6D00)).unk_0 + 108) = -((v34 - (f32)(u32)(v33 % 120)) / v34);
            fn_1_560F0(3, (void *)((*((struct fn_3_1EFE4_lbl_801A6D00 *)&lbl_801A6D00)).unk_0 + 96));
            lbl_8006DCA4();
            mathutil_mtxA_rotate_x(8192);
            v35 = (*((struct fn_3_1EFE4_lbl_801A66A0 *)&lbl_801A66A0)).unk_0;
            mathutil_mtxA_rotate_y((s32)(182.04444885253906f * (v35 % 360)));
            lbl_8006E14C(0.5f);
            v38 = (*((struct fn_3_1EFE4_lbl_801A66A0 *)&lbl_801A66A0)).unk_0 << 2;
            v40 = 182.04444885253906f;
            t28 = lbl_8006D188((v40 * (v38 % 360)));
            t28 = 0.2f * t28;
            lbl_8006E0B4(0.0f, t28, 0.0f);
            fn_80072558();
            fn_1_55210( (void *)((Sig_fn_1_55210_Fn55210Arg *)FZGX_MMU_ADDR(v25)));
            break;
        case 1:
            lbl_8006DCA4();
            mathutil_mtxA_rotate_x(8192);
            fn_1_7B558(1, 1, 210, 17, 208, 208, 1.0f);
            break;
        case 2:
            lbl_8006DCA4();
            mathutil_mtxA_rotate_x(8192);
            v41 = (*((struct fn_3_1EFE4_lbl_801A66A0 *)&lbl_801A66A0)).unk_0;
            v43 = 182.04444885253906f;
            mathutil_mtxA_rotate_y((s32)(v43 * (v41 % 360)));
            fn_80072558();
            part = fn_1_F22E4(*(s16 *)((u8 *)v0 + 8));
            v44 = lbl_3_bss_20854.unk_0 + part * CUSTOMIZE_ENTRY_SIZE;
            if (part < 0 || part > 40)
                v44 = 0;
            if (v44 == 0)
                return 0;
            fn_1_870BC( (Car *)(v44), 1, (sptr)(v44), 0, 4, 0.5f);
            break;
        case 3:
            lbl_8006DCA4();
            mathutil_mtxA_rotate_x(8192);
            mathutil_mtxA_rotate_y(32768);
            v38 = (*((struct fn_3_1EFE4_lbl_801A66A0 *)&lbl_801A66A0)).unk_0 << 2;
            t28 = lbl_8006D188((182.04444885253906f * (v38 % 360)));
            t28 = 0.05f * t28;
            lbl_8006E14C(1.0f + t28);
            lbl_8006E14C(0.5f);
            v38 = (*((struct fn_3_1EFE4_lbl_801A66A0 *)&lbl_801A66A0)).unk_0 << 2;
            t28 = lbl_8006D188((182.04444885253906f * (v38 % 360)));
            t28 = 0.2f * t28;
            lbl_8006E0B4(0.0f, t28, 0.0f);
            fn_80072558();
            fn_1_55210( (void *)((Sig_fn_1_55210_Fn55210Arg *)FZGX_MMU_ADDR(*(u32 *)((u8 *)*(uptr *)((*((struct fn_3_1EFE4_lbl_1_bss_38460 *)&lbl_1_bss_38460)).unk_C + 8) + 16))));
            lbl_8006DCA4();
            mathutil_mtxA_rotate_x(8192);
            v38 = (*((struct fn_3_1EFE4_lbl_801A66A0 *)&lbl_801A66A0)).unk_0 * 3;
            mathutil_mtxA_rotate_y((s32)(182.04444885253906f * (v38 % 360)));
            lbl_8006E14C(0.5f);
            fn_80072558();
            fn_1_553C4( (void *)((Sig_fn_1_553C4_Fn1_553C4Input *)FZGX_MMU_ADDR(*(u32 *)((u8 *)*(uptr *)((*((struct fn_3_1EFE4_lbl_1_bss_38460 *)&lbl_1_bss_38460)).unk_C + 8) + 24))), 1);
            break;
        }
    }
    return 0;
}
/* fzgx:end fn_3_1EFE4 */

/* fzgx:begin fn_3_24BC0 */
struct fn_3_24BC0_Copy88 { u32 a[18]; void *pixels; void *secondary; void (*callback)(void); u32 unk_54; };
struct fn_3_24BC0_Copy176 { u32 a[44]; };

#pragma section code_type ".fzgxpool"
const u32 fn_3_24BC0__fzgx_pool_lbl_3_rodata_768[40] = {0x3F333333, 0xFFFFFF00, 0xFFFF0000, 0xFF000000, 0x0000FF00, 0xFFF200FF, 0xFFFF0000, 0x3EEAAAAB, 0x438E0000, 0x43A48000, 0x42C80000, 0x3F6AAAAB, 0x43B40000, 0x3F0AAAAB, 0x43DF0000, 0x43A60000, 0x43AC8000, 0x43B30000, 0x3ED00000, 0x43C30000, 0x43A58000, 0x42580000, 0x43B38000, 0x43A00000, 0x43B50000, 0x43480000, 0x43A18000, 0x43BE8000, 0x41500000, 0x42EC0000, 0x3C008081, 0x40C00000, 0x40E00000, 0x3E189899, 0x3E048485, 0x43040000, 0x43160000, 0x3F4CCCCD, 0x3E99999A, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_24BC0_pal_pool_prime2(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 4503601774854144.0;
}
static const u32 fn_3_24BC0_pal_pool_table3[57] = {0x00004A00, 0x00005400, 0x00003800, 0x00003E00, 0x00003700, 0x00005500, 0x00003000, 0x00003500, 0x00003A00, 0x00004000, 0x00004400, 0x00005000, 0x00003300, 0x00002E00, 0x00003100, 0x00004F00, 0x00003900, 0x00003D00, 0x00004C00, 0x00003F00, 0x00004800, 0x00005200, 0x00004500, 0x00005300, 0x00003C00, 0x00005600, 0x00004300, 0x00004200, 0x00003200, 0x00002F00, 0x00003400, 0x00003600, 0x00004D00, 0x00004600, 0x00004100, 0x00005100, 0x00004E00, 0x00004700, 0x00003B00, 0x00004B00, 0x00004900, 0xFFF200FF, 0xFFFF0000, 0x43BE0000, 0x43A70000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x43F00000, 0x44200000, 0x42780000, 0x3FABABAC, 0x41000000, 0x3E000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_24BC0_pal_pool_table3_keep(void) { const u32 *volatile cp; cp = fn_3_24BC0_pal_pool_table3; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_24BC0_pal_pool_prime4(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 1.0f;
}
static const u32 fn_3_24BC0_pal_pool_table5[138] = {0x3F000000, 0x43570000, 0x40400000, 0x43340000, 0x42B40000, 0x43700000, 0x42300000, 0x42B3CCCD, 0x42200000, 0x46800000, 0x47800000, 0x42700000, 0x42A00000, 0x43E60000, 0x3F2AAAAB, 0x3F1B9B9C, 0xC0400000, 0x00000000, 0x3F1E9E9F, 0x3F018182, 0x43580000, 0x3E4CCCCD, 0x430C0000, 0x437A0000, 0x43C80000, 0x44098000, 0x3EEEEEEF, 0x43050000, 0x43300000, 0x00000000, 0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0xBF000000, 0x43360B61, 0x41200000, 0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x40700000, 0x40600000, 0x3D4CCCCD, 0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x3E800000, 0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x40612121, 0x410CB4B5, 0x4128D8D9, 0x439D8000, 0x40000000, 0x3FA66666, 0x3F19999A, 0x3F20A0A1, 0x3F40C0C1, 0x40666666, 0x41100000, 0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000003, 0x00020001, 0x00000001, 0x00020003, 0x00000000, 0x40A00000, 0xC1700000, 0x00000000, 0x00000000, 0x00000000, 0x40A6C6C7, 0x00000000, 0x00000000, 0xBE58D8D9, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00FFFF00, 0x00FFFF00, 0x00FF0000, 0x00FF0000, 0x00FF0000, 0x00FF0000, 0xFFFF0000, 0x43850000, 0x42F00000, 0x4408C000, 0x432D0000, 0x41B80000, 0x435F0000, 0x43808000, 0x43C58000, 0x41A00000, 0x42DE0000, 0x41400000, 0x42878000, 0x40200000, 0x3EB33333, 0x3E19999A, 0x41300000, 0x41800000, 0x00FFFF00, 0x00FFFF00, 0x00FF0000, 0x00FF0000, 0x438F0000, 0x43190000, 0x438A8000, 0x42920000, 0xC28E0000, 0x432C0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_24BC0_pal_pool_table5_keep(void) { const u32 *volatile cp; cp = fn_3_24BC0_pal_pool_table5; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_24BC0_pal_pool_prime6(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 63.0f;
}
static const u32 fn_3_24BC0_pal_pool_table7[33] = {0x40800000, 0x41C00000, 0x40A00000, 0x00170018, 0x0019001F, 0xFFFFFF00, 0xFFFF0000, 0x3DCCCCCD, 0x42FE0000, 0xC0000000, 0x41700000, 0x42C60000, 0x3ED55555, 0x19FF1900, 0x19FF1900, 0x19FF1900, 0x00FFFF00, 0x00FFFF00, 0xFFFF0000, 0x43210000, 0x438B0000, 0x43380000, 0x423C0000, 0x43450000, 0x43868000, 0x42480000, 0x43350000, 0x43180000, 0x43948000, 0x42090000, 0x42180000, 0x43460000, 0x438A0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_24BC0_pal_pool_table7_keep(void) { const u32 *volatile cp; cp = fn_3_24BC0_pal_pool_table7; }  /* fzgx-allow: S2 pool primer sink */
const u32 fn_3_24BC0__fzgx_pool_pool_424[1] = {0x00FFFF00};  /* fzgx-allow: A1 retail pool bytes */
const u32 fn_3_24BC0__fzgx_pool_pool_428[1] = {0x00FFFF00};  /* fzgx-allow: A1 retail pool bytes */
const u32 fn_3_24BC0__fzgx_pool_pool_42c[1] = {0x00FFFF00};  /* fzgx-allow: A1 retail pool bytes */
const u32 fn_3_24BC0__fzgx_pool_pool_430[1] = {0x00FFFF00};  /* fzgx-allow: A1 retail pool bytes */
const struct fn_3_24BC0_Copy176 fn_3_24BC0__fzgx_pool_pool_434 = {{0x00006500,0x00006D00,0x00008000,0x00005800,0x00006900,0x00007500,0x00006400,0x00007400,0x00006300,0x00006C00,0x00005A00,0x00006E00,0x00008200,0x00006B00,0x00007900,0x00006800,0x00006A00,0x00005900,0x00006F00,0x00005700,0x00007200,0x00007E00,0x00007300,0x00007100,0x00005B00,0x00008100,0x00006200,0x00007A00,0x00005D00,0x00007C00,0x00005C00,0x00006100,0x00006000,0x00005E00,0x00007F00,0x00005F00,0x00007700,0x00007000,0x00007600,0x00007800,0x00007D00,0x00006700,0x00007B00,0x00006600}};
const u32 fn_3_24BC0__fzgx_pool_pool_4e4[1] = {0x00FFFF00};  /* fzgx-allow: A1 retail pool bytes */
const u32 fn_3_24BC0__fzgx_pool_pool_4e8[1] = {0x00FFFF00};  /* fzgx-allow: A1 retail pool bytes */
const u32 fn_3_24BC0__fzgx_pool_pool_4ec[1] = {0x00FFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_24BC0_pal_pool_prime15(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.75f;
    s = 37.0f;
    s = 74.0f;
    s = 26.0f;
    s = 70.0f;
}
#pragma section code_type ".text"

#pragma section code_type ".text"


#define PF(n) (*(f32 *)&packet.a[(n)/4])
#define PW(n) (packet.a[(n)/4])
#define RF(n) (*(f32 *)(p_lbl_3_rodata_768+(n)))
#define RW(n) (*(u32 *)(p_lbl_3_rodata_768+(n)))

static inline f32 fn_3_24BC0_float(s16 value) { return value; }

static inline s32 fn_3_24BC0_number(s16 arg) {
    return arg==30 ? 0 : (arg>30 ? arg : arg+1);
}

static inline void fn_3_24BC0_digits(FontDrawPacket *packet, u32 code, s32 number, int tens) {
    s16 digit = tens ? number/10 : number%10;
    fn_1_5158C(packet, code, (digit%10), (digit/10));
}

void fn_3_24BC0(s16 arg0, u32 arg1, u32 arg2, u32 arg3, f32 arg4, f32 arg5, f32 arg6) {
    u8 *p_lbl_3_rodata_768;
    s32 number;
    s16 digit;
    s16 i;
    f32 y;
    f32 ratio;
    u32 color;
    char buffer[64];
    struct fn_3_24BC0_Copy88 packet;
    struct fn_3_24BC0_Copy176 table;
    p_lbl_3_rodata_768 = (u8 *)&fn_3_24BC0__fzgx_pool_lbl_3_rodata_768;
    packet = *(struct fn_3_24BC0_Copy88 *)&lbl_1_rodata_26F8;
    PW(0)=0x8919;
    PF(4)=(s16)arg1; PF(8)=(s16)arg2; PF(12)=(s16)arg3;
    PF(0x2c)=arg4; PW(0x30)=0x0400000f; packet.callback=fn_3_2406C;
    PW(0x38)=fn_3_24BC0__fzgx_pool_pool_424[0]; PF(0x10)*=arg5; PF(0x14)*=arg5;
    fn_1_4F734((FontDrawPacket *)&packet);
    packet = *(struct fn_3_24BC0_Copy88 *)&lbl_1_rodata_26F8;
    PW(0)=0x8919;
    PF(4)=(s16)arg1; PF(8)=(s16)arg2; PF(12)=(s16)arg3;
    PF(0x2c)=arg4; PW(0x30)=0x0408000d; packet.callback=fn_3_2406C;
    PW(0x38)=fn_3_24BC0__fzgx_pool_pool_428[0]; PF(0x10)*=arg5; PF(0x14)*=arg5;
    fn_1_4F734((FontDrawPacket *)&packet);
    packet = *(struct fn_3_24BC0_Copy88 *)&lbl_1_rodata_26F8;
    PW(0)=0x8919;
    PF(4)=(s16)arg1; PF(8)=(s16)arg2; PF(12)=(s16)arg3;
    PF(0x2c)=arg4; PW(0x30)=0x04100007; packet.callback=fn_3_2406C;
    PW(0x38)=fn_3_24BC0__fzgx_pool_pool_42c[0]; PF(0x10)*=arg5; PF(0x14)*=arg5;
    fn_1_4F734((FontDrawPacket *)&packet);
    packet = *(struct fn_3_24BC0_Copy88 *)&lbl_1_rodata_26F8;
    PW(0)=0x8919;
    PF(4)=(s16)arg1; PF(8)=(s16)arg2; PF(12)=(s16)arg3;
    PF(0x2c)=arg4; PW(0x30)=0x04180005; packet.callback=fn_3_2406C;
    PW(0x38)=fn_3_24BC0__fzgx_pool_pool_430[0]; PF(0x10)*=arg5; PF(0x14)*=arg5;
    fn_1_4F734((FontDrawPacket *)&packet);
    table = fn_3_24BC0__fzgx_pool_pool_434;
    packet = *(struct fn_3_24BC0_Copy88 *)&lbl_1_rodata_26F8;
    PW(0)=table.a[fn_1_12C930(arg0)];
    PF(4)=(s16)arg1; PF(8)=(s16)arg2; PF(12)=(s16)arg3-1;
    PF(0x2c)=arg4; PW(0x30)=0x0400000a; packet.callback=fn_3_2406C;
    PF(0x10)*=0.75f; PF(0x14)*=0.75f;
    PF(0x10)*=arg6; PF(0x14)*=arg6;
    fn_1_4F734((FontDrawPacket *)&packet);
    number=fn_3_24BC0_number(arg0);
    packet = *(struct fn_3_24BC0_Copy88 *)&lbl_1_rodata_26F8;
    PW(0)=0x891a;
    PF(4)=fn_3_24BC0_float(arg1)-(37.0f*arg5);
    y=fn_3_24BC0_float(arg2)-(74.0f*arg5);
    PF(8)=y; PF(12)=fn_3_24BC0_float(arg3);
    PF(0x2c)=arg4; PW(0x30)=0x04000005; packet.callback=fn_3_2406C;
    PW(0x38)=fn_3_24BC0__fzgx_pool_pool_4e4[0]; PF(0x10)*=arg5; PF(0x14)*=arg5;
    fn_1_51564(0,0,12,16,10,1);
    fn_3_24BC0_digits((FontDrawPacket *)&packet,PW(0),number,1);
    fn_1_4F734((FontDrawPacket *)&packet);
    number=fn_3_24BC0_number(arg0);
    packet = *(struct fn_3_24BC0_Copy88 *)&lbl_1_rodata_26F8;
    PW(0)=0x891a;
    PF(4)=(s16)arg1-(26.0f*arg5); PF(8)=y; PF(12)=(s16)arg3;
    PF(0x2c)=arg4; PW(0x30)=0x04000005; packet.callback=fn_3_2406C;
    PW(0x38)=fn_3_24BC0__fzgx_pool_pool_4e8[0]; PF(0x10)*=arg5; PF(0x14)*=arg5;
    fn_1_51564(0,0,12,16,10,1);
    fn_3_24BC0_digits((FontDrawPacket *)&packet,PW(0),number,0);
    fn_1_4F734((FontDrawPacket *)&packet);
    if (lbl_1_bss_962 != 93) {
        fn_1_49410(); fn_1_494DC(9); fn_1_495C8(1);
        fn_1_496FC((s16)arg1,(s16)arg2+(63.0f*arg5));
        fn_1_4954C((s16)arg3);
        fn_1_4962C(); fn_1_495A0(arg4);
        color=fn_3_24BC0__fzgx_pool_pool_4ec[0]; fn_1_49514(FONT_COLOR_WORD_AT(&color)); fn_1_49738((void *)fn_3_2406C);
        for(i=0;i<strlen(lbl_1_data_212A8[fn_1_12C930(arg0)]);i++) {
            if ((u8)lbl_1_data_212A8[fn_1_12C930(arg0)][i]=='&') buffer[i]='_';
            else if ((u8)lbl_1_data_212A8[fn_1_12C930(arg0)][i]==0x8145U) buffer[i]='^';
            else if ((u8)lbl_1_data_212A8[fn_1_12C930(arg0)][i]=='-') buffer[i]='\\';
            else if ((u8)lbl_1_data_212A8[fn_1_12C930(arg0)][i]=='.') buffer[i]='[';
            else buffer[i]=lbl_1_data_212A8[fn_1_12C930(arg0)][i];
        }
        buffer[i]=0;
        ratio=70.0f/fn_1_4B040(buffer);
        if (ratio<1.0f) ratio=70.0f/fn_1_4B040(buffer); else ratio=1.0f;
        fn_1_4955C(ratio,1.0f);
        fn_1_4AE0C((const char *)&lbl_3_data_4B70,buffer);
    }
}
#undef PF
#undef PW
#undef RF
#undef RW
/* fzgx:end fn_3_24BC0 */

/* fzgx:begin fn_3_26A34 */
/* Primer: reproduces the TU literal pool (lbl_3_rodata_768) up to 0x54C, where this
   function's own aggregate initializers start. */
#pragma section code_type ".fzgxpool"
#pragma section code_type ".fzgxpool"
static const u32 fn_3_26A34_pal_pool_table1[40] = {0x3F333333, 0xFFFFFF00, 0xFFFF0000, 0xFF000000, 0x0000FF00, 0xFFF200FF, 0xFFFF0000, 0x3EEAAAAB, 0x438E0000, 0x43A48000, 0x42C80000, 0x3F6AAAAB, 0x43B40000, 0x3F0AAAAB, 0x43DF0000, 0x43A60000, 0x43AC8000, 0x43B30000, 0x3ED00000, 0x43C30000, 0x43A58000, 0x42580000, 0x43B38000, 0x43A00000, 0x43B50000, 0x43480000, 0x43A18000, 0x43BE8000, 0x41500000, 0x42EC0000, 0x3C008081, 0x40C00000, 0x40E00000, 0x3E189899, 0x3E048485, 0x43040000, 0x43160000, 0x3F4CCCCD, 0x3E99999A, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_26A34_pal_pool_table1_keep(void) { const u32 *volatile cp; cp = fn_3_26A34_pal_pool_table1; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_26A34_pal_pool_prime2(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 4503601774854144.0;
}
static const u32 fn_3_26A34_pal_pool_table3[55] = {0x00004A00, 0x00005400, 0x00003800, 0x00003E00, 0x00003700, 0x00005500, 0x00003000, 0x00003500, 0x00003A00, 0x00004000, 0x00004400, 0x00005000, 0x00003300, 0x00002E00, 0x00003100, 0x00004F00, 0x00003900, 0x00003D00, 0x00004C00, 0x00003F00, 0x00004800, 0x00005200, 0x00004500, 0x00005300, 0x00003C00, 0x00005600, 0x00004300, 0x00004200, 0x00003200, 0x00002F00, 0x00003400, 0x00003600, 0x00004D00, 0x00004600, 0x00004100, 0x00005100, 0x00004E00, 0x00004700, 0x00003B00, 0x00004B00, 0x00004900, 0xFFF200FF, 0xFFFF0000, 0x43BE0000, 0x43A70000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x43F00000, 0x44200000, 0x42780000, 0x3FABABAC};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_26A34_pal_pool_table3_keep(void) { const u32 *volatile cp; cp = fn_3_26A34_pal_pool_table3; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_26A34_pal_pool_prime4(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 8.0f;
}
static const u32 fn_3_26A34_pal_pool_table5[1] = {0x3E000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_26A34_pal_pool_table5_keep(void) { const u32 *volatile cp; cp = fn_3_26A34_pal_pool_table5; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_26A34_pal_pool_prime6(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 1.0f;
    s = 0.5f;
}
static const u32 fn_3_26A34_pal_pool_table7[1] = {0x43570000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_26A34_pal_pool_table7_keep(void) { const u32 *volatile cp; cp = fn_3_26A34_pal_pool_table7; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_26A34_pal_pool_prime8(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 3.0f;
}
static const u32 fn_3_26A34_pal_pool_table9[5] = {0x43340000, 0x42B40000, 0x43700000, 0x42300000, 0x42B3CCCD};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_26A34_pal_pool_table9_keep(void) { const u32 *volatile cp; cp = fn_3_26A34_pal_pool_table9; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_26A34_pal_pool_prime10(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 40.0f;
    s = 16384.0f;
    s = 65536.0f;
    s = 60.0f;
    s = 80.0f;
}
static const u32 fn_3_26A34_pal_pool_table11[4] = {0x43E60000, 0x3F2AAAAB, 0x3F1B9B9C, 0xC0400000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_26A34_pal_pool_table11_keep(void) { const u32 *volatile cp; cp = fn_3_26A34_pal_pool_table11; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_26A34_pal_pool_prime12(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.0f;
}
static const u32 fn_3_26A34_pal_pool_table13[10] = {0x3F1E9E9F, 0x3F018182, 0x43580000, 0x3E4CCCCD, 0x430C0000, 0x437A0000, 0x43C80000, 0x44098000, 0x3EEEEEEF, 0x43050000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_26A34_pal_pool_table13_keep(void) { const u32 *volatile cp; cp = fn_3_26A34_pal_pool_table13; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_26A34_pal_pool_prime14(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 4503599627370496.0;
}
static const u32 fn_3_26A34_pal_pool_table15[91] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0xBF000000, 0x43360B61, 0x41200000, 0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x40700000, 0x40600000, 0x3D4CCCCD, 0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x3E800000, 0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x40612121, 0x410CB4B5, 0x4128D8D9, 0x439D8000, 0x40000000, 0x3FA66666, 0x3F19999A, 0x3F20A0A1, 0x3F40C0C1, 0x40666666, 0x41100000, 0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000003, 0x00020001, 0x00000001, 0x00020003, 0x00000000, 0x40A00000, 0xC1700000, 0x00000000, 0x00000000, 0x00000000, 0x40A6C6C7, 0x00000000, 0x00000000, 0xBE58D8D9, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00FFFF00, 0x00FFFF00, 0x00FF0000, 0x00FF0000, 0x00FF0000, 0x00FF0000, 0xFFFF0000, 0x43850000, 0x42F00000, 0x4408C000, 0x432D0000, 0x41B80000, 0x435F0000, 0x43808000, 0x43C58000, 0x41A00000, 0x42DE0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_26A34_pal_pool_table15_keep(void) { const u32 *volatile cp; cp = fn_3_26A34_pal_pool_table15; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_26A34_pal_pool_prime16(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 12.0f;
}
static const u32 fn_3_26A34_pal_pool_table17[1] = {0x42878000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_26A34_pal_pool_table17_keep(void) { const u32 *volatile cp; cp = fn_3_26A34_pal_pool_table17; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_26A34_pal_pool_prime18(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 2.5f;
    s = 0.3499999940395355f;
    s = 0.15000000596046448f;
}
static const u32 fn_3_26A34_pal_pool_table19[11] = {0x41300000, 0x41800000, 0x00FFFF00, 0x00FFFF00, 0x00FF0000, 0x00FF0000, 0x438F0000, 0x43190000, 0x438A8000, 0x42920000, 0xC28E0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_26A34_pal_pool_table19_keep(void) { const u32 *volatile cp; cp = fn_3_26A34_pal_pool_table19; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_26A34_pal_pool_prime20(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 172.0f;
}
static const u32 fn_3_26A34_pal_pool_table21[21] = {0x427C0000, 0x40800000, 0x41C00000, 0x40A00000, 0x00170018, 0x0019001F, 0xFFFFFF00, 0xFFFF0000, 0x3DCCCCCD, 0x42FE0000, 0xC0000000, 0x41700000, 0x42C60000, 0x3ED55555, 0x19FF1900, 0x19FF1900, 0x19FF1900, 0x00FFFF00, 0x00FFFF00, 0xFFFF0000, 0x43210000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_26A34_pal_pool_table21_keep(void) { const u32 *volatile cp; cp = fn_3_26A34_pal_pool_table21; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_26A34_pal_pool_prime22(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 278.0f;
}
static const u32 fn_3_26A34_pal_pool_table23[8] = {0x43380000, 0x423C0000, 0x43450000, 0x43868000, 0x42480000, 0x43350000, 0x43180000, 0x43948000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_26A34_pal_pool_table23_keep(void) { const u32 *volatile cp; cp = fn_3_26A34_pal_pool_table23; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_26A34_pal_pool_prime24(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 34.25f;
}
static const u32 fn_3_26A34_pal_pool_table25[73] = {0x42180000, 0x43460000, 0x438A0000, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00006500, 0x00006D00, 0x00008000, 0x00005800, 0x00006900, 0x00007500, 0x00006400, 0x00007400, 0x00006300, 0x00006C00, 0x00005A00, 0x00006E00, 0x00008200, 0x00006B00, 0x00007900, 0x00006800, 0x00006A00, 0x00005900, 0x00006F00, 0x00005700, 0x00007200, 0x00007E00, 0x00007300, 0x00007100, 0x00005B00, 0x00008100, 0x00006200, 0x00007A00, 0x00005D00, 0x00007C00, 0x00005C00, 0x00006100, 0x00006000, 0x00005E00, 0x00007F00, 0x00005F00, 0x00007700, 0x00007000, 0x00007600, 0x00007800, 0x00007D00, 0x00006700, 0x00007B00, 0x00006600, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x3F400000, 0x42140000, 0x42940000, 0x41D00000, 0x428C0000, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x43130000, 0x439E8000, 0x42F40000, 0x431C0000, 0x43980000, 0x44160000, 0x3DCCCCD0, 0x3EAE147A, 0xC2CC0000, 0x42CC0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_26A34_pal_pool_table25_keep(void) { const u32 *volatile cp; cp = fn_3_26A34_pal_pool_table25; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_26A34_pal_pool_prime26(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.8999999761581421f;
}
const u32 fn_3_26A34__fzgx_pool_table27[3] = {0x3F28F5C3, 0x42BE0000, 0x42A80000};  /* fzgx-allow: A1 retail pool bytes */
#pragma section code_type ".text"
  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_26A34_fzgx_pool_keep27(void) { const u32 *volatile cp; cp = fn_3_26A34__fzgx_pool_table27; }  /* fzgx-allow: S2 pool primer sink */
#pragma section code_type ".text"

typedef struct fn_3_26A34_Rgba {
    u8 r, g, b, a;
} fn_3_26A34_Rgba;


void fn_3_26A34(s16 x, s16 y, s16 z) {
    FontDrawPacket pkt;
    u32 color;
    s16 i;
    u32 obj;
    f32 depth2;
    f32 depth;
    u32 value;

    depth = z - 10;
    obj = *(u32 *)((u8 *)&lbl_3_bss_20 + (lbl_3_bss_20.unk_18 << 3) +
                   (((s16 *)((u8 *)&lbl_3_bss_20 + 0xC6))[lbl_3_bss_20.unk_18] << 2) + 4);

    pkt = *(FontDrawPacket *)(*(u8 (*)[])&lbl_1_rodata_26F8);
    pkt.image = 0x8904;
    pkt.x = x;
    pkt.y = y;
    pkt.z = z;
    pkt.flags = 10;
    fn_1_50190(&pkt, 278.0f, 116.0f, 8.0f, 8.0f, 30.0f, 8.0f);

    pkt = *(FontDrawPacket *)(*(u8 (*)[])&lbl_1_rodata_26F8);
    pkt.image = 0x8910;
    pkt.x = 34.0f;
    pkt.y = 195.0f;
    pkt.z = z - 10;
    pkt.scale_y *= 0.9f;
    fn_1_4F734(&pkt);

    pkt = *(FontDrawPacket *)(*(u8 (*)[])&lbl_1_rodata_26F8);
    pkt.image = 0x8912;
    pkt.x = 270.0f;
    pkt.y = 202.0f;
    pkt.z = depth;
    pkt.flags = 10;
    fn_1_50164(&pkt, 40.0f, 14.0f, 3.0f, 3.0f);

    pkt = *(FontDrawPacket *)(*(u8 (*)[])&lbl_1_rodata_26F8);
    depth2 = 1.0f + depth;
    pkt.image = 0x12;
    pkt.x = 270.0f;
    pkt.y = 202.0f;
    pkt.z = depth2;
    pkt.color[0] = fn_1_151E20(obj, 0);
    pkt.color[1] = fn_1_151E20(obj, 1);
    pkt.color[2] = fn_1_151E20(obj, 2);
    pkt.flags = 10;
    fn_1_50164(&pkt, 40.0f, 14.0f, 3.0f, 3.0f);

    for (i = 0; i < 3; i++) {
        value = fn_1_151E20(obj, i);
        {
        s16 names[3] = {35, 36, 37};

        pkt = *(FontDrawPacket *)(*(u8 (*)[])&lbl_1_rodata_26F8);
        pkt.image = 0x8912;
        pkt.x = 204.0f;
        pkt.y = i * 24 + 238;
        pkt.z = depth;
        pkt.flags = 10;
        fn_1_50164(&pkt, 172.0f, 12.0f, 3.0f, 3.0f);

        pkt = *(FontDrawPacket *)(*(u8 (*)[])&lbl_1_rodata_26F8);
        pkt.image = 0x12;
        pkt.x = 204.0f;
        pkt.y = i * 24 + 238;
        pkt.z = depth2;
        pkt.flags = 0x400000A;
        pkt.alpha = 0.0f;
        pkt.scale_x *= 21.5f;
        pkt.scale_y *= 1.5f;
        pkt.color[0] = fn_1_151E20(obj, 0);
        pkt.color[1] = fn_1_151E20(obj, 1);
        pkt.color[2] = fn_1_151E20(obj, 2);
        pkt.color[3] = 255;
        fn_1_151E74(&color, 0, pkt.color[0]);
        fn_1_151E74(&color, 1, pkt.color[1]);
        fn_1_151E74(&color, 2, pkt.color[2]);
        switch (i) {
        case 0:
            pkt.color[0] = 0;
            fn_1_151E74(&color, 0, 255);
            break;
        case 1:
            pkt.color[1] = 0;
            fn_1_151E74(&color, 1, 255);
            break;
        case 2:
            pkt.color[2] = 0;
            fn_1_151E74(&color, 2, 255);
            break;
        }
        fn_80008BA8(&pkt.unk_54, &color, 4);
        pkt.vertex_callback = (void (*)(const FontDrawPacket *, FontVertex *))fn_3_268D0;
        fn_1_4F734(&pkt);

        fn_1_49410();
        fn_1_495FC();
        fn_1_495B0(0x80000000);
        fn_1_4965C(2);
        fn_1_4955C(0.5f, 0.5f);
        fn_1_496FC(48.0f, i * 24 + 232);
        fn_1_4954C(depth);
        {
            fn_3_26A34_Rgba white = {255, 255, 255, 0};
            fn_1_49514(FONT_COLOR_BYTES_AT((u32 *)&white));
        }
        if (i == *(s16 *)((u8 *)&lbl_3_bss_20 + 0xCC)) {
            fn_3_26A34_Rgba yellow = {255, 255, 0, 0};
            fn_1_49514(FONT_COLOR_BYTES_AT((u32 *)&yellow));
        }
        fn_1_4AE0C((const char *)fn_3_2B750(names[i], lbl_3_bss_F0.unk_A));
        fn_1_4AE0C((const char *)(*(u8 (*)[])&lbl_3_data_4BA0), value);

        {
        fn_3_26A34_Rgba bar = {255, 242, 0, 0};
        pkt = *(FontDrawPacket *)(*(u8 (*)[])&lbl_1_rodata_26F8);
        pkt.image = 0x8911;
        pkt.x = 117.0f + 166.0f * value / 255.0f;
        pkt.y = i * 24 + 244;
        pkt.z = depth;
        *(fn_3_26A34_Rgba *)pkt.color = bar;
        fn_1_4F734(&pkt);
        }

        if (i == *(s16 *)((u8 *)&lbl_3_bss_20 + 0xCC)) {
            pkt = *(FontDrawPacket *)(*(u8 (*)[])&lbl_1_rodata_26F8);
            pkt.image = 0x891E;
            pkt.x = 29.0f;
            pkt.y = i * 24 + 228;
            pkt.z = z - 1;
            pkt.color[0] = 40.0f + 40.0f * lbl_8006D188(16384.0f + 65536.0f * (lbl_801A66A8 % 60) / 60.0f);
            pkt.color[1] = 80.0f + 80.0f * lbl_8006D188(16384.0f + 65536.0f * (lbl_801A66A8 % 60) / 60.0f);
            pkt.color[2] = 80.0f + 80.0f * lbl_8006D188(16384.0f + 65536.0f * (lbl_801A66A8 % 60) / 60.0f);
            pkt.scale_x = 34.25f;
            pkt.scale_y = 2.5f;
            pkt.alpha = 0.35f + 0.15f * lbl_8006D188(16384.0f + 65536.0f * (lbl_801A66A8 % 60) / 60.0f);
            fn_1_4F734(&pkt);
        }
        }
    }
}
/* fzgx:end fn_3_26A34 */

/* fzgx:begin fn_3_255DC */
#pragma section code_type ".fzgxpool"
#pragma section code_type ".fzgxpool"
static const u32 fn_3_255DC_pal_pool_table1[23] = {0x3F333333, 0xFFFFFF00, 0xFFFF0000, 0xFF000000, 0x0000FF00, 0xFFF200FF, 0xFFFF0000, 0x3EEAAAAB, 0x438E0000, 0x43A48000, 0x42C80000, 0x3F6AAAAB, 0x43B40000, 0x3F0AAAAB, 0x43DF0000, 0x43A60000, 0x43AC8000, 0x43B30000, 0x3ED00000, 0x43C30000, 0x43A58000, 0x42580000, 0x43B38000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_255DC_pal_pool_table1_keep(void) { const u32 *volatile cp; cp = fn_3_255DC_pal_pool_table1; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_255DC_pal_pool_prime2(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 320.0f;
}
static const u32 fn_3_255DC_pal_pool_table3[1] = {0x43B50000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_255DC_pal_pool_table3_keep(void) { const u32 *volatile cp; cp = fn_3_255DC_pal_pool_table3; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_255DC_pal_pool_prime4(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 200.0f;
}
static const u32 fn_3_255DC_pal_pool_table5[5] = {0x43A18000, 0x43BE8000, 0x41500000, 0x42EC0000, 0x3C008081};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_255DC_pal_pool_table5_keep(void) { const u32 *volatile cp; cp = fn_3_255DC_pal_pool_table5; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_255DC_pal_pool_prime6(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 6.0f;
    s = 7.0f;
}
static const u32 fn_3_255DC_pal_pool_table7[5] = {0x3E189899, 0x3E048485, 0x43040000, 0x43160000, 0x3F4CCCCD};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_255DC_pal_pool_table7_keep(void) { const u32 *volatile cp; cp = fn_3_255DC_pal_pool_table7; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_255DC_pal_pool_prime8(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.30000001192092896f;
}
static const u32 fn_3_255DC_pal_pool_table9[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_255DC_pal_pool_table9_keep(void) { const u32 *volatile cp; cp = fn_3_255DC_pal_pool_table9; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_255DC_pal_pool_prime10(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 4503601774854144.0;
}
static const u32 fn_3_255DC_pal_pool_table11[51] = {0x00004A00, 0x00005400, 0x00003800, 0x00003E00, 0x00003700, 0x00005500, 0x00003000, 0x00003500, 0x00003A00, 0x00004000, 0x00004400, 0x00005000, 0x00003300, 0x00002E00, 0x00003100, 0x00004F00, 0x00003900, 0x00003D00, 0x00004C00, 0x00003F00, 0x00004800, 0x00005200, 0x00004500, 0x00005300, 0x00003C00, 0x00005600, 0x00004300, 0x00004200, 0x00003200, 0x00002F00, 0x00003400, 0x00003600, 0x00004D00, 0x00004600, 0x00004100, 0x00005100, 0x00004E00, 0x00004700, 0x00003B00, 0x00004B00, 0x00004900, 0xFFF200FF, 0xFFFF0000, 0x43BE0000, 0x43A70000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_255DC_pal_pool_table11_keep(void) { const u32 *volatile cp; cp = fn_3_255DC_pal_pool_table11; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_255DC_pal_pool_prime12(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 480.0f;
}
static const u32 fn_3_255DC_pal_pool_table13[5] = {0x44200000, 0x42780000, 0x3FABABAC, 0x41000000, 0x3E000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_255DC_pal_pool_table13_keep(void) { const u32 *volatile cp; cp = fn_3_255DC_pal_pool_table13; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_255DC_pal_pool_prime14(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 1.0f;
    s = 0.5f;
}
static const u32 fn_3_255DC_pal_pool_table15[2] = {0x43570000, 0x40400000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_255DC_pal_pool_table15_keep(void) { const u32 *volatile cp; cp = fn_3_255DC_pal_pool_table15; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_255DC_pal_pool_prime16(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 180.0f;
}
static const u32 fn_3_255DC_pal_pool_table17[4] = {0x42B40000, 0x43700000, 0x42300000, 0x42B3CCCD};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_255DC_pal_pool_table17_keep(void) { const u32 *volatile cp; cp = fn_3_255DC_pal_pool_table17; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_255DC_pal_pool_prime18(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 40.0f;
}
static const u32 fn_3_255DC_pal_pool_table19[8] = {0x46800000, 0x47800000, 0x42700000, 0x42A00000, 0x43E60000, 0x3F2AAAAB, 0x3F1B9B9C, 0xC0400000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_255DC_pal_pool_table19_keep(void) { const u32 *volatile cp; cp = fn_3_255DC_pal_pool_table19; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_255DC_pal_pool_prime20(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.0f;
}
static const u32 fn_3_255DC_pal_pool_table21[2] = {0x3F1E9E9F, 0x3F018182};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_255DC_pal_pool_table21_keep(void) { const u32 *volatile cp; cp = fn_3_255DC_pal_pool_table21; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_255DC_pal_pool_prime22(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 216.0f;
}
static const u32 fn_3_255DC_pal_pool_table23[7] = {0x3E4CCCCD, 0x430C0000, 0x437A0000, 0x43C80000, 0x44098000, 0x3EEEEEEF, 0x43050000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_255DC_pal_pool_table23_keep(void) { const u32 *volatile cp; cp = fn_3_255DC_pal_pool_table23; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_255DC_pal_pool_prime24(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 4503599627370496.0;
}
static const u32 fn_3_255DC_pal_pool_table25[10] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0xBF000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_255DC_pal_pool_table25_keep(void) { const u32 *volatile cp; cp = fn_3_255DC_pal_pool_table25; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_255DC_pal_pool_prime26(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 182.04444885253906f;
    s = 10.0f;
}
static const u32 fn_3_255DC_pal_pool_table27[32] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x40700000, 0x40600000, 0x3D4CCCCD, 0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x3E800000, 0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x40612121, 0x410CB4B5, 0x4128D8D9, 0x439D8000, 0x40000000, 0x3FA66666, 0x3F19999A, 0x3F20A0A1, 0x3F40C0C1, 0x40666666};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_255DC_pal_pool_table27_keep(void) { const u32 *volatile cp; cp = fn_3_255DC_pal_pool_table27; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_255DC_pal_pool_prime28(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 9.0f;
}
static const u32 fn_3_255DC_pal_pool_table29[40] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000003, 0x00020001, 0x00000001, 0x00020003, 0x00000000, 0x40A00000, 0xC1700000, 0x00000000, 0x00000000, 0x00000000, 0x40A6C6C7, 0x00000000, 0x00000000, 0xBE58D8D9, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00FFFF00, 0x00FFFF00, 0x00FF0000, 0x00FF0000, 0x00FF0000, 0x00FF0000, 0xFFFF0000, 0x43850000, 0x42F00000, 0x4408C000, 0x432D0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_255DC_pal_pool_table29_keep(void) { const u32 *volatile cp; cp = fn_3_255DC_pal_pool_table29; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_255DC_pal_pool_prime30(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 23.0f;
}
static const u32 fn_3_255DC_pal_pool_table31[5] = {0x435F0000, 0x43808000, 0x43C58000, 0x41A00000, 0x42DE0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_255DC_pal_pool_table31_keep(void) { const u32 *volatile cp; cp = fn_3_255DC_pal_pool_table31; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_255DC_pal_pool_prime32(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 12.0f;
}
static const u32 fn_3_255DC_pal_pool_table33[5] = {0x42878000, 0x40200000, 0x3EB33333, 0x3E19999A, 0x41300000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_255DC_pal_pool_table33_keep(void) { const u32 *volatile cp; cp = fn_3_255DC_pal_pool_table33; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_255DC_pal_pool_prime34(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 16.0f;
}
static const u32 fn_3_255DC_pal_pool_table35[12] = {0x00FFFF00, 0x00FFFF00, 0x00FF0000, 0x00FF0000, 0x438F0000, 0x43190000, 0x438A8000, 0x42920000, 0xC28E0000, 0x432C0000, 0x427C0000, 0x40800000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_255DC_pal_pool_table35_keep(void) { const u32 *volatile cp; cp = fn_3_255DC_pal_pool_table35; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_255DC_pal_pool_prime36(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 24.0f;
    s = 5.0f;
}
static const u32 fn_3_255DC_pal_pool_table37[18] = {0x00170018, 0x0019001F, 0xFFFFFF00, 0xFFFF0000, 0x3DCCCCCD, 0x42FE0000, 0xC0000000, 0x41700000, 0x42C60000, 0x3ED55555, 0x19FF1900, 0x19FF1900, 0x19FF1900, 0x00FFFF00, 0x00FFFF00, 0xFFFF0000, 0x43210000, 0x438B0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_255DC_pal_pool_table37_keep(void) { const u32 *volatile cp; cp = fn_3_255DC_pal_pool_table37; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_255DC_pal_pool_prime38(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 184.0f;
}
const u32 fn_3_255DC_fzgx_pool_table40[67] = {0x423C0000, 0x43450000, 0x43868000, 0x42480000, 0x43350000, 0x43180000, 0x43948000, 0x42090000, 0x42180000, 0x43460000, 0x438A0000, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00006500, 0x00006D00, 0x00008000, 0x00005800, 0x00006900, 0x00007500, 0x00006400, 0x00007400, 0x00006300, 0x00006C00, 0x00005A00, 0x00006E00, 0x00008200, 0x00006B00, 0x00007900, 0x00006800, 0x00006A00, 0x00005900, 0x00006F00, 0x00005700, 0x00007200, 0x00007E00, 0x00007300, 0x00007100, 0x00005B00, 0x00008100, 0x00006200, 0x00007A00, 0x00005D00, 0x00007C00, 0x00005C00, 0x00006100, 0x00006000, 0x00005E00, 0x00007F00, 0x00005F00, 0x00007700, 0x00007000, 0x00007600, 0x00007800, 0x00007D00, 0x00006700, 0x00007B00, 0x00006600, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x3F400000, 0x42140000, 0x42940000, 0x41D00000, 0x428C0000};  /* fzgx-allow: A1 retail pool bytes */
#pragma section code_type ".text"
  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_255DC_fzgx_pool_keep40(void) { const u32 *volatile cp; cp = fn_3_255DC_fzgx_pool_table40; }  /* fzgx-allow: S2 pool primer sink */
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
/* lbl_3_bss_20 is declared with toolkit.h's Obj_3_bss_20 layout; this block reads it through
   CustomizePanel views, and through header members where MWCC must see the declared object
   (the choices base at unk_20, machine at 0xCE past unk_2C). */



#define CLAMP(x, lo, hi) ((x) < (lo) ? (lo) : ((x) > (hi) ? (hi) : (x)))


void fn_3_255DC(void) {
    s16 mode;
    fn_3_255DC_Packet packet;

    mode = lbl_3_bss_F0.unk_A;
    if ((*(CustomizePanel *)&lbl_3_bss_20).category != 3) {
        fn_3_255DC_Packet bar;
        s16 first;
        s16 last;
        f32 ratio;
        f32 scroll;
        f32 height;
        f32 y;
        s16 i;
        s16 cat;

        fn_1_133DBC(1);
        lbl_3_bss_241E0.unk_38 = 0;
        lbl_3_bss_241E0.unk_58 = 0;
        lbl_3_bss_241E0.unk_0 = 147.0f;
        lbl_3_bss_241E0.unk_4 = 0.0f;
        lbl_3_bss_241E0.unk_8 = lbl_3_bss_241E0.unk_20;
        lbl_3_bss_241E0.unk_C = lbl_3_bss_241E0.unk_24;
        fn_1_8D1EC(&lbl_3_bss_241E0, (s32 (*)(u32))fn_3_1F958, NULL);
        fn_3_24138(0xA6, 0xD6, 0xC8);
        cat = (*(CustomizePanel *)&lbl_3_bss_20).category;
        ratio = CLAMP(6.0f / ((CustomizeChoices *)&lbl_3_bss_20.unk_20)[cat].count, 0.0f, 1.0f);
        for (i = 0; i < (*(CustomizePanel *)&lbl_3_bss_20).choices[cat].count; i++) {
            if ((*(CustomizePanel *)&lbl_3_bss_20).choices[cat].items[i] == (*(CustomizePanel *)&lbl_3_bss_20).parts[cat].id) {
                break;
            }
        }
        fn_3_7A08(&first, &last, 6);
        scroll = ((first + last) / 2.0f) / (((CustomizeChoices *)&lbl_3_bss_20.unk_20)[(*(CustomizePanel *)&lbl_3_bss_20).category].count - 1.0f);
        bar = *(fn_3_255DC_Packet *)&lbl_1_rodata_26F8;
        bar.image = 0x8921;
        bar.x = 317.0f;
        bar.y = 122.0f;
        bar.z = 10.0f;
        bar.flags = 6;
        fn_1_50190(&bar, 16.0f, 184.0f, 7.0f, 7.0f, 23.0f, 7.0f);
        height = 156.0f * CLAMP(ratio, 0.0f, 1.0f);
        bar = *(fn_3_255DC_Packet *)&lbl_1_rodata_26F8;
        bar.image = 0x8902;
        bar.x = 317.0f;
        y = CLAMP(24.0f + 156.0f * CLAMP(scroll, 0.0f, 1.0f), 24.0f + height / 2.0f, 180.0f - height / 2.0f);
        bar.y = 122.0f + y;
        bar.z = 9.0f;
        bar.flags = 10;
        fn_1_50164((FontDrawPacket *)&bar, 12.0f, height, 5.0f, 5.0f);
        fn_1_138120((void *)fn_3_2B750(0x27, mode));
    } else {
        f32 pulse;
        f32 slideCenter;
        f32 shiftX;
        f32 slide;
        f32 alpha;
        f32 scale;
        f32 iconScale;
        f32 slot;
        f32 heightScale;
        s16 offset;
        s16 index;
        s16 neighbor;
        s16 i;
        s16 machine;

        heightScale = fn_1_A5DB0() / 480.0f;
        if (fn_1_A5DC4()) {
            lbl_3_bss_A2460.unk_4 = 373;
            if (fn_1_F7B80() < 5) {
                lbl_3_bss_A2460.unk_4 = 220;
            }
        } else {
            lbl_3_bss_A2460.unk_4 = 520;
            if (lbl_3_bss_7EBAC < 5) {
                lbl_3_bss_A2460.unk_4 = 290;
            }
        }
        lbl_3_bss_A2460.unk_0 = 320.0f - lbl_3_bss_A2460.unk_4 / 2.0f;
        lbl_3_bss_A2460.unk_6 = 201;
        lbl_3_bss_A2460.unk_2 = (216.0f - lbl_3_bss_A2460.unk_6 / 2.0f) * heightScale;
        fn_1_133DBC(1);
        if (!((lbl_3_bss_F0.unk_24 & 0x80000000) && (lbl_3_bss_F0.unk_24 & 0x01000000))) {
            packet = *(fn_3_255DC_Packet *)&lbl_1_rodata_26F8;
            packet.image = 0x890D;
            packet.x = 320.0f;
            packet.y = 122.0f;
            packet.z = 200.0f;
            packet.flags = 0x0010000A;
            {
                fn_3_255DC_Rgba color = {0x00, 0xFF, 0xFF, 0x00};
                packet.color = color;
            }
            if ((lbl_3_bss_F0.unk_24 & 0x80000000) && (lbl_3_bss_F0.unk_24 & 0x06000000)) {
                pulse = lbl_8006D188(182.04444885253906f * (180.0f * ((f32)lbl_3_bss_F0.unk_2A / lbl_3_bss_F0.unk_2C)));
                packet.scale_x *= 1.0f + 0.5f * pulse;
                packet.scale_y *= 1.0f + 0.5f * pulse;
                packet.alpha = 1.0f - 0.5f * pulse;
            }
            fn_1_4F734((FontDrawPacket *)&packet);

            packet = *(fn_3_255DC_Packet *)&lbl_1_rodata_26F8;
            packet.image = 0x890D;
            packet.x = 320.0f;
            packet.y = 304.0f;
            packet.z = 200.0f;
            packet.flags = 0x0000000A;
            {
                fn_3_255DC_Rgba color = {0x00, 0xFF, 0xFF, 0x00};
                packet.color = color;
            }
            if ((lbl_3_bss_F0.unk_24 & 0x80000000) && (lbl_3_bss_F0.unk_24 & 0x06000000)) {
                pulse = lbl_8006D188(182.04444885253906f * (180.0f * ((f32)lbl_3_bss_F0.unk_2A / lbl_3_bss_F0.unk_2C)));
                packet.scale_x *= 1.0f + 0.5f * pulse;
                packet.scale_y *= 1.0f + 0.5f * pulse;
                packet.alpha = 1.0f - 0.5f * pulse;
            }
            fn_1_4F734((FontDrawPacket *)&packet);

            packet = *(fn_3_255DC_Packet *)&lbl_1_rodata_26F8;
            packet.image = 0x8900;
            packet.x = 40.0f;
            packet.y = 216.0f;
            packet.z = 200.0f;
            packet.flags = 0x0008000A;
            {
                fn_3_255DC_Rgba color = {0x00, 0xFF, 0xFF, 0x00};
                packet.color = color;
            }
            if ((lbl_3_bss_F0.unk_24 & 0x80000000) && (lbl_3_bss_F0.unk_24 & 0x06000000)) {
                pulse = lbl_8006D188(182.04444885253906f * (180.0f * ((f32)lbl_3_bss_F0.unk_2A / lbl_3_bss_F0.unk_2C)));
                packet.scale_x *= 1.0f + 0.3f * pulse;
                packet.scale_y *= 1.0f + 0.3f * pulse;
                packet.alpha = 1.0f - 0.5f * pulse;
            }
            fn_1_4F734((FontDrawPacket *)&packet);

            packet = *(fn_3_255DC_Packet *)&lbl_1_rodata_26F8;
            packet.image = 0x8900;
            packet.x = 600.0f;
            packet.y = 216.0f;
            packet.z = 200.0f;
            packet.flags = 0x0000000A;
            {
                fn_3_255DC_Rgba color = {0x00, 0xFF, 0xFF, 0x00};
                packet.color = color;
            }
            if ((lbl_3_bss_F0.unk_24 & 0x80000000) && (lbl_3_bss_F0.unk_24 & 0x06000000)) {
                pulse = lbl_8006D188(182.04444885253906f * (180.0f * ((f32)lbl_3_bss_F0.unk_2A / lbl_3_bss_F0.unk_2C)));
                packet.scale_x *= 1.0f + 0.3f * pulse;
                packet.scale_y *= 1.0f + 0.3f * pulse;
                packet.alpha = 1.0f - 0.5f * pulse;
            }
            fn_1_4F734((FontDrawPacket *)&packet);
        }

        alpha = iconScale = scale = 1.0f;
        offset = 0;
        if (lbl_3_bss_F0.unk_24 & 0x80000000) {
            slideCenter = (f32)lbl_3_bss_F0.unk_2A / lbl_3_bss_F0.unk_2C;
            if (lbl_3_bss_F0.unk_24 & 0x01000000) {
                alpha *= slideCenter;
                machine = (&lbl_3_bss_20.unk_2C)[0x51];
            } else {
                scale = 1.0f - (1.0f - 0.9f) * slideCenter;
                alpha = 1.0f - (1.0f - 0.5f) * slideCenter;
                iconScale = 1.0f - (1.0f - 0.66f) * slideCenter;
                for (i = 0; i < 41; i++) {
                    if ((&lbl_3_bss_20.unk_2C)[0x51] == lbl_3_bss_7EBB0[i]) {
                        index = i;
                        break;
                    }
                }
                if (lbl_3_bss_F0.unk_24 & 0x04000000) {
                    offset = -102.0f * slideCenter;
                    do {
                        s32 next = index - 1;
                        s32 last = lbl_3_bss_7EC02 - 1;
                        if (next > last) {
                            next = 0;
                        } else if (next < 0) {
                            next = last;
                        }
                        index = next;
                    } while (!fn_1_F7BE4(lbl_3_bss_7EBB0[index]));
                } else if (lbl_3_bss_F0.unk_24 & 0x02000000) {
                    offset = 102.0f * slideCenter;
                    do {
                        s32 next = index + 1;
                        s32 last = lbl_3_bss_7EC02 - 1;
                        if (next > last) {
                            next = 0;
                        } else if (next < 0) {
                            next = last;
                        }
                        index = next;
                    } while (!fn_1_F7BE4(lbl_3_bss_7EBB0[index]));
                }
                machine = (&lbl_3_bss_20.unk_2C)[0x51];
            }
        } else {
            machine = (&lbl_3_bss_20.unk_2C)[0x51];
        }
        slot = 0.0f;
        for (i = 0; i < 41; i++) {
            if (machine == lbl_3_bss_7EBB0[i]) {
                index = i;
                break;
            }
        }
        fn_3_24BC0(machine, (s32)(320.0f + offset), 0xD8, 0xC8, alpha, scale, iconScale);

        slot -= 1.0f;
        shiftX = 102.0f * slot;
        scale = 0.9f;
        alpha = 0.5f;
        iconScale = 0.66f;
        if (lbl_3_bss_F0.unk_24 & 0x80000000) {
            slide = (f32)lbl_3_bss_F0.unk_2A / lbl_3_bss_F0.unk_2C;
            if (lbl_3_bss_F0.unk_24 & 0x01000000) {
                shiftX *= slide;
                alpha *= slide;
            } else if (lbl_3_bss_F0.unk_24 & 0x02000000) {
                scale = 0.9f + (1.0f - 0.9f) * slide;
                alpha = 0.5f + (1.0f - 0.5f) * slide;
                iconScale = 0.66f + (1.0f - 0.66f) * slide;
            }
        }
        neighbor = index - 1;
        if (neighbor < 0) {
            neighbor += lbl_3_bss_7EC02;
        }
        fn_3_24BC0(lbl_3_bss_7EBB0[neighbor], (s32)(320.0f + shiftX + offset), 0xD8, 0xD2, alpha, scale, iconScale);
        if (lbl_3_bss_7EBAC >= 5) {
            slot -= 1.0f;
            shiftX = 102.0f * slot;
            alpha = 0.5f;
            scale = 0.9f;
            iconScale = 0.66f;
            if ((lbl_3_bss_F0.unk_24 & 0x80000000) && (lbl_3_bss_F0.unk_24 & 0x01000000)) {
                slide = (f32)lbl_3_bss_F0.unk_2A / lbl_3_bss_F0.unk_2C;
                shiftX *= slide;
                alpha *= slide;
            }
            neighbor = index - 2;
            if (neighbor < 0) {
                neighbor += lbl_3_bss_7EC02;
            }
            fn_3_24BC0(lbl_3_bss_7EBB0[neighbor], (s32)(320.0f + shiftX + offset), 0xD8, 0xDC, alpha, scale, iconScale);
            slot -= 1.0f;
            shiftX = 102.0f * slot;
            if ((lbl_3_bss_F0.unk_24 & 0x80000000) && (lbl_3_bss_F0.unk_24 & 0x01000000)) {
                slide = (f32)lbl_3_bss_F0.unk_2A / lbl_3_bss_F0.unk_2C;
                shiftX *= slide;
                alpha *= slide;
            }
            neighbor = index - 3;
            if (neighbor < 0) {
                neighbor += lbl_3_bss_7EC02;
            }
            fn_3_24BC0(lbl_3_bss_7EBB0[neighbor], (s32)(320.0f + shiftX + offset), 0xD8, 0xDC, alpha, scale, iconScale);
        }

        scale = 0.9f;
        alpha = 0.5f;
        slot = 1.0f;
        shiftX = 102.0f * slot;
        if (lbl_3_bss_F0.unk_24 & 0x80000000) {
            slide = (f32)lbl_3_bss_F0.unk_2A / lbl_3_bss_F0.unk_2C;
            if (lbl_3_bss_F0.unk_24 & 0x01000000) {
                shiftX *= slide;
                alpha *= slide;
            } else if (lbl_3_bss_F0.unk_24 & 0x04000000) {
                scale = 0.9f + (1.0f - 0.9f) * slide;
                alpha = 0.5f + (1.0f - 0.5f) * slide;
                iconScale = 0.66f + (1.0f - 0.66f) * slide;
            }
        }
        neighbor = index + 1;
        if (neighbor > lbl_3_bss_7EC02 - 1) {
            neighbor -= lbl_3_bss_7EC02;
        }
        fn_3_24BC0(lbl_3_bss_7EBB0[neighbor], (s32)(320.0f + shiftX + offset), 0xD8, 0xD2, alpha, scale, iconScale);
        if (lbl_3_bss_7EBAC >= 5) {
            slot += 1.0f;
            shiftX = 102.0f * slot;
            alpha = 0.5f;
            scale = 0.9f;
            iconScale = 0.66f;
            if ((lbl_3_bss_F0.unk_24 & 0x80000000) && (lbl_3_bss_F0.unk_24 & 0x01000000)) {
                slide = (f32)lbl_3_bss_F0.unk_2A / lbl_3_bss_F0.unk_2C;
                shiftX *= slide;
                alpha *= slide;
            }
            neighbor = index + 2;
            if (neighbor > lbl_3_bss_7EC02 - 1) {
                neighbor -= lbl_3_bss_7EC02;
            }
            fn_3_24BC0(lbl_3_bss_7EBB0[neighbor], (s32)(320.0f + shiftX + offset), 0xD8, 0xDC, alpha, scale, iconScale);
            slot += 1.0f;
            shiftX = 102.0f * slot;
            if ((lbl_3_bss_F0.unk_24 & 0x80000000) && (lbl_3_bss_F0.unk_24 & 0x01000000)) {
                slide = (f32)lbl_3_bss_F0.unk_2A / lbl_3_bss_F0.unk_2C;
                shiftX *= slide;
                alpha *= slide;
            }
            neighbor = index + 3;
            if (neighbor > lbl_3_bss_7EC02 - 1) {
                neighbor -= lbl_3_bss_7EC02;
            }
            fn_3_24BC0(lbl_3_bss_7EBB0[neighbor], (s32)(320.0f + shiftX + offset), 0xD8, 0xDC, alpha, scale, iconScale);
        }
        fn_1_138120((void *)fn_3_2B750(0x26, mode));
    }
    fn_1_134AD4();
    if (fn_3_837C(lbl_3_bss_F0.unk_8) == 1) {
        fn_1_13ABA8(0x24080000);
    } else {
        fn_1_13ABA8(0x24000000);
    }
    packet = *(fn_3_255DC_Packet *)&lbl_1_rodata_26F8;
    packet.image = 0x890C;
    packet.x = 95.0f;
    packet.y = 16.0f;
    packet.z = 10.0f;
    fn_1_4F734((FontDrawPacket *)&packet);
    fn_3_23A1C(0x5A, 0x5A, 0xA, 0x97, 0);
    fn_3_1C278((*(CustomizePanel *)&lbl_3_bss_20).machine, (*(CustomizePanel *)&lbl_3_bss_20).parts[0].id, (*(CustomizePanel *)&lbl_3_bss_20).parts[1].id, (*(CustomizePanel *)&lbl_3_bss_20).parts[2].id, NULL, 1.0f);
}
#undef CLAMP
/* fzgx:end fn_3_255DC */

/* fzgx:begin fn_3_2B778 */
struct fn_3_2B778_Color { u8 r, g, b, a; };
#pragma pool_data on
#pragma force_active on
#pragma section code_type ".fzgxpool"
#pragma section code_type ".fzgxpool"
static const u32 fn_3_2B778_pal_pool_table1[10] = {0x3F333333, 0xFFFFFF00, 0xFFFF0000, 0xFF000000, 0x0000FF00, 0xFFF200FF, 0xFFFF0000, 0x3EEAAAAB, 0x438E0000, 0x43A48000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2B778_pal_pool_table1_keep(void) { const u32 *volatile cp; cp = fn_3_2B778_pal_pool_table1; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2B778_pal_pool_prime2(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 100.0f;
}
static const u32 fn_3_2B778_pal_pool_table3[29] = {0x3F6AAAAB, 0x43B40000, 0x3F0AAAAB, 0x43DF0000, 0x43A60000, 0x43AC8000, 0x43B30000, 0x3ED00000, 0x43C30000, 0x43A58000, 0x42580000, 0x43B38000, 0x43A00000, 0x43B50000, 0x43480000, 0x43A18000, 0x43BE8000, 0x41500000, 0x42EC0000, 0x3C008081, 0x40C00000, 0x40E00000, 0x3E189899, 0x3E048485, 0x43040000, 0x43160000, 0x3F4CCCCD, 0x3E99999A, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2B778_pal_pool_table3_keep(void) { const u32 *volatile cp; cp = fn_3_2B778_pal_pool_table3; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2B778_pal_pool_prime4(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 4503601774854144.0;
}
static const u32 fn_3_2B778_pal_pool_table5[55] = {0x00004A00, 0x00005400, 0x00003800, 0x00003E00, 0x00003700, 0x00005500, 0x00003000, 0x00003500, 0x00003A00, 0x00004000, 0x00004400, 0x00005000, 0x00003300, 0x00002E00, 0x00003100, 0x00004F00, 0x00003900, 0x00003D00, 0x00004C00, 0x00003F00, 0x00004800, 0x00005200, 0x00004500, 0x00005300, 0x00003C00, 0x00005600, 0x00004300, 0x00004200, 0x00003200, 0x00002F00, 0x00003400, 0x00003600, 0x00004D00, 0x00004600, 0x00004100, 0x00005100, 0x00004E00, 0x00004700, 0x00003B00, 0x00004B00, 0x00004900, 0xFFF200FF, 0xFFFF0000, 0x43BE0000, 0x43A70000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x43F00000, 0x44200000, 0x42780000, 0x3FABABAC};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2B778_pal_pool_table5_keep(void) { const u32 *volatile cp; cp = fn_3_2B778_pal_pool_table5; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2B778_pal_pool_prime6(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 8.0f;
}
static const u32 fn_3_2B778_pal_pool_table7[2] = {0x3E000000, 0x3F800000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2B778_pal_pool_table7_keep(void) { const u32 *volatile cp; cp = fn_3_2B778_pal_pool_table7; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2B778_pal_pool_prime8(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.5f;
}
static const u32 fn_3_2B778_pal_pool_table9[7] = {0x43570000, 0x40400000, 0x43340000, 0x42B40000, 0x43700000, 0x42300000, 0x42B3CCCD};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2B778_pal_pool_table9_keep(void) { const u32 *volatile cp; cp = fn_3_2B778_pal_pool_table9; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2B778_pal_pool_prime10(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 40.0f;
    s = 16384.0f;
    s = 65536.0f;
    s = 60.0f;
    s = 80.0f;
}
static const u32 fn_3_2B778_pal_pool_table11[15] = {0x43E60000, 0x3F2AAAAB, 0x3F1B9B9C, 0xC0400000, 0x00000000, 0x3F1E9E9F, 0x3F018182, 0x43580000, 0x3E4CCCCD, 0x430C0000, 0x437A0000, 0x43C80000, 0x44098000, 0x3EEEEEEF, 0x43050000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2B778_pal_pool_table11_keep(void) { const u32 *volatile cp; cp = fn_3_2B778_pal_pool_table11; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2B778_pal_pool_prime12(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 4503599627370496.0;
}
static const u32 fn_3_2B778_pal_pool_table13[89] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0xBF000000, 0x43360B61, 0x41200000, 0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x40700000, 0x40600000, 0x3D4CCCCD, 0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x3E800000, 0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x40612121, 0x410CB4B5, 0x4128D8D9, 0x439D8000, 0x40000000, 0x3FA66666, 0x3F19999A, 0x3F20A0A1, 0x3F40C0C1, 0x40666666, 0x41100000, 0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000003, 0x00020001, 0x00000001, 0x00020003, 0x00000000, 0x40A00000, 0xC1700000, 0x00000000, 0x00000000, 0x00000000, 0x40A6C6C7, 0x00000000, 0x00000000, 0xBE58D8D9, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00FFFF00, 0x00FFFF00, 0x00FF0000, 0x00FF0000, 0x00FF0000, 0x00FF0000, 0xFFFF0000, 0x43850000, 0x42F00000, 0x4408C000, 0x432D0000, 0x41B80000, 0x435F0000, 0x43808000, 0x43C58000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2B778_pal_pool_table13_keep(void) { const u32 *volatile cp; cp = fn_3_2B778_pal_pool_table13; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2B778_pal_pool_prime14(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 20.0f;
}
static const u32 fn_3_2B778_pal_pool_table15[150] = {0x42DE0000, 0x41400000, 0x42878000, 0x40200000, 0x3EB33333, 0x3E19999A, 0x41300000, 0x41800000, 0x00FFFF00, 0x00FFFF00, 0x00FF0000, 0x00FF0000, 0x438F0000, 0x43190000, 0x438A8000, 0x42920000, 0xC28E0000, 0x432C0000, 0x427C0000, 0x40800000, 0x41C00000, 0x40A00000, 0x00170018, 0x0019001F, 0xFFFFFF00, 0xFFFF0000, 0x3DCCCCCD, 0x42FE0000, 0xC0000000, 0x41700000, 0x42C60000, 0x3ED55555, 0x19FF1900, 0x19FF1900, 0x19FF1900, 0x00FFFF00, 0x00FFFF00, 0xFFFF0000, 0x43210000, 0x438B0000, 0x43380000, 0x423C0000, 0x43450000, 0x43868000, 0x42480000, 0x43350000, 0x43180000, 0x43948000, 0x42090000, 0x42180000, 0x43460000, 0x438A0000, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00006500, 0x00006D00, 0x00008000, 0x00005800, 0x00006900, 0x00007500, 0x00006400, 0x00007400, 0x00006300, 0x00006C00, 0x00005A00, 0x00006E00, 0x00008200, 0x00006B00, 0x00007900, 0x00006800, 0x00006A00, 0x00005900, 0x00006F00, 0x00005700, 0x00007200, 0x00007E00, 0x00007300, 0x00007100, 0x00005B00, 0x00008100, 0x00006200, 0x00007A00, 0x00005D00, 0x00007C00, 0x00005C00, 0x00006100, 0x00006000, 0x00005E00, 0x00007F00, 0x00005F00, 0x00007700, 0x00007000, 0x00007600, 0x00007800, 0x00007D00, 0x00006700, 0x00007B00, 0x00006600, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x3F400000, 0x42140000, 0x42940000, 0x41D00000, 0x428C0000, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x43130000, 0x439E8000, 0x42F40000, 0x431C0000, 0x43980000, 0x44160000, 0x3DCCCCD0, 0x3EAE147A, 0xC2CC0000, 0x42CC0000, 0x3F666666, 0x3F28F5C3, 0x42BE0000, 0x42A80000, 0x00230024, 0x00250000, 0xFFFFFF00, 0xFFFF0000, 0xFFF20000, 0x42E80000, 0x41F00000, 0x42080000, 0x43430000, 0x43870000, 0x434A0000, 0x41600000, 0x434C0000, 0x41AC0000, 0x3FC00000, 0x42400000, 0x42EA0000, 0x43260000, 0x437F0000, 0x41E80000, 0x19FF1900, 0x19FF1900, 0x19FF1900, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2B778_pal_pool_table15_keep(void) { const u32 *volatile cp; cp = fn_3_2B778_pal_pool_table15; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2B778_pal_pool_prime16(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 27.0f;
}
static const u32 fn_3_2B778_pal_pool_table17[64] = {0x42800000, 0x43000000, 0x43470000, 0x43560000, 0x43420000, 0x43790000, 0x42500000, 0x431D0000, 0x438D0000, 0x00000000, 0xC1A00000, 0x00000000, 0x42980000, 0x43650000, 0x43958000, 0x3FAAAAAB, 0x428A0000, 0x42AA0000, 0x439A8000, 0x00000000, 0xC1A00000, 0x00000000, 0x439A0000, 0x00020001, 0xFF000000, 0xFFFFFF00, 0xFFFFFF00, 0x00FF0000, 0xFFFFFF00, 0xC2C40000, 0x00000000, 0x40568000, 0x00000000, 0x00000000, 0x42616667, 0x41173333, 0x0000A309, 0x0000A307, 0x0000A308, 0x0000A31C, 0x0000A318, 0x0000A31A, 0x0000A31D, 0x0000A319, 0x0000A31B, 0xFFF200FF, 0x41880000, 0x43030000, 0x433E0000, 0x42900000, 0x43270000, 0x43530000, 0x433E199A, 0x3EF8F8F9, 0x3F1C9C9D, 0x43A10000, 0xFFFFFFFF, 0x44148000, 0x42F80000, 0x43140000, 0x41C80000, 0x43960000, 0x3A83126F, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2B778_pal_pool_table17_keep(void) { const u32 *volatile cp; cp = fn_3_2B778_pal_pool_table17; }  /* fzgx-allow: S2 pool primer sink */
static const struct fn_3_2B778_Color fn_3_2B778__fzgx_pool_color_6AC = {0, 0, 0, 0};
static const struct fn_3_2B778_Color fn_3_2B778__fzgx_pool_color_6B0 = {255, 208, 0, 0};
__declspec(section ".fzgxpool") static void fn_3_2B778_pal_pool_prime18(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 136.0f;
}
#pragma section code_type ".text"

#pragma section code_type ".text"
#pragma force_active reset

struct fn_3_2B778_lbl_801A66A8 {
    u32 unk_0;
};




/* Pulsing colour channel: base + base * sin(phase of a 60-frame cycle). */
#define PULSE(base) \
    ((base) + ((base) * lbl_8006D188((16384.0f + 65536.0f * ((*(struct fn_3_2B778_lbl_801A66A8 *)&lbl_801A66A8).unk_0 % 60) / 60.0f))))

void fn_3_2B778(s32 x, s32 y, s16 z, s16 idx, s32 selected) {
    s16 sel;
    s16 bx;
    s16 by;
    FontDrawPacket pkt;

    bx = x - 90;
    by = y - 112;
    if (fn_1_B7C00() != 0) {
        return;
    }
    pkt = *(FontDrawPacket *)&lbl_1_rodata_26F8;
    pkt.image = 18;
    pkt.x = (s16)x;
    pkt.y = (s16)y;
    pkt.z = z;
    pkt.flags = 10;
    if (selected == 1) {
        pkt.color[0] = PULSE(40.0f);
        pkt.color[1] = PULSE(80.0f);
        pkt.color[2] = PULSE(80.0f);
    } else {
        *(struct fn_3_2B778_Color *)pkt.color = fn_3_2B778__fzgx_pool_color_6AC;
    }
    pkt.alpha = 0.5f;
    pkt.scale_x = 20.0f;
    pkt.scale_y = 27.0f;
    fn_1_4F734(&pkt);

    {
    s16 zz;
    pkt = *(FontDrawPacket *)&lbl_1_rodata_26F8;
    zz = z;
    pkt.image = 0xA109;
    pkt.x = (s16)x;
    pkt.y = (s16)y;
    pkt.z = zz - 1;
    pkt.flags = 10;
    fn_1_50A90(&pkt, 30, 28, 180, 224);

    pkt = *(FontDrawPacket *)&lbl_1_rodata_26F8;
    sel = idx;
    switch (sel) {
    case 0:
        pkt.image = 0x8506;
        break;
    case 1:
        pkt.image = 0x8504;
        break;
    case 2:
        pkt.image = 0x8508;
        break;
    default:
        pkt.image = 0x8506;
        break;
    }
    pkt.x = bx + 90;
    pkt.y = by + 53;
    pkt.z = zz - 3;
    pkt.flags = 10;
    fn_1_4F734(&pkt);

    pkt = *(FontDrawPacket *)&lbl_1_rodata_26F8;
    switch (sel) {
    case 0:
        pkt.image = 0x8507;
        break;
    case 1:
        pkt.image = 0x8505;
        break;
    case 2:
        pkt.image = 0x8509;
        break;
    default:
        pkt.image = 0x8507;
        break;
    }
    pkt.x = bx + 90;
    pkt.y = by + 53;
    pkt.z = zz - 2;
    *(struct fn_3_2B778_Color *)pkt.color = fn_3_2B778__fzgx_pool_color_6B0;
    pkt.flags = 10;
    pkt.alpha = 0.5f;
    fn_1_4F734(&pkt);

    if (lbl_3_bss_F0.unk_A == 5) {
        fn_1_49410();
        fn_1_495FC();
        fn_1_495B0(0x80000000);
        fn_1_4965C(2);
        fn_1_495C8(9);
        fn_1_4955C(0.5f, 0.5f);
        fn_1_496FC(bx + 90, by + 92);
        fn_1_4954C(zz - 2);
        switch (sel) {
        case 0:
            fn_1_4AE0C((const char *)(&lbl_3_data_4648.unk_0)[276 + lbl_3_bss_F0.unk_A]);
            break;
        case 1:
            fn_1_4AE0C((const char *)(&lbl_3_data_4648.unk_0)[282 + lbl_3_bss_F0.unk_A]);
            break;
        case 2:
            fn_1_4AE0C((const char *)(&lbl_3_data_4648.unk_0)[288 + lbl_3_bss_F0.unk_A]);
            break;
        default:
            fn_1_4AE0C((const char *)(&lbl_3_data_4648.unk_0)[276 + lbl_3_bss_F0.unk_A]);
            break;
        }
    }

    pkt = *(FontDrawPacket *)&lbl_1_rodata_26F8;
    switch (sel) {
    case 0:
        pkt.image = 0x8501;
        break;
    case 1:
        pkt.image = 0x8500;
        break;
    case 2:
        pkt.image = 0x8502;
        break;
    default:
        pkt.image = 0x8501;
        break;
    }
    pkt.x = bx + 90;
    pkt.y = by + 154;
    pkt.z = zz - 3;
    pkt.flags = 10;
    fn_1_4F734(&pkt);

    pkt = *(FontDrawPacket *)&lbl_1_rodata_26F8;
    pkt.image = 12;
    pkt.x = bx + 90;
    pkt.y = by + 154;
    pkt.z = zz - 2;
    pkt.flags = 10;
    fn_1_50164((FontDrawPacket *)&pkt, 136.0f, 100.0f, 8.0f, 8.0f);
    }
}
#undef PULSE
/* fzgx:end fn_3_2B778 */

/* fzgx:begin fn_3_2BFB4 */
/* Retail reads the garage's string table as lbl_3_data_3D50 + 0x8f8 + 4 * index and its two format
   strings as lbl_3_data_3D50 + 0xe58/0xe60; they are lbl_3_data_4648 (a table of pointers, 8 bytes each
   on LP64) and lbl_3_data_4BA0. */
#ifdef __MWERKS__ /* WARNING: compiler-diff device, not original code */
#define TB_V2_ROW(v2) ((v2) + 0x14f0)
#define TB_V2_ROW0(p) ((u8 *)(p) + 0x14f0)
#define TB_V2_STEP(v2, idx) ((v2) + ((idx) << 2))
#define TB_READ(v2, k) (*(u32 *)((v2) + (k)))
#define TB_STR(p, off, objoff) ((const char *)((u8 *)(p) + (off)))
#else
#define TB_V2_ROW(v2) ((u8 *)&lbl_3_data_4648)
#define TB_V2_ROW0(p) ((void)(p), (u8 *)&lbl_3_data_4648)
#define TB_V2_STEP(v2, idx) ((v2) + (idx) * sizeof(u8 *))
#define TB_READ(v2, k) ((uptr)*(u8 **)((v2) + (k) / 4 * sizeof(u8 *)))
#define TB_STR(p, off, objoff) (((void)(p), (const char *)lbl_3_data_4BA0 + (objoff)))
#endif

struct fn_3_2BFB4_lbl_3_rodata_788 {
    u8 pad_0[0x234];
    f32 unk_234;
    u8 pad_238[0x1FC];
    f32 unk_434;
    u8 pad_438[0x25C];
    f32 unk_694;
};

struct fn_3_2BFB4_lbl_3_data_3D50 {
    u8 pad_0[0x8F8];
    u8 unk_8F8[0x800];
};


#pragma opt_propagation off
void fn_3_2BFB4(void) {
    struct fn_3_2BFB4_lbl_3_data_3D50 *p_lbl_3_data_3D50;
    struct fn_3_2BFB4_lbl_3_rodata_788 *p_lbl_3_rodata_768;
    u8 * v2;
    u8 t5;
    f32 v4;
    f32 v1;
    f32 v0;
    struct { u32 a[66]; } loc_60;
    FontDrawPacket loc_8;
    uptr lab_t3;

    p_lbl_3_data_3D50 = (struct fn_3_2BFB4_lbl_3_data_3D50 *)&(*((struct fn_3_2BFB4_lbl_3_data_3D50 *)&lbl_3_data_3D50));
    p_lbl_3_rodata_768 = (struct fn_3_2BFB4_lbl_3_rodata_788 *)&(*((struct fn_3_2BFB4_lbl_3_rodata_788 *)&lbl_3_rodata_768));
    fn_1_133DBC(1);
    fn_1_134AD4();
    fn_1_13ABA8(0);
    loc_8 = *(FontDrawPacket *)&lbl_1_rodata_26F8;


    v0 = TOOLKIT_B_POOL768(p_lbl_3_rodata_768, unk_694);
    v1 = TOOLKIT_B_POOL768(p_lbl_3_rodata_768, unk_434);
    v4 = TOOLKIT_B_POOL768(p_lbl_3_rodata_768, unk_234);
    loc_8.image = (0x10000 - 31485);
    loc_8.x = v0;
    loc_8.y = v1;
    loc_8.z = v4;
    loc_8.flags = 10;
    fn_1_4F734((FontDrawPacket *)&loc_8);
    fn_1_13ABA8(0x24000000);
    if ((sptr)(*((struct fn_3_2BFB4_lbl_801A66B4 *)&lbl_801A66B4)).unk_0 == 0) {
    t5 = fn_1_B7C00();
    if ((t5 & 0x1) != 0) {
    v2 = (u8 *)(p_lbl_3_data_3D50);
    v2 = TB_V2_ROW(v2);
    v2 = TB_V2_STEP(v2, (s16)(*((struct fn_3_2BFB4_lbl_801A66B4 *)&lbl_801A66B4)).unk_0);
    lab_t3 = TB_READ(v2, 0x4f8);
    sprintf((char *)&loc_60, TB_STR(p_lbl_3_data_3D50, 0x1a4c, 8), TB_READ(v2, 0x4e0), lab_t3);
    } else {
    if ((((t5) & ((0xFF) & (0x2)))) != 0) {
    v2 = TB_V2_ROW0(p_lbl_3_data_3D50);
    v2 = TB_V2_STEP(v2, (s16)(*((struct fn_3_2BFB4_lbl_801A66B4 *)&lbl_801A66B4)).unk_0);
    lab_t3 = TB_READ(v2, 0x510);
    sprintf(((char *)&loc_60), TB_STR(p_lbl_3_data_3D50, 0x1a4c, 8), TB_READ(v2, 0x4e0), lab_t3);
    } else {
    v2 = TB_V2_ROW0(p_lbl_3_data_3D50);
    v2 = TB_V2_STEP(v2, (s16)(*((struct fn_3_2BFB4_lbl_801A66B4 *)&lbl_801A66B4)).unk_0);
    sprintf((char *)&loc_60, TB_STR(p_lbl_3_data_3D50, 0x1a54, 0x10), TB_READ(v2, 0x4e0));
    }
    }
    } else {
    v2 = TB_V2_ROW0(p_lbl_3_data_3D50);
    v2 = (u8 *)TB_V2_STEP(v2, (s16)(*((struct fn_3_2BFB4_lbl_801A66B4 *)&lbl_801A66B4)).unk_0);
    sprintf((char *)&loc_60, TB_STR(p_lbl_3_data_3D50, 0x1a54, 0x10), TB_READ(v2, 0x4e0));
    }
    fn_1_138120(&loc_60);
}
#pragma opt_propagation reset
/* fzgx:end fn_3_2BFB4 */
