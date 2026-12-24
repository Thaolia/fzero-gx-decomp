#include "version.h"
#include "types.h"
#include "fzgx_endian.h"
#include "fzgx_numconv.h"
#include "rel/main_rel/game_task.h"
#include "game/main_rel/car_types.h"
#include "dolphin/types.h"
#include "game/pad.h"
#include "rel/main_rel/globals.h"
#define lbl_1_bss_8E428 sel_h_lbl_1_bss_8E428
#define lbl_1_data_42198 sel_h_lbl_1_data_42198
#define lbl_1_data_42478 sel_h_lbl_1_data_42478
#define lbl_1_data_4247C sel_h_lbl_1_data_4247C
#define lbl_1_data_42488 sel_h_lbl_1_data_42488
#define lbl_1_data_4244C sel_h_lbl_1_data_4244C
#define lbl_1_data_424CC sel_h_lbl_1_data_424CC
#define lbl_1_data_42808 sel_h_lbl_1_data_42808
#define lbl_1_data_42810 sel_h_lbl_1_data_42810
#define lbl_1_data_424A0 sel_h_lbl_1_data_424A0
#define lbl_1_data_42570 sel_h_lbl_1_data_42570
#define lbl_1_data_424AC sel_h_lbl_1_data_424AC
#define lbl_1_data_42480 sel_h_lbl_1_data_42480
#define lbl_1_data_422B0 sel_h_lbl_1_data_422B0
#define lbl_1_data_425C8 sel_h_lbl_1_data_425C8
#define lbl_1_data_425D8 sel_h_lbl_1_data_425D8
#include "rel/main_rel/sel_static_disp.h"
#include "rel/main_rel/static_disp_record.h"
#include "rel/main_rel/sel_static_disp_bss.h"
#undef lbl_1_bss_8E428
#undef lbl_1_data_42198
#undef lbl_1_data_42478
#undef lbl_1_data_4247C
#undef lbl_1_data_42488
#undef lbl_1_data_4244C
#undef lbl_1_data_424CC
#undef lbl_1_data_42808
#undef lbl_1_data_42810
#undef lbl_1_data_424A0
#undef lbl_1_data_42570
#undef lbl_1_data_424AC
#undef lbl_1_data_42480
#undef lbl_1_data_422B0
#undef lbl_1_data_425C8
#undef lbl_1_data_425D8
#ifndef __MWERKS__
/* sel_static_disp_bss.h: the objects 0x8E51D..0x8E594 are members of lbl_1_bss_8E518 */
#include "rel/main_rel/sel_static_disp_bss.h"
#define lbl_1_bss_8E51D (lbl_1_bss_8E518.unk_8E51D)
#define lbl_1_bss_8E520 (lbl_1_bss_8E518.unk_8E520)
#define lbl_1_bss_8E524 (lbl_1_bss_8E518.unk_8E524)
#define lbl_1_bss_8E528 (lbl_1_bss_8E518.unk_8E528)
#define lbl_1_bss_8E52C (lbl_1_bss_8E518.unk_8E52C)
#define lbl_1_bss_8E548 (lbl_1_bss_8E518.unk_8E548)
#define lbl_1_bss_8E559 (lbl_1_bss_8E518.unk_8E559)
#endif
#include "game/vec3.h"
#include "font.h"
/* TU2b (sel_static_disp mode state) globals read here */
#ifdef __MWERKS__
extern f32 lbl_1_bss_8E530;
#else
#define lbl_1_bss_8E530 (lbl_1_bss_8E518.unk_8E530)
#endif
#ifdef __MWERKS__
extern f32 lbl_1_bss_8E534;
#else
#define lbl_1_bss_8E534 (lbl_1_bss_8E518.unk_8E534)
#endif
#ifdef __MWERKS__
extern s32 lbl_1_bss_8E538;
#else
#define lbl_1_bss_8E538 (lbl_1_bss_8E518.unk_8E538)
#endif
#ifdef __MWERKS__
extern s32 lbl_1_bss_8E53C;
#else
#define lbl_1_bss_8E53C (lbl_1_bss_8E518.unk_8E53C)
#endif
#ifdef __MWERKS__
extern u8 lbl_1_bss_8E550;
#else
#define lbl_1_bss_8E550 (lbl_1_bss_8E518.unk_8E550)
#endif
#ifdef __MWERKS__
extern u32 lbl_1_bss_8E554;
#else
#define lbl_1_bss_8E554 (lbl_1_bss_8E518.unk_8E554)
#endif
#ifdef __MWERKS__
extern s32 lbl_1_bss_8E570;
#else
#define lbl_1_bss_8E570 (*(s32 *)&lbl_1_bss_8E518.unk_8E570)
#endif
#ifdef __MWERKS__
extern u8 lbl_1_bss_8E594;
#else
#define lbl_1_bss_8E594 (lbl_1_bss_8E518.unk_8E594)
#endif
extern u8 lbl_1_bss_26B1E;
#include "psvec.h"
#include "fpscr_trunc.h"
#include "font_color.h"
#include "rel/main_rel/game_mode.h"
/* fn_1_1420A4 */
/* fn_1_1420A4 */
/* fn_1_1420A4 */
/* fn_1_14267C */
typedef struct fn_1_568F8_Mtx44 {
    f32 m[4][4];
} fn_1_568F8_Mtx44; /* fn_1_14267C */
typedef struct Sig_fn_1_144A5C_fn_1_143F5C_Args {
 s32 x,y,w0,h0,w1,h1; u32 *list0; s32 count0; u32 *list1; s32 count1;
} Sig_fn_1_144A5C_fn_1_143F5C_Args; /* fn_1_14267C */
typedef struct { u8 _pad[6]; s16 field_6; } Sig_fn_1_8472C_Fn18472CObject; /* fn_1_14267C */
typedef struct Sig_fn_80015EE8_Fn80015EE8Out { f32 f[16]; } Sig_fn_80015EE8_Fn80015EE8Out; /* fn_1_14267C */
struct Sig_fn_80072270_fn_80072270_Arg0 { f32 unk_0,unk_4,unk_8,unk_c,unk_10,unk_14,unk_18; }; /* fn_1_14267C */
struct fn_1_14267C_lbl_1_data_1E5C0 { u32 unk_0,unk_4,unk_8,unk_C,unk_10,unk_14,unk_18,unk_1C,unk_20,unk_24,unk_28,unk_2C,unk_30; }; /* fn_1_142BDC */
struct fn_1_142BDC_lbl_1_rodata_92C0 {
    u8 pad_0[0x108];
    f32 unk_108;
    u8 pad_10C[0x1C];
    f64 unk_128;
    u8 pad_130[0x68];
    f32 unk_198;
    f32 unk_19C;
    f32 unk_1A0;
    f32 unk_1A4;
    f32 unk_1A8;
    f32 unk_1AC;
    f32 unk_1B0;
}; /* fn_1_14328C */
struct fn_1_14328C_Copy88 { u32 a[sizeof(FontDrawPacket) / 4]; }; /* fn_1_143780 */
struct fn_1_143780_lbl_801A66A4 { s32 unk_0; }; /* fn_1_143780 */
typedef struct fn_1_143780_Color { u8 c[4]; } Color; /* fn_1_143F5C */
typedef struct fn_1_143F5C_Args {
    s32 x;
    s32 y;
    s32 w0;
    s32 h0;
    s32 w1;
    s32 h1;
    u32 *list0;
    s32 count0;
    u32 *list1;
    s32 count1;
} fn_1_143F5C_Args; /* fn_1_144254 */
struct fn_1_144254_Copy88 { u32 a[sizeof(FontDrawPacket) / 4]; }; /* fn_1_144254 */
struct fn_1_144254_Bounds { s16 x, y; f32 width; s16 x2, y2; }; /* fn_1_144A5C */
typedef struct fn_1_144A5C_Args {
    s32 x;
    s32 y;
    s32 w0;
    s32 h0;
    s32 w1;
    s32 h1;
} fn_1_144A5C_Args; /* fn_1_144F40 */
typedef struct {
    u8 r, g, b, a;
} Color_144F40;
#include "rel/main_rel/sel_result_row.h"
typedef SelResultRow Row; /* fn_1_144F40 */
typedef struct {
    u32 unk_0;
    u32 unk_4;
    u8 unk_8[0x10];
    u16 unk_18;
    u8 unk_1A;
    u8 unk_1B;
    u8 unk_1C;
    u8 unk_1D;
    u8 unk_1E;
    u8 unk_1F;
    u8 pad_20[0x18];
} Entry; /* fn_1_145C6C */
typedef struct { SEL_RESULT_ROW_FIELDS } Row_145C6C; /* fn_1_146550 */
typedef struct { SEL_RESULT_ROW_FIELDS } fn_1_146550_Row; /* fn_1_146C88 */
typedef struct { SEL_RESULT_ROW_FIELDS } fn_1_146C88_Obj; /* fn_1_146C88 */
typedef struct {
    u32 a[4];
} fn_1_146C88_Tbl; /* fn_1_147188 */
typedef struct { SEL_RESULT_ROW_FIELDS } fn_1_147188_Row; /* fn_1_147508 */
typedef struct fn_1_147508_Entry { SEL_RESULT_ROW_FIELDS } fn_1_147508_Entry; /* fn_1_147A04 */
typedef struct { SEL_RESULT_ROW_FIELDS } fn_1_147A04_Obj; /* fn_1_148444 */
typedef struct { SEL_RESULT_ROW_FIELDS } fn_1_148444_Obj; /* fn_1_148738 */
typedef struct { SEL_RESULT_ROW_FIELDS } fn_1_148738_Row; /* fn_1_148950 */
typedef struct { SEL_RESULT_ROW_FIELDS } fn_1_148950_Row; /* fn_1_1490FC */
typedef struct { SEL_RESULT_ROW_FIELDS } fn_1_1490FC_Row; /* fn_1_1492E0 */
struct fn_1_1492E0_Copy88 { u32 a[sizeof(FontDrawPacket) / 4]; }; /* fn_1_1492E0 */
struct Results56 { u32 a[14]; }; /* fn_1_1492E0 */
struct fn_1_1498B8_Copy88 { u32 a[sizeof(FontDrawPacket) / 4]; }; /* fn_1_1492E0 */
struct fn_1_1498B8_lbl_801A66A4 { u32 unk_0; };
extern void C_MTXOrtho(fn_1_568F8_Mtx44 *, f32, f32, f32, f32, f32, f32);
extern void GXGetProjectionv(f32 *);
extern u32 GXGetScissor(void *,void *,void *,void *);
extern u32 __cvt_fp2unsigned(f64);
extern s16 fn_1_12C930(s16);
extern void fn_1_12EF80(s16, void *, void *);
extern void fn_1_13D460(s32, s32, s32, s32);
extern char *fn_1_14FEAC(s16, s16, s16, char *, s16);
extern void fn_1_151BDC(void *);
extern s32 fn_1_155F7C(void);
extern s32 fn_1_155F8C(void);
extern s32 fn_1_156218(u32, void *, void *, void *);
extern u8 fn_1_3F114(void);
extern u16 fn_1_48690(u32);
extern u16 fn_1_486C4(u32);
extern void fn_1_49410(void);
extern void fn_1_494DC(s16);
extern void fn_1_4954C(f32);
extern void fn_1_4955C(f32, f32);
extern void fn_1_49590(f32);
extern void fn_1_495B0(u32);
extern void fn_1_495C8(u8 value);
extern void fn_1_495FC(void);
extern void fn_1_49614(void);
extern void fn_1_4962C(void);
extern void fn_1_4965C(u8);
extern void fn_1_4966C(f32, f32);
extern void fn_1_496FC(f32, f32);
extern void fn_1_49738(void *);
extern void fn_1_49748(f32);
extern void fn_1_4A0D8(const char *);
extern void fn_1_4AE0C(const char *, ...);
extern f32 fn_1_4B068(const char *text);
extern f32 fn_1_4B090(const char *text);
extern void fn_1_4CE48(f32, const char *);
extern void fn_1_50164(void *packet, f32 width, f32 height, f32 a, f32 b);
extern void fn_1_508C4(FontDrawPacket *packet, f32 dx, f32 dy);
extern void fn_1_50A90(FontDrawPacket *packet, u32 arg1, u32 arg2, u32 arg3, u32 arg4);
extern void fn_1_51564(u16, u16, u16, u16, u16, u16);
extern void fn_1_5158C(FontDrawPacket *, u32, s16, s16);
extern void fn_1_51678(FontDrawPacket *, u32, s16, s16, s16, s16);
extern void fn_1_51914(FontDrawPacket *);
extern void fn_1_52070(int);
extern void fn_1_52088(void);
extern void fn_1_520A0(void);
extern void fn_1_520CC(void);
extern f32 fn_1_520F8(s32),fn_1_521B8(s32);
extern f32 fn_1_521B8(s32 value);
extern void fn_1_5233C(void* arg0, void* arg1);
extern void fn_1_53830(u32 period, f32 x, u8 val, volatile u8 *a, volatile u8 *b); /* volatile: matches the definition (sprite.c device) */
extern u32 fn_1_53B14(void *, f32, f32, f32, f32, f32);
extern void fn_1_53C9C(u8 *color, const char *id, f32 x, f32 y, f32 z, f32 s, f32 t);
extern u32 fn_1_58C4(void);
extern int fn_1_5910(void);
extern void *fn_1_7F49C(s16, s16, void *);
extern s8 fn_1_8421C(void *, s8);
extern void *fn_1_8472C(Sig_fn_1_8472C_Fn18472CObject *);
extern void *fn_1_868C0(s8);
extern void *fn_1_86900(s32);
extern void fn_1_870BC(Car *, s8, Car *, s32, u8, f32);
extern void fn_1_A2D84(u32);
extern u32 fn_1_A5D88(void);
extern u32 fn_1_A5DB0(void);
extern s16 fn_1_C8294(struct fn_1_144254_Bounds *, u8, s32);
extern s32 fn_1_D2D38(void);
extern u8 fn_1_D2D48(void);
extern void fn_1_F7870(void *);
extern void *fn_80008BEC(void *, int, u32);
extern s32 fn_8006FC1C(const char *, const char *);
extern void fn_80072270(struct Sig_fn_80072270_fn_80072270_Arg0 *);
extern void fn_80072558(void),fn_80074918(u8,s32,u8);
extern void fn_800737E4(fn_1_568F8_Mtx44 *, s32);
extern u32 fn_80074188(u32,u32,u32,u32);
extern f32 lbl_1_bss_26304[4];
extern u8 lbl_1_bss_26B04[4];
extern u8 lbl_1_data_1A2B4[176];
extern struct fn_1_14267C_lbl_1_data_1E5C0 lbl_1_data_1E5C0;
extern f32 lbl_1_rodata_26F8[sizeof(FontDrawPacket) / 4];
extern f32 lbl_8006D188(u32);
extern u32 lbl_8006D7F4(f32,f32,f32);
extern void lbl_8006E14C(f32),lbl_8006E15C(f32,f32,f32);
extern u32 lbl_801A66A4;
extern u32 lbl_801A66B4;
extern void mathutil_mtxA_rotate_z(u32),mathutil_mtxA_rotate_x(u32);
extern int sprintf(char *, const char *, ...);
extern char *strcpy(void *, void *);
extern size_t strlen(const char *);
extern s32 strncmp(const char *, const char *, size_t);
extern char *strncpy(char *, const char *, size_t);
void fn_1_1420E0(void);
void fn_1_1421D8(u32 arg0, u32 arg1, u32 arg2);
void fn_1_1424E8(u32 unused, s32 arg1, u32 arg2);
void fn_1_14267C(u32 arg0, u32 arg1, u32 arg2);
void fn_1_142BDC(u32 arg0, u32 arg1, u32 arg2);
void fn_1_14328C(u32 arg0, u32 arg1, u32 arg2);
void fn_1_143780(u32 arg0, u32 arg1, u32 arg2);
void fn_1_143E7C(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, void* arg6);
void fn_1_143F5C(s32 x, s32 y, s32 idx);
void fn_1_144254(s32 arg0, s32 arg1, u32 arg2);
void fn_1_144A5C(const fn_1_144A5C_Args *args);
void fn_1_144E90(void);
void fn_1_144EE8(void);
void fn_1_144F40(s32 mode, u8 *arg1);
BOOL fn_1_145B58(s32 arg0, SelResultRow *arg1);
void fn_1_145C6C(s32 mode, Row_145C6C *row);
void fn_1_1461C8(s32 mode, u32 index);
void fn_1_146550(s32 mode, fn_1_146550_Row *__restrict row);
void fn_1_146B5C(s32 unused, u8 *arg1);
void fn_1_146C88(s32 mode, fn_1_146C88_Obj *__restrict obj);
void fn_1_147188(s32 mode, const fn_1_147188_Row *row);
void fn_1_147508(s32 mode, fn_1_147508_Entry *entry);
void fn_1_147A04(s32 arg0, const fn_1_147A04_Obj *arg1);
void fn_1_148444(s32 mode, fn_1_148444_Obj *obj);
void fn_1_148738(s32 mode, const fn_1_148738_Row *row);
void fn_1_148950(s32 mode, const fn_1_148950_Row *row);
void fn_1_1490FC(s32 mode, fn_1_1490FC_Row *__restrict row);
void fn_1_1492E0(s32 arg0, void *arg1);
void fn_1_1498B8(s32 arg0, f32 arg6, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
void fn_1_149B24(const FontDrawPacket *packet, FontVertex *vertices);
void fn_1_149B64(const FontDrawPacket *packet, FontVertex *vertices);
void fn_1_149BF4(const FontDrawPacket *packet, FontVertex *vertices);
void fn_1_149C2C(const FontDrawPacket *packet, FontVertex *vertices);
void fn_1_149C64(const FontDrawPacket *packet, FontVertex *vertices);
void fn_1_149CA4(u32 arg0, u32 arg1, u32 arg2, u32 arg3);
void fn_1_149DA4(void);
void fn_1_149DE8(void);
void fn_1_149E2C(void);
void fn_1_149F04(void);
void fn_1_149F5C(void);
u32 fn_1_149FB4(s32 index);
void fn_1_14A000(void);
void fn_1_14A004(void);
void fn_1_14A008(void);
void fn_1_14A00C(void); /* The result-row packet templates (retail .rodata 92C0, 9318, 9370): one per display callback. */
static const FontDrawPacket lbl_1_rodata_92C0 = {
    0, 0.0f, 0.0f, 0.1f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0, 0, 1.0f, 0x04000000, 0.0f,
    { 0xFF, 0xFF, 0xFF, 0xFF }, { 0, 0, 0, 0 }, 0, 0, 0, NULL, NULL, fn_1_149BF4, 0
};
static const FontDrawPacket lbl_1_rodata_9318 = {
    0, 0.0f, 0.0f, 0.1f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0, 0, 1.0f, 0x04000000, 0.0f,
    { 0xFF, 0xFF, 0xFF, 0xFF }, { 0, 0, 0, 0 }, 0, 0, 0, NULL, NULL, fn_1_149C2C, 0
};
static const FontDrawPacket lbl_1_rodata_9370 = {
    0, 0.0f, 0.0f, 0.1f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0, 0, 1.0f, 0x04000000, 0.0f,
    { 0xFF, 0xFF, 0xFF, 0xFF }, { 0, 0, 0, 0 }, 0, 0, 0, NULL, NULL, fn_1_149C64, 0
}; /* link state names: a static table of a header that the sel_static_disp translation units include (unread here) */
static char *lbl_1_data_42398[45] = {
    "NON", "MASTER RECV", "MASTER SEND", "SLAVE SEND", "SLAVE RECV", "INIT", "TEST", "TESTEND", "SETUP",
    "SETUP_DONE", "SETUP_COUNTER", "SETUP_CNT_DONE", "UNLINK", "COIN", "ENTRY_WAIT", "CHALLENGER",
    "CHALLENGER_OK", "ENTRY", "ENTRY_OK", "SINGLECHECK", "SINGLECHECK_OK", "COURSE", "COURSE_OK", "COURSE_DATA",
    "COURSE_DATA_OK", "MACHINE", "MACHINE_OK", "CONFIG", "CONFIG_OK", "COUNTERADJUST", "LINKWAIT", "LINKWAITOK",
    "LINKSEL", "LINKDELIVERYSTART", "LINKDELIVERY", "LINKDELIVERYOK", "LINKSELOK", "COURSEVIEW", "COURSEVIEW_OK",
    "LINKREQ", "LINKSTANDBY", "LINKOK", "LINK", "PAUSE", "ERROR"
}; /* StaticDispRecord handlers of the result screens, indexed by lbl_1_bss_8E51D. */
extern void (*lbl_1_data_4244C[11])(void);
extern u8 *lbl_1_bss_8E428;
extern u32 lbl_1_bss_8E42C;
extern u32 lbl_1_bss_8E430;
extern u32 lbl_1_bss_8E434;
extern u32 lbl_1_bss_8E438;
extern u32 lbl_1_bss_8E43C;
extern u32 lbl_1_bss_8E440; /* Unknown retail object: .bss 8E444..8E517, no retail function reads it (end of the TU's .bss) */

/* PAL (GFZP01) regional fragments of rel/main_rel/sel_static_disp_b.c: the whole USA translation unit, compiled as USA compiles it (the data it defines fixes the section-base
   addressing and the literal pool order), with every function outside the fragment's window (FZGX_LO..FZGX_HI, block indices) placed in .fzgxpool,
   which the link ignores. Blocks that carry a device marker are not copied: their functions are prototypes and fillers restore the literals and strings they leave in .rodata / .data. USA does not build this file. */
#ifndef FZGX_LO
#define FZGX_LO 1
#define FZGX_HI 0
#endif
#define FZGX_IN(i) ((i) >= FZGX_LO && (i) <= FZGX_HI)
#pragma section code_type ".fzgxpool"
#pragma section code_type ".text"
/* .bss objects in retail address order */
u8 *lbl_1_bss_8E428 = NULL;
u32 lbl_1_bss_8E42C = 0;
u32 lbl_1_bss_8E430 = 0;
u32 lbl_1_bss_8E434 = 0;
u32 lbl_1_bss_8E438 = 0;
u32 lbl_1_bss_8E43C = 0;
u32 lbl_1_bss_8E440 = 0;
static u8 lbl_1_bss_8E444[0xD4];
__declspec(section ".fzgxpool") static void fzgx_bss_layout_0(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&lbl_1_bss_8E444;
}
#undef FZGX_SC
#if !FZGX_IN(0)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_1420E0(void) {
    u32 v;
    u8 flag;
    u8 mask;

    v = fn_1_5910();
    flag = lbl_1_bss_3C30.unk_8;
    mask = (1 << v);
    if (flag < 1 || !(lbl_1_bss_26B1E & mask)) {
        return;
    }
    fn_1_52070(0x140);
    if (fn_1_58C4() == 1) {
        fn_1_1421D8(0x25, 0x31, v);
        fn_1_14267C(0x2c, 0x40, v);
        fn_1_14328C(0xdb, 0x14a, v);
        fn_1_142BDC(0x39, 0x128, v);
        fn_1_1424E8(0x25, 0x31, v);
        fn_1_143780(0xf2, 0x40, v);
        fn_1_143F5C(0xf2, 0x122, v);
        fn_1_144254(0x2c, 0x15a, v);
    }
    fn_1_52088();
}
#undef FZGX_SC
#if !FZGX_IN(1)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_1421D8(u32 arg0, u32 arg1, u32 arg2) {
    uptr v8;
    Obj3C30 *p_lbl_1_bss_3C30;
    f32 v0;
    s32 v3;
    uptr v2;
    f32 v4;
    s32 v7;
    f32 v10;
    f32 v11;
    f32 v15;
    f32 t15;
    f32 t23;
    fn_1_49410();
    fn_1_494DC(8);
    fn_1_495B0(0x80000000);
    fn_1_49738(fn_1_5233C);
    fn_1_49748(0.0f);
    fn_1_495C8(8);
    v0 = 0.9583333134651184f;
    fn_1_4955C(v0, v0);
    fn_1_496FC((s32)arg0, (s32)arg1);
    fn_1_4AE0C("[");
    p_lbl_1_bss_3C30 = &lbl_1_bss_3C30;
    v2 = (uptr)((const char **)lbl_1_data_2AA24)[((u8 *)&lbl_1_data_2B0D4)[p_lbl_1_bss_3C30->unk_6]];
    v3 = arg0;
    v3 += 23.0f;
    fn_1_4966C(2.0f, 0.0f);
    v4 = 0.6666666865348816f;
    fn_1_4955C(v4, v4);
    fn_1_496FC(v3, (s32)arg1);
    fn_1_495B0(0x80000000);
    fn_1_49590(0.5f);
    fn_1_4A0D8((const char *)v2);
    t15 = fn_1_4B068((const char *)v2);
    v3 += t15;
    v3 += 14;
    v7 = p_lbl_1_bss_3C30->unk_6 * 24;
    v8 = (uptr)((const char *(*)[6])lbl_1_data_2BD54)[p_lbl_1_bss_3C30->unk_6][lbl_801A66B4];
    fn_1_494DC(42);
    v10 = 0.0f;
    fn_1_4966C(v10, v10);
    v11 = 0.5833333134651184f;
    fn_1_4955C(v11, v11);
    fn_1_496FC(v3, (s32)arg1);
    fn_1_495B0(0x80000000);
    fn_1_49590(0.5f);
    fn_1_4A0D8((const char *)v8);
    t23 = fn_1_4B068((const char *)v8);
    v3 += t23;
    fn_1_494DC(8);
    v15 = 0.9583333134651184f;
    fn_1_4955C(v15, v15);
    fn_1_496FC(v3, (s32)arg1);
    fn_1_4AE0C("]");
    v3 += 23.0f;
    fn_1_13D460(v3, arg1 + 8, 596 - v3, 0);
}
#undef FZGX_SC
#if !FZGX_IN(2)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_1424E8(u32 unused, s32 arg1, u32 arg2) {
    FontDrawPacket loc_8;
    s32 mode;

    if (lbl_1_bss_3C30.unk_0 & 0x04000000) {
        mode = 7;
    } else {
        switch (lbl_1_bss_3C30.unk_5) {
        case 1:
            switch (lbl_1_bss_3C30.unk_A6) {
            case 1: mode = 0; break;
            case 2: mode = 1; break;
            case 3: mode = 2; break;
            case 4: mode = 3; break;
            case 5: mode = 4; break;
            default: mode = 0; break;
            }
            break;
        case 0:
        case 6:
            mode = 5;
            break;
        case 2:
            mode = 6;
            break;
        default:
            mode = 7;
            break;
        }
    }

    loc_8 = *(FontDrawPacket *)&lbl_1_rodata_26F8;
    loc_8.image = 0x9901;
    fn_1_51564(0, 0, 0xA0, 0x10, 1, 8);
    fn_1_5158C(&loc_8, loc_8.image, 0, mode);
    loc_8.x = 596.0f;
    loc_8.y = (arg1 - 8);
    loc_8.flags = 7;
    fn_1_4F734(&loc_8);
}
static const f32 lbl_1_rodata_93F4[1] = { 528.0f };
#undef FZGX_SC
#if !FZGX_IN(3)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
#define lbl_1_rodata_26F8 (*(const FontDrawPacket *)&lbl_1_rodata_26F8)
#undef lbl_1_rodata_26F8
static u32 fzgx_fillt_B_fn_1_14267C_0[11] = {0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_14267C_0(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_14267C_0; }  /* fzgx-allow: S2 filler keep */
__declspec(section ".fzgxpool") static void fzgx_fill_B_fn_1_14267C_1(void) {
    volatile f32 s; volatile f64 d; const char *volatile p;  /* fzgx-allow: S2 filler sinks */
    p = "NAME:";
}
static const u32 fzgx_fillt_B_fn_1_14267C_2[4] = {0x0000001A,0x00000023,0x0000009C,0x000000A5};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_14267C_2(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_14267C_2; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_14267C_3[6] = {0x00000018,0x00000021,0x00000085,0x0000008E,0x000000F2,0x000000FB};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_14267C_3(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_14267C_3; }  /* fzgx-allow: S2 filler keep */
__declspec(section ".fzgxpool") static void fzgx_fill_B_fn_1_14267C_4(void) {
    volatile f32 s; volatile f64 d; const char *volatile p;  /* fzgx-allow: S2 filler sinks */
    s = -6.0234375f;
    s = -4.0f;
    s = 40.0f;
    s = 480.0f;
    s = 640.0f;
    s = 90000.0f;
    s = 0.3f;
    s = 0.7f;
    s = -1.0f;
    s = 208.0f;
    s = -1000.0f;
    s = -50.0f;
    s = 1.0f;
    s = 10.0f;
}
#undef FZGX_SC
#if !FZGX_IN(4)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
#define lbl_1_rodata_26F8 (*(u32 *)&lbl_1_rodata_26F8)
FZGX_SC
void fn_1_142BDC(u32 arg0, u32 arg1, u32 arg2) {
    struct fn_1_142BDC_lbl_1_rodata_92C0 *p_lbl_1_rodata_92C0;
    u32 v0;
    f32 v1;
    u32 v2;
    f32 v3;
    u32 v4;
    f32 v5;
    u32 v6 = arg0;
    u32 arg0_local = arg0;
    s32 v7;
    s32 v9;
    s32 v13;
    s32 v12;
    s32 v15;
    u32 v18;
    u32 v23;
    f32 v25;
    u32 v36;
    f32 v40;
    f32 v41;
    FontDrawPacket loc_18;
    struct { u32 a[4]; } loc_8;
    /* frame */
    s32 t0;
    f32 t27;

    p_lbl_1_rodata_92C0 = (struct fn_1_142BDC_lbl_1_rodata_92C0 *)&lbl_1_rodata_92C0;
    t0 = fn_1_149FB4(arg2);
    if (t0 != -1) {
        if (lbl_1_bss_3C30.unk_5 == 2) {
            if (t0 == 0) {
                loc_18 = *(FontDrawPacket *)&lbl_1_rodata_26F8;
                v0 = 0x9730;
                loc_18.flags = 6;
                loc_18.image = v0;
                fn_1_51678(&loc_18, v0, 0, 0, 116, 32);
                v1 = (140.0f);
                loc_18.x = v1;
                loc_18.y = (224.0f);
                fn_1_4F734((void *)&loc_18);
                loc_18 = *(FontDrawPacket *)&lbl_1_rodata_26F8;
                v2 = 0x9730;
                loc_18.flags = 6;
                loc_18.image = v2;
                fn_1_51678(&loc_18, v2, 0, 32, 160, 32);
                v3 = (140.0f);
                loc_18.x = v3;
                loc_18.y = (254.0f);
                fn_1_4F734((void *)&loc_18);
            } else {
                loc_18 = *(FontDrawPacket *)&lbl_1_rodata_26F8;
                v4 = 0x9730;
                loc_18.flags = 6;
                loc_18.image = v4;
                fn_1_51678(&loc_18, v4, 0, 64, 160, 32);
                v5 = (140.0f);
                loc_18.x = v5;
                loc_18.y = (256.0f);
                fn_1_4F734((void *)&loc_18);
            }
            v6 = arg0_local + 70;
            v7 = arg1 - 3;
            fn_1_49410();
            fn_1_494DC(19);
            fn_1_4966C((-6.0f), (0.0f));
            fn_1_4954C((5.0f));
            fn_1_495C8(2);
            fn_1_496FC((s32)v6, v7);
            sprintf((char *)&loc_8, "%d", (t0 + 1));
            fn_1_4A0D8((const char *)&loc_8);
            v9 = t0 + 1;
            v13 = 0;
            v12 = v9 % 100;
            if (v12 >= 10 && v9 % 100 <= 20) {
                v13 = 1;
            }
            if (v13 != 0) {
                v15 = 3;
            } else {
                v13 = 0;
                if ((v12 % 10) >= 4 || (v12 % 10) == 0) {
                    v13 = 1;
                }
                if (v13 != 0) {
                    v15 = 3;
                } else {
                    v2 = (v12 % 10) - 1;
                    v15 = v2;
                }
            }
            v18 = (v15 & 0xFF);
            loc_18 = *(FontDrawPacket *)&lbl_1_rodata_26F8;
            loc_18.image = 0x9705;
            fn_1_51564(0, 0, 24, 24, 2, 2);
            v40 = (s32)(v6 - 4);
            v41 = (v7 + 8);
            loc_18.x = v40;
            loc_18.y = v41;
            loc_18.z = (5.0f);
            fn_1_5158C((FontDrawPacket *)&loc_18, loc_18.image,
                       ((s32)v18 % 2),
                       ((v18 >> 1) & 0x7F));
            fn_1_4F734((void *)((FontDrawPacket *)&loc_18));
            loc_18 = *(FontDrawPacket *)&lbl_1_rodata_26F8;
            v23 = 0x9730;
            loc_18.image = v23;
            fn_1_51678((FontDrawPacket *)&loc_18, v23, 116, 0, 44, 32);
            v25 = (s32)(v6 + 26);
            loc_18.x = v25;
            loc_18.y = (v7 + 6);
            fn_1_4F734((void *)((FontDrawPacket *)&loc_18));
        } else {
            fn_1_49410();
            fn_1_494DC(19);
            fn_1_4966C((-6.0f), (0.0f));
            fn_1_4954C((5.0f));
            fn_1_496FC((s32)arg0_local, (s32)arg1);
            sprintf((char *)&loc_8, "%d", (t0 + 1));
            fn_1_4A0D8((const char *)&loc_8);
            t27 = fn_1_4B068((const char *)&loc_8);
            v9 = t0 + 1;
            v12 = v9 % 100;
            v13 = 0;
            if (v12 >= 10 && v9 % 100 <= 20) {
                v13 = 1;
            }
            if (v13 != 0) {
                v15 = 3;
            } else {
                v13 = 0;
                if ((v12 % 10) >= 4 || (v12 % 10) == 0) {
                    v13 = 1;
                }
                if (v13 != 0) {
                    v15 = 3;
                } else {
                    v15 = (v12 % 10) - 1;
                }
            }
            v36 = (v15 & 0xFF);
            loc_18 = *(FontDrawPacket *)&lbl_1_rodata_26F8;
            loc_18.image = 0x9705;
            fn_1_51564(0, 0, 24, 24, 2, 2);
            loc_18.x = (s32)v6 + t27 - 4.0f;
            loc_18.y = (s32)(arg1 + 7);
            loc_18.z = 5.0f;
            fn_1_5158C((FontDrawPacket *)&loc_18, loc_18.image,
                       ((s32)v36 % 2),
                       ((v36 >> 1) & 0x7F));
            fn_1_4F734((void *)((FontDrawPacket *)&loc_18));
        }
    }
}
#undef lbl_1_rodata_26F8
#undef FZGX_SC
#if !FZGX_IN(5)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_14328C(u32 arg0, u32 arg1, u32 arg2) {
    s32 v0;
    s32 v5;
    s32 j;
    s32 i;
    s32 v6;
    struct fn_1_14328C_Copy88 packet;
    f32 size;
    size = 12.0f;
    v0 = lbl_1_bss_26B04[arg2];
    v6 = v0 % 10;
    v5 = v0 / 10;
    packet = *(struct fn_1_14328C_Copy88 *)lbl_1_rodata_26F8;
    *(f32 *)&packet.a[2] = (f32)(s32)arg1;
    if (v6 >= 6) {
        for (i = 6; i <= v6; i++) {
            packet = *(struct fn_1_14328C_Copy88 *)lbl_1_rodata_26F8;
            packet.a[0] = 0x9713;
            *(f32 *)&packet.a[1] = (f32)(s32)arg0 - (f32)((i - 1) % 5) * size;
            *(f32 *)&packet.a[2] = (f32)(s32)arg1;
            packet.a[12] = 15;
            *(f32 *)&packet.a[4] *= size / (f32)fn_1_48690(packet.a[0]);
            *(f32 *)&packet.a[5] *= size / (f32)fn_1_48690(packet.a[0]);
            fn_1_4F734((FontDrawPacket *)&packet);
        }
        arg1 = (s32)((s32)arg1 - 15.0f);
    }
    if (v6 >= 1) {
        for (j = 1; j <= v6; j++) {
            packet = *(struct fn_1_14328C_Copy88 *)lbl_1_rodata_26F8;
            packet.a[0] = 0x9713;
            *(f32 *)&packet.a[1] = (f32)(s32)arg0 - (f32)((j - 1) % 5) * size;
            *(f32 *)&packet.a[2] = (f32)(s32)arg1;
            packet.a[12] = 15;
            *(f32 *)&packet.a[4] *= size / (f32)fn_1_48690(packet.a[0]);
            *(f32 *)&packet.a[5] *= size / (f32)fn_1_48690(packet.a[0]);
            fn_1_4F734((FontDrawPacket *)&packet);
        }
        arg1 = (s32)((s32)arg1 - 15.0f);
    }
    if (v5 >= 1) {
        for (i = 0; i < v5; i++) {
            packet = *(struct fn_1_14328C_Copy88 *)lbl_1_rodata_26F8;
            packet.a[0] = 0x9712;
            *(f32 *)&packet.a[1] = (f32)((s32)arg0 - i * 12);
            *(f32 *)&packet.a[2] = (f32)(s32)arg1;
            packet.a[12] = 15;
            *(f32 *)&packet.a[4] *= size / (f32)fn_1_48690(packet.a[0]);
            *(f32 *)&packet.a[5] *= size / (f32)fn_1_48690(packet.a[0]);
            fn_1_4F734((FontDrawPacket *)&packet);
        }
    }
}
#undef FZGX_SC
#if !FZGX_IN(6)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
void draw_no_entry_placeholder(void);
void draw_color(u32 a,u32 b,u32 c,u32 d,u32 e,u32 f,Color color);
void fn_1_143780(u32 arg0, u32 arg1, u32 arg2);
__declspec(section ".fzgxpool") static void fzgx_fill_B_fn_1_143780_0(void) {
    volatile f32 s; volatile f64 d; const char *volatile p;  /* fzgx-allow: S2 filler sinks */
    p = "NAME";
    p = "PILOT RANK";
    p = "%1d";
    p = "%-2d";
    p = "%02d<%02d=%03d";
    p = "%02d;%02d<%03d";
    p = "%4d";
}
#undef FZGX_SC
#if !FZGX_IN(7)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
#undef FZGX_SC
#if !FZGX_IN(8)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
void draw_time_placeholder(u32 x, u32 y, u32 min, u32 sec, u32 msec);
#define lbl_1_rodata_26F8 (*(FontDrawPacket *)&lbl_1_rodata_26F8)
#undef lbl_1_rodata_26F8
#undef FZGX_SC
#if !FZGX_IN(9)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
__declspec(section ".fzgxpool") static void fzgx_fill_N_lbl_1_rodata_95C4_0(void) {
    volatile f32 s; volatile f64 d; const char *volatile p;  /* fzgx-allow: S2 filler sinks */
    d = 1.678321064579866e+69;
    d = 1.6783128371447627e+69;
    s = 100.0f;
    s = 350.0f;
    s = 44.0f;
    s = 8.0f;
}
static const u32 fzgx_fillt_N_lbl_1_rodata_95C4_1[1] = {0xFFFFFFFF};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_N_lbl_1_rodata_95C4_1(void) { const void *volatile cp; cp = fzgx_fillt_N_lbl_1_rodata_95C4_1; }  /* fzgx-allow: S2 filler keep */
__declspec(section ".fzgxpool") static void fzgx_fill_N_lbl_1_rodata_95C4_2(void) {
    volatile f32 s; volatile f64 d; const char *volatile p;  /* fzgx-allow: S2 filler sinks */
    s = 2.2123385e-38f;
}
static const u32 fzgx_fillt_N_lbl_1_rodata_95C4_3[1] = {0x007873FF};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_N_lbl_1_rodata_95C4_3(void) { const void *volatile cp; cp = fzgx_fillt_N_lbl_1_rodata_95C4_3; }  /* fzgx-allow: S2 filler keep */
__declspec(section ".fzgxpool") static void fzgx_fill_N_lbl_1_rodata_95C4_4(void) {
    volatile f32 s; volatile f64 d; const char *volatile p;  /* fzgx-allow: S2 filler sinks */
    s = -4.319934e-19f;
}
static const u32 fzgx_fillt_N_lbl_1_rodata_95C4_5[4] = {0x0000001A,0x00000023,0x0000013C,0x00000145};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_N_lbl_1_rodata_95C4_5(void) { const void *volatile cp; cp = fzgx_fillt_N_lbl_1_rodata_95C4_5; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_N_lbl_1_rodata_95C4_6[6] = {0x00000018,0x00000021,0x00000065,0x0000006E,0x000000B2,0x000000BB};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_N_lbl_1_rodata_95C4_6(void) { const void *volatile cp; cp = fzgx_fillt_N_lbl_1_rodata_95C4_6; }  /* fzgx-allow: S2 filler keep */
__declspec(section ".fzgxpool") static void fzgx_fill_N_lbl_1_rodata_95C4_7(void) {
    volatile f32 s; volatile f64 d; const char *volatile p;  /* fzgx-allow: S2 filler sinks */
    s = 30.0f;
    s = 0.75f;
    s = 54.0f;
    s = 343.0f;
    s = 65536.0f;
    s = 120.0f;
    s = 0.35f;
}
static const u32 fzgx_fillt_N_lbl_1_rodata_95C4_8[6] = {0xFFFFFFFF,0x00F0E6FF,0x007873FF,0xFFFF00FF,0xFFFF00FF,0x8080FFFF};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_N_lbl_1_rodata_95C4_8(void) { const void *volatile cp; cp = fzgx_fillt_N_lbl_1_rodata_95C4_8; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_N_lbl_1_rodata_95C4_9[4] = {0x0000001A,0x00000023,0x0000013C,0x00000145};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_N_lbl_1_rodata_95C4_9(void) { const void *volatile cp; cp = fzgx_fillt_N_lbl_1_rodata_95C4_9; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_N_lbl_1_rodata_95C4_10[6] = {0x00000018,0x00000021,0x00000065,0x0000006E,0x000000B2,0x000000BB};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_N_lbl_1_rodata_95C4_10(void) { const void *volatile cp; cp = fzgx_fillt_N_lbl_1_rodata_95C4_10; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_N_lbl_1_rodata_95C4_11[9] = {0x19FF1900,0x19FF1900,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_N_lbl_1_rodata_95C4_11(void) { const void *volatile cp; cp = fzgx_fillt_N_lbl_1_rodata_95C4_11; }  /* fzgx-allow: S2 filler keep */
__declspec(section ".fzgxpool") static void fzgx_fill_N_lbl_1_rodata_95C4_12(void) {
    volatile f32 s; volatile f64 d; const char *volatile p;  /* fzgx-allow: S2 filler sinks */
    d = 255.0;
    s = 20.0f;
}
static const u32 fzgx_fillt_N_lbl_1_rodata_95C4_13[4] = {0x0000001A,0x00000023,0x0000013C,0x00000145};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_N_lbl_1_rodata_95C4_13(void) { const void *volatile cp; cp = fzgx_fillt_N_lbl_1_rodata_95C4_13; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_N_lbl_1_rodata_95C4_14[1] = {0xFFFFFF00};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_N_lbl_1_rodata_95C4_14(void) { const void *volatile cp; cp = fzgx_fillt_N_lbl_1_rodata_95C4_14; }  /* fzgx-allow: S2 filler keep */
__declspec(section ".fzgxpool") static void fzgx_fill_N_lbl_1_rodata_95C4_15(void) {
    volatile f32 s; volatile f64 d; const char *volatile p;  /* fzgx-allow: S2 filler sinks */
    s = 2.637648e-23f;
}
static const u32 fzgx_fillt_N_lbl_1_rodata_95C4_16[4] = {0x0000001A,0x00000023,0x0000013C,0x00000145};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_N_lbl_1_rodata_95C4_16(void) { const void *volatile cp; cp = fzgx_fillt_N_lbl_1_rodata_95C4_16; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_N_lbl_1_rodata_95C4_17[4] = {0x19FF1900,0x00FFFFFF,0x00FFFFFF,0xFFFFFF00};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_N_lbl_1_rodata_95C4_17(void) { const void *volatile cp; cp = fzgx_fillt_N_lbl_1_rodata_95C4_17; }  /* fzgx-allow: S2 filler keep */
__declspec(section ".fzgxpool") static void fzgx_fill_N_lbl_1_rodata_95C4_18(void) {
    volatile f32 s; volatile f64 d; const char *volatile p;  /* fzgx-allow: S2 filler sinks */
    s = 0.8f;
    s = -2.0f;
}
static const u32 fzgx_fillt_N_lbl_1_rodata_95C4_19[4] = {0x0000001A,0x00000023,0x0000013C,0x00000145};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_N_lbl_1_rodata_95C4_19(void) { const void *volatile cp; cp = fzgx_fillt_N_lbl_1_rodata_95C4_19; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_N_lbl_1_rodata_95C4_20[2] = {0x00000018,0x00000021};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_N_lbl_1_rodata_95C4_20(void) { const void *volatile cp; cp = fzgx_fillt_N_lbl_1_rodata_95C4_20; }  /* fzgx-allow: S2 filler keep */
static const u32 lbl_1_rodata_95C4[4] = { 26, 35, 316, 325 };
static const u32 lbl_1_rodata_95D4[2] = { 24, 33 };
static const u8 lbl_1_rodata_95DC[4] = { 0xFF, 0xFF, 0x00, 0xFF };
static const u8 lbl_1_rodata_95E0[4] = { 0x19, 0xFF, 0x19, 0x00 };
static const u32 lbl_1_rodata_95E4[1] = { 0 };
static const u32 lbl_1_rodata_95E8[4] = { 26, 35, 316, 325 };
static const u8 lbl_1_rodata_95F8[4] = { 0x19, 0xFF, 0x19, 0x00 };
FZGX_SC
void fn_1_144254(s32 arg0, s32 arg1, u32 arg2) {
    struct fn_1_144254_Copy88 loc_84;
    struct fn_1_144254_Bounds loc_3C[6];
    u8 loc_28[17];
    s32 v9;
    u8 v14;
    f32 v26, v24;
    void *v10;
    const char *v27;
    s16 v29;
    u8 v31;
    s32 v34, v35;
    s32 v48, v52;

    if (lbl_1_bss_3C30.unk_5 == 1 || lbl_1_bss_3C30.unk_5 == 6) {
    if (lbl_1_bss_3C30.unk_9 > 1) {
    loc_84 = *(struct fn_1_144254_Copy88 *)lbl_1_rodata_26F8;
    loc_84.a[0] = fn_1_D2D38() ? 0x9707 : 0x9706;
    *(f32 *)((u8 *)&loc_84 + 4) = (f32)arg0;
    *(f32 *)((u8 *)&loc_84 + 8) = (f32)(arg1 + 2);
    *(f32 *)((u8 *)&loc_84 + 12) = 5.0f;
    fn_1_4F734((void *)((FontDrawPacket *)&loc_84));
    fn_1_13D460(arg0, arg1 + 18, 596 - arg0, 0);
    v14 = fn_1_D2D48();
    for (v9 = 0; v9 < v14; v9++) {
        loc_3C[v9].x = arg0 + 22 + v9 * 88;
        loc_3C[v9].y = arg1 + 30;
        loc_3C[v9].width = 68.0f;
        loc_3C[v9].x2 = arg0 + 22 + v9 * 88;
        loc_3C[v9].y2 = arg1 + 26;
        if (fn_1_D2D38() != 0) {
            const char *loc_18[4] = { "\203A\203C\203\213\203g\203\223\201@\203Z\203i", "\202`\201D\203`\203F\203U\203\212\203X\201@", "\203l\203\213\203\\\203\223\201@\203s\203P\201@", "\203A\203\211\203\223\201@\203v\203\215\203X\203g" };
            const char *loc_8[4] = { "\203}\203X\203^\201[\203\211\203C\203Z\203\223\203X", "\202R\202Q\213\211\203\211\203C\203Z\203\223\203X", "\203p\203C\203\215\203b\203g\214\363\225\342\220\266", "\202r\202r\213\211\203\211\203C\203Z\203\223\203X" };
            v10 = loc_28;
            v26 = loc_3C[v9].x + loc_3C[v9].width / 2.0f;
            v24 = 10.0f + (loc_3C[v9].y + loc_3C[v9].width / 2.0f);
            fn_80008BEC(v10, 0, 17);
            strncpy(v10, loc_18[v9], 16);
            v27 = loc_8[v9];
            loc_84 = *(struct fn_1_144254_Copy88 *)lbl_1_rodata_26F8;
            loc_84.a[0] = 12;
            loc_84.a[12] = 6;
            *(f32 *)((u8 *)&loc_84 + 4) = v26;
            *(f32 *)((u8 *)&loc_84 + 8) = 10.0f + v24;
            *(f32 *)((u8 *)&loc_84 + 12) = 1.0f;
            loc_84.a[12] = 6;
            fn_1_50164(&loc_84, 86.0f, 30.0f,
                8.0f, 8.0f);
            if (loc_28[0] != 0) {
                fn_1_49410();
                fn_1_496FC(v26, 15.0f + v24);
                fn_1_495C8(1);
                fn_1_4955C(0.375f, 0.375f);
                fn_1_4965C(2);
                fn_1_495B0(0x40000000);
                fn_1_49590(0.5f);
                fn_1_4CE48(80.0f, v10);
                fn_1_49410();
                fn_1_496FC(v26, 12.0f + (14.0f + v24));
                fn_1_495C8(1);
                fn_1_4955C(0.375f, 0.375f);
                fn_1_4965C(2);
                fn_1_49590(0.5f);
                fn_1_495B0((3U << 30));
                fn_1_4CE48(80.0f, v27);
            } else {
                fn_1_49410();
                fn_1_496FC(v26, 21.0f + v24);
                fn_1_495C8(1);
                fn_1_4955C(0.375f, 0.375f);
                fn_1_4965C(2);
                fn_1_49590(0.5f);
                fn_1_495B0((3U << 30));
                fn_1_4A0D8("NO DATA");
            }
        }
    }
    v29 = fn_1_C8294(loc_3C, v14, 0);
    v31 = fn_1_D2D38() ? 4 : 6;
    v9 = (u8)v14;
    if ((u32)v9 < v31) {
    for (; v9 < v31; v9++) {
            loc_84 = *(struct fn_1_144254_Copy88 *)lbl_1_rodata_26F8;
            loc_84.a[0] = VERSION_SELECT(0x9735, 0x9735, 0x9734);
            *(f32 *)((u8 *)&loc_84 + 4) = (f32)(arg0 + 22 + v9 * 88);
            *(f32 *)((u8 *)&loc_84 + 8) = (f32)(arg1 + 30);
            *(f32 *)((u8 *)&loc_84 + 12) = 10.0f;
            fn_1_4F734((void *)((FontDrawPacket *)&loc_84));
            loc_84.a[0] = VERSION_SELECT(0x9714, 0x9714, 0x9713);
            *(f32 *)((u8 *)&loc_84 + 4) = (f32)(arg0 + 18 + v9 * 88);
            *(f32 *)((u8 *)&loc_84 + 8) = (f32)(arg1 + 26);
            *(f32 *)((u8 *)&loc_84 + 12) = 2.0f;
            fn_1_4F734((void *)((FontDrawPacket *)&loc_84));
    }
    }
    loc_84 = *(struct fn_1_144254_Copy88 *)lbl_1_rodata_26F8;
    loc_84.a[0] = VERSION_SELECT(0x9726, 0x9726, 0x9725);
    fn_1_51678((FontDrawPacket *)&loc_84, loc_84.a[0], 0, 0, 22, fn_1_486C4(loc_84.a[0]));
    *(f32 *)((u8 *)&loc_84 + 4) = 44.0f;
    *(f32 *)((u8 *)&loc_84 + 8) = (f32)(arg1 + 64);
    *(f32 *)((u8 *)&loc_84 + 12) = 100.0f;
    loc_84.a[12] = 9;
    fn_1_4F734((void *)((FontDrawPacket *)&loc_84));
    v48 = fn_1_D2D38() ? 3 : 5;
    for (v9 = 0; v9 < v48; v9++) {
        loc_84 = *(struct fn_1_144254_Copy88 *)lbl_1_rodata_26F8;
        loc_84.a[0] = 0x9709;
        fn_1_51678((FontDrawPacket *)&loc_84, loc_84.a[0], 0, 0, 20, fn_1_486C4(loc_84.a[0]));
        *(f32 *)((u8 *)&loc_84 + 4) = (f32)(144 + v9 * 88);
        *(f32 *)((u8 *)&loc_84 + 8) = (f32)(arg1 + 64);
        *(f32 *)((u8 *)&loc_84 + 12) = 100.0f;
        *(f32 *)((u8 *)&loc_84 + 16) *= 1.1f;
        loc_84.a[12] = 10;
        fn_1_4F734((void *)((FontDrawPacket *)&loc_84));
    }
    loc_84 = *(struct fn_1_144254_Copy88 *)lbl_1_rodata_26F8;
    loc_84.a[0] = VERSION_SELECT(0x9726, 0x9726, 0x9725);
    fn_1_51678((FontDrawPacket *)&loc_84, loc_84.a[0], 110, 0, 22, fn_1_486C4(loc_84.a[0]));
    if (fn_1_D2D38() != 0)
        *(f32 *)((u8 *)&loc_84 + 4) = 399.0f;
    else
        *(f32 *)((u8 *)&loc_84 + 4) = 574.0f;
    *(f32 *)((u8 *)&loc_84 + 8) = (f32)(arg1 + 64);
    *(f32 *)((u8 *)&loc_84 + 12) = 100.0f;
    loc_84.a[12] = 9;
    fn_1_4F734((void *)((FontDrawPacket *)&loc_84));
    if (fn_1_D2D38() != 0) {
        loc_84 = *(struct fn_1_144254_Copy88 *)lbl_1_rodata_26F8;
        if (v29 == 0) {
            loc_84.a[0] = 0x980A;
            fn_1_53830(60, 0.85f, 50, (u8 *)&loc_84 + 0x3C, (u8 *)&loc_84 + 0x38);
        } else {
            loc_84.a[0] = 0x9808;
        }
        *(f32 *)((u8 *)&loc_84 + 4) = 510.0f;
        *(f32 *)((u8 *)&loc_84 + 8) = (f32)(arg1 + 64);
        *(f32 *)((u8 *)&loc_84 + 12) = 100.0f;
        loc_84.a[12] = 10;
        fn_1_4F734((void *)((FontDrawPacket *)&loc_84));
    }
    }
    }
}
#undef FZGX_SC
#if !FZGX_IN(10)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
static const u8 lbl_1_rodata_9648[27][4] = {
    { 0x19, 0xFF, 0x19, 0x00 }, { 0x19, 0xFF, 0x19, 0x00 }, { 0xF4, 0x96, 0x28, 0x00 }, { 0xF4, 0x96, 0x28, 0x00 }, { 0xFF, 0xFF, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00 }, { 0xFF, 0xFF, 0xFF, 0x00 }, { 0xF4, 0x96, 0x28, 0x00 }, { 0xF4, 0x96, 0x28, 0x00 }, { 0xFF, 0xFF, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00 }, { 0xFF, 0xFF, 0xFF, 0x00 }, { 0xF4, 0x96, 0x28, 0x00 }, { 0xFF, 0xFF, 0x00, 0xFF }, { 0x00, 0x00, 0x00, 0x00 },
    { 0x19, 0xFF, 0x19, 0x00 }, { 0x19, 0xFF, 0x19, 0x00 }, { 0xF4, 0x96, 0x28, 0x00 }, { 0xF4, 0x96, 0x28, 0x00 }, { 0x80, 0x80, 0xFF, 0x00 },
    { 0x00, 0x00, 0x00, 0x00 }, { 0xFF, 0xFF, 0xFF, 0x00 }, { 0xF4, 0x96, 0x28, 0x00 }, { 0xF4, 0x96, 0x28, 0x00 }, { 0x80, 0x80, 0xFF, 0x00 },
    { 0x00, 0x00, 0x00, 0x00 }, { 0xFF, 0xFF, 0xFF, 0x00 },
};
static const f32 lbl_1_rodata_96B4[5] = { 354.0f, 84.0f, 22.0f, 0.65f, 192.0f };
FZGX_SC
void fn_1_144A5C(const fn_1_144A5C_Args *args) {
    FontDrawPacket packet;

    packet = (*(FontDrawPacket *)&lbl_1_rodata_26F8);
    packet.image = 0x970C;
    packet.x = args->x;
    packet.y = args->y;
    packet.z = 48.0f;
    fn_1_50A90(&packet, 0x28, 0x10, args->w0, args->h0);
    if (args->h0 > 0x38) {
        packet = (*(FontDrawPacket *)&lbl_1_rodata_26F8);
        packet.image = 0x970F;
        packet.z = 46.0f;
        packet.flags = 10;
        packet.x = (args->x + 5);
        packet.y = (args->y + 0x1C);
        fn_1_4F734(&packet);
        packet.x = (args->x + 5);
        packet.y = (args->y + args->h0 - 0x1C);
        fn_1_4F734(&packet);
        packet.x = (args->x + 5);
        packet.y = (args->y + args->h0 / 2);
        fn_1_4F734(&packet);
        packet.x = (args->x + args->w0 - 5);
        packet.y = (args->y + 0x1C);
        fn_1_4F734(&packet);
        packet.x = (args->x + args->w0 - 5);
        packet.y = (args->y + args->h0 - 0x1C);
        fn_1_4F734(&packet);
        packet.x = (args->x + args->w0 - 5);
        packet.y = (args->y + args->h0 / 2);
        fn_1_4F734(&packet);
    }
    packet = (*(FontDrawPacket *)&lbl_1_rodata_26F8);
    packet.image = 0x970D;
    packet.x = (args->x + (args->w0 - args->w1) / 2);
    packet.y = (args->y + (args->h0 - args->h1) / 2);
    packet.z = 55.0f;
    fn_1_508C4(&packet, args->w1, args->h1);
}
#undef FZGX_SC
#if !FZGX_IN(11)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_144E90(void) {
    lbl_1_bss_8E428 = lbl_1_bss_3C30.unk_E;
    if (lbl_1_bss_8E51D == lbl_1_bss_8E524) {
        fn_1_144F40(0, (void *)0);
    }
}
#undef FZGX_SC
#if !FZGX_IN(12)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_144EE8(void) {
    lbl_1_bss_8E428 = lbl_1_bss_3C30.unk_1394;
    if (lbl_1_bss_8E51D == lbl_1_bss_8E524) {
        fn_1_144F40(1, (void *)0);
    }
}
#undef FZGX_SC
#if !FZGX_IN(13)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
#define lbl_1_bss_8EF68 ((Entry *)&lbl_1_bss_8EF68)
#ifdef __MWERKS__
#define lbl_1_bss_960 (*(s16 *)&lbl_1_bss_960)
#endif
#define lbl_1_rodata_26F8 (*(const FontDrawPacket *)&lbl_1_rodata_26F8)
__declspec(section ".fzgxpool")
static inline BOOL in_4_5(s32 mode) {
    BOOL r = TRUE;
    if (!((u32)(mode - 4) <= 1)) r = FALSE;
    return r;
}
__declspec(section ".fzgxpool")
static inline BOOL in_4_5_9(s32 mode) {
    BOOL r = TRUE;
    if (!in_4_5(mode) && mode != 9) r = FALSE;
    return r;
}
__declspec(section ".fzgxpool")
static inline BOOL in_4_5_9_10(s32 mode) {
    BOOL r = TRUE;
    if (!in_4_5_9(mode) && mode != 10) r = FALSE;
    return r;
}
__declspec(section ".fzgxpool")
static inline BOOL in_4_5_6_9_10(s32 mode) {
    BOOL r = TRUE;
    if (!in_4_5_9_10(mode) && mode != 6) r = FALSE;
    return r;
}
__declspec(section ".fzgxpool")
static inline BOOL in_8_9(s32 mode) {
    BOOL r = TRUE;
    if (!((u32)(mode - 8) <= 1)) r = FALSE;
    return r;
}
__declspec(section ".fzgxpool")
static inline BOOL in_8_9_10(s32 mode) {
    BOOL r = TRUE;
    if (!in_8_9(mode) && mode != 10) r = FALSE;
    return r;
}
__declspec(section ".fzgxpool")
static inline BOOL in_0_1(s32 mode) {
    BOOL r = TRUE;
    if (!((u32)mode <= 1)) r = FALSE;
    return r;
}
__declspec(section ".fzgxpool")
static inline BOOL in_0_2_7_8(s32 mode) {
    BOOL r = FALSE;
    if (mode == 0 || mode == 2 || mode == 8 || mode == 7) r = TRUE;
    return r;
}
__declspec(section ".fzgxpool")
static inline BOOL in_range(const Row *row, s32 hi) {
    return row->unk_20 > hi ? FALSE : row->unk_20 >= 0;
}
#define MIN(a, b) ((a) > (b) ? (b) : (a))
#define CLAMP(x, lo, hi) ((x) < (lo) ? (lo) : (x) > (hi) ? (hi) : (x))
#define CLIP(pos, size, x, w, max) \
    pos = MIN(x, max); \
    size = (MIN((pos + w), max) - pos)
__declspec(section ".fzgxpool")
static inline BOOL in_any(s32 mode) {
    BOOL r = TRUE;
    if (!in_0_2_7_8(mode) && !in_4_5_6_9_10(mode)) r = FALSE;
    return r;
}
FZGX_SC
void fn_1_144F40(s32 mode, u8 *arg1) {
    Row rowbuf;
    Row *row = &rowbuf;
    FontDrawPacket packet;
    s32 i;
    Entry *e;
    GamePlayer *rec;
    s32 idx;
    u32 left;
    s32 k;

    fn_1_52070(0x140);
    fn_80008BEC(row, 0, sizeof(*row));
    if (in_0_2_7_8(mode) || in_4_5_6_9_10(mode)) {
        row->unk_18 = lbl_1_bss_8E530;
        row->unk_1C = lbl_1_bss_8E538;
    } else {
        row->unk_18 = lbl_1_bss_8E534;
        row->unk_1C = lbl_1_bss_8E53C;
    }
    if (arg1 == NULL) {
        row->unk_34 = lbl_1_bss_3C30.unk_6;
    } else {
        row->unk_34 = arg1[0];
    }
    packet = lbl_1_rodata_26F8;
    packet.image = VERSION_SELECT(0x9437, 0x9437, 0x9436);
    fn_1_51914(&packet);
    fn_1_145C6C(mode, (void *)row);

    row->unk_10 = 0;
    row->unk_14 = 0;
    if (in_4_5_6_9_10(mode)) {
        row->x = 0x9E;
        row->y = 0x48;
        row->unk_8 = 1;
        row->unk_C = 1;
        row->unk_10 = -2;
        row->unk_14 = -4;
    } else if (in_8_9_10(mode)) {
        row->x = 0x68;
        row->y = 0x41;
        row->unk_8 = 1;
        row->unk_C = 1;
    } else if (in_0_1(mode)) {
        row->x = 0x6C;
        row->y = 0x38;
        row->unk_8 = 1;
        row->unk_C = 1;
    } else if (lbl_1_bss_8E548 <= 4) {
        row->x = 0x77;
        row->y = 0x48;
        row->unk_8 = 0;
        row->unk_C = 0;
    } else {
        row->x = 0x6C;
        row->y = 0x38;
        row->unk_8 = 1;
        row->unk_C = 1;
    }
    row->unk_68 = in_any(mode) ? 0 : 10;
    row->unk_78 = lbl_801A66A4 - lbl_1_bss_8E528;
    if (row->unk_78 == 16) {
        fn_1_A2D84(0xA9010600);
    }

    for (i = -row->unk_8; i < lbl_1_bss_8E548 + row->unk_C; i++) {
        row->unk_20 = i + (s32)row->unk_18;
        if (in_4_5_6_9_10(mode)) {
            if (!in_range(row, 9)) {
                continue;
            }
            e = &lbl_1_bss_8EF68[row->unk_20];
            row->unk_24 = e->unk_1B;
            row->unk_28 = (char *)e->unk_8;
            row->unk_30 = e->unk_0;
            row->unk_3C = e->unk_4;
            row->unk_40 = e->unk_18;
            row->unk_35 = e->unk_1A;
            row->unk_36 = e->unk_1C;
            row->unk_37 = e->unk_1D;
            row->unk_38 = e->unk_1E;
            row->unk_39 = e->unk_1F;
        } else if (in_8_9_10(mode)) {
            if (!in_range(row, lbl_1_bss_3C30.unk_9 - 1)) {
                continue;
            }
            idx = lbl_1_bss_8E428[row->unk_20];
            row->unk_4C = idx;
            rec = &lbl_1_bss_3C30.unk_D4[idx];
            row->unk_5C = rec->unk_E[lbl_1_bss_3C30.unk_A7];
            row->unk_24 = rec->unk_80;
            row->unk_2C = (const char *)rec->unk_0;
            row->unk_35 = rec->unk_82;
            row->unk_30 = rec->unk_24[lbl_1_bss_3C30.unk_A7];
        } else {
            if (!in_range(row, lbl_1_bss_3C30.unk_9 - 1)) {
                continue;
            }
            idx = lbl_1_bss_8E428[row->unk_20];
            row->unk_4C = idx;
            rec = &lbl_1_bss_3C30.unk_D4[idx];
            row->unk_5C = rec->unk_E[lbl_1_bss_3C30.unk_A7];
            row->unk_54 = rec->unk_4;
            row->unk_62 = rec->unk_9E;
            row->unk_24 = rec->unk_80;
            row->unk_35 = rec->unk_82;
            row->unk_2C = (const char *)rec->unk_0;
            for (k = 0; k < 5; k++) {
                row->unk_56[k] = rec->unk_9[k];
                row->unk_42[k] = rec->unk_4C[k];
            }
            row->unk_30 = rec->unk_24[lbl_1_bss_3C30.unk_A7];
            row->unk_60 = rec->unk_8;
            row->unk_61 = rec->unk_83;
        }
        row->packet[0] = lbl_1_rodata_92C0;
        row->packet[1] = lbl_1_rodata_9318;
        row->packet[2] = lbl_1_rodata_9370;
        if (fn_1_145B58(mode, row)) {
            static const Color_144F40 gold = {0xFA, 0xDC, 0x82, 0xFF};
            Color_144F40 color_add = {0, 0, 0, 0};
            /* Accepted shortcut: font.h types FontDrawPacket.color/color_add as u8[4]; the colours are stored through a
               Color_144F40 view until font.c (FT lane) settles the field type. */
            *(Color_144F40 *)row->packet[2].color = gold;
            *(Color_144F40 *)row->packet[1].color = gold;
            *(Color_144F40 *)row->packet[0].color = gold;
            *(Color_144F40 *)row->packet[2].color_add = color_add;
            *(Color_144F40 *)row->packet[1].color_add = color_add;
            *(Color_144F40 *)row->packet[0].color_add = color_add;
        }
        row->unk_6C = CLAMP(555 - row->unk_78 * 40, 0, 555);
        row->unk_70 = row->unk_6C + CLAMP(610 - row->unk_78 * 40, 0, 55);
        row->unk_74 = row->unk_6C + CLAMP(row->unk_78 * 60 - 1415, -455, 0);
        row->unk_64 = row->x + (row->y * (i - (row->unk_18 - fpscr_trunc(row->unk_18))));
        left = 0;
        lbl_1_bss_8E42C = left;
        lbl_1_bss_8E434 = lbl_1_bss_8E430 = 120 + row->unk_68 + row->unk_6C;
        lbl_1_bss_8E438 = 640;
        lbl_1_bss_8E43C = row->x - 6;
        lbl_1_bss_8E440 = lbl_1_bss_8E548 * row->y;
        CLIP(lbl_1_bss_8E42C, lbl_1_bss_8E430, left, lbl_1_bss_8E430, 639.0f);
        CLIP(lbl_1_bss_8E434, lbl_1_bss_8E438, lbl_1_bss_8E434, 640, 639.0f);
        CLIP(lbl_1_bss_8E43C, lbl_1_bss_8E440, lbl_1_bss_8E43C, lbl_1_bss_8E440, 479.0f);
        fn_1_146550(mode, (void *)row);
        fn_1_146B5C(mode, (void *)row);
        fn_1_146C88(mode, (void *)row);
        fn_1_147188(mode, (void *)row);
        fn_1_147508(mode, (void *)row);
        fn_1_147A04(mode, (void *)row);
        fn_1_148444(mode, (void *)row);
        fn_1_148738(mode, (void *)row);
        fn_1_148950(mode, (void *)row);
        fn_1_1490FC(mode, (void *)row);
    }
    fn_1_1492E0(mode, (void *)row);
    if (lbl_1_bss_960 != 10) {
        fn_1_1498B8(mode, row->unk_1C, lbl_1_bss_8E548, row->y, row->x, row->unk_10, row->unk_14);
    }
    fn_1_52088();
}
#undef lbl_1_bss_8EF68
#ifdef __MWERKS__
#undef lbl_1_bss_960
#endif
#undef lbl_1_rodata_26F8
#undef MIN
#undef CLAMP
#undef CLIP
#undef FZGX_SC
#if !FZGX_IN(14)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
__declspec(section ".fzgxpool")
static inline s32 fn_1_145B58_test(s32 arg0, s32 range, s32 one) {
    s32 d, c, b, a;
    b = one; c = one; d = one; a = one;
    if (range == 0) a = 0;
    if (a == 0 && arg0 != 9) d = 0;
    if (d == 0 && arg0 != 10) c = 0;
    if (c == 0 && arg0 != 6) b = 0;
    return b;
}
FZGX_SC
BOOL fn_1_145B58(s32 arg0, SelResultRow *arg1) {
    u32 r;
    if (arg0 == 10 || arg0 == 6) {
        return arg1->unk_20 == 0;
    }
    if (fn_1_145B58_test(arg0, (u32)(arg0 - 4) <= 1, 1) != 0) {
        r = 0;
        if ((s32)((u32)fn_1_155F7C()) != 0) {
            if (arg1->unk_20 == (s32)((u32)fn_1_155F8C())) {
                r = 1;
            }
        }
        return r;
    }
    return lbl_1_bss_3C30.unk_8 > arg1->unk_4C;
}
#undef FZGX_SC
#if !FZGX_IN(15)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
void fn_1_145C6C(s32 mode, Row_145C6C *row);
#undef FZGX_SC
#if !FZGX_IN(16)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_1461C8(s32 mode, u32 index) {
    u8 idx;
    u8 pass;
    s32 width;
    s32 total;
    FontDrawPacket packet;
    s32 left;
    const char *text;

    total = 0;
    packet = *(FontDrawPacket *)lbl_1_rodata_26F8;
    packet.image = 0x9909;
    packet.x = 320.0f;
    packet.y = 24.0f;
    packet.z = 50.0f;
    packet.flags = 6;
    fn_1_4F734(&packet);

    fn_1_49410();
    fn_1_494DC(0x1d);
    fn_1_496FC(320.0f, 29.0f);
    fn_1_495C8(1);
    fn_1_495B0(0x80000000);
    fn_1_4954C(40.0f);
    fn_1_49590(0.5f);
    switch (mode) {
    case 0:
        fn_1_4AE0C("RESULTS");
        break;
    case 1:
        fn_1_4AE0C("TOTAL RANKING");
        break;
    case 2:
        fn_1_4AE0C("VS RESULTS");
        break;
    case 3:
        fn_1_4AE0C("VS TOTAL RANKING");
        break;
    case 4:
    case 5:
    case 6:
        fn_1_4AE0C("TIME ATTACK");
        break;
    case 7:
        fn_1_4AE0C("PRACTICE");
        break;
    }

    idx = index;
    /* pass 0 measures the line, pass 1 draws it centred */
    for (pass = 0; pass <= 1; pass++) {
        left = (320.0f - (total / 2));
        width = 0;
        text = (const char *)((uptr *)lbl_1_data_2AA24)[((u8 *)&lbl_1_data_2B0D4)[idx]];
        fn_1_49410();
        fn_1_494DC(0x1e);
        fn_1_495B0(0x80000000);
        fn_1_4954C(40.0f);
        fn_1_495C8(8);
        fn_1_49590(0.5f);
        fn_1_4966C(-1.0f, 0.0f);
        if (pass) {
            fn_1_496FC(left, 72.0f);
            fn_1_4A0D8(text);
        }
        width += fn_1_4B068(text);
        width += 10;

        text = (const char *)((uptr *)(lbl_1_data_2BD54 + idx * (6 * sizeof(void *))))[lbl_801A66B4];
        fn_1_49410();
        fn_1_494DC(0x2a);
        fn_1_4955C(0.5833333134651184f, 0.5833333134651184f);
        fn_1_495B0(0x80000000);
        fn_1_4954C(40.0f);
        fn_1_495C8(8);
        fn_1_49590(0.5f);
        fn_1_4966C(-1.0f, 0.0f);
        fn_1_49738((void *)fn_1_5233C);
        fn_1_49748(1.0f);
        if (pass) {
            fn_1_496FC((left + width), 72.0f);
            fn_1_4A0D8(text);
        }
        width += fn_1_4B068(text);
        total = width;
    }
}
#undef FZGX_SC
#if !FZGX_IN(17)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
BOOL fn_1_146550_isC(s32 mode);
void fn_1_146550(s32 mode, fn_1_146550_Row *__restrict row);
__declspec(section ".fzgxpool") static void fzgx_fill_B_fn_1_146550_0(void) {
    volatile f32 s; volatile f64 d; const char *volatile p;  /* fzgx-allow: S2 filler sinks */
    p = "GOMAR & SHIOH";
    p = "GOMAR , SHIOH";
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
    /* PAL retail text of the keyboard labels and the help line, in the order English, German, French, Spanish, Italian, Japanese (retail
       lbl_1_data_4C488 .. 4C63C; fn_1_146550 reads the same strings from sel_static_disp_b.c). Host-only: the MWCC filler keeps USA's literals. */
    p = "Capital Letters";
    p = "Gro\337buchstaben";
    p = "Majuscules";
    p = "May\372sculas";
    p = "Maiuscole";
    p = "\211p\220\224";
    p = " Small Letters ";
    p = "Kleinbuchstaben";
    p = "Minuscules";
    p = "Min\372sculas";
    p = "Minuscole";
    p = "\213L\215\206";
    p = "     Signs     ";
    p = "Zeichen";
    p = "Symboles";
    p = "S\355mbolos";
    p = "Simboli";
    p = "\202\251\202\310";
    p = "    Numbers   ";
    p = "Zahlen";
    p = "Chiffres";
    p = "N\372meros";
    p = "Numeri";
    p = "\203J\203i";
    p = "\203\240 Delete \203\237 Enter \203\264[%s]";
    p = "\203\240 L\366schen \203\237 Auswahl \203\264[%s]";
    p = "\203\240 Effacer \203\237 S\351lectionner \203\264[%s]";
    p = "\203\240 Borrar \203\237 Seleccionar \203\264[%s]";
    p = "\203\240 Cancella \203\237 Seleziona \203\264[%s]";
    p = "\203\240 \217\301\202\267 \203\237 \214\210\222\350 \203\264[%s]";
#else
    p = "Capital Letters";
    p = "GER Capital Letters";
    p = "FRE Capital Letters";
    p = "SPA Capital Letters";
    p = "ITA Capital Letters";
    p = "\211p\220\224";
    p = " Small Letters ";
    p = "GER Small Letters";
    p = "FRE Small Letters";
    p = "SPA Small Letters";
    p = "ITA Small Letters";
    p = "\213L\215\206";
    p = "     Signs     ";
    p = "GER Signs";
    p = "FRE Signs";
    p = "SPA Signs";
    p = "ITA Signs";
    p = "\202\251\202\310";
    p = "    Numbers   ";
    p = "GER Numbers";
    p = "FRE Numbers";
    p = "SPA Numbers";
    p = "ITA Numbers";
    p = "\203J\203i";
    p = "\203\240 Delete \203\237 Enter \203\264[%s]";
    p = "GER \203\240 Delete \203\237 Enter \203\264[%s]";
    p = "FRE \203\240 Delete \203\237 Enter \203\264[%s]";
    p = "SPA \203\240 Delete \203\237 Enter \203\264[%s]";
    p = "ITA \203\240 Delete \203\237 Enter \203\264[%s]";
    p = "\203\240 \217\301\202\267 \203\237 \214\210\222\350 \203\264[%s]";
#endif
    p = "\201\347";
    p = "  ";
    p = "\201\350";
    s = 70.0f;
    s = 112.0f;
    s = 492.0f;
    s = 33.0f;
    s = 19.0f;
    s = 24.0f;
    s = 50.0f;
    s = 29.0f;
    s = 72.0f;
    s = 47.0f;
}
#undef FZGX_SC
#if !FZGX_IN(18)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
void fn_1_146B5C(s32 unused, u8 *arg1);
#undef FZGX_SC
#if !FZGX_IN(19)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
__declspec(section ".fzgxpool")
static inline BOOL fn_1_146C88_in8(s32 mode) {
    BOOL r = TRUE;
    if (!((u32)(mode - 8) <= 1)) {
        r = FALSE;
    }
    return r;
}
__declspec(section ".fzgxpool")
static inline BOOL fn_1_146C88_isA(s32 mode) {
    BOOL r = TRUE;
    if (!fn_1_146C88_in8(mode) && mode != 10) {
        r = FALSE;
    }
    return r;
}
__declspec(section ".fzgxpool")
static inline BOOL fn_1_146C88_in4(s32 mode) {
    BOOL r = TRUE;
    if (!((u32)(mode - 4) <= 1)) {
        r = FALSE;
    }
    return r;
}
__declspec(section ".fzgxpool")
static inline BOOL fn_1_146C88_isB1(s32 mode) {
    BOOL r = TRUE;
    if (!fn_1_146C88_in4(mode) && mode != 9) {
        r = FALSE;
    }
    return r;
}
__declspec(section ".fzgxpool")
static inline BOOL fn_1_146C88_isB2(s32 mode) {
    BOOL r = TRUE;
    if (!fn_1_146C88_isB1(mode) && mode != 10) {
        r = FALSE;
    }
    return r;
}
__declspec(section ".fzgxpool")
static inline BOOL fn_1_146C88_isB(s32 mode) {
    BOOL r = TRUE;
    if (!fn_1_146C88_isB2(mode) && mode != 6) {
        r = FALSE;
    }
    return r;
}
FZGX_SC
void fn_1_146C88(s32 mode, fn_1_146C88_Obj *__restrict obj) {
    s32 x;
    s32 y;
    u8 idx;
    s32 n;
    void *p;
    FontDrawPacket packet;

    x = (obj->unk_68 + 0x78) + obj->unk_6C;
    y = obj->unk_64 + 0x17;

    if (fn_1_146C88_isA(mode) || fn_1_146C88_isB(mode)) {
        packet = obj->packet[2];
        packet.image = VERSION_SELECT(0x9718, 0x9718, 0x9717);
        packet.x = x;
        packet.y = y;
        packet.z = 46.0f;
        packet.flags |= 10;
        fn_1_4F734((void *)&packet);
    }

    packet = obj->packet[2];
    packet.image = VERSION_SELECT(0x9719, 0x9719, 0x9718);
    packet.x = x;
    packet.y = y;
    packet.z = 45.0f;
    packet.flags |= 10;
    fn_1_4F734((void *)&packet);

    packet = obj->packet[2];
    packet.image = VERSION_SELECT(0x9717, 0x9717, 0x9716);
    packet.x = x;
    packet.y = y;
    packet.z = 40.0f;
    packet.flags |= 10;
    fn_1_4F734((void *)&packet);

    {
        fn_1_146C88_Tbl tblA = {{0x9736, 0x9737, 0x9738, 0x9739}};
        fn_1_146C88_Tbl tblB = {{0x973A, 0x973B, 0x973C, 0x973D}};

        if (fn_1_146C88_isB(mode)) {
            idx = 0;
        } else {
            p = fn_1_868C0(obj->unk_4C);
            if (p != NULL) {
                idx = ((Car *)p)->cv % 4;
            } else {
                idx = 0;
            }
        }

        packet = lbl_1_rodata_9370;
        if (lbl_1_bss_8E52C != 0) {
            packet.image = tblA.a[idx];
            fn_1_51564(0, 0, 36, 36, 6, 7);
            packet.x = x;
            packet.y = y;
            packet.z = 42.0f;
            n = obj->unk_24;
        } else {
            packet.image = tblB.a[idx];
            fn_1_51564(0, 0, 64, 64, 6, 7);
            n = obj->unk_35 > 41 ? 41 : obj->unk_35;
            packet.x = x;
            packet.y = (y - 2);
            packet.z = 38.0f;
        }
        fn_1_5158C(&packet, packet.image, n % 6, n / 6);
        packet.flags |= 10;
        fn_1_4F734((void *)&packet);
    }
}
#undef FZGX_SC
#if !FZGX_IN(20)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
__declspec(section ".fzgxpool")
static inline BOOL fn_1_147188_mode_8_9(s32 mode) {
    BOOL r = TRUE;
    if (!((u32)(mode - 8) <= 1)) r = FALSE;
    return r;
}
__declspec(section ".fzgxpool")
static inline BOOL fn_1_147188_mode_8_9_10(s32 mode) {
    BOOL r = TRUE;
    if (!fn_1_147188_mode_8_9(mode) && mode != 10) r = FALSE;
    return r;
}
__declspec(section ".fzgxpool")
static inline BOOL fn_1_147188_mode_4_5(s32 mode) {
    BOOL r = TRUE;
    if (!((u32)(mode - 4) <= 1)) r = FALSE;
    return r;
}
__declspec(section ".fzgxpool")
static inline BOOL fn_1_147188_mode_4_5_9(s32 mode) {
    BOOL r = TRUE;
    if (!fn_1_147188_mode_4_5(mode) && mode != 9) r = FALSE;
    return r;
}
__declspec(section ".fzgxpool")
static inline BOOL fn_1_147188_mode_4_5_9_10(s32 mode) {
    BOOL r = TRUE;
    if (!fn_1_147188_mode_4_5_9(mode) && mode != 10) r = FALSE;
    return r;
}
__declspec(section ".fzgxpool")
static inline BOOL fn_1_147188_mode_4_5_6_9_10(s32 mode) {
    BOOL r = TRUE;
    if (!fn_1_147188_mode_4_5_9_10(mode) && mode != 6) r = FALSE;
    return r;
}
FZGX_SC
void fn_1_147188(s32 mode, const fn_1_147188_Row *row) {
    FontDrawPacket packet;
    s32 show;
    show = FALSE;
    if (mode == 8 || mode == 2 || mode == 3) {
        show = TRUE;
    }
    if (!show) {
        return;
    }
    if (fn_1_147188_mode_8_9_10(mode)) {
        return;
    }
    packet = row->packet[2];
    packet.image = 0x9907;
    packet.x = (row->unk_6C + 0x8A);
    packet.y = (row->unk_64 + 3);
    packet.z = 41.0f;
    fn_1_4F734(&packet);

    packet = lbl_1_rodata_9370;
    if (mode == 10 || mode == 6) {
        show = row->unk_20 == 0;
    } else if (fn_1_147188_mode_4_5_6_9_10(mode)) {
        show = 0;
        if (fn_1_155F7C() != 0 && row->unk_20 == fn_1_155F8C()) {
            show = 1;
        }
    } else {
        show = lbl_1_bss_3C30.unk_8 > row->unk_4C;
    }
    if (show) {
        packet.image = 0x971E;
        fn_1_51564(0, 0, 0x18, 0x14, 2, 2);
        fn_1_5158C(&packet, packet.image, (row->unk_4C % 2), (row->unk_4C / 2));
    } else {
        packet.image = 0x971F;
        fn_1_51564(0, 0, 0x18, 0x14, 2, 2);
        fn_1_5158C(&packet, packet.image, (row->unk_20 % 2), (row->unk_20 / 2 % 2));
        if (lbl_1_bss_8E548 > 4) {
            static const Color_144F40 color = { 0x00, 0x00, 0x00, 0x00 };
            static const Color_144F40 color_add = { 0xC0, 0xC0, 0xC0, 0x00 };
            /* Accepted shortcut: font.h types FontDrawPacket.color/color_add as u8[4]; the colours are stored through a
               Color_144F40 view until font.c (FT lane) settles the field type. */
            *(Color_144F40 *)packet.color = color;
            *(Color_144F40 *)packet.color_add = color_add;
        }
    }
    packet.x = (row->unk_6C + 0xA4);
    packet.y = (row->unk_64 + 0x15);
    packet.z = 33.0f;
    fn_1_4F734(&packet);
}
#undef FZGX_SC
#if !FZGX_IN(21)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
#define lbl_801A66A4 (*(s32 *)&lbl_801A66A4)
BOOL fn_1_147508_inRange(s32 m, s32 lo, s32 hi);
BOOL fn_1_147508_isModeA(s32 m);
BOOL fn_1_147508_isModeB2(s32 m);
BOOL fn_1_147508_isModeB1(s32 m);
BOOL fn_1_147508_isModeB(s32 m);
BOOL fn_1_147508_isValidChar(u32 c);
#define IS_MODE_A(m) fn_1_147508_isModeA(m)
#define IS_MODE_B(m) fn_1_147508_isModeB(m)
#define IS_VALID_CHAR(c) fn_1_147508_isValidChar(c)
void fn_1_147508_setPacket(FontDrawPacket *p, u32 image, f32 x, f32 y);
void fn_1_147508(s32 mode, fn_1_147508_Entry *entry);
#undef lbl_801A66A4
#undef IS_MODE_A
#undef IS_MODE_B
#undef IS_VALID_CHAR
__declspec(section ".fzgxpool") static void fzgx_fill_B_fn_1_147508_0(void) {
    volatile f32 s; volatile f64 d; const char *volatile p;  /* fzgx-allow: S2 filler sinks */
    s = 255.0f;
    s = 60.0f;
}
static const u32 fzgx_fillt_B_fn_1_147508_1[1] = {0xFFFF00FF};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_147508_1(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_147508_1; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_147508_2[1] = {0x00000000};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_147508_2(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_147508_2; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_147508_3[24] = {0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_147508_3(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_147508_3; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_147508_4[6] = {0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_147508_4(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_147508_4; }  /* fzgx-allow: S2 filler keep */
__declspec(section ".fzgxpool") static void fzgx_fill_B_fn_1_147508_5(void) {
    volatile f32 s; volatile f64 d; const char *volatile p;  /* fzgx-allow: S2 filler sinks */
    s = 0.01f;
    d = 0.0005;
    s = 13.333334f;
    s = 166.0f;
    s = 348.33334f;
    s = 9.0f;
    s = 7.0f;
    s = 170.0f;
}
#undef FZGX_SC
#if !FZGX_IN(22)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
#define lbl_801A66B4 (*(s32 *)&lbl_801A66B4)
BOOL fn_1_147A04_range4(s32 mode);
BOOL fn_1_147A04_range49(s32 mode);
BOOL fn_1_147A04_range49A(s32 mode);
BOOL fn_1_147A04_special(s32 mode);
BOOL fn_1_147A04_range8(s32 mode);
BOOL fn_1_147A04_range89A(s32 mode);
BOOL fn_1_147A04_range0(s32 mode);
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#undef lbl_801A66B4
#undef MIN
#undef FZGX_SC
#if !FZGX_IN(23)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
__declspec(section ".fzgxpool")
static inline BOOL fn_1_148444_isA(s32 mode) {
    BOOL r = FALSE;
    if (mode == 8 || mode == 2 || mode == 3) {
        r = TRUE;
    }
    return r;
}
__declspec(section ".fzgxpool")
static inline BOOL fn_1_148444_isB(s32 mode) {
    BOOL r = TRUE;
    if (!((u32)mode <= 1)) {
        r = FALSE;
    }
    return r;
}
__declspec(section ".fzgxpool")
static inline BOOL fn_1_148444_isC(s32 mode) {
    BOOL r = FALSE;
    if (mode == 1 || mode == 3) {
        r = TRUE;
    }
    return r;
}
FZGX_SC
void fn_1_148444(s32 mode, fn_1_148444_Obj *obj) {
    s32 x;
    s32 y;
    s32 value;
    s32 width;
    FontDrawPacket packet;
    char buf[0x100];

    if (!fn_1_148444_isA(mode) && !fn_1_148444_isB(mode)) {
        return;
    }
    if (!fn_1_148444_isC(mode)) {
        return;
    }
    if (obj->unk_5C == 0xFF) {
        return;
    }
    x = obj->unk_68 + obj->unk_74;
    y = obj->unk_64 + 14;
    x += 0x1A7;
    if (mode == 3) {
        x -= 10;
    }
    fn_1_49410();
    fn_1_494DC(0x1B);
    fn_1_49738(fn_1_149C2C);
    fn_1_496FC(x, y);
    fn_1_4954C(47.0f);
    fn_1_495C8(2);
    if (fn_1_148444_isB(mode)) {
        value = obj->unk_56[lbl_1_bss_3C30.unk_A7];
    } else {
        value = obj->unk_56[0];
    }
    if (fn_1_148444_isA(mode)) {
        sprintf(buf, "%02d", value < 0 ? 0 : (value > 99 ? 99 : value));
    } else {
        sprintf(buf, "%03d", value < 0 ? 0 : (value > 999 ? 999 : value));
    }
    fn_1_4A0D8(buf);
    width = fn_1_4B068(buf);
    packet = lbl_1_rodata_9318;
    packet.image = 0x9905;
    fn_1_51678(&packet, 0x9905, 100, 0, 10, 16);
    packet.x = (x - width);
    packet.y = y;
    packet.z = 47.0f;
    packet.flags |= 7;
    fn_1_4F734(&packet);
}
#undef FZGX_SC
#if !FZGX_IN(24)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
__declspec(section ".fzgxpool")
static inline BOOL fn_1_148738_mode_4_5(s32 mode) {
    BOOL r = TRUE;
    if (!((u32)(mode - 4) <= 1)) r = FALSE;
    return r;
}
__declspec(section ".fzgxpool")
static inline BOOL fn_1_148738_mode_4_5_9(s32 mode) {
    BOOL r = TRUE;
    if (!fn_1_148738_mode_4_5(mode) && mode != 9) r = FALSE;
    return r;
}
__declspec(section ".fzgxpool")
static inline BOOL fn_1_148738_mode_4_5_9_10(s32 mode) {
    BOOL r = TRUE;
    if (!fn_1_148738_mode_4_5_9(mode) && mode != 10) r = FALSE;
    return r;
}
__declspec(section ".fzgxpool")
static inline BOOL fn_1_148738_mode_4_5_6_9_10(s32 mode) {
    BOOL r = TRUE;
    if (!fn_1_148738_mode_4_5_9_10(mode) && mode != 6) r = FALSE;
    return r;
}
FZGX_SC
void fn_1_148738(s32 mode, const fn_1_148738_Row *row) {
    s32 x = 0x17F + row->unk_68 + row->unk_74;
    s32 y = row->unk_64 + 0x10;
    FontDrawPacket packet;

    if (fn_1_148738_mode_4_5_6_9_10(mode)) {
        packet = lbl_1_rodata_9318;
        packet.image = 0x971D;
        packet.x = x;
        packet.y = y;
        packet.z = 46.0f;
        fn_1_4F734(&packet);
        packet = lbl_1_rodata_9318;
        packet.image = 0x970B;
        packet.x = (x - 4) + (f32)row->unk_36 * (fn_1_48690(0x971D) - 2) / 100.0f;
        packet.y = (y - 10);
        packet.z = 45.0f;
        fn_1_4F734(&packet);
    }
}
#undef FZGX_SC
#if !FZGX_IN(25)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
__declspec(section ".fzgxpool")
static inline BOOL fn_1_148950_mode_1_3(s32 mode) {
    BOOL r = FALSE;
    if (mode == 1 || mode == 3) {
        r = TRUE;
    }
    return r;
}
__declspec(section ".fzgxpool")
static inline BOOL fn_1_148950_mode_0_2_7_8(s32 mode) {
    BOOL r = FALSE;
    if (mode == 0 || mode == 2 || mode == 8 || mode == 7) {
        r = TRUE;
    }
    return r;
}
__declspec(section ".fzgxpool")
static inline BOOL fn_1_148950_mode_4_5(s32 mode) {
    BOOL r = TRUE;
    if (!((u32)(mode - 4) <= 1)) r = FALSE;
    return r;
}
__declspec(section ".fzgxpool")
static inline BOOL fn_1_148950_mode_4_5_9(s32 mode) {
    BOOL r = TRUE;
    if (!fn_1_148950_mode_4_5(mode) && mode != 9) r = FALSE;
    return r;
}
__declspec(section ".fzgxpool")
static inline BOOL fn_1_148950_mode_4_5_9_10(s32 mode) {
    BOOL r = TRUE;
    if (!fn_1_148950_mode_4_5_9(mode) && mode != 10) r = FALSE;
    return r;
}
__declspec(section ".fzgxpool")
static inline BOOL fn_1_148950_mode_4_5_6_9_10(s32 mode) {
    BOOL r = TRUE;
    if (!fn_1_148950_mode_4_5_9_10(mode) && mode != 6) r = FALSE;
    return r;
}
FZGX_SC
void fn_1_148950(s32 mode, const fn_1_148950_Row *row) {
    FontDrawPacket packet;
    char buf[0x100];
    s32 x;
    s32 y;
    u8 diff;

    packet = lbl_1_rodata_9318;
    packet.image = 0x9700;
    packet.x = (0x1AB + row->unk_68 + row->unk_74);
    packet.y = (row->unk_64 + 14);
    if (mode == 3) {
        packet.x += -10.0f;
    }
    packet.z = 47.0f;
    fn_1_4F734(&packet);
    x = mode == 3 ? 445 : 455;
    y = row->unk_64 + 12;
    if (!fn_1_148950_mode_1_3(mode) && row->unk_5C == 0xFF) {
        fn_1_49410();
        fn_1_494DC(0x15);
        fn_1_495B0(0x80000000);
        fn_1_49738(fn_1_149B24);
        fn_1_496FC((row->unk_74 + 0x1C0), y);
        fn_1_4954C(47.0f);
        fn_1_4955C(0.8f, 1.0f);
        fn_1_4966C(-1.0f, 0.0f);
        fn_1_4A0D8("RUNNING");
    } else if (!fn_1_148950_mode_1_3(mode) && row->unk_5C == 0xFE) {
        fn_1_49410();
        fn_1_494DC(0x15);
        fn_1_495B0(0x80000000);
        fn_1_49738(fn_1_149B24);
        fn_1_496FC((row->unk_74 + 0x1C0), y);
        fn_1_4954C(47.0f);
        fn_1_4955C(0.8f, 1.0f);
        fn_1_4966C(-1.0f, 0.0f);
        fn_1_4A0D8("DISQUALIFIED");
    } else if (fn_1_148950_mode_0_2_7_8(mode) || fn_1_148950_mode_4_5_6_9_10(mode)) {
        if (fn_1_148950_mode_4_5_6_9_10(mode)) {
            switch (lbl_1_bss_8E559) {
            case 0:
            default:
                sprintf(buf, "%02d:%02d;%03d", (row->unk_30 >> 20) & 0xFF,
                        (row->unk_30 >> 12) & 0xFF, row->unk_30 & 0xFFF);
                break;
            case 1:
                sprintf(buf, "%04d", row->unk_40);
                packet = lbl_1_rodata_9318;
                packet.image = 0x9704;
                packet.x = (row->unk_74 + (row->unk_68 + 0x205));
                packet.y = (row->unk_64 + 21);
                packet.z = 47.0f;
                fn_1_4F734(&packet);
                break;
            case 2:
                sprintf(buf, "%02d:%02d;%03d", (row->unk_3C >> 20) & 0xFF,
                        (row->unk_3C >> 12) & 0xFF, row->unk_3C & 0xFFF);
                break;
            }
        } else {
            sprintf(buf, "%02d:%02d;%03d", (row->unk_30 >> 20) & 0xFF,
                    (row->unk_30 >> 12) & 0xFF, row->unk_30 & 0xFFF);
        }
        fn_1_49410();
        fn_1_494DC(0x12);
        fn_1_495B0(0x80000000);
        fn_1_496FC((row->unk_74 + 0x1C0), y);
        fn_1_49738(fn_1_149C2C);
        fn_1_4954C(47.0f);
        fn_1_4A0D8(buf);
    } else {
        fn_1_49410();
        fn_1_494DC(0x12);
        fn_1_496FC((x + row->unk_74), y);
        fn_1_49738(fn_1_149C2C);
        fn_1_4954C(47.0f);
        fn_1_4AE0C("%04d", row->unk_54);
        packet = lbl_1_rodata_9318;
        packet.image = 0x9721;
        packet.x = (0x42 + x + row->unk_74);
        packet.y = (row->unk_64 + 15);
        packet.z = 47.0f;
        fn_1_4F734(&packet);
        if (row->unk_60 != row->unk_61) {
            packet = lbl_1_rodata_92C0;
            packet.x = (row->unk_70 + 24);
            packet.y = (row->unk_64 + 12);
            packet.z = 40.0f;
            packet.alpha = lbl_801A66A4 % 60 > 30 ? 1.0f : 0.0f;
            if (row->unk_60 < row->unk_61) {
                packet.image = 0x9702;
                fn_1_4F734(&packet);
                diff = row->unk_61 - row->unk_60;
            } else {
                packet.image = 0x9701;
                fn_1_4F734(&packet);
                diff = row->unk_60 - row->unk_61;
            }
            fn_1_49410();
            fn_1_494DC(0x1A);
            fn_1_496FC((row->unk_70 + 24), (row->unk_64 + 28));
            fn_1_49738(fn_1_149BF4);
            fn_1_4954C(47.0f);
            fn_1_4AE0C("%2d", diff);
        }
    }
}
#undef FZGX_SC
#if !FZGX_IN(26)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_1490FC(s32 mode, fn_1_1490FC_Row *__restrict row) {
    s32 n;
    s32 x = row->unk_74 + 0x21D;
    s32 y = row->unk_64 - 4;
    FontDrawPacket packet;

    if (mode == 3 && (n = row->unk_62) >= 1) {
        packet = lbl_1_rodata_9318;
        packet.image = 0x9908;
        packet.x = x;
        packet.y = y;
        packet.z = 46.0f;
        fn_1_4F734(&packet);
        packet = lbl_1_rodata_9318;
        packet.image = 0x990C;
        packet.x = (x + 11);
        packet.y = (y + 12);
        packet.z = 45.0f;
        fn_1_4F734(&packet);
        fn_1_49410();
        fn_1_494DC(0x1F);
        fn_1_495C8(1);
        fn_1_496FC((x + 0x22), (y + 0x18));
        fn_1_4954C(44.0f);
        fn_1_49738(fn_1_149C2C);
        fn_1_4AE0C("%d", n >= 99 ? 99 : n);
    }
}
#undef FZGX_SC
#if !FZGX_IN(27)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
#define FONT_SETUP(n)            \
    fn_1_49410();                \
    fn_1_494DC(n);               \
    fn_1_495B0(0x80000000);      \
    fn_1_49590(0.5f);            \
    fn_1_4955C(0.8f, 0.8f)
__declspec(section ".fzgxpool")
static inline s32 fn_1_1492E0_range(s32 mode) {
    s32 result = 1;
    if (!((u32)(mode - 4) <= 1)) result = 0;
    return result;
}
__declspec(section ".fzgxpool")
static inline s32 fn_1_1492E0_mode9(s32 mode) {
    s32 result = 1;
    if (!fn_1_1492E0_range(mode) && mode != 9) result = 0;
    return result;
}
__declspec(section ".fzgxpool")
static inline s32 fn_1_1492E0_mode10(s32 mode) {
    s32 result = 1;
    if (!fn_1_1492E0_mode9(mode) && mode != 10) result = 0;
    return result;
}
__declspec(section ".fzgxpool")
static inline s32 fn_1_1492E0_visible(s32 mode) {
    s32 result = 1;
    if (!fn_1_1492E0_mode10(mode) && mode != 6) result = 0;
    return result;
}
FZGX_SC
void fn_1_1492E0(s32 arg0, void *arg1) {

    char buf[256];
    struct fn_1_1492E0_Copy88 packet;
    struct Results56 a;
    struct Results56 b;
    struct Results56 c;
    s32 pos;
    s32 x;
    s32 y;
    s32 z;
    s32 i;

    if (fn_1_1492E0_visible(arg0)) {
        packet = *(struct fn_1_1492E0_Copy88 *)lbl_1_rodata_26F8;
        packet.a[0] = 0x9726;
        fn_1_51678((FontDrawPacket *)&packet, 0x9726, 0, 0, 87, 40);
        ((f32 *)packet.a)[1] = 74.0f;
        ((f32 *)packet.a)[2] = 92.0f;
        ((f32 *)packet.a)[3] = 60.0f;
        fn_1_4F734((void *)((FontDrawPacket *)&packet));
        for (i = 0, pos = 161; i < 9; i++, pos += 40) {
            packet = *(struct fn_1_1492E0_Copy88 *)lbl_1_rodata_26F8;
            packet.a[0] = 0x9726;
            fn_1_51678((FontDrawPacket *)&packet, packet.a[0], 47, 0, 40, 40);
            ((f32 *)packet.a)[1] = pos;
            ((f32 *)packet.a)[2] = 92.0f;
            ((f32 *)packet.a)[3] = 60.0f;
            fn_1_4F734((void *)((FontDrawPacket *)&packet));
        }
        packet = *(struct fn_1_1492E0_Copy88 *)lbl_1_rodata_26F8;
        packet.a[0] = 0x9726;
        fn_1_51678((FontDrawPacket *)&packet, 0x9726, 87, 0, 45, 40);
        ((f32 *)packet.a)[1] = pos;
        ((f32 *)packet.a)[2] = 92.0f;
        ((f32 *)packet.a)[3] = 60.0f;
        fn_1_4F734((void *)((FontDrawPacket *)&packet));
        fn_1_156218(((Row *)arg1)->unk_34, &a, &b, &c);
        if (lbl_1_bss_8E559 == 0) { x = -1; y = 115; z = 319; }
        if (lbl_1_bss_8E559 == 1) { x = 101; y = -1; z = 326; }
        if (lbl_1_bss_8E559 == 2) { x = 106; y = 341; z = -1; }
        if (x != -1) { FONT_SETUP(21); fn_1_496FC((f32)x, 105.0f); fn_1_4AE0C("TOTAL TIME"); }
        if (y != -1) { FONT_SETUP(21); fn_1_496FC((f32)y, 105.0f); fn_1_4AE0C("MAX SPEED"); }
        if (z != -1) { FONT_SETUP(21); fn_1_496FC((f32)z, 105.0f); fn_1_4AE0C("BEST LAP"); }
        if (x != -1) {
            FONT_SETUP(18);
            sprintf(buf, "%02d:%02d;%03d", (a.a[0] >> 20) & 255, (a.a[0] >> 12) & 255, a.a[0] & 4095);
            fn_1_496FC((x + 106), 105.0f);
            fn_1_4A0D8(buf);
        }
        if (y != -1) {
            FONT_SETUP(18);
            sprintf(buf, "  %04d", *(u16 *)((u8 *)&b + 0x18));
            fn_1_496FC((y + 89), 105.0f);
            fn_1_4A0D8(buf);
            packet = *(struct fn_1_1492E0_Copy88 *)lbl_1_rodata_26F8;
            packet.a[0] = 0x9704;
            ((f32 *)packet.a)[1] = (y + 156);
            ((f32 *)packet.a)[2] = 110.0f;
            fn_1_4F734((void *)((FontDrawPacket *)&packet));
        }
        if (z != -1) {
            FONT_SETUP(18);
            sprintf(buf, "%02d:%02d;%03d", (c.a[1] >> 20) & 255, (c.a[1] >> 12) & 255, c.a[1] & 4095);
            fn_1_496FC((z + 101), 105.0f);
            fn_1_4A0D8(buf);
        }
    }
}
#undef FZGX_SC
#if !FZGX_IN(28)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_1498B8(s32 arg0, f32 arg6, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    struct fn_1_1498B8_Copy88 loc_8;
    if (((struct fn_1_1498B8_lbl_801A66A4 *)&lbl_801A66A4)->unk_0 - lbl_1_bss_8E528 >= lbl_1_bss_8E554 && arg0 != 5) {
        if (arg6 < (lbl_1_bss_8E550 - arg1)) {
            loc_8 = *(struct fn_1_1498B8_Copy88 *)&lbl_1_rodata_26F8;
            loc_8.a[0] = 0x971C;
            fn_1_51678((FontDrawPacket *)&loc_8, (*((0) + loc_8.a)), 20, 0, 20, 12);
            *(f32 *)((u8 *)&loc_8 + 4) = 302.0f;
            {
                s32 v7 = arg1 * arg2 - 6;
                v7 += arg5;
                *(f32 *)((u8 *)&loc_8 + 8) = (f32)(arg3 + v7);
            }
            *(f32 *)((u8 *)&loc_8 + 12) = 50.0f;
            *(f32 *)((u8 *)&loc_8 + 44) = ((struct fn_1_1498B8_lbl_801A66A4 *)&lbl_801A66A4)->unk_0 % 60 > 30 ? 1.0f : 0.0f;
            fn_1_4F734((void *)((FontDrawPacket *)&loc_8));
        }
        if (arg6 > 0.0f) {
            loc_8 = *(struct fn_1_1498B8_Copy88 *)&lbl_1_rodata_26F8;
            loc_8.a[0] = 0x971C;
            fn_1_51678((FontDrawPacket *)&loc_8, (*((0) + loc_8.a)), 0, 0, 20, 12);
            *(f32 *)((u8 *)&loc_8 + 4) = 302.0f;
            *(f32 *)((u8 *)&loc_8 + 8) = (f32)(arg3 - 16 + arg4);
            *(f32 *)((u8 *)&loc_8 + 12) = 50.0f;
            *(f32 *)((u8 *)&loc_8 + 44) = ((struct fn_1_1498B8_lbl_801A66A4 *)&lbl_801A66A4)->unk_0 % 60 > 30 ? 1.0f : 0.0f;
            fn_1_4F734((void *)((FontDrawPacket *)&loc_8));
        }
    }
}
#undef FZGX_SC
#if !FZGX_IN(29)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_149B24(const FontDrawPacket *packet, FontVertex *vertices) {
    f32 increment = 5.0f;

    vertices[0].x += increment;
    vertices[1].x += increment;
    fn_1_149C2C(packet, vertices);
}
#undef FONT_SETUP
#undef FZGX_SC
#if !FZGX_IN(30)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_149B64(const FontDrawPacket *packet, FontVertex *vertices) {
    u32 display_id;
    u32 effect_id;

    fn_1_149CA4(lbl_1_bss_8E434, lbl_1_bss_8E43C, lbl_1_bss_8E438, lbl_1_bss_8E440);
    fn_1_5233C((void *)packet, vertices);

    display_id = fn_1_A5DB0() & 0xffff;
    effect_id = fn_1_A5D88() & 0xffff;
    fn_80074188(0, 0, effect_id, display_id);

    fn_1_149C2C(packet, vertices);
}
#undef FZGX_SC
#if !FZGX_IN(31)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_149BF4(const FontDrawPacket *packet, FontVertex *vertices) {
    fn_1_149CA4(lbl_1_bss_8E42C, lbl_1_bss_8E43C, lbl_1_bss_8E430, lbl_1_bss_8E440);
}
#undef FZGX_SC
#if !FZGX_IN(32)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_149C2C(const FontDrawPacket *packet, FontVertex *vertices) {
    fn_1_149CA4(lbl_1_bss_8E434, lbl_1_bss_8E43C, lbl_1_bss_8E438, lbl_1_bss_8E440);
}
#undef FZGX_SC
#if !FZGX_IN(33)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_149C64(const FontDrawPacket *packet, FontVertex *vertices) {
    fn_1_149CA4(0, lbl_1_bss_8E43C, 640, lbl_1_bss_8E440);
}
#undef FZGX_SC
#if !FZGX_IN(34)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_149CA4(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    fn_1_520A0();
    fn_1_52070(0x140);
    fn_80074188(__cvt_fp2unsigned(fn_1_520F8(arg0)),
                __cvt_fp2unsigned((arg1 * (fn_1_A5DB0() & 0xffff)) / 480.0f),
                __cvt_fp2unsigned(fn_1_521B8(arg2)),
                __cvt_fp2unsigned((arg3 * (fn_1_A5DB0() & 0xffff)) / 480.0f));
    fn_1_520CC();
}
#undef FZGX_SC
#if !FZGX_IN(35)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_149DA4(void) {
    if (lbl_1_bss_8E51D == lbl_1_bss_8E524) {
        fn_1_144F40(4, (void *)0);
    }
}
#undef FZGX_SC
#if !FZGX_IN(36)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_149DE8(void) {
    if (lbl_1_bss_8E51D == lbl_1_bss_8E524) {
        fn_1_144F40(5, (void *)0);
    }
}
#undef FZGX_SC
#if !FZGX_IN(37)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_149E2C(void) {
    u32 best;
    u32 most;
    u32 i;
    GamePlayer *racer;

    lbl_1_bss_8E428 = lbl_1_bss_3C30.unk_E;
    if (lbl_1_bss_8E51D == lbl_1_bss_8E524) {
        fn_1_144F40(2, (void *)0);
    }
    fn_1_49410();
    fn_1_495FC();
    fn_1_495C8(9);
    best = 0x0633B063;
    most = 0;
    for (i = 0; i < lbl_1_bss_3C30.unk_9; i++) {
        racer = &lbl_1_bss_3C30.unk_D4[lbl_1_bss_3C30.unk_E[i]];
        if (racer->unk_E[0] != 0xFE) {
            if (best > racer->unk_38[0]) {
                best = racer->unk_38[0];
            }
            if (most < racer->unk_18[0]) {
                most = racer->unk_18[0];
            }
        }
    }
    fn_1_49614();
}
#undef FZGX_SC
#if !FZGX_IN(38)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_149F04(void) {
    lbl_1_bss_8E428 = lbl_1_bss_3C30.unk_1394;
    if (lbl_1_bss_8E51D == lbl_1_bss_8E524) {
        fn_1_144F40(3, (void *)0);
    }
}
#undef FZGX_SC
#if !FZGX_IN(39)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_149F5C(void) {
    lbl_1_bss_8E428 = lbl_1_bss_3C30.unk_E;
    if (lbl_1_bss_8E51D != lbl_1_bss_8E524) {
        return;
    }
    fn_1_144F40(7, (void *)0);
}
#undef FZGX_SC
#if !FZGX_IN(40)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
u32 fn_1_149FB4(s32 index) {
    CarProgress *entry = &((CarProgress *)&lbl_1_bss_26314)[index];

    if (lbl_1_bss_3C30.unk_5 == 2) {
        return fn_1_155F8C();
    }

    return entry->unk_115;
}
#undef FZGX_SC
#if !FZGX_IN(41)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_14A000(void) {
}
#undef FZGX_SC
#if !FZGX_IN(42)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_14A004(void) {
}
#undef FZGX_SC
#if !FZGX_IN(43)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_14A008(void) {
}
static const u32 lbl_1_rodata_9810[2] = { 0xFA00, 0xFA00 };
static const f32 lbl_1_rodata_9818[4] = { 550.0f, 0.4f, 11.0f, 580.0f };
#undef FZGX_SC
#if !FZGX_IN(44)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_14A00C(void) {
    lbl_1_bss_8E520 = 1;
    lbl_1_bss_8E524 = 0xff;
}

/* fzgx:begin fn_1_1420E0 */
/* fzgx:end fn_1_1420E0 */

/* fzgx:begin fn_1_1421D8 */
/* fzgx:end fn_1_1421D8 */

/* fzgx:begin fn_1_1424E8 */
/* fzgx:end fn_1_1424E8 */

/* fzgx:begin fn_1_14267C */
/* fzgx:end fn_1_14267C */

/* fzgx:begin fn_1_142BDC */
/* fzgx:end fn_1_142BDC */

/* fzgx:begin fn_1_14328C */
/* fzgx:end fn_1_14328C */

/* fzgx:begin fn_1_143780 */
/* fzgx:end fn_1_143780 */

/* fzgx:begin fn_1_143E7C */
/* fzgx:end fn_1_143E7C */

/* fzgx:begin fn_1_143F5C */
/* fzgx:end fn_1_143F5C */

/* fzgx:begin fn_1_144254 */
/* fzgx:end fn_1_144254 */

/* fzgx:begin fn_1_144A5C */
/* fzgx:end fn_1_144A5C */

/* fzgx:begin fn_1_144E90 */
/* fzgx:end fn_1_144E90 */

/* fzgx:begin fn_1_144EE8 */
/* fzgx:end fn_1_144EE8 */

/* fzgx:begin fn_1_144F40 */
/* fzgx:end fn_1_144F40 */

/* fzgx:begin fn_1_145B58 */
/* fzgx:end fn_1_145B58 */

/* fzgx:begin fn_1_145C6C */
/* fzgx:end fn_1_145C6C */

/* fzgx:begin fn_1_1461C8 */
/* fzgx:end fn_1_1461C8 */

/* fzgx:begin fn_1_146550 */
/* fzgx:end fn_1_146550 */

/* fzgx:begin fn_1_146B5C */
/* fzgx:end fn_1_146B5C */

/* fzgx:begin fn_1_146C88 */
/* fzgx:end fn_1_146C88 */

/* fzgx:begin fn_1_147188 */
/* fzgx:end fn_1_147188 */

/* fzgx:begin fn_1_147508 */
/* fzgx:end fn_1_147508 */

/* fzgx:begin fn_1_147A04 */
/* fzgx:end fn_1_147A04 */

/* fzgx:begin fn_1_148444 */
/* fzgx:end fn_1_148444 */

/* fzgx:begin fn_1_148738 */
/* fzgx:end fn_1_148738 */

/* fzgx:begin fn_1_148950 */
/* fzgx:end fn_1_148950 */

/* fzgx:begin fn_1_1490FC */
/* fzgx:end fn_1_1490FC */

/* fzgx:begin fn_1_1492E0 */
/* fzgx:end fn_1_1492E0 */

/* fzgx:begin fn_1_1498B8 */
/* fzgx:end fn_1_1498B8 */

/* fzgx:begin fn_1_149B24 */
/* fzgx:end fn_1_149B24 */

/* fzgx:begin fn_1_149B64 */
/* fzgx:end fn_1_149B64 */

/* fzgx:begin fn_1_149BF4 */
/* fzgx:end fn_1_149BF4 */

/* fzgx:begin fn_1_149C2C */
/* fzgx:end fn_1_149C2C */

/* fzgx:begin fn_1_149C64 */
/* fzgx:end fn_1_149C64 */

/* fzgx:begin fn_1_149CA4 */
/* fzgx:end fn_1_149CA4 */

/* fzgx:begin fn_1_149DA4 */
/* fzgx:end fn_1_149DA4 */

/* fzgx:begin fn_1_149DE8 */
/* fzgx:end fn_1_149DE8 */

/* fzgx:begin fn_1_149E2C */
/* fzgx:end fn_1_149E2C */

/* fzgx:begin fn_1_149F04 */
/* fzgx:end fn_1_149F04 */

/* fzgx:begin fn_1_149F5C */
/* fzgx:end fn_1_149F5C */

/* fzgx:begin fn_1_149FB4 */
/* fzgx:end fn_1_149FB4 */

/* fzgx:begin fn_1_14A000 */
/* fzgx:end fn_1_14A000 */

/* fzgx:begin fn_1_14A004 */
/* fzgx:end fn_1_14A004 */

/* fzgx:begin fn_1_14A008 */
/* fzgx:end fn_1_14A008 */

/* fzgx:begin fn_1_14A00C */
/* fzgx:end fn_1_14A00C */
