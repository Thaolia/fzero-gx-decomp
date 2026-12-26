/* PAL (GFZP01) regional pieces of rel/profile/profile/_epilog.c: the USA blocks of functions whose bytes the PAL retail object carries unchanged, built from the USA prologue.
   USA does not build this file. */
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
    u8 pad_70[0xD0];
    f32 unk_140;
    u8 pad_144[0x5C];
    f32 unk_1A0;
    f32 unk_1A4;
    u8 pad_1A8[0x34];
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

/* fzgx:begin fn_16_96C */
/* --- rel/profile/fn_16_96C.c --- */

void fn_16_96C(u32 arg0) {
    u32 v0;
    u32 v1;
    u32 v2;
    fn_16_AA8();
    v0 = arg0;
    if ((s32)fn_16_A38() == 0 && (s32)fn_1_4C10() == 0) {
    v1 = lbl_1_bss_8B614.unk_04;
    v2 = v1;
    if ((v1 & ~0x7FFFFFFF) != 0) {
    v2 = (v2 & 0x7FFFFFFF);
    lbl_1_bss_8B614.unk_04 = v2;
    lbl_1_bss_968 = 1;
    } else {
    if ((v2 & 0x40000000) != 0) {
    v2 = (v2 & 0xBFFFFFFF);
    lbl_1_bss_8B614.unk_04 = v2;
    lbl_1_bss_968 = 8;
    }
    }
    }
}
/* fzgx:end fn_16_96C */

/* fzgx:begin fn_16_9EC */
/* --- rel/profile/fn_16_9EC.c --- */

void fn_16_9EC(void) {
    fn_1_435C(lbl_16_bss_14C);
    fn_1_407C();
    fn_1_3CC4();
    fn_1_435C(lbl_16_bss_150);
    fn_1_407C();
}
/* fzgx:end fn_16_9EC */

/* fzgx:begin fn_16_A34 */
/* --- rel/profile/fn_16_A34.c --- */

// fn_16_A34: empty in retail (single blr).
void fn_16_A34(void) {
}
/* fzgx:end fn_16_A34 */

/* fzgx:begin fn_16_A38 */
/* --- rel/profile/fn_16_A38.c --- */

u32 fn_16_A38(void) {
    u32 flags;
    if ((s32)lbl_16_bss_21C == -1) {
        fn_1_4C10();
    }
    flags = lbl_1_bss_8B614.unk_4c;
    if ((flags & 0x80000000) != 0 &&
        (flags & 0x1) == 0 &&
        (lbl_1_bss_8B614.unk_04 & 0x10000000) == 0) {
        return 1;
    }
    return fn_1_4C10() != 0;
}
/* fzgx:end fn_16_A38 */

/* fzgx:begin fn_16_AA8 */
/* --- rel/profile/fn_16_AA8.c --- */

void fn_16_AA8(void) {
    s16 delta;
    s16 value;
    Struct_lbl_1_bss_8B614 *p = &lbl_1_bss_8B614;

    if (!(p->unk_4c & 0x80000000)) {
        return;
    }
    delta = p->unk_50;
    value = p->unk_52;
    value += delta;
    p->unk_52 = value;
    if (delta <= 0 || value < p->unk_54) {
        if (delta >= 0) {
            return;
        }
        if (p->unk_52 > lbl_1_bss_8B614.unk_54) {
            return;
        }
    }
    p->unk_4c = 0;
}
/* fzgx:end fn_16_AA8 */

/* fzgx:begin fn_16_B10 */
/* --- rel/profile/fn_16_B10.c --- */


void * fn_16_B10(void) {
    lbl_1_bss_8B614.unk_58 = 2;
    return &lbl_1_bss_8B614;
}
/* fzgx:end fn_16_B10 */

/* fzgx:begin fn_16_DC8 */
/* --- rel/profile/fn_16_DC8.c --- */

void fn_16_DC8(u32 arg0) {
    uptr v0;
    uptr t0;
    v0 = arg0;
    if ((s32)lbl_16_data_82B00 != -1) {
    v0 = lbl_16_bss_150;
    t0 = fn_1_435C(v0);
    v0 = t0;
    v0 = *(u32 *)&lbl_16_data_82B00;
    fn_1_426C(v0);
    lbl_16_data_82B00 = -1;
    }
}
/* fzgx:end fn_16_DC8 */

/* fzgx:begin fn_16_E20 */
/* --- rel/profile/fn_16_E20.c --- */

s16 fn_16_E20(void) {
    s16 idx;
    s16 v;
    s16 i;
#ifdef __MWERKS__
    s16 found;
#else
    s16 found = 0; /* retail keeps whatever the register held when no entry matches */
#endif
    s32 t;
    s32 max;

    idx = lbl_1_bss_8B614.unk_08;
    v = 0;
    if ((lbl_1_bss_9F8[idx].unk_10 & 1) || (lbl_1_bss_9F8[idx].unk_12 & 1)) {
        v = -1;
    }
    if (((lbl_1_bss_9F8[idx].unk_10 >> 1) & 1) || ((lbl_1_bss_9F8[idx].unk_12 >> 1) & 1)) {
        v++;
    }
    if (v != 0) {
        fn_1_A2D84(0xA9010000);
        if (v < 0) {
            lbl_1_bss_8B614.unk_4c = 0;
            lbl_1_bss_8B614.unk_4c |= 0x80000000;
            lbl_1_bss_8B614.unk_50 = v;
            lbl_1_bss_8B614.unk_4c |= 0x20000001;
            lbl_1_bss_8B614.unk_52 = 0;
            lbl_1_bss_8B614.unk_54 = v * 5;
        } else {
            lbl_1_bss_8B614.unk_4c = 0;
            lbl_1_bss_8B614.unk_4c |= 0x80000000;
            lbl_1_bss_8B614.unk_50 = v;
            lbl_1_bss_8B614.unk_4c |= 0x40000001;
            lbl_1_bss_8B614.unk_52 = 0;
            lbl_1_bss_8B614.unk_54 = v * 5;
        }
        for (i = 0; i < 41; i++) {
            if (lbl_16_bss_B060[i] == lbl_1_bss_8B614.unk_0c) {
                found = i;
                break;
            }
        }
        do {
            max = lbl_16_bss_B0B2 - 1;
            t = found + v;
            found = (t > max) ? 0 : ((t < 0) ? max : t);
        } while (fn_1_F7BE4(lbl_16_bss_B060[found]) == 0);
        lbl_1_bss_8B614.unk_0c = lbl_16_bss_B060[found];
    }
    if ((lbl_1_bss_9F8[idx].unk_8 >> 9) & 1) {
        fn_1_A2D84(0xA9010200);
        return -1;
    }
    if ((lbl_1_bss_9F8[idx].unk_8 >> 8) & 1) {
        fn_1_A2D84(0xA9010100);
        return 1;
    }
    return 0;
}
/* fzgx:end fn_16_E20 */
