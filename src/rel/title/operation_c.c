#include "types.h"
#include "rel/title/globals.h"
#include "rel/title/operation.h"
#include "font.h"
extern u16 lbl_1_bss_9F8[];
extern u8 lbl_1_rodata_26F8[sizeof(FontDrawPacket)];
extern u32 lbl_801A6410;
extern s32 lbl_801A66B4;
extern const u8 lbl_8_rodata_408[0x8];
extern u32 lbl_8_rodata_C24;
extern u32 lbl_8_rodata_C28;
extern s32 fn_1_14CEB8(u8 *name);
struct fn_8_D630_obj;
extern void fn_8_D630(struct fn_8_D630_obj *arg0);
extern void fn_8_DD64(uptr arg0);
extern void fn_8_E440(void);
extern void fn_8_EFA4(void);
extern void fn_1_49410(void);
#include "font_color.h"
#include "fzgx_interior.h"
#include "layout_check.h"
#include "rel/title/name_entry_option.h"
/* The head of the name-entry work object (lbl_8_bss_550), enough to place its name: the object's own
 * typedefs repeat per block and some blocks have none. */
typedef struct {
    u32 unk_0;
    uptr unk_4;
    uptr unk_8;
    u8 pad_C[0xC];
    u32 unk_18;
    u32 unk_1C;
    u32 unk_20;
    u8 pad_24[0x4];
    u8 name[0xE];
} NameEntryHead;
#define NAME_ENTRY_NAME LAYOUT_OFFSETOF(NameEntryHead, name)

/* Retail reads the name-entry strings as lbl_8_data_A1E8 + 0xA0 and beyond, which is lbl_8_data_A288
   (the option table is 0xA0 bytes there, larger elsewhere). */
#ifdef __MWERKS__
#define NAME_ENTRY_TEXT(base, off) ((u8 *)(base) + (off))
#elif defined(VERSION_GFZP01)
/* PAL has no lbl_8_data_A2E0 (its prompts moved to a language table, fn_8_EFA4): the default names this code reads at the USA offsets
   0x114 and 0x120 are the first two strings of the PAL-only raw run fzgx_gap_8_13B80 (rel/title/data/regional). */
extern u8 lbl_8_data_A288[0x40];
extern u8 lbl_8_data_A2C8[0x18];
extern u8 fzgx_gap_8_13B80[84];
#define NAME_ENTRY_TEXT(base, off) \
    ((u8 *)((off) < 0xE0 ? lbl_8_data_A288 + ((off) - 0xA0) \
          : (off) < 0xF8 ? lbl_8_data_A2C8 + ((off) - 0xE0) \
                         : fzgx_gap_8_13B80 + ((off) - 0x114)))
#else
extern u8 lbl_8_data_A288[0x40];
extern u8 lbl_8_data_A2C8[0x18];
extern u8 lbl_8_data_A2E0[0x70];
#define NAME_ENTRY_TEXT(base, off) \
    ((u8 *)((off) < 0xE0 ? lbl_8_data_A288 + ((off) - 0xA0) \
          : (off) < 0xF8 ? lbl_8_data_A2C8 + ((off) - 0xE0) \
                         : lbl_8_data_A2E0 + ((off) - 0xF8)))
#endif
#ifdef __MWERKS__
/* WARNING: compiler-diff device, not original code: see font_color.h */
extern void fn_1_49514(u32 *value);
#endif
extern uptr fn_1_4060(void);
extern uptr fn_1_435C(uptr value);
extern void *fn_1_45D0(int heap, s32 size, const char *file, int line);
extern void fn_1_46B4(int heap, void *ptr, const char *file, int line);
extern s32 fn_1_3F8C(char *name, void *func, void *arg, u32 priority);
extern void fn_800793D4(u8 *arg0, u32 arg1, u32 arg2);
extern char *strcpy(char *dst, const char *src);

/* fzgx:begin fn_8_D5F4 */
extern void fn_1_14BD74(void);
extern void fn_1_15555C(void);
extern void fn_1_48140(u32);

void fn_8_D5F4(void) {
    fn_1_48140(149);
    fn_1_48140(152);
    fn_1_48140(151);
    fn_1_15555C();
    fn_1_14BD74();
}
/* fzgx:end fn_8_D5F4 */

/* fzgx:begin fn_8_D630 */




/* lbl_4_bss_5680: .bss size 0x4, referenced by 8 functions, shape {'object': 112, 'pointer': 28} */
typedef struct {
u32 unk_0; /* 11 loads, 6 stores */
uptr unk_4; /* 1 loads, 1 stores */
uptr unk_8; /* 4 loads, 1 stores */
u8 unk_C; /* 8 loads, 1 stores */
u8 unk_D; /* 5 loads, 4 stores */
u8 unk_E; /* 10 loads, 3 stores */
u8 unk_F; /* 3 loads, 12 stores */
u8 unk_10; /* 1 loads, 0 stores */
u8 unk_11; /* 2 loads, 1 stores */
u16 unk_12; /* 3 loads, 3 stores */
u8 unk_14; /* 2 loads, 2 stores */
u8 unk_15; /* 2 loads, 2 stores */
u8 unk_16; /* 2 loads, 2 stores */
u8 unk_17; /* 2 loads, 2 stores */
u32 unk_18; /* 1 loads, 1 stores */
u32 unk_1C; /* 1 loads, 1 stores */
u32 unk_20; /* 3 loads, 2 stores */
u8 pad_24[0x4];
u8 name[0xE]; /* the name: two bytes for each character */
u8 unk_36; /* 2 loads, 1 stores */
u8 unk_37; /* 0 loads, 1 stores */
u8 pad_38[0x2];
u8 unk_3A; /* 2 loads, 2 stores */
u8 unk_3B; /* 5 loads, 2 stores */
uptr unk_3C; /* 4 loads, 2 stores */
} fn_8_D630_Obj_4_bss_5680_Target;



/* lbl_4_data_2F78: .data size 0xA0, referenced by 5 functions, shape {} */
extern u8 lbl_8_data_A1E8[0xA0];

/* lbl_4_bss_5684: .bss size 0x1, referenced by 3 functions, shape {'object': 3} */
extern u8 lbl_8_bss_554;

extern void fn_1_A2D84(u32);

#pragma section code_type ".fzgxpool"
static const u32 fn_8_D5F4__fzgx_pool_table1[360] = {0x89709094, 0x00000000, 0x82608261, 0x82628263, 0x82648265, 0x82668267, 0x82688269, 0x826A826B, 0x826C826D, 0x826E826F, 0x82708271, 0x82728273, 0x82748275, 0x82768277, 0x82788279, 0x82818282, 0x82838284, 0x82858286, 0x82878288, 0x8289828A, 0x828B828C, 0x828D828E, 0x828F8290, 0x82918292, 0x82938294, 0x82958296, 0x82978298, 0x8299829A, 0x824F8250, 0x82518252, 0x82538254, 0x82558256, 0x82578258, 0x81E781E8, 0x00000000, 0x82818282, 0x82838284, 0x82858286, 0x82878288, 0x8289828A, 0x828B828C, 0x828D828E, 0x828F8290, 0x82918292, 0x82938294, 0x82958296, 0x82978298, 0x8299829A, 0x82608261, 0x82628263, 0x82648265, 0x82668267, 0x82688269, 0x826A826B, 0x826C826D, 0x826E826F, 0x82708271, 0x82728273, 0x82748275, 0x82768277, 0x82788279, 0x81408140, 0x81408140, 0x81408140, 0x81408140, 0x81408140, 0x81408140, 0x00000000, 0x8B4C8D86, 0x00000000, 0x81418142, 0x814C814D, 0x81458143, 0x81448146, 0x81478148, 0x8149817B, 0x817C815E, 0x81818183, 0x8184814F, 0x81518160, 0x81628175, 0x81768169, 0x816A816F, 0x8170816D, 0x816E818F, 0x81908193, 0x81948195, 0x81968197, 0x81E781E8, 0x00000000, 0x82D082E7, 0x82AA82C8, 0x00000000, 0x82A082A2, 0x82A482A6, 0x82A882A9, 0x82AB82AD, 0x82AF82B1, 0x82B382B5, 0x82B782B9, 0x82BB82BD, 0x82BF82C2, 0x82C482C6, 0x82C882C9, 0x82CA82CB, 0x82CC82CD, 0x82D082D3, 0x82D682D9, 0x82DC82DD, 0x82DE82DF, 0x82E082E2, 0x82E482E6, 0x82E782E8, 0x82E982EA, 0x82EB82ED, 0x82EE82EF, 0x82F082F1, 0x82AA82AC, 0x82AE82B0, 0x82B282B4, 0x82B682B8, 0x82BA82BC, 0x82BE82C0, 0x82C382C5, 0x82C782CE, 0x82D182D4, 0x82D782DA, 0x82CF82D2, 0x82D582D8, 0x82DB829F, 0x82A182A3, 0x82A582A7, 0x82C182E1, 0x82E382E5, 0x82EC81E7, 0x81E80000, 0x829F82A1, 0x82A382A5, 0x82A782AA, 0x82AC82AE, 0x82B082B2, 0x82B482B6, 0x82B882BA, 0x82BC82BE, 0x82C082C1, 0x82C582C7, 0x81408140, 0x81408140, 0x814082CE, 0x82D182D4, 0x82D782DA, 0x81408140, 0x81408140, 0x814082E1, 0x82E382E5, 0x81408140, 0x81408140, 0x814082EC, 0x81408140, 0x81408140, 0x82A982AB, 0x82AD82AF, 0x82B182B3, 0x82B582B7, 0x82B982BB, 0x82BD82BF, 0x82C282C4, 0x82C682CF, 0x82D282D5, 0x82D882DB, 0x82CD82D0, 0x82D382D6, 0x82D982A0, 0x82A282A4, 0x82A682A8, 0x82C282E2, 0x82E482E6, 0x82ED8140, 0x81400000, 0x81408140, 0x81408140, 0x81408140, 0x81408140, 0x81408140, 0x81408140, 0x81408140, 0x81408140, 0x814082C3, 0x81408140, 0x81408140, 0x81408140, 0x814082CF, 0x82D282D5, 0x82D882DB, 0x81408140, 0x81408140, 0x81408140, 0x81408140, 0x81408140, 0x81408140, 0x81408140, 0x81408140, 0x81408140, 0x81408140, 0x81408140, 0x81408140, 0x81408140, 0x81408140, 0x81408140, 0x82C18140, 0x814082CD, 0x82D082D3, 0x82D682D9, 0x82CE82D1, 0x82D482D7, 0x82DA8140, 0x81408140, 0x81408140, 0x82C38140, 0x81408140, 0x81408140, 0x81400000, 0x834A835E, 0x834A8369, 0x00000000, 0x83418343, 0x83458347, 0x8349834A, 0x834C834E, 0x83508352, 0x83548356, 0x8358835A, 0x835C835E, 0x83608363, 0x83658367, 0x8369836A, 0x836B836C, 0x836D836E, 0x83718374, 0x82D6837A, 0x837D837E, 0x83808381, 0x83828384, 0x83868388, 0x8389838A, 0x838B838C, 0x838D838F, 0x83908391, 0x83928393, 0x8394834B, 0x834D834F, 0x83518353, 0x83558357, 0x8359835B, 0x835D835F, 0x83618364, 0x83668368, 0x836F8372, 0x837582D7, 0x837B8370, 0x83738376, 0x82D8837C, 0x83408342, 0x83448346, 0x83488395, 0x83968362, 0x83838385, 0x8387838E, 0x81E781E8, 0x00000000, 0x83408342, 0x83448346, 0x8348834B, 0x834D834F, 0x83518353, 0x83558357, 0x8359835B, 0x835D835F, 0x83618362, 0x83668368, 0x81408140, 0x81408140, 0x8140836F, 0x83728375, 0x82D7837B, 0x81408140, 0x81408140, 0x81408383, 0x83858387, 0x81408140, 0x81408140, 0x8140838E, 0x81408140, 0x81408140, 0x8345834A, 0x834C834E, 0x83508352, 0x83548356, 0x8358835A, 0x835C835E, 0x83608363, 0x83658367, 0x83708373, 0x837682D8, 0x837C836E, 0x83718374, 0x82D6837A, 0x83418343, 0x83458347, 0x8349834A, 0x83508363, 0x83848386, 0x8388838F, 0x81408140, 0x00000000, 0x81408140, 0x83948140, 0x81408395, 0x81408140, 0x83968140, 0x81408140, 0x81408140, 0x81408140, 0x81408364, 0x81408140, 0x81408140, 0x81408140, 0x81408370, 0x83738376, 0x82D8837C, 0x81408140, 0x81408140, 0x81408140, 0x81408140, 0x81408140, 0x81408140, 0x81408140, 0x81408140, 0x81408140, 0x83448395, 0x81408140, 0x83968140, 0x81408140, 0x81408140, 0x81408140, 0x81408362, 0x81408140, 0x836E8371, 0x837482D6, 0x837A836F, 0x83728375, 0x82D7837B, 0x81408140, 0x83948140, 0x8140834B, 0x83518364, 0x81408140, 0x81408140, 0x81408140, 0x00000000}; /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep1(void) { const u32 *volatile cp; cp = fn_8_D5F4__fzgx_pool_table1; } /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime2(void) {
volatile f32 s; volatile f64 d; /* fzgx-allow: S2 pool primer sinks */
s = 225.43910217285156f;
}
static const u32 fn_8_D5F4__fzgx_pool_table3[65] = {0x74616C20, 0x4C657474, 0x65727300, 0x82608261, 0x82628263, 0x82648265, 0x82668267, 0x82688269, 0x826A826B, 0x826C826D, 0x826E826F, 0x82708271, 0x82728273, 0x82748275, 0x82768277, 0x82788279, 0x81E781E8, 0x00000000, 0x536D616C, 0x6C204C65, 0x74746572, 0x73000000, 0x82818282, 0x82838284, 0x82858286, 0x82878288, 0x8289828A, 0x828B828C, 0x828D828E, 0x828F8290, 0x82918292, 0x82938294, 0x82958296, 0x82978298, 0x8299829A, 0x81E781E8, 0x00000000, 0x5369676E, 0x73000000, 0x81438144, 0x81488149, 0x817B817C, 0x815E815F, 0x81818183, 0x81848146, 0x8147814C, 0x814D814F, 0x81518162, 0x8169816A, 0x816D816E, 0x816F8170, 0x81908193, 0x81948195, 0x81968197, 0x81E781E8, 0x00000000, 0x4E756D62, 0x65727300, 0x824F8250, 0x82518252, 0x82538254, 0x82558256, 0x82578258, 0x81E781E8, 0x00000000}; /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep3(void) { const u32 *volatile cp; cp = fn_8_D5F4__fzgx_pool_table3; } /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime4(void) {
volatile f32 s; volatile f64 d; /* fzgx-allow: S2 pool primer sinks */
d = 0.21;
d = 1.6666666666666667;
d = 0.5;
s = 48.0f;
s = 0.25f;
d = 1.0;
s = 0.12999999523162842f;
s = 0.0f;
d = 1.5;
d = 2.0;
s = 1.6666666269302368f;
s = 0.0625f;
d = 4503601774854144.0;
d = 4503599627370496.0;
}
#pragma section code_type ".text"
struct fn_8_D630_rodata {
u8 pad_0[0x6A8];
f64 unk_6A8;
f64 unk_6B0;
f64 unk_6B8;
f32 unk_6C0;
f32 unk_6C4;
f64 unk_6C8;
f32 unk_6D0;
u8 pad_6D4[0x4];
f64 unk_6D8;
f64 unk_6E0;
f32 unk_6E8;
f32 unk_6EC;
f64 unk_6F0;
f64 unk_6F8;
};

#pragma pack(1)
struct fn_8_D630_obj {
u8 unk_0;
u8 unk_1;
u8 unk_2;
u8 unk_3;
u16 unk_4;
u16 unk_6;
u16 unk_8;
u16 unk_A;
u8 unk_C;
u32 unk_D;
};
#pragma pack()










extern s32 strncmp(const char *, const char *, size_t);
extern char * strncpy(char *, const char *, size_t);
extern void fn_1_494DC(s16);
extern void fn_1_495C8(u8);
extern void fn_1_496FC(f32, f32);
extern void fn_1_4955C(f32, f32);
extern void fn_1_495A0(f32);
extern void fn_1_A2D84(u32);
#pragma pool_data on
#pragma opt_common_subs off
static inline s32 fn_4_ADF4_sign(s32 x) { return x < 0 ? -1 : x > 0; }
void fn_8_D630(struct fn_8_D630_obj *arg0)
{
struct fn_8_D630_obj *p;
struct fn_8_D630_rodata *r;
u8 *d;
u8 name[4];
u8 ph[4];
u32 col1;
u32 col2;
u32 col3;
u32 col4;
FontDrawPacket loc_20;
f32 f;
f32 scale;
u32 t;
u32 n2;
s32 e;
p = arg0;
r = &(*(struct fn_8_D630_rodata *)&lbl_8_rodata_408);
d = (*(u8 (*)[])&lbl_8_data_A1E8);
if ((*(u8 *)&lbl_8_bss_554) != 0) {
fn_1_46B4((*(u32 *)&lbl_801A6410), (void *)p, (const char *)NAME_ENTRY_TEXT(d, 0xA0), 0xFB);
fn_1_4060();
return;
}
n2 = (p->unk_C + 1) & 0x1F;
t = (*(fn_8_D630_Obj_4_bss_5680_Target * *)&lbl_8_bss_550)->unk_20;
if (__rlwnm(t, n2, 31, 31) != 0) {
if (p->unk_0 != 1 || p->unk_1 != 0x18) {
p->unk_0 = 4;
p->unk_1 = 0x10;
(*(fn_8_D630_Obj_4_bss_5680_Target * *)&lbl_8_bss_550)->unk_20 &= ~(0x80000000U >> p->unk_C);
if (strncmp((const char *)p + 2, (const char *)NAME_ENTRY_TEXT(d, 0xB0), 2) == 0) {
strncpy((char *)p + 2, (const char *)NAME_ENTRY_TEXT(d, 0xB4), 2);
name[0] = p->unk_2;
name[1] = p->unk_3;
}
}
}
name[0] = p->unk_2;
name[1] = p->unk_3;
name[2] = 0;
fn_1_49410();
fn_1_494DC(0x2A);
fn_1_495C8(9);
switch (p->unk_0) {
case 1:
{
u16 c4 = p->unk_4;
s32 t4 = (s32)p->unk_8 - (s32)c4;
f64 dd = 0.21 * (f64)t4;
if ((s32)dd != 0) {
p->unk_4 = (u16)(s32)((f64)(u32)c4 + dd);
} else {
e = fn_4_ADF4_sign(t4);
/* Retail rereads the position after selecting the one-step adjustment. */
p->unk_4 = *(volatile u16 *)&p->unk_4 + e;
}
{
u16 c6 = p->unk_6;
s32 t6 = (s32)p->unk_A - (s32)c6;
dd = 0.21 * (f64)t6;
if ((s32)dd != 0) {
p->unk_6 = (u16)(s32)((f64)(u32)c6 + dd);
} else {
e = fn_4_ADF4_sign(t6);
/* Retail rereads the position after selecting the one-step adjustment. */
p->unk_6 = *(volatile u16 *)&p->unk_6 + e;
}
}
}
col1 = p->unk_D;
fn_1_49514(FONT_COLOR_WORD_AT(&col1));
fn_1_496FC((f32)p->unk_4, (f32)p->unk_6);
{
f64 scale_d = 1.6666666666666667 * (0.5 + (f32)(0x18 - p->unk_1) / 48.0f);
fn_1_4955C(scale_d, scale_d);
}
if (p->unk_1 == 1) {
p->unk_0 = 2;
p->unk_4 = p->unk_8;
p->unk_6 = p->unk_A;
}
break;
case 2:
if (p->unk_1 == 0) {
p->unk_1 = 4;
fn_1_A2D84(0xA9010100);
}
*(u32 *)ph = p->unk_D;
{
f32 quarter = 0.25f;
f = (f32)p->unk_1 * quarter;
{
ph[0] += (255 - ph[0]) * f;
ph[1] += (255 - ph[1]) * f;
ph[2] += (255 - ph[2]) * f;
}
}
col2 = *(u32 *)ph;
fn_1_49514(FONT_COLOR_WORD_AT(&col2));
fn_1_496FC((f32)p->unk_4, (f32)p->unk_6);
{
f64 scale_d = 1.6666666666666667 * (1.0 + 0.5 * (f64)f);
fn_1_4955C(scale_d, scale_d);
}
loc_20 = *(FontDrawPacket *)(&(*(u32 *)&lbl_1_rodata_26F8));
loc_20.image = 0x8F09;
loc_20.x = (f32)p->unk_4;
loc_20.y = (f32)p->unk_6;
loc_20.z = 0.13f;
loc_20.scale_x = loc_20.scale_y = (1.5 + 2.0 * (f64)f);
loc_20.flags = 0xA;
fn_1_4F734((FontDrawPacket *)&loc_20);
if (p->unk_1 == 1) {
p->unk_0 = 3;
if (strncmp((const char *)p + 2, (const char *)NAME_ENTRY_TEXT(d, 0xB4), 2) == 0) {
strncpy((char *)p + 2, (const char *)NAME_ENTRY_TEXT(d, 0xB0), 2);
name[0] = p->unk_2;
name[1] = p->unk_3;
}
}
break;
case 3:
col3 = p->unk_D;
fn_1_49514(FONT_COLOR_WORD_AT(&col3));
fn_1_496FC((f32)p->unk_4, (f32)p->unk_6);
fn_1_4955C(1.6666666f, 1.6666666f);
break;
case 4:
if (p->unk_1 == 0) {
fn_1_46B4((*(u32 *)&lbl_801A6410), (void *)p, (const char *)NAME_ENTRY_TEXT(d, 0xA0), 0x169);
fn_1_4060();
return;
}
col4 = p->unk_D;
fn_1_49514(FONT_COLOR_WORD_AT(&col4));
fn_1_496FC((f32)p->unk_4, (f32)p->unk_6);
{
f64 scale_d = 1.6666666666666667 * (1.0 + 0.5 * (f32)(0x10 - p->unk_1));
fn_1_4955C(scale_d, scale_d);
}
{
f32 alpha = (f32)p->unk_1;
alpha *= 0.0625f;
fn_1_495A0(alpha);
}
break;
}
#ifdef VERSION_GFZP01
/* PAL (retail fn_8_DA40): the name is drawn with the 0x80000000 font flag */
{
extern void fn_1_495B0(u32);
fn_1_495B0(0x80000000U);
}
#endif
fn_1_4A0D8((const char *)name);
p->unk_1--;
}
#pragma opt_common_subs reset
#pragma pool_data reset
/* fzgx:end fn_8_D630 */

/* fzgx:begin fn_8_DD64 */




/* lbl_4_bss_5680: .bss size 0x4, referenced by 8 functions, shape {'object': 112, 'pointer': 28} */
typedef struct {
u32 unk_0; /* 11 loads, 6 stores */
uptr unk_4; /* 1 loads, 1 stores */
uptr unk_8; /* 4 loads, 1 stores */
u8 unk_C; /* 8 loads, 1 stores */
u8 unk_D; /* 5 loads, 4 stores */
u8 unk_E; /* 10 loads, 3 stores */
u8 unk_F; /* 3 loads, 12 stores */
u8 unk_10; /* 1 loads, 0 stores */
u8 unk_11; /* 2 loads, 1 stores */
u16 unk_12; /* 3 loads, 3 stores */
u8 unk_14; /* 2 loads, 2 stores */
u8 unk_15; /* 2 loads, 2 stores */
u8 unk_16; /* 2 loads, 2 stores */
u8 unk_17; /* 2 loads, 2 stores */
u32 unk_18; /* 1 loads, 1 stores */
u32 unk_1C; /* 1 loads, 1 stores */
u32 unk_20; /* 3 loads, 2 stores */
u8 pad_24[0x4];
u8 name[0xE]; /* the name: two bytes for each character */
u8 unk_36; /* 2 loads, 1 stores */
u8 unk_37; /* 0 loads, 1 stores */
u8 pad_38[0x2];
u8 unk_3A; /* 2 loads, 2 stores */
u8 unk_3B; /* 5 loads, 2 stores */
uptr unk_3C; /* 4 loads, 2 stores */
} fn_8_DD64_Obj_4_bss_5680_Target;



/* lbl_4_data_2F78: .data size 0xA0, referenced by 5 functions, shape {} */
extern u8 lbl_8_data_A1E8[0xA0];

/* lbl_4_bss_5684: .bss size 0x1, referenced by 3 functions, shape {'object': 3} */
extern u8 lbl_8_bss_554;

struct fn_8_DD64_lbl_801A63D0 {
uptr unk_0;
};
struct fn_8_DD64_lbl_8_rodata_408 {
u8 pad_0[0x6F0];
f64 unk_6F0;
f64 unk_6F8;
f32 unk_700;
f32 unk_704;
f32 unk_708;
u32 unk_70C;
u32 unk_710;
u32 unk_714;
u32 unk_718;
u32 unk_71C;
u32 unk_720;
f32 unk_724;
f32 unk_728;
u8 pad_72C[0x4];
f64 unk_730;
f64 unk_738;
f32 unk_740;
u8 pad_744[0x4];
f64 unk_748;
f32 unk_750;
f32 unk_754;
};
extern char * strncat(char *, const char *, size_t);
extern char * strcat(char *, const char *);
extern char * strncpy(char *, const char *, size_t);
extern int sprintf(char *, const char *, ...);
extern size_t strlen(const char *);
extern struct fn_8_DD64_lbl_801A63D0 lbl_801A63D0;


typedef struct Sig_fn_800081C8_Color Sig_fn_800081C8_Color;
extern Sig_fn_800081C8_Color fn_800081C8(Sig_fn_800081C8_Color, Sig_fn_800081C8_Color, f32);


extern u8 * strstr(u8 *, const u8 *);






extern void fn_1_494DC(s16);
extern void fn_1_4954C(f32);
extern void fn_1_4955C(f32, f32);
extern void fn_1_495C8(u8);
extern void fn_1_4966C(f32, f32);
extern void fn_1_496FC(f32, f32);
struct Sig_fn_800081C8_Color { u8 r, g, b, a; };
/* fn_1_49514 reads the color through a pointer; this caller hands it a copy */
static inline void fn_8_DD64_set_color(Sig_fn_800081C8_Color color) {
    fn_1_49514(FONT_COLOR_BYTES_AT((u32 *)&color));
}
#pragma opt_common_subs off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
extern int __abs(int);
#pragma force_active on
static const u32 fn_8_DD64__fzgx_pool_table_0[] = {2305855636u,0u,2187362913u,2187493987u,2187625061u,2187756135u,2187887209u,2188018283u,2188149357u,2188280431u,2188411505u,2188542579u,2188673653u,2188804727u,2188935801u,2189525634u,2189656708u,2189787782u,2189918856u,2190049930u,2190181004u,2190312078u,2190443152u,2190574226u,2190705300u,2190836374u,2190967448u,2191098522u,2186248784u,2186379858u,2186510932u,2186642006u,2186773080u,2179432936u,0u,2189525634u,2189656708u,2189787782u,2189918856u,2190049930u,2190181004u,2190312078u,2190443152u,2190574226u,2190705300u,2190836374u,2190967448u,2191098522u,2187362913u,2187493987u,2187625061u,2187756135u,2187887209u,2188018283u,2188149357u,2188280431u,2188411505u,2188542579u,2188673653u,2188804727u,2188935801u,2168488256u,2168488256u,2168488256u,2168488256u,2168488256u,2168488256u,0u,2337049990u,0u,2168553794u,2169274701u,2168815939u,2168750406u,2168947016u,2169078139u,2172420446u,2172748163u,2172944719u,2169602400u,2170716533u,2172027241u,2171240815u,2171634029u,2171502991u,2173731219u,2173993365u,2174124439u,2179432936u,0u,2194703079u,2192212680u,0u,2191557282u,2191819430u,2192081577u,2192278189u,2192540337u,2192802485u,2193064633u,2193326781u,2193588930u,2193916614u,2194178761u,2194309835u,2194440909u,2194703059u,2195096281u,2195489501u,2195620575u,2195751650u,2196013798u,2196210408u,2196341482u,2196472557u,2196669167u,2196800241u,2192212652u,2192474800u,2192736948u,2192999096u,2193261244u,2193523392u,2193851077u,2194113230u,2194768596u,2195161818u,2194637522u,2195030744u,2195423903u,2191622819u,2191884967u,2193720033u,2195948261u,2196537831u,2179465216u,2191491745u,2191753893u,2192016042u,2192343726u,2192605874u,2192868022u,2193130170u,2193392318u,2193654465u,2193982151u,2168488256u,2168488256u,2168488654u,2194768596u,2195161818u,2168488256u,2168488256u,2168488673u,2195948261u,2168488256u,2168488256u,2168488684u,2168488256u,2168488256u,2192147115u,2192409263u,2192671411u,2192933559u,2193195707u,2193457855u,2193785540u,2194047695u,2194834133u,2195227355u,2194506448u,2194899670u,2195292832u,2191688356u,2191950504u,2193785570u,2196013798u,2196603200u,2168455168u,2168488256u,2168488256u,2168488256u,2168488256u,2168488256u,2168488256u,2168488256u,2168488256u,2168488643u,2168488256u,2168488256u,2168488256u,2168488655u,2194834133u,2195227355u,2168488256u,2168488256u,2168488256u,2168488256u,2168488256u,2168488256u,2168488256u,2168488256u,2168488256u,2168488256u,2168488256u,2168488256u,2168488256u,2168488256u,2168488256u,2193719616u,2168488653u,2194703059u,2195096281u,2194571985u,2194965207u,2195358016u,2168488256u,2168488256u,2193850688u,2168488256u,2168488256u,2168455168u,2202698590u,2202698601u,0u,2202108739u,2202370887u,2202633034u,2202829646u,2203091794u,2203353942u,2203616090u,2203878238u,2204140387u,2204468071u,2204730218u,2204861292u,2204992366u,2205254516u,2195096442u,2206040958u,2206237569u,2206368644u,2206630792u,2206827402u,2206958476u,2207089551u,2207286161u,2207417235u,2207548235u,2202895183u,2203157331u,2203419479u,2203681627u,2203943775u,2204205924u,2204533608u,2205123442u,2205516503u,2205909872u,2205385590u,2195227516u,2202043202u,2202305350u,2202567573u,2207679330u,2206434181u,2206696334u,2179432936u,0u,2202043202u,2202305350u,2202567499u,2202895183u,2203157331u,2203419479u,2203681627u,2203943775u,2204205922u,2204533608u,2168488256u,2168488256u,2168488815u,2205320053u,2195161979u,2168488256u,2168488256u,2168488835u,2206565255u,2168488256u,2168488256u,2168488846u,2168488256u,2168488256u,2202370890u,2202829646u,2203091794u,2203353942u,2203616090u,2203878238u,2204140387u,2204468071u,2205188979u,2205582040u,2205975406u,2205254516u,2195096442u,2202108739u,2202370887u,2202633034u,2203091811u,2206499718u,2206761871u,2168488256u,0u,2168488256u,2207547712u,2168488853u,2168488256u,2207678784u,2168488256u,2168488256u,2168488256u,2168488804u,2168488256u,2168488256u,2168488256u,2168488816u,2205385590u,2195227516u,2168488256u,2168488256u,2168488256u,2168488256u,2168488256u,2168488256u,2168488256u,2168488256u,2168488256u,2202305429u,2168488256u,2207678784u,2168488256u,2168488256u,2168488256u,2168488802u,2168488256u,2205057905u,2205450966u,2205844335u,2205320053u,2195161979u,2168488256u,2207547712u,2168488779u,2203157348u,2168488256u,2168488256u,2168488256u,0u,1130459241u,1952541728u,1281717364u,1701999360u,2187362913u,2187493987u,2187625061u,2187756135u,2187887209u,2188018283u,2188149357u,2188280431u,2188411505u,2188542579u,2188673653u,2188804727u,2188935801u,2179432936u,0u,1399677292u,1814056037u,1953785202u,1929379840u,2189525634u,2189656708u,2189787782u,2189918856u,2190049930u,2190181004u,2190312078u,2190443152u,2190574226u,2190705300u,2190836374u,2190967448u,2191098522u,2179432936u,0u,1399416686u,1929379840u,2168684868u,2169012553u,2172354940u,2170454367u,2172748163u,2172944710u,2168947020u,2169340239u,2169602402u,2171175274u,2171437422u,2171568496u,2173731219u,2173993365u,2174124439u,2179432936u,0u,1316318562u,1701999360u,2186248784u,2186379858u,2186510932u,2186642006u,2186773080u,2179432936u,0u,1070260551u,2920577761u,1073392298u,2863311531u,1071644672u,0u,1111490560u,1048576000u,1072693248u,0u,1040522936u,0u,1073217536u,0u,1073741824u,0u,1070945621u,1031798784u};
#pragma force_active reset
#pragma push
#pragma section code_type ".fzgxpool"
static f64 fzgx_signed_double(s32 value) { return (f64)value; }
static f64 fzgx_unsigned_double(u32 value) { return (f64)value; }
static f32 fzgx_glyph_size(s32 index) {
switch(index) {
case 0:return 32.0f;
case 1:return 24.0f;
default:return 18.0f;
}
}
#pragma force_active reset
#pragma pop
void fn_8_DD64(uptr arg0) {
u8 *p_lbl_8_data_A1E8;
struct fn_8_DD64_lbl_8_rodata_408 *p_lbl_8_rodata_408;
u8 *p_lbl_1_rodata_26F8;
uptr v0;
sptr v1;
sptr v2;
sptr state_value;
s32 cursor_next;
sptr v3;
uptr v4;
f32 v5;
f64 v6;
f32 v7;
const NameEntryOption *v8;
uptr v9;
sptr v10;
uptr v12;
uptr v13;
uptr v14;
sptr v15;
f32 v16;
u16 v17;
f64 v18;
uptr v19;
u8 * v20;
uptr v21;
uptr v22;
f64 v23;
f32 v24;
f64 v25;
f32 v26;
f32 v27;
struct { u32 a[sizeof(FontDrawPacket) / 4]; } loc_18;
Sig_fn_800081C8_Color loc_14;
Sig_fn_800081C8_Color loc_10;
Sig_fn_800081C8_Color loc_C;
u32 loc_8;
uptr lab_t0;
uptr lab_t1;
p_lbl_8_data_A1E8 = (*(u8 (*)[])&lbl_8_data_A1E8);
p_lbl_8_rodata_408 = &(*(struct fn_8_DD64_lbl_8_rodata_408 *)&lbl_8_rodata_408);
fn_800793D4((u8 *)lbl_801A63D0.unk_0, 0, 1024);
v0 = lbl_801A63D0.unk_0;
if ((*(u8 *)&lbl_8_bss_554) != 0) {
v2 = (sptr)(arg0);
v1 = (uptr)&(*(u32 *)&lbl_801A6410);
v3 = (uptr)NAME_ENTRY_TEXT(p_lbl_8_data_A1E8, 160);
v1 = *(u32 *)((u8 *)v1);
v4 = 465;
fn_1_46B4(v1, (void *)v2, (const char *)v3, v4);
v1 = fn_1_4060();
} else {
fn_1_49410();
v1 = 42;
fn_1_494DC(v1);
v1 = 9;
fn_1_495C8(v1);
fn_1_4966C(12.0f, 0.0f);
v1 = (*(fn_8_DD64_Obj_4_bss_5680_Target * *)&lbl_8_bss_550)->unk_3C;
v8 = (const NameEntryOption *)v1 + *(u8 *)arg0;
v19 = v8->cleared;
v3 = (v19 - 10);
v1 = (v19 + 11);
if (v3 >= 0 && (sptr)(v19 + 11) <= (sptr)v8->code) {
v2 = (sptr)((uptr)v8->text[0]);
v1 = v0;
v9 = (v3 << 1);
v3 = 42;
{ sptr __reg_value_v2 = (v2 + v9); v2 = __reg_value_v2; }
v1 = (uptr)strncpy((char *)v1, (const char *)v2, v3);
} else if (v19 < 10) {
v10 = v19 - 10;
v10 = v8->code + v10;
if (v10 < 0) {
v2 = (sptr)((uptr)v8->text[0]);
v1 = v0;
{ sptr __reg_value_v2 = (v2 + (v19 << 1)); v2 = __reg_value_v2; }
lab_t0 = v1;
lab_t1 = v2;
v1 = (uptr)strcpy((char *)lab_t0, (const char *)lab_t1);
{ sptr __reg_value_v2 = (uptr)v8->text[0]; v2 = __reg_value_v2; }
v1 = v0;
v1 = (uptr)strcat((char *)v1, (const char *)v2);
{ sptr __reg_value_v2 = (uptr)v8->text[0]; v2 = __reg_value_v2; }
v1 = v0;
v3 = ((v10 + 10) << 1);
v1 = (uptr)strncat((char *)v1, (const char *)v2, v3);
} else {
v2 = (sptr)((uptr)v8->text[0]);
v1 = v0;
{ sptr __reg_value_v2 = (v2 + (v10 << 1)); v2 = __reg_value_v2; }
lab_t0 = v1;
lab_t1 = v2;
v1 = (uptr)strcpy((char *)lab_t0, (const char *)lab_t1);
v1 = v8->cleared;
v10 = (v1 + 11);
if ((sptr)v10 > (sptr)v8->code) {
v2 = (sptr)((uptr)v8->text[0]);
v1 = v0;
v1 = (uptr)strcat((char *)v1, (const char *)v2);
v1 = v0;
{ sptr __reg_value_v2 = (uptr)v8->text[0]; v2 = __reg_value_v2; }
v3 = ((v10 - v8->code) << 1);
v1 = (uptr)strncat((char *)v1, (const char *)v2, v3);
} else {
v2 = (sptr)((uptr)v8->text[0]);
v1 = v0;
v3 = (v10 << 1);
v1 = (uptr)strncat((char *)v1, (const char *)v2, v3);
}
}
} else {
v2 = (sptr)((uptr)v8->text[0]);
v1 = v0;
{ sptr __reg_value_v2 = (v2 + (v3 << 1)); v2 = __reg_value_v2; }
lab_t0 = v1;
lab_t1 = v2;
v1 = (uptr)strcpy((char *)lab_t0, (const char *)lab_t1);
{ sptr __reg_value_v2 = v8->cleared; v2 = __reg_value_v2; }
v1 = v0;
v3 = v8->code;
v12 = (v2 + 11);
{ sptr __reg_value_v2 = (uptr)v8->text[0]; v2 = __reg_value_v2; }
v3 = ((v12 - v3) << 1);
v1 = (uptr)strncat((char *)v1, (const char *)v2, v3);
}
v2 = (sptr)(*(u8 *)((u8 *)arg0));
v1 = (uptr)(*(fn_8_DD64_Obj_4_bss_5680_Target * *)&lbl_8_bss_550);
if ((uptr)v2 == ((fn_8_DD64_Obj_4_bss_5680_Target *)v1)->unk_D) {
uptr b14;
v2 = (sptr)((v0 + 6));
v1 = (uptr)&lbl_801A63D0;
v3 = 14;
v1 = *(uptr *)((u8 *)v1);
v10 = (v1 + 44);
b14 = (v1 + 88);
v1 = v10;
v1 = (uptr)strncpy((char *)v1, (const char *)v2, v3);
v1 = b14;
{ sptr __reg_value_v2 = (v0 + 22); v2 = __reg_value_v2; }
v3 = 14;
v1 = (uptr)strncpy((char *)v1, (const char *)v2, v3);
v1 = v0;
v3 = v10;
v4 = b14;
{ sptr __reg_value_v2 = (uptr)NAME_ENTRY_TEXT(p_lbl_8_data_A1E8, 184); v2 = __reg_value_v2; }
v1 = sprintf((char *)v1, (const char *)(uptr)v2, v3, v4);
}
v1 = (uptr)(*(fn_8_DD64_Obj_4_bss_5680_Target * *)&lbl_8_bss_550);
v1 = ((fn_8_DD64_Obj_4_bss_5680_Target *)v1)->unk_D;
v1 = (*(u8 *)((u8 *)arg0) - v1);
if (v1 < 0) {
v1 += 4;
}
switch (v1) {
case 0:
v15 = 178;
v16 = fzgx_glyph_size(0);
{ Sig_fn_800081C8_Color color0 = {255, 255, 255, 0}; loc_14 = color0; }
break;
case 1:
v15 = 276;
v16 = fzgx_glyph_size(1);
{ Sig_fn_800081C8_Color color1 = {0, 255, 255, 0}; loc_14 = color1; }
break;
case 2:
v15 = 313;
v16 = fzgx_glyph_size(2);
{ Sig_fn_800081C8_Color color2 = {0, 255, 255, 0}; loc_14 = color2; }
break;
case 3:
v15 = 84;
v16 = fzgx_glyph_size(1);
{ Sig_fn_800081C8_Color color3 = {0, 255, 255, 0}; loc_14 = color3; }
}
state_value = *(u16 *)((u8 *)arg0 + 4);
v3 = v15 - state_value;
v6 = 0.2 * fzgx_signed_double(v3);
if ((sptr)v6 != 0) {
*(u16 *)((u8 *)arg0 + 4) = (sptr)((f64)(uptr)state_value + v6);
} else {
if (v3 < 0) {
v1 = -1;
} else {
v1 = v3 > 0;
}
*(u16 *)((u8 *)arg0 + 4) += v1;
}
v7 = *(f32 *)((u8 *)arg0 + 8);
v6 = 0.2;
*(f32 *)((u8 *)arg0 + 8) = v7 + v6 * (v16 - v7);
v1 = *(u8 *)((u8 *)arg0 + 2);
v13 = v8->cleared;
state_value = v1 + 1;
if (state_value == (sptr)v13 || --v1 > (sptr)v13) {
*(u8 *)((u8 *)arg0 + 1) = 36;
} else if (v1 == (sptr)v13 || state_value < (sptr)v13) {
*(s8 *)((u8 *)arg0 + 1) = -36;
}
v2 = (s8)*(u8 *)((u8 *)arg0 + 1);
v3 = -v2;
v6 = 0.2 * fzgx_signed_double(v3);
if ((sptr)v6 != 0) {
*(u8 *)((u8 *)arg0 + 1) = (sptr)((f64)v2 + v6);
} else {
if (v3 < 0) {
v1 = -1;
} else {
v1 = v3 > 0;
}
*(u8 *)((u8 *)arg0 + 1) += v1;
}
v1 = v0;
v2 = (uptr)NAME_ENTRY_TEXT(p_lbl_8_data_A1E8, 196);
*(u8 *)((u8 *)arg0 + 2) = v8->cleared;
v1 = (uptr)strstr((u8 *)v1, (const u8 *)v2);
p_lbl_1_rodata_26F8 = (*(u8 (*)[])&lbl_1_rodata_26F8);
v15 = 0x10000 - 28914;
v20 = (u8 *)v1;
v24 = 10.1f;
v25 = 24.0;
while (v20 != 0) {
v1 = strlen((const char *)v0);
state_value = v20 - (u8 *)v0;
v3 = v1 - 1;
v1 = (uptr)state_value >> 31;
v1 = v1 + state_value;
state_value = (uptr)v3 >> 2;
v1 >>= 1;
v3 = (uptr)&loc_18 - 4;
v2 = v1 - state_value;
state_value = (uptr)p_lbl_1_rodata_26F8 - 4;
for (v21 = sizeof(loc_18) / 8; v21 != 0; v21--) {
v1 = *(u32 *)((u8 *)state_value + 4);
v22 = *(u32 *)((u8 *)state_value + 8);
state_value += 8;
*(u32 *)((u8 *)v3 + 4) = v1;
*(u32 *)((u8 *)v3 + 8) = v22;
v3 += 8;
}
loc_18.a[0] = v15;
v3 = *(u8 *)((u8 *)arg0 + 1);
v1 = (s8)v3;
v26 = (f32)(sptr)v2 * *(f32 *)((u8 *)arg0 + 8);
v5 = (f32)(v1 + 320);
*(f32 *)((u8 *)&loc_18 + 4) = v5 + v26;
if (__abs((sptr)v2) > 0) {
v3 = 1;
if ((sptr)v2 < 0) v3 = -1;
state_value = (sptr)v2 >> 31;
v1 = state_value ^ (sptr)v2;
v1 -= state_value;
v6 = 12.0;
v7 = *(f32 *)((u8 *)&loc_18 + 4);
*(f32 *)((u8 *)&loc_18 + 4) = v7 + v6 * (v3 * v1);
}
*(f32 *)((u8 *)&loc_18 + 8) = (f32)(uptr)*(u16 *)((u8 *)arg0 + 4);
*(f32 *)((u8 *)&loc_18 + 12) = v24;
loc_18.a[12] = 10;
v5 = 1.0f;
v27 = *(f32 *)((u8 *)arg0 + 8) / v25;
*(f32 *)((u8 *)&loc_18 + 20) = v27;
*(f32 *)((u8 *)&loc_18 + 16) = v27;
{
Sig_fn_800081C8_Color black = {0, 0, 0, 255};
Sig_fn_800081C8_Color white = {255, 255, 255, 255};
loc_10 = black;
loc_C = white;
*(Sig_fn_800081C8_Color *)&loc_18.a[14] = fn_800081C8(loc_10, loc_C, v5);
}
fn_1_4F734((FontDrawPacket *)&loc_18);
v20 = strstr(v20 + 2, NAME_ENTRY_TEXT(p_lbl_8_data_A1E8, 196));
}
v2 = (s8)*(u8 *)((u8 *)arg0 + 1);
v2 += 320;
v5 = (f32)v2;
v6 = (f32)(uptr)*(u16 *)((u8 *)arg0 + 4);
fn_1_496FC(v5, v6);
v18 = *(f32 *)((u8 *)arg0 + 8) / 24.0;
fn_1_4955C(v18, v18);
{
fn_8_DD64_set_color(loc_14);
}
fn_1_4954C(10.0f);
fn_1_4A0D8((const char *)v0);
}
}
#pragma opt_loop_invariants reset
#pragma opt_lifetimes reset
#pragma opt_common_subs reset
/* fzgx:end fn_8_DD64 */

/* fzgx:begin fn_8_E440 */





/* lbl_10_bss_55CD8: .bss size 0x4, 5 refs from sel.c */
typedef struct {
u32 unk_0; /* 12 loads, 7 stores */
uptr unk_4; /* 1 loads, 1 stores */
uptr unk_8; /* 5 loads, 1 stores */
u8 unk_C; /* 8 loads, 1 stores */
u8 unk_D; /* 5 loads, 4 stores */
u8 unk_E; /* 10 loads, 4 stores */
u8 unk_F; /* 3 loads, 12 stores */
u8 unk_10; /* 1 loads, 0 stores */
u8 unk_11; /* 2 loads, 1 stores */
u16 unk_12; /* 3 loads, 3 stores */
u8 unk_14; /* 2 loads, 2 stores */
u8 unk_15; /* 2 loads, 2 stores */
u8 unk_16; /* 2 loads, 2 stores */
u8 unk_17; /* 2 loads, 2 stores */
u32 unk_18; /* 1 loads, 1 stores */
u32 unk_1C; /* 1 loads, 1 stores */
u32 unk_20; /* 3 loads, 2 stores */
u8 pad_24[0x4];
u8 name[0xE]; /* the name: two bytes for each character */
u8 unk_36; /* 2 loads, 1 stores */
u8 unk_37; /* 0 loads, 1 stores */
u8 pad_38[0x2];
u8 unk_3A; /* 2 loads, 2 stores */
u8 unk_3B; /* 5 loads, 2 stores */
uptr unk_3C; /* 4 loads, 2 stores */
} Obj_10_bss_55CD8_Target;





extern u8 lbl_8_bss_555;
extern char *strncpy(char *, const char *, size_t);
extern s32 strncmp(const char *, const char *, size_t);

extern const f64 lbl_8_rodata_B68;
extern const u32 lbl_8_rodata_B60;


extern u8 lbl_1_bss_A48[];


extern void fn_1_A2D84(u32);
typedef struct { u8 r, g, b, a; } MenuColor;
typedef struct {
u16 cur;
u16 max;
u8 *p4;
u8 *p8;
u8 *pC;
u32 pad;
} MenuEntry;
#pragma opt_common_subs off
void fn_8_E440(void) {
u8 *p;
void *rp;
u8 *q;
u32 cnt;
s32 flA;
s32 flB;
s32 flC;
u8 buf[2];
s32 i;
u16 *repeat;
u16 *held;
Obj_10_bss_55CD8_Target *state;
u8 *t8;
MenuEntry *e;
s32 inputIndex;
Obj_10_bss_55CD8_Target *active;
Obj_10_bss_55CD8_Target **inputRef;
s32 prev;
u8 *alternate;
MenuColor v68;
p = (*(u8 (*)[0xA0])&lbl_8_data_A1E8);
flA = 0;
flB = 0;
flC = 0;
if ((*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_0 >> 31) {
if (lbl_8_bss_555 == 0) {
goto end; /* matches retail's single early-exit block */
}
}
state = (*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550);
e = (MenuEntry *)state->unk_3C + state->unk_D;
t8 = (*(u8 (*)[])&lbl_1_bss_9F8) + 8;
if ((((u16 *)t8)[state->unk_C * 10] >> 12) & 1) {
if (e->cur == e->max - 1) {
(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_0 |= 0x20000000;
fn_1_A2D84(0xA9010F00);
} else {
MenuEntry *z;
#ifndef VERSION_GFZJ01 /* retail JP does not clear unk_F here */
(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_F = 0;
#endif
z = (MenuEntry *)(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_3C;
for (i = 0; i < (*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_3B; i++) {
z->cur = z->max - 1;
z++;
}
fn_1_A2D84(0xA9010F00);
}
} else if (((((u16 *)t8)[state->unk_C * 10] >> 8) & 1) && lbl_8_bss_555 == 0) {
s32 cur = e->cur;
if (cur == e->max - 1) {
(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_0 |= 0x20000000;
fn_1_A2D84(0xA9010F00);
} else {
cnt = (u8)(state->unk_E);
flA = 1;
if (cnt == 7 && state->unk_36 != 0) {
flB = 1;
}
{
switch (state->unk_F) {
case 0: q = e->p4 + cur * 2; break;
case 1: q = e->p8 + cur * 2; break;
case 2: q = e->pC + cur * 2; break;
}
}
strncpy((char *)buf, (char *)q, 2);
if (strncmp((char *)q, (char *)NAME_ENTRY_TEXT(p, 0xb4), 2) == 0) {
strncpy((char *)((u8 *)(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550) + (*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_E * 2 + NAME_ENTRY_NAME), (char *)NAME_ENTRY_TEXT(p, 0xb0), 2);
} else {
strncpy((char *)((u8 *)(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550) + (*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_E * 2 + NAME_ENTRY_NAME), (char *)q, 2);
}
{
Obj_10_bss_55CD8_Target **advanceRef = &(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550);
Obj_10_bss_55CD8_Target *advance = *advanceRef;
if (advance->unk_E < 7) {
advance->unk_E = advance->unk_E + 1;
} else {
MenuEntry *z;
s32 j;
z = (MenuEntry *)advance->unk_3C;
for (j = 0; j < (*advanceRef)->unk_3B; j++) {
z->cur = z->max - 1;
z++;
}
}
}
(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_F = 0;
}
} else if (((((u16 *)t8) [(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_C * 10] >> 9) & 1) && lbl_8_bss_555 == 0) {
u32 pos;
state = (*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550);
pos = state->unk_E;
flB = pos != 0;
if (pos == 7 && state->unk_36 != 0) {
(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_36 = 0;
(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_37 = 0;
} else {
if (pos != 0) {
state->unk_E = state->unk_E - 1;
}
for (i = (*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_E; i <= 7; i++) {
if (i < 7) {
u8 *shift = (u8 *)(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550) + i * 2;
shift[NAME_ENTRY_NAME] = shift[NAME_ENTRY_NAME + 2];
shift = (u8 *)(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550) + i * 2;
shift[NAME_ENTRY_NAME + 1] = shift[NAME_ENTRY_NAME + 3];
} else {
*((u8 *)(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550) + i * 2 + NAME_ENTRY_NAME) = 0;
*((u8 *)(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550) + i * 2 + NAME_ENTRY_NAME + 1) = 0;
}
}
}
(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_F = 0;
cnt = (u8)((*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_E);
} else {
held = (u16 *)((*(u8 (*)[])&lbl_1_bss_9F8) + 0x10);
if (((held[(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_C * 10] >> 3) & 1) || (((repeat = (u16 *)((*(u8 (*)[])&lbl_1_bss_9F8) + 0x12), repeat[(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_C * 10]) >> 3) & 1)) {
if ((*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_D == 0) {
(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_D = (*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_3B - 1;
} else {
(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_D = (*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_D - 1;
}
(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_F = 0;
} else if (((held[(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_C * 10] >> 2) & 1) || ((repeat[(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_C * 10] >> 2) & 1)) {
if ((*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_D == (*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_3B - 1) {
(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_D = 0;
} else {
(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_D = (*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_D + 1;
}
(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_F = 0;
} else if ((held[(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_C * 10] & 1) || (repeat[(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_C * 10] & 1) || ((repeat[(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_C * 10] >> 8) & 1)) {
if (e->cur == 0) {
e->cur = e->max - 1;
} else {
e->cur = e->cur - 1;
}
(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_F = 0;
} else if (((held[(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_C * 10] >> 1) & 1) || ((repeat[(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_C * 10] >> 1) & 1) || ((repeat[(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_C * 10] >> 9) & 1)) {
if (e->cur == e->max - 1) {
e->cur = 0;
} else {
e->cur = e->cur + 1;
}
(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_F = 0;
} else if ((((u16 *)t8)[(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_C * 10] >> 11) & 1) {
flC = 1;
(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_F = (*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_F + 1;
if ((*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_F > 2) {
(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_F = 0;
} else if ((*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_F == 1) {
alternate = e->p8;
if (alternate == 0) {
flC = 0;
(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_F = 0;
} else if (strncmp((char *)(alternate + e->cur * 2), (char *)NAME_ENTRY_TEXT(p, 0xb0), 2) == 0) {
flC = 0;
(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_F = 0;
}
} else if ((*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_F == 2) {
alternate = e->pC;
if (alternate == 0) {
(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_F = 0;
} else if (strncmp((char *)(alternate + e->cur * 2), (char *)NAME_ENTRY_TEXT(p, 0xb0), 2) == 0) {
(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_F = 0;
}
}
}
}
{
Obj_10_bss_55CD8_Target **ref = &(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550);
/* Observe the shared state pointer independently before this update stage. */
Obj_10_bss_55CD8_Target *before = *(Obj_10_bss_55CD8_Target **)ref;
Obj_10_bss_55CD8_Target *after;
s32 prev;
prev = *(s8 *)&before->unk_10;
before->unk_10 = ((s8 *)lbl_1_bss_A48)[before->unk_C << 4] >> 2;
after = *ref;
if (*(s8 *)&after->unk_10 == 0) {
u8 t = lbl_1_bss_A48[after->unk_C << 4];
if ((s8)t > 0) {
after->unk_10 = 1;
} else if ((s8)t < 0) {
*(s8 *)&after->unk_10 = -1;
} else {
*(s8 *)&after->unk_10 = prev < 0 ? -1 : 1;
}
}
}
{
Obj_10_bss_55CD8_Target **smoothRef = &(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550);
/* Observe the shared state pointer again for the animation update. */
Obj_10_bss_55CD8_Target *phase = *(Obj_10_bss_55CD8_Target **)smoothRef;
u32 old12;
s32 x;
f64 d;
Obj_10_bss_55CD8_Target *smooth;
phase->unk_11 = phase->unk_11 - phase->unk_10;
smooth = *smoothRef;
old12 = smooth->unk_12;
x = smooth->unk_E * 56 + 98 - old12;
d = lbl_8_rodata_B68 * (f64)x;
if ((s32)d != 0) {
smooth->unk_12 = (s32)((f64)old12 + d);
} else {
s32 step;
if (x < 0) {
step = -1;
} else {
step = x > 0;
}
smooth->unk_12 += step;
}
}
if ((*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_14 != 0) {
(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_14 = (*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_14 - 1;
}
if ((*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_15 != 0) {
(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_15 = (*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_15 - 1;
}
if ((*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_16 != 0) {
(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_16 = (*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_16 - 1;
}
if ((*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_17 != 0) {
(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_17 = (*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_17 - 1;
}
q = (*(u8 (*)[])&lbl_1_bss_9F8) + 0x10;
if (((*(u16 *)(q + (*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_C * 20) >> 3) & 1) || ((*(u16 *)((uptr)((*(u8 (*)[])&lbl_1_bss_9F8) + 0x12) + (*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_C * 20) >> 3) & 1)) {
(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_14 = 8;
}
if (((*(u16 *)(q + (*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_C * 20) >> 2) & 1) || ((*(u16 *)((uptr)((*(u8 (*)[])&lbl_1_bss_9F8) + 0x12) + (*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_C * 20) >> 2) & 1)) {
(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_15 = 8;
}
if ((*(u16 *)(q + (*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_C * 20) & 1) || ((repeat = (u16 *)((*(u8 (*)[])&lbl_1_bss_9F8) + 0x12), repeat[(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_C * 10]) & 1) ||
((repeat[(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_C * 10] >> 8) & 1)) {
(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_16 = 8;
}
if (((*(u16 *)(q + (*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_C * 20) >> 1) & 1) || (((repeat = (u16 *)((*(u8 (*)[])&lbl_1_bss_9F8) + 0x12), repeat[(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_C * 10]) >> 1) & 1) ||
((repeat[(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_C * 10] >> 9) & 1)) {
(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_17 = 8;
}
if (flA != 0) {
v68 = *(const MenuColor *)&lbl_8_rodata_B60;
rp = fn_1_45D0 (*(u32 *)&(*(u32 *)&lbl_801A6410), 0x12, (const char *)NAME_ENTRY_TEXT(p, 0xa0), 0xd4);
*(u16 *)((u8 *)rp + 8) = (u16)((u32)(cnt & 0xFF) * 56 + 0x7e);
*(u16 *)((u8 *)rp + 10) = 0x17a;
*(u8 *)((u8 *)rp + 0) = 1;
*(u8 *)((u8 *)rp + 1) = 0x18;
*(u16 *)((u8 *)rp + 4) = 0x140;
*(u16 *)((u8 *)rp + 6) = 0xb2;
*(u8 *)((u8 *)rp + 2) = buf[0];
*(u8 *)((u8 *)rp + 3) = buf[1];
*(MenuColor *)((u8 *)rp + 0xd) = v68;
*(u8 *)((u8 *)rp + 0xc) = cnt;
fn_1_435C((*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_8);
fn_1_3F8C((char *)NAME_ENTRY_TEXT(p, 0xc8), (void *)fn_8_D630, (void *)rp, 0xb);
}
if (flB != 0) {
(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_20 |= ((u32)0x80000000 >> cnt);
}
if (flA != 0) {
(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_3A = 12;
}
if (flA != 0) {
fn_1_A2D84(0xA9010F00);
}
if (flB != 0) {
fn_1_A2D84(0xA9010200);
}
if (flC != 0) {
fn_1_A2D84(0xA9010000);
}
if (((*(u16 *)(q + (*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_C * 20) >> 3) & 1) || (((repeat = (u16 *)((*(u8 (*)[])&lbl_1_bss_9F8) + 0x12), repeat[(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_C * 10]) >> 3) & 1) ||
((*(u16 *)(q + (*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_C * 20) >> 2) & 1) || ((repeat[(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_C * 10] >> 2) & 1)) {
fn_1_A2D84(0xA9010000);
}
if ((*(u16 *)(q + (*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_C * 20) & 1) || ((repeat = (u16 *)((*(u8 (*)[])&lbl_1_bss_9F8) + 0x12), repeat[(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_C * 10]) & 1) || ((repeat[(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_C * 10] >> 8) & 1) ||
((*(u16 *)(q + (*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_C * 20) >> 1) & 1) || ((repeat[(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_C * 10] >> 1) & 1) || ((repeat[(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_C * 10] >> 9) & 1)) {
fn_1_A2D84(0xA9010000);
}
if (lbl_8_bss_555 != 0) {
fn_1_A2D84(0xA9010200);
(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_0 &= ~0x80000000u;
}
lbl_8_bss_555 = 0;
end:
return;
}
#pragma opt_common_subs reset
/* fzgx:end fn_8_E440 */

/* fzgx:begin fn_8_EFA4 */
#include "rel/title/name_entry.h"
#include "rel/main_rel/game_mode.h"
#ifdef __MWERKS__
extern s16 lbl_1_bss_960;
#endif
extern void fn_1_1380F0(void *);
extern void fn_1_133DBC(s32);
extern void fn_1_48140(u32);
extern u8 lbl_8_bss_554;
extern u8 lbl_8_bss_555;

#pragma section code_type ".fzgxpool"
static const u32 fn_8_EFA4__fzgx_pool_table1[360] = {0x89709094, 0x00000000, 0x82608261, 0x82628263, 0x82648265, 0x82668267, 0x82688269, 0x826A826B, 0x826C826D, 0x826E826F, 0x82708271, 0x82728273, 0x82748275, 0x82768277, 0x82788279, 0x82818282, 0x82838284, 0x82858286, 0x82878288, 0x8289828A, 0x828B828C, 0x828D828E, 0x828F8290, 0x82918292, 0x82938294, 0x82958296, 0x82978298, 0x8299829A, 0x824F8250, 0x82518252, 0x82538254, 0x82558256, 0x82578258, 0x81E781E8, 0x00000000, 0x82818282, 0x82838284, 0x82858286, 0x82878288, 0x8289828A, 0x828B828C, 0x828D828E, 0x828F8290, 0x82918292, 0x82938294, 0x82958296, 0x82978298, 0x8299829A, 0x82608261, 0x82628263, 0x82648265, 0x82668267, 0x82688269, 0x826A826B, 0x826C826D, 0x826E826F, 0x82708271, 0x82728273, 0x82748275, 0x82768277, 0x82788279, 0x81408140, 0x81408140, 0x81408140, 0x81408140, 0x81408140, 0x81408140, 0x00000000, 0x8B4C8D86, 0x00000000, 0x81418142, 0x814C814D, 0x81458143, 0x81448146, 0x81478148, 0x8149817B, 0x817C815E, 0x81818183, 0x8184814F, 0x81518160, 0x81628175, 0x81768169, 0x816A816F, 0x8170816D, 0x816E818F, 0x81908193, 0x81948195, 0x81968197, 0x81E781E8, 0x00000000, 0x82D082E7, 0x82AA82C8, 0x00000000, 0x82A082A2, 0x82A482A6, 0x82A882A9, 0x82AB82AD, 0x82AF82B1, 0x82B382B5, 0x82B782B9, 0x82BB82BD, 0x82BF82C2, 0x82C482C6, 0x82C882C9, 0x82CA82CB, 0x82CC82CD, 0x82D082D3, 0x82D682D9, 0x82DC82DD, 0x82DE82DF, 0x82E082E2, 0x82E482E6, 0x82E782E8, 0x82E982EA, 0x82EB82ED, 0x82EE82EF, 0x82F082F1, 0x82AA82AC, 0x82AE82B0, 0x82B282B4, 0x82B682B8, 0x82BA82BC, 0x82BE82C0, 0x82C382C5, 0x82C782CE, 0x82D182D4, 0x82D782DA, 0x82CF82D2, 0x82D582D8, 0x82DB829F, 0x82A182A3, 0x82A582A7, 0x82C182E1, 0x82E382E5, 0x82EC81E7, 0x81E80000, 0x829F82A1, 0x82A382A5, 0x82A782AA, 0x82AC82AE, 0x82B082B2, 0x82B482B6, 0x82B882BA, 0x82BC82BE, 0x82C082C1, 0x82C582C7, 0x81408140, 0x81408140, 0x814082CE, 0x82D182D4, 0x82D782DA, 0x81408140, 0x81408140, 0x814082E1, 0x82E382E5, 0x81408140, 0x81408140, 0x814082EC, 0x81408140, 0x81408140, 0x82A982AB, 0x82AD82AF, 0x82B182B3, 0x82B582B7, 0x82B982BB, 0x82BD82BF, 0x82C282C4, 0x82C682CF, 0x82D282D5, 0x82D882DB, 0x82CD82D0, 0x82D382D6, 0x82D982A0, 0x82A282A4, 0x82A682A8, 0x82C282E2, 0x82E482E6, 0x82ED8140, 0x81400000, 0x81408140, 0x81408140, 0x81408140, 0x81408140, 0x81408140, 0x81408140, 0x81408140, 0x81408140, 0x814082C3, 0x81408140, 0x81408140, 0x81408140, 0x814082CF, 0x82D282D5, 0x82D882DB, 0x81408140, 0x81408140, 0x81408140, 0x81408140, 0x81408140, 0x81408140, 0x81408140, 0x81408140, 0x81408140, 0x81408140, 0x81408140, 0x81408140, 0x81408140, 0x81408140, 0x81408140, 0x82C18140, 0x814082CD, 0x82D082D3, 0x82D682D9, 0x82CE82D1, 0x82D482D7, 0x82DA8140, 0x81408140, 0x81408140, 0x82C38140, 0x81408140, 0x81408140, 0x81400000, 0x834A835E, 0x834A8369, 0x00000000, 0x83418343, 0x83458347, 0x8349834A, 0x834C834E, 0x83508352, 0x83548356, 0x8358835A, 0x835C835E, 0x83608363, 0x83658367, 0x8369836A, 0x836B836C, 0x836D836E, 0x83718374, 0x82D6837A, 0x837D837E, 0x83808381, 0x83828384, 0x83868388, 0x8389838A, 0x838B838C, 0x838D838F, 0x83908391, 0x83928393, 0x8394834B, 0x834D834F, 0x83518353, 0x83558357, 0x8359835B, 0x835D835F, 0x83618364, 0x83668368, 0x836F8372, 0x837582D7, 0x837B8370, 0x83738376, 0x82D8837C, 0x83408342, 0x83448346, 0x83488395, 0x83968362, 0x83838385, 0x8387838E, 0x81E781E8, 0x00000000, 0x83408342, 0x83448346, 0x8348834B, 0x834D834F, 0x83518353, 0x83558357, 0x8359835B, 0x835D835F, 0x83618362, 0x83668368, 0x81408140, 0x81408140, 0x8140836F, 0x83728375, 0x82D7837B, 0x81408140, 0x81408140, 0x81408383, 0x83858387, 0x81408140, 0x81408140, 0x8140838E, 0x81408140, 0x81408140, 0x8345834A, 0x834C834E, 0x83508352, 0x83548356, 0x8358835A, 0x835C835E, 0x83608363, 0x83658367, 0x83708373, 0x837682D8, 0x837C836E, 0x83718374, 0x82D6837A, 0x83418343, 0x83458347, 0x8349834A, 0x83508363, 0x83848386, 0x8388838F, 0x81408140, 0x00000000, 0x81408140, 0x83948140, 0x81408395, 0x81408140, 0x83968140, 0x81408140, 0x81408140, 0x81408140, 0x81408364, 0x81408140, 0x81408140, 0x81408140, 0x81408370, 0x83738376, 0x82D8837C, 0x81408140, 0x81408140, 0x81408140, 0x81408140, 0x81408140, 0x81408140, 0x81408140, 0x81408140, 0x81408140, 0x83448395, 0x81408140, 0x83968140, 0x81408140, 0x81408140, 0x81408140, 0x81408362, 0x81408140, 0x836E8371, 0x837482D6, 0x837A836F, 0x83728375, 0x82D7837B, 0x81408140, 0x83948140, 0x8140834B, 0x83518364, 0x81408140, 0x81408140, 0x81408140, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_EFA4__fzgx_pool_keep1(void) { const u32 *volatile cp; cp = fn_8_EFA4__fzgx_pool_table1; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_EFA4__fzgx_pool_prime2(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 225.43910217285156f;
}
static const u32 fn_8_EFA4__fzgx_pool_table3[65] = {0x74616C20, 0x4C657474, 0x65727300, 0x82608261, 0x82628263, 0x82648265, 0x82668267, 0x82688269, 0x826A826B, 0x826C826D, 0x826E826F, 0x82708271, 0x82728273, 0x82748275, 0x82768277, 0x82788279, 0x81E781E8, 0x00000000, 0x536D616C, 0x6C204C65, 0x74746572, 0x73000000, 0x82818282, 0x82838284, 0x82858286, 0x82878288, 0x8289828A, 0x828B828C, 0x828D828E, 0x828F8290, 0x82918292, 0x82938294, 0x82958296, 0x82978298, 0x8299829A, 0x81E781E8, 0x00000000, 0x5369676E, 0x73000000, 0x81438144, 0x81488149, 0x817B817C, 0x815E815F, 0x81818183, 0x81848146, 0x8147814C, 0x814D814F, 0x81518162, 0x8169816A, 0x816D816E, 0x816F8170, 0x81908193, 0x81948195, 0x81968197, 0x81E781E8, 0x00000000, 0x4E756D62, 0x65727300, 0x824F8250, 0x82518252, 0x82538254, 0x82558256, 0x82578258, 0x81E781E8, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_EFA4__fzgx_pool_keep3(void) { const u32 *volatile cp; cp = fn_8_EFA4__fzgx_pool_table3; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_EFA4__fzgx_pool_prime4(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 0.21;
    d = 1.6666666666666667;
    d = 0.5;
    s = 48.0f;
    s = 0.25f;
    d = 1.0;
    s = 0.12999999523162842f;
}
static const u32 fn_8_EFA4__fzgx_pool_table5[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_EFA4__fzgx_pool_keep5(void) { const u32 *volatile cp; cp = fn_8_EFA4__fzgx_pool_table5; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_EFA4__fzgx_pool_prime6(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 1.5;
    d = 2.0;
    s = 1.6666666269302368f;
    s = 0.0625f;
    d = 4503601774854144.0;
    d = 4503599627370496.0;
    s = 32.0f;
    s = 24.0f;
    s = 18.0f;
}
static const u32 fn_8_EFA4__fzgx_pool_table7[6] = {0xFFFFFF00, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x000000FF, 0xFFFFFFFF};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_EFA4__fzgx_pool_keep7(void) { const u32 *volatile cp; cp = fn_8_EFA4__fzgx_pool_table7; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_EFA4__fzgx_pool_prime8(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 12.0f;
    s = 0.0f;
}
static const u32 fn_8_EFA4__fzgx_pool_table9[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_EFA4__fzgx_pool_keep9(void) { const u32 *volatile cp; cp = fn_8_EFA4__fzgx_pool_table9; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_EFA4__fzgx_pool_prime10(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 0.2;
    d = 12.0;
    s = 10.100000381469727f;
}
static const u32 fn_8_EFA4__fzgx_pool_table11[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_EFA4__fzgx_pool_keep11(void) { const u32 *volatile cp; cp = fn_8_EFA4__fzgx_pool_table11; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_EFA4__fzgx_pool_prime12(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 24.0;
    s = 1.0f;
    s = 10.0f;
}
static const u32 fn_8_EFA4__fzgx_pool_table13[2] = {0x00FFFF00, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_EFA4__fzgx_pool_keep13(void) { const u32 *volatile cp; cp = fn_8_EFA4__fzgx_pool_table13; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_EFA4__fzgx_pool_prime14(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 1.649999976158142f;
}
static const u32 fn_8_EFA4__fzgx_pool_table15[1] = {0x33333333};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_EFA4__fzgx_pool_keep15(void) { const u32 *volatile cp; cp = fn_8_EFA4__fzgx_pool_table15; }  /* fzgx-allow: S2 pool primer sink */
static const u32 fn_8_EFA4__fzgx_pool_table16[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_EFA4__fzgx_pool_keep16(void) { const u32 *volatile cp; cp = fn_8_EFA4__fzgx_pool_table16; }  /* fzgx-allow: S2 pool primer sink */
static const u32 fn_8_EFA4__fzgx_pool_table17[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_EFA4__fzgx_pool_keep17(void) { const u32 *volatile cp; cp = fn_8_EFA4__fzgx_pool_table17; }  /* fzgx-allow: S2 pool primer sink */
static const u32 fn_8_EFA4__fzgx_pool_table18[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_EFA4__fzgx_pool_keep18(void) { const u32 *volatile cp; cp = fn_8_EFA4__fzgx_pool_table18; }  /* fzgx-allow: S2 pool primer sink */
static const u32 fn_8_EFA4__fzgx_pool_table19[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_EFA4__fzgx_pool_keep19(void) { const u32 *volatile cp; cp = fn_8_EFA4__fzgx_pool_table19; }  /* fzgx-allow: S2 pool primer sink */
static const u32 fn_8_EFA4__fzgx_pool_table20[1] = {0x00FFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_EFA4__fzgx_pool_keep20(void) { const u32 *volatile cp; cp = fn_8_EFA4__fzgx_pool_table20; }  /* fzgx-allow: S2 pool primer sink */
static const u32 fn_8_EFA4__fzgx_pool_table21[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_EFA4__fzgx_pool_keep21(void) { const u32 *volatile cp; cp = fn_8_EFA4__fzgx_pool_table21; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_EFA4__fzgx_pool_prime22(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 6.0;
    d = 20.0;
    s = 167.0f;
    s = 38.0f;
    s = 0.5f;
    s = 68.0f;
    s = 10.199999809265137f;
    s = 320.0f;
    s = 140.0f;
    s = 98.0f;
    s = 0.1899999976158142f;
    s = 178.0f;
    s = 0.18000000715255737f;
    s = 0.17000000178813934f;
    s = 352.0f;
    s = 0.1599999964237213f;
    s = 0.15000000596046448f;
    s = 0.14000000059604645f;
    s = 110.0f;
    s = 250.0f;
    s = 180.0f;
    s = 390.0f;
    s = 378.0f;
}
static const u32 fn_8_EFA4__fzgx_pool_table23[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_EFA4__fzgx_pool_keep23(void) { const u32 *volatile cp; cp = fn_8_EFA4__fzgx_pool_table23; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_8_EFA4__fzgx_pool_prime24(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 1.1;
    d = 0.25;
    s = 346.0f;
    s = 0.11999999731779099f;
    s = 397.0f;
    s = 321.0f;
    d = 2.1666666666666665;
    s = 118.0f;
    s = 0.625f;
    s = 0.30000001192092896f;
}
static const u32 fn_8_EFA4__fzgx_pool_table25[1] = {0x00FFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_8_EFA4__fzgx_pool_keep25(void) { const u32 *volatile cp; cp = fn_8_EFA4__fzgx_pool_table25; }  /* fzgx-allow: S2 pool primer sink */
#pragma section code_type ".text"

/* Generated by `fzgx headers --module option`: layouts recovered from every access in the */
/* module's disassembly (matched or not). Field names are offsets until the librarian names them; */
/* offsets and widths are facts, names are not. Regenerate rather than hand-edit padding. */
/* lbl_4_bss_5680: .bss size 0x4, referenced by 8 functions, shape {'object': 112, 'pointer': 28} */
typedef struct {
u32 unk_0; /* 11 loads, 6 stores */
uptr unk_4; /* 1 loads, 1 stores */
uptr unk_8; /* 4 loads, 1 stores */
u8 unk_C; /* 8 loads, 1 stores */
u8 unk_D; /* 5 loads, 4 stores */
u8 unk_E; /* 10 loads, 3 stores */
u8 unk_F; /* 3 loads, 12 stores */
u8 unk_10; /* 1 loads, 0 stores */
u8 unk_11; /* 2 loads, 1 stores */
u16 unk_12; /* 3 loads, 3 stores */
u8 unk_14; /* 2 loads, 2 stores */
u8 unk_15; /* 2 loads, 2 stores */
u8 unk_16; /* 2 loads, 2 stores */
u8 unk_17; /* 2 loads, 2 stores */
u32 unk_18; /* 1 loads, 1 stores */
u32 unk_1C; /* 1 loads, 1 stores */
u32 unk_20; /* 3 loads, 2 stores */
u8 pad_24[0x4];
u8 name[0xE]; /* the name: two bytes for each character */
u8 unk_36; /* 2 loads, 1 stores */
u8 unk_37; /* 0 loads, 1 stores */
u8 pad_38[0x2];
u8 unk_3A; /* 2 loads, 2 stores */
u8 unk_3B; /* 5 loads, 2 stores */
uptr unk_3C; /* 4 loads, 2 stores */
} Obj_4_bss_5680_Target;

struct fn_4_C768_Copy88 { u32 a[sizeof(FontDrawPacket) / 4]; };
struct fn_4_C768_lbl_1_data_418D4 {
u32 unk_0[1];
};
struct fn_4_C768_Clr { u32 w; };
union NativeColor {u32 w;s8 b[4];};

extern s32 lbl_801A66B4;
#ifdef __MWERKS__
extern struct fn_4_C768_lbl_1_data_418D4 lbl_1_data_418D4;
#else
extern const char *lbl_1_data_418D4[6];
#endif
extern u8 lbl_1_rodata_26F8[];

extern u32 lbl_801A66A0;
extern u32 fn_1_134AD4(void);
extern u32 fn_1_13ABA8(u32);
extern f32 lbl_8006D188(s16);
extern void * memset(void *, int, u32);
extern char * strncpy(char *, const char *, size_t);
extern void fn_1_494DC(s16);
extern void fn_1_495C8(u8);
extern void fn_1_496FC(f32, f32);
extern void fn_1_4955C(f32, f32);
extern void fn_1_49590(f32);
extern void fn_1_495B0(u32);
#ifdef VERSION_GFZP01
/* PAL asks for the name in the console language: retail fn_8_F3BC copies a six-pointer table of the title rodata to the stack and indexes it by the
   language (English, German, French, Spanish, Italian, then the Japanese text the USA code also uses). The five strings are PAL .data objects, defined
   here for the host only (not in the PAL pal_split fragments). */
static const char fzgx_pal_prompt_en[] = "Please enter your name.";
static const char fzgx_pal_prompt_de[] = "Bitte gib deinen Namen ein.";
static const char fzgx_pal_prompt_fr[] = "Veuillez entrer votre nom.";
static const char fzgx_pal_prompt_es[] = "Introduce tu nombre.";
static const char fzgx_pal_prompt_it[] = "Inserisci il tuo nome.";
static const char *const fzgx_pal_name_prompt[6] = {
    fzgx_pal_prompt_en, fzgx_pal_prompt_de, fzgx_pal_prompt_fr, fzgx_pal_prompt_es, fzgx_pal_prompt_it, (const char *)lbl_8_data_A2C8
};
#endif
void fn_8_EFA4(void) {
    f32 *fzgx_value_;
    f32 fzgx_value;
FontDrawPacket loc_20;
u8 buf[3];
struct fn_4_C768_Clr clr_18;
union NativeColor clr_14;
struct fn_4_C768_Clr clr_10;
union NativeColor clr_C;
u32 sp8;
f32 var_f31;
f32 temp_f0;
f32 temp_f0_2;
f32 temp_f0_3;
f32 temp_f0_4;
f32 temp_f0_5;
u32 var_r28;
u32 var_r27;
u32 var_r27_2;
u32 var_r28_2;
u8 *var_r4;
u8 *base;
fn_1_49410();
{
u8 c = (*(Obj_4_bss_5680_Target * (*)[1])&lbl_8_bss_550)[0]->unk_3A;
const NameEntryOption *base = (const NameEntryOption *)(*(Obj_4_bss_5680_Target * (*)[1])&lbl_8_bss_550)[0]->unk_3C + (*(Obj_4_bss_5680_Target * (*)[1])&lbl_8_bss_550)[0]->unk_D;
if (c != 0) {
if (c > 9) {
var_f31 = (f32)((0.5) + (f64)(f32)(c - 0xA) / (6.0));
} else {
var_f31 = (f32)((0.5) + (f64)(f32)(0xA - c) / (20.0));
}
(*(Obj_4_bss_5680_Target * (*)[1])&lbl_8_bss_550)[0]->unk_3A = (*(u8 *)&((*(Obj_4_bss_5680_Target * (*)[1])&lbl_8_bss_550)[0]->unk_3A)) - 1;
} else {
var_f31 = (1.0f);
}
fn_1_134AD4();
if ((*(s16 *)&lbl_1_bss_960) != 3) {
loc_20 = *(FontDrawPacket *)lbl_1_rodata_26F8;
loc_20.image = 0x8F0C;
loc_20.x = (167.0f);
loc_20.y = (38.0f);
loc_20.z = (0.5f);
loc_20.flags = 0xA;
fn_1_4F734(&loc_20);
}
if ((((*(Obj_4_bss_5680_Target * (*)[1])&lbl_8_bss_550)[0]->unk_0) >> 0x1FU) == 0) {
#ifdef VERSION_GFZP01
fn_1_1380F0((void *)fzgx_pal_name_prompt[lbl_801A66B4]);
#else
if (lbl_801A66B4 == 5) {
fn_1_1380F0(&(*(u32 *)&lbl_8_data_A2C8));
} else {
fn_1_1380F0(&(*(u32 *)&lbl_8_data_A2E0));
}
#endif
} else {
fn_1_1380F0((void *)((uptr *)&lbl_1_data_418D4)[lbl_801A66B4]);
}
#ifdef VERSION_GFZP01
fn_1_13ABA8(0x14000000U);
#else
fn_1_13ABA8(0x18000000U);
#endif
loc_20 = *(FontDrawPacket *)lbl_1_rodata_26F8;
loc_20.image = 0x8F0A;
loc_20.x = (0.0f);
loc_20.y = (68.0f);
loc_20.z = (10.1999998f);
fn_1_4F734(&loc_20);
loc_20.x = (320.0f);
loc_20.flags |= 0x80000;
fn_1_4F734(&loc_20);
loc_20 = *(FontDrawPacket *)lbl_1_rodata_26F8;
loc_20.image = 0x8F08;
loc_20.x = (140.0f);
loc_20.y = (98.0f);
loc_20.z = (0.189999998f);
fn_1_4F734(&loc_20);
loc_20.x = (320.0f);
loc_20.flags |= 0x80000;
fn_1_4F734(&loc_20);
loc_20 = *(FontDrawPacket *)lbl_1_rodata_26F8;
loc_20.image = 0x8F05;
loc_20.x = (320.0f);
loc_20.y = (178.0f);
loc_20.z = (0.180000007f);
loc_20.flags = 0xA;
fn_1_4F734(&loc_20);
loc_20 = *(FontDrawPacket *)lbl_1_rodata_26F8;
loc_20.image = 0x8F06;
loc_20.x = (320.0f);
loc_20.y = (178.0f);
loc_20.z = (0.170000002f);
loc_20.flags = 0xA;
fn_1_4F734(&loc_20);
loc_20 = *(FontDrawPacket *)lbl_1_rodata_26F8;
loc_20.image = 0x8F0B;
var_r27 = 0;
var_r28 = 0x62;
loc_20.y = (352.0f);
loc_20.z = (0.159999996f);
do {
loc_20.x = (f32)var_r28;
fn_1_4F734(&loc_20);
var_r27 += 1;
var_r28 += 0x38;
} while (var_r27 < 8);
loc_20 = *(FontDrawPacket *)lbl_1_rodata_26F8;
loc_20.image = 0x8F07;
loc_20.x = (320.0f);
loc_20.y = (178.0f);
loc_20.z = (0.150000006f);
loc_20.flags = 0xA;
loc_20.rotation_z = (s16)(((*(Obj_4_bss_5680_Target * (*)[1])&lbl_8_bss_550)[0]->unk_11 << 8) & 0xFF00);
if ((1.0) != var_f31) {
loc_20.scale_y = var_f31;
loc_20.scale_x = var_f31;
}
fn_1_4F734(&loc_20);
loc_20 = *(FontDrawPacket *)lbl_1_rodata_26F8;
loc_20.x = (320.0f);
loc_20.z = (0.140000001f);
loc_20.flags = 0xA;
loc_20.image = 0x8F0D;
fzgx_value = (110.0f);
loc_20.y = fzgx_value;
{
u8 v = (*(Obj_4_bss_5680_Target * (*)[1])&lbl_8_bss_550)[0]->unk_14;
u8 *cb = (u8 *)&clr_18;
clr_18.w = fn_8_EFA4__fzgx_pool_table16[0];
cb[0] = (u8)((v * 0x10) & 0xF0);
cb[1] = (u8)((v * 0x10) & 0xF0);
cb[2] = (u8)((v * 0x10) & 0xF0);
*(u32 *)loc_20.color_add = clr_18.w;
temp_f0 = (f32)((1.0) + (f64)v / (12.0));
loc_20.scale_y = temp_f0;
loc_20.scale_x = temp_f0;
}
fn_1_4F734(&loc_20);
loc_20.y = (250.0f);
loc_20.image = 0x8F02;
{
u32 v = (*(Obj_4_bss_5680_Target * (*)[1])&lbl_8_bss_550)[0]->unk_15;
clr_14.w = fn_8_EFA4__fzgx_pool_table17[0];
clr_14.b[0] = (u8)((v * 0x10) & 0xF0);
clr_14.b[1] = (u8)((v * 0x10) & 0xF0);
clr_14.b[2] = (u8)((v * 0x10) & 0xF0);
*(u32 *)loc_20.color_add = clr_14.w;
temp_f0_2 = (f32)((1.0) + (f64)v / (12.0));
loc_20.scale_y = temp_f0_2;
loc_20.scale_x = temp_f0_2;
}
fn_1_4F734(&loc_20);
loc_20 = *(FontDrawPacket *)lbl_1_rodata_26F8;
loc_20.y = (180.0f);
loc_20.z = (0.140000001f);
loc_20.x = (250.0f);
loc_20.flags = 0xA;
loc_20.image = 0x8F04;
{
u8 v = (*(Obj_4_bss_5680_Target * (*)[1])&lbl_8_bss_550)[0]->unk_16;
u8 *cb = (u8 *)&clr_10;
clr_10.w = fn_8_EFA4__fzgx_pool_table18[0];
cb[0] = (u8)((v * 0x10) & 0xF0);
cb[1] = (u8)((v * 0x10) & 0xF0);
cb[2] = (u8)((v * 0x10) & 0xF0);
*(u32 *)loc_20.color_add = clr_10.w;
temp_f0_3 = (f32)((1.0) + (f64)v / (12.0));
loc_20.scale_y = temp_f0_3;
loc_20.scale_x = temp_f0_3;
}
fn_1_4F734(&loc_20);
loc_20.x = (390.0f);
loc_20.flags |= 0x80000;
{
u32 v = (*(Obj_4_bss_5680_Target * (*)[1])&lbl_8_bss_550)[0]->unk_17;
clr_C.w = fn_8_EFA4__fzgx_pool_table19[0];
clr_C.b[0] = (u8)((v * 0x10) & 0xF0);
clr_C.b[1] = (u8)((v * 0x10) & 0xF0);
clr_C.b[2] = (u8)((v * 0x10) & 0xF0);
*(u32 *)loc_20.color_add = clr_C.w;
temp_f0_4 = (f32)((1.0) + (f64)v / (12.0));
loc_20.scale_y = temp_f0_4;
loc_20.scale_x = temp_f0_4;
}
fn_1_4F734(&loc_20);
if ((*(Obj_4_bss_5680_Target * (*)[1])&lbl_8_bss_550)[0]->unk_E != 7 || (*(Obj_4_bss_5680_Target * (*)[1])&lbl_8_bss_550)[0]->unk_36 == 0) {
loc_20 = *(FontDrawPacket *)lbl_1_rodata_26F8;
loc_20.image = 0x8F09;
loc_20.y = (378.0f);
loc_20.z = (0.129999995f);
{
f64 t = (0.25) * lbl_8006D188((s16)((lbl_801A66A0 << 8) & 0xFF00));
temp_f0_5 = (f32)((1.1000000000000001) + t);
}
loc_20.flags = 0xA;
loc_20.scale_y = temp_f0_5;
loc_20.scale_x = temp_f0_5;
var_r27_2 = (*(Obj_4_bss_5680_Target * (*)[1])&lbl_8_bss_550)[0]->unk_E;
var_r28_2 = (var_r27_2 * 0x38) + 0x7C;
while (var_r27_2 < 8) {
loc_20.x = (f32)var_r28_2;
fn_1_4F734(&loc_20);
var_r28_2 += 0x38;
var_r27_2 += 1;
}
}
if ((((*(Obj_4_bss_5680_Target * (*)[1])&lbl_8_bss_550)[0]->unk_0) >> 0x1FU) == 0) {
*(struct fn_4_C768_Copy88 *)&loc_20 = *(struct fn_4_C768_Copy88 *)lbl_1_rodata_26F8;
loc_20.image = 0x8F00;
loc_20.x = (f32)((*(Obj_4_bss_5680_Target * (*)[1])&lbl_8_bss_550)[0]->unk_12);
loc_20.y = (346.0f);
loc_20.z = (0.119999997f);
fn_1_4F734(&loc_20);
loc_20.image = 0x8F01;
loc_20.y = (397.0f);
fn_1_4F734(&loc_20);
}
memset(buf, 0, 3);
switch ((*(Obj_4_bss_5680_Target * (*)[1])&lbl_8_bss_550)[0]->unk_F) {
case 0:
default:
var_r4 = (u8 *)(base->text[0] + base->cleared * 2);
break;
case 1:
var_r4 = (u8 *)(base->text[1] + base->cleared * 2);
break;
case 2:
var_r4 = (u8 *)(base->text[2] + base->cleared * 2);
break;
}
strncpy((char *)buf, (const char *)var_r4, 2);
fn_1_49410();
fn_1_494DC(0x2A);
fn_1_495C8(9);
fn_1_496FC((321.0f), (178.0f));
{
f64 t = (2.1666666666666665) * (f64)var_f31;
fn_1_4955C((f32)t, (f32)t);
}
#ifdef VERSION_GFZP01
/* PAL (retail fn_8_F3BC): the language letters are drawn with the 0x80000000 font flag */
fn_1_495B0(0x80000000U);
#endif
fn_1_4A0D8((const char *)buf);
loc_20 = *(FontDrawPacket *)lbl_1_rodata_26F8;
loc_20.image = 0x8F03;
loc_20.x = (118.0f);
loc_20.y = (118.0f);
fzgx_value_ = &loc_20.z;
*fzgx_value_ = (0.189999998f);
fn_1_4F734(&loc_20);
fn_1_49410();
fn_1_494DC(0x2A);
fn_1_496FC((140.0f), (118.0f));
sp8 = fn_8_EFA4__fzgx_pool_table20[0];
fn_1_49514(FONT_COLOR_WORD_AT(&sp8));
if (lbl_801A66B4 == 5) {
fn_1_4955C((0.625f), (0.625f));
} else {
fn_1_4955C((0.5f), (0.5f));
fn_1_49590((0.300000012f));
fn_1_495B0(0x80000000U);
}
fn_1_4A0D8((const char *)base->text[3]);
fn_1_133DBC(1);
}
}
/* fzgx:end fn_8_EFA4 */

/* fzgx:begin fn_8_F9E4 */

typedef struct {
    u32 unk_0;
    uptr unk_4;
    uptr unk_8;
    u8 unk_c;
    u8 pad_d[5];
    u16 unk_12;
    u8 pad_14[4];
    u32 unk_18;
    u32 unk_1c;
    u8 pad_20[0x1b];
    u8 unk_3b;
    uptr unk_3c;
} Obj;

typedef struct {
    u8 unk_0;
    u8 pad_1[3];
    u16 unk_4;
    f32 unk_8;
} Node;

extern u32 lbl_801A6410;
#ifdef __MWERKS__
extern s16 lbl_1_bss_960;
#endif
extern s32 lbl_801A66B4;
#ifdef __MWERKS__
const u8 lbl_8_rodata_408[8] = {0x89,0x70,0x90,0x94,0x00,0x00,0x00,0x00};
const u8 lbl_8_rodata_410[132] = {0x82,0x60,0x82,0x61,0x82,0x62,0x82,0x63,0x82,0x64,0x82,0x65,0x82,0x66,0x82,0x67,0x82,0x68,0x82,0x69,0x82,0x6A,0x82,0x6B,0x82,0x6C,0x82,0x6D,0x82,0x6E,0x82,0x6F,0x82,0x70,0x82,0x71,0x82,0x72,0x82,0x73,0x82,0x74,0x82,0x75,0x82,0x76,0x82,0x77,0x82,0x78,0x82,0x79,0x82,0x81,0x82,0x82,0x82,0x83,0x82,0x84,0x82,0x85,0x82,0x86,0x82,0x87,0x82,0x88,0x82,0x89,0x82,0x8A,0x82,0x8B,0x82,0x8C,0x82,0x8D,0x82,0x8E,0x82,0x8F,0x82,0x90,0x82,0x91,0x82,0x92,0x82,0x93,0x82,0x94,0x82,0x95,0x82,0x96,0x82,0x97,0x82,0x98,0x82,0x99,0x82,0x9A,0x82,0x4F,0x82,0x50,0x82,0x51,0x82,0x52,0x82,0x53,0x82,0x54,0x82,0x55,0x82,0x56,0x82,0x57,0x82,0x58,0x81,0xE7,0x81,0xE8,0x00,0x00,0x00,0x00};
const u8 lbl_8_rodata_494[132] = {0x82,0x81,0x82,0x82,0x82,0x83,0x82,0x84,0x82,0x85,0x82,0x86,0x82,0x87,0x82,0x88,0x82,0x89,0x82,0x8A,0x82,0x8B,0x82,0x8C,0x82,0x8D,0x82,0x8E,0x82,0x8F,0x82,0x90,0x82,0x91,0x82,0x92,0x82,0x93,0x82,0x94,0x82,0x95,0x82,0x96,0x82,0x97,0x82,0x98,0x82,0x99,0x82,0x9A,0x82,0x60,0x82,0x61,0x82,0x62,0x82,0x63,0x82,0x64,0x82,0x65,0x82,0x66,0x82,0x67,0x82,0x68,0x82,0x69,0x82,0x6A,0x82,0x6B,0x82,0x6C,0x82,0x6D,0x82,0x6E,0x82,0x6F,0x82,0x70,0x82,0x71,0x82,0x72,0x82,0x73,0x82,0x74,0x82,0x75,0x82,0x76,0x82,0x77,0x82,0x78,0x82,0x79,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x00,0x00,0x00,0x00};
const u8 lbl_8_rodata_518[8] = {0x8B,0x4C,0x8D,0x86,0x00,0x00,0x00,0x00};
const u8 lbl_8_rodata_520[80] = {0x81,0x41,0x81,0x42,0x81,0x4C,0x81,0x4D,0x81,0x45,0x81,0x43,0x81,0x44,0x81,0x46,0x81,0x47,0x81,0x48,0x81,0x49,0x81,0x7B,0x81,0x7C,0x81,0x5E,0x81,0x81,0x81,0x83,0x81,0x84,0x81,0x4F,0x81,0x51,0x81,0x60,0x81,0x62,0x81,0x75,0x81,0x76,0x81,0x69,0x81,0x6A,0x81,0x6F,0x81,0x70,0x81,0x6D,0x81,0x6E,0x81,0x8F,0x81,0x90,0x81,0x93,0x81,0x94,0x81,0x95,0x81,0x96,0x81,0x97,0x81,0xE7,0x81,0xE8,0x00,0x00,0x00,0x00};
const u8 lbl_8_rodata_570[12] = {0x82,0xD0,0x82,0xE7,0x82,0xAA,0x82,0xC8,0x00,0x00,0x00,0x00};
const u8 lbl_8_rodata_57C[172] = {0x82,0xA0,0x82,0xA2,0x82,0xA4,0x82,0xA6,0x82,0xA8,0x82,0xA9,0x82,0xAB,0x82,0xAD,0x82,0xAF,0x82,0xB1,0x82,0xB3,0x82,0xB5,0x82,0xB7,0x82,0xB9,0x82,0xBB,0x82,0xBD,0x82,0xBF,0x82,0xC2,0x82,0xC4,0x82,0xC6,0x82,0xC8,0x82,0xC9,0x82,0xCA,0x82,0xCB,0x82,0xCC,0x82,0xCD,0x82,0xD0,0x82,0xD3,0x82,0xD6,0x82,0xD9,0x82,0xDC,0x82,0xDD,0x82,0xDE,0x82,0xDF,0x82,0xE0,0x82,0xE2,0x82,0xE4,0x82,0xE6,0x82,0xE7,0x82,0xE8,0x82,0xE9,0x82,0xEA,0x82,0xEB,0x82,0xED,0x82,0xEE,0x82,0xEF,0x82,0xF0,0x82,0xF1,0x82,0xAA,0x82,0xAC,0x82,0xAE,0x82,0xB0,0x82,0xB2,0x82,0xB4,0x82,0xB6,0x82,0xB8,0x82,0xBA,0x82,0xBC,0x82,0xBE,0x82,0xC0,0x82,0xC3,0x82,0xC5,0x82,0xC7,0x82,0xCE,0x82,0xD1,0x82,0xD4,0x82,0xD7,0x82,0xDA,0x82,0xCF,0x82,0xD2,0x82,0xD5,0x82,0xD8,0x82,0xDB,0x82,0x9F,0x82,0xA1,0x82,0xA3,0x82,0xA5,0x82,0xA7,0x82,0xC1,0x82,0xE1,0x82,0xE3,0x82,0xE5,0x82,0xEC,0x81,0xE7,0x81,0xE8,0x00,0x00};
const u8 lbl_8_rodata_628[172] = {0x82,0x9F,0x82,0xA1,0x82,0xA3,0x82,0xA5,0x82,0xA7,0x82,0xAA,0x82,0xAC,0x82,0xAE,0x82,0xB0,0x82,0xB2,0x82,0xB4,0x82,0xB6,0x82,0xB8,0x82,0xBA,0x82,0xBC,0x82,0xBE,0x82,0xC0,0x82,0xC1,0x82,0xC5,0x82,0xC7,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x82,0xCE,0x82,0xD1,0x82,0xD4,0x82,0xD7,0x82,0xDA,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x82,0xE1,0x82,0xE3,0x82,0xE5,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x82,0xEC,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x82,0xA9,0x82,0xAB,0x82,0xAD,0x82,0xAF,0x82,0xB1,0x82,0xB3,0x82,0xB5,0x82,0xB7,0x82,0xB9,0x82,0xBB,0x82,0xBD,0x82,0xBF,0x82,0xC2,0x82,0xC4,0x82,0xC6,0x82,0xCF,0x82,0xD2,0x82,0xD5,0x82,0xD8,0x82,0xDB,0x82,0xCD,0x82,0xD0,0x82,0xD3,0x82,0xD6,0x82,0xD9,0x82,0xA0,0x82,0xA2,0x82,0xA4,0x82,0xA6,0x82,0xA8,0x82,0xC2,0x82,0xE2,0x82,0xE4,0x82,0xE6,0x82,0xED,0x81,0x40,0x81,0x40,0x00,0x00};
const u8 lbl_8_rodata_6D4[172] = {0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x82,0xC3,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x82,0xCF,0x82,0xD2,0x82,0xD5,0x82,0xD8,0x82,0xDB,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x82,0xC1,0x81,0x40,0x81,0x40,0x82,0xCD,0x82,0xD0,0x82,0xD3,0x82,0xD6,0x82,0xD9,0x82,0xCE,0x82,0xD1,0x82,0xD4,0x82,0xD7,0x82,0xDA,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x82,0xC3,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x00,0x00};
const u8 lbl_8_rodata_780[12] = {0x83,0x4A,0x83,0x5E,0x83,0x4A,0x83,0x69,0x00,0x00,0x00,0x00};
const u8 lbl_8_rodata_78C[180] = {0x83,0x41,0x83,0x43,0x83,0x45,0x83,0x47,0x83,0x49,0x83,0x4A,0x83,0x4C,0x83,0x4E,0x83,0x50,0x83,0x52,0x83,0x54,0x83,0x56,0x83,0x58,0x83,0x5A,0x83,0x5C,0x83,0x5E,0x83,0x60,0x83,0x63,0x83,0x65,0x83,0x67,0x83,0x69,0x83,0x6A,0x83,0x6B,0x83,0x6C,0x83,0x6D,0x83,0x6E,0x83,0x71,0x83,0x74,0x82,0xD6,0x83,0x7A,0x83,0x7D,0x83,0x7E,0x83,0x80,0x83,0x81,0x83,0x82,0x83,0x84,0x83,0x86,0x83,0x88,0x83,0x89,0x83,0x8A,0x83,0x8B,0x83,0x8C,0x83,0x8D,0x83,0x8F,0x83,0x90,0x83,0x91,0x83,0x92,0x83,0x93,0x83,0x94,0x83,0x4B,0x83,0x4D,0x83,0x4F,0x83,0x51,0x83,0x53,0x83,0x55,0x83,0x57,0x83,0x59,0x83,0x5B,0x83,0x5D,0x83,0x5F,0x83,0x61,0x83,0x64,0x83,0x66,0x83,0x68,0x83,0x6F,0x83,0x72,0x83,0x75,0x82,0xD7,0x83,0x7B,0x83,0x70,0x83,0x73,0x83,0x76,0x82,0xD8,0x83,0x7C,0x83,0x40,0x83,0x42,0x83,0x44,0x83,0x46,0x83,0x48,0x83,0x95,0x83,0x96,0x83,0x62,0x83,0x83,0x83,0x85,0x83,0x87,0x83,0x8E,0x81,0xE7,0x81,0xE8,0x00,0x00,0x00,0x00};
const u8 lbl_8_rodata_840[180] = {0x83,0x40,0x83,0x42,0x83,0x44,0x83,0x46,0x83,0x48,0x83,0x4B,0x83,0x4D,0x83,0x4F,0x83,0x51,0x83,0x53,0x83,0x55,0x83,0x57,0x83,0x59,0x83,0x5B,0x83,0x5D,0x83,0x5F,0x83,0x61,0x83,0x62,0x83,0x66,0x83,0x68,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x83,0x6F,0x83,0x72,0x83,0x75,0x82,0xD7,0x83,0x7B,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x83,0x83,0x83,0x85,0x83,0x87,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x83,0x8E,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x83,0x45,0x83,0x4A,0x83,0x4C,0x83,0x4E,0x83,0x50,0x83,0x52,0x83,0x54,0x83,0x56,0x83,0x58,0x83,0x5A,0x83,0x5C,0x83,0x5E,0x83,0x60,0x83,0x63,0x83,0x65,0x83,0x67,0x83,0x70,0x83,0x73,0x83,0x76,0x82,0xD8,0x83,0x7C,0x83,0x6E,0x83,0x71,0x83,0x74,0x82,0xD6,0x83,0x7A,0x83,0x41,0x83,0x43,0x83,0x45,0x83,0x47,0x83,0x49,0x83,0x4A,0x83,0x50,0x83,0x63,0x83,0x84,0x83,0x86,0x83,0x88,0x83,0x8F,0x81,0x40,0x81,0x40,0x00,0x00,0x00,0x00};
const u8 lbl_8_rodata_8F4[180] = {0x81,0x40,0x81,0x40,0x83,0x94,0x81,0x40,0x81,0x40,0x83,0x95,0x81,0x40,0x81,0x40,0x83,0x96,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x83,0x64,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x83,0x70,0x83,0x73,0x83,0x76,0x82,0xD8,0x83,0x7C,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x83,0x44,0x83,0x95,0x81,0x40,0x81,0x40,0x83,0x96,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x83,0x62,0x81,0x40,0x81,0x40,0x83,0x6E,0x83,0x71,0x83,0x74,0x82,0xD6,0x83,0x7A,0x83,0x6F,0x83,0x72,0x83,0x75,0x82,0xD7,0x83,0x7B,0x81,0x40,0x81,0x40,0x83,0x94,0x81,0x40,0x81,0x40,0x83,0x4B,0x83,0x51,0x83,0x64,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x81,0x40,0x00,0x00,0x00,0x00};
const u8 lbl_8_rodata_9A8[16] = {0x43,0x61,0x70,0x69,0x74,0x61,0x6C,0x20,0x4C,0x65,0x74,0x74,0x65,0x72,0x73,0x00};
const u8 lbl_8_rodata_9B8[60] = {0x82,0x60,0x82,0x61,0x82,0x62,0x82,0x63,0x82,0x64,0x82,0x65,0x82,0x66,0x82,0x67,0x82,0x68,0x82,0x69,0x82,0x6A,0x82,0x6B,0x82,0x6C,0x82,0x6D,0x82,0x6E,0x82,0x6F,0x82,0x70,0x82,0x71,0x82,0x72,0x82,0x73,0x82,0x74,0x82,0x75,0x82,0x76,0x82,0x77,0x82,0x78,0x82,0x79,0x81,0xE7,0x81,0xE8,0x00,0x00,0x00,0x00};
const u8 lbl_8_rodata_9F4[14] = {0x53,0x6D,0x61,0x6C,0x6C,0x20,0x4C,0x65,0x74,0x74,0x65,0x72,0x73,0x00};
const u8 lbl_8_rodata_A04[60] = {0x82,0x81,0x82,0x82,0x82,0x83,0x82,0x84,0x82,0x85,0x82,0x86,0x82,0x87,0x82,0x88,0x82,0x89,0x82,0x8A,0x82,0x8B,0x82,0x8C,0x82,0x8D,0x82,0x8E,0x82,0x8F,0x82,0x90,0x82,0x91,0x82,0x92,0x82,0x93,0x82,0x94,0x82,0x95,0x82,0x96,0x82,0x97,0x82,0x98,0x82,0x99,0x82,0x9A,0x81,0xE7,0x81,0xE8,0x00,0x00,0x00,0x00};
const u8 lbl_8_rodata_A40[6] = {0x53,0x69,0x67,0x6E,0x73,0x00};
const u8 lbl_8_rodata_A48[68] = {0x81,0x43,0x81,0x44,0x81,0x48,0x81,0x49,0x81,0x7B,0x81,0x7C,0x81,0x5E,0x81,0x5F,0x81,0x81,0x81,0x83,0x81,0x84,0x81,0x46,0x81,0x47,0x81,0x4C,0x81,0x4D,0x81,0x4F,0x81,0x51,0x81,0x62,0x81,0x69,0x81,0x6A,0x81,0x6D,0x81,0x6E,0x81,0x6F,0x81,0x70,0x81,0x90,0x81,0x93,0x81,0x94,0x81,0x95,0x81,0x96,0x81,0x97,0x81,0xE7,0x81,0xE8,0x00,0x00,0x00,0x00};
const u8 lbl_8_rodata_A8C[8] = {0x4E,0x75,0x6D,0x62,0x65,0x72,0x73,0x00};
const u8 lbl_8_rodata_A94[100] = {0x82,0x4F,0x82,0x50,0x82,0x51,0x82,0x52,0x82,0x53,0x82,0x54,0x82,0x55,0x82,0x56,0x82,0x57,0x82,0x58,0x81,0xE7,0x81,0xE8,0x00,0x00,0x00,0x00,0x3F,0xCA,0xE1,0x47,0xAE,0x14,0x7A,0xE1,0x3F,0xFA,0xAA,0xAA,0xAA,0xAA,0xAA,0xAB,0x3F,0xE0,0x00,0x00,0x00,0x00,0x00,0x00,0x42,0x40,0x00,0x00,0x3E,0x80,0x00,0x00,0x3F,0xF0,0x00,0x00,0x00,0x00,0x00,0x00,0x3E,0x05,0x1E,0xB8,0x00,0x00,0x00,0x00,0x3F,0xF8,0x00,0x00,0x00,0x00,0x00,0x00,0x40,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x3F,0xD5,0x55,0x55,0x3D,0x80,0x00,0x00};
const u8 lbl_8_rodata_AF8[8] = {0x43,0x30,0x00,0x00,0x80,0x00,0x00,0x00};
const u8 lbl_8_rodata_B00[8] = {0x43,0x30,0x00,0x00,0x00,0x00,0x00,0x00};
#else
extern const u8 lbl_8_rodata_408[8];
extern const u8 lbl_8_rodata_410[132];
extern const u8 lbl_8_rodata_494[132];
extern const u8 lbl_8_rodata_518[8];
extern const u8 lbl_8_rodata_520[80];
extern const u8 lbl_8_rodata_570[12];
extern const u8 lbl_8_rodata_57C[172];
extern const u8 lbl_8_rodata_628[172];
extern const u8 lbl_8_rodata_6D4[172];
extern const u8 lbl_8_rodata_780[12];
extern const u8 lbl_8_rodata_78C[180];
extern const u8 lbl_8_rodata_840[180];
extern const u8 lbl_8_rodata_8F4[180];
extern const u8 lbl_8_rodata_9A8[16];
extern const u8 lbl_8_rodata_9B8[60];
extern const u8 lbl_8_rodata_9F4[14];
extern const u8 lbl_8_rodata_A04[60];
extern const u8 lbl_8_rodata_A40[6];
extern const u8 lbl_8_rodata_A48[68];
extern const u8 lbl_8_rodata_A8C[8];
extern const u8 lbl_8_rodata_A94[100];
extern const u8 lbl_8_rodata_AF8[8];
extern const u8 lbl_8_rodata_B00[8];
#endif
const f32 fn_8_F9E4__lbl_8_rodata_B00__fzgx_offset_8[1] = {32.0f};
const f32 fn_8_F9E4__lbl_8_rodata_B00__fzgx_offset_C[1] = {24.0f};
const f32 fn_8_F9E4__lbl_8_rodata_B00__fzgx_offset_10[1] = {18.0f};
#ifdef __MWERKS__
const u8 fn_8_F9E4__lbl_8_rodata_B00__fzgx_offset_14[76] = {0xFF,0xFF,0xFF,0x00,0x00,0xFF,0xFF,0x00,0x00,0xFF,0xFF,0x00,0x00,0xFF,0xFF,0x00,0x00,0x00,0x00,0xFF,0xFF,0xFF,0xFF,0xFF,0x41,0x40,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x3F,0xC9,0x99,0x99,0x99,0x99,0x99,0x9A,0x40,0x28,0x00,0x00,0x00,0x00,0x00,0x00,0x41,0x21,0x99,0x9A,0x00,0x00,0x00,0x00,0x40,0x38,0x00,0x00,0x00,0x00,0x00,0x00,0x3F,0x80,0x00,0x00,0x41,0x20,0x00,0x00};
#else
/* only an unused layout primer takes its address: the offset is the PowerPC one, not a host member */
FZGX_OWNER(lbl_8_rodata_B14);
#define fn_8_F9E4__lbl_8_rodata_B00__fzgx_offset_14 (*(const u8 (*)[76])(lbl_8_rodata_B14__fzgx_owner + 0x0))
#endif
extern void fn_1_47F74(s32);
extern void fn_1_411A4(u32);
extern void fn_1_A2D84(u32);

#include "rel/title/name_entry_option.h"
#ifdef __MWERKS__
NameEntryOption fn_8_F9E4__fzgx_obj_lbl_8_data_A1E8[4] __attribute__((aligned(8))) = {
    {0, 64, {lbl_8_rodata_410, lbl_8_rodata_494, 0, lbl_8_rodata_408}},
    {0, 38, {lbl_8_rodata_520, 0, 0, lbl_8_rodata_518}},
    {0, 85, {lbl_8_rodata_57C, lbl_8_rodata_628, lbl_8_rodata_6D4, lbl_8_rodata_570}},
    {0, 88, {lbl_8_rodata_78C, lbl_8_rodata_840, lbl_8_rodata_8F4, lbl_8_rodata_780}},
};
NameEntryOption fn_8_F9E4__lbl_8_data_A1E8__fzgx_offset_50[4] = {
    {0, 28, {lbl_8_rodata_9B8, 0, 0, lbl_8_rodata_9A8}},
    {0, 28, {lbl_8_rodata_A04, 0, 0, lbl_8_rodata_9F4}},
    {0, 32, {lbl_8_rodata_A48, 0, 0, lbl_8_rodata_A40}},
    {0, 12, {lbl_8_rodata_A94, 0, 0, lbl_8_rodata_A8C}},
};
#else
/* The two option tables are lbl_8_data_A1E8 itself (rel/title/name_entry_option.h). */
FZGX_OWNER(lbl_8_data_A1E8);
#define fn_8_F9E4__fzgx_obj_lbl_8_data_A1E8 (*(NameEntryOption (*)[4])lbl_8_data_A1E8__fzgx_owner)
#define fn_8_F9E4__lbl_8_data_A1E8__fzgx_offset_50 (*(NameEntryOption (*)[4])(lbl_8_data_A1E8__fzgx_owner + 4 * sizeof(NameEntryOption)))
#endif
#ifdef __MWERKS__
u8 fn_8_F9E4__fzgx_obj_lbl_8_data_A288[64] = "name_entry.c\000\000\000\000\201@\000\000\201\347\000\000%s\201@\201@\201@%s\000\000\201\350\000"
    "\000name_entry_fixed_letter";
u8 fn_8_F9E4__fzgx_obj_lbl_8_data_A2C8[24] = "\226\274\221O\202\360\223\374\202\352\202\304\202\255\202\276\202\263\202\242\201B\000";
u8 fn_8_F9E4__fzgx_obj_lbl_8_data_A2E0[56] = "Please enter your name.  \000\000\000\203G\203t\203[\203\215\000\000\000\000\202e\201|\202y\202d"
    "\202q\202n\000\000\000";
u8 fn_8_F9E4__lbl_8_data_A2E0__fzgx_offset_38[16] = "name_entry_main";
u8 fn_8_F9E4__lbl_8_data_A2E0__fzgx_offset_48[24] = "name_entry_disp_main\000\000\000";
u8 fn_8_F9E4__lbl_8_data_A2E0__fzgx_offset_60[16] = "name_entry_line";
#else
FZGX_OWNER(lbl_8_data_A288);
#define fn_8_F9E4__fzgx_obj_lbl_8_data_A288 (*(u8 (*)[64])(lbl_8_data_A288__fzgx_owner + 0x0))
FZGX_OWNER(lbl_8_data_A2C8);
#define fn_8_F9E4__fzgx_obj_lbl_8_data_A2C8 (*(u8 (*)[24])(lbl_8_data_A2C8__fzgx_owner + 0x0))
FZGX_OWNER(lbl_8_data_A2E0);
#define fn_8_F9E4__fzgx_obj_lbl_8_data_A2E0 (*(u8 (*)[56])(lbl_8_data_A2E0__fzgx_owner + 0x0))
#define fn_8_F9E4__lbl_8_data_A2E0__fzgx_offset_38 (*(u8 (*)[16])(lbl_8_data_A2E0__fzgx_owner + 0x38))
#define fn_8_F9E4__lbl_8_data_A2E0__fzgx_offset_48 (*(u8 (*)[24])(lbl_8_data_A2E0__fzgx_owner + 0x48))
#define fn_8_F9E4__lbl_8_data_A2E0__fzgx_offset_60 (*(u8 (*)[16])(lbl_8_data_A2E0__fzgx_owner + 0x60))
#endif
#ifdef __MWERKS__
Obj *fn_8_F9E4__fzgx_obj_lbl_8_bss_550;
#else
#define fn_8_F9E4__fzgx_obj_lbl_8_bss_550 (*(Obj **)&lbl_8_bss_550)
#endif
#ifdef __MWERKS__
u8 fn_8_F9E4__fzgx_obj_lbl_8_bss_554;
u8 fn_8_F9E4__fzgx_obj_lbl_8_bss_555;
#else
FZGX_OWNER(lbl_8_bss_554);
#define fn_8_F9E4__fzgx_obj_lbl_8_bss_554 (*(u8 *)(lbl_8_bss_554__fzgx_owner + 0x0))
FZGX_OWNER(lbl_8_bss_555);
#define fn_8_F9E4__fzgx_obj_lbl_8_bss_555 (*(u8 *)(lbl_8_bss_555__fzgx_owner + 0x0))
#endif
#pragma section code_type ".fzgxpool"
static void name_entry_data_layout(void) {
    const void *volatile sink; /* fzgx-allow: S2 discarded measured section-layout primer */
    sink = &fn_8_F9E4__fzgx_obj_lbl_8_data_A1E8;
    sink = &fn_8_F9E4__fzgx_obj_lbl_8_data_A288;
    sink = &fn_8_F9E4__fzgx_obj_lbl_8_data_A2C8;
    sink = &fn_8_F9E4__fzgx_obj_lbl_8_data_A2E0;
}
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
static void name_entry_rodata_layout(void) {
    const void *volatile sink; /* fzgx-allow: S2 discarded measured section-layout primer */
    sink = &lbl_8_rodata_408;
    sink = &lbl_8_rodata_410;
    sink = &lbl_8_rodata_494;
    sink = &lbl_8_rodata_518;
    sink = &lbl_8_rodata_520;
    sink = &lbl_8_rodata_570;
    sink = &lbl_8_rodata_57C;
    sink = &lbl_8_rodata_628;
    sink = &lbl_8_rodata_6D4;
    sink = &lbl_8_rodata_780;
    sink = &lbl_8_rodata_78C;
    sink = &lbl_8_rodata_840;
    sink = &lbl_8_rodata_8F4;
    sink = &lbl_8_rodata_9A8;
    sink = &lbl_8_rodata_9B8;
    sink = &lbl_8_rodata_9F4;
    sink = &lbl_8_rodata_A04;
    sink = &lbl_8_rodata_A40;
    sink = &lbl_8_rodata_A48;
    sink = &lbl_8_rodata_A8C;
    sink = &lbl_8_rodata_A94;
    sink = &lbl_8_rodata_AF8;
    sink = &lbl_8_rodata_B00;
    sink = &fn_8_F9E4__lbl_8_rodata_B00__fzgx_offset_8;
    sink = &fn_8_F9E4__lbl_8_rodata_B00__fzgx_offset_C;
    sink = &fn_8_F9E4__lbl_8_rodata_B00__fzgx_offset_10;
    sink = &fn_8_F9E4__lbl_8_rodata_B00__fzgx_offset_14;
}
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
static void name_entry_bss_layout(void) {
    const void *volatile sink; /* fzgx-allow: S2 discarded measured section-layout primer */
    sink = &fn_8_F9E4__fzgx_obj_lbl_8_bss_550;
    sink = &fn_8_F9E4__fzgx_obj_lbl_8_bss_554;
    sink = &fn_8_F9E4__fzgx_obj_lbl_8_bss_555;
}
#pragma section code_type ".text"

/* ---- A3 lot (PAL): retail fn_8_FE24, the name-entry setup of the PAL title, is fn_8_F9E4 with two differences ----
 * - the two asserted allocation lines are those of PAL's longer name_entry.c (0x553 / 0x20A);
 * - the option table comes from a per-language table (retail: six table words and six counts at lbl_8_data_A1E8 + 0x1E0 / 0x1F8,
 *   indexed by lbl_801A66B4: 0 the Latin table of lbl_8_data_A1E8, 1 German, 2 French, 3 Spanish, 4 Italian, 5 the Japanese table).
 * The callees and their arguments are F9E4's (fn_8_E440, fn_8_EFA4 = retail fn_8_F3BC, fn_8_DD64); the three task names are the
 * same strings at other retail addresses. Read against the PAL asm, not executed; MWCC never builds this arm for PAL (the retail
 * asm is linked). */
#ifdef VERSION_GFZP01
#define NAME_ENTRY_ALLOC_LINE_OBJ 0x553
#define NAME_ENTRY_ALLOC_LINE_NODE 0x20a
#elif defined(VERSION_GFZJ01)
#define NAME_ENTRY_ALLOC_LINE_OBJ 0x4ed
#define NAME_ENTRY_ALLOC_LINE_NODE 0x1a5
#else
#define NAME_ENTRY_ALLOC_LINE_OBJ 0x4ef
#define NAME_ENTRY_ALLOC_LINE_NODE 0x1a5
#endif
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
/* PAL (retail fn_8_FE24): the name-entry option tables of the four western languages. Retail keeps them in lbl_8_data_13938 /
 * 13988 / 139D8 / 13A28 (four NameEntryOption each) and the text they point at in rodata AA8..F20; no C source defines those yet, so
 * the host reads these copies (retail bytes, checked against the PAL REL). The option tables are writable, as in retail:
 * clear_name_entry_flag zeroes the `cleared` word of the first entry. */
static const u8 name_entry_de_upper[64] = {
    0x82, 0x60, 0x82, 0x61, 0x82, 0x62, 0x82, 0x63,
    0x82, 0x64, 0x82, 0x65, 0x82, 0x66, 0x82, 0x67,
    0x82, 0x68, 0x82, 0x69, 0x82, 0x6A, 0x82, 0x6B,
    0x82, 0x6C, 0x82, 0x6D, 0x82, 0x6E, 0x82, 0x6F,
    0x82, 0x70, 0x82, 0x71, 0x82, 0x72, 0x82, 0x73,
    0x82, 0x74, 0x82, 0x75, 0x82, 0x76, 0x82, 0x77,
    0x82, 0x78, 0x82, 0x79, 0x86, 0xC4, 0x86, 0xD6,
    0x86, 0xDC, 0x81, 0xE7, 0x81, 0xE8, 0x00, 0x00,
}; /* retail lbl_8_rodata_AB8 */
static const u8 name_entry_de_upper_label[16] = "Gro\xDF" "buchstaben"; /* retail lbl_8_rodata_AA8 */
static const u8 name_entry_de_lower[68] = {
    0x82, 0x81, 0x82, 0x82, 0x82, 0x83, 0x82, 0x84,
    0x82, 0x85, 0x82, 0x86, 0x82, 0x87, 0x82, 0x88,
    0x82, 0x89, 0x82, 0x8A, 0x82, 0x8B, 0x82, 0x8C,
    0x82, 0x8D, 0x82, 0x8E, 0x82, 0x8F, 0x82, 0x90,
    0x82, 0x91, 0x82, 0x92, 0x82, 0x93, 0x82, 0x94,
    0x82, 0x95, 0x82, 0x96, 0x82, 0x97, 0x82, 0x98,
    0x82, 0x99, 0x82, 0x9A, 0x86, 0xDF, 0x86, 0xE4,
    0x86, 0xF6, 0x86, 0xFC, 0x81, 0xE7, 0x81, 0xE8,
    0x00, 0x00, 0x00, 0x00,
}; /* retail rgn_lbl_8_rodata_B08 */
static const u8 name_entry_de_lower_label[16] = "Kleinbuchstaben"; /* retail rgn_lbl_8_rodata_AF8 */
static const u8 name_entry_de_signs[68] = {
    0x81, 0x43, 0x81, 0x44, 0x81, 0x48, 0x81, 0x49,
    0x81, 0x7B, 0x81, 0x7C, 0x81, 0x5E, 0x81, 0x5F,
    0x81, 0x81, 0x81, 0x83, 0x81, 0x84, 0x81, 0x46,
    0x81, 0x47, 0x81, 0x4C, 0x81, 0x4D, 0x81, 0x4F,
    0x81, 0x51, 0x81, 0x62, 0x81, 0x69, 0x81, 0x6A,
    0x81, 0x6D, 0x81, 0x6E, 0x81, 0x6F, 0x81, 0x70,
    0x81, 0x90, 0x81, 0x93, 0x81, 0x94, 0x81, 0x95,
    0x81, 0x96, 0x81, 0x97, 0x81, 0xE7, 0x81, 0xE8,
    0x00, 0x00, 0x00, 0x00,
}; /* retail lbl_8_rodata_B54 */
static const u8 name_entry_de_signs_label[8] = "Zeichen"; /* retail lbl_8_rodata_B4C */
static const u8 name_entry_de_digits[28] = {
    0x82, 0x4F, 0x82, 0x50, 0x82, 0x51, 0x82, 0x52,
    0x82, 0x53, 0x82, 0x54, 0x82, 0x55, 0x82, 0x56,
    0x82, 0x57, 0x82, 0x58, 0x81, 0xE7, 0x81, 0xE8,
    0x00, 0x00, 0x00, 0x00,
}; /* retail rgn_lbl_8_rodata_BA0 */
static const u8 name_entry_de_digits_label[8] = "Zahlen"; /* retail rgn_lbl_8_rodata_B98 */
static NameEntryOption name_entry_options_de[4] = {
    {0, 31, {name_entry_de_upper, 0, 0, name_entry_de_upper_label}},
    {0, 32, {name_entry_de_lower, 0, 0, name_entry_de_lower_label}},
    {0, 32, {name_entry_de_signs, 0, 0, name_entry_de_signs_label}},
    {0, 12, {name_entry_de_digits, 0, 0, name_entry_de_digits_label}},
};
static const u8 name_entry_fr_upper[92] = {
    0x82, 0x60, 0x82, 0x61, 0x82, 0x62, 0x82, 0x63,
    0x82, 0x64, 0x82, 0x65, 0x82, 0x66, 0x82, 0x67,
    0x82, 0x68, 0x82, 0x69, 0x82, 0x6A, 0x82, 0x6B,
    0x82, 0x6C, 0x82, 0x6D, 0x82, 0x6E, 0x82, 0x6F,
    0x82, 0x70, 0x82, 0x71, 0x82, 0x72, 0x82, 0x73,
    0x82, 0x74, 0x82, 0x75, 0x82, 0x76, 0x82, 0x77,
    0x82, 0x78, 0x82, 0x79, 0x86, 0xC2, 0x86, 0xC0,
    0x86, 0xC4, 0x86, 0xC7, 0x86, 0xC9, 0x86, 0xC8,
    0x86, 0xCA, 0x86, 0xCB, 0x86, 0xCE, 0x86, 0xCF,
    0x86, 0xD4, 0x86, 0xBD, 0x86, 0xD6, 0x86, 0xD9,
    0x86, 0xDB, 0x86, 0xDC, 0x81, 0xE7, 0x81, 0xE8,
    0x00, 0x00, 0x00, 0x00,
}; /* retail rgn_lbl_8_rodata_BC8 */
static const u8 name_entry_fr_upper_label[12] = "Majuscules"; /* retail rgn_lbl_8_rodata_BBC */
static const u8 name_entry_fr_lower[92] = {
    0x82, 0x81, 0x82, 0x82, 0x82, 0x83, 0x82, 0x84,
    0x82, 0x85, 0x82, 0x86, 0x82, 0x87, 0x82, 0x88,
    0x82, 0x89, 0x82, 0x8A, 0x82, 0x8B, 0x82, 0x8C,
    0x82, 0x8D, 0x82, 0x8E, 0x82, 0x8F, 0x82, 0x90,
    0x82, 0x91, 0x82, 0x92, 0x82, 0x93, 0x82, 0x94,
    0x82, 0x95, 0x82, 0x96, 0x82, 0x97, 0x82, 0x98,
    0x82, 0x99, 0x82, 0x9A, 0x86, 0xE2, 0x86, 0xE0,
    0x86, 0xE4, 0x86, 0xE7, 0x86, 0xE9, 0x86, 0xE8,
    0x86, 0xEA, 0x86, 0xEB, 0x86, 0xEE, 0x86, 0xEF,
    0x86, 0xF4, 0x86, 0xBE, 0x86, 0xF6, 0x86, 0xF9,
    0x86, 0xFB, 0x86, 0xFC, 0x81, 0xE7, 0x81, 0xE8,
    0x00, 0x00, 0x00, 0x00,
}; /* retail lbl_8_rodata_C30 */
static const u8 name_entry_fr_lower_label[12] = "Minuscules"; /* retail rgn_lbl_8_rodata_C24 */
static const u8 name_entry_fr_signs[68] = {
    0x81, 0x43, 0x81, 0x44, 0x81, 0x48, 0x81, 0x49,
    0x81, 0x7B, 0x81, 0x7C, 0x81, 0x5E, 0x81, 0x5F,
    0x81, 0x81, 0x81, 0x83, 0x81, 0x84, 0x81, 0x46,
    0x81, 0x47, 0x81, 0x4C, 0x81, 0x4D, 0x81, 0x4F,
    0x81, 0x51, 0x81, 0x62, 0x81, 0x69, 0x81, 0x6A,
    0x81, 0x6D, 0x81, 0x6E, 0x81, 0x6F, 0x81, 0x70,
    0x81, 0x90, 0x81, 0x93, 0x81, 0x94, 0x81, 0x95,
    0x81, 0x96, 0x81, 0x97, 0x81, 0xE7, 0x81, 0xE8,
    0x00, 0x00, 0x00, 0x00,
}; /* retail lbl_8_rodata_C98 */
static const u8 name_entry_fr_signs_label[9] = "Symboles"; /* retail lbl_8_rodata_C8C */
static const u8 name_entry_fr_digits[28] = {
    0x82, 0x4F, 0x82, 0x50, 0x82, 0x51, 0x82, 0x52,
    0x82, 0x53, 0x82, 0x54, 0x82, 0x55, 0x82, 0x56,
    0x82, 0x57, 0x82, 0x58, 0x81, 0xE7, 0x81, 0xE8,
    0x00, 0x00, 0x00, 0x00,
}; /* retail lbl_8_rodata_CE8 */
static const u8 name_entry_fr_digits_label[9] = "Chiffres"; /* retail lbl_8_rodata_CDC */
static NameEntryOption name_entry_options_fr[4] = {
    {0, 44, {name_entry_fr_upper, 0, 0, name_entry_fr_upper_label}},
    {0, 44, {name_entry_fr_lower, 0, 0, name_entry_fr_lower_label}},
    {0, 32, {name_entry_fr_signs, 0, 0, name_entry_fr_signs_label}},
    {0, 12, {name_entry_fr_digits, 0, 0, name_entry_fr_digits_label}},
};
static const u8 name_entry_es_upper[72] = {
    0x82, 0x60, 0x82, 0x61, 0x82, 0x62, 0x82, 0x63,
    0x82, 0x64, 0x82, 0x65, 0x82, 0x66, 0x82, 0x67,
    0x82, 0x68, 0x82, 0x69, 0x82, 0x6A, 0x82, 0x6B,
    0x82, 0x6C, 0x82, 0x6D, 0x82, 0x6E, 0x82, 0x6F,
    0x82, 0x70, 0x82, 0x71, 0x82, 0x72, 0x82, 0x73,
    0x82, 0x74, 0x82, 0x75, 0x82, 0x76, 0x82, 0x77,
    0x82, 0x78, 0x82, 0x79, 0x86, 0xC1, 0x86, 0xC9,
    0x86, 0xCD, 0x86, 0xD1, 0x86, 0xD3, 0x86, 0xDA,
    0x86, 0xDC, 0x81, 0xE7, 0x81, 0xE8, 0x00, 0x00,
}; /* retail lbl_8_rodata_D10 */
static const u8 name_entry_es_upper_label[12] = "May\xFAsculas"; /* retail lbl_8_rodata_D04 */
static const u8 name_entry_es_lower[72] = {
    0x82, 0x81, 0x82, 0x82, 0x82, 0x83, 0x82, 0x84,
    0x82, 0x85, 0x82, 0x86, 0x82, 0x87, 0x82, 0x88,
    0x82, 0x89, 0x82, 0x8A, 0x82, 0x8B, 0x82, 0x8C,
    0x82, 0x8D, 0x82, 0x8E, 0x82, 0x8F, 0x82, 0x90,
    0x82, 0x91, 0x82, 0x92, 0x82, 0x93, 0x82, 0x94,
    0x82, 0x95, 0x82, 0x96, 0x82, 0x97, 0x82, 0x98,
    0x82, 0x99, 0x82, 0x9A, 0x86, 0xE1, 0x86, 0xE9,
    0x86, 0xED, 0x86, 0xF1, 0x86, 0xF3, 0x86, 0xFA,
    0x86, 0xFC, 0x81, 0xE7, 0x81, 0xE8, 0x00, 0x00,
}; /* retail lbl_8_rodata_D64 */
static const u8 name_entry_es_lower_label[12] = "Min\xFAsculas"; /* retail lbl_8_rodata_D58 */
static const u8 name_entry_es_signs[72] = {
    0x81, 0x43, 0x81, 0x44, 0x81, 0x48, 0x81, 0x49,
    0x81, 0x7B, 0x81, 0x7C, 0x81, 0x5E, 0x81, 0x5F,
    0x81, 0x81, 0x81, 0x83, 0x81, 0x84, 0x81, 0x46,
    0x81, 0x47, 0x81, 0x4C, 0x81, 0x4D, 0x81, 0x4F,
    0x81, 0x51, 0x81, 0x62, 0x81, 0x69, 0x81, 0x6A,
    0x81, 0x6D, 0x81, 0x6E, 0x81, 0x6F, 0x81, 0x70,
    0x81, 0x90, 0x81, 0x93, 0x81, 0x94, 0x81, 0x95,
    0x81, 0x96, 0x81, 0x97, 0x86, 0xBF, 0x86, 0xA1,
    0x81, 0xE7, 0x81, 0xE8, 0x00, 0x00, 0x00, 0x00,
}; /* retail lbl_8_rodata_DB8 */
static const u8 name_entry_es_signs_label[12] = "S\xEDmbolos"; /* retail lbl_8_rodata_DAC */
static const u8 name_entry_es_digits[28] = {
    0x82, 0x4F, 0x82, 0x50, 0x82, 0x51, 0x82, 0x52,
    0x82, 0x53, 0x82, 0x54, 0x82, 0x55, 0x82, 0x56,
    0x82, 0x57, 0x82, 0x58, 0x81, 0xE7, 0x81, 0xE8,
    0x00, 0x00, 0x00, 0x00,
}; /* retail lbl_8_rodata_E08 */
static const u8 name_entry_es_digits_label[8] = "N\xFAmeros"; /* retail lbl_8_rodata_E00 */
static NameEntryOption name_entry_options_es[4] = {
    {0, 35, {name_entry_es_upper, 0, 0, name_entry_es_upper_label}},
    {0, 35, {name_entry_es_lower, 0, 0, name_entry_es_lower_label}},
    {0, 34, {name_entry_es_signs, 0, 0, name_entry_es_signs_label}},
    {0, 12, {name_entry_es_digits, 0, 0, name_entry_es_digits_label}},
};
static const u8 name_entry_it_upper[72] = {
    0x82, 0x60, 0x82, 0x61, 0x82, 0x62, 0x82, 0x63,
    0x82, 0x64, 0x82, 0x65, 0x82, 0x66, 0x82, 0x67,
    0x82, 0x68, 0x82, 0x69, 0x82, 0x6A, 0x82, 0x6B,
    0x82, 0x6C, 0x82, 0x6D, 0x82, 0x6E, 0x82, 0x6F,
    0x82, 0x70, 0x82, 0x71, 0x82, 0x72, 0x82, 0x73,
    0x82, 0x74, 0x82, 0x75, 0x82, 0x76, 0x82, 0x77,
    0x82, 0x78, 0x82, 0x79, 0x86, 0xC0, 0x86, 0xC8,
    0x86, 0xC9, 0x86, 0xCC, 0x86, 0xD2, 0x86, 0xD9,
    0x81, 0xE7, 0x81, 0xE8, 0x00, 0x00, 0x00, 0x00,
}; /* retail lbl_8_rodata_E30 */
static const u8 name_entry_it_upper_label[10] = "Maiuscole"; /* retail lbl_8_rodata_E24 */
static const u8 name_entry_it_lower[72] = {
    0x82, 0x81, 0x82, 0x82, 0x82, 0x83, 0x82, 0x84,
    0x82, 0x85, 0x82, 0x86, 0x82, 0x87, 0x82, 0x88,
    0x82, 0x89, 0x82, 0x8A, 0x82, 0x8B, 0x82, 0x8C,
    0x82, 0x8D, 0x82, 0x8E, 0x82, 0x8F, 0x82, 0x90,
    0x82, 0x91, 0x82, 0x92, 0x82, 0x93, 0x82, 0x94,
    0x82, 0x95, 0x82, 0x96, 0x82, 0x97, 0x82, 0x98,
    0x82, 0x99, 0x82, 0x9A, 0x86, 0xE0, 0x86, 0xE8,
    0x86, 0xE9, 0x86, 0xEC, 0x86, 0xF2, 0x86, 0xF9,
    0x81, 0xE7, 0x81, 0xE8, 0x00, 0x00, 0x00, 0x00,
}; /* retail lbl_8_rodata_E84 */
static const u8 name_entry_it_lower_label[10] = "Minuscole"; /* retail lbl_8_rodata_E78 */
static const u8 name_entry_it_signs[68] = {
    0x81, 0x43, 0x81, 0x44, 0x81, 0x48, 0x81, 0x49,
    0x81, 0x7B, 0x81, 0x7C, 0x81, 0x5E, 0x81, 0x5F,
    0x81, 0x81, 0x81, 0x83, 0x81, 0x84, 0x81, 0x46,
    0x81, 0x47, 0x81, 0x4C, 0x81, 0x4D, 0x81, 0x4F,
    0x81, 0x51, 0x81, 0x62, 0x81, 0x69, 0x81, 0x6A,
    0x81, 0x6D, 0x81, 0x6E, 0x81, 0x6F, 0x81, 0x70,
    0x81, 0x90, 0x81, 0x93, 0x81, 0x94, 0x81, 0x95,
    0x81, 0x96, 0x81, 0x97, 0x81, 0xE7, 0x81, 0xE8,
    0x00, 0x00, 0x00, 0x00,
}; /* retail lbl_8_rodata_ED4 */
static const u8 name_entry_it_signs_label[8] = "Simboli"; /* retail lbl_8_rodata_ECC */
static const u8 name_entry_it_digits[28] = {
    0x82, 0x4F, 0x82, 0x50, 0x82, 0x51, 0x82, 0x52,
    0x82, 0x53, 0x82, 0x54, 0x82, 0x55, 0x82, 0x56,
    0x82, 0x57, 0x82, 0x58, 0x81, 0xE7, 0x81, 0xE8,
    0x00, 0x00, 0x00, 0x00,
}; /* retail lbl_8_rodata_F20 */
static const u8 name_entry_it_digits_label[7] = "Numeri"; /* retail lbl_8_rodata_F18 */
static NameEntryOption name_entry_options_it[4] = {
    {0, 34, {name_entry_it_upper, 0, 0, name_entry_it_upper_label}},
    {0, 34, {name_entry_it_lower, 0, 0, name_entry_it_lower_label}},
    {0, 32, {name_entry_it_signs, 0, 0, name_entry_it_signs_label}},
    {0, 12, {name_entry_it_digits, 0, 0, name_entry_it_digits_label}},
};
/* retail: lbl_8_data_13A28 + 0x50 (six table words) and + 0x68 (six counts, all 4) */
static NameEntryOption *const name_entry_pal_tables[6] = {
    fn_8_F9E4__lbl_8_data_A1E8__fzgx_offset_50,
    name_entry_options_de,
    name_entry_options_fr,
    name_entry_options_es,
    name_entry_options_it,
    fn_8_F9E4__fzgx_obj_lbl_8_data_A1E8,
};
static const u32 name_entry_pal_counts[6] = {4, 4, 4, 4, 4, 4};
/* The three task names live in PAL's own .data (retail A1E8 + 0x304 / 0x314 / 0x32C), which has no C source: the host uses these. */
static char name_entry_pal_task_main[16] = "name_entry_main";
static char name_entry_pal_task_disp[24] = "name_entry_disp_main";
static char name_entry_pal_task_line[16] = "name_entry_line";
#undef fn_8_F9E4__lbl_8_data_A2E0__fzgx_offset_38
#undef fn_8_F9E4__lbl_8_data_A2E0__fzgx_offset_48
#undef fn_8_F9E4__lbl_8_data_A2E0__fzgx_offset_60
#define fn_8_F9E4__lbl_8_data_A2E0__fzgx_offset_38 name_entry_pal_task_main
#define fn_8_F9E4__lbl_8_data_A2E0__fzgx_offset_48 name_entry_pal_task_disp
#define fn_8_F9E4__lbl_8_data_A2E0__fzgx_offset_60 name_entry_pal_task_line
#endif
/* ---- end A3 lot ---- */

static inline void clear_name_entry_flag(void) {
    u16 *flag;
    u32 index = 0;
    flag = (u16 *)fn_8_F9E4__fzgx_obj_lbl_8_bss_550->unk_3c;
    while (index < fn_8_F9E4__fzgx_obj_lbl_8_bss_550->unk_3b) {
        *flag = 0;
        index++;
    }
}
#pragma opt_common_subs off
#pragma opt_loop_invariants off

void fn_8_F9E4(uptr arg0, uptr arg1, u8 arg2) {
    Node *n;
    u32 i;

    fn_8_F9E4__fzgx_obj_lbl_8_bss_550 = (Obj *)fn_1_45D0(lbl_801A6410, sizeof(Obj), (const char *)fn_8_F9E4__fzgx_obj_lbl_8_data_A288, NAME_ENTRY_ALLOC_LINE_OBJ);
    fn_800793D4((u8 *)fn_8_F9E4__fzgx_obj_lbl_8_bss_550, 0, sizeof(Obj));
    fn_8_F9E4__fzgx_obj_lbl_8_bss_550->unk_4 = arg0;
    fn_8_F9E4__fzgx_obj_lbl_8_bss_550->unk_8 = arg1;
    fn_1_435C(arg0);
    fn_8_F9E4__fzgx_obj_lbl_8_bss_550->unk_18 = fn_1_3F8C((char *)fn_8_F9E4__lbl_8_data_A2E0__fzgx_offset_38, (void *)fn_8_E440, 0, 0xa);
    fn_1_47F74(0x8f);
    if (lbl_1_bss_960 != 1) {
        fn_1_47F74(0x9a);
        fn_1_47F74(0x9e);
        fn_1_411A4(1);
    }
    fn_1_435C(arg1);
    fn_8_F9E4__fzgx_obj_lbl_8_bss_550->unk_1c = fn_1_3F8C((char *)fn_8_F9E4__lbl_8_data_A2E0__fzgx_offset_48, (void *)fn_8_EFA4, 0, 0xa);
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
    fn_8_F9E4__fzgx_obj_lbl_8_bss_550->unk_3c = (uptr)name_entry_pal_tables[lbl_801A66B4];
    fn_8_F9E4__fzgx_obj_lbl_8_bss_550->unk_3b = (u8)name_entry_pal_counts[lbl_801A66B4];
#else
    if (lbl_801A66B4 == 5) {
        fn_8_F9E4__fzgx_obj_lbl_8_bss_550->unk_3c = (uptr)fn_8_F9E4__fzgx_obj_lbl_8_data_A1E8;
        fn_8_F9E4__fzgx_obj_lbl_8_bss_550->unk_3b = 4;
    } else {
        fn_8_F9E4__fzgx_obj_lbl_8_bss_550->unk_3c = (uptr)fn_8_F9E4__lbl_8_data_A1E8__fzgx_offset_50;
        fn_8_F9E4__fzgx_obj_lbl_8_bss_550->unk_3b = 4;
    }
#endif
    for (i = 0; i < fn_8_F9E4__fzgx_obj_lbl_8_bss_550->unk_3b; i++) {
        n = (Node *)fn_1_45D0(lbl_801A6410, 0xc, (const char *)fn_8_F9E4__fzgx_obj_lbl_8_data_A288, NAME_ENTRY_ALLOC_LINE_NODE);
        fn_800793D4((u8 *)n, 0, 0xc);
        n->unk_0 = i;
        switch ((u8)i) {
        case 0:
            n->unk_4 = 0xb2;
            n->unk_8 = fn_8_F9E4__lbl_8_rodata_B00__fzgx_offset_8[0];
            break;
        case 1:
            n->unk_4 = 0x114;
            n->unk_8 = fn_8_F9E4__lbl_8_rodata_B00__fzgx_offset_C[0];
            break;
        case 2:
            n->unk_4 = 0x139;
            n->unk_8 = fn_8_F9E4__lbl_8_rodata_B00__fzgx_offset_10[0];
            break;
        case 3:
            n->unk_4 = 0x54;
            n->unk_8 = fn_8_F9E4__lbl_8_rodata_B00__fzgx_offset_C[0];
            break;
        }
        fn_1_3F8C((char *)fn_8_F9E4__lbl_8_data_A2E0__fzgx_offset_60, (void *)fn_8_DD64, n, 0xb);
    }
    fn_8_F9E4__fzgx_obj_lbl_8_bss_550->unk_c = arg2;
    clear_name_entry_flag();
    fn_8_F9E4__fzgx_obj_lbl_8_bss_550->unk_12 = 0x62;
    fn_1_A2D84(0xa9100000);
    fn_8_F9E4__fzgx_obj_lbl_8_bss_554 = 0;
    fn_8_F9E4__fzgx_obj_lbl_8_bss_555 = 0;
}

#pragma opt_loop_invariants reset
#pragma opt_common_subs reset

#pragma opt_common_subs reset
#pragma opt_loop_invariants reset
#undef NAME_ENTRY_ALLOC_LINE_OBJ
#undef NAME_ENTRY_ALLOC_LINE_NODE
/* fzgx:end fn_8_F9E4 */

/* fzgx:begin fn_8_FC5C */
#include "rel/title/operation.h"

extern void fn_1_A2D84(u32);
struct fn_8_FC5C_lbl_801A6410 {
    u32 unk_0;
};
typedef struct {
    u8 unk_0;
    u8 unk_1;
    u8 unk_2;
    u8 unk_3;
    u16 unk_4;
    u16 unk_6;
    u16 unk_8;
    u16 unk_A;
    u8 unk_C;
    u8 pad_D[0x3];
    u32 unk_10;
} Entry_4_D420;
typedef struct { u32 v; } Word;

#pragma opt_loop_invariants off
#pragma opt_lifetimes off
s32 fn_8_FC5C(void) {
    s32 bit;
    u8 *src;
    s32 i;
    struct { u8 value; } k;
    struct { s32 value; } n;
    s32 res;
    u8 *src2;
    u8 *data;
    Entry_4_D420 *t;
    Word c;
    Word c2;

    res = 0;
    data = lbl_8_data_A1E8;
    if ((lbl_8_bss_550->unk_0 >> 30) & 1) {
        c = *(Word *)&lbl_8_rodata_C28;
        fn_1_435C(lbl_8_bss_550->unk_8);
        n.value = 0;
        i = 0;
        while (src = (u8 *)lbl_8_bss_550 + NAME_ENTRY_NAME + i, src[0] != 0) {
            t = (Entry_4_D420 *)fn_1_45D0((*(struct fn_8_FC5C_lbl_801A6410 *)&lbl_801A6410).unk_0, 0x12, (const char *)NAME_ENTRY_TEXT(data, 0xA0), 0xD4);
            t->unk_8 = (u8)n.value * 0x38 + 0x7E;
            t->unk_A = 0x17A;
            t->unk_0 = 2;
            t->unk_1 = 0;
            t->unk_4 = t->unk_8;
            t->unk_6 = t->unk_A;
            t->unk_2 = src[0];
            t->unk_3 = src[1];
            *(u32 *)((u8 *)t + 0xD) = c.v;
            t->unk_C = n.value;
            fn_1_3F8C((char *)NAME_ENTRY_TEXT(data, 0xC8), (void *)fn_8_D630, t, 0xB);
            i += 2;
            n.value += 1;
        }
        c2.v = lbl_8_bss_550->unk_0;
        /* Retail reloads the target pointer after reading its flags. */
        (*(Obj_8_bss_550_Target * *)&lbl_8_bss_550)->unk_0 = c2.v & ~0x40000000;
    }
    if (lbl_8_bss_550->unk_0 >> 31) {
        return 1;
    }
    if (((lbl_8_bss_550->unk_0 >> 29) & 1) || ((lbl_8_bss_550->unk_0 >> 28) & 1)) {
        fn_1_A2D84(0xA9010100);
        lbl_8_bss_550->unk_0 &= ~0x20000000;
        lbl_8_bss_550->unk_0 &= ~0x10000000;
        lbl_8_bss_550->unk_0 |= 0x80000000;
        if (fn_1_14CEB8((u8 *)lbl_8_bss_550 + NAME_ENTRY_NAME) != 0) {
            bit = 0;
            lbl_8_bss_550->unk_0 |= 0x40000000;
            while (((u8 *)lbl_8_bss_550)[NAME_ENTRY_NAME + bit * 2] != 0) {
                lbl_8_bss_550->unk_20 |= 0x80000000 >> bit;
                bit++;
            }
        }
        if (((u8 *)lbl_8_bss_550)[NAME_ENTRY_NAME] == 0) {
            if (lbl_801A66B4 == 5) {
                strcpy((char *)lbl_8_bss_550 + NAME_ENTRY_NAME, (const char *)NAME_ENTRY_TEXT(data, 0x114));
            } else {
                strcpy((char *)lbl_8_bss_550 + NAME_ENTRY_NAME, (const char *)NAME_ENTRY_TEXT(data, 0x120));
            }
            c2 = *(Word *)&lbl_8_rodata_C24;
            fn_1_435C(lbl_8_bss_550->unk_8);
            n.value = 0;
            while (src2 = (u8 *)lbl_8_bss_550 + NAME_ENTRY_NAME + n.value * 2, src2[0] != 0) {
                k.value = n.value;
                t = (Entry_4_D420 *)fn_1_45D0((*(struct fn_8_FC5C_lbl_801A6410 *)&lbl_801A6410).unk_0, 0x12, (const char *)NAME_ENTRY_TEXT(data, 0xA0), 0xD4);
                t->unk_8 = k.value * 0x38 + 0x7E;
                t->unk_A = 0x17A;
                t->unk_0 = 2;
                t->unk_1 = 0;
                t->unk_4 = t->unk_8;
                t->unk_6 = t->unk_A;
                t->unk_2 = src2[0];
                t->unk_3 = src2[1];
                *(u32 *)((u8 *)t + 0xD) = c2.v;
                t->unk_C = k.value;
                fn_1_3F8C((char *)NAME_ENTRY_TEXT(data, 0xC8), (void *)fn_8_D630, t, 0xB);
                n.value += 1;
            }
            lbl_8_bss_550->unk_E = n.value;
        }
        res = 1;
    }
    return res;
}
#pragma opt_lifetimes reset

#pragma opt_loop_invariants reset
/* fzgx:end fn_8_FC5C */
