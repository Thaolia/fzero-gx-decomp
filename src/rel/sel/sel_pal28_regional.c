/* PAL (GFZP01) code-only regional fragments of rel/sel/sel.c: the USA blocks of the functions whose PAL retail code is the same; file-scope data
   definitions are extern declarations (the data stays the retail one), symbol names are PAL's. USA does not build this file. */
#include "types.h"
#include "fzgx_layout.h"
#include "rel/main_rel/rob_size.h"
#define ROB_SZ FZGX_ROB_SIZE
#include "fzgx_layout.h"
#include "rel/main_rel/car_panel.h"
#include "rel/main_rel/task_pool.h"
#include "rel/main_rel/loadfile.h"
#include "rel/main_rel/memcard_card.h"
#include "sofdec/sj.h"
#include "rel/main_rel/game_mode.h"
#include "rel/sel/sel_state.h"
#include "game/main_rel/car_types.h"
#include "rel/main_rel/static_disp_record.h"
#include "rel/main_rel/game_link.h"
#include "fzgx_endian.h"
/* retail strides as literals where pointers are 4 bytes: MWCC schedules a literal multiplier differently from a sizeof expression */
#if FZGX_RETAIL_LAYOUT
#define STATIC_DISP_SET_STRIDE 0xA20
#else
#define STATIC_DISP_SET_STRIDE ((s32)sizeof(StaticDispSet))
#endif
/* ---- sel.c: character, course and machine select (fze.sel.rel, first translation unit) ---- */
typedef struct {
    u32 unk_0;
    u8 unk_4;
} SelLight;
typedef struct {
    u8 pad_0[2];
    u8 value_2;
    u8 pad_3[1];
    u16 value_4;
    u8 pad_6[2];
    u32 value_8;
} SelEvent; /* The block lbl_1_bss_6EAD0 points at: two handles, then the two ADXT work areas. */
typedef struct {
    void *a;
    void *b;
    u8 pad_8[8]; /* sound.c's SoundStreams keeps two words here on every target */
    u8 work_a[0x4A248]; /* the first area spans two ADXT work sizes */
    u8 work_b[0x25124];
} SelADXT;
typedef struct {
    s16 id;
    u8 pad_2[2];
    u32 flags;
} SelCell; /* main_rel game state and interfaces */
extern SelState lbl_1_bss_8B3A0;
extern volatile u32 lbl_1_bss_8B5F4[8]; /* fzgx-allow: S2 handle slots: fn_10_C654 callbacks queued through fn_1_46B44 write them later */
#ifdef __MWERKS__
extern s16 lbl_1_bss_960;
extern s16 lbl_1_bss_962;
extern s16 lbl_1_bss_968;
extern s16 lbl_1_bss_96A;
#endif
extern SelLight lbl_1_bss_970;
extern SelEvent lbl_1_bss_9C;
extern s16 lbl_1_bss_8CA26;
extern u8 lbl_1_bss_8CA28;
extern SelADXT *lbl_1_bss_6EAD0;
extern void *lbl_1_bss_7167C;
extern void *lbl_1_bss_71680;
extern void *lbl_1_bss_71684;
extern u32 lbl_801A6410;
extern s32 fn_1_152970(s16 *, s16 *, s16, u32, SelCell *, s16, s16);
extern void OSPanic(const char *, int, const char *, ...);
extern void fn_80008BEC(void *, int, u32);
extern void fn_1_A0680(void);
extern void *fn_1_4630(u32, u32, const char *, s32);
extern void *fn_1_45D0(u32, u32, const char *, u32);
extern void fn_1_46B4(u32, void *, const char *, int);
extern u32 fn_1_7BA08(u16, u16, u16);
extern void fn_1_7BA48(void *);
extern void fn_1_3CF0(void *, u32);
extern void fn_1_5124(uptr, uptr);
extern void fn_1_411A4(u32);
extern void fn_1_48418(int);
extern void fn_1_479F0(s16);
extern void fn_1_469BC(void);
extern void fn_1_4706C(void);
extern void fn_1_46A60(void);
extern void fn_1_159440(int, int);
extern void fn_1_47F74(s32);
extern void fn_1_52070(u32);
extern u32 fn_1_4404(void);
extern u32 fn_800090A4(u32);
extern s32 fn_1_46BA0(void *, u32);
extern u32 fn_1_46ED8(void);
extern void fn_1_46A8C(u32);
extern void fn_1_465D0(const char *, s32);
extern s32 fn_1_46B44(void (*)(void *), void *);
extern void fn_1_41104(u32);
extern void fn_1_47E54(s32);
extern s32 fn_1_46BFC(void);
extern void fn_80008E84(u32);
extern void fn_8006CE1C(f32);
extern uptr fn_1_435C(uptr);
extern s32 fn_1_3F8C(const char *, void *, void *, u32);
extern void fn_1_7BAF8(u8 *buf);
extern void fn_1_A5330(u8, s16);
extern s16 fn_1_12EF24(s16, s16);
extern s16 fn_1_8D7C8(void);
extern void fn_1_12F17C(void);
extern void fn_1_36ADC(void);
extern void fn_1_407C(void);
extern void fn_1_3CC4(void);
extern int fn_1_4C10(void);
extern void fn_1_12C060(void *);
extern void fn_1_A266C(void);
extern void fn_1_A2D84(u32);
extern void fn_1_41A8(void);
extern void fn_1_6400(void);
extern void fn_1_46DC4(sptr);
extern void fn_8004BF0C(void *, u32);
extern void ADXT_Stop(void *);
extern void fn_1_A0AA4(void);
extern void fn_1_1596DC(int);
extern void fn_1_47A60(s16);
extern void fn_1_484CC(s32);
extern void fn_1_48140(int);
extern void fn_1_412A0(u32); /* functions of this file used before their definition */
void fn_10_834(void);
void fn_10_AB8(void);
void fn_10_D2C(void);
void fn_10_CF50(void);
void fn_10_CFDC(void); /* ---- .data ---- */
/* link state names: a static table of a header that both sel translation units include */
extern char *lbl_10_data_200[45];
extern s8 lbl_10_data_2B4[0x70];
extern s16 lbl_10_data_324[114];
extern s16 lbl_10_data_408[38];
extern s16 lbl_10_data_454;
extern s16 lbl_10_data_456;
extern s16 lbl_10_data_458;
extern s16 lbl_10_data_45A;
extern u32 lbl_10_data_45C;
/* button sequences, ended by 0xFFFFFFFF: fn_1_15BCDC reads them as u32 command words (kind << 24, buttons << 4,
   controller in the low nibble), so each word is a FZGX_U8_QUAD */
extern u8 lbl_10_data_460[48];
extern u8 lbl_10_data_490[48];
extern u8 lbl_10_data_4C0[48];
extern u8 lbl_10_data_4F0[36];
extern u8 lbl_10_data_514[36];
extern u8 *lbl_10_data_538[5];
extern struct {
    u32 count;
    u8 **sequences;
} lbl_10_data_54C;
extern s16 lbl_10_data_554[4];
extern s16 lbl_10_data_55C[4];
extern s32 lbl_10_data_564[2];
extern char *lbl_10_data_574; /* heap handle: fn_10_C5E0, queued through fn_1_46B44, frees the heap and writes -1 here */
extern void *volatile lbl_10_data_578;
extern char lbl_10_data_57C[];
extern char lbl_10_data_584[]; /* ---- .bss ---- */
extern void *lbl_10_bss_0;
extern void *lbl_10_bss_4;
extern s16 lbl_10_bss_8;
extern s16 lbl_10_bss_A;
extern s8 lbl_10_bss_C;
extern u32 lbl_10_bss_10;
extern s32 lbl_10_bss_14;
extern s16 lbl_10_bss_18;
extern s16 lbl_10_bss_1A;
extern SelCell lbl_10_bss_1C[6][19];
/* 9 records of 0x81C0 bytes, each a multiple of 32. The buffer starts at a 32-byte boundary
   (0x3C0, after the 0x390-byte grid). */
extern u8 lbl_10_bss_3C0[0x48FC0];
extern Car *lbl_10_bss_49380;
extern uptr lbl_10_bss_49384;
extern uptr lbl_10_bss_49388;
extern s16 lbl_10_bss_4938C;
extern s8 lbl_10_bss_4938E;
extern u8 lbl_10_bss_4938F;
extern u8 lbl_10_bss_49390[0x10];
extern u8 lbl_10_bss_493A0[9 * sizeof(StaticDispSet)];
extern u8 lbl_10_bss_4EEC0[4 * sizeof(StaticDispSet)];
/* fn_10_3A98, fn_10_436C, fn_10_4D78 and fn_10_7E84 read the module's .bss through views based at
   lbl_10_bss_0; the objects are defined separately, so outside MWCC each use names its own object. */
#ifdef __MWERKS__
#define SEL_BSS(view, object) (view)
#else
#define SEL_BSS(view, object) (object)
#endif
/* ---- private types of the TU1 blocks */
/* fn_10_D2C */
typedef struct {
    u8 pad_0[0xE];
    s16 unk_E;
    u8 pad_10[4];
    u8 unk_14;
    u8 pad_15[0xB];
} fn_10_D2C_SelPlayer; /* fn_10_D2C */
typedef struct {
    u8 unk_0;
    u8 pad_1[5];
} SelD5B8; /* fn_10_D2C */
typedef struct {
    u16 unk_0;
    u8 pad_2[0xA];
    u16 unk_C;
    u16 unk_E;
    u16 unk_10;
    u16 unk_12;
    u16 unk_14;
} SelWindow; /* fn_10_D2C */
typedef struct {
    u8 pad_0[0x2C];
    SelWindow window;
    u8 pad_42[0x2C];
} SelD5DC; /* fn_10_D2C */
typedef struct {
    u32 unk_0;
    u32 unk_4;
} SelD888; /* fn_10_D2C */
typedef struct {
    u8 unk_0;
    u8 unk_1;
    u8 unk_2;
    u8 unk_3;
    u8 unk_4;
    u8 unk_5;
    u8 unk_6[5];
    u8 unk_B;
} TitleSlotInfo; /* fn_10_12D8 */
struct State {
    s16 current;
    s16 previous;
    u8 pad4[0x90];
    u32 flags;
    u8 pad98[0xC];
    u8 *entries;
    u8 padA8[0x81];
    u8 active;
}; /* fn_10_1544 */
typedef struct {
    u8 pad_0[0xA];
    s8 unk_a;
    u8 pad_b[1];
} SelRow; /* fn_10_1544 */
typedef struct {
    u16 unk_0;
    u16 unk_2;
    u8 pad_4[0x4];
    u16 unk_8;
    u8 pad_a[0x6];
    u16 unk_10;
    u16 unk_12;
} SelInput; /* fn_10_1F9C */
#include "adx/adxt.h"
/* fn_10_21EC */
struct SelTile {
    u8 pad_0[0x8];
    u16 unk_8;
    u8 pad_A[0xa];
    u16 unk_14;
}; /* fn_10_3350 */
typedef signed short s16; /* fn_10_3350 */
/* fn_10_3350 */
typedef unsigned char u8; /* fn_10_3350 */
typedef unsigned short u16; /* fn_10_3350 */
/* fn_10_3350 */
typedef struct {
u8 pad0[0xe];
s16 unk_e;
u8 pad10[0x10];
} Player; /* fn_10_3350 */
typedef struct {
u8 pad0[4];
s16 mode;
u8 pad6[0x94 - 6];
u32 flags;
u8 pad98[6];
u8 index;
u8 pad9f[5];
u8 *data;
u8 padA8[0x129 - 0xa8];
u8 unk_129;
} Global; /* fn_10_3350 */
typedef struct {
s32 a;
s32 b;
} Pair; /* fn_10_3350 */
typedef struct {
u32 a, b;
} Result; /* fn_10_3954 */
typedef struct {
    u8 a;
    u8 pad[3];
    u32 arr[1];
} fn_10_3954_SelEnt; /* fn_10_3954 */
typedef struct {
    u8 pad0[0x40e00];
    u32 flags;
    u8 b4;
    u8 b5;
    u8 pad1[0x48FA0 - 0x40e06];
    u8 x;
    u8 pad2[3];
    fn_10_3954_SelEnt e[3];
} SelBig; /* fn_10_3A98 */
typedef struct {
    u32 unk_0;  
    u32 unk_4;  
    s16 unk_8;  
    s16 unk_A;  
    u8 unk_C;  
    u8 pad_D[0x3];
    u32 unk_10;  
} Obj_10_bss_0; /* fn_10_3A98 */
typedef struct {
    u32 unk_0;  
    u8 pad_4[0x3];
    u8 unk_7;  
    u8 pad_8[0x48FB8];
} Obj_10_bss_3C0; /* fn_10_3A98 */
typedef struct {
    u8 pad[4];
    u32 flags;
} fn_10_3A98_SelSlot; /* fn_10_3A98 */
typedef struct {
    u8 pad[0x18];
    s16 index_x;
    s16 index_y;
    fn_10_3A98_SelSlot slots[][19];
} fn_10_3A98_SelState; /* fn_10_3A98 */
typedef struct {
    u8 pad[0x94];
    u32 flags;
} fn_10_3A98_GlobalState; /* fn_10_3B44 */
typedef struct {
    u8 pad[4];
    u32 flags;
} fn_10_3B44_SelSlot; /* fn_10_3B44 */
typedef struct {
    u32 unk_0;
    u8 unk_4;
    u8 unk_5;
    u8 pad[0x81C0 - 6];
} fn_10_3B44_SelEnt; /* fn_10_3B44 */
typedef struct {
    s16 key;
    u16 pad;
    u32 mask;
} SelFnEntry; /* fn_10_3DE0 */
typedef struct fn_10_3DE0_SelEntry {
    u32 flags;                  /* 0x0 */
    u8 pad04;                   /* 0x4 */
    u8 value5;                  /* 0x5 */
    u8 pad06;                   /* 0x6 */
    u8 type7;                   /* 0x7 */
    u8 pad08[0x81a0 - 0x8];
    u8 source_index;            /* 0x81a0 */
    u8 pad81a1[0x81c0 - 0x81a1];
} fn_10_3DE0_SelEntry; /* fn_10_3DE0 */
typedef struct SelResult {
    Car *object;          /* 0x0 */
    u8 kind4;                   /* 0x4 */
    u8 pad05[0x10420 - 0x5];
    void *zero10420;            /* 0x10420 */
    void (*cb10424)(void);      /* 0x10424 */
    void (*cb10428)(void);      /* 0x10428 */
    void (*cb1042c)(void);      /* 0x1042c */
} SelResult; /* fn_10_3DE0 */
typedef struct CopyData {
    u32 words[sizeof(Car) / 4];  /* a whole Car (0x440 bytes in retail layout) */
} CopyData; /* fn_10_3F54 */
typedef signed char s8; /* fn_10_3F54 */
typedef double f64; /* fn_10_3F54 */
typedef struct Entry9C8 {
u8 pad_0[0xA];
s8 unk_A;
u8 pad_B;
} Entry9C8; /* fn_10_3F54 */
typedef struct Entry9F8 {
volatile u16 unk_0;  /* fzgx-allow: S2 volatile keeps the verified access order */
u8 pad_2[0x12];
} Entry9F8; /* fn_10_436C */
typedef struct {
    u8 pad0[0x94];
    u32 flags;
    u8 pad98[7];
    u8 value;
    u8 padA0[4];
    u8 *items;
} fn_10_436C_SelState; /* fn_10_4838 */
struct fn_10_4838_lbl_10_bss_55CE0 {
    u8 unk_0;
}; /* fn_10_4AE0 */
typedef struct fn_10_4AE0_Sig_fn_1_152840_Entry {
    s16 id;
    u8 pad[2];
    u32 flags;
} fn_10_4AE0_Sig_fn_1_152840_Entry; /* fn_10_4AE0 */
typedef struct {
    u16 unk0;
    u32 unk4;
    u8 unk8;
    u8 pad9[3];
    u32 unkC;
    u32 unk10;
    u32 unk14;
    u32 unk18;
} Sig_fn_1_12C0EC_FnData; /* fn_10_4D78 */
typedef struct Sig_fn_1_152840_Entry { s16 id; u8 pad[2]; u32 flags; } Sig_fn_1_152840_Entry; /* fn_10_4D78 */
typedef struct { s16 key; u16 pad; u32 mask; } Sig_fn_1_152970_Fn152970Entry; /* fn_10_4D78 */
struct fn_10_4D78_lbl_10_bss_0 { u8 pad[0x18]; s16 unk_18; s16 unk_1A; Sig_fn_1_152840_Entry unk_1C[1]; }; /* fn_10_4D78 */
struct fn_10_4D78_lbl_1_bss_8B3A0 {
u8 pad_0[4]; s16 unk_4; u8 pad_6[8]; s16 unk_E;
u8 pad_10[0x1E]; s16 unk_2E; u8 pad_30[0x1E]; s16 unk_4E;
u8 pad_50[0x1E]; s16 unk_6E; u8 pad_70[0x24]; u32 unk_94;
u8 pad_98[6]; u8 unk_9E;
}; /* fn_10_5230 */
typedef struct {
    u8 pad_0[0xE];
    s16 unk_E;
    u8 pad_10[0x4];
    u8 unk_14;
    u8 pad_15[0xB];
} fn_10_5230_Entry; /* fn_10_5230 */
typedef struct {
    u8 pad_0[0x2];
    s16 unk_2;
    u8 pad_4[0x4];
    u8 unk_8;
    u8 pad_9[0x17];
} fn_10_5230_Record; /* fn_10_5230 */
typedef GameLink fn_10_5230_Desc; /* fn_10_5230 */
typedef struct {
    u32 unk_0;
    u32 unk_4;
    u32 unk_8;
    u32 unk_C;
} fn_10_5230_lbl_1_bss_8B5F4; /* fn_10_5780 */
struct Fn105780 {
    u8 pad[0x92];
    u16 value;
}; /* fn_10_578C */
struct fn_10_578C_lbl_1_bss_8B3A0 {
    u8 pad_0[0x98];
    u32 unk_98;
}; /* fn_10_5E94 */
typedef signed char fn_10_5E94_s8; /* fn_10_5E94 */
typedef signed short fn_10_5E94_s16; /* fn_10_5E94 */
typedef s32 fn_10_5E94_s32; /* fn_10_5E94 */
typedef unsigned char fn_10_5E94_u8; /* fn_10_5E94 */
typedef unsigned short fn_10_5E94_u16; /* fn_10_5E94 */
typedef u32 fn_10_5E94_u32; /* fn_10_5E94 */
typedef struct {
fn_10_5E94_u8 pad_0[0x19];
fn_10_5E94_u8 unk_19;
} fn_10_5E94_Obj_1_bss_8B3A0_AtA4; /* fn_10_5E94 */
typedef struct {
fn_10_5E94_s16 unk_0;
fn_10_5E94_u8 pad_2[0x2];
fn_10_5E94_s16 unk_4;
fn_10_5E94_u8 pad_6[0x2];
fn_10_5E94_s16 unk_8;
fn_10_5E94_u8 pad_A[0x4];
fn_10_5E94_s16 unk_E;
fn_10_5E94_u8 pad_10[0x4];
fn_10_5E94_u8 unk_14;
fn_10_5E94_u8 pad_15[0x19];
fn_10_5E94_s16 unk_2E;
fn_10_5E94_u8 pad_30[0x5C];
fn_10_5E94_s16 unk_8C;
fn_10_5E94_u8 pad_8E[0x2];
fn_10_5E94_s16 unk_90;
fn_10_5E94_s16 unk_92;
fn_10_5E94_u32 unk_94;
fn_10_5E94_u8 pad_98[0x6];
fn_10_5E94_u8 unk_9E;
fn_10_5E94_u8 unk_9F;
fn_10_5E94_u8 pad_A0[0x4];
fn_10_5E94_Obj_1_bss_8B3A0_AtA4 *unk_A4;
fn_10_5E94_u8 pad_A8[0x8];
fn_10_5E94_s16 unk_B0;
fn_10_5E94_s16 unk_B2;
fn_10_5E94_u8 pad_B4[0xC];
fn_10_5E94_s16 unk_C0;
fn_10_5E94_s16 unk_C2;
fn_10_5E94_u8 pad_C4[0xC];
fn_10_5E94_s16 unk_D0;
fn_10_5E94_s16 unk_D2;
fn_10_5E94_u8 pad_D4[0xC];
fn_10_5E94_u32 unk_E0;
fn_10_5E94_u32 unk_E4;
fn_10_5E94_u32 unk_E8;
fn_10_5E94_u32 unk_EC;
fn_10_5E94_u32 unk_F0;
fn_10_5E94_u32 unk_F4;
fn_10_5E94_u32 unk_F8;
fn_10_5E94_u32 unk_FC;
fn_10_5E94_u32 unk_100;
fn_10_5E94_u32 unk_104;
fn_10_5E94_u32 unk_108;
fn_10_5E94_u32 unk_10C;
fn_10_5E94_u32 unk_110;
fn_10_5E94_u32 unk_114;
fn_10_5E94_u32 unk_118;
fn_10_5E94_u32 unk_11C;
fn_10_5E94_u32 unk_120;
fn_10_5E94_u32 unk_124;
fn_10_5E94_u8 unk_128;
fn_10_5E94_u8 unk_129;
fn_10_5E94_u8 pad_12A[0x2];
fn_10_5E94_s16 unk_12C;
fn_10_5E94_s16 unk_12E;
fn_10_5E94_s16 unk_130;
fn_10_5E94_s16 unk_132;
fn_10_5E94_s16 unk_134;
fn_10_5E94_s16 unk_136;
fn_10_5E94_s16 unk_138;
fn_10_5E94_s16 unk_13A;
fn_10_5E94_s16 unk_13C;
fn_10_5E94_u8 pad_13E[0x2];
fn_10_5E94_u32 unk_140;
fn_10_5E94_u8 pad_144[0x2];
fn_10_5E94_s16 unk_146;
fn_10_5E94_s16 unk_148;
fn_10_5E94_u8 pad_14A[0x2];
} fn_10_5E94_Obj_1_bss_8B3A0; /* fn_10_5E94 */
typedef struct {
fn_10_5E94_u16 unk_0;
fn_10_5E94_u16 unk_2;
fn_10_5E94_u8 pad_4[0x4];
fn_10_5E94_u16 unk_8;
fn_10_5E94_u16 unk_A;
fn_10_5E94_u8 pad_C[0x4];
fn_10_5E94_u16 unk_10;
fn_10_5E94_u16 unk_12;
fn_10_5E94_u8 pad_14[0x3C];
} fn_10_5E94_Obj_1_bss_9F8; /* fn_10_5E94 */
struct fn_10_5E94_lbl_1_bss_8B3A0 {
fn_10_5E94_u8 pad_0[0x98];
fn_10_5E94_u32 unk_98;
}; /* fn_10_6518 */
typedef struct {
    u32 unk_0;
} Obj_1_bss_6EAB4; /* fn_10_6518 */
typedef GameLink fn_10_6518_Desc; /* fn_10_6518 */
typedef struct {
    u8 pad_0[0xE];
    s16 unk_E;
    u8 pad_10[0x10];
} fn_10_6518_Player; /* fn_10_6518 */
typedef struct {
    u8 pad_0[0x8];
    u16 unk_8;
    u8 pad_A[0xA];
} fn_10_6518_Pad; /* fn_10_6518 */
typedef struct {
    u8 pad_0[0x8];
    u32 unk_8;
} fn_10_6518_Bss9C; /* fn_10_7130 */
typedef struct {
    u8 pad[0xe];
    s16 value;
} fn_10_7130_SelEntry; /* fn_10_7130 */
typedef struct {
    s16 state;
    u8 pad[0x92];
    u32 flags_94;
} fn_10_7130_SelGlobals; /* fn_10_73AC */
struct S8B3A0 {
    u8 pad0[0x94];
    u32 unk_94;
    u32 unk_98;
    u8 pad_9C[2];
    u8 unk_9E;
    u8 pad_9F[0xA1 + 2 * (sizeof(void *) - 4)]; /* lbl_1_bss_8B3A0's pointer at 0xA4 widens: unk_140 follows it */
    u32 unk_140;
}; /* fn_10_73AC */
struct fn_10_73AC_S9C8 {
    u8 pad0[0xA];
    s8 fA;
    u8 pad1[0xC - 0xB];
}; /* fn_10_73AC */
struct fn_10_73AC_S9F8 {
    u8 pad0[8];
    u16 f8;
    u8 pad1[0x14 - 0xA];
}; /* fn_10_75D4 */
typedef struct {
    u8 unk_0;
    u8 pad_1[0x3];
    u32 unk_4[1];
} fn_10_75D4_Slot; /* fn_10_75D4 */
typedef struct {
    u32 unk_0;
    u8 pad_4;
    u8 unk_5;
    u8 pad_6[0x819A];
    u8 unk_81A0;
    u8 pad_81A1[0x3];
    fn_10_75D4_Slot unk_81A4[3];
    u8 pad_81BC[0x4];
} fn_10_75D4_Entry; /* fn_10_75D4 */
typedef struct {
    u8 pad_0[0xE];
    s16 unk_E;
    u8 pad_10[0x10];
} fn_10_75D4_Player; /* fn_10_7A10 */
typedef struct {
    u8 pad_0[0xA];
    s8 unk_a;
    u8 pad_b[1];
} fn_10_7A10_Pad; /* fn_10_7A10 */
typedef struct {
    u8 pad_0[0x98];
    u32 unk_98;
} fn_10_7A10_State; /* fn_10_8600 */
typedef struct {
    u8 pad0[0x94];
    u32 flags94;
    u8 pad98[0xc];
    u8 *object;
    u8 padA8[0x98];
    u32 flags140;
} GlobalSel; /* fn_10_8870 */
typedef struct Sig_ADXT_Stop_ADXTHandle Sig_ADXT_Stop_ADXTHandle; /* fn_10_8870 */
typedef struct {
    u8 pad0[0xa4];
    u8 *unk_a4;
} SelCtl; /* fn_10_8B0C */
typedef struct { u8 pad[0x94]; u32 flags; } fn_10_8B0C_SelGlobal; /* fn_10_8BB8 */
struct S14 {
    u32 f;
}; /* fn_10_8BB8 */
struct fn_10_8BB8_lbl_1_bss_8B3A0 {
    u8 pad_0[0x94];
    u32 unk_94;
    u32 unk_98;
    u8 pad_9C[2];
    u8 unk_9E;
    u8 pad_9F[0xA1 + 2 * (sizeof(void *) - 4)];
    u32 unk_140;
}; /* fn_10_8BB8 */
struct fn_10_8BB8_S9F8 {
    u8 pad0[8];
    u16 f8;
    u8 pad1[0xA];
}; /* fn_10_8D90 */
typedef struct {
    u8 pad[0x94];
    u32 flags;
} fn_10_8D90_SelGlobal; /* fn_10_8F0C */
typedef struct { u16 unk_0; } U16Box; /* fn_10_8F0C */
typedef struct {
    u8 pad_0[0x16];
    u8 unk_16;
    u8 unk_17;
    u8 pad_18[8];
    u16 unk_20;
} fn_10_8F0C_SelSub; /* fn_10_8F0C */
typedef struct {
    u8 pad_0[0x94];
    u32 unk_94;
    u32 unk_98;
    u8 pad_9C[2];
    u8 unk_9E;
    u8 pad_9F[5];
    fn_10_8F0C_SelSub *unk_A4;
    u8 pad_A8[0x98];
    u32 unk_140;
} fn_10_8F0C_SelState; /* fn_10_8F0C */
typedef struct {
    u8 pad_0[0xA];
    s8 unk_A;
    u8 pad_B;
} SelSlot; /* fn_10_8F0C */
typedef struct {
    u8 pad_0[8];
    u16 unk_8;
    u8 pad_A[0xA];
} Sel9F8; /* fn_10_924C */
typedef struct {
    s16 f0;
    u16 f2;
    u32 f4;
    u8 f8;
    u8 pad[0x17];
} SelEnt; /* fn_10_948C */
typedef struct {
    u32 flags;
    u8 pad[0x81bc];
} fn_10_948C_SelEntry; /* fn_10_95A0 */
typedef struct {
    u8 pad[0x94];
    u32 flags;
} fn_10_95A0_SelGlobal; /* fn_10_9788 */
struct fn_10_9788_lbl_1_bss_962 {
    s16 unk_0;
}; /* fn_10_9788 */
struct NavigationTable { s16 entry[12][8]; }; /* fn_10_9788 */
struct PadState {
    u16 unk_0, unk_2;
    u8 pad_4[4];
    volatile u16 unk_8; /* input registers are reread at each test */
    u8 pad_A[6];
    volatile u16 unk_10, unk_12; /* input registers are reread at each test */
}; /* fn_10_9788 */
struct ControllerState { u8 pad_0[10]; s8 unk_A; u8 pad_B; }; /* fn_10_A0E8 */
struct SelState98 {
    u8 pad_0[0x98];
    u32 unk_98;
}; /* fn_10_A0E8 */
typedef struct {
    u8 pad_0[0xa];
    s8 unk_a;
    u8 pad_1[1];
} SelSlot9C8; /* fn_10_A0E8 */
typedef struct {
    u8 pad_0[0x10];
    u16 unk_10;
    u16 unk_12;
} SelSlot9F8; /* fn_10_A25C */
typedef struct {
    u8 pad_0[0xA];
    s8 unk_a;
    u8 pad_1[1];
} SelRowA25C; /* fn_10_A25C */
typedef struct {
    u8 pad_0[0x10];
    u16 unk_10;
    u16 unk_12;
} SelInfoA25C; /* fn_10_A25C */
typedef struct {
    u8 pad_0[0x94];
    u32 unk_94;
    u32 unk_98;
} SelGlobA25C; /* fn_10_A25C */
typedef struct {
    s16 unk_0;
    s16 unk_2;
    s16 unk_4;
    s16 unk_6;
} SelObjA25C; /* fn_10_A480 */
typedef signed char fn_10_A480_s8; /* fn_10_A480 */
typedef signed short fn_10_A480_s16; /* fn_10_A480 */
typedef s32 fn_10_A480_s32; /* fn_10_A480 */
typedef unsigned char fn_10_A480_u8; /* fn_10_A480 */
typedef unsigned short fn_10_A480_u16; /* fn_10_A480 */
typedef u32 fn_10_A480_u32; /* fn_10_A480 */
typedef struct {
fn_10_A480_u8 pad_0[0x19];
fn_10_A480_u8 unk_19;
} fn_10_A480_Obj_1_bss_8B3A0_AtA4; /* fn_10_A480 */
typedef struct {
fn_10_A480_s16 unk_0;
fn_10_A480_u8 pad_2[0x2];
fn_10_A480_s16 unk_4;
fn_10_A480_u8 pad_6[0x2];
fn_10_A480_s16 unk_8;
fn_10_A480_u8 pad_A[0x4];
fn_10_A480_s16 unk_E;
fn_10_A480_u8 pad_10[0x4];
fn_10_A480_u8 unk_14;
fn_10_A480_u8 pad_15[0x19];
fn_10_A480_s16 unk_2E;
fn_10_A480_u8 pad_30[0x5C];
fn_10_A480_s16 unk_8C;
fn_10_A480_u8 pad_8E[0x2];
fn_10_A480_s16 unk_90;
fn_10_A480_s16 unk_92;
fn_10_A480_u32 unk_94;
fn_10_A480_u8 pad_98[0x6];
fn_10_A480_u8 unk_9E;
fn_10_A480_u8 unk_9F;
fn_10_A480_u8 pad_A0[0x4];
fn_10_A480_Obj_1_bss_8B3A0_AtA4 *unk_A4;
fn_10_A480_u8 pad_A8[0x8];
fn_10_A480_s16 unk_B0;
fn_10_A480_s16 unk_B2;
fn_10_A480_u8 pad_B4[0xC];
fn_10_A480_s16 unk_C0;
fn_10_A480_s16 unk_C2;
fn_10_A480_u8 pad_C4[0xC];
fn_10_A480_s16 unk_D0;
fn_10_A480_s16 unk_D2;
fn_10_A480_u8 pad_D4[0xC];
fn_10_A480_u32 unk_E0;
fn_10_A480_u32 unk_E4;
fn_10_A480_u32 unk_E8;
fn_10_A480_u32 unk_EC;
fn_10_A480_u32 unk_F0;
fn_10_A480_u32 unk_F4;
fn_10_A480_u32 unk_F8;
fn_10_A480_u32 unk_FC;
fn_10_A480_u32 unk_100;
fn_10_A480_u32 unk_104;
fn_10_A480_u32 unk_108;
fn_10_A480_u32 unk_10C;
fn_10_A480_u32 unk_110;
fn_10_A480_u32 unk_114;
fn_10_A480_u32 unk_118;
fn_10_A480_u32 unk_11C;
fn_10_A480_u32 unk_120;
fn_10_A480_u32 unk_124;
fn_10_A480_u8 unk_128;
fn_10_A480_u8 unk_129;
fn_10_A480_u8 pad_12A[0x2];
fn_10_A480_s16 unk_12C;
fn_10_A480_s16 unk_12E;
fn_10_A480_s16 unk_130;
fn_10_A480_s16 unk_132;
fn_10_A480_s16 unk_134;
fn_10_A480_s16 unk_136;
fn_10_A480_s16 unk_138;
fn_10_A480_s16 unk_13A;
fn_10_A480_s16 unk_13C;
fn_10_A480_u8 pad_13E[0x2];
fn_10_A480_u32 unk_140;
fn_10_A480_u8 pad_144[0x2];
fn_10_A480_s16 unk_146;
fn_10_A480_s16 unk_148;
fn_10_A480_u8 pad_14A[0x2];
} fn_10_A480_Obj_1_bss_8B3A0; /* fn_10_A480 */
typedef struct {
fn_10_A480_u16 unk_0;
fn_10_A480_u16 unk_2;
fn_10_A480_u8 pad_4[0x4];
fn_10_A480_u16 unk_8;
fn_10_A480_u16 unk_A;
fn_10_A480_u8 pad_C[0x4];
fn_10_A480_u16 unk_10;
fn_10_A480_u16 unk_12;
fn_10_A480_u8 pad_14[0x3C];
} fn_10_A480_Obj_1_bss_9F8; /* fn_10_A480 */
struct fn_10_A480_E9C8 { fn_10_A480_u8 pad[10]; fn_10_A480_s8 id; fn_10_A480_u8 pad2; }; /* fn_10_A480 */
struct fn_10_A480_Arg0 {
fn_10_A480_u8 pad_0[4];
fn_10_A480_s16 unk_4;
fn_10_A480_s16 unk_6;
fn_10_A480_u8 pad_8[0x8C];
fn_10_A480_u32 unk_94;
}; /* fn_10_A480 */
struct fn_10_A480_lbl_1_bss_8B3A0 {
fn_10_A480_u8 pad_0[0x98];
fn_10_A480_u32 unk_98;
}; /* fn_10_A480 */
struct fn_10_A480_E9F8 { fn_10_A480_u8 pad[0x10]; fn_10_A480_u16 a; fn_10_A480_u16 b; }; /* fn_10_A634 */
typedef signed char fn_10_A634_s8; /* fn_10_A634 */
typedef signed short fn_10_A634_s16; /* fn_10_A634 */
typedef s32 fn_10_A634_s32; /* fn_10_A634 */
typedef unsigned char fn_10_A634_u8; /* fn_10_A634 */
typedef unsigned short fn_10_A634_u16; /* fn_10_A634 */
typedef u32 fn_10_A634_u32; /* fn_10_A634 */
typedef struct {
fn_10_A634_u8 pad_0[0x19];
fn_10_A634_u8 unk_19;
} fn_10_A634_Obj_1_bss_8B3A0_AtA4; /* fn_10_A634 */
typedef struct {
fn_10_A634_s16 unk_0;
fn_10_A634_u8 pad_2[0x2];
fn_10_A634_s16 unk_4;
fn_10_A634_u8 pad_6[0x2];
fn_10_A634_s16 unk_8;
fn_10_A634_u8 pad_A[0x4];
fn_10_A634_s16 unk_E;
fn_10_A634_u8 pad_10[0x4];
fn_10_A634_u8 unk_14;
fn_10_A634_u8 pad_15[0x19];
fn_10_A634_s16 unk_2E;
fn_10_A634_u8 pad_30[0x5C];
fn_10_A634_s16 unk_8C;
fn_10_A634_u8 pad_8E[0x2];
fn_10_A634_s16 unk_90;
fn_10_A634_s16 unk_92;
fn_10_A634_u32 unk_94;
fn_10_A634_u8 pad_98[0x6];
fn_10_A634_u8 unk_9E;
fn_10_A634_u8 unk_9F;
fn_10_A634_u8 pad_A0[0x4];
fn_10_A634_Obj_1_bss_8B3A0_AtA4 *unk_A4;
fn_10_A634_u8 pad_A8[0x8];
fn_10_A634_s16 unk_B0;
fn_10_A634_s16 unk_B2;
fn_10_A634_u8 pad_B4[0xC];
fn_10_A634_s16 unk_C0;
fn_10_A634_s16 unk_C2;
fn_10_A634_u8 pad_C4[0xC];
fn_10_A634_s16 unk_D0;
fn_10_A634_s16 unk_D2;
fn_10_A634_u8 pad_D4[0xC];
fn_10_A634_u32 unk_E0;
fn_10_A634_u32 unk_E4;
fn_10_A634_u32 unk_E8;
fn_10_A634_u32 unk_EC;
fn_10_A634_u32 unk_F0;
fn_10_A634_u32 unk_F4;
fn_10_A634_u32 unk_F8;
fn_10_A634_u32 unk_FC;
fn_10_A634_u32 unk_100;
fn_10_A634_u32 unk_104;
fn_10_A634_u32 unk_108;
fn_10_A634_u32 unk_10C;
fn_10_A634_u32 unk_110;
fn_10_A634_u32 unk_114;
fn_10_A634_u32 unk_118;
fn_10_A634_u32 unk_11C;
fn_10_A634_u32 unk_120;
fn_10_A634_u32 unk_124;
fn_10_A634_u8 unk_128;
fn_10_A634_u8 unk_129;
fn_10_A634_u8 pad_12A[0x2];
fn_10_A634_s16 unk_12C;
fn_10_A634_s16 unk_12E;
fn_10_A634_s16 unk_130;
fn_10_A634_s16 unk_132;
fn_10_A634_s16 unk_134;
fn_10_A634_s16 unk_136;
fn_10_A634_s16 unk_138;
fn_10_A634_s16 unk_13A;
fn_10_A634_s16 unk_13C;
fn_10_A634_u8 pad_13E[0x2];
fn_10_A634_u32 unk_140;
fn_10_A634_u8 pad_144[0x2];
fn_10_A634_s16 unk_146;
fn_10_A634_s16 unk_148;
fn_10_A634_u8 pad_14A[0x2];
} fn_10_A634_Obj_1_bss_8B3A0; /* fn_10_A634 */
typedef struct {
fn_10_A634_u16 unk_0;
fn_10_A634_u16 unk_2;
fn_10_A634_u8 pad_4[0x4];
fn_10_A634_u16 unk_8;
fn_10_A634_u16 unk_A;
fn_10_A634_u8 pad_C[0x4];
fn_10_A634_u16 unk_10;
fn_10_A634_u16 unk_12;
fn_10_A634_u8 pad_14[0x3C];
} fn_10_A634_Obj_1_bss_9F8; /* fn_10_A634 */
struct fn_10_A634_E9C8 { fn_10_A634_u8 pad[10]; fn_10_A634_s8 id; fn_10_A634_u8 pad2; }; /* fn_10_A634 */
struct fn_10_A634_lbl_1_bss_8B3A0 {
fn_10_A634_u8 pad_0[0x98];
fn_10_A634_u32 unk_98;
}; /* fn_10_A634 */
struct fn_10_A634_E9F8 { fn_10_A634_u8 pad[0x10]; fn_10_A634_u16 a; fn_10_A634_u16 b; }; /* fn_10_AB98 */
typedef signed char fn_10_AB98_s8; /* fn_10_AB98 */
typedef signed short fn_10_AB98_s16; /* fn_10_AB98 */
typedef s32 fn_10_AB98_s32; /* fn_10_AB98 */
typedef unsigned char fn_10_AB98_u8; /* fn_10_AB98 */
typedef u32 fn_10_AB98_u32; /* fn_10_AB98 */
typedef struct {
fn_10_AB98_u8 pad_0[0x19];
fn_10_AB98_u8 unk_19;
} fn_10_AB98_Obj_1_bss_8B3A0_AtA4; /* fn_10_AB98 */
typedef struct {
fn_10_AB98_s16 unk_0;
fn_10_AB98_u8 pad_2[0x2];
fn_10_AB98_s16 unk_4;
fn_10_AB98_u8 pad_6[0x2];
fn_10_AB98_s16 unk_8;
fn_10_AB98_u8 pad_A[0x4];
fn_10_AB98_s16 unk_E;
fn_10_AB98_u8 pad_10[0x4];
fn_10_AB98_u8 unk_14;
fn_10_AB98_u8 pad_15[0x19];
fn_10_AB98_s16 unk_2E;
fn_10_AB98_u8 pad_30[0x5C];
fn_10_AB98_s16 unk_8C;
fn_10_AB98_u8 pad_8E[0x2];
fn_10_AB98_s16 unk_90;
fn_10_AB98_s16 unk_92;
fn_10_AB98_u32 unk_94;
fn_10_AB98_u8 pad_98[0x6];
fn_10_AB98_u8 unk_9E;
fn_10_AB98_u8 unk_9F;
fn_10_AB98_u8 pad_A0[0x4];
fn_10_AB98_Obj_1_bss_8B3A0_AtA4 *unk_A4;
fn_10_AB98_u8 pad_A8[0x8];
fn_10_AB98_s16 unk_B0;
fn_10_AB98_s16 unk_B2;
fn_10_AB98_u8 pad_B4[0xC];
fn_10_AB98_s16 unk_C0;
fn_10_AB98_s16 unk_C2;
fn_10_AB98_u8 pad_C4[0xC];
fn_10_AB98_s16 unk_D0;
fn_10_AB98_s16 unk_D2;
fn_10_AB98_u8 pad_D4[0xC];
fn_10_AB98_u32 unk_E0;
fn_10_AB98_u32 unk_E4;
fn_10_AB98_u32 unk_E8;
fn_10_AB98_u32 unk_EC;
fn_10_AB98_u32 unk_F0;
fn_10_AB98_u32 unk_F4;
fn_10_AB98_u32 unk_F8;
fn_10_AB98_u32 unk_FC;
fn_10_AB98_u32 unk_100;
fn_10_AB98_u32 unk_104;
fn_10_AB98_u32 unk_108;
fn_10_AB98_u32 unk_10C;
fn_10_AB98_u32 unk_110;
fn_10_AB98_u32 unk_114;
fn_10_AB98_u32 unk_118;
fn_10_AB98_u32 unk_11C;
fn_10_AB98_u32 unk_120;
fn_10_AB98_u32 unk_124;
fn_10_AB98_u8 unk_128;
fn_10_AB98_u8 unk_129;
fn_10_AB98_u8 pad_12A[0x2];
fn_10_AB98_s16 unk_12C;
fn_10_AB98_s16 unk_12E;
fn_10_AB98_s16 unk_130;
fn_10_AB98_s16 unk_132;
fn_10_AB98_s16 unk_134;
fn_10_AB98_s16 unk_136;
fn_10_AB98_s16 unk_138;
fn_10_AB98_s16 unk_13A;
fn_10_AB98_s16 unk_13C;
fn_10_AB98_u8 pad_13E[0x2];
fn_10_AB98_u32 unk_140;
fn_10_AB98_u8 pad_144[0x2];
fn_10_AB98_s16 unk_146;
fn_10_AB98_s16 unk_148;
fn_10_AB98_u8 pad_14A[0x2];
} fn_10_AB98_Obj_1_bss_8B3A0; /* fn_10_AB98 */
typedef struct fn_10_AB98_fn_10_AB98_SelCursor {
fn_10_AB98_u8 pad_0[0x8C];
fn_10_AB98_s16 unk_8C;
fn_10_AB98_s16 unk_8E;
fn_10_AB98_s16 unk_90;
fn_10_AB98_u8 pad_92[2];
fn_10_AB98_u32 unk_94;
} fn_10_AB98_fn_10_AB98_SelCursor; /* fn_10_AB98 */
struct fn_10_AB98_SelState {
fn_10_AB98_s16 value;
}; /* fn_10_AE14 */
typedef struct fn_10_AE14_Cursor {
    u8 pad_0[0x8C];
    s16 group;      /* 0x8C: 0 = flat list, else grid row */
    s16 column;     /* 0x8E */
    s16 index;      /* 0x90 */
    u8 pad_92[0x2];
    u32 flags;      /* 0x94 */
} fn_10_AE14_Cursor; /* fn_10_AE14 */
typedef struct fn_10_AE14_Sel {
    s16 mode;
    u8 pad_2[0x96];
    u32 players;    /* 0x98: active player mask, bit n+1 = player n */
    s16 option;     /* 0x9C */
} fn_10_AE14_Sel; /* fn_10_AE14 */
typedef struct fn_10_AE14_Pad {
    u8 pad_0[0x2];
    u16 held;
} fn_10_AE14_Pad; /* fn_10_B2C8 */
typedef GameLinkSlot fn_10_B2C8_Record; /* fn_10_B2C8 */
typedef GameLinkRec fn_10_B2C8_Course; /* fn_10_B2C8 */
typedef struct {
    u8 pad_0[0xE];
    s16 unk_E;
    u8 pad_10[0x4];
    u8 unk_14;
    u8 pad_15[0xB];
} fn_10_B2C8_Player; /* fn_10_B2C8 */
typedef struct {
    union {
        fn_10_B2C8_Player players[4];
        struct {
            s16 unk_0;
            u8 pad_2[0x2];
            s16 unk_4;
        } hdr;
    } u;
    u8 pad_80[0xC];
    s16 unk_8C;
    u8 pad_8E[0x6];
    u32 unk_94;
    u32 unk_98;
    u8 pad_9C[0x8];
    fn_10_B2C8_Course *unk_A4;
    u8 pad_A8[0x81];
    u8 unk_129;
    u8 pad_12A[0x22];
} fn_10_B2C8_Obj_1_bss_8B3A0; /* fn_10_B2C8 */
typedef struct {
    u8 pad_0[0x8];
    u16 unk_8;
    u8 pad_A[0x6];
    u16 unk_10;
    u16 unk_12;
} fn_10_B2C8_Pad; /* fn_10_B2C8 */
typedef struct {
    s16 key;
    u16 pad;
    u32 mask;
} fn_10_B2C8_Cell; /* fn_10_B2C8 */
typedef struct {
    u32 unk_0;
    u8 pad_4;
    u8 unk_5;
    u8 pad_6[0x819A];
    u8 unk_81A0;
    u8 pad_81A1[0x1F];
} fn_10_B2C8_Custom; /* fn_10_B2C8 */
typedef struct {
    u8 pad_0[0x12];
    s8 unk_12;
    u8 pad_13;
} fn_10_B2C8_Slot; /* fn_10_BEF8 */
typedef struct {
    s16 unk0;
    u8 pad2[2];
    s16 field4;
    s16 field6;
    s16 field8;
    u8 padA[0x8A];
    u32 flags;
} fn_10_BEF8_SelState; /* fn_10_BEF8 */
typedef struct {
    u8 pad0[0x94];
    u32 flags;
} fn_10_BEF8_SelGlobal; /* fn_10_C084 */
typedef struct fn_10_C084_SelState {
    short value;
    unsigned char pad_02[2];
    short minimum;
    short maximum;
    short extra;
    unsigned char pad_0A[0x8A];
    unsigned int flags;
} fn_10_C084_SelState; /* fn_10_C084 */
typedef struct fn_10_C084_SelGlobal {
    unsigned char pad_0094[0x94];
    unsigned int flags;
} fn_10_C084_SelGlobal; /* fn_10_C210 */
typedef struct fn_10_C210_SelOwner {
    unsigned char pad_00A4[0xA4];
    void *entries;
} fn_10_C210_SelOwner; /* fn_10_C210 */
typedef struct fn_10_C210_SelEntry {
    unsigned char pad_0014[0x14];
    short value;
    unsigned char pad_0016[0x0E];
    GameLinkSlot slots[4];
} fn_10_C210_SelEntry; /* fn_10_C258 */
typedef struct fn_10_C258_SelContext {
    u8 pad[0xa4];
    u8 *entries;
} fn_10_C258_SelContext; /* fn_10_C274 */
typedef struct {
    u8 _pad_00[0xa4];
    u8 *entries;
} fn_10_C274_SelObject; /* fn_10_C298 */
typedef struct fn_10_C298_SelObject {
    u8 _pad_a4[0xa4];
    u8 *entries;
} fn_10_C298_SelObject; /* fn_10_C49C */
typedef struct {
    u8 unk_0;  
    u8 pad_1[0xF];
} Obj_10_bss_49390; /* fn_10_C8E4 */
typedef struct {
    u32 unk_0;  
    u8 pad_4[0xC];
} Obj_10_bss_55670;
typedef struct SelScene {
    char name[32];
    void (*init)(void);
    void (*main)(void);
    void (*disp)(void);
} SelScene;
extern SelScene lbl_10_data_908[]; /* ---- one declaration per symbol */
void fn_10_12D8(void);
void fn_10_1544(void);
void fn_10_1F28(void);
void fn_10_1F9C(void);
void fn_10_21EC(void);
void fn_10_3268(void);
void fn_10_3350(void);
void fn_10_3954(void);
void fn_10_3A98(void);
void fn_10_3B44(void);
void fn_10_3C14(void);
s16 fn_10_3D64(void);
void fn_10_3DE0(u8 index, fn_10_3DE0_SelEntry *entries, s16 slot);
void fn_10_3F54(void);
void fn_10_436C(void);
void fn_10_4568(void);
void fn_10_4600(void);
void fn_10_472C(void);
void fn_10_4790(void);
void fn_10_4838(void);
void fn_10_4A84(void);
u32 fn_10_4AE0(u32 arg0, u32 initial_count);
void fn_10_4D78(void);
void fn_10_5148(void);
void fn_10_51BC(void);
void fn_10_51CC(void);
void fn_10_5230(void);
void fn_10_5780(struct Fn105780 *obj);
s16 fn_10_578C(void *arg0);
fn_10_5E94_s16 fn_10_5E94(void *arg0);
void fn_10_6518(void);
void fn_10_7130(void);
void fn_10_7320(void);
void fn_10_73AC(void);
void fn_10_757C(void);
void fn_10_75D4(void);
void fn_10_7A10(void);
void fn_10_7E84(void);
void fn_10_7FC0(void);
void fn_10_804C(void);
void fn_10_82BC(void);
void fn_10_8314(void);
void fn_10_83C0(void);
void fn_10_84DC(void);
void fn_10_8538(void);
void fn_10_8600(void);
u8 fn_10_8780(void);
void fn_10_8800(void);
void fn_10_8870(void);
void fn_10_8930(void);
void fn_10_8AAC(void);
void fn_10_8B0C(void);
void fn_10_8BB8(void);
void fn_10_8D90(void);
void fn_10_8DFC(void);
void fn_10_8F0C(void);
void fn_10_9154(void);
int fn_10_91E8(void);
void fn_10_924C(u8 *arg0);
void fn_10_948C(void *context, void *arg);
void fn_10_95A0(Car *data);
void fn_10_96F8(void *first, void *second);
void fn_10_9788(void *argInput);
s16 fn_10_A0E8(SelState *state);
void fn_10_A25C(SelObjA25C *obj);
void fn_10_A480(struct fn_10_A480_Arg0 *arg0);
void fn_10_A634(void *arg0);
int fn_10_A7DC(s16 mode);
void fn_10_A90C(SelState *state);
void fn_10_AB98(fn_10_AB98_fn_10_AB98_SelCursor *cursor);
void fn_10_AE14(fn_10_AE14_Cursor *cursor);
s16 fn_10_B2C8(fn_10_B2C8_Obj_1_bss_8B3A0 *arg0);
void fn_10_BD64(SelState *self);
void fn_10_BEF0(SelState *state);
void fn_10_BEF4(SelState *state);
void fn_10_BEF8(fn_10_BEF8_SelState *state);
void fn_10_C084(fn_10_C084_SelState *state);
void fn_10_C210(fn_10_C210_SelOwner *, s16);
s16 fn_10_C258(fn_10_C258_SelContext *self, s32 index);
void fn_10_C274(fn_10_C274_SelObject *object, int index);
void fn_10_C298(fn_10_C298_SelObject *self, int index);
void fn_10_C2BC(void);
void fn_10_C328(void);
void fn_10_C49C(void);
void fn_10_C594(void);
void fn_10_C5E0(void **handle);
void fn_10_C654(u32 *value);
u32 fn_10_C684(void);
u8 fn_10_C694(void);
void fn_10_C6A4(void);
void fn_10_C8A8(void);
void fn_10_C8E4(void);
// fn_10_C954: empty in retail (single blr). void fn_10_C954(void);
void fn_10_C958(void);
void fn_10_C9B0(void);
// fn_10_C9F4: empty in retail (single blr). void fn_10_C9F4(void);
void fn_10_C9F8(void);
void fn_10_CA58(void);
// fn_10_CA90: empty in retail (single blr). void fn_10_CA90(void);
void fn_10_CA94(void);
void fn_10_CB20(void);
void fn_10_CD90(void);
void fn_10_CDE8(void);
void fn_10_CE5C(void);
void fn_10_CE6C(void);
void fn_10_CEC4(u32 flags);
void fn_10_CF30(u32 shift);
void fn_10_CFAC(u32 arg0, u32 arg1, u32 arg2, u32 arg3);
extern SelD5B8 lbl_1_rodata_D5B8[];
extern SelD5DC lbl_1_rodata_D5DC[];
extern u32 lbl_1_rodata_D870[];
extern SelD888 lbl_1_rodata_D888[];
extern u16 lbl_1_rodata_D8B8[];
extern u8 fn_1_128DD8(u8);
extern void fn_1_3EF8C(u8);
extern void fn_1_3FCB0(s32);
extern void fn_1_3FCD4(u32);
extern void fn_1_52E0(u8);
extern void fn_1_5328(u8);
extern u8 * fn_1_36AD0(void);
extern void fn_80008BA8(void *, void *, u32);
extern void fn_1_3EC88(u32, TitleSlotInfo *);
extern void fn_1_3F4B8(s32, s32, s32, s32, s32, u8);
extern void fn_1_3F800(u32);
extern void fn_1_3F810(u8, u32);
extern void fn_1_3F834(u8);
extern void fn_1_3F844(u16);
#ifdef __MWERKS__
extern s16 lbl_1_bss_964;
#endif
extern void fn_1_4A00(s32, u8, void *);
extern void *fn_8004CD70(s32, void *, s32);
extern void fn_1_A176C(void *, u32);
extern void fn_1_12F1E8(s32);
extern void fn_10_E294(void);
extern s32 lbl_10_bss_51740;
extern u32 lbl_10_bss_51744;
extern SelRow lbl_1_bss_9C8[4];
extern SelInput lbl_1_bss_9F8[4];
extern void fn_1_12F150(s16, u32, u32);
extern u32 fn_1_426C(u32);
extern u8 lbl_1_bss_8CA24;
extern u8 lbl_1_bss_8B5F0;
extern u8 lbl_1_bss_8B5F1;
extern u32 fn_10_F57C(void);
extern u32 fn_1_EB29C(void);
extern int fn_1_F89E4(u8);
extern u16 lbl_10_bss_5174E;
extern u8 lbl_10_bss_51750;
extern u16 lbl_10_bss_51752;
extern u8 fn_1_D6690(void);
extern u8 fn_1_D6698(void);
extern s32 fn_1_12F228(void);
extern u32 fn_1_EB4BC(void);
extern u8 fn_1_B7C00(void);
extern void fn_1_12EF80(u32, void *, void *);
extern void fn_1_7B218(s32);
extern void fn_1_7B2E8(u32);
extern void fn_1_A51C8(s16);
extern void fn_1_EB330(void);
extern void fn_1_EC910(void);
extern void fn_1_7B4C0(void);
extern u8 lbl_10_bss_51754;
extern s32 lbl_10_bss_51758[4];
extern Pair lbl_10_bss_51768[4];
#if FZGX_RETAIL_LAYOUT
extern u8 lbl_10_bss_51788[0x64];
extern u8 lbl_10_bss_517EC[0x190];
extern u8 lbl_10_bss_5197C[0x190];
#else
/* Panel records are 0x68 bytes where pointers are 8 bytes wide (fn_1_8D3F8 reads the buffer pointer). */
extern CarPanel lbl_10_bss_51788[1];
extern CarPanel lbl_10_bss_517EC[4];
extern CarPanel lbl_10_bss_5197C[4];
#endif
#ifdef __MWERKS__
extern s16 lbl_1_bss_966;
#endif
extern void fn_1_12C0EC(void *);
extern void fn_1_151EF8(s16 *, s16, void *, s16, s16);
extern void fn_1_12F10C(void *);
extern u16 fn_1_A5D88(void);
extern void fn_1_12BF7C(void *, s16, u32, u32);
extern void fn_10_FF08(void);
extern int fn_1_B7F58(s64 *);
extern void fn_1_13F81C(void);
extern void fn_1_13F948(void);
extern void fn_1_FE004(void);
extern void fn_10_2324C(void);
extern u8 fn_1_128B00(s16);
extern s16 fn_1_14F270(u8, s16, u32);
extern u32 fn_1_151BE8(u8, s32);
extern int lbl_1_bss_7180C;
extern int fn_1_B7E98(int);
extern void fn_1_13F848(u8);
extern void fn_1_13F974(u8);
extern SelResult *fn_1_13F8B0(u8);
extern Car *fn_1_13F9DC(u8);
extern void *fn_1_7F254(fn_10_3DE0_SelEntry *, s16);
extern int fn_1_FD324(void *arg0);
extern void fn_1_FDC00(void *arg0, void *arg1, f32 arg2);
extern void fn_1_FD27C(void *arg0, void *arg1);
extern u32 fn_1_FD844(fn_10_3DE0_SelEntry *, void *);
extern u32 lbl_1_bss_6EAB4;
extern void fn_10_2323C(void);
extern void fn_1_1280(u32);
extern void fn_1_FDFF4(void);
extern void fn_1_4BB0(void);
extern void fn_1_12C000(void *, s32);
extern void fn_1_12AF7C(void);
extern void fn_1_13F8C4(void);
extern void fn_1_13F9F0(void);
extern void fn_10_21E30(void);
extern void fn_1_34E08(void);
extern u32 lbl_801A66C0;
extern s32 fn_1_467F4(void);
extern void fn_10_2228C(void);
extern void fn_10_25E1C(void);
extern u32 fn_1_15BB34(void *);
extern struct fn_10_4838_lbl_10_bss_55CE0 lbl_10_bss_55CE0;
extern u32 fn_1_15BBC4(void);
extern u8 fn_10_26000(void);
extern void fn_1_14BD44(void *, s16);
extern void fn_10_260D4(void);
extern s32 lbl_1_bss_980[4];
extern int fn_1_152840(s16, fn_10_4AE0_Sig_fn_1_152840_Entry *, s16, s16);
extern void fn_10_13D64(void);
extern u8 *lbl_1_bss_718C0;
extern u32 lbl_801A63C0;
extern int fn_1_8623C(void);
extern void fn_1_12B4EC(s16, s16);
extern void fn_1_12B120(u8 *, void *, void *, s32 *, void *, s32 *);
extern void fn_1_7B084(int, int);
extern void fn_1_9A958(int, int);
extern void fn_1_46EA8(u32);
extern void fn_1_4100C(void);
extern void fn_1_8001C(void);
extern s32 lbl_10_bss_51B0C;
extern s32 lbl_10_bss_51B10;
extern fn_10_5230_Desc lbl_10_bss_51B14;
extern u32 lbl_801A66A8;
extern int fn_1_13FB24(u32);
extern u32 fn_1_F9FEC(void);
extern void fn_1_12F128(s16);
extern fn_10_5E94_u32 fn_1_13FA88(fn_10_5E94_s16);
extern u8 fn_1_D6740(u8);
extern u8 fn_1_D66B0(void);
extern void fn_1_D66F8(u8, s8 *, s8 *);
extern u8 fn_1_D66B8(u8);
extern void fn_1_12B5B4(s16, s16);
extern s32 fn_1_12B3BC(void *, void *, void *, s32 *, void *, s32 *, s32);
extern void fn_1_7B184(s32);
extern void fn_1_9AA2C(s32);
extern void fn_1_12E0B8(s16, s16, void *, void *, s32, const char * *, u32);
extern void fn_800713E0(void *, void *);
extern void fn_1_8019C(void *);
extern void fn_1_12B3F8(void *, void *, void *, s32 *, void *, s32 *);
extern void fn_1_12C6BC(void *);
extern void fn_10_1B658(void);
extern int __rlwnm(int, int, int, int);
extern uptr lbl_1_bss_6D82C;
extern void fn_1_12AB38(void *);
extern void *fn_1_D3884(void *);
extern s16 fn_1_12C930(s16);
extern void fn_1_8F198(void *, s32, u32, u32);
extern s16 fn_1_12CCB0(s16, s16);
extern s32 fn_1_12CB04(s16);
extern void fn_10_1AD5C(void);
#if FZGX_RETAIL_LAYOUT
extern u8 lbl_10_bss_51B7C[0x1380];
#else
extern u8 lbl_10_bss_51B7C[4 * FZGX_ROB_SIZE];
#endif
extern void fn_1_8F62C(void *);
extern u32 fn_1_12F258(void);
extern void fn_1_8F494(void *);
extern void fn_80071718(void *);
extern void fn_10_1B65C(void);
extern void fn_10_1B664(void);
extern void fn_10_25610(uptr, uptr, u8);
extern void fn_10_25CB0(void);
extern s32 fn_10_25888(void);
extern void fn_10_25BC8(void);
extern void fn_10_1B684(void);
extern u8 fn_1_D6688(void);
#if FZGX_RETAIL_LAYOUT
extern u8 lbl_10_bss_52EFC[0x2700];
#else
extern u8 lbl_10_bss_52EFC[8 * FZGX_ROB_SIZE];
#endif
extern s32 lbl_10_bss_555FC;
extern u8 fn_1_D66A8(void);
extern void fn_10_1B6A8(void);
extern u32 fn_10_1B2F4(void);
extern void fn_10_1E41C(void);
extern void fn_1_B7F24(void);
extern u8 lbl_10_bss_55600;
extern void * fn_1_7F518(s16, void *, s32);
extern int sprintf(char *, const char *, ...);
extern u32 fn_1_12A32C(void *);
extern void fn_1_12A2B8(u32);
extern void fn_1_80270(void *, void *);
extern void fn_1_80058(s8, u8 *);
extern void fn_1_80C18(u8 *, u8 *, s8);
extern void fn_1_14DB48(fn_10_948C_SelEntry *, void *, u32);
extern void fn_1_12A2D0(s32);
extern void fn_1_12C5E4(void *);
extern void fn_1_12A734(s32);
extern void fn_1_14DBCC(void *);
extern u32 fn_1_A2A70(u32, u32);
extern int fn_1_D6680(void);
extern void fn_1_D66F4(void);
extern u8 lbl_10_bss_55601;
extern int fn_1_FA070(void);
extern int fn_1_FA0BC(int);
extern void fn_1_12F358(s16);
extern fn_10_AE14_Pad lbl_1_bss_D58;
extern const char *lbl_1_data_407BC[];
extern s16 fn_1_152FAC(s16, s16, s16, s16, fn_10_B2C8_Cell *, s16, s16);
extern s16 fn_1_152A28(s16, s16, s16, fn_10_B2C8_Cell *, s16, s16);
extern void fn_1_12ECA8(s16, s16, void *, void *, void *);
extern void fn_1_A50C8(s32);
extern void * fn_1_12D254(s16, u32);
extern void fn_80006E10(const char *);
extern void fn_1_7F58C(s16, char *, u8, s32);
extern void fn_1_36A94(u8, fn_10_B2C8_Custom *);
extern u32 lbl_10_bss_55604;
extern s16 lbl_10_bss_55608;
extern void fn_1_130EE8(uptr, uptr);
extern s32 fn_1_1310E0(void);
extern void fn_1_131084(void *, u32);
extern fn_10_B2C8_Slot lbl_10_bss_5560C[4];
extern int fn_1_1317B4(void);
extern int fn_1_B7C5C(void);
extern void fn_1_131004(void);
extern void fn_1_451E4(void);
extern void fn_1_3308(void);
extern void fn_1_D3214(void);
extern void VIWaitForRetrace(void);
extern s32 fn_1_13018(void);
extern void fn_8006FDEC(void);
extern u32 fn_1_46C60(void);
extern uptr lbl_10_bss_5565C;
extern s32 lbl_10_bss_55660;
extern u32 lbl_1_bss_718E0;
extern s32 fn_1_B7C6C(u32);
extern u32 fn_1_B7CD4(void);
extern void fn_1_AA6D8(int, int, void *);
extern void fn_1_F79C8(void);
extern u32 lbl_10_bss_55668;
extern void fn_10_1B660(void);
extern void fn_10_13E18(void);
extern void (*lbl_1_bss_71688)(void);
extern void (*lbl_1_bss_7168C)(void);
extern u8 lbl_10_bss_5566C;
extern Obj_10_bss_55670 lbl_10_bss_55670;

s16 fn_10_0(s16 *first, s16 *second, s16 third, u32 fourth);
inline void sel_reset_players(void);
void _prolog(void);
void fn_10_834(void);
void fn_10_AB8(void);
void _epilog(void);
extern const f32 lbl_10_rodata_4[8];
#pragma section code_type ".fzgxpool"
void fzgx_rodata_28(u32 i);
#pragma section code_type ".text"
#define PLAYER(i) ((fn_10_D2C_SelPlayer *)&lbl_1_bss_8B3A0)[i]
#define PLAYER_DATA_SIZE 0x81C0
void fn_10_12D8(void);
#define SCAN_PLAYERS(i, sound)                                                         \
    for (i = 0; i < 4; i++) {                                                       \
        if (lbl_1_bss_9C8[i].unk_a == -1) {                                         \
            continue;                                                               \
        }                                                                           \
        if (__rlwnm(lbl_1_bss_8B3A0.unk_98, (i + 1) & 31, 31, 31) == 0) {           \
            continue;                                                               \
        }                                                                           \
        if ((lbl_1_bss_9F8[i].unk_8 >> 9) & 1) {                                     \
            delta--;                                                                \
        }                                                                           \
        if ((lbl_1_bss_9F8[i].unk_8 >> 8) & 1) {                                     \
            delta++;                                                                \
        }                                                                           \
        if ((lbl_1_bss_9F8[i].unk_8 >> 8) & 1) {                                     \
            fn_1_12F150(i, sound, 1);                                               \
        } else if ((lbl_1_bss_9F8[i].unk_8 >> 9) & 1) {                              \
            fn_1_12F150(i, sound, 0);                                               \
        }                                                                           \
    }
inline void confirm(void);
#define MAY_CANCEL() (!(menu->unk_94 & 0x40000000) || (menu->unk_94 & 0x4000))
#define MAY_CANCEL_G() (!(lbl_1_bss_8B3A0.unk_94 & 0x40000000) || (lbl_1_bss_8B3A0.unk_94 & 0x4000))
inline s32 is_busy(void);
void fn_10_1544(void);
void fn_10_1F28(void);
extern s32 lbl_10_bss_51748;
extern s16 lbl_10_bss_5174C;
#ifndef SOFDEC_ADXT_H
#define SOFDEC_ADXT_H
#ifndef LAYOUT_CHECK_H
#endif
#endif
void fn_10_1F9C(void);
void fn_10_21EC(void);
void fn_10_3268(void);
void fn_10_3350(void);
#define SEL ((SelBig *)(*(u32 (*)[74736])&lbl_10_bss_3C0))
void fn_10_3954(void);
void fn_10_3A98(void);
void fn_10_3B44(void);
void fn_10_3C14(void);
s16 fn_10_3D64(void);
void fn_10_3DE0(u8 index, fn_10_3DE0_SelEntry *entries, s16 slot);
void fn_10_3F54(void);
void fn_10_436C(void);
void fn_10_4568(void);
void fn_10_4600(void);
void fn_10_472C(void);
void fn_10_4790(void);
void fn_10_4838(void);
void fn_10_4A84(void);
u32 fn_10_4AE0(u32 arg0, u32 initial_count);
#if FZGX_RETAIL_LAYOUT
#define SEL_PAST_A4(off) (off)
#else
#define SEL_PAST_A4(off) ((off) + (int)(__builtin_offsetof(SelState, unk_E0) - 0xE0))
#endif
void fn_10_4D78(void);
void fn_10_5148(void);
void fn_10_51BC(void);
void fn_10_51CC(void);
inline s32 fn_10_5230_rand(void);
void fn_10_5230(void);
void fn_10_5780(struct Fn105780 *obj);
#include "game/pad.h"
#ifndef SOFDEC_ADXT_H
#define SOFDEC_ADXT_H
#ifndef LAYOUT_CHECK_H
#endif
#endif
s16 fn_10_578C(void *arg0);
fn_10_5E94_s16 fn_10_5E94(void *arg0);
inline s32 fn_10_6518_busy(void);
inline s32 fn_10_6518_limit(void);
#define CLAMP(x, lo, hi) ((x) < (lo) ? (lo) : ((x) > (hi) ? (hi) : (x)))
void fn_10_6518(void);
void fn_10_7130(void);
void fn_10_7320(void);
void fn_10_73AC(void);
void fn_10_757C(void);
inline s32 fn_10_75D4_rand(void);
inline void fn_10_75D4_slots(void);
inline void fn_10_75D4_fill(s16 row, s16 first);
void fn_10_75D4(void);
#include "game/pad.h"
inline u16 fn_10_7A10_input(s16 port);
inline s32 fn_10_7A10_busy(void);
void fn_10_7A10(void);
void fn_10_7E84(void);
void fn_10_7FC0(void);
void fn_10_804C(void);
void fn_10_82BC(void);
void fn_10_8314(void);
void fn_10_83C0(void);
void fn_10_84DC(void);
void fn_10_8538(void);
void fn_10_8600(void);

void fn_10_8800(void);
void fn_10_8870(void);

void fn_10_8AAC(void);
void fn_10_8B0C(void);
void fn_10_8BB8(void);
void fn_10_8D90(void);
extern s32 lbl_10_data_7B0;
void fn_10_8DFC(void);
void fn_10_8F0C(void);
void fn_10_9154(void);
int fn_10_91E8(void);
void fn_10_924C(u8 *arg0);
void fn_10_948C(void *context, void *arg);
void fn_10_95A0(Car *data);
void fn_10_96F8(void *first, void *second);
inline s16 countControllers(void);
void fn_10_9788(void *argInput);
s16 fn_10_A0E8(SelState *state);
void fn_10_A25C(SelObjA25C *obj);
void fn_10_A480(struct fn_10_A480_Arg0 *arg0);
void fn_10_A634(void *arg0);
inline int fn_10_A7DC(s16 mode);
#include "game/pad.h"
void fn_10_A90C(SelState *state);
inline fn_10_AB98_s16 sel_sign(fn_10_AB98_s16 x);
inline void sel_move_cursor(fn_10_AB98_fn_10_AB98_SelCursor *cursor, fn_10_AB98_s32 step);
void fn_10_AB98(fn_10_AB98_fn_10_AB98_SelCursor *cursor);
#include "game/pad.h"
#define PADW(p, o) (*(u16 *)((p) + (o)))
#define WRAP(v, max) ((v) > (max) ? 0 : (v) < 0 ? (max) : (v))
inline s16 fn_10_AE14_option_input(u8 *ctrls, u8 *pads);
inline void fn_10_AE14_tail(fn_10_AE14_Cursor *cursor, s32 dir, s16 old);
void fn_10_AE14(fn_10_AE14_Cursor *cursor);
inline void fn_10_B2C8_start(void);
inline s16 fn_10_B2C8_saved(s16 who);
inline void fn_10_B2C8_restore(s16 player);
s16 fn_10_B2C8(fn_10_B2C8_Obj_1_bss_8B3A0 *arg0);
#define SEL_MAX(x, y) ((x) > (y) ? (x) : (y))
void fn_10_BD64(SelState *self);
void fn_10_BEF0(SelState *state);
void fn_10_BEF4(SelState *state);
#define SEL_MAX(x, y) ((x) > (y) ? (x) : (y))
void fn_10_BEF8(fn_10_BEF8_SelState *state);
#define SEL_MAX(x, y) ((x) > (y) ? (x) : (y))
void fn_10_C084(fn_10_C084_SelState *state);
void fn_10_C210(fn_10_C210_SelOwner *owner, s16 index);
s16 fn_10_C258(fn_10_C258_SelContext *self, s32 index);
void fn_10_C274(fn_10_C274_SelObject *object, int index);
void fn_10_C298(fn_10_C298_SelObject *self, int index);
void fn_10_C2BC(void);
void fn_10_C328(void);
void fn_10_C49C(void);
void fn_10_C594(void);
void fn_10_C5E0(void **handle);
void fn_10_C654(u32 *value);
extern u32 lbl_10_bss_55664;
u32 fn_10_C684(void);
u8 fn_10_C694(void);
void fn_10_C6A4(void);
void fn_10_C8A8(void);
void fn_10_C8E4(void);
void fn_10_C954(void);
void fn_10_C958(void);
void fn_10_C9B0(void);
void fn_10_C9F4(void);
void fn_10_C9F8(void);
void fn_10_CA58(void);
void fn_10_CA90(void);
void fn_10_CA94(void);
void fn_10_CB20(void);
void fn_10_CD90(void);
void fn_10_CDE8(void);
void fn_10_CE5C(void);
void fn_10_CE6C(void);
void fn_10_CEC4(u32 flags);
void fn_10_CF30(u32 shift);
void fn_10_CF50(void);
void fn_10_CFAC(u32 arg0, u32 arg1, u32 arg2, u32 arg3);
void fn_10_CFDC(void);
extern void fn_1_12B4(void);
extern void fn_1_12FC(void);
extern void fn_1_1300(void);
extern SelScene lbl_10_data_908[];
#undef PLAYER
#undef PLAYER_DATA_SIZE
#undef SCAN_PLAYERS
#undef MAY_CANCEL
#undef MAY_CANCEL_G
#undef SEL
#undef CLAMP
#undef PADW
#undef WRAP
#undef SEL_MAX

/* fzgx:begin fn_10_834 */
void fn_10_834(void) {
    SelState *state;
    u8 *entry;
    s16 i;

    fn_10_CFDC();
    lbl_1_bss_8CA28 = 0;
    if (lbl_1_bss_8B3A0.unk_124 != 0xFFFFFFFF && lbl_1_bss_8B3A0.unk_128 == 0) {
        lbl_1_bss_8B3A0.unk_124 -= 1;
    }

    state = &lbl_1_bss_8B3A0;
    if (((state->unk_94 >> 11) & 1) == 0 && lbl_1_bss_8B3A0.unk_124 <= 300) {
        if (lbl_1_bss_8B3A0.unk_124 % 60 == 0 && lbl_1_bss_8B3A0.unk_124 != 0 && fn_1_4C10() == 0) {
            fn_1_A2D84(0xA9010C00);
        }
    }
    if (lbl_10_bss_14 == -1) {
        fn_1_4C10();
    }

    {
        int active;
        if ((lbl_1_bss_8B3A0.unk_140 & 0x80000000) != 0 &&
            (lbl_1_bss_8B3A0.unk_140 & 0x40000000) == 0 &&
            (state->unk_94 & 0x8) == 0) {
            active = 1;
        } else {
            if (fn_1_4C10()) active = 1;
            else active = 0;
        }
        if (active == 0) {
            entry = (u8 *)lbl_1_bss_8B3A0.unk_A4 + (s16)(lbl_1_bss_962 - 14) * GAME_LINK_REC_SIZE;
            for (i = 0; i < 4; i++) {
                fn_1_12C060(entry + GAME_LINK_SLOT_OFF);
                entry += GAME_LINK_SLOT_SIZE;
            }
            if (lbl_1_bss_962 != 20) {
                if (fn_1_4C10() == 0) {
                    if ((state->unk_94 & 0x8000000) != 0) {
                        if ((state->unk_94 & 0x200000) != 0) {
                            lbl_1_bss_9C.value_2 = lbl_1_bss_8B3A0.unk_9E;
                            lbl_1_bss_9C.value_4 = 6;
                            lbl_1_bss_9C.value_8 = 134;
                            lbl_1_bss_968 = 9;
                        } else if ((state->unk_94 & 0x100000) != 0) {
                            lbl_1_bss_968 = 3;
                        } else if ((state->unk_94 & 0x80000) != 0) {
                            lbl_1_bss_968 = 5;
                        } else if ((state->unk_94 & 0x80) != 0) {
                            lbl_1_bss_968 = 12;
                        } else if ((state->unk_94 & 0x40) != 0) {
                            lbl_1_bss_968 = 15;
                        } else {
                            lbl_1_bss_968 = 2;
                        }
                    } else if ((state->unk_94 & 0x4000000) != 0) {
                        lbl_1_bss_968 = 10;
                    } else if ((state->unk_94 & 0x1000000) != 0) {
                        lbl_1_bss_968 = 9;
                    }
                }
                fn_1_A266C();
            }
        }
    }
}
/* fzgx:end fn_10_834 */

/* fzgx:begin fn_10_AB8 */
void fn_10_AB8(void) {
    fn_1_435C(lbl_10_bss_49384);
    fn_1_407C();
    fn_1_3CC4();
    fn_1_435C(lbl_10_bss_49388);
    fn_1_407C();
}
/* fzgx:end fn_10_AB8 */

/* fzgx:begin fn_10_1F28 */
void fn_10_1F28(void) {
    SelState *state;

    if (lbl_10_bss_51740 != -1) {
        fn_1_435C(lbl_10_bss_49388);
        fn_1_426C(lbl_10_bss_51740);
        lbl_10_bss_51740 = -1;
    }
    state = &lbl_1_bss_8B3A0;
    fn_10_BD64(state);
    fn_10_C594();
    state->unk_2 = state->unk_0;
}
/* fzgx:end fn_10_1F28 */

/* fzgx:begin fn_10_3268 */
void fn_10_3268(void) {
    if (lbl_10_bss_51748 == 1) {
        lbl_10_bss_51748 = 0;
        lbl_1_bss_8B3A0.unk_0 = -1;
    }
    if (lbl_1_bss_8B3A0.unk_0 != 1) {
        fn_1_1596DC(3);
    }
    fn_10_C594();
    fn_1_EC910();
    if (lbl_10_bss_51740 != -1) {
        fn_1_435C(lbl_10_bss_49388);
        fn_1_426C(lbl_10_bss_51740);
        lbl_10_bss_51740 = -1;
    }
    {
        SelState *state = &lbl_1_bss_8B3A0;
        if (!(state->unk_94 & 0x80000000)) {
            fn_1_7B4C0();
        }
        fn_10_BEF0(&lbl_1_bss_8B3A0);
        if (state->unk_94 & 0x40000000) {
            lbl_1_bss_8B3A0.players[0].car = 6;
        }
    }
}
/* fzgx:end fn_10_3268 */

/* fzgx:begin fn_10_3954 */
#define SEL ((SelBig *)(*(u32 (*)[74736])&lbl_10_bss_3C0))
void fn_10_3954(void) {
    s16 i;
    s16 j;

    if ((*(u32 *)(0x94 + (*(u8 (*)[])&lbl_1_bss_8B3A0.unk_0)) & ((u32)1 << 30)) == 0) {
        SEL->flags &= ~((u32)3 << 30);
        return;
    }

    if ((SEL->flags & ((u32)1 << 31)) != 0 &&
        (SEL->flags & ((u32)1 << 30)) != 0) {
        return;
    }

    SEL->flags |= ((u32)3 << 30);
    SEL->b5 = 0x31;

    for (i = 0; i < 3; i++) {
        SEL->e[i].a = fn_1_14F270(fn_1_128B00(i), i, (u32)1 << 31);
    }

    SEL->x = fn_1_128B00(i);

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 1; j++) {
            SEL->e[i].arr[j] = fn_1_151BE8(SEL->e[i].a, j);
        }
    }
}
/* fzgx:end fn_10_3954 */

/* fzgx:begin fn_10_3D64 */
s16 fn_10_3D64(void) {
    s16 result = 0;

    if (lbl_1_bss_7180C == 1 && fn_1_B7E98(0) == 1) {
        result |= 1;
    }
    if (lbl_1_bss_7180C == 1 && fn_1_B7E98(1) == 1) {
        result |= 2;
    }
    return result;
}
/* fzgx:end fn_10_3D64 */

/* fzgx:begin fn_10_3DE0 */
void fn_10_3DE0(u8 index, fn_10_3DE0_SelEntry *entries, s16 slot) {
    u32 i = index & 0xff;
    fn_10_3DE0_SelEntry *entry = (fn_10_3DE0_SelEntry *)((u8 *)entries + i * 0x81c0);
    Car *object;
    SelResult *result;
    u8 old_value;
    u8 value;

    if ((entry->flags & ((u32)1 << 31)) != 0 && entry->type7 <= 4 &&
        entry->type7 != 0) {
        fn_1_13F848(index);
        fn_1_13F974(index);
        result = fn_1_13F8B0(index);
        object = fn_1_13F9DC(index);
        old_value = entry->value5;
        value = entry->source_index;

        if (entry->flags & 0x40000000) {
            object->unk_390 |= 0x04000000;
            object->unk_3A0 = (CarPart *)&(*(u8 (*)[9 * sizeof(StaticDispSet)])&lbl_10_bss_493A0)[i * STATIC_DISP_SET_STRIDE];
        } else {
            entry->value5 = value;
            *(CopyData *)object = *(CopyData *)&lbl_10_bss_49380[value];
        }

        object->lod = slot;
        object->unk_3A4 = fn_1_7F254(entry, (1 << object->lod));
        result->object = object;
        result->kind4 = 4;
        result->cb10424 = (void (*)(void))fn_1_FD324;
        result->cb10428 = (void (*)(void))fn_1_FDC00;
        result->cb1042c = (void (*)(void))fn_1_FD27C;
        result->zero10420 = 0;
        fn_1_FD844(entry, result);
        entry->value5 = old_value;
    }
}
/* fzgx:end fn_10_3DE0 */

/* fzgx:begin fn_10_436C */
void fn_10_436C(void) {
    fn_10_436C_SelState *s;
    u8 *base;
    s32 offset;
    s16 i;
    s32 n;
    base = (*(u8 (*)[0x50004])&(*((Obj_10_bss_0 *)&lbl_10_bss_0))) + 0x50000;
    fn_1_4BB0();
    fn_10_C594();

    if (lbl_1_bss_96A == 0x12) {
        s16 *ids;

        s = (fn_10_436C_SelState *)(*(u8 (*)[])&lbl_1_bss_8B3A0.unk_0);
        i = 0;
        ids = (*(s16 (*)[4])&lbl_1_bss_962);
        offset = 0;
        while (i < 4) {
            fn_1_12C0EC(s->items + (*ids - 0xe) * GAME_LINK_REC_SIZE + offset + GAME_LINK_SLOT_OFF);
            offset += GAME_LINK_SLOT_SIZE;
            i++;
        }
    }

    if (lbl_1_bss_96A != 0x14 && SEL_BSS(*(s32 *)(base + 0x1740), lbl_10_bss_51740) != -1) {
        fn_1_435C(SEL_BSS(*(u32 *)(base - 0x6c78), lbl_10_bss_49388));
        fn_1_426C(SEL_BSS(*(u32 *)(base + 0x1740), lbl_10_bss_51740));
        SEL_BSS(*(s32 *)(base + 0x1740), lbl_10_bss_51740) = -1;
    }

    fn_10_BEF4(&lbl_1_bss_8B3A0);

    s = (fn_10_436C_SelState *)(*(u8 (*)[])&lbl_1_bss_8B3A0.unk_0);

    if ((s->flags & 0x80000000) == 0 && lbl_1_bss_96A != 0x14) {
        n = 4;
        if (s->flags & 0x20000000) {
            n = 1;
        }
        fn_1_12C000(SEL_BSS(base + 0x197c, lbl_10_bss_5197C), n);
        fn_1_12C000(SEL_BSS(base + 0x17ec, lbl_10_bss_517EC), n);
        fn_1_12C000(SEL_BSS(base + 0x1788, lbl_10_bss_51788), 1);
        if (s->flags & 0x100) {
            fn_1_48140(0xa0);
        }
    }

    fn_10_96F8(SEL_BSS(base - 0x6c60, lbl_10_bss_493A0), SEL_BSS(base - 0x1140, lbl_10_bss_4EEC0));

    if (lbl_1_bss_96A != 0x14) {
        fn_1_12F10C(fn_1_36AD0());
        fn_1_12AF7C();
    }

    if (s->flags & 0x40000000) {
        if (*(s16 *)((*(u8 (*)[])&lbl_1_bss_8B3A0.unk_0) + 0xe) == 6) {
            *(u8 *)((*(u8 (*)[])&lbl_1_bss_8B3A0.unk_0) + 0x9f) = 0x32;
        }
        fn_1_A5330(*((*(u8 (*)[])&lbl_1_bss_8B3A0.unk_0) + 0x9f), 0);
    }

    if (s->flags & 0x40000000) {
        fn_1_13F8C4();
        fn_1_13F9F0();
    } else {
        s16 mode = *(s16 *)(*(u8 (*)[])&lbl_1_bss_8B3A0.unk_0);
        if ((u16)mode <= 1 || mode == 3 || mode == 2) {
            fn_1_13F8C4();
            fn_1_13F9F0();
            fn_1_FDFF4();
        }
    }
}
/* fzgx:end fn_10_436C */

/* fzgx:begin fn_10_4600 */
void fn_10_4600(void) {
    s32 ready;
    u32 flags;

    if (lbl_10_bss_14 == -1) {
        fn_1_4C10();
    }
    flags = lbl_1_bss_8B3A0.unk_140;
    if ((flags & 0x80000000) != 0 && (flags & 0x40000000) == 0 && (lbl_1_bss_8B3A0.unk_94 & 8) == 0) {
        ready = 1;
    } else if (fn_1_4C10() != 0) {
        ready = 1;
    } else {
        ready = 0;
    }
    if (ready != 0) {
        return;
    }
    if (lbl_10_bss_14 != -1) {
        lbl_1_bss_96A = lbl_10_bss_14;
        lbl_10_bss_14 = -1;
        return;
    }
    if (lbl_801A66C0 <= 300 && ((lbl_1_bss_9F8[lbl_1_bss_8B3A0.unk_9E].unk_8 >> 8) & 1) == 0) {
        return;
    }
    if (fn_1_467F4() != 0) {
        return;
    }
    lbl_1_bss_8B3A0.unk_94 |= 0x08000000;
    fn_1_4A00(0, lbl_10_bss_4938C, (void *)lbl_10_bss_49388);
    lbl_10_bss_51744 = 0;
    fn_1_12F17C();
}
/* fzgx:end fn_10_4600 */

/* fzgx:begin fn_10_472C */
void fn_10_472C(void) {
    fn_10_C594();
    fn_1_48140(0x8b);
    if ((lbl_10_bss_51740) != -1) {
        fn_1_435C(lbl_10_bss_49388);
        fn_1_426C(lbl_10_bss_51740);
        lbl_10_bss_51740 = (-1);
    }
}
/* fzgx:end fn_10_472C */

/* fzgx:begin fn_10_4838 */
void fn_10_4838(void) {
    u32 buttons;
    SelState *state;
    s32 busy;
    s64 result;
    s16 mode;
    u16 sub;

    buttons = fn_1_15BBC4();
    fn_1_12EF80(lbl_10_bss_55CE0.unk_0, &mode, &sub);
    if (fn_1_B7C00() != 0) {
        return;
    }
    if (((u16)buttons == 0 && mode == 1) || ((u16)buttons == 1 && mode == 2) ||
        ((u16)buttons == 2 && mode == 3) || ((u16)buttons == 3 && mode == 4) ||
        ((u16)buttons == 4 && mode == 5)) {
        if (fn_1_B7F58(&result) != 0) {
            lbl_1_bss_8B3A0.unk_A4->unk_22 = 1;
        }
    }
    if (lbl_10_bss_14 == -1) {
        fn_1_4C10();
    }
    if ((lbl_1_bss_8B3A0.unk_140 & 0x80000000) != 0 && (lbl_1_bss_8B3A0.unk_140 & 0x40000000) == 0 &&
        (lbl_1_bss_8B3A0.unk_94 & 8) == 0) {
        busy = 1;
    } else if (fn_1_4C10() != 0) {
        busy = 1;
    } else {
        busy = 0;
    }
    if (busy != 0) {
        return;
    }
    if (lbl_10_bss_14 != -1) {
        lbl_1_bss_96A = lbl_10_bss_14;
        lbl_10_bss_14 = -1;
        return;
    }
    state = &lbl_1_bss_8B3A0;
    if (state->unk_A4->unk_22 == 0) {
        busy = fn_10_26000();
    } else {
        fn_1_14BD44(&lbl_10_bss_55CE0, state->unk_9E);
        busy = 0;
    }
    if (busy != 0) {
        return;
    }
    if ((u16)buttons != 0xFFFF) {
        return;
    }
    if (((lbl_1_bss_9F8[lbl_1_bss_8B3A0.unk_9E].unk_8 >> 9) & 1) == 0) {
        return;
    }
    if (state->unk_A4->unk_22 != 0) {
        state->unk_A4->unk_22 = 0;
        return;
    }
    lbl_10_bss_14 = 15;
    fn_1_4A00(0, lbl_10_bss_4938C, (void *)lbl_10_bss_49388);
    lbl_10_bss_51744 = 0;
    fn_1_12F17C();
}
/* fzgx:end fn_10_4838 */

/* fzgx:begin fn_10_4A84 */
void fn_10_4A84(void) {
    if ((lbl_10_bss_51740) != -1) {
        fn_1_435C(lbl_10_bss_49388);
        fn_1_426C(lbl_10_bss_51740);
        lbl_10_bss_51740 = -1;
    }
    fn_10_260D4();
}
/* fzgx:end fn_10_4A84 */

/* fzgx:begin fn_10_51BC */
void fn_10_51BC(void) {
    lbl_1_bss_96A = 0x12;
}
/* fzgx:end fn_10_51BC */

/* fzgx:begin fn_10_51CC */
void fn_10_51CC(void) {
    if ((lbl_10_bss_51740) != -1) {
        fn_1_435C(lbl_10_bss_49388);
        fn_1_426C(lbl_10_bss_51740);
        lbl_10_bss_51740 = -1;
    }
    fn_10_BEF8( (fn_10_BEF8_SelState *)(&lbl_1_bss_8B3A0.unk_0));
}
/* fzgx:end fn_10_51CC */

/* fzgx:begin fn_10_5780 */
void fn_10_5780(struct Fn105780 *obj) {
    obj->value = 8;
}
/* fzgx:end fn_10_5780 */

/* fzgx:begin fn_10_578C */
#include "game/pad.h"
#ifndef SOFDEC_ADXT_H
#define SOFDEC_ADXT_H
#ifndef LAYOUT_CHECK_H
#endif
#endif
s16 fn_10_578C(void *arg0) {
    struct fn_10_578C_lbl_1_bss_8B3A0 *p_lbl_1_bss_8B3A0;
    struct { s32 value; } v0;
    struct { u8 *value; } p_lbl_1_bss_9C8;
    struct { u8 *value; } p_lbl_1_bss_9F8;
    struct { u8 *value; } v4;
    struct { u8 *value; } v3;
    u8 *v19;
    u8 *v20;
    s32 v26;
    s16 v30;
    s32 v2 = 0;
    s16 v1;
    s16 v8;
    s32 v9;
    s32 v10;
    s16 v11 = 0;
    s16 v12;
    s16 v17;
    s16 v23;
    s16 old;
    s32 next;
    u32 v7;
    u32 v5;
    u32 t0;
    s32 v46;
    s16 v13;
    u32 v29;
    u32 v27;
    s16 v45;

    /* Controller state is sampled separately for each test. */
    t0 = fn_1_F9FEC();
    p_lbl_1_bss_9C8.value = (*(u8 (*)[])&lbl_1_bss_9C8);
    v1 = 0;
    v0.value = t0 != 0;
    p_lbl_1_bss_9F8.value = (*(u8 (*)[])&lbl_1_bss_9F8);
    p_lbl_1_bss_8B3A0 = &(*(struct fn_10_578C_lbl_1_bss_8B3A0 *)&lbl_1_bss_8B3A0.unk_0);
    v4.value = p_lbl_1_bss_9C8.value;
    v3.value = p_lbl_1_bss_9F8.value;
    for (; v1 < 4; v4.value += 12, v3.value += 20, v1++) {
        if ((s8)v4.value[10] != -1 && __rlwnm(p_lbl_1_bss_8B3A0->unk_98, (v1 + 1) & 31, 31, 31)) {
            if (PAD_BIT(*(u16 *)(v3.value + 16), 3) || PAD_BIT(*(u16 *)(v3.value + 18), 3)) v2--;
            if (PAD_BIT(*(u16 *)(v3.value + 16), 2) || PAD_BIT(*(u16 *)(v3.value + 18), 2)) v2++;
            v5 = *(u16 *)(v3.value + 16);
            if (((v5 >> 2) & 1) || (((v7 = *(u16 *)(v3.value + 18)) >> 2) & 1)) fn_1_12F128(v1);
            else if (((v5 >> 3) & 1) || ((v7 >> 3) & 1)) fn_1_12F128(v1);
        }
    }
    v8 = *(s16 *)((u8 *)arg0 + 146);
    if ((s16)v2 != 0) {
        v9 = (s16)v2;
        do {
            v10 = *(s16 *)((u8 *)arg0 + 146) + v9;
            *(s16 *)((u8 *)arg0 + 146) = v10 > 8 ? 0 : v10 < 0 ? 8 : v10;
        } while ((s16)fn_1_13FB24(*(s16 *)((u8 *)arg0 + 146)) != 0);
    }
    if (v8 != *(s16 *)((u8 *)arg0 + 146)) {
        fn_1_A2D84(0xA9010000);
        lbl_801A66A8 = 0;
    }
    v13 = 0;
    if (*(s16 *)((u8 *)arg0 + 146) == 8) {
        for (v12 = 0; v12 < 4; v12++) {
            if ((s8)p_lbl_1_bss_9C8.value[v12 * 12 + 10] != -1 && __rlwnm(p_lbl_1_bss_8B3A0->unk_98, (v12 + 1) & 31, 31, 31)) {
                if (PAD_BIT(*(u16 *)(p_lbl_1_bss_9F8.value + v12 * 20 + 8), 9)) v13--;
                if (PAD_BIT(*(u16 *)(p_lbl_1_bss_9F8.value + v12 * 20 + 8), 8)) v13 = (v13 + 1);
                v5 = *(u16 *)(p_lbl_1_bss_9F8.value + v12 * 20 + 8);
                if ((v5 >> 8) & 1) fn_1_12F150(v12, 9, 1);
                else if ((v5 >> 9) & 1) fn_1_12F150(v12, 9, 0);
            }
        }
        if (v13 != 0) fn_1_A2D84(0xA9010100);
        v11 = v13;
    } else {
        v19 = p_lbl_1_bss_9C8.value;
        v20 = p_lbl_1_bss_9F8.value;
        for (v17 = 0; v17 < 4; v19 += 12, v20 += 20, v17++) {
            if ((s8)v19[10] != -1 && __rlwnm(p_lbl_1_bss_8B3A0->unk_98, (v17 + 1) & 31, 31, 31)) {
                if (PAD_BIT(*(u16 *)(v20 + 8), 9)) v13--;
                if (PAD_BIT(*(u16 *)(v20 + 8), 8)) v13 = (v13 + 1);
                v5 = *(u16 *)(v20 + 8);
                if ((v5 >> 8) & 1) fn_1_12F150(v17, 9, 1);
                else if ((v5 >> 9) & 1) fn_1_12F150(v17, 9, 0);
            }
        }
        if (v13 < 0) {
            v11 = -1;
            fn_1_A2D84(0xA9010200);
        } else if (v13 > 0) {
            *(s16 *)((u8 *)arg0 + 146) = 8;
            fn_1_A2D84(0xA9010100);
        }
        v26 = 0;
        for (v23 = 0; v23 < 4; v23++) {
            if ((s8)p_lbl_1_bss_9C8.value[v23 * 12 + 10] != -1 && __rlwnm(p_lbl_1_bss_8B3A0->unk_98, (v23 + 1) & 31, 31, 31)) {
                if (PAD_BIT(*(u16 *)(p_lbl_1_bss_9F8.value + v23 * 20 + 16), 0) || PAD_BIT(*(u16 *)(p_lbl_1_bss_9F8.value + v23 * 20 + 18), 0)) v26--;
                if (PAD_BIT(*(u16 *)(p_lbl_1_bss_9F8.value + v23 * 20 + 16), 1) || PAD_BIT(*(u16 *)(p_lbl_1_bss_9F8.value + v23 * 20 + 18), 1)) v26++;
                v27 = *(u16 *)(p_lbl_1_bss_9F8.value + v23 * 20 + 16);
                if (((v27 >> 1) & 1) || (((v29 = *(u16 *)(p_lbl_1_bss_9F8.value + v23 * 20 + 18)) >> 1) & 1)) fn_1_12F128(v23);
                else if ((v27 & 1) || (v29 & 1)) fn_1_12F128(v23);
            }
        }
        v30 = *(s16 *)((u8 *)arg0 + 146);
        switch (v30) {
        case 4:
            old = *(s16 *)((u8 *)arg0 + (uptr)&((struct SelState *)0)->unk_12C);
            next = old + (s16)v26;
            *(s16 *)((u8 *)arg0 + (uptr)&((struct SelState *)0)->unk_12C) = next > 29 ? 0 : next < 0 ? 29 : next;
            if (old != *(s16 *)((u8 *)arg0 + (uptr)&((struct SelState *)0)->unk_12C)) {
                fn_1_A2D84(0xA9010000);
                lbl_801A66A8 = 0;
            }
            break;
        case 6:
            old = *(s16 *)((u8 *)arg0 + (uptr)&((struct SelState *)0)->unk_12E);
            next = old + (s16)v26;
            *(s16 *)((u8 *)arg0 + (uptr)&((struct SelState *)0)->unk_12E) = next > 1 ? 0 : next < 0 ? 1 : next;
            if (old != *(s16 *)((u8 *)arg0 + (uptr)&((struct SelState *)0)->unk_12E)) {
                fn_1_A2D84(0xA9010000);
                lbl_801A66A8 = 0;
            }
            break;
        case 3:
            old = *(s16 *)((u8 *)arg0 + (uptr)&((struct SelState *)0)->unk_130);
            next = old + (s16)v26;
            *(s16 *)((u8 *)arg0 + (uptr)&((struct SelState *)0)->unk_130) = next > 1 ? 0 : next < 0 ? 1 : next;
            if (old != *(s16 *)((u8 *)arg0 + (uptr)&((struct SelState *)0)->unk_130)) {
                fn_1_A2D84(0xA9010000);
                lbl_801A66A8 = 0;
            }
            break;
        case 1:
            old = *(s16 *)((u8 *)arg0 + (uptr)&((struct SelState *)0)->unk_132);
            next = old + (s16)v26;
            *(s16 *)((u8 *)arg0 + (uptr)&((struct SelState *)0)->unk_132) = next > 1 ? 0 : next < 0 ? 1 : next;
            if (old != *(s16 *)((u8 *)arg0 + (uptr)&((struct SelState *)0)->unk_132)) {
                fn_1_A2D84(0xA9010000);
                lbl_801A66A8 = 0;
            }
            break;
        case 7:
            old = *(s16 *)((u8 *)arg0 + (uptr)&((struct SelState *)0)->unk_134);
            next = old + (s16)v26;
            *(s16 *)((u8 *)arg0 + (uptr)&((struct SelState *)0)->unk_134) = next > 1 ? 0 : next < 0 ? 1 : next;
            if (old != *(s16 *)((u8 *)arg0 + (uptr)&((struct SelState *)0)->unk_134)) {
                fn_1_A2D84(0xA9010000);
                lbl_801A66A8 = 0;
            }
            break;
        case 2:
            old = *(s16 *)((u8 *)arg0 + (uptr)&((struct SelState *)0)->unk_136);
            next = old + (s16)v26;
            *(s16 *)((u8 *)arg0 + (uptr)&((struct SelState *)0)->unk_136) = next > 1 ? 0 : next < 0 ? 1 : next;
            if (old != *(s16 *)((u8 *)arg0 + (uptr)&((struct SelState *)0)->unk_136)) {
                fn_1_A2D84(0xA9010000);
                lbl_801A66A8 = 0;
            }
            break;
        case 0:
            old = *(s16 *)((u8 *)arg0 + (uptr)&((struct SelState *)0)->unk_13A);
            next = old + (s16)v26;
            *(s16 *)((u8 *)arg0 + (uptr)&((struct SelState *)0)->unk_13A) = next > 20 ? 0 : next < 0 ? 20 : next;
            if (old != *(s16 *)((u8 *)arg0 + (uptr)&((struct SelState *)0)->unk_13A)) {
                fn_1_A2D84(0xA9010000);
                lbl_801A66A8 = 0;
            }
            break;
        case 5:
            v45 = *(s16 *)((u8 *)arg0 + 8);
            v46 = 2;
            if (v0.value) v46 = 3;
            next = v45 + (s16)v26;
            if (next > v46) next = 0;
            else if (next < 0) {
                next = 2;
                if (v0.value) next = 3;
            }
            *(s16 *)((u8 *)arg0 + 8) = next;
            if (v45 != *(s16 *)((u8 *)arg0 + 8)) {
                fn_1_A2D84(0xA9010000);
                lbl_801A66A8 = 0;
            }
            *(s16 *)((u8 *)arg0 + 10) = *(s16 *)((u8 *)arg0 + 8);
            break;
        }
        if (v30 != *(s16 *)((u8 *)arg0 + 146)) {
            fn_1_A2D84(0xA9010000);
            lbl_801A66A8 = 0;
        }
    }
    return v11;
}
/* fzgx:end fn_10_578C */

/* fzgx:begin fn_10_73AC */
void fn_10_73AC(void) {
    struct { struct fn_10_73AC_S9C8 *p; } rows;
    /* volatile: the manager fields are re-read after each call in the loop */
    volatile struct S8B3A0 *base;
    s16 count = 0;
    s16 i;
    s32 *sp;
    s32 value;

    if (lbl_10_bss_14 == -1) {
        fn_1_4C10();
    }

    {
        u32 flags = lbl_1_bss_8B3A0.unk_140;
        s32 ready;

        if ((flags & 0x80000000) != 0 &&
            (flags & 0x40000000) == 0 &&
            (lbl_1_bss_8B3A0.unk_94 & 8) == 0) {
            ready = 1;
        } else {
            if (fn_1_4C10() != 0) {
                ready = 1;
            } else {
                ready = 0;
            }
        }

        if (ready != 0) {
            return;
        }
    }

    sp = &lbl_10_bss_14;
    if (*sp != -1) {
        value = *sp;
        *sp = -1;
        lbl_1_bss_96A = value;
        return;
    }

    rows.p = &(*(struct fn_10_73AC_S9C8 (*)[])&(*(u8 (*)[])&lbl_1_bss_9C8))[0];
    base = &(*(struct S8B3A0 *)&lbl_1_bss_8B3A0.unk_0);
    for (i = 0; i < 4;
         rows.p = (struct fn_10_73AC_S9C8 *)((u8 *)rows.p + 0xC), i++) {
        if (rows.p->fA == -1) {
            continue;
        }

        if (__rlwnm(base->unk_98, (i + 1) & 31, 31, 31) == 0) {
            continue;
        }

        if ((((*(struct fn_10_73AC_S9F8 (*)[])&(*(u8 (*)[])&lbl_1_bss_9F8))[base->unk_9E].f8 >> 12) & 1) != 0) {
            count++;
        }

        if ((((*(struct fn_10_73AC_S9F8 (*)[])&(*(u8 (*)[])&lbl_1_bss_9F8))[base->unk_9E].f8 >> 12) & 1) != 0) {
            fn_1_12F150(i, 2, 1);
        }
    }

    if (count == 0 && fn_1_12F228() == 0) {
        return;
    }

    fn_10_CF30(0);
    lbl_10_bss_14 = 27;
    fn_1_4A00(0, lbl_10_bss_4938C, (void *)lbl_10_bss_49388);
    lbl_10_bss_51744 = 0;
}
/* fzgx:end fn_10_73AC */

/* fzgx:begin fn_10_757C */
void fn_10_757C(void) {
    if ((lbl_10_bss_51740) != -1) {
        fn_1_435C(lbl_10_bss_49388);
        fn_1_426C(lbl_10_bss_51740);
        lbl_10_bss_51740 = (-1);
    }
}
/* fzgx:end fn_10_757C */

/* fzgx:begin fn_10_804C */
void fn_10_804C(void) {
    u32 flags;
    s32 ready;
    volatile u16 *buttons;  /* fzgx-allow: S2 controller flags are sampled independently for each test (as main) */
    s16 j;
    s16 i;

    if (lbl_10_bss_14 == -1) {
        fn_1_4C10();
    }
    flags = lbl_1_bss_8B3A0.unk_140;
    if ((flags & 0x80000000) != 0 && (flags & 0x40000000) == 0 && (lbl_1_bss_8B3A0.unk_94 & 8) == 0) {
        ready = 1;
    } else if (fn_1_4C10() != 0) {
        ready = 1;
    } else {
        ready = 0;
    }
    if (ready != 0) {
        return;
    }
    if (lbl_10_bss_14 != -1) {
        lbl_1_bss_96A = lbl_10_bss_14;
        lbl_10_bss_14 = -1;
        return;
    }
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_9C8[i].unk_a != -1 && __rlwnm(lbl_1_bss_8B3A0.unk_98, (i + 1) & 31, 31, 31) &&
            ((lbl_1_bss_9F8[lbl_1_bss_8B3A0.unk_9E].unk_8 >> 8) & 1)) {
            fn_1_12F150(i, 2, 1);
        }
    }
    buttons = &lbl_1_bss_9F8[0].unk_8;
    if ((*(volatile u16 *)((u8 *)buttons + lbl_1_bss_8B3A0.unk_9E * 20) >> 8) & 1) {  /* fzgx-allow: S2 see buttons */
        fn_1_12F1E8(0);
    }
    for (j = 0; j < 4; j++) {
        if (lbl_1_bss_9C8[j].unk_a != -1 && __rlwnm(lbl_1_bss_8B3A0.unk_98, (j + 1) & 31, 31, 31) &&
            ((lbl_1_bss_9F8[lbl_1_bss_8B3A0.unk_9E].unk_8 >> 12) & 1)) {
            fn_1_12F150(j, 2, 1);
        }
    }
    if (((*(volatile u16 *)((u8 *)buttons + lbl_1_bss_8B3A0.unk_9E * 20) >> 12) & 1) || fn_1_12F228() != 0) {  /* fzgx-allow: S2 see buttons */
        lbl_10_bss_14 = 24;
        fn_1_12F1E8(0);
        fn_1_4A00(0, lbl_10_bss_4938C, (void *)lbl_10_bss_49388);
        lbl_10_bss_51744 = 0;
        if (lbl_10_bss_14 == 14) {
            lbl_1_bss_6EAB4 |= 36;
        }
    }
}
/* fzgx:end fn_10_804C */

/* fzgx:begin fn_10_82BC */
void fn_10_82BC(void) {
    s32 state = lbl_10_bss_51740;

    if (state != -1) {
        fn_1_435C(lbl_10_bss_49388);
        fn_1_426C(lbl_10_bss_51740);
        lbl_10_bss_51740 = -1;
    }
}
/* fzgx:end fn_10_82BC */

/* fzgx:begin fn_10_83C0 */
void fn_10_83C0(void) {
    s32 ready;

    if (lbl_10_bss_14 == -1) {
        fn_1_4C10();
    }

    if ((lbl_1_bss_8B3A0.unk_140 & ((u32)1 << 31)) != 0 &&
        (lbl_1_bss_8B3A0.unk_140 & 0x40000000) == 0 &&
        (lbl_1_bss_8B3A0.unk_94 & 0x8) == 0) {
        ready = 1;
    } else if (fn_1_4C10() != 0) {
        ready = 1;
    } else {
        ready = 0;
    }

    if (ready == 0) {
        if ((lbl_10_bss_14) != -1) {
            s32 state = lbl_10_bss_14;
            lbl_10_bss_14 = -1;
            lbl_1_bss_96A = state;
        } else {
            if (fn_1_12F228() != 0) {
                fn_1_12F1E8(0);
                fn_10_25CB0();
            }
            if (fn_10_25888() != 0) {
                lbl_1_bss_8B3A0.unk_129 = 0;
                fn_1_12F1E8(0);
                fn_1_4A00(0, lbl_10_bss_4938C, (void *)lbl_10_bss_49388);
                lbl_10_bss_51744 = 0;
                lbl_10_bss_14 = 0x19;
            }
        }
    }
}
/* fzgx:end fn_10_83C0 */

/* fzgx:begin fn_10_84DC */
void fn_10_84DC(void) {
    fn_10_25BC8();
    if ((lbl_10_bss_51740) != -1) {
        fn_1_435C(lbl_10_bss_49388);
        fn_1_426C(lbl_10_bss_51740);
        lbl_10_bss_51740 = ((u32)-1);
    }
}
/* fzgx:end fn_10_84DC */

/* fzgx:begin fn_10_8800 */
void fn_10_8800(void) {
    if ((lbl_10_bss_51740) != -1) {
        fn_1_435C(lbl_10_bss_49388);
        fn_1_426C(lbl_10_bss_51740);
        lbl_10_bss_51740 = -1;
    }
    fn_1_A176C( (void *)(*((uptr *)lbl_1_bss_6EAD0)), 0x2d);
}
/* fzgx:end fn_10_8800 */

/* fzgx:begin fn_10_8AAC */
void fn_10_8AAC(void) {
    fn_1_48140(2);
    if ((lbl_10_bss_51740) != -1) {
        fn_1_435C(lbl_10_bss_49388);
        fn_1_426C(lbl_10_bss_51740);
        lbl_10_bss_51740 = -1;
    }
}
/* fzgx:end fn_10_8AAC */

/* fzgx:begin fn_10_8D90 */
void fn_10_8D90(void) {
    if ((lbl_10_bss_51740) != -1) {
        fn_1_435C(lbl_10_bss_49388);
        fn_1_426C(lbl_10_bss_51740);
        lbl_10_bss_51740 = -1;
    }
    (*(fn_10_8D90_SelGlobal *)&lbl_1_bss_8B3A0.unk_0).flags &= ~0x00000800;
}
/* fzgx:end fn_10_8D90 */

/* fzgx:begin fn_10_9154 */
void fn_10_9154(void) {
    if (lbl_10_bss_51740 != -1) {
        fn_1_435C(lbl_10_bss_49388);
        fn_1_426C(lbl_10_bss_51740);
        lbl_10_bss_51740 = -1;
    }
    if (lbl_10_data_7B0 != -1) {
        fn_1_435C(lbl_10_bss_49384);
        fn_1_426C(lbl_10_data_7B0);
        lbl_10_data_7B0 = -1;
    }
}
/* fzgx:end fn_10_9154 */

/* fzgx:begin fn_10_91E8 */
int fn_10_91E8(void) {
    int count = 0;
    u32 value;
    s16 i = 0;

    while (i < 4) {
        value = (*(u32 (*)[])&lbl_1_bss_980)[i];

        if (value == 0x09000000 ||
            value == 0x88000000 ||
            value == 0x8B100000 ||
            value == 0x08000000) {
            count++;
        }
        i++;
    }

    return count;
}
/* fzgx:end fn_10_91E8 */

/* fzgx:begin fn_10_948C */
void fn_10_948C(void *context, void *arg) {
    fn_10_948C_SelEntry *entry;
    s16 i;
    u32 one;

    if (*(u32 *)((u8 *)(*(u32 (*)[])&lbl_1_bss_8B3A0.unk_0) + 0x94) & ((u32)1 << 31)) {
        return;
    }

    i = 0;
    one = 1;
    while (i < 9U) {
        entry = &(*(fn_10_948C_SelEntry (*)[])&(*((Obj_10_bss_3C0 *)&lbl_10_bss_3C0)))[i];
        if ((entry->flags & ((u32)1 << 31)) &&
            (entry->flags & ((u32)1 << 30))) {
            fn_1_14DB48(entry, (u8 *)context + i * STATIC_DISP_SET_STRIDE, one << lbl_10_data_456);
        }
        i++;
    }

    if (arg != 0) {
        i = 0;
        one = 1;
        while (i < 4) {
            entry = &((fn_10_948C_SelEntry *)fn_1_36AD0())[i];
            if ((entry->flags & ((u32)1 << 31)) &&
                (entry->flags & ((u32)1 << 30))) {
                fn_1_14DB48(entry, (u8 *)arg + i * STATIC_DISP_SET_STRIDE, one << lbl_10_data_456);
            }
            i++;
        }
    }
}
/* fzgx:end fn_10_948C */

/* fzgx:begin fn_10_95A0 */
void fn_10_95A0(Car *data) {
    s16 i;
    Car *block;
    s32 value = (*(u32 (*)[])&lbl_10_data_564)[0];

    if (((*(fn_10_95A0_SelGlobal *)&lbl_1_bss_8B3A0.unk_0).flags & ((u32)1 << 31)) == 0) {
        if (value != -1) {
            fn_1_12A2B8(1);
            fn_1_12A2D0(value);
        } else {
            fn_1_12A2B8(0);
        }

        fn_1_12C5E4(data);
        fn_1_12A2B8(0);

        if ((*(void * *)&lbl_1_bss_6D82C) != 0) {
            fn_80071718((*(void * *)&lbl_1_bss_6D82C));
            (*(void * *)&lbl_1_bss_6D82C) = 0;
        }

        if (value != -1) {
            fn_1_12A734(value);
            (*(u32 (*)[])&lbl_10_data_564)[0] = -1;
        }

        block = data;
        i = 0;
        while (i < 0x21) {
            block[0].unk_324 = (*(u32 (*)[])&lbl_10_data_564)[0];
            block[1].unk_324 = (*(u32 (*)[])&lbl_10_data_564)[0];
            block[2].unk_324 = (*(u32 (*)[])&lbl_10_data_564)[0];
            block[3].unk_324 = (*(u32 (*)[])&lbl_10_data_564)[0];
            block[4].unk_324 = (*(u32 (*)[])&lbl_10_data_564)[0];
            block[5].unk_324 = (*(u32 (*)[])&lbl_10_data_564)[0];
            block[6].unk_324 = (*(u32 (*)[])&lbl_10_data_564)[0];
            block[7].unk_324 = (*(u32 (*)[])&lbl_10_data_564)[0];
            i += 8;
            block += 8;
        }

        block = data + i;
        while (i < 0x29) {
            block->unk_324 = (*(u32 (*)[])&lbl_10_data_564)[0];
            i++;
            block++;
        }
    }
}
/* fzgx:end fn_10_95A0 */

/* fzgx:begin fn_10_96F8 */
void fn_10_96F8(void *first, void *second) {
    s16 i;
    u8 *ptr;

    ptr = first;
    for (i = 0; i < 9U; i++) {
        fn_1_14DBCC(ptr);
        ptr += STATIC_DISP_SET_STRIDE;
    }

    if (second != 0) {
        ptr = second;
        i = 0;
        for (; i < 4; i++) {
            fn_1_14DBCC(ptr);
            ptr += STATIC_DISP_SET_STRIDE;
        }
    }
}
/* fzgx:end fn_10_96F8 */

/* fzgx:begin fn_10_9788 */
static inline s16 countControllers(void) {
    s16 i;
    s16 count = 0;
    for (i = 0; i < 4; i++) {
        if ((*(u32 (*)[])&lbl_1_bss_980)[i] == 0x09000000 || (*(u32 (*)[])&lbl_1_bss_980)[i] == 0x88000000 ||
            (*(u32 (*)[])&lbl_1_bss_980)[i] == 0x8B100000 || (*(u32 (*)[])&lbl_1_bss_980)[i] == 0x08000000) count++;
    }
    return count;
}
void fn_10_9788(void *argInput) {
    uptr v0;
    s16 v1;
    uptr v3;
    static const struct NavigationTable nav = {{
        {-1, 4, 1, 2, -1, 3, -1, 7},
        {-1, 3, -1, 0, -1, -1, -1, 4},
        {-1, 7, 0, -1, -1, 4, -1, -1},
        {1, 5, -1, 4, -1, -1, 0, 6},
        {0, 6, 3, 7, 1, 5, 2, 8},
        {3, -1, -1, 6, -1, -1, 4, -1},
        {4, -1, 5, 8, 3, -1, 7, -1},
        {2, 8, 4, -1, 0, 6, -1, -1},
        {7, -1, 6, -1, 4, -1, -1, -1},
        {-1, -1, -1, 10, -1, -1, -1, -1},
        {-1, -1, 9, -1, -1, -1, -1, -1},
        {-1, -1, -1, -1, -1, -1, -1, -1},
    }};
    struct NavigationTable loc_4;
    struct { u32 value; } v4;
    s16 movement;
    s16 i;
    s16 j;
    u8 *state;
    s16 direction;
    void *arg0 = argInput;

    v0 = (uptr)((SelState *)arg0)->unk_A4;
    v1 = ((*((struct fn_10_9788_lbl_1_bss_962 *)&lbl_1_bss_962)).unk_0 - 14);
    v3 = v0 + v1 * GAME_LINK_REC_SIZE;
    v4.value = *(s16 *)(v3 + 20) << 2;
#ifndef __MWERKS__
    /* host: a page outside the 0x24-byte record head would index past the record */
    if (v4.value > 0x20) v4.value = 0;
#endif
    loc_4 = nav;

    for (i = 0; i < 4; i++) {
        direction = -1;
        if (((*(u32 (*)[])&lbl_1_bss_980)[i] == 0x09000000 || (*(u32 (*)[])&lbl_1_bss_980)[i] == 0x88000000 ||
             (*(u32 (*)[])&lbl_1_bss_980)[i] == 0x8B100000 || (*(u32 (*)[])&lbl_1_bss_980)[i] == 0x08000000) &&
            __rlwnm(*(u32 *)((*(u8 (*)[])&lbl_1_bss_8B3A0) + 0x98), (i + 1) & 31, 31, 31)) {
            if ((((*(struct PadState (*)[])&lbl_1_bss_9F8)[i].unk_10 >> 3) & 1) || (((*(struct PadState (*)[])&lbl_1_bss_9F8)[i].unk_12 >> 3) & 1)) direction = 0;
            if ((((*(struct PadState (*)[])&lbl_1_bss_9F8)[i].unk_10 >> 2) & 1) || (((*(struct PadState (*)[])&lbl_1_bss_9F8)[i].unk_12 >> 2) & 1)) direction = 1;
            if (((*(struct PadState (*)[])&lbl_1_bss_9F8)[i].unk_10 & 1) || ((*(struct PadState (*)[])&lbl_1_bss_9F8)[i].unk_12 & 1)) direction = 2;
            if ((((*(struct PadState (*)[])&lbl_1_bss_9F8)[i].unk_10 >> 1) & 1) || (((*(struct PadState (*)[])&lbl_1_bss_9F8)[i].unk_12 >> 1) & 1)) direction = 3;
            if ((((*(struct PadState (*)[])&lbl_1_bss_9F8)[i].unk_10 & 1) || ((*(struct PadState (*)[])&lbl_1_bss_9F8)[i].unk_12 & 1)) &&
                ((((*(struct PadState (*)[])&lbl_1_bss_9F8)[i].unk_10 >> 3) & 1) || (((*(struct PadState (*)[])&lbl_1_bss_9F8)[i].unk_12 >> 3) & 1))) direction = 4;
            if ((((*(struct PadState (*)[])&lbl_1_bss_9F8)[i].unk_10 & 1) || ((*(struct PadState (*)[])&lbl_1_bss_9F8)[i].unk_12 & 1)) &&
                ((((*(struct PadState (*)[])&lbl_1_bss_9F8)[i].unk_10 >> 2) & 1) || (((*(struct PadState (*)[])&lbl_1_bss_9F8)[i].unk_12 >> 2) & 1))) direction = 5;
            if (((((*(struct PadState (*)[])&lbl_1_bss_9F8)[i].unk_10 >> 1) & 1) || (((*(struct PadState (*)[])&lbl_1_bss_9F8)[i].unk_12 >> 1) & 1)) &&
                ((((*(struct PadState (*)[])&lbl_1_bss_9F8)[i].unk_10 >> 3) & 1) || (((*(struct PadState (*)[])&lbl_1_bss_9F8)[i].unk_12 >> 3) & 1))) direction = 6;
            if (((((*(struct PadState (*)[])&lbl_1_bss_9F8)[i].unk_10 >> 1) & 1) || (((*(struct PadState (*)[])&lbl_1_bss_9F8)[i].unk_12 >> 1) & 1)) &&
                ((((*(struct PadState (*)[])&lbl_1_bss_9F8)[i].unk_10 >> 2) & 1) || (((*(struct PadState (*)[])&lbl_1_bss_9F8)[i].unk_12 >> 2) & 1))) direction = 7;
            if (direction != -1) {
                s16 next = loc_4.entry[*(s16 *)(v3 + v4.value)][direction];
                if (next != -1) {
                    *(s16 *)(v3 + v4.value) = next;
                    fn_1_12F128(i);
                    fn_1_A2D84(0xA9010000);
                    lbl_801A66A8 = 0;
                }
            }
        }
    }
    movement = 0;
    for (j = 0; j < 4; j++) {
        if ((*(struct ControllerState (*)[])&lbl_1_bss_9C8)[j].unk_A != -1 &&
            __rlwnm(*(u32 *)((*(u8 (*)[])&lbl_1_bss_8B3A0) + 0x98), (j + 1) & 31, 31, 31)) {
            if (((*(struct PadState (*)[])&lbl_1_bss_9F8)[j].unk_8 >> 9) & 1) movement--;
            if ((((*(struct PadState (*)[])&lbl_1_bss_9F8)[j].unk_8 >> 8) & 1) || fn_1_12F228()) movement++;
            if ((((*(struct PadState (*)[])&lbl_1_bss_9F8)[j].unk_8 >> 8) & 1) || fn_1_12F228()) {
                fn_1_12F150(j, 1, 1);
            } else if (((*(struct PadState (*)[])&lbl_1_bss_9F8)[j].unk_8 >> 9) & 1) {
                fn_1_12F150(j, 1, 0);
            }
        }
    }
    state = (*(u8 (*)[])&lbl_1_bss_8B3A0);
    if (*(u32 *)(state + 0x94) & 0x200) {
        if (movement > 0) {
            *(s16 *)arg0 = *(s16 *)(v3 + v4.value);
            fn_1_A2D84(0xA9010100);
            switch (*(s16 *)arg0) {
            case 10: fn_1_A2D84(0xA9100300); break;
            case 9: fn_1_A2D84(0xA9100200); break;
            }
            fn_1_12F1E8(0);
        }
    } else if (movement > 0) {
        s16 value = *(s16 *)(v3 + v4.value);
        if (value != 0 || countControllers() >= 2) {
            *(s16 *)arg0 = value;
            fn_1_A2D84(0xA9010100);
            switch (*(s16 *)arg0) {
            case 10: fn_1_A2D84(0xA9100300); break;
            case 9: fn_1_A2D84(0xA9100200); break;
            }
            fn_1_12F1E8(0);
        }
    }
    if (movement < 0 &&
        ((*(u32 *)(state + 0x94) & 0x40000000) == 0 ||
         (*(u32 *)(state + 0x94) & 0x4000) != 0)) {
        fn_1_12F17C();
        *(u32 *)(state + 0x94) |= 0x04000000;
        fn_1_4BB0();
        fn_1_4A00(0, lbl_10_bss_4938C, (void *)lbl_10_bss_49388);
        lbl_10_bss_51744 = 0;
        fn_1_A2D84(0xA9010200);
        lbl_1_bss_6EAB4 |= 0x24;
    }
    switch (*(s16 *)arg0) {
    case 3:
        lbl_10_bss_14 = 15;
        fn_1_4A00(0, lbl_10_bss_4938C, (void *)lbl_10_bss_49388);
        lbl_10_bss_51744 = 0;
        break;
    case 4:
        *(u32 *)(state + 0x94) |= 0x08000000;
        *(u32 *)(state + 0x94) |= 0x00200000;
        fn_1_4A00(0, 60, (void *)lbl_10_bss_49388);
        lbl_10_bss_51744 = 0;
        lbl_1_bss_6EAB4 |= 0x2C;
        fn_1_A2A70(44, 60);
        break;
    case 6:
        *(u32 *)(state + 0x94) |= 0x08000000;
        *(u32 *)(state + 0x94) |= 0x00100000;
        fn_1_4A00(0, 60, (void *)lbl_10_bss_49388);
        lbl_10_bss_51744 = 0;
        lbl_1_bss_6EAB4 |= 0x2C;
        fn_1_A2A70(44, 60);
        break;
    case 5:
        *(u32 *)(state + 0x94) |= 0x08000000;
        *(u32 *)(state + 0x94) |= 0x00080000;
        fn_1_4A00(0, 60, (void *)lbl_10_bss_49388);
        lbl_10_bss_51744 = 0;
        lbl_1_bss_6EAB4 |= 0x2C;
        fn_1_A2A70(44, 60);
        break;
    case 7:
        *(u32 *)(state + 0x94) |= 0x08000000;
        *(u32 *)(state + 0x94) |= 0x80;
        fn_1_4A00(0, 60, (void *)lbl_10_bss_49388);
        lbl_10_bss_51744 = 0;
        lbl_1_bss_6EAB4 |= 0x2C;
        fn_1_A2A70(44, 60);
        break;
    case 8:
        *(u32 *)(state + 0x94) |= 0x08000000;
        *(u32 *)(state + 0x94) |= 0x40;
        fn_1_4A00(0, 60, (void *)lbl_10_bss_49388);
        lbl_10_bss_51744 = 0;
        lbl_1_bss_6EAB4 |= 0x2C;
        fn_1_A2A70(44, 60);
        break;
    case 9:
        if (((lbl_1_bss_9F8[lbl_1_bss_8B3A0.unk_9E].unk_2 >> 8) & 1) || !(u8)fn_1_D6680()) {
            fn_1_D66F4();
            lbl_10_bss_14 = (15);
        } else {
            lbl_10_bss_14 = (21);
        }
        fn_1_4A00(0, lbl_10_bss_4938C, (void *)lbl_10_bss_49388);
        lbl_10_bss_51744 = 0;
        break;
    case 10:
        lbl_10_bss_14 = 15;
        fn_1_4A00(0, lbl_10_bss_4938C, (void *)lbl_10_bss_49388);
        lbl_10_bss_51744 = 0;
        break;
    default:
        switch (*(s16 *)arg0) {
        case 0:
            fn_10_CFAC(1, 0, 30, 10);
            *(s16 *)((u8 *)arg0 + 4) = *(s16 *)((u8 *)arg0 + 4) < 2 ? 2 :
                (*(s16 *)((u8 *)arg0 + 4) > countControllers() ? countControllers() : *(s16 *)((u8 *)arg0 + 4));
            break;
        case 1:
        case 11:
            fn_10_CFAC(1, 0, 30, 6);
            break;
        case 2:
            fn_10_CFAC(1, 0, 30, 18);
            break;
        }
        break;
    }
}
/* fzgx:end fn_10_9788 */

/* fzgx:begin fn_10_AB98 */
static inline fn_10_AB98_s16 sel_sign(fn_10_AB98_s16 x) {
return x < 0 ? -1 : (x > 0);
}
static inline void sel_move_cursor(fn_10_AB98_fn_10_AB98_SelCursor *cursor, fn_10_AB98_s32 step) {
fn_10_AB98_s8 i;
fn_10_AB98_s32 blocked;
fn_10_AB98_s32 pos;
fn_10_AB98_s32 next;
fn_10_AB98_s16 count;
fn_10_AB98_s16 dir;
fn_10_AB98_s32 tmp_ra6;
if (cursor->unk_8C == 0) {
pos = cursor->unk_90;
pos = pos < 0 ? step : (pos > 110 ? 110 : pos);
if ((cursor->unk_94 & 2) != 0 && (fn_10_AB98_s8)(*(fn_10_AB98_u8 (*)[0x70])&(*(u8 (*)[0x70])&lbl_10_data_2B4))[pos] == 0) {
step = 1;
}
count = __abs((fn_10_AB98_s16)step);
dir = sel_sign(step);
while (count-- > 0) {
next = pos + dir;
pos = next > 110 ? 0 : (next < 0 ? 110 : next);
if ((cursor->unk_94 & 2) != 0) {
while ((fn_10_AB98_s8)(*(fn_10_AB98_u8 (*)[0x70])&(*(u8 (*)[0x70])&lbl_10_data_2B4))[pos] == 0) {
next = pos + dir;
pos = next > 110 ? 0 : (next < 0 ? 110 : next);
}
}
}
cursor->unk_8E = pos;
cursor->unk_90 = cursor->unk_8E;
} else {
i = step;
do {
blocked = 0;
next = cursor->unk_8E + step;
cursor->unk_8E = next > 5 ? blocked : (next < 0 ? 5 : next);
cursor->unk_90 = ((fn_10_AB98_s16)fn_1_12EF24( (s16)(cursor->unk_8C), (s16)(cursor->unk_8E)));
if (cursor->unk_90 == -1 && step == 0) {
step = 1;
}
if (cursor->unk_8C == 5) {
tmp_ra6 = cursor->unk_8E;
if ((tmp_ra6 == 5 && ((fn_10_AB98_s32)fn_1_F89E4(0)) == 0) ||
(cursor->unk_8E != 5 && ((fn_10_AB98_s32)fn_1_F89E4(cursor->unk_8E + 1)) == 0)) {
blocked = 1;
if (step == 0) {
step = blocked;
}
}
}
i++;
if (cursor->unk_90 != -1 && (fn_10_AB98_s8)(*(fn_10_AB98_u8 (*)[0x70])&(*(u8 (*)[0x70])&lbl_10_data_2B4))[cursor->unk_90] != 0 && blocked == 0) {
break;
}
} while (i < 6);
}
if ((*((struct fn_10_AB98_SelState *)&(*(fn_10_AB98_Obj_1_bss_8B3A0 *)&lbl_1_bss_8B3A0.unk_0))).value != 1) {
fn_10_C594();
}
if ((*((struct fn_10_AB98_SelState *)&(*(fn_10_AB98_Obj_1_bss_8B3A0 *)&lbl_1_bss_8B3A0.unk_0))).value != 1 && (cursor->unk_94 & 0x80000000) == 0) {
fn_1_7B2E8(cursor->unk_90);
}
}
void fn_10_AB98(fn_10_AB98_fn_10_AB98_SelCursor *cursor) {
sel_move_cursor(cursor, 0);
}
/* fzgx:end fn_10_AB98 */

/* fzgx:begin fn_10_BD64 */
#define SEL_MAX(x, y) ((x) > (y) ? (x) : (y))
void fn_10_BD64(SelState *self) {
    s32 value;

    switch (self->unk_0) {
    case 1:
    case 11:
        self->unk_4 = 1;
        value = 30;
        if (self->unk_94 & 0x2) {
            value = lbl_10_bss_4938E;
        }
        self->unk_6 = value;
        break;
    case 0:
        if (lbl_1_bss_8B3A0.unk_94 & 0x200) {
            self->unk_6 = SEL_MAX(1, SEL_MAX(self->unk_6, SEL_MAX(self->unk_4, 1)));
        } else {
            self->unk_6 = self->unk_4;
        }
        break;
    case 2:
        self->unk_4 = 1;
        self->unk_6 = 1;
        break;
    case 3:
        self->unk_4 = 1;
        self->unk_6 = 1;
        break;
    case 9:
        self->unk_6 = 30;
        self->unk_4 = 1;
        self->unk_8 = 1;
        break;
    case 10:
        self->unk_4 = 1;
        self->unk_6 = 1;
        self->unk_8 = 1;
        break;
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    default:
        break;
    }

    if (self->unk_4 <= 1) {
        self->unk_94 |= 0x20000000;
        return;
    }
    self->unk_94 &= 0xDFFFFFFF;
    if (self->unk_4 == 2) {
        self->unk_94 |= 0x00040000;
        return;
    }
    self->unk_94 &= ~0x00040000;
}
/* fzgx:end fn_10_BD64 */

/* fzgx:begin fn_10_BEF0 */
void fn_10_BEF0(SelState *state) {
}
/* fzgx:end fn_10_BEF0 */

/* fzgx:begin fn_10_BEF4 */
void fn_10_BEF4(SelState *state) {
}
/* fzgx:end fn_10_BEF4 */

/* fzgx:begin fn_10_BEF8 */
#define SEL_MAX(x, y) ((x) > (y) ? (x) : (y))
void fn_10_BEF8(fn_10_BEF8_SelState *state) {
    s32 value;

    switch (state->unk0) {
    case 1:
    case 11:
        state->field4 = 1;
        value = 30;
        if (state->flags & 0x2) {
            value = lbl_10_bss_4938E;
        }
        state->field6 = value;
        break;
    case 0:
        if ((*(fn_10_BEF8_SelGlobal *)&lbl_1_bss_8B3A0.unk_0).flags & 0x200) {
            state->field6 = SEL_MAX(1, SEL_MAX(state->field6, SEL_MAX(state->field4, 1)));
        } else {
            state->field6 = state->field4;
        }
        break;
    case 2:
        state->field4 = 1;
        state->field6 = 1;
        break;
    case 3:
        state->field4 = 1;
        state->field6 = 1;
        break;
    case 9:
        state->field6 = 30;
        state->field4 = 1;
        state->field8 = 1;
        break;
    case 10:
        state->field4 = 1;
        state->field6 = 1;
        state->field8 = 1;
        break;
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    default:
        break;
    }

    if (state->field4 <= 1) {
        state->flags |= 0x20000000;
        return;
    }
    state->flags &= 0xDFFFFFFF;
    if (state->field4 == 2) {
        state->flags |= 0x00040000;
        return;
    }
    state->flags &= ~0x00040000;
}
/* fzgx:end fn_10_BEF8 */

/* fzgx:begin fn_10_C084 */
#define SEL_MAX(x, y) ((x) > (y) ? (x) : (y))
void fn_10_C084(fn_10_C084_SelState *state) {
    int value;

    switch (state->value) {
    case 1:
    case 11:
        state->minimum = 1;
        value = 30;
        if (state->flags & 0x2) {
            value = *(signed char *)&(*(unsigned char *)(&lbl_10_bss_4938E));
        }
        state->maximum = value;
        break;
    case 0:
        if ((*(fn_10_C084_SelGlobal *)&lbl_1_bss_8B3A0.unk_0).flags & 0x200) {
            state->maximum = SEL_MAX(1, SEL_MAX(state->maximum, SEL_MAX(state->minimum, 1)));
        } else {
            state->maximum = state->minimum;
        }
        break;
    case 2:
        state->minimum = 1;
        state->maximum = 1;
        break;
    case 3:
        state->minimum = 1;
        state->maximum = 1;
        break;
    case 9:
        state->maximum = 30;
        state->minimum = 1;
        state->extra = 1;
        break;
    case 10:
        state->minimum = 1;
        state->maximum = 1;
        state->extra = 1;
        break;
    default:
        break;
    }

    if (state->minimum <= 1) {
        state->flags |= 0x20000000;
        return;
    }
    state->flags &= 0xDFFFFFFF;
    if (state->minimum == 2) {
        state->flags |= 0x00040000;
        return;
    }
    state->flags &= ~0x00040000;
}
/* fzgx:end fn_10_C084 */

/* fzgx:begin fn_10_C210 */
void fn_10_C210(fn_10_C210_SelOwner *owner, s16 index) {
    fn_10_C210_SelEntry *entry = (fn_10_C210_SelEntry *)owner->entries + (short)(index - 0xE);
    entry->value = 0;
    fn_80008BEC((unsigned char *)entry + GAME_LINK_SLOT_OFF, 0, 4 * GAME_LINK_SLOT_SIZE);
}
/* fzgx:end fn_10_C210 */

/* fzgx:begin fn_10_C258 */
s16 fn_10_C258(fn_10_C258_SelContext *self, s32 index) {
    return *(s16 *)(self->entries + (s16)(index - 14) * GAME_LINK_REC_SIZE + 0x14);
}
/* fzgx:end fn_10_C258 */

/* fzgx:begin fn_10_C274 */
void fn_10_C274(fn_10_C274_SelObject *object, int index) {
    index = (s16)(index - 0xe);
    *(s16 *)(object->entries + index * GAME_LINK_REC_SIZE + 0x14) += 1;
}
/* fzgx:end fn_10_C274 */

/* fzgx:begin fn_10_C298 */
void fn_10_C298(fn_10_C298_SelObject *self, int index) {
    s16 *value = (s16 *)(self->entries + (s16)(index - 0xe) * GAME_LINK_REC_SIZE + 0x14);
    (*value)--;
}
/* fzgx:end fn_10_C298 */

/* fzgx:begin fn_10_C2BC */
void fn_10_C2BC(void) {
    uptr value;

    value = ((uptr)fn_1_4630(lbl_801A6410, 0x20700, lbl_10_data_57C, 0x1766));
    lbl_10_bss_5565C = value;
    fn_1_130EE8(lbl_10_bss_49384, lbl_10_bss_49388);
    lbl_10_bss_14 = (-1);
}
/* fzgx:end fn_10_C2BC */

/* fzgx:begin fn_10_C49C */
void fn_10_C49C(void) {
    if (fn_1_1317B4() == 0) {
        if (fn_1_B7C5C() == 0) {
            fn_80008BA8((*(u32 (*)[74736])&(*((Obj_10_bss_3C0 *)&lbl_10_bss_3C0))), (void *)(lbl_10_bss_5565C), 0x20700);
            lbl_10_bss_4938F = 1;
        } else {
            lbl_10_bss_4938F = 0;
        }
    }
    if (fn_1_1317B4() == 1) {
        if (fn_1_B7C5C() == 0) {
            fn_80008BA8((*(u32 (*)[74736])&(*((Obj_10_bss_3C0 *)&lbl_10_bss_3C0))) + 0x81c0, (void *)(lbl_10_bss_5565C), 0x20700);
            (*(u8 (*)[16])&(*((Obj_10_bss_49390 *)&lbl_10_bss_49390)))[0] = 1;
        } else {
            (*(u8 (*)[16])&(*((Obj_10_bss_49390 *)&lbl_10_bss_49390)))[0] = 0;
        }
    }
    fn_1_131004();
    fn_1_46B4(lbl_801A6410, (void *)(lbl_10_bss_5565C), lbl_10_data_57C, 0x17a0);
}
/* fzgx:end fn_10_C49C */

/* fzgx:begin fn_10_C594 */
void fn_10_C594(void) {
    // The retail loop checks its continuation conditions before entering the body.
    goto check;
body:
    fn_1_451E4();
    fn_1_3308();
    fn_1_D3214();
    VIWaitForRetrace();
check:
    if (fn_1_467F4() != 0) {
        goto body; // Continue the irreducible retail loop.
    }
    if (fn_1_13018() != 0) {
        goto body; // Continue the irreducible retail loop.
    }
    fn_8006FDEC();
}
/* fzgx:end fn_10_C594 */

/* fzgx:begin fn_10_C5E0 */
void fn_10_C5E0(void **handle) {
    u32 level;

    level = fn_1_4404();
    if (*handle != (void *)-1) {
        fn_1_46B4(lbl_801A6410, *handle, lbl_10_data_57C, 0x181E);
        *handle = (void *)-1;
    }
    fn_80008E84(level);
}
/* fzgx:end fn_10_C5E0 */

/* fzgx:begin fn_10_C654 */
void fn_10_C654(u32 *value) {
    *value = fn_1_46C60();
}
/* fzgx:end fn_10_C654 */

/* fzgx:begin fn_10_C684 */
u32 fn_10_C684(void) {
    return lbl_10_bss_55668;
}
/* fzgx:end fn_10_C684 */

/* fzgx:begin fn_10_C694 */
u8 fn_10_C694(void) {
    return lbl_10_bss_5566C;
}
/* fzgx:end fn_10_C694 */

/* fzgx:begin fn_10_C6A4 */
void fn_10_C6A4(void) {
    MemcardRequest loc_8;
    if (fn_1_B7C00() != 0) return;
    if ((lbl_1_bss_7180C) != 0 && fn_1_B7E98(1) != 0) {
        if (__rlwnm(lbl_10_bss_55664, 5, 31, 31)) return;
        if (__rlwnm(lbl_10_bss_55664, 6, 31, 31)) return;
        if ((s32)lbl_10_bss_55664 == 0) {
            lbl_10_bss_55664 = lbl_10_bss_55664 | 0x80000000;
        } else {
            switch (__cntlzw(lbl_10_bss_55664)) {
            case 0:
                if (fn_1_B7C6C(1) == 0) {
                    lbl_10_bss_5566C = 1;
                    fn_80008BEC(&loc_8, 0, sizeof(loc_8));
                    loc_8.unk_0 = 1;
                    loc_8.unk_4 = 0xA004;
                    loc_8.unk_C = &lbl_1_bss_718E0;
                    fn_1_AA6D8(2, 4, &loc_8);
                    lbl_10_bss_55664 &= 0x7FFFFFFF;
                    lbl_10_bss_55664 |= 0x20000000;
                }
                break;
            case 2:
                lbl_10_bss_55668 = fn_1_B7CD4();
                fn_1_F79C8();
                if (fn_1_B7C5C() == 0) {
                    fn_80008BEC(&loc_8, 0, sizeof(loc_8));
                    loc_8.unk_0 = 3;
                    loc_8.unk_4 = 0xA004;
                    loc_8.unk_C = (u8 *)&(*(u32 (*)[74736])&(*((Obj_10_bss_3C0 *)&lbl_10_bss_3C0))) + 0x20700;
                    fn_1_AA6D8(2, 4, &loc_8);
                    lbl_10_bss_55664 &= 0xDFFFFFFF;
                    lbl_10_bss_55664 |= 0x10000000;
                }
                break;
            case 3:
                lbl_10_bss_55664 = lbl_10_bss_55664 & 0xEFFFFFFF;
                lbl_10_bss_55664 |= 0x08000000;
                break;
            }
        }
    } else {
        lbl_10_bss_55664 = 0;
        lbl_10_bss_5566C = 0;
        lbl_10_bss_55664 |= 0x80000000;
        fn_80008BEC(&(*(u32 (*)[74736])&(*((Obj_10_bss_3C0 *)&lbl_10_bss_3C0))), 0, 0x40E00);
        lbl_10_bss_55668 = 0;
        fn_1_B7F24();
    }
}
/* fzgx:end fn_10_C6A4 */

/* fzgx:begin fn_10_C8A8 */
void fn_10_C8A8(void) {
    fn_1_4A00(1, 0xf, (void *)lbl_10_bss_49388);
    fn_1_12F1E8(0x1e0);
}
/* fzgx:end fn_10_C8A8 */

/* fzgx:begin fn_10_C8E4 */
void fn_10_C8E4(void) {
    if (lbl_1_bss_7180C == 0) {
        fn_10_CEC4((*(u32 (*)[4])&lbl_10_bss_55670)[0]);
    } else if (fn_1_B7E98(1) == 0) {
        fn_10_CEC4((*(u32 (*)[4])&lbl_10_bss_55670)[0]);
    } else {
        lbl_1_bss_96A = 0x1c;
    }
}
/* fzgx:end fn_10_C8E4 */

/* fzgx:begin fn_10_C954 */
void fn_10_C954(void) {
}
/* fzgx:end fn_10_C954 */

/* fzgx:begin fn_10_C958 */
void fn_10_C958(void) {
    MemcardRequest data;

    fn_80008BEC(&data, 0, sizeof(data));
    data.unk_0 = 1;
    data.unk_4 = 0x2004;
    data.unk_C = &lbl_1_bss_718E0;
    fn_1_AA6D8(2, 4, &data);
}
/* fzgx:end fn_10_C958 */

/* fzgx:begin fn_10_C9B0 */
void fn_10_C9B0(void) {
    if (!fn_1_B7C00()) {
        if (!fn_1_B7C5C()) {
            fn_1_F79C8();
        }
        lbl_1_bss_96A = 0x1d;
    }
}
/* fzgx:end fn_10_C9B0 */

/* fzgx:begin fn_10_C9F4 */
void fn_10_C9F4(void) {
}
/* fzgx:end fn_10_C9F4 */

/* fzgx:begin fn_10_C9F8 */
void fn_10_C9F8(void) {
    MemcardRequest local;

    fn_80008BEC(&local, 0, sizeof(local));
    local.unk_0 = 3;
    local.unk_4 = 0x2004;
    local.unk_C = (u8 *)(*(u32 (*)[74736])&(*((Obj_10_bss_3C0 *)&lbl_10_bss_3C0))) + 0x20700;
    fn_1_AA6D8(2, 1, &local);
}
/* fzgx:end fn_10_C9F8 */

/* fzgx:begin fn_10_CA58 */
void fn_10_CA58(void) {
    if (!fn_1_B7C00()) {
        fn_10_CEC4((*(u32 (*)[4])&lbl_10_bss_55670)[0]);
    }
}
/* fzgx:end fn_10_CA58 */

/* fzgx:begin fn_10_CA90 */
void fn_10_CA90(void) {
}
/* fzgx:end fn_10_CA90 */

/* fzgx:begin fn_10_CB20 */
void fn_10_CB20(void) {
    u32 flags;
    s32 ready;
    s16 i;
    u8 idx;

    if (lbl_10_bss_14 == -1) {
        fn_1_4C10();
    }
    flags = lbl_1_bss_8B3A0.unk_140;
    if ((flags & 0x80000000) != 0 && (flags & 0x40000000) == 0 && (lbl_1_bss_8B3A0.unk_94 & 8) == 0) {
        ready = 1;
    } else if (fn_1_4C10() != 0) {
        ready = 1;
    } else {
        ready = 0;
    }
    if (ready != 0) {
        return;
    }
    if (lbl_10_bss_14 != -1) {
        lbl_1_bss_96A = lbl_10_bss_14;
        lbl_10_bss_14 = -1;
        return;
    }
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_9C8[i].unk_a != -1 && __rlwnm(lbl_1_bss_8B3A0.unk_98, (i + 1) & 31, 31, 31) &&
            ((lbl_1_bss_9F8[lbl_1_bss_8B3A0.unk_9E].unk_8 >> 8) & 1)) {
            fn_1_12F150(i, 2, 1);
        }
    }
    if ((lbl_1_bss_9F8[lbl_1_bss_8B3A0.unk_9E].unk_8 >> 8) & 1) {
        fn_1_12F1E8(0);
    }
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_9C8[i].unk_a != -1 && __rlwnm(lbl_1_bss_8B3A0.unk_98, (i + 1) & 31, 31, 31) &&
            ((lbl_1_bss_9F8[lbl_1_bss_8B3A0.unk_9E].unk_8 >> 12) & 1)) {
            fn_1_12F150(i, 2, 1);
        }
    }
    idx = lbl_1_bss_8B3A0.unk_9E;
    if (((lbl_1_bss_9F8[idx].unk_8 >> 12) & 1) || fn_1_12F228() != 0) {
        lbl_10_bss_14 = 25;
        fn_1_12F1E8(0);
        fn_1_4A00(0, lbl_10_bss_4938C, (void *)lbl_10_bss_49388);
        lbl_10_bss_51744 = 0;
        if (lbl_10_bss_14 == 14) {
            lbl_1_bss_6EAB4 |= 0x24;
        }
    }
}
/* fzgx:end fn_10_CB20 */

/* fzgx:begin fn_10_CD90 */
void fn_10_CD90(void) {
    if (lbl_10_bss_51740 != -1) {
        fn_1_435C(lbl_10_bss_49388);
        fn_1_426C(lbl_10_bss_51740);
        lbl_10_bss_51740 = -1;
    }
}
/* fzgx:end fn_10_CD90 */

/* fzgx:begin fn_10_CE5C */
void fn_10_CE5C(void) {
    lbl_1_bss_96A = 0xf;
}
/* fzgx:end fn_10_CE5C */

/* fzgx:begin fn_10_CE6C */
void fn_10_CE6C(void) {
    if ((lbl_10_bss_51740) != -1) {
        fn_1_435C(lbl_10_bss_49388);
        fn_1_426C(lbl_10_bss_51740);
        lbl_10_bss_51740 = (-1);
    }
}
/* fzgx:end fn_10_CE6C */

/* fzgx:begin fn_10_CEC4 */
void fn_10_CEC4(u32 flags) {
    u32 shift;
    u16 value;

    shift = 1;
    if (__rlwnm(flags, shift, 31, 31)) {
        value = 0x17;
    } else {
        shift = 2;
        if (__rlwnm(flags, shift, 31, 31)) {
            value = 0x19;
        } else {
            shift = 3;
            if (__rlwnm(flags, shift, 31, 31)) {
                value = 0x15;
            } else {
                shift = 4;
                if (__rlwnm(flags, shift, 31, 31) ||
                    (shift = 5, __rlwnm(flags, shift, 31, 31))) {
                    value = 0x0e;
                } else {
                    value = 0x17;
                }
            }
        }
    }
    lbl_1_bss_96A = value;
}
/* fzgx:end fn_10_CEC4 */

/* fzgx:begin fn_10_CF30 */
void fn_10_CF30(u32 shift) {
    (*(u32 (*)[4])&lbl_10_bss_55670)[0] |= (1u << 31) >> shift;
}
/* fzgx:end fn_10_CF30 */

/* fzgx:begin fn_10_CF50 */
void fn_10_CF50(void) {
    SelScene *scene = lbl_10_data_908;

    scene += lbl_1_bss_962 - 0xd;

    lbl_1_bss_71688 = scene->main;
    lbl_1_bss_7168C = scene->disp;
    scene->init();
}
/* fzgx:end fn_10_CF50 */

/* fzgx:begin fn_10_CFAC */
void fn_10_CFAC(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    lbl_1_bss_8B3A0.unk_140 = 0;
    lbl_1_bss_8B3A0.unk_140 |= 0x80000000;
    lbl_1_bss_8B3A0.unk_140 |= arg3;
    lbl_1_bss_8B3A0.unk_144 = arg0;
    lbl_1_bss_8B3A0.unk_146 = arg1;
    lbl_1_bss_8B3A0.unk_148 = arg2;
}
/* fzgx:end fn_10_CFAC */

/* fzgx:begin fn_10_CFDC */
void fn_10_CFDC(void) {
    SelState *state = &lbl_1_bss_8B3A0;

    if ((state->unk_140 & 0x80000000u) == 0) {
        return;
    }

    state->unk_146 += state->unk_144;
    do {
        if (state->unk_144 > 0) {
            if (state->unk_146 >= state->unk_148) {
                break;
            }
        }
        if (state->unk_144 >= 0) {
            return;
        }
        if (state->unk_146 > lbl_1_bss_8B3A0.unk_148) {
            return;
        }
    } while (0);
    state->unk_140 = 0;
}
#undef PLAYER
#undef PLAYER_DATA_SIZE
#undef SCAN_PLAYERS
#undef MAY_CANCEL
#undef MAY_CANCEL_G
#undef SEL
#undef CLAMP
#undef PADW
#undef WRAP
#undef SEL_MAX
/* fzgx:end fn_10_CFDC */
