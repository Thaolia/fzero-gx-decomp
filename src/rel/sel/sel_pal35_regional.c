/* PAL (GFZP01) code-only regional fragments of rel/sel/sel.c: the USA blocks of the functions whose PAL retail code is the same. The TU's data is a static section
   scaffold (its objects in retail order; tentative .bss objects get a first-access primer in .fzgxpool; fzgx_gap_* objects stand for the strings and literals the
   other functions of the TU put between them), so that MWCC addresses it off one base register per section as in the whole TU. poolfix retargets the base and
   every scaffold object to the PAL retail symbol and empties the data sections: the data stays the retail one. Symbol names are PAL's. USA does not build this file. */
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
static char *lbl_10_data_200[45] = {
    "NON", "MASTER RECV", "MASTER SEND", "SLAVE SEND", "SLAVE RECV", "INIT", "TEST", "TESTEND", "SETUP",
    "SETUP_DONE", "SETUP_COUNTER", "SETUP_CNT_DONE", "UNLINK", "COIN", "ENTRY_WAIT", "CHALLENGER",
    "CHALLENGER_OK", "ENTRY", "ENTRY_OK", "SINGLECHECK", "SINGLECHECK_OK", "COURSE", "COURSE_OK", "COURSE_DATA",
    "COURSE_DATA_OK", "MACHINE", "MACHINE_OK", "CONFIG", "CONFIG_OK", "COUNTERADJUST", "LINKWAIT", "LINKWAITOK",
    "LINKSEL", "LINKDELIVERYSTART", "LINKDELIVERY", "LINKDELIVERYOK", "LINKSELOK", "COURSEVIEW", "COURSEVIEW_OK",
    "LINKREQ", "LINKSTANDBY", "LINKOK", "LINK", "PAUSE", "ERROR"
};
s8 lbl_10_data_2B4[0x70] = {
    0, 1, 0, 1, 0, 1, 0, 1, 1, 1, 1, 1, 0, 1, 1, 1,
    1, 1, 0, 0, 0, 1, 0, 0, 1, 1, 1, 1, 1, 1, 0, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};
s16 lbl_10_data_324[114] = {
    -1, -1, -1, -1, 41, 31, 32, 6, 2, 5, 4, 1,
    33, 34, 45, -1, -1, -1, -1, -1, -1, -1, -1, 42,
    3, 7, 8, 9, 0, 10, 11, 12, 13, 46, -1, -1,
    -1, -1, -1, -1, -1, -1, 43, 14, 15, 16, 17, 18,
    19, 20, 21, 22, 47, -1, -1, -1, -1, -1, -1, -1,
    -1, 44, 35, 36, 23, 24, 25, 26, 27, 37, 38, 48,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, 54, 55, 39,
    28, 29, 30, 40, 56, 57, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1
};
s16 lbl_10_data_408[38] = {
    49, -1, 2, -1, 5, -1, 36, -1, 32, -1, 33, -1,
    34, -1, 31, -1, 46, -1, 48, -1, 6, -1, 4, -1,
    40, -1, 39, -1, 35, -1, 37, -1, 38, -1, 45, -1,
    47, -1
};
s16 lbl_10_data_454 = 1;
s16 lbl_10_data_456 = 1;
s16 lbl_10_data_458 = 1;
s16 lbl_10_data_45A = 4;
u32 lbl_10_data_45C = 0x40000000;
/* button sequences, ended by 0xFFFFFFFF: fn_1_15BCDC reads them as u32 command words (kind << 24, buttons << 4,
   controller in the low nibble), so each word is a FZGX_U8_QUAD */
u8 lbl_10_data_460[48] = {
    FZGX_U8_QUAD(0x02, 0x00, 0x04, 0x01), FZGX_U8_QUAD(0x01, 0x00, 0x08, 0x01), FZGX_U8_QUAD(0x01, 0x00, 0x02, 0x01), FZGX_U8_QUAD(0x01, 0x00, 0x00, 0x11),
    FZGX_U8_QUAD(0x01, 0x00, 0x02, 0x01), FZGX_U8_QUAD(0x01, 0x00, 0x10, 0x01), FZGX_U8_QUAD(0x01, 0x00, 0x40, 0x01), FZGX_U8_QUAD(0x01, 0x00, 0x02, 0x01),
    FZGX_U8_QUAD(0x01, 0x00, 0x20, 0x01), FZGX_U8_QUAD(0x01, 0x00, 0x08, 0x01), FZGX_U8_QUAD(0x01, 0x00, 0x00, 0x11), FZGX_U8_QUAD(0xFF, 0xFF, 0xFF, 0xFF)
};
u8 lbl_10_data_490[48] = {
    FZGX_U8_QUAD(0x02, 0x00, 0x00, 0x11), FZGX_U8_QUAD(0x01, 0x00, 0x04, 0x01), FZGX_U8_QUAD(0x01, 0x00, 0x02, 0x01), FZGX_U8_QUAD(0x01, 0x00, 0x04, 0x01),
    FZGX_U8_QUAD(0x01, 0x00, 0x02, 0x01), FZGX_U8_QUAD(0x01, 0x00, 0x10, 0x01), FZGX_U8_QUAD(0x01, 0x00, 0x04, 0x01), FZGX_U8_QUAD(0x01, 0x00, 0x80, 0x01),
    FZGX_U8_QUAD(0x01, 0x00, 0x02, 0x01), FZGX_U8_QUAD(0x01, 0x00, 0x08, 0x01), FZGX_U8_QUAD(0x01, 0x00, 0x10, 0x01), FZGX_U8_QUAD(0xFF, 0xFF, 0xFF, 0xFF)
};
u8 lbl_10_data_4C0[48] = {
    FZGX_U8_QUAD(0x02, 0x00, 0x08, 0x01), FZGX_U8_QUAD(0x01, 0x00, 0x00, 0x11), FZGX_U8_QUAD(0x01, 0x00, 0x02, 0x01), FZGX_U8_QUAD(0x01, 0x00, 0x20, 0x01),
    FZGX_U8_QUAD(0x01, 0x00, 0x04, 0x01), FZGX_U8_QUAD(0x01, 0x00, 0x40, 0x01), FZGX_U8_QUAD(0x01, 0x00, 0x02, 0x01), FZGX_U8_QUAD(0x01, 0x00, 0x00, 0x11),
    FZGX_U8_QUAD(0x01, 0x00, 0x40, 0x01), FZGX_U8_QUAD(0x01, 0x00, 0x04, 0x01), FZGX_U8_QUAD(0x01, 0x00, 0x02, 0x01), FZGX_U8_QUAD(0xFF, 0xFF, 0xFF, 0xFF)
};
u8 lbl_10_data_4F0[36] = {
    FZGX_U8_QUAD(0x01, 0x00, 0x10, 0x03), FZGX_U8_QUAD(0x01, 0x00, 0x02, 0x03), FZGX_U8_QUAD(0x01, 0x00, 0x00, 0x13), FZGX_U8_QUAD(0x01, 0x00, 0x20, 0x03),
    FZGX_U8_QUAD(0x01, 0x00, 0x08, 0x03), FZGX_U8_QUAD(0x01, 0x00, 0x08, 0x03), FZGX_U8_QUAD(0x01, 0x00, 0x40, 0x03), FZGX_U8_QUAD(0x01, 0x00, 0x40, 0x03),
    FZGX_U8_QUAD(0xFF, 0xFF, 0xFF, 0xFF)
};
u8 lbl_10_data_514[36] = {
    FZGX_U8_QUAD(0x01, 0x00, 0x40, 0x03), FZGX_U8_QUAD(0x01, 0x00, 0x04, 0x03), FZGX_U8_QUAD(0x01, 0x00, 0x08, 0x03), FZGX_U8_QUAD(0x01, 0x00, 0x40, 0x03),
    FZGX_U8_QUAD(0x01, 0x00, 0x00, 0x13), FZGX_U8_QUAD(0x01, 0x00, 0x02, 0x03), FZGX_U8_QUAD(0x01, 0x00, 0x80, 0x03), FZGX_U8_QUAD(0x01, 0x00, 0x10, 0x03),
    FZGX_U8_QUAD(0xFF, 0xFF, 0xFF, 0xFF)
};
u8 *lbl_10_data_538[5] = {
    lbl_10_data_460, lbl_10_data_490, lbl_10_data_4C0, lbl_10_data_4F0, lbl_10_data_514
};
struct {
    u32 count;
    u8 **sequences;
} lbl_10_data_54C = { 5, lbl_10_data_538 };
s16 lbl_10_data_554[4] = { 6, 2, 5, 4 };
s16 lbl_10_data_55C[4] = { 6, 2, 5, 4 };
s32 lbl_10_data_564[2] = { -1, -1 };
char *lbl_10_data_574 = "CAR_SEL"; /* heap handle: fn_10_C5E0, queued through fn_1_46B44, frees the heap and writes -1 here */
void *volatile lbl_10_data_578 = (void *)-1;
char lbl_10_data_57C[] = "sel.c";
char lbl_10_data_584[] = "Wrong CarMap col row\n"; /* ---- .bss ---- */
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
const u8 fzgx_gap_lbl_10_rodata_4[4] = {1};  /* stands for the strings / literals the other functions of the TU put here */
const f32 lbl_10_rodata_4[8] = {0.0f, 320.0f, 240.0f, 1e-5f, 1e-4f, 0.5f, 480.0f, 2.0f};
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
static inline s32 fn_10_5230_rand(void);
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
static inline u16 fn_10_7A10_input(s16 port);
static inline s32 fn_10_7A10_busy(void);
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
u8 fzgx_gap_lbl_10_data_7B0[532] = {1};  /* stands for the strings / literals the other functions of the TU put here */
s32 lbl_10_data_7B0 = -1;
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
u8 fzgx_gap_lbl_10_data_908[340] = {1};  /* stands for the strings / literals the other functions of the TU put here */
SelScene lbl_10_data_908[] = {
    { "SMD_SEL_TOP", fn_1_12B4, fn_1_12FC, fn_1_1300 },
    { "SMD_SEL_MODE", fn_10_12D8, fn_10_1544, fn_10_1F28 },
    { "SMD_SEL_COURSE", fn_10_1F9C, fn_10_21EC, fn_10_3268 },
    { "SMD_SEL_MACHINE", fn_10_3350, fn_10_3F54, fn_10_436C },
    { "SMD_SEL_COM", fn_10_5148, fn_10_51BC, fn_10_51CC },
    { "SMD_SEL_CONFIG", fn_10_5230, fn_10_6518, fn_10_7130 },
    { "SMD_SEL_MAGCARD", fn_10_7320, fn_10_73AC, fn_10_757C },
    { "SMD_SEL_CUST_LOAD", fn_10_C2BC, fn_10_C328, fn_10_C49C },
    { "SMD_SEL_CHALLNGER_STANDBY", fn_10_8538, fn_10_8600, fn_10_8800 },
    { "SMD_SEL_CHALLNGER_WAIT", fn_10_8870, fn_10_8930, fn_10_8AAC },
    { "SMD_SEL_MAGCARD_BUY", fn_10_7FC0, fn_10_804C, fn_10_82BC },
    { "SMD_SEL_MAG_NAME_INPUT", fn_10_8314, fn_10_83C0, fn_10_84DC },
    { "SMD_SEL_MAGCARD_DATA", fn_10_75D4, fn_10_7A10, fn_10_7E84 },
    { "SMD_SEL_CAUTION", fn_10_8B0C, fn_10_8BB8, fn_10_8D90 },
    { "SMD_SEL_MEMCARD_CHECK", fn_10_C8A8, fn_10_C8E4, fn_10_C954 },
    { "SMD_SEL_GAMEDATA_LOAD", fn_10_C958, fn_10_C9B0, fn_10_C9F4 },
    { "SMD_SEL_CUSTDATA_LOAD", fn_10_C9F8, fn_10_CA58, fn_10_CA90 },
    { "SMD_SEL_MAGCARD_SUCCEED", fn_10_CA94, fn_10_CB20, fn_10_CD90 },
    { "SMD_SEL_CARD_ALL", fn_10_8DFC, fn_10_8F0C, fn_10_9154 },
    { "SMD_SEL_SINGLECHECK", fn_10_CDE8, fn_10_CE5C, fn_10_CE6C },
    { "SMD_SEL_RECORD", fn_10_4790, fn_10_4838, fn_10_4A84 },
    { "SMD_SEL_START_YOUR_ENGINE", fn_10_4568, fn_10_4600, fn_10_472C },
    { "SMD_SEL_BOTTOM", fn_1_12B4, fn_1_12FC, fn_1_1300 },
};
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
/* .bss objects in retail address order */
#pragma section RX ".fzgxpool"
void *lbl_10_bss_0 = 0;
void *lbl_10_bss_4 = 0;
s16 lbl_10_bss_8 = 0;
s16 lbl_10_bss_A = 0;
s8 lbl_10_bss_C = 0;
u32 lbl_10_bss_10 = 0;
s32 lbl_10_bss_14 = 0;
s16 lbl_10_bss_18 = 0;
s16 lbl_10_bss_1A = 0;
SelCell lbl_10_bss_1C[6][19];
u8 lbl_10_bss_3C0[0x48FC0] __attribute__((aligned(32)));
Car *lbl_10_bss_49380;
uptr lbl_10_bss_49384;
uptr lbl_10_bss_49388;
s16 lbl_10_bss_4938C;
s8 lbl_10_bss_4938E;
u8 lbl_10_bss_4938F;
u8 lbl_10_bss_49390[0x10];
u8 lbl_10_bss_493A0[9 * sizeof(StaticDispSet)];
u8 lbl_10_bss_4EEC0[4 * sizeof(StaticDispSet)];
s32 lbl_10_bss_51740;
u32 lbl_10_bss_51744;
__declspec(section ".fzgxpool") static void fzgx_bss_layout_0(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&lbl_10_bss_1C;
    s = *(u8 *)&lbl_10_bss_3C0;
    s = *(u8 *)&lbl_10_bss_49380;
    s = *(u8 *)&lbl_10_bss_49384;
    s = *(u8 *)&lbl_10_bss_49388;
    s = *(u8 *)&lbl_10_bss_4938C;
    s = *(u8 *)&lbl_10_bss_4938E;
    s = *(u8 *)&lbl_10_bss_4938F;
    s = *(u8 *)&lbl_10_bss_49390;
    s = *(u8 *)&lbl_10_bss_493A0;
    s = *(u8 *)&lbl_10_bss_4EEC0;
    s = *(u8 *)&lbl_10_bss_51740;
    s = *(u8 *)&lbl_10_bss_51744;
}
s32 lbl_10_bss_51748 = 0;
s16 lbl_10_bss_5174C = 0;
u16 lbl_10_bss_5174E;
u8 lbl_10_bss_51750;
u16 lbl_10_bss_51752;
u8 lbl_10_bss_51754;
s32 lbl_10_bss_51758[4];
Pair lbl_10_bss_51768[4];
#if FZGX_RETAIL_LAYOUT
u8 lbl_10_bss_51788[0x64];
u8 lbl_10_bss_517EC[0x190];
u8 lbl_10_bss_5197C[0x190];
#else
/* Panel records are 0x68 bytes where pointers are 8 bytes wide (fn_1_8D3F8 reads the buffer pointer). */
CarPanel lbl_10_bss_51788[1];
CarPanel lbl_10_bss_517EC[4];
CarPanel lbl_10_bss_5197C[4];
#endif
s32 lbl_10_bss_51B0C;
s32 lbl_10_bss_51B10;
fn_10_5230_Desc lbl_10_bss_51B14;
#if FZGX_RETAIL_LAYOUT
u8 lbl_10_bss_51B7C[0x1380];
u8 lbl_10_bss_52EFC[0x2700];
#else
u8 lbl_10_bss_51B7C[4 * FZGX_ROB_SIZE] __attribute__((aligned(8)));
u8 lbl_10_bss_52EFC[8 * FZGX_ROB_SIZE] __attribute__((aligned(8)));
#endif
s32 lbl_10_bss_555FC;
u8 lbl_10_bss_55600;
u8 lbl_10_bss_55601;
u32 lbl_10_bss_55604;
s16 lbl_10_bss_55608;
fn_10_B2C8_Slot lbl_10_bss_5560C[4];
uptr lbl_10_bss_5565C;
s32 lbl_10_bss_55660;
__declspec(section ".fzgxpool") static void fzgx_bss_layout_1(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&lbl_10_bss_5174E;
    s = *(u8 *)&lbl_10_bss_51750;
    s = *(u8 *)&lbl_10_bss_51752;
    s = *(u8 *)&lbl_10_bss_51754;
    s = *(u8 *)&lbl_10_bss_51758;
    s = *(u8 *)&lbl_10_bss_51768;
    s = *(u8 *)&lbl_10_bss_51788;
    s = *(u8 *)&lbl_10_bss_517EC;
    s = *(u8 *)&lbl_10_bss_5197C;
    s = *(u8 *)&lbl_10_bss_51B0C;
    s = *(u8 *)&lbl_10_bss_51B10;
    s = *(u8 *)&lbl_10_bss_51B14;
    s = *(u8 *)&lbl_10_bss_51B7C;
    s = *(u8 *)&lbl_10_bss_52EFC;
    s = *(u8 *)&lbl_10_bss_555FC;
    s = *(u8 *)&lbl_10_bss_55600;
    s = *(u8 *)&lbl_10_bss_55601;
    s = *(u8 *)&lbl_10_bss_55604;
    s = *(u8 *)&lbl_10_bss_55608;
    s = *(u8 *)&lbl_10_bss_5560C;
    s = *(u8 *)&lbl_10_bss_5565C;
    s = *(u8 *)&lbl_10_bss_55660;
}
u32 lbl_10_bss_55664 = 0;
u32 lbl_10_bss_55668;
u8 lbl_10_bss_5566C;
Obj_10_bss_55670 lbl_10_bss_55670;
__declspec(section ".fzgxpool") static void fzgx_bss_layout_2(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&lbl_10_bss_55668;
    s = *(u8 *)&lbl_10_bss_5566C;
    s = *(u8 *)&lbl_10_bss_55670;
}

/* fzgx:begin fn_10_0 */
s16 fn_10_0(s16 *first, s16 *second, s16 third, u32 fourth) {
    return fn_1_152970(second, first, third, fourth, lbl_10_bss_1C[0], lbl_10_bss_1A, lbl_10_bss_18);
}
/* fzgx:end fn_10_0 */

/* fzgx:begin fn_10_1F9C */
#ifndef SOFDEC_ADXT_H
#define SOFDEC_ADXT_H
#ifndef LAYOUT_CHECK_H
#endif
#endif
void fn_10_1F9C(void) {

    SelState *st;
    SelState *st2;
    s32 v;

    fn_1_435C( lbl_10_bss_49388);
    lbl_10_bss_51740 = fn_1_3F8C( ("SelCourseDisp"), fn_10_F57C, (0), 8);
    fn_1_4A00(1, lbl_10_bss_4938C, (void *)lbl_10_bss_49388);
    lbl_10_bss_51744 = 0;
    if (lbl_1_bss_8B3A0.unk_0 == 2 || lbl_1_bss_8B3A0.unk_0 == 10) {
        fn_1_EB29C();
    }
    st = &lbl_1_bss_8B3A0;
    if (st->unk_94 & 0x40000000) {
        st->unk_8C = 6;
    } else {
        while (!fn_10_A7DC(st->unk_8C)) {
            v = st->unk_8C + 1;
            st->unk_8C = v > 10 ? 0 : (v < 0 ? 10 : v);
        }
    }
    st2 = &lbl_1_bss_8B3A0;
    if (st2->unk_8C == 5) {
        while ((st2->unk_8E == 5 && !fn_1_F89E4(0)) ||
               (st2->unk_8E != 5 && !fn_1_F89E4(st2->unk_8E + 1))) {
            v = st2->unk_8E + 1;
            st2->unk_8E = v > 5 ? 0 : (v < 0 ? 5 : v);
        }
    }
    if (st->unk_94 & 0x40000000) {
        st2->unk_8C = 6;
    }
    fn_10_AB98( (fn_10_AB98_fn_10_AB98_SelCursor *)&lbl_1_bss_8B3A0);
    if (lbl_1_bss_8B3A0.unk_0 != 1) {
        fn_1_46A60();
        fn_1_159440(3, 0);
    }
    lbl_10_bss_14 = -1;
    fn_1_12F1E8(0x2D0);
    lbl_1_bss_8B3A0.unk_A4->unk_19 = 0;
    lbl_10_bss_5174E = 0;
    lbl_10_bss_51750 = 0;
    lbl_10_bss_51752 = 0;
    lbl_1_bss_8B3A0.unk_A4->unk_1A = 0;
    lbl_1_bss_8B3A0.unk_129 = 1;
    lbl_1_bss_8CA24 = 0;
    lbl_1_bss_8B5F0 = 0;
    lbl_1_bss_8B5F1 = 0;
    lbl_10_bss_51754 = 1;
    fn_1_A176C( (ADXTHandle *)((*(ADXTHandle * * (*)[])&lbl_1_bss_6EAD0)[0][0]), 0x2D);
    lbl_10_bss_5174C = 0;
}
/* fzgx:end fn_10_1F9C */

/* fzgx:begin fn_10_3B44 */
void fn_10_3B44(void) {
    s16 i;
    s16 row;
    s16 col;
    fn_10_3B44_SelEnt *e;

    for (i = 0x29; i <= 0x30; i++) {
        s16 idx;

        fn_1_152970(&row, &col, i, 0, (SelCell *)((SelFnEntry *)(*(u32 (*)[233])&lbl_10_bss_1C)),
                    lbl_10_bss_1A, lbl_10_bss_18);
        idx = i - 0x29;
        ((fn_10_3B44_SelSlot (*)[19])(*(u32 (*)[233])&lbl_10_bss_1C))[row][col].flags |= 0x20000000;
        e = (fn_10_3B44_SelEnt *)((u8 *)(*(u32 (*)[74736])&(*((Obj_10_bss_3C0 *)&lbl_10_bss_3C0))) + idx * 0x81C0);
        if (e->unk_0 & 0x80000000) {
            e->unk_5 = i;
            ((fn_10_3B44_SelSlot (*)[19])(*(u32 (*)[233])&lbl_10_bss_1C))[row][col].flags &= ~0x40000000;
        }
    }
}
/* fzgx:end fn_10_3B44 */

/* fzgx:begin fn_10_3C14 */
void fn_10_3C14(void) {
    u8 *flags;
    s16 slot_y;
    s16 slot_x;

    if (lbl_1_bss_8B3A0.unk_94 & 0x20000000) {
        return;
    }
    fn_1_152970(&slot_y, &slot_x, 0x36, 0, lbl_10_bss_1C[0], lbl_10_bss_1A, lbl_10_bss_18);
    flags = (u8 *)&lbl_10_bss_1C[0][0].flags;
    *(u32 *)(flags + slot_y * 0x98 + slot_x * 8) |= 0x10000000;
    fn_1_152970(&slot_y, &slot_x, 0x37, 0, lbl_10_bss_1C[0], lbl_10_bss_1A, lbl_10_bss_18);
    *(u32 *)(flags + slot_y * 0x98 + slot_x * 8) |= 0x10000000;
    fn_1_152970(&slot_y, &slot_x, 0x38, 0, lbl_10_bss_1C[0], lbl_10_bss_1A, lbl_10_bss_18);
    *(u32 *)(flags + slot_y * 0x98 + slot_x * 8) |= 0x10000000;
    fn_1_152970(&slot_y, &slot_x, 0x39, 0, lbl_10_bss_1C[0], lbl_10_bss_1A, lbl_10_bss_18);
    *(u32 *)(flags + slot_y * 0x98 + slot_x * 8) |= 0x10000000;
}
/* fzgx:end fn_10_3C14 */

/* fzgx:begin fn_10_3F54 */
void fn_10_3F54(void) {
s16 final_selector;
u8 * upper;
SelState *gs;
s16 selector;
struct { s16 value; } pressed;
s16 count;
s16 i;
int skip;
s32 next;
s16 status;
u32 mask;
    u8 lab_t1;
s32 tmp_ra6;


if (lbl_10_bss_14 == -1) {
fn_1_4C10();
}
if ((lbl_1_bss_8B3A0.unk_140 & 0x80000000) && !(lbl_1_bss_8B3A0.unk_140 & 0x40000000) &&
!(lbl_1_bss_8B3A0.unk_94 & 8)) {
skip = 1;
} else if (fn_1_4C10() != 0) {
skip = 1;
} else {
skip = 0;
}
if (skip) {
return;
}
if (((s32)lbl_10_bss_14) != -1) {
lbl_1_bss_96A = lbl_10_bss_14;
lbl_10_bss_14 = (-1);
if ((lbl_10_bss_51B0C) != -1) {
lbl_10_bss_51B0C = -1;
lbl_1_bss_8CA26 = !lbl_1_bss_8CA26;
}
return;
}
status = fn_10_B2C8( (fn_10_B2C8_Obj_1_bss_8B3A0 *)(&lbl_1_bss_8B3A0));
gs = &lbl_1_bss_8B3A0;
if (!(gs->unk_94 & 0x40000000)) {
pressed.value = 0;
if (lbl_1_bss_7180C == 1 && fn_1_B7E98(0) == 1) {
pressed.value |= 1;
}
if (lbl_1_bss_7180C == 1 && fn_1_B7E98(1) == 1) {
pressed.value |= 2;
}
lbl_10_bss_A = pressed.value - lbl_10_bss_8;
if (pressed.value != 0) {
lbl_10_bss_A = pressed.value ;
if (gs->unk_94 & 0x400) {
fn_1_A2D84(0xA9010100);
lbl_10_bss_14 = (20);
fn_1_1280(1);
fn_10_2323C();
fn_1_FDFF4();
lbl_10_bss_8 = pressed.value ;
if (lbl_10_bss_C == 0) {
fn_1_46BFC();
lbl_10_bss_C = 1;
fn_1_46B44((void (*)(void *))fn_10_C5E0, (void *)&lbl_10_data_578);
}
} else if (status == 0) {
count = 0;
for (i = 0; i < 4; i++) {
if ((*(Entry9C8 (*)[])&lbl_1_bss_9C8)[i].unk_A != -1 &&
__rlwnm(lbl_1_bss_8B3A0.unk_98, (i + 1) & 31, 31, 31)) {
if (((*(Entry9F8 (*)[])&lbl_1_bss_9F8)[i].unk_0 >> 11) & 1) {
count++;
}
if (((*(Entry9F8 (*)[])&lbl_1_bss_9F8)[i].unk_0 >> 11) & 1) {
fn_1_12F150(i, 2, 1);
}
}
}
if (count != 0) {
fn_1_A2D84(0xA9010100);
fn_10_2323C();
fn_1_FDFF4();
lbl_10_bss_14 = (20);
fn_1_1280(1);
lbl_10_bss_8 = pressed.value ;
if (lbl_10_bss_C == 0) {
fn_1_46BFC();
lbl_10_bss_C = 1;
fn_1_46B44((void (*)(void *))fn_10_C5E0, (void *)&lbl_10_data_578);
}
return;
}
}
}
if ((lbl_10_bss_14) != -1) {
return;
}
}
if (status == 0) {
lbl_10_bss_51B10 = 90;
}
if (status == 1) {
if (lbl_10_bss_51B10 -- > 0) {
return;
}
next = 18;
if (gs->unk_94 & 0x400000) {
next = 34;
}
selector = lbl_10_bss_4938C ;
lbl_10_bss_14 = next;
fn_1_4A00(0, selector, ((void *)lbl_10_bss_49388));
lbl_10_bss_51744 = (0);
fn_1_12F17C();
if (lbl_1_bss_8B3A0.unk_0 == 1) {
lbl_1_bss_6EAB4 |= 0x24;
}
} else if (status == -1) {
tmp_ra6 = gs->unk_94;
if (tmp_ra6 & 0x2000000) {
gs->unk_94 |= 0x4000000;
}
lbl_10_bss_14 = (15);
selector = lbl_10_bss_4938C ;
lab_t1 = selector;
fn_1_4A00(0, lab_t1, ((void *)lbl_10_bss_49388));
lbl_10_bss_51744 = (0);
fn_1_12F17C();
} else if (status == 2) {
if (90.0 == lbl_10_bss_51B10) {
lbl_10_bss_14 = (16);
final_selector = lbl_10_bss_4938C ;
fn_1_4A00(0, final_selector, ((void *)lbl_10_bss_49388));
lbl_10_bss_51744 = (0);
fn_1_12F17C();
lbl_10_bss_51B0C = 1;
}
}
}
/* fzgx:end fn_10_3F54 */

/* fzgx:begin fn_10_4568 */
void fn_10_4568(void) {
    fn_1_435C( (lbl_10_bss_49388));
    lbl_10_bss_51740 = (fn_1_3F8C( ((*(char (*)[18])&"SelStartYourEngineDisp")), fn_10_21E30, (0), 8));
    fn_1_4A00(1, lbl_10_bss_4938C, ((void *)lbl_10_bss_49388));
    lbl_10_bss_51744 = 0;
    lbl_10_bss_14 = (-1);
    fn_1_47F74(0x8b);
    fn_1_47F74(0xa1);
    fn_1_34E08();
}
/* fzgx:end fn_10_4568 */

/* fzgx:begin fn_10_4790 */
void fn_10_4790(void) {
    fn_1_435C(lbl_10_bss_49388);
    lbl_10_bss_51740 = (fn_1_3F8C("SelRecordDisp", fn_10_2228C, 0, 8));
    fn_1_4A00(1, lbl_10_bss_4938C, (void *)lbl_10_bss_49388);
    lbl_10_bss_51744 = 0;
    lbl_10_bss_14 = (-1);
    fn_10_25E1C();
    fn_1_15BB34((*(u8 (*)[8])&lbl_10_data_54C));
    ((u8 *)lbl_1_bss_8B3A0.unk_A4)[0x22] = 0;
}
/* fzgx:end fn_10_4790 */

/* fzgx:begin fn_10_5148 */
void fn_10_5148(void) {
    fn_1_435C(lbl_10_bss_49388);
    lbl_10_bss_51740 = fn_1_3F8C("SelComDisp", fn_10_13D64, 0, 8);
    fn_1_4A00(1, lbl_10_bss_4938C, (void *)lbl_10_bss_49388);
    lbl_10_bss_51744 = 0;
}
/* fzgx:end fn_10_5148 */

/* fzgx:begin fn_10_5230 */
static inline s32 fn_10_5230_rand(void) {
    lbl_801A63C0 = lbl_801A63C0 * 0x676A4B6B + 0x33CB;
    return (lbl_801A63C0 >> 16) & 0x7FFF;
}
void fn_10_5230(void) {
    SelState *gs;
    SelState *gs2;
    fn_10_5230_Desc *desc;
    fn_10_5230_Entry *entries;
    fn_10_5230_Record records[4];
    u32 heap;
    u32 size;
    s16 shift;
    s16 i;
    u8 j;
    u8 selector;
    u8 index;
    fn_10_5230_Entry *entry;

    fn_10_C594();
    if (lbl_1_bss_8B3A0.unk_4 == 0) {
        entries = (fn_10_5230_Entry *)&lbl_1_bss_8B3A0;
        lbl_1_bss_8B3A0.unk_94 |= 0x08000000;
        entries[0].unk_E = -1;
        entries[1].unk_E = -1;
        entries[2].unk_E = -1;
        entries[3].unk_E = -1;
        entries[lbl_1_bss_8B3A0.unk_9E].unk_E = 6;
    }
    gs = &lbl_1_bss_8B3A0;
    if (gs->unk_94 & 0x40000000) {
        index = gs->unk_9E;
        entry = (fn_10_5230_Entry *)gs + index;
        if (entry->unk_E == 0x31 || entry->unk_E < 0x29) {
            shift = fn_10_5230_rand() & 3;
            ((fn_10_5230_Entry *)&lbl_1_bss_8B3A0)[index].unk_14 = 1 << shift;
            fn_1_12B4EC(fn_1_8623C(), shift);
        }
    }
    if (!(gs->unk_94 & 0x02000000)) {
        fn_80008BA8(records, lbl_1_bss_718C0 + 0xE, sizeof(records));
        for (i = 0; i < 4; i++) {
            if (((fn_10_5230_Entry *)&lbl_1_bss_8B3A0)[i].unk_E == records[i].unk_2) {
                ((fn_10_5230_Entry *)&lbl_1_bss_8B3A0)[i].unk_14 = records[i].unk_8;
            }
        }
    } else {
        ((fn_10_5230_Entry *)&lbl_1_bss_8B3A0)[0].unk_14 = 1;
    }
    gs2 = &lbl_1_bss_8B3A0;
    desc = &lbl_10_bss_51B14;
    desc->unk_4 = lbl_10_bss_51B7C;
    desc->unk_8 = lbl_10_bss_52EFC;
    desc->unk_C = (void *)lbl_10_bss_49380;
    desc->unk_10 = lbl_10_bss_493A0;
    desc->unk_1C = (GameLinkSlot *)((u8 *)gs2->unk_A4 + (lbl_1_bss_962 - 14) * GAME_LINK_REC_SIZE + GAME_LINK_SLOT_OFF);
    desc->unk_14 = lbl_10_data_454;
    desc->unk_16 = lbl_10_data_45A;
    desc->unk_18 = lbl_10_data_45C;
    desc->unk_20 = (u8 *)lbl_10_bss_517EC;
    desc->unk_24 = (*(u8 (*)[0x198])&lbl_10_bss_5197C);
    desc->unk_2C = 8;
    desc->unk_28 = 8;
    desc->unk_30 = 0xF0000000;
    desc->unk_34 = 1;
    desc->unk_60 = 1;
    fn_1_12B120((u8 *)desc, ((void *)lbl_10_bss_49384), ((void *)lbl_10_bss_49388),
                (*(s32 (*)[4])&lbl_10_bss_51758), (*(u8 (*)[0x20])&lbl_10_bss_51768),
                &lbl_10_bss_51740);
    selector = lbl_10_bss_4938C;
    lbl_10_bss_14 = (-1);
    fn_1_4A00(1, selector, ((void *)lbl_10_bss_49388));
    lbl_10_bss_51744 = 0;
    gs2->unk_A4->unk_19 = 0;
    if (gs->unk_94 & 0x40000000) {
        fn_1_13F81C();
        fn_1_13F948();
        fn_10_3DE0(fn_1_8623C(), (fn_10_3DE0_SelEntry *)(fn_1_36AD0()), 1);
    } else if (lbl_1_bss_8B3A0.unk_0 == 3 || lbl_1_bss_8B3A0.unk_0 == 2) {
        fn_1_13F948();
        fn_1_13F81C();
        fn_10_3DE0(0, (fn_10_3DE0_SelEntry *)(fn_1_36AD0()), 1);
        fn_1_FE004();
    } else if (lbl_1_bss_8B3A0.unk_0 == 0) {
        fn_1_13F948();
        fn_1_13F81C();
        for (j = 0; j < 4; j++) {
            fn_10_3DE0(j, (fn_10_3DE0_SelEntry *)(fn_1_36AD0()), 1);
        }
        fn_1_FE004();
    }
    heap = fn_1_4404();
    size = fn_800090A4(lbl_801A6410) - 0x10000;
    lbl_10_data_578 = (void *)fn_1_45D0(lbl_801A6410, size, lbl_10_data_57C, 0xC60);
    fn_1_46BA0(lbl_10_data_578, size);
    if (gs->unk_94 & 0x02000000) {
        s32 kinds[10] = {0, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2A, 0x2B, 0x2C, 0x2D};

        fn_1_46A60();
        fn_1_46B44((void (*)(void *))fn_10_C654, (&(*((fn_10_5230_lbl_1_bss_8B5F4 *)&lbl_1_bss_8B5F4)).unk_0));
        fn_1_7B084(kinds[(*((s8 *)&lbl_1_bss_9C))], 1);
        fn_1_9A958(kinds[(*((s8 *)&lbl_1_bss_9C))], 1);
        fn_1_46B44((void (*)(void *))fn_10_C654, (&(*((fn_10_5230_lbl_1_bss_8B5F4 *)&lbl_1_bss_8B5F4)).unk_4));
        /* fzgx-allow: S2 retail reads unk_4 again off a fresh base after the call */
        (*((fn_10_5230_lbl_1_bss_8B5F4 *)&lbl_1_bss_8B5F4)).unk_8 = ((fn_10_5230_lbl_1_bss_8B5F4 *)&(*((fn_10_5230_lbl_1_bss_8B5F4 *)&lbl_1_bss_8B5F4)))->unk_4;
        fn_1_46EA8(1);
        fn_1_4100C();
        fn_1_41104(2);
        fn_1_47E54(0xBA);
        fn_1_47E54(0xBB);
        fn_1_8001C();
        fn_1_47E54(0x94);
        fn_1_46EA8(0);
        fn_1_46B44((void (*)(void *))fn_10_C654, (&(*((fn_10_5230_lbl_1_bss_8B5F4 *)&lbl_1_bss_8B5F4)).unk_C));
    } else {
        fn_1_46A8C((*((fn_10_5230_lbl_1_bss_8B5F4 *)&lbl_1_bss_8B5F4)).unk_0);
        gs = &lbl_1_bss_8B3A0;
        fn_1_7B084(gs->unk_90, 1);
        fn_1_9A958(gs->unk_90, 1);
        fn_1_46B44((void (*)(void *))fn_10_C654, (&(*((fn_10_5230_lbl_1_bss_8B5F4 *)&lbl_1_bss_8B5F4)).unk_4));
        /* fzgx-allow: S2 retail reads unk_4 again off a fresh base after the call */
        (*((fn_10_5230_lbl_1_bss_8B5F4 *)&lbl_1_bss_8B5F4)).unk_8 = ((fn_10_5230_lbl_1_bss_8B5F4 *)&(*((fn_10_5230_lbl_1_bss_8B5F4 *)&lbl_1_bss_8B5F4)))->unk_4;
        fn_1_4100C();
        fn_1_41104(2);
        fn_1_47E54(0xBB);
        fn_1_46B44((void (*)(void *))fn_10_C654, (&(*((fn_10_5230_lbl_1_bss_8B5F4 *)&lbl_1_bss_8B5F4)).unk_C));
    }
    fn_1_46BFC();
    lbl_10_bss_C = (1);
    fn_1_46B44((void (*)(void *))fn_10_C5E0, (void *)&lbl_10_data_578);
    fn_80008E84(heap);
}
/* fzgx:end fn_10_5230 */

/* fzgx:begin fn_10_7130 */
void fn_10_7130(void) {
    struct { fn_10_7130_SelEntry *value; } entry;
    s16 value;
    s32 offset;
    s32 off;
    u32 flags;
    s16 i;

    fn_10_C594();
    fn_10_C084( (fn_10_C084_SelState *)(&(*(fn_10_7130_SelGlobals *)&lbl_1_bss_8B3A0.unk_0)));
    i = 0;
    entry.value = (fn_10_7130_SelEntry *)&(*(fn_10_7130_SelGlobals *)&lbl_1_bss_8B3A0.unk_0);
    offset = 0;
    while (i < 4) {
        value = entry.value->value;
        if (value < 0 || value > 0x28) {
            u8 *p = fn_1_36AD0() + offset;
            flags = *(u32 *)p;
            if ((flags & 0x80000000) == 0)
                goto skip; /* skip this entry: shared loop tail advances to the next one */
            if (lbl_1_bss_96A == 0x10)
                *(u32 *)p = flags & 0x3fffffff;
            if ((*(u32 *)p & 0x40000000) != 0)
                goto skip; /* skip this entry: shared loop tail advances to the next one */
            value = ((p)[0x81a0]);
        }
        off = value * (s32)sizeof(Car);
        if ((lbl_10_data_45A) !=
            (s16)((lbl_10_data_45A) +
                  *(s16 *)((u8 *)((uptr)lbl_10_bss_49380) + off + (uptr)&((Car *)0)->cv) % 4)) {
            fn_800713E0(
                *(void **)((u8 *)((uptr)lbl_10_bss_49380) + off +
                         (lbl_10_data_454) * sizeof(CarLod) + (uptr)&((Car *)0)->lods[0].info),
                *(void **)((u8 *)((uptr)lbl_10_bss_49380) + off +
                         lbl_10_data_45A % 4 * sizeof(void *) + (uptr)&((Car *)0)->tex[0]));
            fn_1_8019C(*(void **)((u8 *)((uptr)lbl_10_bss_49380) + off +
                                (lbl_10_data_454) * sizeof(CarLod) + (uptr)&((Car *)0)->lods[0].info));
            *(s16 *)((u8 *)((uptr)lbl_10_bss_49380) + off + (uptr)&((Car *)0)->cv) =
                lbl_10_data_45A;
        }
skip:
        offset += 0x81c0;
        i++;
        entry.value = (fn_10_7130_SelEntry *)((u8 *)entry.value + 0x20);
    }
    fn_1_12B3F8((*(u8 (*)[0x14])&lbl_10_bss_51B14),
                (void *)lbl_10_bss_49384,
                (void *)lbl_10_bss_49388,
                (s32 *)(*(u8 (*)[0x10])&lbl_10_bss_51758),
                (*(u8 (*)[0x20])&lbl_10_bss_51768),
                &lbl_10_bss_51740);
    {
        fn_1_12C6BC(((fn_10_6518_Desc *)&lbl_10_bss_51B14)->unk_10);
    }
    if (((*(fn_10_7130_SelGlobals *)&lbl_1_bss_8B3A0.unk_0).flags_94 & 0x40000000) != 0) {
        fn_1_13F8C4();
        fn_1_13F9F0();
    } else {
        value = (*(fn_10_7130_SelGlobals *)&lbl_1_bss_8B3A0.unk_0).state;
        if ((u16)(value - 2) <= 1 || value == 0) {
            fn_1_FDFF4();
            fn_1_13F9F0();
            fn_1_13F8C4();
        }
    }
}
/* fzgx:end fn_10_7130 */

/* fzgx:begin fn_10_7320 */
void fn_10_7320(void) {
    fn_1_4A00(1, lbl_10_bss_4938C, ((void *)lbl_10_bss_49388));
    lbl_10_bss_51744 = 0;
    fn_1_435C( (lbl_10_bss_49388));
    lbl_10_bss_51740 = (fn_1_3F8C( ((*(char (*)[18])&"SelMagCardCheckDisp")), fn_10_1B658, (0), 8));
    fn_1_12F1E8(480);
    lbl_10_bss_14 = (-1);
}
/* fzgx:end fn_10_7320 */

/* fzgx:begin fn_10_7A10 */
#include "game/pad.h"
static inline u16 fn_10_7A10_input(s16 port) {
    return ((SelInput *)((u8 *)&lbl_1_bss_9F8 + port * 0x14))->unk_8;
}
static inline s32 fn_10_7A10_busy(void) {
    u32 flags = lbl_1_bss_8B3A0.unk_140;

    if ((flags & (1U << 31)) && !(flags & 0x40000000) && !(lbl_1_bss_8B3A0.unk_94 & 8)) {
        return 1;
    }
    if (fn_1_4C10() != 0) {
        return 1;
    }
    return 0;
}
void fn_10_7A10(void) {
    s16 count;
    s16 index;
    s32 done;
    s16 row;
    SelState *gs;
    s16 player;
    s16 i;
    s16 j;
    s16 k;
    s16 n;

    index = lbl_1_bss_8B3A0.unk_9E;
    count = 0;
    row = fn_10_C258( (fn_10_C258_SelContext *)&lbl_1_bss_8B3A0, lbl_1_bss_962);
    done = 0;
    if (lbl_801A66C0 == 0x78) {
        fn_1_A2D84(0xA9122000);
    }
    gs = &lbl_1_bss_8B3A0;
    if (!(gs->unk_94 & (1U << 31))) {
        player = index;
        fn_1_8F62C((*(u8 (*)[4][ROB_SZ])&lbl_10_bss_51B7C)[player]);
        for (i = 0; i < (s16)fn_1_12CB04(lbl_1_bss_8B3A0.players[player].car);
             i++) {
            fn_1_8F62C((*(u8 (*)[4][2][ROB_SZ])&lbl_10_bss_52EFC)[player][i]);
        }
    }
    if (lbl_10_bss_14 == -1) {
        fn_1_4C10();
    }
    if (fn_10_7A10_busy()) {
        return;
    }
    if (((s32)lbl_10_bss_14) != -1) {
        s32 v = lbl_10_bss_14;

        lbl_10_bss_14 = (-1);
        lbl_1_bss_96A = v;
        return;
    }
    if (lbl_10_bss_555FC == 1) {
        switch (row) {
        case 0:
            for (j = 0; j < 4; j++) {
                if ((*(fn_10_7A10_Pad (*)[4])&lbl_1_bss_9C8)[j].unk_a == -1) {
                    continue;
                }
                if (__rlwnm(((fn_10_7A10_State *)&lbl_1_bss_8B3A0)->unk_98, (j + 1) & 31, 31, 31) == 0) {
                    continue;
                }
                if (PAD_BIT(fn_10_7A10_input(index), 8)) {
                    count++;
                }
                if (PAD_BIT(fn_10_7A10_input(index), 8)) {
                    fn_1_12F150(j, 0, 1);
                }
            }
            if (count != 0 || (0x1E0 - (fn_1_12F258())) > 0xF0 || fn_1_12F228() != 0) {
                fn_10_C274( (fn_10_C274_SelObject *)&lbl_1_bss_8B3A0, lbl_1_bss_962);
                fn_1_12F150(index, 0, 1);
            }
            break;
        case 1:
            for (k = 0; k < 4; k++) {
                if ((*(fn_10_7A10_Pad (*)[4])&lbl_1_bss_9C8)[k].unk_a == -1) {
                    continue;
                }
                if (__rlwnm(((fn_10_7A10_State *)&lbl_1_bss_8B3A0)->unk_98, (k + 1) & 31, 31, 31) == 0) {
                    continue;
                }
                if (PAD_BIT(fn_10_7A10_input(index), 8)) {
                    count++;
                }
                if (PAD_BIT(fn_10_7A10_input(index), 8)) {
                    fn_1_12F150(k, 0, 1);
                    fn_1_12F17C();
                }
            }
            if (count != 0 || fn_1_12F228() != 0) {
                fn_10_C274( (fn_10_C274_SelObject *)&lbl_1_bss_8B3A0, lbl_1_bss_962);
                done = 1;
            }
            break;
        }
    } else {
        for (n = 0; n < 4; n++) {
            if ((*(fn_10_7A10_Pad (*)[4])&lbl_1_bss_9C8)[n].unk_a == -1) {
                continue;
            }
            if (__rlwnm(((fn_10_7A10_State *)&lbl_1_bss_8B3A0)->unk_98, (n + 1) & 31, 31, 31) == 0) {
                continue;
            }
            if (PAD_BIT(fn_10_7A10_input(index), 8)) {
                count++;
            }
            if (PAD_BIT(fn_10_7A10_input(index), 8)) {
                fn_1_12F150(n, 0, 1);
                fn_1_12F17C();
            }
        }
        if (count != 0 || fn_1_12F228() != 0) {
            done = 1;
        }
    }
    if (done == 1) {
        lbl_10_bss_14 = ((gs->unk_94 & 0x2000) ? 0x15 : 0xE);
        fn_1_12F1E8(0);
        fn_1_4A00(0, lbl_10_bss_4938C, ((void *)lbl_10_bss_49388));
        lbl_10_bss_51744 = 0;
        lbl_1_bss_6EAB4 |= 0x24;
        lbl_1_bss_8B3A0.unk_129 = 0;
    }
}
/* fzgx:end fn_10_7A10 */

/* fzgx:begin fn_10_7FC0 */
void fn_10_7FC0(void) {
    fn_1_435C( (lbl_10_bss_49388));
    lbl_10_bss_51740 = (fn_1_3F8C( ((*(char (*)[18])&"SelMagCardBuyDisp")), fn_10_1B65C, (0), 8));
    fn_1_12F1E8(480);
    fn_1_4A00(1, lbl_10_bss_4938C, ((void *)lbl_10_bss_49388));
    lbl_10_bss_51744 = 0;
    lbl_10_bss_14 = (-1);
}
/* fzgx:end fn_10_7FC0 */

/* fzgx:begin fn_10_8314 */
void fn_10_8314(void) {
    fn_1_435C(lbl_10_bss_49388);
    lbl_10_bss_51740 = fn_1_3F8C("SelMagNameInputDisp", fn_10_1B664, 0, 8);
    fn_1_12F1E8(3600);
    fn_1_4A00(1, lbl_10_bss_4938C, (void *)lbl_10_bss_49388);
    lbl_10_bss_51744 = 0;
    lbl_10_bss_14 = -1;
    lbl_1_bss_8B3A0.unk_129 = 1;
    fn_10_25610(lbl_10_bss_49384, lbl_10_bss_49388, lbl_1_bss_8B3A0.unk_9E);
}
/* fzgx:end fn_10_8314 */

/* fzgx:begin fn_10_8538 */
void fn_10_8538(void) {
    fn_1_435C(lbl_10_bss_49388);
    lbl_10_bss_51740 = fn_1_3F8C("SelChallengerStandbyDisp", fn_10_1B684, 0, 8);
    fn_1_4A00(1, lbl_10_bss_4938C, (void *)lbl_10_bss_49388);
    lbl_10_bss_51744 = 0;
    fn_1_12F1E8(900);
    lbl_1_bss_8B3A0.unk_A4->unk_19 = 0;
    lbl_10_bss_14 = -1;
    fn_1_A176C(lbl_1_bss_6EAD0->a, 0x1F);
    lbl_10_bss_55600 = 180;
    lbl_10_bss_55601 = 0;
}
/* fzgx:end fn_10_8538 */

/* fzgx:begin fn_10_8600 */
void fn_10_8600(void) {
    u8 result;
    s32 ready;
    u8 *obj;

    if (lbl_10_bss_14 == -1) {
        fn_1_4C10();
    }

    if (((*((GlobalSel *)&lbl_1_bss_8B3A0)).flags140 & 0x80000000) != 0 &&
        ((*((GlobalSel *)&lbl_1_bss_8B3A0)).flags140 & 0x40000000) == 0 &&
        ((*((GlobalSel *)&lbl_1_bss_8B3A0)).flags94 & 8) == 0) {
        ready = 1;
    } else {
        if (fn_1_4C10() != 0) {
            ready = 1;
        } else {
            ready = 0;
        }
    }

    if (ready == 0) {
        if (((s32)lbl_10_bss_14) != -1) {
            s16 value = lbl_10_bss_14;
            lbl_10_bss_14 = (-1);
            lbl_1_bss_96A = value;
        } else {
            result = fn_1_D6688();
            if (result != 0 || lbl_10_bss_55600 < 0xb4) {
                if (lbl_10_bss_55600 != 0) {
                    lbl_10_bss_55600--;
                }
            }
            if (fn_1_12F258() == 0x12c) {
                fn_1_A2D84(0xA9122100u);
            }
            if (fn_1_12F228() != 0) {
                lbl_10_bss_55601 = 1;
                obj = (*((GlobalSel *)&lbl_1_bss_8B3A0)).object;
                obj[0x19] = 1;
                if (result == 0) {
                    if (lbl_10_bss_55600 != 0) {
                        return;
                    }
                }
                if (fn_10_8780() != 0) {
                    lbl_10_bss_14 = (0xf);
                    fn_1_4A00(0, lbl_10_bss_4938C, (void *)lbl_10_bss_49388);
                    lbl_10_bss_51744 = 0;
                    lbl_1_bss_6EAB4 |= 0x24;
                }
            }
        }
    }
}
/* fzgx:end fn_10_8600 */

/* fzgx:begin fn_10_8870 */
void fn_10_8870(void) {
    s32 lab_t0;

    fn_1_435C(lbl_10_bss_49388);
    lbl_10_bss_51740 = fn_1_3F8C("SelChallengerWaitDisp", fn_10_1B6A8, 0, 8);
    fn_1_4A00(1, lbl_10_bss_4938C, ((void *)lbl_10_bss_49388));
    lbl_10_bss_51744 = (0);
    lab_t0 = 0x384;
    fn_1_12F1E8(lab_t0);
    ((*(SelCtl *)&lbl_1_bss_8B3A0.unk_0).unk_a4)[0x19] = 0;
    lbl_10_bss_14 = (-1);
    fn_1_A176C( (Sig_ADXT_Stop_ADXTHandle *)(*(*(Sig_ADXT_Stop_ADXTHandle ** *)((u32 * *)&lbl_1_bss_6EAD0))), 0x1f);
    fn_1_47F74(2);
}
/* fzgx:end fn_10_8870 */

/* fzgx:begin fn_10_8B0C */
void fn_10_8B0C(void) {
    fn_1_435C(lbl_10_bss_49388);
    lbl_10_bss_51740 = (fn_1_3F8C("SelCautionDisp", fn_10_1B2F4, 0, 8));
    fn_1_4A00(1, lbl_10_bss_4938C, (void *)lbl_10_bss_49388);
    lbl_10_bss_51744 = 0;
    lbl_10_bss_14 = (-1);
    fn_1_12F1E8(0x1e0);
    (*(fn_10_8B0C_SelGlobal *)&lbl_1_bss_8B3A0.unk_0).flags |= 0x800;
    fn_1_A2D84(0xa9121500);
}
/* fzgx:end fn_10_8B0C */

/* fzgx:begin fn_10_C328 */
void fn_10_C328(void) {
    s32 v;
    s16 dir;

    if (fn_1_1310E0() != 0) {
        return;
    }

    if (lbl_10_bss_14 == -1) {
        fn_1_4C10();
    }

    {
        s32 ok;
        if ((lbl_1_bss_8B3A0.unk_140 & 0x80000000)
            && !(lbl_1_bss_8B3A0.unk_140 & 0x40000000)
            && !(lbl_1_bss_8B3A0.unk_94 & 0x8)) {
            ok = 1;
        } else if (fn_1_4C10() != 0) {
            ok = 1;
        } else {
            ok = 0;
        }
        if (ok != 0) {
            return;
        }
    }

    v = lbl_10_bss_14;
    if (v != -1) {
        lbl_10_bss_14 = (-1);
        lbl_1_bss_96A = v;
        return;
    }

    if (lbl_10_bss_55660 != 0) {
        s16 a = lbl_10_bss_A;
        lbl_10_bss_55660 = 0;
        if (a != 0) {
            lbl_10_bss_14 = (0x14);
            fn_1_1280(1);
        } else {
            lbl_10_bss_14 = (0x10);
            fn_1_4A00(0, lbl_10_bss_4938C, (void *)lbl_10_bss_49388);
            lbl_10_bss_51744 = 0;
        }
        fn_1_12F10C((*(u32 (*)[74736])&(*(u32 (*)[74736])&lbl_10_bss_3C0)));
    } else {
        s16 a = lbl_10_bss_A;
        lbl_10_bss_55660 = 1;
        dir = 4;
        if (a & 1) {
            lbl_10_bss_A = a & ~1;
            dir = 0;
        } else if (a & 2) {
            lbl_10_bss_A = a & ~2;
            dir = 1;
        }
        fn_1_131084((void *)lbl_10_bss_5565C, dir);
    }
}
/* fzgx:end fn_10_C328 */

/* fzgx:begin fn_10_CA94 */
void fn_10_CA94(void) {
    fn_1_435C( (lbl_10_bss_49388));
    lbl_10_bss_51740 = (fn_1_3F8C( ((*(char (*)[18])&"SelMagCardSucceedDisp")), fn_10_1B660, (0), 8));
    fn_1_12F1E8(480);
    fn_1_4A00(1, lbl_10_bss_4938C, ((void *)lbl_10_bss_49388));
    lbl_10_bss_51744 = 0;
    lbl_10_bss_14 = (-1);
}
/* fzgx:end fn_10_CA94 */

/* fzgx:begin fn_10_CDE8 */
void fn_10_CDE8(void) {
    fn_1_435C(lbl_10_bss_49388);
    lbl_10_bss_51740 = fn_1_3F8C("SelSinglecheckDisp", fn_10_13E18, 0, 8);
    fn_1_4A00(1, lbl_10_bss_4938C, (void *)lbl_10_bss_49388);
    lbl_10_bss_51744 = 0;
}
/* fzgx:end fn_10_CDE8 */
