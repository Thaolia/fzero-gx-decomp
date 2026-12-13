/* PAL (GFZP01) code-only regional fragments of rel/main_rel/sel_static_disp_b.c: the USA blocks of the functions whose PAL retail code is the same; file-scope data
   definitions are extern declarations (the data stays the retail one), symbol names are PAL's. USA does not build this file. */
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
extern const FontDrawPacket lbl_1_rodata_92C0;
extern const FontDrawPacket lbl_1_rodata_9318;
extern const FontDrawPacket lbl_1_rodata_9370; /* link state names: a static table of a header that the sel_static_disp translation units include (unread here) */
extern char *lbl_1_data_42398[45]; /* StaticDispRecord handlers of the result screens, indexed by lbl_1_bss_8E51D. */
extern void (*lbl_1_data_4244C[11])(void);
extern u8 *lbl_1_bss_8E428;
extern u32 lbl_1_bss_8E42C;
extern u32 lbl_1_bss_8E430;
extern u32 lbl_1_bss_8E434;
extern u32 lbl_1_bss_8E438;
extern u32 lbl_1_bss_8E43C;
extern u32 lbl_1_bss_8E440; /* Unknown retail object: .bss 8E444..8E517, no retail function reads it (end of the TU's .bss) */
extern u8 lbl_1_bss_8E444[0xD4];

void fn_1_1420E0(void);
void fn_1_1421D8(u32 arg0, u32 arg1, u32 arg2);
void fn_1_1424E8(u32 unused, s32 arg1, u32 arg2); /* Unknown retail object: unread literal, likely from stripped code (.rodata 93F4) */
extern const f32 lbl_1_rodata_93F4[1];
#define lbl_1_rodata_26F8 (*(const FontDrawPacket *)&lbl_1_rodata_26F8)
#undef lbl_1_rodata_26F8
#define lbl_1_rodata_26F8 (*(u32 *)&lbl_1_rodata_26F8)
void fn_1_142BDC(u32 arg0, u32 arg1, u32 arg2);
#undef lbl_1_rodata_26F8
void fn_1_14328C(u32 arg0, u32 arg1, u32 arg2);
void draw_no_entry_placeholder(void);
inline void draw_color(u32 a,u32 b,u32 c,u32 d,u32 e,u32 f,Color color);
void fn_1_143780(u32 arg0, u32 arg1, u32 arg2);

void draw_time_placeholder(u32 x, u32 y, u32 min, u32 sec, u32 msec);
#define lbl_1_rodata_26F8 (*(FontDrawPacket *)&lbl_1_rodata_26F8)
#undef lbl_1_rodata_26F8
extern const u32 lbl_1_rodata_95C4[4];
extern const u32 lbl_1_rodata_95D4[2];
extern const u8 lbl_1_rodata_95DC[4];
extern const u8 lbl_1_rodata_95E0[4];
extern const u32 lbl_1_rodata_95E4[1];
extern const u32 lbl_1_rodata_95E8[4];
extern const u8 lbl_1_rodata_95F8[4];
void fn_1_144254(s32 arg0, s32 arg1, u32 arg2);
extern const u8 lbl_1_rodata_9648[27][4];
extern const f32 lbl_1_rodata_96B4[5];
void fn_1_144A5C(const fn_1_144A5C_Args *args);
void fn_1_144E90(void);
void fn_1_144EE8(void);
#define lbl_1_bss_8EF68 ((Entry *)&lbl_1_bss_8EF68)
#ifdef __MWERKS__
#define lbl_1_bss_960 (*(s16 *)&lbl_1_bss_960)
#endif
#define lbl_1_rodata_26F8 (*(const FontDrawPacket *)&lbl_1_rodata_26F8)
inline BOOL in_4_5(s32 mode);
inline BOOL in_4_5_9(s32 mode);
inline BOOL in_4_5_9_10(s32 mode);
inline BOOL in_4_5_6_9_10(s32 mode);
inline BOOL in_8_9(s32 mode);
inline BOOL in_8_9_10(s32 mode);
inline BOOL in_0_1(s32 mode);
inline BOOL in_0_2_7_8(s32 mode);
inline BOOL in_range(const Row *row, s32 hi);
#define MIN(a, b) ((a) > (b) ? (b) : (a))
#define CLAMP(x, lo, hi) ((x) < (lo) ? (lo) : (x) > (hi) ? (hi) : (x))
#define CLIP(pos, size, x, w, max) \
    pos = MIN(x, max); \
    size = (MIN((pos + w), max) - pos)
inline BOOL in_any(s32 mode);
void fn_1_144F40(s32 mode, u8 *arg1);
#undef lbl_1_bss_8EF68
#ifdef __MWERKS__
#undef lbl_1_bss_960
#endif
#undef lbl_1_rodata_26F8
#undef MIN
#undef CLAMP
#undef CLIP
inline s32 fn_1_145B58_test(s32 arg0, s32 range, s32 one);
BOOL fn_1_145B58(s32 arg0, SelResultRow *arg1);
void fn_1_145C6C(s32 mode, Row_145C6C *row);
void fn_1_1461C8(s32 mode, u32 index);
inline BOOL fn_1_146550_isC(s32 mode);
void fn_1_146550(s32 mode, fn_1_146550_Row *__restrict row);
void fn_1_146B5C(s32 unused, u8 *arg1);
inline BOOL fn_1_146C88_in8(s32 mode);
inline BOOL fn_1_146C88_isA(s32 mode);
inline BOOL fn_1_146C88_in4(s32 mode);
inline BOOL fn_1_146C88_isB1(s32 mode);
inline BOOL fn_1_146C88_isB2(s32 mode);
inline BOOL fn_1_146C88_isB(s32 mode);
void fn_1_146C88(s32 mode, fn_1_146C88_Obj *__restrict obj);
inline BOOL fn_1_147188_mode_8_9(s32 mode);
inline BOOL fn_1_147188_mode_8_9_10(s32 mode);
inline BOOL fn_1_147188_mode_4_5(s32 mode);
inline BOOL fn_1_147188_mode_4_5_9(s32 mode);
inline BOOL fn_1_147188_mode_4_5_9_10(s32 mode);
inline BOOL fn_1_147188_mode_4_5_6_9_10(s32 mode);
void fn_1_147188(s32 mode, const fn_1_147188_Row *row);
#define lbl_801A66A4 (*(s32 *)&lbl_801A66A4)
inline BOOL fn_1_147508_inRange(s32 m, s32 lo, s32 hi);
inline BOOL fn_1_147508_isModeA(s32 m);
inline BOOL fn_1_147508_isModeB2(s32 m);
inline BOOL fn_1_147508_isModeB1(s32 m);
inline BOOL fn_1_147508_isModeB(s32 m);
inline BOOL fn_1_147508_isValidChar(u32 c);
#define IS_MODE_A(m) fn_1_147508_isModeA(m)
#define IS_MODE_B(m) fn_1_147508_isModeB(m)
#define IS_VALID_CHAR(c) fn_1_147508_isValidChar(c)
inline void fn_1_147508_setPacket(FontDrawPacket *p, u32 image, f32 x, f32 y);
void fn_1_147508(s32 mode, fn_1_147508_Entry *entry);
#undef lbl_801A66A4
#undef IS_MODE_A
#undef IS_MODE_B
#undef IS_VALID_CHAR
#define lbl_801A66B4 (*(s32 *)&lbl_801A66B4)
inline BOOL fn_1_147A04_range4(s32 mode);
inline BOOL fn_1_147A04_range49(s32 mode);
inline BOOL fn_1_147A04_range49A(s32 mode);
inline BOOL fn_1_147A04_special(s32 mode);
inline BOOL fn_1_147A04_range8(s32 mode);
inline BOOL fn_1_147A04_range89A(s32 mode);
inline BOOL fn_1_147A04_range0(s32 mode);
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#undef lbl_801A66B4
#undef MIN
inline BOOL fn_1_148444_isA(s32 mode);
inline BOOL fn_1_148444_isB(s32 mode);
inline BOOL fn_1_148444_isC(s32 mode);
void fn_1_148444(s32 mode, fn_1_148444_Obj *obj);
inline BOOL fn_1_148738_mode_4_5(s32 mode);
inline BOOL fn_1_148738_mode_4_5_9(s32 mode);
inline BOOL fn_1_148738_mode_4_5_9_10(s32 mode);
inline BOOL fn_1_148738_mode_4_5_6_9_10(s32 mode);
void fn_1_148738(s32 mode, const fn_1_148738_Row *row);
inline BOOL fn_1_148950_mode_1_3(s32 mode);
inline BOOL fn_1_148950_mode_0_2_7_8(s32 mode);
inline BOOL fn_1_148950_mode_4_5(s32 mode);
inline BOOL fn_1_148950_mode_4_5_9(s32 mode);
inline BOOL fn_1_148950_mode_4_5_9_10(s32 mode);
inline BOOL fn_1_148950_mode_4_5_6_9_10(s32 mode);
void fn_1_148950(s32 mode, const fn_1_148950_Row *row);
void fn_1_1490FC(s32 mode, fn_1_1490FC_Row *__restrict row);
#define FONT_SETUP(n)            \
    fn_1_49410();                \
    fn_1_494DC(n);               \
    fn_1_495B0(0x80000000);      \
    fn_1_49590(0.5f);            \
    fn_1_4955C(0.8f, 0.8f)
inline s32 fn_1_1492E0_range(s32 mode);
inline s32 fn_1_1492E0_mode9(s32 mode);
inline s32 fn_1_1492E0_mode10(s32 mode);
inline s32 fn_1_1492E0_visible(s32 mode);
void fn_1_1492E0(s32 arg0, void *arg1);
void fn_1_1498B8(s32 arg0, f32 arg6, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
void fn_1_149B24(const FontDrawPacket *packet, FontVertex *vertices);
#undef FONT_SETUP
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
extern const u32 lbl_1_rodata_9810[2];
extern const f32 lbl_1_rodata_9818[4];
void fn_1_14A00C(void);

/* fzgx:begin fn_1_1420E0 */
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
/* fzgx:end fn_1_1420E0 */

/* fzgx:begin fn_1_149B24 */
void fn_1_149B24(const FontDrawPacket *packet, FontVertex *vertices) {
    f32 increment = 5.0f;

    vertices[0].x += increment;
    vertices[1].x += increment;
    fn_1_149C2C(packet, vertices);
}
#undef FONT_SETUP
/* fzgx:end fn_1_149B24 */

/* fzgx:begin fn_1_149F04 */
void fn_1_149F04(void) {
    lbl_1_bss_8E428 = lbl_1_bss_3C30.unk_1394;
    if (lbl_1_bss_8E51D == lbl_1_bss_8E524) {
        fn_1_144F40(3, (void *)0);
    }
}
/* fzgx:end fn_1_149F04 */

/* fzgx:begin fn_1_149F5C */
void fn_1_149F5C(void) {
    lbl_1_bss_8E428 = lbl_1_bss_3C30.unk_E;
    if (lbl_1_bss_8E51D != lbl_1_bss_8E524) {
        return;
    }
    fn_1_144F40(7, (void *)0);
}
/* fzgx:end fn_1_149F5C */

/* fzgx:begin fn_1_149FB4 */
u32 fn_1_149FB4(s32 index) {
    CarProgress *entry = &((CarProgress *)&lbl_1_bss_26314)[index];

    if (lbl_1_bss_3C30.unk_5 == 2) {
        return fn_1_155F8C();
    }

    return entry->unk_115;
}
/* fzgx:end fn_1_149FB4 */

/* fzgx:begin fn_1_14A00C */
void fn_1_14A00C(void) {
    lbl_1_bss_8E520 = 1;
    lbl_1_bss_8E524 = 0xff;
}
/* fzgx:end fn_1_14A00C */
