/* PAL (GFZP01) regional fragments of rel/profile/profile.c: the USA blocks with the values the PAL retail object carries (data layout offsets,
   source line numbers of assert calls, symbol names of PAL's own data). USA does not build this file. */
#include "types.h"
#include "fzgx_layout.h"
#include "rel/main_rel/task_pool.h"
#include "fzgx_interior.h"
#include "rel/profile/data/lbl_16_data_0.h"
#include "rel/profile/data/lbl_16_bss_B0B8.h"
#include "font.h"
#include "rel/profile/data/lbl_16_data_82F28.h"
#include "rel/main_rel/game_mode.h"
#include "rel/profile/profile_state.h"
#include "rel/profile/profile_scene.h"
#include "game/main_rel/car_types.h"
#include "rel/profile/profile_slot.h"
#include "rel/main_rel/rob_offsets.h"

struct fn_16_2528_lbl_16_bss_860C0 {
    s16 unk_0;
    s16 unk_2;
    s16 unk_4;
    s16 unk_6;
};


struct Sub {
    u8 *handle;
    s16 id;
    u8 pad6[PROFILE_SLOT_SIZE - sizeof(u8 *) - 2];
};

struct fn_16_1038_State {
    u8 pad0[0xA];
    s16 mode;
    s16 index;
    s16 e;
    f32 a, b, c, d, e2, f;
    s16 g, h;
    u32 i;
    s16 selection;
    u8 pad32[2];
    f32 m, n, o, p, q, r;
    u32 flags;
    s16 j, k, l;
    u8 pad56[2];
    s16 busy;
    s16 cursor;
    s32 slot;
    u8 pad60[4];
    void *(*arg64)(void);
    u32 arg68;
    struct Sub subs[3];
};

typedef struct {
    u32 count;
    u32 strings;
} StringTable;

typedef struct Course {
    u8 pad0[0x24];
    StringTable *table;
} Course;

/* Fn8E7D0Part's slot 0 (rob_offsets.h places its members) */
typedef struct {
    u8 pad0[ROB_VIEW_OFF(0x8, part_unk_8)];
    struct Course *field_8;
    void *field_c;
} Slot;

/* a Rob object and the head of the slot after it (PROFILE_SLOT_SIZE bytes) */
typedef struct {
    u8 obj[ROB_VIEW_OFF(0x148, unk_148)];
    Slot slot;
    u8 pad[PROFILE_SLOT_SIZE - ROB_VIEW_OFF(0x148, unk_148) - sizeof(Slot)];
} ProfileObjSlot;

struct fn_16_14D4_State {
    u8 pad0[0x4];
    u32 status;
    u8 pad8[0x4];
    s16 index;
    u8 padE[0x3E];
    u32 flags;
    s16 j, k, l;
    u8 pad56[2];
    s16 mode;
    u8 pad5A[2];
    u32 arg5C;
    u32 arg60;
    u8 pad64[PROFILE_CAR0_PAD];
    ProfileObjSlot car0;
    ProfileObjSlot cars[3]; /* car0 and three more fill the four slots of lbl_1_bss_8B614 */
};

typedef struct fn_16_6508_ProfileState {
    u8 pad_0[0xa];
    s16 unk_a;
    s16 unk_c;
} fn_16_6508_ProfileState;


struct fn_16_2B68_lbl_1_bss_8B614 {
    u8 pad_0[0xA];
    s16 unk_A;
    u8 pad_C[0x40];
    u32 unk_4C;
    u8 pad_50[0x2];
    s16 unk_52;
    s16 unk_54;
};

struct fn_16_2EEC_lbl_1_bss_8B614 {
    u8 pad_0[0xA];
    s16 unk_A;
    u8 pad_C[0x40];
    u32 unk_4C;
    u8 pad_50[0x2];
    s16 unk_52;
    s16 unk_54;
};

struct fn_16_4490_lbl_1_bss_8B614 {
    u8 pad_0[0x30];
    s16 unk_30;
};

struct fn_16_5F18_lbl_1_bss_8B614 {
    u8 pad_0[0x30];
    s16 unk_30;
};

struct fn_16_607C_lbl_1_bss_8B614 {
    u8 pad_0[0x30];
    s16 unk_30;
};

struct fn_16_6B24_lbl_1_bss_8B614 {
    u8 pad_0[0xA];
    s16 unk_A;
    s16 unk_C;
    u8 pad_E[0x1E];
    s32 unk_2C;
};

struct fn_16_3340_ProfileMenuState {
    u8 pad0[0xA];
    s16 language;
    u8 padC[2];
    s16 scroll;
    u8 pad10[0x3C];
    u32 flags;
    u8 pad50[2];
    s16 timer;
    s16 duration;
};

struct Unk8B3A0 {
    u8 pad_0[0x9E];
    u8 unk_9E;
};

typedef struct Sig_fn_1_8D168_Fn1_8D168State {
    u8 pad[0x60];
    uptr field_60;
} Sig_fn_1_8D168_Fn1_8D168State;

#ifdef __MWERKS__
struct fn_16_910_lbl_16_data_82C1C_0_E44 {
    u8 pad_0[0x20];
    uptr unk_20;
    u32 unk_24;
    u32 unk_28;
};

struct fn_16_910_lbl_16_data_82C1C {
    struct fn_16_910_lbl_16_data_82C1C_0_E44 unk_0[1];
};
#else
struct fn_16_910_lbl_16_data_82C1C {
    ProfileScene unk_0[1];
};
#endif

struct fn_16_B24_lbl_1_bss_6EAD0 {
    uptr unk_0;
};

struct fn_16_E20_entry {
    u16 unk_0;
    u16 unk_2;
    u8 pad_4[4];
    volatile u16 unk_8; // fzgx-allow: S2 retail reloads this field on every read
    u16 unk_A;
    u8 pad_C[4];
    volatile u16 unk_10; // fzgx-allow: S2 retail reloads this field on every read
    volatile u16 unk_12; // fzgx-allow: S2 retail reloads this field on every read
};

struct Screen {
    u8 a, b, c, d;
    s16 w, h;
    s16 x, y;
    f32 sx, sy;
    u8 e;
    u8 pad15;
    u8 f;
    s8 g;
    s16 i;
    u8 pad1A[2];
    u32 j;
};

typedef struct { u8 pad0[0x1c]; void *field_1c; } Sig_fn_1_933D8_CarObject;

typedef struct { u8 pad0[0x24]; void *field_24; } Sig_fn_1_933D8_EventData;

typedef struct {
    s32 active;
    s32 entries[5];
} Sig_fn_1_8F494_Fn1_8F494_Object;

typedef struct Sig_fn_1_95120_Fn195120Data Sig_fn_1_95120_Fn195120Data;

struct Sig_fn_1_95120_Fn195120Data { u8 unk_00[0x4C]; f32 value_50; f32 value_4C; };

typedef struct Sig_fn_1_95120_Fn195120Owner Sig_fn_1_95120_Fn195120Owner;

struct Sig_fn_1_95120_Fn195120Owner { u8 unk_00[ROB_VIEW_OFF(0x8, part_unk_8)]; Sig_fn_1_95120_Fn195120Data *data; };

struct fn_16_1A24_lbl_16_data_82B34 { uptr unk_0[8]; };

struct fn_16_2054_lbl_16_data_82B54 {
    u32 unk_0[1];
};

struct fn_16_20F4_A48 {
    s8 unk_0;
    s8 unk_1;
    u8 pad_2[0xE];
};

struct fn_16_20F4_BF0 {
    u8 pad_0[0xC];
    f32 unk_C;
    u8 pad_10[0x10];
};

typedef struct Packet { u32 id; f32 x,y,z,s; u8 pad[24]; f32 v; u8 tail[24]; void *ptrs[3]; u32 last; } Packet;

typedef struct {
    u32 unk_00;
    f32 unk_04;
    f32 unk_08;
    f32 unk_0c;
    f32 unk_10;
    f32 unk_14;
    u8 pad_18[0x14];
    f32 unk_2c;
    s32 unk_30;
#if FZGX_RETAIL_LAYOUT
    u8 pad_34[0x24];
#else
    /* FontDrawPacket's host layout (0x68): the rest is copied from lbl_1_rodata_26F8 and read by fn_1_4F734. */
    u8 pad_34[0x14];
    void *pad_48[3];
    u32 pad_60;
#endif
} ProfilePacket;

struct fn_16_607C_lbl_16_rodata_AC {
    f32 unk_0;
};

/* lbl_1_data_28060's records are 0xB4 bytes on every target (data/lbl_1_data_28060.h): the name
 * pointer, never read on a host, is a 32-bit pad where pointers are wider */
typedef struct {
#if FZGX_RETAIL_LAYOUT
    const char *name;
#else
    u32 name;
#endif
    f32 unk_4;
    u8 fields_8[0xAC];
} MachineParameterRecord;

typedef ProfileMachineText fn_16_3BCC_lbl_16_bss_A8_entry;

struct fn_16_607C_lbl_801A6D00 {
    uptr unk_0;
};

struct fn_16_607C_lbl_16_rodata_1DC {
    u32 unk_0;
    u32 unk_4;
    u32 unk_8;
#ifndef __MWERKS__
    u32 pool_tail[20]; /* the PAL object is 23 words: PROFILE_POOL58_WORD reads the whole pool; MWCC schedules by declared size */
#endif
};

typedef struct ProfileCar {
    u8 pad_0[0x64];
} ProfileCar;

struct fn_16_6834_lbl_16_rodata_58 {
    u8 pad_0[0x8];
    f32 unk_8;
    u8 pad_C[0x28];
    f32 unk_34;
    u8 pad_38[0x1C];
    f32 unk_54;
    u8 pad_58[0x18];
    f32 unk_70;
    u8 pad_74[0x44];
    f32 unk_B8;
    u8 pad_BC[0xC4];
    f32 unk_180;
    u8 pad_184[0x2C];
    f32 unk_1B0;
    f32 unk_1B4;
    f32 unk_1B8;
    f32 unk_1BC;
    f32 unk_1C0;
    f32 unk_1C4;
    f32 unk_1C8;
    f32 unk_1CC;
};

struct fn_16_6B24_lbl_16_rodata_58 {
    u8 pad_0[0x10];
    f32 unk_10;
    u8 pad_14[0x18];
    f32 unk_2C;
    u8 pad_30[0x3C];
    f32 unk_6C;
    u8 pad_70[0xE0];
    f32 unk_140;
    u8 pad_144[0x5C];
    f32 unk_1A0;
    f32 unk_1A4;
    u8 pad_1A8[0x30];
    f32 unk_1DC;
    f32 unk_1E0;
};

struct fn_16_6CD8_lbl_16_rodata_58 {
    u8 pad_0[0x20];
    f32 unk_20;
    u8 pad_24[0x11C];
    f32 unk_140;
    u8 pad_144[0x5C];
    f32 unk_1A0;
};

/* fn_16_6834, fn_16_6B24 and fn_16_6CD8 read the TU's literal pool through views based at
   lbl_16_rodata_58; the data unit defines its words as separate objects (0x58..0x23C), so outside
   MWCC each member names its own object instead of relying on their link order. */
#ifdef __MWERKS__
#define PROFILE_POOL58(p, m) p->m
#else
#define PROFILE_POOL58(p, m) PROFILE_POOL58_##m
extern const f32 lbl_16_rodata_60;
extern const f32 lbl_16_rodata_8C;
extern const f32 lbl_16_rodata_C8;
extern const f32 lbl_16_rodata_110;
extern const f32 lbl_16_rodata_1D8;
extern const f32 lbl_16_rodata_68;
extern const f32 lbl_16_rodata_84;
extern const f32 lbl_16_rodata_C4;
extern const f32 lbl_16_rodata_198;
extern const f32 lbl_16_rodata_78;
#define PROFILE_POOL58_WORD(i) (*(const f32 *)((const u8 *)&lbl_16_rodata_1DC + 4 * (i)))
#define PROFILE_POOL58_unk_8 lbl_16_rodata_60
#define PROFILE_POOL58_unk_10 lbl_16_rodata_68
#define PROFILE_POOL58_unk_20 lbl_16_rodata_78
#define PROFILE_POOL58_unk_2C lbl_16_rodata_84
#define PROFILE_POOL58_unk_34 lbl_16_rodata_8C
#define PROFILE_POOL58_unk_54 (*(const f32 *)lbl_16_rodata_AC)
#define PROFILE_POOL58_unk_6C lbl_16_rodata_C4
#define PROFILE_POOL58_unk_70 lbl_16_rodata_C8
#define PROFILE_POOL58_unk_B8 lbl_16_rodata_110
#define PROFILE_POOL58_unk_140 lbl_16_rodata_198
#define PROFILE_POOL58_unk_180 lbl_16_rodata_1D8
#define PROFILE_POOL58_unk_1A0 PROFILE_POOL58_WORD(7)
#define PROFILE_POOL58_unk_1A4 PROFILE_POOL58_WORD(8)
#define PROFILE_POOL58_unk_1B0 PROFILE_POOL58_WORD(11)
#define PROFILE_POOL58_unk_1B4 PROFILE_POOL58_WORD(12)
#define PROFILE_POOL58_unk_1B8 PROFILE_POOL58_WORD(13)
/* PAL keeps 12.0f apart (.rodata 0x154, not in the table at 0x1EC): the words after it sit one index lower than USA */
extern const u32 rgn_lbl_16_rodata_154;
#define PROFILE_POOL58_unk_1BC (*(const f32 *)&rgn_lbl_16_rodata_154)
#define PROFILE_POOL58_unk_1C0 PROFILE_POOL58_WORD(14)
#define PROFILE_POOL58_unk_1C4 PROFILE_POOL58_WORD(15)
#define PROFILE_POOL58_unk_1C8 PROFILE_POOL58_WORD(16)
#define PROFILE_POOL58_unk_1CC PROFILE_POOL58_WORD(17)
#define PROFILE_POOL58_unk_1DC PROFILE_POOL58_WORD(21)
#define PROFILE_POOL58_unk_1E0 PROFILE_POOL58_WORD(22)
#endif

struct ProfileMenuState {
    u8 pad0[0xA];
    s16 language;
    u8 padC[0x40];
    u32 flags;
    u8 pad50[2];
    s16 timer;
    s16 duration;
};

struct fn_16_2560_2_State { u8 pad[10]; s16 mode; };

typedef struct fn_16_2560_2_FontVertex {
f32 x, y, z;
} fn_16_2560_2_FontVertex;

typedef struct fn_16_2560_2_FontDrawPacket fn_16_2560_2_FontDrawPacket;

struct fn_16_2560_2_FontDrawPacket {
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
void* pixels;
fn_16_2560_2_FontDrawPacket* secondary;
void (*vertex_callback)(fn_16_2560_2_FontDrawPacket* packet, fn_16_2560_2_FontVertex* vertices);
u32 unk_54;
};
extern Struct_lbl_1_bss_8B614 lbl_1_bss_8B614;
extern struct Unk8B3A0 lbl_1_bss_8B3A0;
extern void (*lbl_1_bss_7167C)(void);
extern void (*lbl_1_bss_71680)(void);
extern void (*lbl_1_bss_71684)(void);
extern u32 lbl_801A66B4;
extern u32 lbl_801A6410;
#ifdef __MWERKS__
extern s16 lbl_1_bss_96A;
#endif
extern void fn_16_96C(u32);
extern void fn_16_9EC(void);
extern void fn_16_910(void);
extern void * fn_16_B10(void);
extern void fn_16_A34(void);
extern void fn_80008BEC(void *dest, int value, u32 size);
extern void fn_1_4BB0(void);
extern void fn_8006CE1C(f32 alpha);
extern void *fn_1_45D0(int heap, s32 size, const char *file, int line);
extern void fn_1_3CF0(void *, u32);
extern uptr fn_1_435C(uptr value);
extern s32 fn_1_3F8C(char *name, void *func, void *arg, u32 priority);
extern u32 fn_1_7BA08(u16 maxLights, u16 maxSpecs, u16 maxSets);
extern void fn_1_7BA48(u8 *buf);
extern void fn_1_A0680(void);
extern void fn_1_47F74(s32 index);
extern void fn_1_411A4(u32 index);
extern u16 fn_1_A5D88(void);
extern void fn_1_8CED0(void *, u16, u16);
extern void fn_1_8D0A4(void *);
extern void fn_1_545B8(void);
extern void fn_1_7BAF8(u8 *buf);
#ifdef __MWERKS__
extern uptr lbl_16_bss_150;
#endif
extern s32 lbl_16_bss_21C;
extern s16 lbl_16_bss_B060[41];
extern s16 lbl_16_bss_B0B2;
extern u32 lbl_16_data_82B00;
extern void _epilog(void);
extern u32 fn_16_A38(void);
extern void fn_16_AA8(void);
extern void fn_16_B24(void);
extern void fn_16_CAC(void);
extern void fn_16_DC8(u32);
extern s16 fn_16_E20(void);
extern void fn_1_4A00(s32 enabled, u8 mode, void *value);
extern int fn_1_4C10(void);
extern s32 fn_1_F7BE4(s32 arg0);
#ifdef __MWERKS__
extern u32 lbl_16_bss_0[42];
#endif
extern void fn_1_412A0(u32 index);
extern u32 fn_1_467F4(void);
extern void fn_1_A0AA4(void);
extern u32 lbl_16_data_82BF8;
extern void fn_1_3308(void);
extern void fn_1_41A8(void);
extern void fn_1_451E4(void);
extern void fn_1_469BC(void);
extern void fn_1_46B4(int heap, void *ptr, const char *file, int line);
extern void fn_1_48140(int index);
extern void fn_1_8D168(Sig_fn_1_8D168_Fn1_8D168State *);
extern void fn_1_D3214(void);
extern void VIWaitForRetrace(void);
#ifdef __MWERKS__
extern s16 lbl_1_bss_962;
#endif
extern struct fn_16_910_lbl_16_data_82C1C lbl_16_data_82C1C;
extern uptr lbl_1_bss_71688;
extern uptr lbl_1_bss_7168C;
#ifdef __MWERKS__
extern u16 lbl_1_bss_968;
#endif
#ifdef __MWERKS__
extern u32 lbl_16_bss_14C;
#endif
extern void fn_1_3CC4(void);
extern void fn_1_407C(void);
extern struct fn_16_B24_lbl_1_bss_6EAD0 lbl_1_bss_6EAD0;
extern void fn_16_4E90(void);
extern void fn_1_A1588(void *h, u8 track);
extern u32 lbl_16_bss_B0B4;
extern u32 lbl_16_data_82D3C;
extern void fn_1_426C(u32 arg0);
extern struct fn_16_E20_entry lbl_1_bss_9F8[];
extern void fn_1_A2D84(u32 arg0);
#ifdef __MWERKS__
extern u8 fn_16_1038__fzgx_offset_0[];
extern u8 fn_16_14D4__fzgx_offset_0[];
extern u8 fn_16_18CC__fzgx_offset_0[];
extern u8 fn_16_1D18__fzgx_offset_0[];
extern u8 fn_16_1F1C__fzgx_offset_0[];
extern u8 fn_16_2054__fzgx_offset_0[];
extern u8 fn_16_2328__fzgx_offset_0[];
extern u8 fn_16_23A8__fzgx_offset_0[];
extern u8 fn_16_24A4__fzgx_offset_0[];
extern u8 fn_16_B24__fzgx_offset_0[];
extern u8 fn_16_CAC__fzgx_offset_0[];
extern u8 fn_16_DC8__fzgx_offset_0[];
extern u8 fn_1_12B4__fzgx_offset_0[];
extern u8 fn_1_12FC__fzgx_offset_0[];
extern u8 fn_1_1300__fzgx_offset_0[];
extern u8 lbl_16_data_82B10__fzgx_offset_0[];
extern u8 lbl_16_data_82B1C__fzgx_offset_0[];
extern u8 lbl_16_data_82B28__fzgx_offset_0[];
#else
FZGX_OWNER(fn_16_1038);
FZGX_OWNER(fn_16_14D4);
FZGX_OWNER(fn_16_18CC);
FZGX_OWNER(fn_16_1D18);
FZGX_OWNER(fn_16_1F1C);
FZGX_OWNER(fn_16_2054);
FZGX_OWNER(fn_16_2328);
FZGX_OWNER(fn_16_23A8);
FZGX_OWNER(fn_16_24A4);
FZGX_OWNER(fn_16_B24);
FZGX_OWNER(fn_16_CAC);
FZGX_OWNER(fn_16_DC8);
FZGX_OWNER(fn_1_12B4);
FZGX_OWNER(fn_1_12FC);
FZGX_OWNER(fn_1_1300);
FZGX_OWNER(lbl_16_data_82B10);
FZGX_OWNER(lbl_16_data_82B1C);
FZGX_OWNER(lbl_16_data_82B28);
#define fn_16_1038__fzgx_offset_0 ((u8 *)(fn_16_1038__fzgx_owner + 0x0))
#define fn_16_14D4__fzgx_offset_0 ((u8 *)(fn_16_14D4__fzgx_owner + 0x0))
#define fn_16_18CC__fzgx_offset_0 ((u8 *)(fn_16_18CC__fzgx_owner + 0x0))
#define fn_16_1D18__fzgx_offset_0 ((u8 *)(fn_16_1D18__fzgx_owner + 0x0))
#define fn_16_1F1C__fzgx_offset_0 ((u8 *)(fn_16_1F1C__fzgx_owner + 0x0))
#define fn_16_2054__fzgx_offset_0 ((u8 *)(fn_16_2054__fzgx_owner + 0x0))
#define fn_16_2328__fzgx_offset_0 ((u8 *)(fn_16_2328__fzgx_owner + 0x0))
#define fn_16_23A8__fzgx_offset_0 ((u8 *)(fn_16_23A8__fzgx_owner + 0x0))
#define fn_16_24A4__fzgx_offset_0 ((u8 *)(fn_16_24A4__fzgx_owner + 0x0))
#define fn_16_B24__fzgx_offset_0 ((u8 *)(fn_16_B24__fzgx_owner + 0x0))
#define fn_16_CAC__fzgx_offset_0 ((u8 *)(fn_16_CAC__fzgx_owner + 0x0))
#define fn_16_DC8__fzgx_offset_0 ((u8 *)(fn_16_DC8__fzgx_owner + 0x0))
#define fn_1_12B4__fzgx_offset_0 ((u8 *)(fn_1_12B4__fzgx_owner + 0x0))
#define fn_1_12FC__fzgx_offset_0 ((u8 *)(fn_1_12FC__fzgx_owner + 0x0))
#define fn_1_1300__fzgx_offset_0 ((u8 *)(fn_1_1300__fzgx_owner + 0x0))
#define lbl_16_data_82B10__fzgx_offset_0 ((u8 *)(lbl_16_data_82B10__fzgx_owner + 0x0))
#define lbl_16_data_82B1C__fzgx_offset_0 ((u8 *)(lbl_16_data_82B1C__fzgx_owner + 0x0))
#define lbl_16_data_82B28__fzgx_offset_0 ((u8 *)(lbl_16_data_82B28__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
extern s16 lbl_1_bss_966;
#endif
extern s16 lbl_16_bss_860B8;
extern u8 lbl_16_bss_220[];
extern void fn_16_6508(void);
extern void fn_1_49410(void);
extern void fn_1_495B0(u32 value);
extern void fn_1_4965C(u8 value);
extern void fn_1_4955C(f32 value1, f32 value2);
extern void fn_1_49590(f32 value);
extern u8 *fn_1_4D784(s32 wordWrap, s32 hyphenate, s32 kinsoku, s32 width, u8 *out, const char *fmt, ...);
extern char *strcpy(char *dst, const char *src);
extern s32 fn_1_4B16C(const char *text);
extern s32 fn_1_12CB04(s16 arg);
extern s32 fn_1_46838(u32 arg0);
extern s16 fn_1_12C930(s16 arg0);
extern u8 *fn_1_12D254(s32 arg0, s32 arg1);
extern s32 fn_1_465D0(char *path, s32 arg1);
extern s16 fn_1_12CCB0(s16 arg0, s16 arg1);
extern s32 fn_1_46B44(void (*callback)(void *), void *arg);
extern s32 fn_1_80CC4(s32 id, s32 mode, s32 suffix, void *arg3);
extern void fn_1_12AB38(void *arg0);
extern void fn_1_80270(void *arg0, void *arg1);
extern void fn_800713E0(void *, void *);
extern void fn_1_8019C(void *arg0);
extern void fn_1_A1964(u8 arg);
extern u32 lbl_801A66C0;
extern char lbl_1_bss_198[];
extern char *lbl_1_data_370[];
extern struct Screen lbl_1_bss_58;
extern s16 fn_16_1A24(void);
extern void fn_1_8F198(void *, s32, u32, u32);
extern int fn_1_41488(StringTable *table, const char *value);
extern void fn_1_933D8(void *, Slot *, u16);
extern void fn_1_8F62C(void *car);
extern int sprintf(char *s, const char *format, ...);
extern void fn_16_18CC(void);
extern void fn_16_1D18(void);
extern void fn_16_1F1C(void);
extern void fn_16_2054(void);
extern s32 fn_16_20F4(void);
extern void fn_16_2328(void);
extern void fn_16_23A8(void);
extern void fn_16_24A4(u32);
extern s32 fn_16_24FC(void);
extern void fn_16_2528(void);
extern void fn_1_8F494(Sig_fn_1_8F494_Fn1_8F494_Object *);
extern void fn_1_80F1C(s32 arg0, void *arg1);
extern s32 fn_1_95120(Sig_fn_1_95120_Fn195120Owner *);
extern struct fn_16_1A24_lbl_16_data_82B34 lbl_16_data_82B34;
extern u32 fn_1_FA1A8(u32 arg0);
extern void fn_16_6B24(void);
extern struct fn_16_2054_lbl_16_data_82B54 lbl_16_data_82B54;
extern struct fn_16_20F4_A48 lbl_1_bss_A48[];
extern struct fn_16_20F4_BF0 lbl_1_bss_BF0[];
extern u32 lbl_16_data_82D98;
extern void fn_16_6CD8(void);
extern struct fn_16_2528_lbl_16_bss_860C0 lbl_16_bss_860C0;
extern u32 fn_80074188(u32 arg0, u32 arg1, u32 arg2, u32 arg3);
extern s8 fn_1_A5DC4(void);
extern void fn_1_494DC(s16 index);
extern void fn_1_49738(void (*)(void));
extern void fn_1_52250(void *, void *);
extern void fn_1_49748(f32 value);
extern void fn_1_4962C(void);
extern void fn_1_495A0(f32 value);
extern void fn_1_496FC(f32 value1, f32 value2);
extern void fn_1_49644(void);
extern void fn_1_4954C(f32 value);
#include "font_color.h"
extern void fn_1_495C8(u8 value);
extern void fn_1_495FC(void);
extern f32 fn_1_4B068(const char *text);
extern char *lbl_1_data_212A8[];
extern char *lbl_1_data_21078[];
#ifdef __MWERKS__
extern u8 lbl_16_data_82DB0__fzgx_offset_0[];
extern u8 lbl_16_data_82DB4__fzgx_offset_0[];
extern u8 lbl_16_data_82DB8__fzgx_offset_0[];
extern u8 lbl_16_data_82DC0__fzgx_offset_0[];
extern u8 lbl_16_data_82DD0__fzgx_offset_0[];
extern u8 lbl_16_data_82DEC__fzgx_offset_0[];
extern u8 lbl_16_data_82E10__fzgx_offset_0[];
extern u8 lbl_16_data_82E1C__fzgx_offset_0[];
extern u8 lbl_16_data_82E24__fzgx_offset_0[];
extern u8 lbl_16_data_82E3C__fzgx_offset_0[];
extern u8 lbl_16_data_82E48__fzgx_offset_0[];
extern u8 lbl_16_data_82E54__fzgx_offset_0[];
extern u8 lbl_16_data_82E64__fzgx_offset_0[];
extern u8 lbl_16_data_82E70__fzgx_offset_0[];
extern u8 lbl_16_data_82E78__fzgx_offset_0[];
extern u8 lbl_16_data_82E80__fzgx_offset_0[];
extern u8 lbl_16_data_82E88__fzgx_offset_0[];
extern u8 lbl_16_data_82E90__fzgx_offset_0[];
extern u8 lbl_16_data_82E98__fzgx_offset_0[];
extern u8 lbl_16_data_82EA0__fzgx_offset_0[];
extern u8 lbl_16_data_82EA8__fzgx_offset_0[];
extern u8 lbl_16_data_82EB0__fzgx_offset_0[];
extern u8 lbl_16_data_82EBC__fzgx_offset_0[];
extern u8 lbl_16_data_82EC4__fzgx_offset_0[];
extern u8 lbl_16_data_82ECC__fzgx_offset_0[];
extern u8 lbl_16_data_82EDC__fzgx_offset_0[];
extern u8 lbl_16_data_82EE8__fzgx_offset_0[];
extern u8 lbl_16_data_82EF8__fzgx_offset_0[];
extern u8 lbl_16_data_82F08__fzgx_offset_0[];
extern u8 lbl_16_data_82F18__fzgx_offset_0[];
#else
FZGX_OWNER(lbl_16_data_82DB0);
FZGX_OWNER(lbl_16_data_82DB4);
FZGX_OWNER(lbl_16_data_82DB8);
FZGX_OWNER(lbl_16_data_82DC0);
FZGX_OWNER(lbl_16_data_82DD0);
FZGX_OWNER(lbl_16_data_82DEC);
FZGX_OWNER(lbl_16_data_82E10);
FZGX_OWNER(lbl_16_data_82E1C);
FZGX_OWNER(lbl_16_data_82E24);
FZGX_OWNER(lbl_16_data_82E3C);
FZGX_OWNER(lbl_16_data_82E48);
FZGX_OWNER(lbl_16_data_82E54);
FZGX_OWNER(lbl_16_data_82E64);
FZGX_OWNER(lbl_16_data_82E70);
FZGX_OWNER(lbl_16_data_82E78);
FZGX_OWNER(lbl_16_data_82E80);
FZGX_OWNER(lbl_16_data_82E88);
FZGX_OWNER(lbl_16_data_82E90);
FZGX_OWNER(lbl_16_data_82E98);
FZGX_OWNER(lbl_16_data_82EA0);
FZGX_OWNER(lbl_16_data_82EA8);
FZGX_OWNER(lbl_16_data_82EB0);
FZGX_OWNER(lbl_16_data_82EBC);
FZGX_OWNER(lbl_16_data_82EC4);
FZGX_OWNER(lbl_16_data_82ECC);
FZGX_OWNER(lbl_16_data_82EDC);
FZGX_OWNER(lbl_16_data_82EE8);
FZGX_OWNER(lbl_16_data_82EF8);
FZGX_OWNER(lbl_16_data_82F08);
FZGX_OWNER(lbl_16_data_82F18);
#define lbl_16_data_82DB0__fzgx_offset_0 ((u8 *)(lbl_16_data_82DB0__fzgx_owner + 0x0))
#define lbl_16_data_82DB4__fzgx_offset_0 ((u8 *)(lbl_16_data_82DB4__fzgx_owner + 0x0))
#define lbl_16_data_82DB8__fzgx_offset_0 ((u8 *)(lbl_16_data_82DB8__fzgx_owner + 0x0))
#define lbl_16_data_82DC0__fzgx_offset_0 ((u8 *)(lbl_16_data_82DC0__fzgx_owner + 0x0))
#define lbl_16_data_82DD0__fzgx_offset_0 ((u8 *)(lbl_16_data_82DD0__fzgx_owner + 0x0))
#define lbl_16_data_82DEC__fzgx_offset_0 ((u8 *)(lbl_16_data_82DEC__fzgx_owner + 0x0))
#define lbl_16_data_82E10__fzgx_offset_0 ((u8 *)(lbl_16_data_82E10__fzgx_owner + 0x0))
#define lbl_16_data_82E1C__fzgx_offset_0 ((u8 *)(lbl_16_data_82E1C__fzgx_owner + 0x0))
#define lbl_16_data_82E24__fzgx_offset_0 ((u8 *)(lbl_16_data_82E24__fzgx_owner + 0x0))
#define lbl_16_data_82E3C__fzgx_offset_0 ((u8 *)(lbl_16_data_82E3C__fzgx_owner + 0x0))
#define lbl_16_data_82E48__fzgx_offset_0 ((u8 *)(lbl_16_data_82E48__fzgx_owner + 0x0))
#define lbl_16_data_82E54__fzgx_offset_0 ((u8 *)(lbl_16_data_82E54__fzgx_owner + 0x0))
#define lbl_16_data_82E64__fzgx_offset_0 ((u8 *)(lbl_16_data_82E64__fzgx_owner + 0x0))
#define lbl_16_data_82E70__fzgx_offset_0 ((u8 *)(lbl_16_data_82E70__fzgx_owner + 0x0))
#define lbl_16_data_82E78__fzgx_offset_0 ((u8 *)(lbl_16_data_82E78__fzgx_owner + 0x0))
#define lbl_16_data_82E80__fzgx_offset_0 ((u8 *)(lbl_16_data_82E80__fzgx_owner + 0x0))
#define lbl_16_data_82E88__fzgx_offset_0 ((u8 *)(lbl_16_data_82E88__fzgx_owner + 0x0))
#define lbl_16_data_82E90__fzgx_offset_0 ((u8 *)(lbl_16_data_82E90__fzgx_owner + 0x0))
#define lbl_16_data_82E98__fzgx_offset_0 ((u8 *)(lbl_16_data_82E98__fzgx_owner + 0x0))
#define lbl_16_data_82EA0__fzgx_offset_0 ((u8 *)(lbl_16_data_82EA0__fzgx_owner + 0x0))
#define lbl_16_data_82EA8__fzgx_offset_0 ((u8 *)(lbl_16_data_82EA8__fzgx_owner + 0x0))
#define lbl_16_data_82EB0__fzgx_offset_0 ((u8 *)(lbl_16_data_82EB0__fzgx_owner + 0x0))
#define lbl_16_data_82EBC__fzgx_offset_0 ((u8 *)(lbl_16_data_82EBC__fzgx_owner + 0x0))
#define lbl_16_data_82EC4__fzgx_offset_0 ((u8 *)(lbl_16_data_82EC4__fzgx_owner + 0x0))
#define lbl_16_data_82ECC__fzgx_offset_0 ((u8 *)(lbl_16_data_82ECC__fzgx_owner + 0x0))
#define lbl_16_data_82EDC__fzgx_offset_0 ((u8 *)(lbl_16_data_82EDC__fzgx_owner + 0x0))
#define lbl_16_data_82EE8__fzgx_offset_0 ((u8 *)(lbl_16_data_82EE8__fzgx_owner + 0x0))
#define lbl_16_data_82EF8__fzgx_offset_0 ((u8 *)(lbl_16_data_82EF8__fzgx_owner + 0x0))
#define lbl_16_data_82F08__fzgx_offset_0 ((u8 *)(lbl_16_data_82F08__fzgx_owner + 0x0))
#define lbl_16_data_82F18__fzgx_offset_0 ((u8 *)(lbl_16_data_82F18__fzgx_owner + 0x0))
#endif
extern const FontDrawPacket lbl_1_rodata_26F8;
extern char lbl_16_data_83430[];
extern void fn_1_50190(void *arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5);
extern u32 lbl_16_data_83380[44];
extern void *fn_1_7F49C(s16 arg0, s16 arg1, void *arg2);
extern MachineParameterRecord lbl_1_data_28060[];
extern s32 lbl_1_data_416B8[][3];
#ifdef __MWERKS__
extern fn_16_3BCC_lbl_16_bss_A8_entry *lbl_16_bss_A8[];
#endif
extern void fn_1_50164(FontDrawPacket *, f32, f32, f32, f32);
extern sptr fn_1_14EE00(s16 arg0, void *arg1, s16 arg2);
extern u32 lbl_16_data_830C0[][4];
extern u8 lbl_16_data_83440[];
extern void fn_1_51564(u16 first, u16 second, u16 third, u16 fourth, u16 fifth, u16 sixth);
extern void fn_1_5158C(FontDrawPacket *packet, u32 color, s16 x, s16 y);
extern size_t strlen(const char *str);
extern f32 fn_1_4B040(const char *text);
extern u16 fn_1_A5DB0(void);
extern s16 fn_1_F7B80(void);
extern f32 lbl_8006D188(s16);
extern void fn_16_4490(s16 arg0, u32 arg1, u32 arg2, u32 arg3, f32 arg4, f32 arg5, f32 arg6);
extern void fn_16_2B68(s16 index);
extern void fn_1_138120(void* arg0);
extern u16 fn_1_48690(u32 unused);
#ifndef __MWERKS__
extern u16 fn_1_486C4(u32 value); /* host: as profile.c; the MWCC unit calls it unprototyped */
#endif
extern void fn_1_133DBC(s32 arg0);
extern void fn_1_134AD4(void);
extern void fn_1_13ABA8(u32 arg0);
extern u32 lbl_801A66A0[];
extern uptr lbl_801A6D00[];
extern void fn_1_870BC(void *, u32, void *, u32, u32, f32);
extern u32 lbl_1_data_1E5C0;
extern void mathutil_mtxA_rotate_x(u32);
extern void mathutil_mtxA_rotate_y(u32);
extern void fn_1_F7870(void *value);
extern void fn_8006F038(void *, void *, s16);
extern void fn_80072558(void);
extern void lbl_8006D758(void);
extern void lbl_8006DB74(void *);
extern void lbl_8006DCDC(void);
extern void lbl_8006DFE8(void *);
extern void lbl_8006E14C(f32);
extern f32 fn_16_6834();
extern void lbl_8006E0A4(void *);
#ifdef __MWERKS__
extern struct fn_16_6834_lbl_16_rodata_58 lbl_16_rodata_58;
#else
extern const u32 lbl_16_rodata_58;
#endif
#ifdef __MWERKS__
extern f32 lbl_16_bss_154[50];
#endif
extern char lbl_16_data_83500[33];
extern void fn_16_2560(s16 input);
extern void fn_16_2EEC(s16 index, s16 x, s16 y);
extern void fn_16_3BCC(s16 arg0, s16 x, s16 y);
extern s32 fn_16_69B8(uptr arg0);
extern u32 fn_1_8D3F8(void *, void *, void *, void *);
extern u32 lbl_16_data_83524;
extern const u32 lbl_16_rodata_AC[];
extern void fn_1_4966C(f32 value1, f32 value2);
extern struct fn_16_607C_lbl_16_rodata_1DC lbl_16_rodata_1DC;
extern void fn_1_8E728(void *, u32);
extern void fn_1_9250C(void *arg0);
extern void lbl_8006D7DC(void *);
extern s32 fn_16_607C(uptr arg0);
extern const s16 lbl_1_rodata_8558[42];
extern s32 fn_16_5F18(uptr arg0);
extern void fn_16_61D4(void);
extern void fn_16_3340(s16 arg0);

/* fzgx:begin fn_16_2EEC */
#pragma section code_type ".fzgxpool"
static const u32 fn_16_2EEC_fzgx_pool_table1[1] = {0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_2EEC_fzgx_pool_keepp1(void) { const u32 *volatile cp; cp = fn_16_2EEC_fzgx_pool_table1; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_16_2EEC_fzgx_pool_prime2(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 20.0f;
    s = 10.0f;
    s = 0.6000000238418579f;
    s = 456.0f;
    s = 0.125f;
    s = 5.0f;
    s = 1.4444444179534912f;
    s = 1.0f;
    s = 46.0f;
    s = 52.0f;
    s = 0.5f;
    s = 71.0f;
    s = 22.0f;
}
static const u32 fn_16_2EEC_fzgx_pool_pal3[1] = {0x43050000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_2EEC_fzgx_pool_keepp3(void) { const u32 *volatile cp; cp = fn_16_2EEC_fzgx_pool_pal3; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_16_2EEC_fzgx_pool_prime4(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 98.0f;
    s = 93.38823699951172f;
    s = 0.7686274647712708f;
    d = 4503601774854144.0;
}
static const u32 fn_16_2EEC_fzgx_pool_table5[1] = {0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_2EEC_fzgx_pool_keepp5(void) { const u32 *volatile cp; cp = fn_16_2EEC_fzgx_pool_table5; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_16_2EEC_fzgx_pool_prime6(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.0f;
    s = 32.0f;
    s = 28.0f;
    s = 69.0f;
    s = 338.0f;
    s = 504.0f;
    s = 24.0f;
    s = 8.0f;
    s = 0.7777777910232544f;
    s = 79.0f;
    s = 343.0f;
}
static const u32 fn_16_2EEC_fzgx_pool_pal7[1] = {0x42820000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_2EEC_fzgx_pool_keepp7(void) { const u32 *volatile cp; cp = fn_16_2EEC_fzgx_pool_pal7; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_16_2EEC_fzgx_pool_prime8(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 155.0f;
}
static const u32 fn_16_2EEC_fzgx_pool_pal9[1] = {0x437F0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_2EEC_fzgx_pool_keepp9(void) { const u32 *volatile cp; cp = fn_16_2EEC_fzgx_pool_pal9; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_16_2EEC_fzgx_pool_prime10(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 365.0f;
}
static const u32 fn_16_2EEC_fzgx_pool_table7[1] = {0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_2EEC_fzgx_pool_keepp11(void) { const u32 *volatile cp; cp = fn_16_2EEC_fzgx_pool_table7; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_16_2EEC_fzgx_pool_prime12(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 44.0f;
    s = 248.0f;
    s = 6.0f;
}
#pragma section code_type ".text"

#define CLAMP01(v) (((v) < 0.0f) ? 0.0f : (((v) > 1.0f) ? 1.0f : (v)))

#define fn_16_2EEC_state (*(struct fn_16_2EEC_lbl_1_bss_8B614 *)&lbl_1_bss_8B614)

void fn_16_2EEC(s16 index, s16 x, s16 y) {
    FontDrawPacket packet;
    u32 buf[16];
    u32 color;
    f32 alpha;
    f32 ratio;
    f32 t0;
    f32 t1;
    s16 width;

    if (fn_16_2EEC_state.unk_4C & 0x80000000) {
        /* the divide by 2.0f becomes a multiply by the pooled 0.5 */
        ratio = fn_16_2EEC_state.unk_52 / (fn_16_2EEC_state.unk_54 / 2.0f);
        t0 = CLAMP01(ratio);
        ratio = (fn_16_2EEC_state.unk_52 - fn_16_2EEC_state.unk_54 / 2.0f) / (fn_16_2EEC_state.unk_54 / 2.0f);
        t1 = CLAMP01(ratio);
        if (fn_16_2EEC_state.unk_4C & 0x10000000) {
            alpha = t1;
            width = (32.0f + (f32) (44.0f * t0));
        } else if (fn_16_2EEC_state.unk_4C & 0x08000000) {
            width = (32.0f + (f32) (44.0f * (1.0f - t1)));
            alpha = 1.0f - t0;
        } else {
            alpha = 1.0f;
            width = 0x4C;
        }
    } else {
        width = 0x4C;
        alpha = 1.0f;
    }

    packet = lbl_1_rodata_26F8;
    packet.image = 0x9306;
    packet.x = x;
    packet.y = y;
    packet.z = 1.0f;
    packet.alpha = 0.6f;
    fn_1_50190(&packet, 248.0f, width, 5.0f, 5.0f, 24.0f, 8.0f);

    fn_1_49410();
    fn_1_494DC(5);
    fn_1_495B0(0x80000000);
    fn_1_49738((void (*)(void))fn_1_52250);
    fn_1_49748(5.0f);
    fn_1_4955C(0.7777778f, 0.7777778f);
    fn_1_4962C();
    fn_1_495A0(1.0f);
    fn_1_496FC(x + 10, y + 5);
    color = fn_16_2EEC_fzgx_pool_table7[0];
    fn_1_49514(FONT_COLOR_WORD_AT(&color));
    fn_1_4954C(0.5f);
    fn_1_4AE0C((const char *)(&lbl_16_data_82F28.at_78)[fn_16_2EEC_state.unk_A]);

    packet = lbl_1_rodata_26F8;
    packet.image = lbl_16_data_83380[index];
    packet.x = x + 0x7C;
    packet.y = y + 0x29;
    if (fn_16_2EEC_state.unk_A != 5) {
        packet.y += 6.0f;
    }
    packet.alpha = alpha;
    packet.z = 0.5f;
    packet.flags = 10;
    fn_1_4F734(&packet);

    if (fn_16_2EEC_state.unk_A == 5) {
        fn_1_49410();
        fn_1_495B0(0x80000000);
        fn_1_4965C(2);
        fn_1_4955C(0.5f, 0.5f);
        fn_1_495C8(9);
        fn_1_496FC(x + 0x7C, y + 0x40);
        fn_1_495A0(alpha);
        fn_1_4954C(0.5f);
        fn_1_4AE0C(fn_1_7F49C(index, fn_16_2EEC_state.unk_A, buf));
    }
}
#undef fn_16_2EEC_state
#undef CLAMP01
/* fzgx:end fn_16_2EEC */

/* fzgx:begin fn_16_4490 */
struct fn_16_4490_Copy88 { u32 a[18]; void *ptrs[3]; u32 tail; };

const u32 fn_16_4490__fzgx_pool_pool_0[8] = {0xFFFF0000,0x41A00000,0x41200000,0x3F19999A,0x43E40000,0x3E000000,0x40A00000,0x3FB8E38E};
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_16_4490_fzgx_pool_prime1(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 1.0f;
}
static const u32 fn_16_4490_fzgx_pool_pal2[9] = {0x42380000,0x42500000,0x3F000000,0x428E0000,0x41B00000,0x43050000,0x42C40000,0x42BAC6C7,0x3F44C4C5};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_4490_fzgx_pool_keepp2(void) { const u32 *volatile cp; cp = fn_16_4490_fzgx_pool_pal2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_16_4490_fzgx_pool_prime3(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 4503601774854144.0;
}
static const u32 fn_16_4490_fzgx_pool_pal4[45] = {0xFFFF0000,0x00000000,0x42000000,0x41E00000,0x428A0000,0x43A90000,0x43FC0000,0x41C00000,0x41000000,0x3F471C72,0x429E0000,0x43AB8000,0x42820000,0x431B0000,0x437F0000,0x43B68000,0xFFFF0000,0x42300000,0x43780000,0x40C00000,0xFFFF0000,0x43F00000,0x430E0000,0x436C0000,0x42CC0000,0x42D60000,0x43610000,0x3F200000,0x430D0000,0x40E00000,0x43360B61,0x43340000,0x43060000,0x3DCCCCCD,0x3F40C0C1,0x3E99999A,0x43B40000,0x00000000,0x43300000,0x00000000,0xFFFF0000,0x41980000,0x42B80000,0x41400000,0x41880000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_4490_fzgx_pool_keepp4(void) { const u32 *volatile cp; cp = fn_16_4490_fzgx_pool_pal4; }  /* fzgx-allow: S2 pool primer sink */
const u32 fn_16_4490__fzgx_pool_pool_f4[1] = {0x00FFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_4490_fzgx_pool_keepp5(void) { const u32 *volatile cp; cp = fn_16_4490__fzgx_pool_pool_f4; }  /* fzgx-allow: S2 pool primer sink */
const u32 fn_16_4490__fzgx_pool_pool_f8[1] = {0x00FFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_4490_fzgx_pool_keepp6(void) { const u32 *volatile cp; cp = fn_16_4490__fzgx_pool_pool_f8; }  /* fzgx-allow: S2 pool primer sink */
const u32 fn_16_4490__fzgx_pool_pool_fc[1] = {0x00FFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_4490_fzgx_pool_keepp7(void) { const u32 *volatile cp; cp = fn_16_4490__fzgx_pool_pool_fc; }  /* fzgx-allow: S2 pool primer sink */
const u32 fn_16_4490__fzgx_pool_pool_100[1] = {0x00FFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_4490_fzgx_pool_keepp8(void) { const u32 *volatile cp; cp = fn_16_4490__fzgx_pool_pool_100; }  /* fzgx-allow: S2 pool primer sink */
const u32 fn_16_4490__fzgx_pool_pool_104[1] = {0x00FFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_4490_fzgx_pool_keepp9(void) { const u32 *volatile cp; cp = fn_16_4490__fzgx_pool_pool_104; }  /* fzgx-allow: S2 pool primer sink */
const u32 fn_16_4490__fzgx_pool_pool_108[1] = {0x00FFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_4490_fzgx_pool_keepp10(void) { const u32 *volatile cp; cp = fn_16_4490__fzgx_pool_pool_108; }  /* fzgx-allow: S2 pool primer sink */
const u32 fn_16_4490__fzgx_pool_pool_10c[1] = {0x00FFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_4490_fzgx_pool_keepp11(void) { const u32 *volatile cp; cp = fn_16_4490__fzgx_pool_pool_10c; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_16_4490_fzgx_pool_prime12(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.75f;
    s = 37.0f;
    s = 74.0f;
    s = 26.0f;
    s = 63.0f;
    s = 70.0f;
}
#pragma section code_type ".text"


#define PF(n) (*(f32 *)&packet.a[(n)/4])
#define PW(n) (packet.a[(n)/4])
#define RF(n) (*(f32 *)(p_pool+(n)))
#define RW(n) (*(u32 *)(p_pool+(n)))

static inline f32 fn_16_4490_float(s16 value) { return value; }

static inline s32 fn_16_4490_number(s16 arg) {
    return arg==30 ? 0 : (arg>30 ? arg : arg+1);
}

static inline void fn_16_4490_digits(FontDrawPacket *packet, u32 code, s32 number, int tens) {
    s16 digit = tens ? number/10 : number%10;
    fn_1_5158C(packet, code, (digit%10), (digit/10));
}

void fn_16_4490(s16 arg0, u32 arg1, u32 arg2, u32 arg3, f32 arg4, f32 arg5, f32 arg6) {
    u8 *p_pool;
    s32 number;
    s16 digit;
    s16 i;
    f32 y;
    f32 ratio;
    u32 color;
    char buffer[64];
    struct fn_16_4490_Copy88 packet;
    p_pool = (u8 *)&fn_16_4490__fzgx_pool_pool_0;
    packet = *(struct fn_16_4490_Copy88 *)&(*((uptr *)&lbl_1_rodata_26F8));
    PW(0)=0x8919;
    PF(4)=(s16)arg1; PF(8)=(s16)arg2; PF(12)=(s16)arg3;
    PF(0x2c)=arg4; PW(0x30)=0x0400000f; (*(void (**)(void))&packet.ptrs[2])=fn_16_2528;
    PW(0x38)=fn_16_4490__fzgx_pool_pool_f4[0]; PF(0x10)*=arg5; PF(0x14)*=arg5;
    fn_1_4F734((FontDrawPacket *)&packet);
    packet = *(struct fn_16_4490_Copy88 *)&(*((uptr *)&lbl_1_rodata_26F8));
    PW(0)=0x8919;
    PF(4)=(s16)arg1; PF(8)=(s16)arg2; PF(12)=(s16)arg3;
    PF(0x2c)=arg4; PW(0x30)=0x0408000d; (*(void (**)(void))&packet.ptrs[2])=fn_16_2528;
    PW(0x38)=fn_16_4490__fzgx_pool_pool_f8[0]; PF(0x10)*=arg5; PF(0x14)*=arg5;
    fn_1_4F734((FontDrawPacket *)&packet);
    packet = *(struct fn_16_4490_Copy88 *)&(*((uptr *)&lbl_1_rodata_26F8));
    PW(0)=0x8919;
    PF(4)=(s16)arg1; PF(8)=(s16)arg2; PF(12)=(s16)arg3;
    PF(0x2c)=arg4; PW(0x30)=0x04100007; (*(void (**)(void))&packet.ptrs[2])=fn_16_2528;
    PW(0x38)=fn_16_4490__fzgx_pool_pool_fc[0]; PF(0x10)*=arg5; PF(0x14)*=arg5;
    fn_1_4F734((FontDrawPacket *)&packet);
    packet = *(struct fn_16_4490_Copy88 *)&(*((uptr *)&lbl_1_rodata_26F8));
    PW(0)=0x8919;
    PF(4)=(s16)arg1; PF(8)=(s16)arg2; PF(12)=(s16)arg3;
    PF(0x2c)=arg4; PW(0x30)=0x04180005; (*(void (**)(void))&packet.ptrs[2])=fn_16_2528;
    PW(0x38)=fn_16_4490__fzgx_pool_pool_100[0]; PF(0x10)*=arg5; PF(0x14)*=arg5;
    fn_1_4F734((FontDrawPacket *)&packet);
    packet = *(struct fn_16_4490_Copy88 *)&(*((uptr *)&lbl_1_rodata_26F8));
    PW(0)=lbl_16_data_830C0[fn_1_12C930(arg0)][(*((struct fn_16_4490_lbl_1_bss_8B614 *)&lbl_1_bss_8B614)).unk_30];
    PF(4)=(s16)arg1; PF(8)=(s16)arg2; PF(12)=(s16)arg3-1;
    PF(0x2c)=arg4; PW(0x30)=0x0400000a; (*(void (**)(void))&packet.ptrs[2])=fn_16_2528;
    PF(0x10)*=0.75f; PF(0x14)*=0.75f;
    PF(0x10)*=arg6; PF(0x14)*=arg6;
    fn_1_4F734((FontDrawPacket *)&packet);
    number=fn_16_4490_number(arg0);
    packet = *(struct fn_16_4490_Copy88 *)&(*((uptr *)&lbl_1_rodata_26F8));
    PW(0)=0x891a;
    PF(4)=fn_16_4490_float(arg1)-(f32)(37.0f*arg5);
    y=fn_16_4490_float(arg2)-(f32)(74.0f*arg5);
    PF(8)=y; PF(12)=fn_16_4490_float(arg3);
    PF(0x2c)=arg4; PW(0x30)=0x04000005; (*(void (**)(void))&packet.ptrs[2])=fn_16_2528;
    PW(0x38)=fn_16_4490__fzgx_pool_pool_104[0]; PF(0x10)*=arg5; PF(0x14)*=arg5;
    fn_1_51564(0,0,12,16,10,1);
    fn_16_4490_digits((FontDrawPacket *)&packet,PW(0),number,1);
    fn_1_4F734((FontDrawPacket *)&packet);
    number=fn_16_4490_number(arg0);
    packet = *(struct fn_16_4490_Copy88 *)&(*((uptr *)&lbl_1_rodata_26F8));
    PW(0)=0x891a;
    PF(4)=(s16)arg1-(f32)(26.0f*arg5); PF(8)=y; PF(12)=(s16)arg3;
    PF(0x2c)=arg4; PW(0x30)=0x04000005; (*(void (**)(void))&packet.ptrs[2])=fn_16_2528;
    PW(0x38)=fn_16_4490__fzgx_pool_pool_108[0]; PF(0x10)*=arg5; PF(0x14)*=arg5;
    fn_1_51564(0,0,12,16,10,1);
    fn_16_4490_digits((FontDrawPacket *)&packet,PW(0),number,0);
    fn_1_4F734((FontDrawPacket *)&packet);
    {
        fn_1_49410(); fn_1_494DC(9); fn_1_495C8(1);
        fn_1_496FC((s16)arg1,(s16)arg2+(f32)(63.0f*arg5));
        fn_1_4954C((s16)arg3);
        fn_1_4962C(); fn_1_495A0(arg4);
        color=fn_16_4490__fzgx_pool_pool_10c[0]; fn_1_49514(FONT_COLOR_WORD_AT(&color)); fn_1_49738( (void (*)(void))(void *)(fn_16_2528));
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
        fn_1_4AE0C((const char *)lbl_16_data_83440,buffer);
    }
}
#undef PF
#undef PW
#undef RF
#undef RW
/* fzgx:end fn_16_4490 */

/* fzgx:begin fn_16_4E90 */
#pragma section code_type ".fzgxpool"
static const u32 fn_16_4E90_fzgx_pool_table1[1] = {0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_4E90_fzgx_pool_keepp1(void) { const u32 *volatile cp; cp = fn_16_4E90_fzgx_pool_table1; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_16_4E90_fzgx_pool_prime2(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 20.0f;
    s = 10.0f;
    s = 0.6000000238418579f;
    s = 456.0f;
    s = 0.125f;
    s = 5.0f;
    s = 1.4444444179534912f;
    s = 1.0f;
    s = 46.0f;
    s = 52.0f;
    s = 0.5f;
    s = 71.0f;
    s = 22.0f;
}
static const u32 fn_16_4E90_fzgx_pool_pal3[1] = {0x43050000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_4E90_fzgx_pool_keepp3(void) { const u32 *volatile cp; cp = fn_16_4E90_fzgx_pool_pal3; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_16_4E90_fzgx_pool_prime4(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 98.0f;
    s = 93.38823699951172f;
    s = 0.7686274647712708f;
    d = 4503601774854144.0;
}
static const u32 fn_16_4E90_fzgx_pool_table5[1] = {0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_4E90_fzgx_pool_keepp5(void) { const u32 *volatile cp; cp = fn_16_4E90_fzgx_pool_table5; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_16_4E90_fzgx_pool_prime6(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.0f;
    s = 32.0f;
    s = 28.0f;
    s = 69.0f;
    s = 338.0f;
    s = 504.0f;
    s = 24.0f;
    s = 8.0f;
    s = 0.7777777910232544f;
    s = 79.0f;
    s = 343.0f;
}
static const u32 fn_16_4E90_fzgx_pool_pal7[1] = {0x42820000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_4E90_fzgx_pool_keepp7(void) { const u32 *volatile cp; cp = fn_16_4E90_fzgx_pool_pal7; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_16_4E90_fzgx_pool_prime8(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 155.0f;
}
static const u32 fn_16_4E90_fzgx_pool_pal9[1] = {0x437F0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_4E90_fzgx_pool_keepp9(void) { const u32 *volatile cp; cp = fn_16_4E90_fzgx_pool_pal9; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_16_4E90_fzgx_pool_prime10(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 365.0f;
}
static const u32 fn_16_4E90_fzgx_pool_table7[1] = {0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_4E90_fzgx_pool_keepp11(void) { const u32 *volatile cp; cp = fn_16_4E90_fzgx_pool_table7; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_16_4E90_fzgx_pool_prime12(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 44.0f;
    s = 248.0f;
    s = 6.0f;
}
static const u32 fn_16_4E90_fzgx_pool_table9[1] = {0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_4E90_fzgx_pool_keepp13(void) { const u32 *volatile cp; cp = fn_16_4E90_fzgx_pool_table9; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_16_4E90_fzgx_pool_prime14(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 480.0f;
    s = 142.0f;
    s = 236.0f;
    s = 102.0f;
    s = 107.0f;
}
static const u32 fn_16_4E90_fzgx_pool_pal15[1] = {0x43610000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_4E90_fzgx_pool_keepp15(void) { const u32 *volatile cp; cp = fn_16_4E90_fzgx_pool_pal15; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_16_4E90_fzgx_pool_prime16(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.625f;
    s = 141.0f;
    s = 7.0f;
    s = 182.04444885253906f;
    s = 180.0f;
    s = 134.0f;
    s = 0.10000000149011612f;
    s = 0.7529411911964417f;
    s = 0.30000001192092896f;
    s = 360.0f;
    d = 4503599627370496.0;
}
static const u32 fn_16_4E90_fzgx_pool_table11[1] = {0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_4E90_fzgx_pool_keepp17(void) { const u32 *volatile cp; cp = fn_16_4E90_fzgx_pool_table11; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_16_4E90_fzgx_pool_prime18(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 19.0f;
    s = 92.0f;
}
static const u32 fn_16_4E90_fzgx_pool_pal19[1] = {0x41400000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_4E90_fzgx_pool_keepp19(void) { const u32 *volatile cp; cp = fn_16_4E90_fzgx_pool_pal19; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_16_4E90_fzgx_pool_prime20(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 17.0f;
}
static const u32 fn_16_4E90_fzgx_pool_table13[7] = {0x00FFFF00,0x00FFFF00,0x00FFFF00,0x00FFFF00,0x00FFFF00,0x00FFFF00,0x00FFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_4E90_fzgx_pool_keepp21(void) { const u32 *volatile cp; cp = fn_16_4E90_fzgx_pool_table13; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_16_4E90_fzgx_pool_prime22(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.75f;
    s = 37.0f;
    s = 74.0f;
    s = 26.0f;
    s = 63.0f;
    s = 70.0f;
}
static const u32 fn_16_4E90_color0[1] = {0x00FFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_4E90_fzgx_pool_keepp23(void) { const u32 *volatile cp; cp = fn_16_4E90_color0; }  /* fzgx-allow: S2 pool primer sink */
static const u32 fn_16_4E90_color1[1] = {0x00FFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_4E90_fzgx_pool_keepp24(void) { const u32 *volatile cp; cp = fn_16_4E90_color1; }  /* fzgx-allow: S2 pool primer sink */
static const u32 fn_16_4E90_color2[1] = {0x00FFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_4E90_fzgx_pool_keepp25(void) { const u32 *volatile cp; cp = fn_16_4E90_color2; }  /* fzgx-allow: S2 pool primer sink */
static const u32 fn_16_4E90_color3[1] = {0x00FFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_4E90_fzgx_pool_keepp26(void) { const u32 *volatile cp; cp = fn_16_4E90_color3; }  /* fzgx-allow: S2 pool primer sink */
static const u32 fn_16_4E90_color4[1] = {0x00FFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_4E90_fzgx_pool_keepp27(void) { const u32 *volatile cp; cp = fn_16_4E90_color4; }  /* fzgx-allow: S2 pool primer sink */
static const u32 fn_16_4E90_color5[1] = {0x00FFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_4E90_fzgx_pool_keepp28(void) { const u32 *volatile cp; cp = fn_16_4E90_color5; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_16_4E90_fzgx_pool_prime29(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 320.0f;
    s = 216.0f;
    s = 122.0f;
    s = 200.0f;
    s = 304.0f;
    s = 40.0f;
    s = 600.0f;
    s = 0.10000002384185791f;
    s = 0.3399999737739563f;
    s = -102.0f;
    s = 0.8999999761581421f;
    s = 0.6600000262260437f;
    s = 0.8888888955116272f;
    s = 95.0f;
    s = 2.0f;
    s = 47.0f;
    s = 16.0f;
}
static const u32 fn_16_4E90_fzgx_pool_table22[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_4E90_fzgx_pool_keepp30(void) { const u32 *volatile cp; cp = fn_16_4E90_fzgx_pool_table22; }  /* fzgx-allow: S2 pool primer sink */
#pragma section code_type ".text"

#define RATIO() ((f32)lbl_1_bss_8B614.unk_52 / (f32)lbl_1_bss_8B614.unk_54)

void fn_16_4E90(void) {
    Struct_lbl_1_bss_8B614 *state;
    f32 scale;
    u32 flags;
    f32 brightness;
    u32 active;
    f32 alpha;
    f32 depth;
    f32 sine;
    f32 position;
    f32 displacement;
#ifdef __MWERKS__
    s16 selected;
#else
    /* retail leaves selected and index as the registers held on the paths that do not assign them
     * (fn_16_1A24's 0x02000001 state sets none of the flag bits that load selected): the current entry is the intent */
    s16 selected = lbl_1_bss_8B614.unk_0c;
#endif
    s16 offset;
#ifdef __MWERKS__
    s16 index;
#else
    s16 index = 0;
#endif
    s16 neighbor;
    s16 i;
    s32 next;
    s32 last;
    u32 color;
    FontDrawPacket packet;

    scale = fn_1_A5DB0() / 480.0f;
    if (fn_1_A5DC4()) {
        lbl_16_bss_860C0.unk_4 = 373;
        if (fn_1_F7B80() < 5) lbl_16_bss_860C0.unk_4 = 220;
    } else {
        lbl_16_bss_860C0.unk_4 = 520;
        if (fn_1_F7B80() < 5) lbl_16_bss_860C0.unk_4 = 290;
    }
    lbl_16_bss_860C0.unk_0 = 320.0f - (f32)(lbl_16_bss_860C0.unk_4 / 2.0f);
    lbl_16_bss_860C0.unk_6 = 201;
    lbl_16_bss_860C0.unk_2 = (216.0f - (f32)(lbl_16_bss_860C0.unk_6 / 2.0f)) * scale;
    state = &lbl_1_bss_8B614;
    flags = state->unk_4c;
    active = flags & 0x80000000;
    if (!active || !(flags & 0x10000000)) {
        packet = lbl_1_rodata_26F8;
        packet.image = 0x890D;
        packet.x = 320.0f;
        packet.y = 122.0f;
        packet.z = 200.0f;
        packet.flags = 0x10000A;
        *(u32 *)packet.color = fn_16_4E90_color0[0];
        if (active && (flags & 0x60000000)) {
            sine = lbl_8006D188((182.04444885253906f * (180.0f * RATIO())));
            packet.scale_x *= 1.0f + (f32)(0.5f * sine);
            packet.scale_y *= 1.0f + (f32)(0.5f * sine);
            packet.alpha = 1.0f - (0.5f * sine);
        }
        fn_1_4F734(&packet);
        packet = lbl_1_rodata_26F8;
        packet.image = 0x890D;
        packet.x = 320.0f;
        packet.y = 304.0f;
        packet.z = 200.0f;
        packet.flags = 10;
        *(u32 *)packet.color = fn_16_4E90_color1[0];
        if ((state->unk_4c & 0x80000000) && (state->unk_4c & 0x60000000)) {
            sine = lbl_8006D188((182.04444885253906f * (180.0f * RATIO())));
            packet.scale_x *= 1.0f + (f32)(0.5f * sine);
            packet.scale_y *= 1.0f + (f32)(0.5f * sine);
            packet.alpha = 1.0f - (0.5f * sine);
        }
        fn_1_4F734(&packet);
        packet = lbl_1_rodata_26F8;
        packet.image = 0x8900;
        packet.x = 40.0f;
        packet.y = 216.0f;
        packet.z = 200.0f;
        packet.flags = 0x8000A;
        *(u32 *)packet.color = fn_16_4E90_color2[0];
        if ((state->unk_4c & 0x80000000) && (state->unk_4c & 0x60000000)) {
            sine = lbl_8006D188((182.04444885253906f * (180.0f * RATIO())));
            packet.scale_x *= 1.0f + (f32)(0.3f * sine);
            packet.scale_y *= 1.0f + (f32)(0.3f * sine);
            packet.alpha = 1.0f - (f32)(0.5f * sine);
        }
        fn_1_4F734(&packet);
        packet = lbl_1_rodata_26F8;
        packet.image = 0x8900;
        packet.x = 600.0f;
        packet.y = 216.0f;
        packet.z = 200.0f;
        packet.flags = 10;
        *(u32 *)packet.color = fn_16_4E90_color3[0];
        if ((state->unk_4c & 0x80000000) && (state->unk_4c & 0x60000000)) {
            sine = lbl_8006D188((182.04444885253906f * (180.0f * RATIO())));
            packet.scale_x *= 1.0f + (f32)(0.3f * sine);
            packet.scale_y *= 1.0f + (f32)(0.3f * sine);
            packet.alpha = 1.0f - (f32)(0.5f * sine);
        }
        fn_1_4F734(&packet);
    }

    brightness = 1.0f;
    offset = 0;
    flags = state->unk_4c;
    depth = brightness;
    alpha = brightness;
    if (flags & 0x80000000) {
        f32 ratio = RATIO();
        if (flags & 0x10000000) {
            alpha *= ratio;
            selected = lbl_1_bss_8B614.unk_0c;
        } else if (flags & 0x60000000) {
            brightness = 1.0f - (f32)(0.10000002384185791f * ratio);
            alpha = 1.0f - (f32)(0.5f * ratio);
            depth = 1.0f - (f32)(0.3399999737739563f * ratio);
            for (i = 0; i < 41; i++) {
                if (lbl_16_bss_B060[i] == lbl_1_bss_8B614.unk_0c) {
                    index = i;
                    break;
                }
            }
            if (flags & 0x40000000) {
                offset = -102.0f * ratio;
                selected = lbl_1_bss_8B614.unk_0c;
                do {
                    next = index - 1;
                    last = lbl_16_bss_B0B2 - 1;
                    index = (next > last) ? 0 : ((next < 0) ? last : next);
                } while (fn_1_F7BE4(lbl_16_bss_B060[index]) == 0);
            } else if (flags & 0x20000000) {
                offset = 102.0f * ratio;
                selected = lbl_1_bss_8B614.unk_0c;
                do {
                    next = index + 1;
                    last = lbl_16_bss_B0B2 - 1;
                    index = (next > last) ? 0 : ((next < 0) ? last : next);
                } while (fn_1_F7BE4(lbl_16_bss_B060[index]) == 0);
            }
        }
    } else {
        selected = lbl_1_bss_8B614.unk_0c;
    }
    position = 0.0f;
    for (i = 0; i < 41; i++) {
        if (lbl_16_bss_B060[i] == selected) {
            index = i;
            break;
        }
    }
    fn_16_4490(selected, (s32)(320.0f + offset), 216, 200, alpha, brightness, depth);

    position -= 1.0f;
    flags = state->unk_4c;
    displacement = 102.0f * position;
    brightness = 0.9f;
    alpha = 0.5f;
    depth = 0.66f;
    if (flags & 0x80000000) {
        f32 ratio = RATIO();
        if (flags & 0x10000000) {
            displacement *= ratio;
            alpha *= ratio;
        } else if (flags & 0x20000000) {
            brightness += (f32)(0.10000002384185791f * ratio);
            alpha += (f32)(0.5f * ratio);
            depth += (f32)(0.3399999737739563f * ratio);
        }
    }
    neighbor = index - 1;
    if (neighbor < 0) neighbor += lbl_16_bss_B0B2;
    fn_16_4490(lbl_16_bss_B060[neighbor], (s32)(320.0f + displacement + offset), 216, 210, alpha, brightness, depth);
    if (fn_1_F7B80() >= 5) {
        position -= 1.0f;
        flags = state->unk_4c;
        displacement = 102.0f * position;
        alpha = 0.5f;
        depth = 0.66f;
        if ((flags & 0x80000000) && (flags & 0x10000000)) {
            f32 ratio = RATIO();
            displacement *= ratio;
            alpha *= ratio;
        }
        neighbor = index - 2;
        if (neighbor < 0) neighbor += lbl_16_bss_B0B2;
        fn_16_4490(lbl_16_bss_B060[neighbor], (s32)(320.0f + displacement + offset), 216, 220, alpha, 0.9f, depth);
        position -= 1.0f;
        flags = state->unk_4c;
        displacement = 102.0f * position;
        if ((flags & 0x80000000) && (flags & 0x10000000)) {
            f32 ratio = RATIO();
            displacement *= ratio;
            alpha *= ratio;
        }
        neighbor = index - 3;
        if (neighbor < 0) neighbor += lbl_16_bss_B0B2;
        fn_16_4490(lbl_16_bss_B060[neighbor], (s32)(320.0f + displacement + offset), 216, 220, alpha, 0.9f, depth);
    }

    flags = state->unk_4c;
    brightness = 0.9f;
    alpha = 0.5f;
    position = 1.0f;
    displacement = 102.0f * position;
    if (flags & 0x80000000) {
        f32 ratio = RATIO();
        if (flags & 0x10000000) {
            displacement *= ratio;
            alpha *= ratio;
        } else if (flags & 0x40000000) {
            brightness += (f32)(0.10000002384185791f * ratio);
            alpha += (f32)(0.5f * ratio);
            depth = 0.66f + (f32)(0.3399999737739563f * ratio);
        }
    }
    neighbor = index + 1;
    if (neighbor > lbl_16_bss_B0B2 - 1) neighbor -= lbl_16_bss_B0B2;
    fn_16_4490(lbl_16_bss_B060[neighbor], (s32)(320.0f + displacement + offset), 216, 210, alpha, brightness, depth);
    if (fn_1_F7B80() >= 5) {
        position += 1.0f;
        flags = state->unk_4c;
        displacement = 102.0f * position;
        alpha = 0.5f;
        if ((flags & 0x80000000) && (flags & 0x10000000)) {
            f32 ratio = RATIO();
            displacement *= ratio;
            alpha *= ratio;
        }
        neighbor = index + 2;
        if (neighbor > lbl_16_bss_B0B2 - 1) neighbor -= lbl_16_bss_B0B2;
        fn_16_4490(lbl_16_bss_B060[neighbor], (s32)(320.0f + displacement + offset), 216, 220, alpha, 0.9f, 0.66f);
        position += 1.0f;
        flags = state->unk_4c;
        displacement = 102.0f * position;
        if ((flags & 0x80000000) && (flags & 0x10000000)) {
            f32 ratio = RATIO();
            displacement *= ratio;
            alpha *= ratio;
        }
        neighbor = index + 3;
        if (neighbor > lbl_16_bss_B0B2 - 1) neighbor -= lbl_16_bss_B0B2;
        fn_16_4490(lbl_16_bss_B060[neighbor], (s32)(320.0f + displacement + offset), 216, 220, alpha, 0.9f, 0.66f);
    }

    state = &lbl_1_bss_8B614;
    fn_1_138120((&lbl_16_data_82F28.at_48)[state->unk_0a]);
    fn_1_49410();
    fn_1_494DC(5);
    fn_1_495B0(0x80000000);
    fn_1_49738((void (*)(void))fn_1_52250);
    fn_1_49748(5.0f);
    fn_1_4955C(0.8888888955116272f, 0.8888888955116272f);
    fn_1_4962C();
    fn_1_496FC(69.0f, 79.0f);
    color = fn_16_4E90_color4[0];
    fn_1_49514(FONT_COLOR_WORD_AT(&color));
    fn_1_495A0(1.0f);
    fn_1_4AE0C((const char *)(&lbl_16_data_82F28.at_30)[state->unk_0a]);
    packet = lbl_1_rodata_26F8;
    packet.image = 18;
    packet.x = 69.0f;
    packet.y = 95.0f;
    packet.z = 10.0f;
    *(u32 *)packet.color = fn_16_4E90_color5[0];
    packet.scale_x = 504.0f / fn_1_48690(18);
    packet.scale_y = 2.0f / (u16)fn_1_486C4(packet.image);
    packet.alpha = 0.6f;
    fn_1_4F734(&packet);
    fn_1_133DBC(1);
    fn_1_134AD4();
    fn_1_13ABA8(0x24000000);
    packet = lbl_1_rodata_26F8;
    packet.image = 0x9301;
    packet.x = 47.0f;
    packet.y = 16.0f;
    packet.z = 10.0f;
    fn_1_4F734(&packet);
    fn_16_2B68(lbl_1_bss_8B614.unk_0c);
}
#undef RATIO
/* fzgx:end fn_16_4E90 */

/* fzgx:begin fn_16_607C */
/* Rob object of car0 / cars[0], and its unk_A8 vector (rob_offsets.h) */
#define FN_16_607C_OBJ0 PROFILE_OFFSETOF(struct fn_16_14D4_State, car0)
#define FN_16_607C_OBJ1 PROFILE_OFFSETOF(struct fn_16_14D4_State, cars)
#define FN_16_607C_A8 ROB_VIEW_OFF(0xA8, unk_A8)
s32 fn_16_607C(uptr arg0) {
    struct fn_16_607C_lbl_1_bss_8B614 *p_lbl_1_bss_8B614;
    struct fn_16_607C_lbl_16_rodata_1DC loc_8;
    uptr elem;
    s16 i;
    f32 v2;
    f32 v3;

    fn_8006F038((void *)(arg0 + 52), (void *)(arg0 + 64), 0);
    lbl_8006DCDC();
    fn_1_F7870(&lbl_1_data_1E5C0);
    loc_8 = lbl_16_rodata_1DC;
    lbl_8006D7DC(&loc_8);
    lbl_8006DB74((void *)((*((struct fn_16_607C_lbl_801A6D00 *)&lbl_801A6D00)).unk_0 + 96));
    lbl_8006DFE8((void *)((*((struct fn_16_607C_lbl_801A6D00 *)&lbl_801A6D00)).unk_0 + 96));
    fn_80072558();
    v2 = (*((struct fn_16_607C_lbl_16_rodata_AC *)&lbl_16_rodata_AC)).unk_0;
    p_lbl_1_bss_8B614 = (struct fn_16_607C_lbl_1_bss_8B614 *)&(*((struct fn_16_607C_lbl_1_bss_8B614 *)&lbl_1_bss_8B614));
    *(f32 *)((u8 *)arg0 + FN_16_607C_OBJ0 + FN_16_607C_A8) = v2;
    *(f32 *)((u8 *)arg0 + FN_16_607C_OBJ0 + FN_16_607C_A8 + 4) = v2;
    *(f32 *)((u8 *)arg0 + FN_16_607C_OBJ0 + FN_16_607C_A8 + 8) = v2;
    fn_1_8E728((void *)(arg0 + FN_16_607C_OBJ0), (p_lbl_1_bss_8B614->unk_30 & 0xFF));
    fn_1_9250C((void *)(arg0 + FN_16_607C_OBJ0));
    v3 = (*((struct fn_16_607C_lbl_16_rodata_AC *)&lbl_16_rodata_AC)).unk_0;
    elem = arg0;
    i = 0;
    while (i < (s16)fn_1_12CB04(*(s16 *)(arg0 + 12))) {
        *(f32 *)((u8 *)elem + FN_16_607C_OBJ1 + FN_16_607C_A8) = v3;
        *(f32 *)((u8 *)elem + FN_16_607C_OBJ1 + FN_16_607C_A8 + 4) = v3;
        *(f32 *)((u8 *)elem + FN_16_607C_OBJ1 + FN_16_607C_A8 + 8) = v3;
        fn_1_8E728((void *)(elem + FN_16_607C_OBJ1), (p_lbl_1_bss_8B614->unk_30 & 0xFF));
        fn_1_9250C((void *)(elem + FN_16_607C_OBJ1));
        elem += PROFILE_SLOT_SIZE;
        i++;
    }
    return 0;
}
/* fzgx:end fn_16_607C */

/* fzgx:begin fn_16_61D4 */
#pragma section code_type ".fzgxpool"
static const u32 fn_16_61D4_fzgx_pool_table1[1] = {0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_61D4_fzgx_pool_keepp1(void) { const u32 *volatile cp; cp = fn_16_61D4_fzgx_pool_table1; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_16_61D4_fzgx_pool_prime2(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 20.0f;
    s = 10.0f;
    s = 0.6000000238418579f;
    s = 456.0f;
    s = 0.125f;
    s = 5.0f;
    s = 1.4444444179534912f;
    s = 1.0f;
    s = 46.0f;
    s = 52.0f;
    s = 0.5f;
    s = 71.0f;
    s = 22.0f;
}
static const u32 fn_16_61D4_fzgx_pool_pal3[1] = {0x43050000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_61D4_fzgx_pool_keepp3(void) { const u32 *volatile cp; cp = fn_16_61D4_fzgx_pool_pal3; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_16_61D4_fzgx_pool_prime4(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 98.0f;
    s = 93.38823699951172f;
    s = 0.7686274647712708f;
    d = 4503601774854144.0;
}
static const u32 fn_16_61D4_fzgx_pool_table5[1] = {0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_61D4_fzgx_pool_keepp5(void) { const u32 *volatile cp; cp = fn_16_61D4_fzgx_pool_table5; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_16_61D4_fzgx_pool_prime6(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.0f;
    s = 32.0f;
    s = 28.0f;
    s = 69.0f;
    s = 338.0f;
    s = 504.0f;
    s = 24.0f;
    s = 8.0f;
    s = 0.7777777910232544f;
    s = 79.0f;
    s = 343.0f;
}
static const u32 fn_16_61D4_fzgx_pool_pal7[1] = {0x42820000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_61D4_fzgx_pool_keepp7(void) { const u32 *volatile cp; cp = fn_16_61D4_fzgx_pool_pal7; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_16_61D4_fzgx_pool_prime8(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 155.0f;
}
static const u32 fn_16_61D4_fzgx_pool_pal9[1] = {0x437F0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_61D4_fzgx_pool_keepp9(void) { const u32 *volatile cp; cp = fn_16_61D4_fzgx_pool_pal9; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_16_61D4_fzgx_pool_prime10(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 365.0f;
}
static const u32 fn_16_61D4_fzgx_pool_table7[1] = {0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_61D4_fzgx_pool_keepp11(void) { const u32 *volatile cp; cp = fn_16_61D4_fzgx_pool_table7; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_16_61D4_fzgx_pool_prime12(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 44.0f;
    s = 248.0f;
    s = 6.0f;
}
static const u32 fn_16_61D4_fzgx_pool_table9[1] = {0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_61D4_fzgx_pool_keepp13(void) { const u32 *volatile cp; cp = fn_16_61D4_fzgx_pool_table9; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_16_61D4_fzgx_pool_prime14(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 480.0f;
    s = 142.0f;
    s = 236.0f;
    s = 102.0f;
    s = 107.0f;
}
static const u32 fn_16_61D4_fzgx_pool_pal15[1] = {0x43610000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_61D4_fzgx_pool_keepp15(void) { const u32 *volatile cp; cp = fn_16_61D4_fzgx_pool_pal15; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_16_61D4_fzgx_pool_prime16(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.625f;
    s = 141.0f;
    s = 7.0f;
    s = 182.04444885253906f;
    s = 180.0f;
    s = 134.0f;
    s = 0.10000000149011612f;
    s = 0.7529411911964417f;
    s = 0.30000001192092896f;
    s = 360.0f;
    d = 4503599627370496.0;
}
static const u32 fn_16_61D4_fzgx_pool_table11[1] = {0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_61D4_fzgx_pool_keepp17(void) { const u32 *volatile cp; cp = fn_16_61D4_fzgx_pool_table11; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_16_61D4_fzgx_pool_prime18(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 19.0f;
    s = 92.0f;
}
static const u32 fn_16_61D4_fzgx_pool_pal19[1] = {0x41400000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_61D4_fzgx_pool_keepp19(void) { const u32 *volatile cp; cp = fn_16_61D4_fzgx_pool_pal19; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_16_61D4_fzgx_pool_prime20(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 17.0f;
}
static const u32 fn_16_61D4_fzgx_pool_table13[7] = {0x00FFFF00,0x00FFFF00,0x00FFFF00,0x00FFFF00,0x00FFFF00,0x00FFFF00,0x00FFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_61D4_fzgx_pool_keepp21(void) { const u32 *volatile cp; cp = fn_16_61D4_fzgx_pool_table13; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_16_61D4_fzgx_pool_prime22(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.75f;
    s = 37.0f;
    s = 74.0f;
    s = 26.0f;
    s = 63.0f;
    s = 70.0f;
}
static const u32 fn_16_61D4_fzgx_pool_table15[6] = {0x00FFFF00,0x00FFFF00,0x00FFFF00,0x00FFFF00,0x00FFFF00,0x00FFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_61D4_fzgx_pool_keepp23(void) { const u32 *volatile cp; cp = fn_16_61D4_fzgx_pool_table15; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_16_61D4_fzgx_pool_prime24(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 320.0f;
    s = 216.0f;
    s = 122.0f;
    s = 200.0f;
    s = 304.0f;
    s = 40.0f;
    s = 600.0f;
    s = 0.10000002384185791f;
    s = 0.3399999737739563f;
    s = -102.0f;
    s = 0.8999999761581421f;
    s = 0.6600000262260437f;
    s = 0.8888888955116272f;
    s = 95.0f;
    s = 2.0f;
    s = 47.0f;
    s = 16.0f;
}
static const u32 fn_16_61D4_fzgx_pool_table17[3] = {0x00000000,0x00000000,0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_61D4_fzgx_pool_keepp25(void) { const u32 *volatile cp; cp = fn_16_61D4_fzgx_pool_table17; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_16_61D4_fzgx_pool_prime26(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 440.0f;
    s = 484.0f;
    s = 3.0f;
    s = 1.600000023841858f;
}
#pragma section code_type ".text"




static inline f32 fn_16_61D4_operand(f32 right, f32 left) { return left * right; }

void fn_16_61D4(void) {
    f32 *fzgx_value;
    ProfilePacket pkt;
    f32 t;
    struct { f32 value; } val;

    if ((lbl_1_bss_8B614.unk_4c & /* fzgx-allow: A1 flag bit test */ 0x80000000) != 0
        && (lbl_1_bss_8B614.unk_4c & 0x04000000) != 0) {
        t = lbl_1_bss_8B614.unk_52 / fn_16_61D4_operand(0.5f, lbl_1_bss_8B614.unk_54);
        if (t < 0.0f) {
            val.value = 0.0f;
        } else if (t > 1.0f) {
            val.value = 1.0f;
        } else {
            val.value = t;
        }
        pkt = (*((const ProfilePacket *)&lbl_1_rodata_26F8));
        pkt.unk_04 = 440.0f;
        pkt.unk_08 = 484.0f;
        pkt.unk_0c = 3.0f;
        pkt.unk_2c = val.value;
        pkt.unk_30 = 14;
        fn_1_8D3F8((f32 *)((u8 *)lbl_16_bss_154 + sizeof(CarPanel)), &pkt, (void *)(s32 (*)(u32))(fn_16_607C), &lbl_1_bss_8B614);
        pkt = (*((const ProfilePacket *)&lbl_1_rodata_26F8));
        pkt.unk_00 = *(u32 *)(&(((u8 *)&lbl_16_data_830C0))[(s16)fn_1_12C930(lbl_1_bss_8B614.unk_0c) * 16]
                             + lbl_1_bss_8B614.unk_30 * 4);
        pkt.unk_04 = 440.0f;
        pkt.unk_08 = 456.0f;
        pkt.unk_0c = 2.0f;
        fzgx_value = &pkt.unk_2c;
        *fzgx_value = 1.0f - val.value;
        pkt.unk_30 = 14;
        pkt.unk_10 *= 1.6f;
        pkt.unk_14 *= 1.6f;
        fn_1_4F734( (FontDrawPacket*)(void *)(&pkt));
        return;
    }
    if (lbl_1_bss_8B614.unk_58 == 4) {
        pkt = (*((const ProfilePacket *)&lbl_1_rodata_26F8));
        pkt.unk_04 = 440.0f;
        pkt.unk_08 = 484.0f;
        pkt.unk_0c = 3.0f;
        pkt.unk_2c = 1.0f;
        pkt.unk_30 = 14;
        fn_1_8D3F8((f32 *)((u8 *)lbl_16_bss_154 + sizeof(CarPanel)), &pkt, (void *)(s32 (*)(u32))(fn_16_607C), &lbl_1_bss_8B614);
        return;
    }
    pkt = (*((const ProfilePacket *)&lbl_1_rodata_26F8));
    pkt.unk_00 = *(u32 *)(&(((u8 *)&lbl_16_data_830C0))[(s16)fn_1_12C930(lbl_1_bss_8B614.unk_0c) * 16]
                             + lbl_1_bss_8B614.unk_30 * 4);
    pkt.unk_04 = 440.0f;
    pkt.unk_08 = 456.0f;
    pkt.unk_0c = 2.0f;
    pkt.unk_2c = 1.0f;
    pkt.unk_30 = 14;
    pkt.unk_10 *= 1.6f;
    pkt.unk_14 *= 1.6f;
    fn_1_4F734( (FontDrawPacket*)(void *)(&pkt));
}
/* fzgx:end fn_16_61D4 */

/* fzgx:begin fn_16_6508 */
#pragma section code_type ".fzgxpool"
static const u32 fn_16_6508_fzgx_pool_table1[1] = {0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_6508_fzgx_pool_keepp1(void) { const u32 *volatile cp; cp = fn_16_6508_fzgx_pool_table1; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_16_6508_fzgx_pool_prime2(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 20.0f;
    s = 10.0f;
    s = 0.6000000238418579f;
    s = 456.0f;
    s = 0.125f;
    s = 5.0f;
    s = 1.4444444179534912f;
    s = 1.0f;
    s = 46.0f;
    s = 52.0f;
    s = 0.5f;
    s = 71.0f;
    s = 22.0f;
}
static const u32 fn_16_6508_fzgx_pool_pal3[1] = {0x43050000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_6508_fzgx_pool_keepp3(void) { const u32 *volatile cp; cp = fn_16_6508_fzgx_pool_pal3; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_16_6508_fzgx_pool_prime4(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 98.0f;
    s = 93.38823699951172f;
    s = 0.7686274647712708f;
    d = 4503601774854144.0;
}
static const u32 fn_16_6508_fzgx_pool_table5[1] = {0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_6508_fzgx_pool_keepp5(void) { const u32 *volatile cp; cp = fn_16_6508_fzgx_pool_table5; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_16_6508_fzgx_pool_prime6(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.0f;
    s = 32.0f;
    s = 28.0f;
    s = 69.0f;
    s = 338.0f;
    s = 504.0f;
    s = 24.0f;
    s = 8.0f;
    s = 0.7777777910232544f;
    s = 79.0f;
    s = 343.0f;
}
static const u32 fn_16_6508_fzgx_pool_pal7[1] = {0x42820000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_6508_fzgx_pool_keepp7(void) { const u32 *volatile cp; cp = fn_16_6508_fzgx_pool_pal7; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_16_6508_fzgx_pool_prime8(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 155.0f;
}
static const u32 fn_16_6508_fzgx_pool_pal9[1] = {0x437F0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_6508_fzgx_pool_keepp9(void) { const u32 *volatile cp; cp = fn_16_6508_fzgx_pool_pal9; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_16_6508_fzgx_pool_prime10(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 365.0f;
}
static const u32 fn_16_6508_fzgx_pool_table7[1] = {0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_6508_fzgx_pool_keepp11(void) { const u32 *volatile cp; cp = fn_16_6508_fzgx_pool_table7; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_16_6508_fzgx_pool_prime12(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 44.0f;
    s = 248.0f;
    s = 6.0f;
}
static const u32 fn_16_6508_fzgx_pool_table9[1] = {0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_6508_fzgx_pool_keepp13(void) { const u32 *volatile cp; cp = fn_16_6508_fzgx_pool_table9; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_16_6508_fzgx_pool_prime14(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 480.0f;
    s = 142.0f;
    s = 236.0f;
    s = 102.0f;
    s = 107.0f;
}
static const u32 fn_16_6508_fzgx_pool_pal15[1] = {0x43610000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_6508_fzgx_pool_keepp15(void) { const u32 *volatile cp; cp = fn_16_6508_fzgx_pool_pal15; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_16_6508_fzgx_pool_prime16(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.625f;
    s = 141.0f;
    s = 7.0f;
    s = 182.04444885253906f;
    s = 180.0f;
    s = 134.0f;
    s = 0.10000000149011612f;
    s = 0.7529411911964417f;
    s = 0.30000001192092896f;
    s = 360.0f;
}
static const u32 fn_16_6508_fzgx_pool_pal17[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_6508_fzgx_pool_keepp17(void) { const u32 *volatile cp; cp = fn_16_6508_fzgx_pool_pal17; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_16_6508_fzgx_pool_prime18(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 176.0f;
}
static const u32 fn_16_6508_fzgx_pool_table11[2] = {0x00000000,0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_6508_fzgx_pool_keepp19(void) { const u32 *volatile cp; cp = fn_16_6508_fzgx_pool_table11; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_16_6508_fzgx_pool_prime20(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 19.0f;
    s = 92.0f;
}
static const u32 fn_16_6508_fzgx_pool_pal21[1] = {0x41400000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_6508_fzgx_pool_keepp21(void) { const u32 *volatile cp; cp = fn_16_6508_fzgx_pool_pal21; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_16_6508_fzgx_pool_prime22(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 17.0f;
}
static const u32 fn_16_6508_fzgx_pool_table13[7] = {0x00FFFF00,0x00FFFF00,0x00FFFF00,0x00FFFF00,0x00FFFF00,0x00FFFF00,0x00FFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_6508_fzgx_pool_keepp23(void) { const u32 *volatile cp; cp = fn_16_6508_fzgx_pool_table13; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_16_6508_fzgx_pool_prime24(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.75f;
    s = 37.0f;
    s = 74.0f;
    s = 26.0f;
    s = 63.0f;
    s = 70.0f;
}
static const u32 fn_16_6508_fzgx_pool_table15[6] = {0x00FFFF00,0x00FFFF00,0x00FFFF00,0x00FFFF00,0x00FFFF00,0x00FFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_6508_fzgx_pool_keepp25(void) { const u32 *volatile cp; cp = fn_16_6508_fzgx_pool_table15; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_16_6508_fzgx_pool_prime26(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 320.0f;
    s = 216.0f;
    s = 122.0f;
    s = 200.0f;
    s = 304.0f;
    s = 40.0f;
    s = 600.0f;
    s = 0.10000002384185791f;
    s = 0.3399999737739563f;
    s = -102.0f;
    s = 0.8999999761581421f;
    s = 0.6600000262260437f;
    s = 0.8888888955116272f;
    s = 95.0f;
    s = 2.0f;
    s = 47.0f;
    s = 16.0f;
}
static const u32 fn_16_6508_fzgx_pool_table17[3] = {0x00000000,0x00000000,0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_6508_fzgx_pool_keepp27(void) { const u32 *volatile cp; cp = fn_16_6508_fzgx_pool_table17; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_16_6508_fzgx_pool_prime28(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 440.0f;
    s = 484.0f;
    s = 3.0f;
    s = 1.600000023841858f;
    s = 240.0f;
    s = 300.0f;
    s = 56.0f;
    s = 0.6666666865348816f;
}
#pragma section code_type ".text"





#define MAX(a, b) ((a) > (b) ? (a) : (b))

static u32 fn_16_6508_fzgx_pool_data_lbl_16_data_82DB0[94 + 185] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x4E4F2E00, 0x0, 0x4E414D45, 0x0, 0x43484152, 0x41435445, 0x52204C49, 0x53540000,
    0x53656C65, 0x63742061, 0x2050696C, 0x6F742074, 0x6F205669, 0x65772E20, 0x0, 0x8CA982BD,
    0x82A28370, 0x8343838D, 0x83628367, 0x82F09149, 0x82F182C5, 0x82AD82BE, 0x82B382A2, 0x81420000,  /* fzgx-allow: A1 retail data bytes */
    0x50494C4F, 0x54204441, 0x54410000, 0x4D414348, 0x494E4500, 0x4D616368, 0x696E6520, 0x496E7472,
    0x6F647563, 0x74696F6E, 0x73000000, 0x837D8356, 0x83938FD0, 0x89EE0000, 0x56696577, 0x204D6F76,
    0x69650000, 0x8380815B, 0x8372815B, 0x82F08CA9, 0x82E90000, 0x526F7461, 0x74696F6E, 0x0,
    0x89F1935D, 0x0, 0x5A6F6F6D, 0x0, 0x8359815B, 0x83800000, 0x4261636B, 0x0,
    0x96DF82E9, 0x0, 0x4D616465, 0x20427900, 0x90BB8DEC, 0x0, 0x456E6769, 0x6E650000,
    0x83478393, 0x83578393, 0x0, 0x57656967, 0x68740000, 0x918D8F64, 0x97CA0000, 0x426F6479,
    0x20537472, 0x656E6774, 0x68000000, 0x837B8366, 0x834290AB, 0x945C0000, 0x426F6F73, 0x74205374,
    0x72656E67, 0x74680000, 0x8375815B, 0x83588367, 0x90AB945C, 0x0, 0x47726970, 0x20537472,
    0x656E6774, 0x68000000, 0x834F838A, 0x83628376, 0x90AB945C, 0x0
};
static uptr fn_16_6508_fzgx_pool_data_lbl_16_data_82F28[17][6] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    (uptr)lbl_16_data_82DB0__fzgx_offset_0, (uptr)lbl_16_data_82DB4__fzgx_offset_0, (uptr)lbl_16_data_82DB4__fzgx_offset_0, (uptr)lbl_16_data_82DB4__fzgx_offset_0, (uptr)lbl_16_data_82DB4__fzgx_offset_0, (uptr)lbl_16_data_82DB0__fzgx_offset_0, (uptr)lbl_16_data_82DB8__fzgx_offset_0, (uptr)lbl_16_data_82DB4__fzgx_offset_0,
    (uptr)lbl_16_data_82DB4__fzgx_offset_0, (uptr)lbl_16_data_82DB4__fzgx_offset_0, (uptr)lbl_16_data_82DB4__fzgx_offset_0, (uptr)lbl_16_data_82DB8__fzgx_offset_0, (uptr)lbl_16_data_82DC0__fzgx_offset_0, (uptr)lbl_16_data_82DB4__fzgx_offset_0, (uptr)lbl_16_data_82DB4__fzgx_offset_0, (uptr)lbl_16_data_82DB4__fzgx_offset_0,
    (uptr)lbl_16_data_82DB4__fzgx_offset_0, (uptr)lbl_16_data_82DC0__fzgx_offset_0, (uptr)lbl_16_data_82DD0__fzgx_offset_0, (uptr)lbl_16_data_82DB4__fzgx_offset_0, (uptr)lbl_16_data_82DB4__fzgx_offset_0, (uptr)lbl_16_data_82DB4__fzgx_offset_0, (uptr)lbl_16_data_82DB4__fzgx_offset_0, (uptr)lbl_16_data_82DEC__fzgx_offset_0,
    (uptr)lbl_16_data_82E10__fzgx_offset_0, (uptr)lbl_16_data_82DB4__fzgx_offset_0, (uptr)lbl_16_data_82DB4__fzgx_offset_0, (uptr)lbl_16_data_82DB4__fzgx_offset_0, (uptr)lbl_16_data_82DB4__fzgx_offset_0, (uptr)lbl_16_data_82E10__fzgx_offset_0, (uptr)lbl_16_data_82E1C__fzgx_offset_0, (uptr)lbl_16_data_82DB4__fzgx_offset_0,
    (uptr)lbl_16_data_82DB4__fzgx_offset_0, (uptr)lbl_16_data_82DB4__fzgx_offset_0, (uptr)lbl_16_data_82DB4__fzgx_offset_0, (uptr)lbl_16_data_82E1C__fzgx_offset_0, (uptr)lbl_16_data_82E24__fzgx_offset_0, (uptr)lbl_16_data_82DB4__fzgx_offset_0, (uptr)lbl_16_data_82DB4__fzgx_offset_0, (uptr)lbl_16_data_82DB4__fzgx_offset_0,
    (uptr)lbl_16_data_82DB4__fzgx_offset_0, (uptr)lbl_16_data_82E3C__fzgx_offset_0, (uptr)lbl_16_data_82E48__fzgx_offset_0, (uptr)lbl_16_data_82DB4__fzgx_offset_0, (uptr)lbl_16_data_82DB4__fzgx_offset_0, (uptr)lbl_16_data_82DB4__fzgx_offset_0, (uptr)lbl_16_data_82DB4__fzgx_offset_0, (uptr)lbl_16_data_82E54__fzgx_offset_0,
    (uptr)lbl_16_data_82E64__fzgx_offset_0, (uptr)lbl_16_data_82DB4__fzgx_offset_0, (uptr)lbl_16_data_82DB4__fzgx_offset_0, (uptr)lbl_16_data_82DB4__fzgx_offset_0, (uptr)lbl_16_data_82DB4__fzgx_offset_0, (uptr)lbl_16_data_82E70__fzgx_offset_0, (uptr)lbl_16_data_82E78__fzgx_offset_0, (uptr)lbl_16_data_82DB4__fzgx_offset_0,
    (uptr)lbl_16_data_82DB4__fzgx_offset_0, (uptr)lbl_16_data_82DB4__fzgx_offset_0, (uptr)lbl_16_data_82DB4__fzgx_offset_0, (uptr)lbl_16_data_82E80__fzgx_offset_0, (uptr)lbl_16_data_82E88__fzgx_offset_0, (uptr)lbl_16_data_82DB4__fzgx_offset_0, (uptr)lbl_16_data_82DB4__fzgx_offset_0, (uptr)lbl_16_data_82DB4__fzgx_offset_0,
    (uptr)lbl_16_data_82DB4__fzgx_offset_0, (uptr)lbl_16_data_82E90__fzgx_offset_0, (uptr)lbl_16_data_82E98__fzgx_offset_0, (uptr)lbl_16_data_82DB4__fzgx_offset_0, (uptr)lbl_16_data_82DB4__fzgx_offset_0, (uptr)lbl_16_data_82DB4__fzgx_offset_0, (uptr)lbl_16_data_82DB4__fzgx_offset_0, (uptr)lbl_16_data_82EA0__fzgx_offset_0,
    (uptr)lbl_16_data_82EA8__fzgx_offset_0, (uptr)lbl_16_data_82DB4__fzgx_offset_0, (uptr)lbl_16_data_82DB4__fzgx_offset_0, (uptr)lbl_16_data_82DB4__fzgx_offset_0, (uptr)lbl_16_data_82DB4__fzgx_offset_0, (uptr)lbl_16_data_82EB0__fzgx_offset_0, (uptr)lbl_16_data_82EBC__fzgx_offset_0, (uptr)lbl_16_data_82DB4__fzgx_offset_0,
    (uptr)lbl_16_data_82DB4__fzgx_offset_0, (uptr)lbl_16_data_82DB4__fzgx_offset_0, (uptr)lbl_16_data_82DB4__fzgx_offset_0, (uptr)lbl_16_data_82EC4__fzgx_offset_0, (uptr)lbl_16_data_82ECC__fzgx_offset_0, (uptr)lbl_16_data_82DB4__fzgx_offset_0, (uptr)lbl_16_data_82DB4__fzgx_offset_0, (uptr)lbl_16_data_82DB4__fzgx_offset_0,
    (uptr)lbl_16_data_82DB4__fzgx_offset_0, (uptr)lbl_16_data_82EDC__fzgx_offset_0, (uptr)lbl_16_data_82EE8__fzgx_offset_0, (uptr)lbl_16_data_82DB4__fzgx_offset_0, (uptr)lbl_16_data_82DB4__fzgx_offset_0, (uptr)lbl_16_data_82DB4__fzgx_offset_0, (uptr)lbl_16_data_82DB4__fzgx_offset_0, (uptr)lbl_16_data_82EF8__fzgx_offset_0,
    (uptr)lbl_16_data_82F08__fzgx_offset_0, (uptr)lbl_16_data_82DB4__fzgx_offset_0, (uptr)lbl_16_data_82DB4__fzgx_offset_0, (uptr)lbl_16_data_82DB4__fzgx_offset_0, (uptr)lbl_16_data_82DB4__fzgx_offset_0, (uptr)lbl_16_data_82F18__fzgx_offset_0
};
static u32 fn_16_6508_fzgx_pool_data_lbl_16_data_830C0[227 + 2] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x6500, 0x6501, 0x6502, 0x6503, 0x6D00, 0x6D01, 0x6D02, 0x6D03,
    0x8000, 0x8001, 0x8002, 0x8003, 0x5800, 0x5801, 0x5802, 0x5803,
    0x6900, 0x6901, 0x6902, 0x6903, 0x7500, 0x7501, 0x7502, 0x7503,
    0x6400, 0x6401, 0x6402, 0x6403, 0x7400, 0x7401, 0x7402, 0x7403,
    0x6300, 0x6301, 0x6302, 0x6303, 0x6C00, 0x6C01, 0x6C02, 0x6C03,
    0x5A00, 0x5A01, 0x5A02, 0x5A03, 0x6E00, 0x6E01, 0x6E02, 0x6E03,
    0x8200, 0x8201, 0x8202, 0x8203, 0x6B00, 0x6B01, 0x6B02, 0x6B03,
    0x7900, 0x7901, 0x7902, 0x7903, 0x6800, 0x6801, 0x6802, 0x6803,
    0x6A00, 0x6A01, 0x6A02, 0x6A03, 0x5900, 0x5901, 0x5902, 0x5903,
    0x6F00, 0x6F01, 0x6F02, 0x6F03, 0x5700, 0x5701, 0x5702, 0x5703,
    0x7200, 0x7201, 0x7202, 0x7203, 0x7E00, 0x7E01, 0x7E02, 0x7E03,
    0x7300, 0x7301, 0x7302, 0x7303, 0x7100, 0x7101, 0x7102, 0x7103,
    0x5B00, 0x5B01, 0x5B02, 0x5B03, 0x8100, 0x8101, 0x8102, 0x8103,
    0x6200, 0x6201, 0x6202, 0x6203, 0x7A00, 0x7A01, 0x7A02, 0x7A03,
    0x5D00, 0x5D01, 0x5D02, 0x5D03, 0x7C00, 0x7C01, 0x7C02, 0x7C03,
    0x5C00, 0x5C01, 0x5C02, 0x5C03, 0x6100, 0x6101, 0x6102, 0x6103,
    0x6000, 0x6001, 0x6002, 0x6003, 0x5E00, 0x5E01, 0x5E02, 0x5E03,
    0x7F00, 0x7F01, 0x7F02, 0x7F03, 0x5F00, 0x5F01, 0x5F02, 0x5F03,
    0x7700, 0x7701, 0x7702, 0x7703, 0x7000, 0x7001, 0x7002, 0x7003,
    0x7600, 0x7601, 0x7602, 0x7603, 0x7800, 0x7801, 0x7802, 0x7803,
    0x7D00, 0x7D01, 0x7D02, 0x7D03, 0x6700, 0x6701, 0x6702, 0x6703,
    0x7B00, 0x7B01, 0x7B02, 0x7B03, 0x6600, 0x6601, 0x6602, 0x6603,
    0x4A00, 0x5400, 0x3800, 0x3E00, 0x3700, 0x5500, 0x3000, 0x3500,
    0x3A00, 0x4000, 0x4400, 0x5000, 0x3300, 0x2E00, 0x3100, 0x4F00,
    0x3900, 0x3D00, 0x4C00, 0x3F00, 0x4800, 0x5200, 0x4500, 0x5300,
    0x3C00, 0x5600, 0x4300, 0x4200, 0x3200, 0x2F00, 0x3400, 0x3600,
    0x4D00, 0x4600, 0x4100, 0x5100, 0x4E00, 0x4700, 0x3B00, 0x4B00,
    0x4900, 0x25732530, 0x32640000, 0x81F40000, 0x25303264, 0x0, 0x31303030, 0x6B670000,
    0x25730A00, 0x2534646B, 0x670A0000
};
static union { u8 v[8]; u32 w[2]; } fn_16_6508__fzgx_pool_data_lbl_16_data_82DB0_69C = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    0x63, 0x30, 0x78, 0x38, 0x33, 0x62, 0x34, 0x00
}};
static union { u8 v[8]; u32 w[2]; } fn_16_6508__fzgx_pool_data_lbl_16_data_82DB0_6A4 = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    0x63, 0x30, 0x78, 0x38, 0x33, 0x62, 0x32, 0x00
}};
#pragma section code_type ".fzgxpool"
static void fn_16_6508_fzgx_data_layout_lbl_16_data_82DB0(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: keeps the retail .data objects in retail order */
    s = *(u8 *)fn_16_6508_fzgx_pool_data_lbl_16_data_82DB0;
    s = *(u8 *)fn_16_6508_fzgx_pool_data_lbl_16_data_82F28;
    s = *(u8 *)fn_16_6508_fzgx_pool_data_lbl_16_data_830C0;
    s = *(u8 *)fn_16_6508__fzgx_pool_data_lbl_16_data_82DB0_69C.v;
    s = *(u8 *)fn_16_6508__fzgx_pool_data_lbl_16_data_82DB0_6A4.v;
}
#pragma section code_type ".text"

static inline char * fn_16_6508_array_read(char * *array, s32 index) { return array[index]; }
void fn_16_6508(void) {
    fn_16_6508_ProfileState *state;
    char **namesA;
    char **namesB;
    s16 x;
    s32 y;
    uptr (*names)[6];
    FontDrawPacket pkt;

    
    pkt = lbl_1_rodata_26F8;
    state = &(*((fn_16_6508_ProfileState *)&lbl_1_bss_8B614));
    pkt.x = 320.0f;
    pkt.y = 240.0f + lbl_1_rodata_8558[state->unk_c];
    pkt.z = 300.0f;
    pkt.flags = 10;
    fn_1_8D3F8( (void *)(ProfileCar *)((((ProfileCar *)&lbl_16_bss_154))), (void *)(FontDrawPacket *)(&pkt), (void *)(s32 (*)(u32))(fn_16_5F18), (void *)(fn_16_6508_ProfileState *)(state));
    fn_16_61D4();
    fn_1_133DBC(0);
    fn_16_2560(state->unk_c);
    fn_1_49410();
    fn_1_495B0(0x80000000);
    fn_1_4965C(2);
    fn_1_4955C(0.5f, 0.5f);
    fn_1_495C8(8);
    fn_1_495A0(1.0f);
    fn_1_4955C(0.5f, 0.5f);

    names = fn_16_6508_fzgx_pool_data_lbl_16_data_82F28;
    namesB = (char **)names[7];
    namesA = (char **)names[6];
    x = 0x275 - (s32)MAX(fn_1_4B068(fn_16_6508_array_read(namesA, (*((fn_16_6508_ProfileState *)&lbl_1_bss_8B614)).unk_a)), fn_1_4B068(fn_16_6508_array_read(namesB, (*((fn_16_6508_ProfileState *)&lbl_1_bss_8B614)).unk_a)));
    if (fn_1_A5DC4()) {
        x += 0x5e;
    }
    y = x - 20;

    fn_1_496FC(y, 56.0f);
    fn_1_4954C(5.0f);
    fn_1_4955C(0.6666667f, 0.6666667f);
    fn_1_4AE0C(((char *)fn_16_6508__fzgx_pool_data_lbl_16_data_82DB0_69C.v));
    fn_1_4955C(0.5f, 0.5f);
    fn_1_496FC(x, 56.0f);
    fn_1_4AE0C(fn_16_6508_array_read(namesA, (*((fn_16_6508_ProfileState *)&lbl_1_bss_8B614)).unk_a));

    if (((s32)fn_1_FA1A8(state->unk_c)) == 1) {
        fn_1_496FC(y, 74.0f);
        fn_1_4955C(0.6666667f, 0.6666667f);
        fn_1_4AE0C(((char *)fn_16_6508__fzgx_pool_data_lbl_16_data_82DB0_6A4.v));
        fn_1_4955C(0.5f, 0.5f);
        fn_1_496FC(x, 74.0f);
        fn_1_4AE0C(fn_16_6508_array_read(namesB, (*((fn_16_6508_ProfileState *)&lbl_1_bss_8B614)).unk_a));
    }

    if (fn_1_A5DC4()) {
        fn_16_2EEC(state->unk_c, -0x46, 0x17c);
    } else {
        fn_16_2EEC(state->unk_c, 0x18, 0x17c);
    }
    fn_16_3340(state->unk_c);
}
#undef MAX
/* fzgx:end fn_16_6508 */

/* fzgx:begin fn_16_6B24 */
#ifdef __MWERKS__
static inline u32 fn_16_6B24_array_read(u32 *array, s32 index) { return array[index]; }
#define FN_16_6B24_ARRAY(p) ((u32 *)(p))
#else
/* the tables hold text pointers: 8 bytes each on the host, read as %s by fn_1_4AE0C */
static inline const char *fn_16_6B24_array_read(const char **array, s32 index) { return array[index]; }
#define FN_16_6B24_ARRAY(p) ((const char **)(p))
#endif
void fn_16_6B24(void) {
    struct fn_16_6B24_lbl_16_rodata_58 *p_lbl_16_rodata_58;
    struct fn_16_6B24_lbl_1_bss_8B614 *p_lbl_1_bss_8B614;
    FontDrawPacket loc_8;
    f32 v1;

    p_lbl_16_rodata_58 = (struct fn_16_6B24_lbl_16_rodata_58 *)&lbl_16_rodata_58;
    loc_8 = lbl_1_rodata_26F8;
    loc_8.x = PROFILE_POOL58(p_lbl_16_rodata_58, unk_140);
    loc_8.y = PROFILE_POOL58(p_lbl_16_rodata_58, unk_1A0);
    loc_8.z = PROFILE_POOL58(p_lbl_16_rodata_58, unk_1A4);
    if ((s8)fn_1_A5DC4() != 0) {
    loc_8.scale_x = loc_8.scale_x * PROFILE_POOL58(p_lbl_16_rodata_58, unk_1DC);
    loc_8.scale_y = loc_8.scale_y * PROFILE_POOL58(p_lbl_16_rodata_58, unk_1DC);
    }
    loc_8.flags = 10;
    fn_1_8D3F8(lbl_16_bss_154, &loc_8, fn_16_69B8, &lbl_1_bss_8B614);
    fn_1_133DBC(0);
    p_lbl_1_bss_8B614 = (struct fn_16_6B24_lbl_1_bss_8B614 *)&lbl_1_bss_8B614;
    if (p_lbl_1_bss_8B614->unk_2C == 0) {
    fn_16_2560(p_lbl_1_bss_8B614->unk_C);
    if ((s8)fn_1_A5DC4() != 0) {
    fn_16_2EEC(p_lbl_1_bss_8B614->unk_C, -70, 102);
    } else {
    fn_16_2EEC(p_lbl_1_bss_8B614->unk_C, 24, 102);
    }
    fn_16_3BCC(p_lbl_1_bss_8B614->unk_C, 616, 439);
    }
    fn_1_49410();
    fn_1_495B0(0x80000000);
    fn_1_4965C(2);
    v1 = PROFILE_POOL58(p_lbl_16_rodata_58, unk_2C);
    fn_1_4955C(v1, v1);
    fn_1_495C8(16);
    if ((s8)fn_1_A5DC4() != 0) {
    fn_1_496FC(PROFILE_POOL58(p_lbl_16_rodata_58, unk_1E0), PROFILE_POOL58(p_lbl_16_rodata_58, unk_10));
    } else {
    fn_1_496FC(PROFILE_POOL58(p_lbl_16_rodata_58, unk_6C), PROFILE_POOL58(p_lbl_16_rodata_58, unk_10));
    }
    fn_1_4AE0C(lbl_16_data_83500,
    fn_16_6B24_array_read(FN_16_6B24_ARRAY(&lbl_16_data_82F28.at_C0), lbl_1_bss_8B614.unk_0a),
    fn_16_6B24_array_read(FN_16_6B24_ARRAY(&lbl_16_data_82F28.at_D8), lbl_1_bss_8B614.unk_0a),
    fn_16_6B24_array_read(FN_16_6B24_ARRAY(&lbl_16_data_82F28.at_F0), lbl_1_bss_8B614.unk_0a));
}
/* fzgx:end fn_16_6B24 */
