#include "types.h"
#include "font.h"
#include "rel/main_rel/game_mode.h"
#include "layout_check.h"
typedef unsigned long size_t; /* The work object of the name entry screen (one per screen, allocated in fn_10_25610). */
typedef struct {
    u32 unk_0;
    uptr unk_4;
    uptr unk_8;
    u8 unk_C;
    u8 unk_D;
    u8 unk_E;
    u8 unk_F;
    u8 unk_10;
    u8 unk_11;
    u16 unk_12;
    u8 unk_14;
    u8 unk_15;
    u8 unk_16;
    u8 unk_17;
    u32 unk_18;
    u32 unk_1C;
    u32 unk_20;
    u8 pad_24[0x4];
    u8 name[0xE];
    u8 unk_36;
    u8 unk_37;
    u8 pad_38[0x2];
    u8 unk_3A;
    u8 unk_3B;
    uptr unk_3C;
} Obj_4_bss_5680_Target;
typedef Obj_4_bss_5680_Target Obj_10_bss_55CD8_Target;
#define NAME_ENTRY_NAME LAYOUT_OFFSETOF(Obj_4_bss_5680_Target, name)
/* One character page: cursor, character count, the three letter cases and the page title. */
typedef struct NameEntryAlphabet {
    u16 selected_character;
    u16 count;
    const char *capital;
    const char *small;
    const char *signs;
    const char *label;
} NameEntryAlphabet;
typedef struct NameEntryRGBA {
    u8 r, g, b, a;
} NameEntryRGBA;
#ifdef __MWERKS__
extern s16 lbl_1_bss_960;
#endif
extern u8 lbl_1_bss_9F8[];
extern u8 lbl_1_bss_A48[];
extern s32 lbl_801A66B4;
extern u32 lbl_801A66A0;
extern u32 lbl_801A6410;
extern void *lbl_1_data_418D4[];
extern const FontDrawPacket lbl_1_rodata_26F8;
extern s32 strncmp(const char *, const char *, size_t);
extern char *strncpy(char *, const char *, size_t);
extern char *strcat(char *, const char *);
extern size_t strlen(const char *);
extern int sprintf(char *, const char *, ...);
extern void *memset(void *, int, u32);
extern int __abs(int);
extern void *fn_1_45D0(u32, u32, const char *, u32);
extern s32 fn_1_3F8C(char *, void *, void *, u32);
extern void fn_1_435C(uptr);
extern void fn_1_A2D84(u32);
extern void fn_1_46B4(int heap, void *ptr, const char *file, int line);
extern uptr fn_1_4060(void);
extern void fn_1_49410(void);
extern void fn_1_494DC(s16);
extern void fn_1_495C8(u8);
extern void fn_1_49514(NameEntryRGBA);
extern void fn_1_496FC(f32, f32);
extern void fn_1_4955C(f32, f32);
extern char *strcpy(char *, const char *);
extern void fn_800793D4(void *dst, u32 value, u32 size);
void fn_10_2325C();
/* Character pages of the name entry screen: the page title, then the letters of each case
   (Shift JIS, two bytes per letter). The Japanese pages come first, then the English pages. */
static const char lbl_10_rodata_1548[] = "\x89p\x90\x94";
static const char lbl_10_rodata_1550[] = "\x82`\x82\x61\x82\x62\x82\x63\x82\x64\x82\x65\x82\x66\x82g\x82h\x82i\x82j\x82k\x82l\x82m\x82n\x82o\x82p\x82q\x82r\x82s\x82t\x82u\x82v\x82w\x82x\x82y\x82\x81\x82\x82\x82\x83\x82\x84\x82\x85\x82\x86\x82\x87\x82\x88\x82\x89\x82\x8a\x82\x8b\x82\x8c\x82\x8d\x82\x8e\x82\x8f\x82\x90\x82\x91\x82\x92\x82\x93\x82\x94\x82\x95\x82\x96\x82\x97\x82\x98\x82\x99\x82\x9a\x82O\x82P\x82Q\x82R\x82S\x82T\x82U\x82V\x82W\x82X\x81\xe7\x81\xe8";
static const char lbl_10_rodata_15D4[] = "\x82\x81\x82\x82\x82\x83\x82\x84\x82\x85\x82\x86\x82\x87\x82\x88\x82\x89\x82\x8a\x82\x8b\x82\x8c\x82\x8d\x82\x8e\x82\x8f\x82\x90\x82\x91\x82\x92\x82\x93\x82\x94\x82\x95\x82\x96\x82\x97\x82\x98\x82\x99\x82\x9a\x82`\x82\x61\x82\x62\x82\x63\x82\x64\x82\x65\x82\x66\x82g\x82h\x82i\x82j\x82k\x82l\x82m\x82n\x82o\x82p\x82q\x82r\x82s\x82t\x82u\x82v\x82w\x82x\x82y\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@";
static const char lbl_10_rodata_1658[] = "\x8bL\x8d\x86";
static const char lbl_10_rodata_1660[] = "\x81\x41\x81\x42\x81L\x81M\x81\x45\x81\x43\x81\x44\x81\x46\x81G\x81H\x81I\x81{\x81|\x81^\x81\x81\x81\x83\x81\x84\x81O\x81Q\x81`\x81\x62\x81u\x81v\x81i\x81j\x81o\x81p\x81m\x81n\x81\x8f\x81\x90\x81\x93\x81\x94\x81\x95\x81\x96\x81\x97\x81\xe7\x81\xe8";
static const char lbl_10_rodata_16B0[] = "\x82\xd0\x82\xe7\x82\xaa\x82\xc8";
static const char lbl_10_rodata_16BC[] = "\x82\xa0\x82\xa2\x82\xa4\x82\xa6\x82\xa8\x82\xa9\x82\xab\x82\xad\x82\xaf\x82\xb1\x82\xb3\x82\xb5\x82\xb7\x82\xb9\x82\xbb\x82\xbd\x82\xbf\x82\xc2\x82\xc4\x82\xc6\x82\xc8\x82\xc9\x82\xca\x82\xcb\x82\xcc\x82\xcd\x82\xd0\x82\xd3\x82\xd6\x82\xd9\x82\xdc\x82\xdd\x82\xde\x82\xdf\x82\xe0\x82\xe2\x82\xe4\x82\xe6\x82\xe7\x82\xe8\x82\xe9\x82\xea\x82\xeb\x82\xed\x82\xee\x82\xef\x82\xf0\x82\xf1\x82\xaa\x82\xac\x82\xae\x82\xb0\x82\xb2\x82\xb4\x82\xb6\x82\xb8\x82\xba\x82\xbc\x82\xbe\x82\xc0\x82\xc3\x82\xc5\x82\xc7\x82\xce\x82\xd1\x82\xd4\x82\xd7\x82\xda\x82\xcf\x82\xd2\x82\xd5\x82\xd8\x82\xdb\x82\x9f\x82\xa1\x82\xa3\x82\xa5\x82\xa7\x82\xc1\x82\xe1\x82\xe3\x82\xe5\x82\xec\x81\xe7\x81\xe8";
static const char lbl_10_rodata_1768[] = "\x82\x9f\x82\xa1\x82\xa3\x82\xa5\x82\xa7\x82\xaa\x82\xac\x82\xae\x82\xb0\x82\xb2\x82\xb4\x82\xb6\x82\xb8\x82\xba\x82\xbc\x82\xbe\x82\xc0\x82\xc1\x82\xc5\x82\xc7\x81@\x81@\x81@\x81@\x81@\x82\xce\x82\xd1\x82\xd4\x82\xd7\x82\xda\x81@\x81@\x81@\x81@\x81@\x82\xe1\x82\xe3\x82\xe5\x81@\x81@\x81@\x81@\x81@\x82\xec\x81@\x81@\x81@\x81@\x82\xa9\x82\xab\x82\xad\x82\xaf\x82\xb1\x82\xb3\x82\xb5\x82\xb7\x82\xb9\x82\xbb\x82\xbd\x82\xbf\x82\xc2\x82\xc4\x82\xc6\x82\xcf\x82\xd2\x82\xd5\x82\xd8\x82\xdb\x82\xcd\x82\xd0\x82\xd3\x82\xd6\x82\xd9\x82\xa0\x82\xa2\x82\xa4\x82\xa6\x82\xa8\x82\xc2\x82\xe2\x82\xe4\x82\xe6\x82\xed\x81@\x81@";
static const char lbl_10_rodata_1814[] = "\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x82\xc3\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x82\xcf\x82\xd2\x82\xd5\x82\xd8\x82\xdb\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x82\xc1\x81@\x81@\x82\xcd\x82\xd0\x82\xd3\x82\xd6\x82\xd9\x82\xce\x82\xd1\x82\xd4\x82\xd7\x82\xda\x81@\x81@\x81@\x81@\x81@\x82\xc3\x81@\x81@\x81@\x81@\x81@\x81@";
static const char lbl_10_rodata_18C0[] = "\x83J\x83^\x83J\x83i";
static const char lbl_10_rodata_18CC[] = "\x83\x41\x83\x43\x83\x45\x83G\x83I\x83J\x83L\x83N\x83P\x83R\x83T\x83V\x83X\x83Z\x83\\\x83^\x83`\x83\x63\x83\x65\x83g\x83i\x83j\x83k\x83l\x83m\x83n\x83q\x83t\x82\xd6\x83z\x83}\x83~\x83\x80\x83\x81\x83\x82\x83\x84\x83\x86\x83\x88\x83\x89\x83\x8a\x83\x8b\x83\x8c\x83\x8d\x83\x8f\x83\x90\x83\x91\x83\x92\x83\x93\x83\x94\x83K\x83M\x83O\x83Q\x83S\x83U\x83W\x83Y\x83[\x83]\x83_\x83\x61\x83\x64\x83\x66\x83h\x83o\x83r\x83u\x82\xd7\x83{\x83p\x83s\x83v\x82\xd8\x83|\x83@\x83\x42\x83\x44\x83\x46\x83H\x83\x95\x83\x96\x83\x62\x83\x83\x83\x85\x83\x87\x83\x8e\x81\xe7\x81\xe8";
static const char lbl_10_rodata_1980[] = "\x83@\x83\x42\x83\x44\x83\x46\x83H\x83K\x83M\x83O\x83Q\x83S\x83U\x83W\x83Y\x83[\x83]\x83_\x83\x61\x83\x62\x83\x66\x83h\x81@\x81@\x81@\x81@\x81@\x83o\x83r\x83u\x82\xd7\x83{\x81@\x81@\x81@\x81@\x81@\x83\x83\x83\x85\x83\x87\x81@\x81@\x81@\x81@\x81@\x83\x8e\x81@\x81@\x81@\x81@\x83\x45\x83J\x83L\x83N\x83P\x83R\x83T\x83V\x83X\x83Z\x83\\\x83^\x83`\x83\x63\x83\x65\x83g\x83p\x83s\x83v\x82\xd8\x83|\x83n\x83q\x83t\x82\xd6\x83z\x83\x41\x83\x43\x83\x45\x83G\x83I\x83J\x83P\x83\x63\x83\x84\x83\x86\x83\x88\x83\x8f\x81@\x81@";
static const char lbl_10_rodata_1A34[] = "\x81@\x81@\x83\x94\x81@\x81@\x83\x95\x81@\x81@\x83\x96\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x83\x64\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x83p\x83s\x83v\x82\xd8\x83|\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x83\x44\x83\x95\x81@\x81@\x83\x96\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x83\x62\x81@\x81@\x83n\x83q\x83t\x82\xd6\x83z\x83o\x83r\x83u\x82\xd7\x83{\x81@\x81@\x83\x94\x81@\x81@\x83K\x83Q\x83\x64\x81@\x81@\x81@\x81@\x81@\x81@";
static const char lbl_10_rodata_1AE8[] = "Capital Letters";
static const char lbl_10_rodata_1AF8[] = "\x82`\x82\x61\x82\x62\x82\x63\x82\x64\x82\x65\x82\x66\x82g\x82h\x82i\x82j\x82k\x82l\x82m\x82n\x82o\x82p\x82q\x82r\x82s\x82t\x82u\x82v\x82w\x82x\x82y\x81\xe7\x81\xe8";
static const char lbl_10_rodata_1B34[] = "Small Letters";
static const char lbl_10_rodata_1B44[] = "\x82\x81\x82\x82\x82\x83\x82\x84\x82\x85\x82\x86\x82\x87\x82\x88\x82\x89\x82\x8a\x82\x8b\x82\x8c\x82\x8d\x82\x8e\x82\x8f\x82\x90\x82\x91\x82\x92\x82\x93\x82\x94\x82\x95\x82\x96\x82\x97\x82\x98\x82\x99\x82\x9a\x81\xe7\x81\xe8";
static const char lbl_10_rodata_1B80[] = "Signs";
static const char lbl_10_rodata_1B88[] = "\x81\x43\x81\x44\x81H\x81I\x81{\x81|\x81^\x81_\x81\x81\x81\x83\x81\x84\x81\x46\x81G\x81L\x81M\x81O\x81Q\x81\x62\x81i\x81j\x81m\x81n\x81o\x81p\x81\x90\x81\x93\x81\x94\x81\x95\x81\x96\x81\x97\x81\xe7\x81\xe8";
static const char lbl_10_rodata_1BCC[] = "Numbers";
static const char lbl_10_rodata_1BD4[] = "\x82O\x82P\x82Q\x82R\x82S\x82T\x82U\x82V\x82W\x82X\x81\xe7\x81\xe8"; /* Japanese pages. */
NameEntryAlphabet lbl_10_data_68E0[4] = {
    { 0, 0x40, lbl_10_rodata_1550, lbl_10_rodata_15D4, NULL, lbl_10_rodata_1548 },
    { 0, 0x26, lbl_10_rodata_1660, NULL, NULL, lbl_10_rodata_1658 },
    { 0, 0x55, lbl_10_rodata_16BC, lbl_10_rodata_1768, lbl_10_rodata_1814, lbl_10_rodata_16B0 },
    { 0, 0x58, lbl_10_rodata_18CC, lbl_10_rodata_1980, lbl_10_rodata_1A34, lbl_10_rodata_18C0 },
}; /* English pages. */
NameEntryAlphabet lbl_10_data_6930[4] = {
    { 0, 0x1C, lbl_10_rodata_1AF8, NULL, NULL, lbl_10_rodata_1AE8 },
    { 0, 0x1C, lbl_10_rodata_1B44, NULL, NULL, lbl_10_rodata_1B34 },
    { 0, 0x20, lbl_10_rodata_1B88, NULL, NULL, lbl_10_rodata_1B80 },
    { 0, 0x0C, lbl_10_rodata_1BD4, NULL, NULL, lbl_10_rodata_1BCC },
};
extern Obj_4_bss_5680_Target *lbl_10_bss_55CD8;
extern u8 lbl_10_bss_55CDC;
extern u8 lbl_10_bss_55CDD;

/* PAL (GFZP01) regional fragments of rel/sel/name_entry.c: the whole USA translation unit, compiled as USA compiles it (the data it defines fixes the section-base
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
Obj_4_bss_5680_Target *lbl_10_bss_55CD8 = 0;
u8 lbl_10_bss_55CDC;
u8 lbl_10_bss_55CDD;
__declspec(section ".fzgxpool") static void fzgx_bss_layout_0(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&lbl_10_bss_55CDC;
    s = *(u8 *)&lbl_10_bss_55CDD;
}
#undef FZGX_SC
#if !FZGX_IN(0)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
extern void fn_1_495A0(f32);
#pragma pack(1)
struct NameEntryLetter {
u8 unk_0;
u8 unk_1;
char name[2];
u16 unk_4;
u16 unk_6;
u16 unk_8;
u16 unk_A;
u8 unk_C;
NameEntryRGBA color;
};
#pragma pack()
__declspec(section ".fzgxpool")
static inline s32 fn_4_ADF4_sign(s32 x) { return x < 0 ? -1 : x > 0; }
FZGX_SC
void fn_10_2325C(struct NameEntryLetter *arg0)
{
struct NameEntryLetter *p;
u8 name[4];
NameEntryRGBA ph;
FontDrawPacket loc_20;
f32 f;
f32 scale;
u32 t;
u32 n2;
s32 e;
p = arg0;
if (lbl_10_bss_55CDC != 0) {
fn_1_46B4(lbl_801A6410, (void *)p, "name_entry.c", 0xFB);
fn_1_4060();
return;
}
n2 = (p->unk_C + 1) & 0x1F;
t = lbl_10_bss_55CD8->unk_20;
if (__rlwnm(t, n2, 31, 31) != 0) {
if (p->unk_0 != 1 || p->unk_1 != 0x18) {
p->unk_0 = 4;
p->unk_1 = 0x10;
lbl_10_bss_55CD8->unk_20 &= ~(0x80000000U >> p->unk_C);
if (strncmp(p->name, "\x81@", 2) == 0) {
strncpy(p->name, "\x81\xe7", 2);
name[0] = p->name[0];
name[1] = p->name[1];
}
}
}
name[0] = p->name[0];
name[1] = p->name[1];
name[2] = 0;
fn_1_49410();
fn_1_494DC(0x2A);
fn_1_495C8(9);
switch (p->unk_0) {
case 1:
{
u16 c4 = p->unk_4;
s32 t4 = p->unk_8 - c4;
f64 dd = 0.21 * t4;
if ((s32)dd != 0) {
p->unk_4 = (c4 + dd);
} else {
e = fn_4_ADF4_sign(t4);
/* Retail rereads the position after selecting the one-step adjustment. */
p->unk_4 = *(u16 *)&p->unk_4 + e;
}
{
u16 c6 = p->unk_6;
s32 t6 = p->unk_A - c6;
dd = 0.21 * t6;
if ((s32)dd != 0) {
p->unk_6 = (c6 + dd);
} else {
e = fn_4_ADF4_sign(t6);
/* Retail rereads the position after selecting the one-step adjustment. */
p->unk_6 = *(u16 *)&p->unk_6 + e;
}
}
}
fn_1_49514(p->color);
fn_1_496FC(p->unk_4, p->unk_6);
{
f64 scale_d = 1.6666666666666667 * (0.5 + (0x18 - p->unk_1) / 48.0f);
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
ph = p->color;
{
f32 quarter = 0.25f;
f = p->unk_1 * quarter;
{
ph.r += (255 - ph.r) * f;
ph.g += (255 - ph.g) * f;
ph.b += (255 - ph.b) * f;
}
}
fn_1_49514(ph);
fn_1_496FC(p->unk_4, p->unk_6);
{
f64 scale_d = 1.6666666666666667 * (1.0 + 0.5 * f);
fn_1_4955C(scale_d, scale_d);
}
loc_20 = *(FontDrawPacket *)(&lbl_1_rodata_26F8);
loc_20.image = 0x8F09;
loc_20.x = p->unk_4;
loc_20.y = p->unk_6;
loc_20.z = 0.13f;
loc_20.scale_x = loc_20.scale_y = (1.5 + 2.0 * f);
loc_20.flags = 0xA;
fn_1_4F734((FontDrawPacket *)&loc_20);
if (p->unk_1 == 1) {
p->unk_0 = 3;
if (strncmp(p->name, "\x81\xe7", 2) == 0) {
strncpy(p->name, "\x81@", 2);
name[0] = p->name[0];
name[1] = p->name[1];
}
}
break;
case 3:
fn_1_49514(p->color);
fn_1_496FC(p->unk_4, p->unk_6);
fn_1_4955C(1.6666666f, 1.6666666f);
break;
case 4:
if (p->unk_1 == 0) {
fn_1_46B4(lbl_801A6410, (void *)p, "name_entry.c", 0x169);
fn_1_4060();
return;
}
fn_1_49514(p->color);
fn_1_496FC(p->unk_4, p->unk_6);
{
f64 scale_d = 1.6666666666666667 * (1.0 + 0.5 * (f32)(0x10 - p->unk_1));
fn_1_4955C(scale_d, scale_d);
}
{
f32 alpha = p->unk_1;
alpha *= 0.0625f;
fn_1_495A0(alpha);
}
break;
}
fn_1_4A0D8((const char *)name);
p->unk_1--;
}
#undef FZGX_SC
#if !FZGX_IN(1)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
typedef signed char fn_10_23990_s8;
typedef sptr fn_10_23990_s32;
typedef unsigned char fn_10_23990_u8;
typedef unsigned short fn_10_23990_u16;
typedef uptr fn_10_23990_u32;
typedef float fn_10_23990_f32;
typedef double fn_10_23990_f64;
typedef unsigned long fn_10_23990_size_t; /* lbl_4_data_2F78: .data size 0xA0, referenced by 5 functions, shape {} */
struct fn_8_DD64_lbl_801A63D0 {
fn_10_23990_u32 unk_0;
};
extern char * strncat(char *, const char *, fn_10_23990_size_t);
extern struct fn_8_DD64_lbl_801A63D0 lbl_801A63D0;
typedef NameEntryRGBA Sig_fn_800081C8_Color;
extern u32 fn_800081C8(Sig_fn_800081C8_Color, Sig_fn_800081C8_Color, f32);
#define NE_COLOR_WORD(c) (c)
extern fn_10_23990_u8 * strstr(fn_10_23990_u8 *, const fn_10_23990_u8 *);
extern void fn_1_4954C(fn_10_23990_f32);
extern void fn_1_4966C(fn_10_23990_f32, fn_10_23990_f32);
f32 name_entry_glyph_size(s32 index); /* Carried from main: this function matches only with the optimizer settings below. */
void fn_10_23990(fn_10_23990_u32 arg0);
__declspec(section ".fzgxpool") static void fzgx_fill_B_fn_10_23990_0(void) {
    volatile f32 s; volatile f64 d; const char *volatile p;  /* fzgx-allow: S2 filler sinks */
    p = "%s\201@\201@\201@%s";
    p = "\201\350";
    p = "name_entry_fixed_letter";
    s = 32.0f;
    s = 24.0f;
    s = 18.0f;
}
static const u32 fzgx_fillt_B_fn_10_23990_1[1] = {0xFFFFFF00};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_10_23990_1(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_10_23990_1; }  /* fzgx-allow: S2 filler keep */
__declspec(section ".fzgxpool") static void fzgx_fill_B_fn_10_23990_2(void) {
    volatile f32 s; volatile f64 d; const char *volatile p;  /* fzgx-allow: S2 filler sinks */
    s = 2.3509528e-38f;
}
static const u32 fzgx_fillt_B_fn_10_23990_3[1] = {0x00FFFF00};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_10_23990_3(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_10_23990_3; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_10_23990_4[1] = {0x00FFFF00};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_10_23990_4(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_10_23990_4; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_10_23990_5[1] = {0x000000FF};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_10_23990_5(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_10_23990_5; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_10_23990_6[1] = {0xFFFFFFFF};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_10_23990_6(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_10_23990_6; }  /* fzgx-allow: S2 filler keep */
__declspec(section ".fzgxpool") static void fzgx_fill_B_fn_10_23990_7(void) {
    volatile f32 s; volatile f64 d; const char *volatile p;  /* fzgx-allow: S2 filler sinks */
    s = 12.0f;
    s = 0.0f;
    d = 0.2;
    d = 12.0;
    s = 10.1f;
    d = 24.0;
    s = 1.0f;
    s = 10.0f;
}
static const u32 fzgx_fillt_B_fn_10_23990_8[1] = {0x00FFFF00};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_10_23990_8(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_10_23990_8; }  /* fzgx-allow: S2 filler keep */
__declspec(section ".fzgxpool") static void fzgx_fill_B_fn_10_23990_9(void) {
    volatile f32 s; volatile f64 d; const char *volatile p;  /* fzgx-allow: S2 filler sinks */
    d = 0.3;
}
#undef FZGX_SC
#if !FZGX_IN(2)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
typedef struct { u8 r, g, b, a; } MenuColor; /* Carried from main: this function matches only with the optimizer settings below. */
void fn_10_2406C(void);
#undef FZGX_SC
#if !FZGX_IN(3)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
typedef struct {
    u32 flags;  /* 11 loads, 6 stores */
    uptr unk_4;  /* 1 loads, 1 stores */
    uptr unk_8;  /* 4 loads, 1 stores */
    u8 unk_C;   /* 8 loads, 1 stores */
    u8 alphabet_index;   /* 5 loads, 4 stores */
    u8 name_length;   /* 10 loads, 3 stores */
    u8 letter_case;   /* 3 loads, 12 stores */
    u8 unk_10;  /* 1 loads, 0 stores */
    u8 rotation;  /* 2 loads, 1 stores */
    u16 selection_x; /* 3 loads, 3 stores */
    u8 tab_pulse;  /* 2 loads, 2 stores */
    u8 up_pulse;  /* 2 loads, 2 stores */
    u8 left_pulse;  /* 2 loads, 2 stores */
    u8 right_pulse;  /* 2 loads, 2 stores */
    u32 unk_18; /* 1 loads, 1 stores */
    u32 unk_1C; /* 1 loads, 1 stores */
    u32 unk_20; /* 3 loads, 2 stores */
    u8 pad_24[0x4];
    u8 unk_28; /* 1 loads, 0 stores */
    u8 pad_29[0xD];
    u8 name_complete; /* 2 loads, 1 stores */
    u8 unk_37; /* 0 loads, 1 stores */
    u8 pad_38[0x2];
    u8 pulse_ticks;  /* 2 loads, 2 stores */
    u8 unk_3B;  /* 5 loads, 2 stores */
    NameEntryAlphabet *alphabets; /* 4 loads, 2 stores */
} NameEntryState; /* Packet templates are copied in full, including the callback and texture fields. */
struct NameEntryPacketWords {
    u32 words[22];
    FONT_PACKET_HOST_TAIL
}; /* Colors use a packed word at the font boundary and signed byte channels internally. */
struct NameEntryColor {
    s8 channels[4];
};
extern u32 fn_1_134AD4(void);
extern void fn_1_133DBC(s32);
extern void fn_1_1380F0(void *);
extern u32 fn_1_13ABA8(u32);
extern f32 lbl_8006D188(s16);
extern void fn_1_49590(f32);
extern void fn_1_495B0(u32);
__declspec(section ".fzgxpool")
static inline f32 name_entry_pulse_scale(u8 c) {
    if (c > 9) {
        return (0.5 + (f32)(c - 10) / 6.0);
    }
    return (0.5 + (f32)(10 - c) / 20.0);
}
FZGX_SC
void fn_10_24BD0(void) {

    FontDrawPacket packet;
    u8 buf[3];
    f32 pulse_scale;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 cursor_scale;
    u32 char_index;
    u32 empty_index;
    u32 text_index;
    u32 cursor_x;
    u8 *text;
    NameEntryAlphabet *alphabet;
    fn_1_49410();
    {
        u8 c = (*(NameEntryState * *)&lbl_10_bss_55CD8)->pulse_ticks;
        alphabet = &(*(NameEntryState * *)&lbl_10_bss_55CD8)->alphabets[(*(NameEntryState * *)&lbl_10_bss_55CD8)->alphabet_index];
        if (c != 0) {
            pulse_scale = name_entry_pulse_scale(c);
            (*(NameEntryState * *)&lbl_10_bss_55CD8)->pulse_ticks--;
        } else {
            pulse_scale = 1.0f;
        }
        fn_1_134AD4();
        if (lbl_1_bss_960 != 3) {
            packet = *(FontDrawPacket *)(*(u8 (*)[])&lbl_1_rodata_26F8);
            packet.image = 0x8F0C;
            packet.x = (167.0f);
            packet.y = (38.0f);
            packet.z = (0.5f);
            packet.flags = 0xA;
            fn_1_4F734((FontDrawPacket *)&packet);
        }
        if ((((*(NameEntryState * *)&lbl_10_bss_55CD8)->flags) >> 0x1FU) == 0) {
            if (lbl_801A66B4 == 5) {
                fn_1_1380F0("\x96\xbc\x91O\x82\xf0\x93\xfc\x82\xea\x82\xc4\x82\xad\x82\xbe\x82\xb3\x82\xa2\x81\x42");
            } else {
                fn_1_1380F0("Please enter your name.  ");
            }
        } else {
            fn_1_1380F0((*(void * (*)[])&lbl_1_data_418D4)[lbl_801A66B4]);
        }
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
        fn_1_13ABA8(0x14000000U); /* PAL numbers the flag word one bit lower from bit 27 down */
#else
        fn_1_13ABA8(0x18000000U);
#endif
        packet = *(FontDrawPacket *)(*(u8 (*)[])&lbl_1_rodata_26F8);
        packet.image = 0x8F0A;
        packet.x = (0.0f);
        packet.y = (68.0f);
        packet.z = (10.1999998f);
        fn_1_4F734((FontDrawPacket *)&packet);
        packet.x = (320.0f);
        packet.flags |= 0x80000;
        fn_1_4F734((FontDrawPacket *)&packet);
        packet = *(FontDrawPacket *)(*(u8 (*)[])&lbl_1_rodata_26F8);
        packet.image = 0x8F08;
        packet.x = (140.0f);
        packet.y = (98.0f);
        packet.z = (0.189999998f);
        fn_1_4F734((FontDrawPacket *)&packet);
        packet.x = (320.0f);
        packet.flags |= 0x80000;
        fn_1_4F734((FontDrawPacket *)&packet);
        packet = *(FontDrawPacket *)(*(u8 (*)[])&lbl_1_rodata_26F8);
        packet.image = 0x8F05;
        packet.x = (320.0f);
        packet.y = (178.0f);
        packet.z = (0.180000007f);
        packet.flags = 0xA;
        fn_1_4F734((FontDrawPacket *)&packet);
        packet = *(FontDrawPacket *)(*(u8 (*)[])&lbl_1_rodata_26F8);
        packet.image = 0x8F06;
        packet.x = (320.0f);
        packet.y = (178.0f);
        packet.z = (0.170000002f);
        packet.flags = 0xA;
        fn_1_4F734((FontDrawPacket *)&packet);
        packet = *(FontDrawPacket *)(*(u8 (*)[])&lbl_1_rodata_26F8);
        packet.image = 0x8F0B;
        empty_index = 0;
        char_index = 0x62;
        packet.y = (352.0f);
        packet.z = (0.159999996f);
        do {
            packet.x = char_index;
            fn_1_4F734((FontDrawPacket *)&packet);
            empty_index += 1;
            char_index += 0x38;
        } while (empty_index < 8);
        packet = *(FontDrawPacket *)(*(u8 (*)[])&lbl_1_rodata_26F8);
        packet.image = 0x8F07;
        packet.x = (320.0f);
        packet.y = (178.0f);
        packet.z = (0.150000006f);
        packet.flags = 0xA;
        packet.rotation_z = (((*(NameEntryState * *)&lbl_10_bss_55CD8)->rotation << 8) & 0xFF00);
        if ((1.0) != pulse_scale) {
            packet.scale_y = pulse_scale;
            packet.scale_x = pulse_scale;
        }
        fn_1_4F734((FontDrawPacket *)&packet);
        packet = *(FontDrawPacket *)(*(u8 (*)[])&lbl_1_rodata_26F8);
        packet.x = (320.0f);
        packet.z = (0.140000001f);
        packet.flags = 0xA;
        packet.image = 0x8F0D;
        packet.y = (110.0f);
        {
            u32 v = (*(NameEntryState * *)&lbl_10_bss_55CD8)->tab_pulse;
            struct NameEntryColor tab_color = {0, 0, 0, 0};
                        tab_color.channels[0] = ((v * 0x10) & 0xF0);
            tab_color.channels[1] = ((v * 0x10) & 0xF0);
            tab_color.channels[2] = ((v * 0x10) & 0xF0);
            *(u32 *)packet.color_add = *(u32 *)&tab_color;
            temp_f0 = ((1.0) + v / (12.0));
            packet.scale_y = temp_f0;
            packet.scale_x = temp_f0;
        }
        fn_1_4F734((FontDrawPacket *)&packet);
        packet.y = (250.0f);
        packet.image = 0x8F02;
        {
            u32 v = (*(NameEntryState * *)&lbl_10_bss_55CD8)->up_pulse;
            struct NameEntryColor left_color = {0, 0, 0, 0};
                        left_color.channels[0] = ((v * 0x10) & 0xF0);
            left_color.channels[1] = ((v * 0x10) & 0xF0);
            left_color.channels[2] = ((v * 0x10) & 0xF0);
            *(u32 *)packet.color_add = *(u32 *)&left_color;
            temp_f0_2 = ((1.0) + v / (12.0));
            packet.scale_y = temp_f0_2;
            packet.scale_x = temp_f0_2;
        }
        fn_1_4F734((FontDrawPacket *)&packet);
        packet = *(FontDrawPacket *)(*(u8 (*)[])&lbl_1_rodata_26F8);
        packet.y = (180.0f);
        packet.z = (0.140000001f);
        packet.x = (250.0f);
        packet.flags = 0xA;
        packet.image = 0x8F04;
        {
            u32 v = (*(NameEntryState * *)&lbl_10_bss_55CD8)->left_pulse;
            struct NameEntryColor right_color = {0, 0, 0, 0};
                        right_color.channels[0] = ((v * 0x10) & 0xF0);
            right_color.channels[1] = ((v * 0x10) & 0xF0);
            right_color.channels[2] = ((v * 0x10) & 0xF0);
            *(u32 *)packet.color_add = *(u32 *)&right_color;
            temp_f0_3 = ((1.0) + v / (12.0));
            packet.scale_y = temp_f0_3;
            packet.scale_x = temp_f0_3;
        }
        fn_1_4F734((FontDrawPacket *)&packet);
        packet.x = (390.0f);
        packet.flags |= 0x80000;
        {
            u32 v = (*(NameEntryState * *)&lbl_10_bss_55CD8)->right_pulse;
            struct NameEntryColor cursor_color = {0, 0, 0, 0};
                        cursor_color.channels[0] = (u8)((v * 0x10) & 0xF0);
            cursor_color.channels[1] = (u8)((v * 0x10) & 0xF0);
            cursor_color.channels[2] = (u8)((v * 0x10) & 0xF0);
            *(u32 *)packet.color_add = *(u32 *)&cursor_color;
            temp_f0_4 = ((1.0) + v / (12.0));
            packet.scale_y = temp_f0_4;
            packet.scale_x = temp_f0_4;
        }
        fn_1_4F734((FontDrawPacket *)&packet);
        if ((*(NameEntryState * *)&lbl_10_bss_55CD8)->name_length != 7 || (*(NameEntryState * *)&lbl_10_bss_55CD8)->name_complete == 0) {
            packet = *(FontDrawPacket *)(*(u8 (*)[])&lbl_1_rodata_26F8);
            packet.y = (378.0f);
            packet.image = 0x8F09;
            packet.z = (0.129999995f);
            cursor_scale = 1.1 + 0.25 * lbl_8006D188((s16)((lbl_801A66A0 << 8) & 0xFF00));
            packet.flags = 0xA;
            packet.scale_y = cursor_scale;
            packet.scale_x = cursor_scale;
            text_index = (*(NameEntryState * *)&lbl_10_bss_55CD8)->name_length;
            cursor_x = (text_index * 0x38) + 0x7C;
            while (text_index < 8) {
                packet.x = (f32)cursor_x;
                fn_1_4F734((FontDrawPacket *)&packet);
                cursor_x += 0x38;
                text_index += 1;
            }
        }
        if ((((*(NameEntryState * *)&lbl_10_bss_55CD8)->flags) >> 0x1FU) == 0) {
            *(struct NameEntryPacketWords *)&packet =
                *(struct NameEntryPacketWords *)(*(u8 (*)[])&lbl_1_rodata_26F8);
            packet.image = 0x8F00;
            packet.x = ((*(NameEntryState * *)&lbl_10_bss_55CD8)->selection_x);
            packet.y = (346.0f);
            packet.z = (0.119999997f);
            fn_1_4F734((FontDrawPacket *)&packet);
            packet.image = 0x8F01;
            packet.y = (397.0f);
            fn_1_4F734((FontDrawPacket *)&packet);
        }
        memset(buf, 0, 3);
        switch ((*(NameEntryState * *)&lbl_10_bss_55CD8)->letter_case) {
        case 0:
        default:
            text = (u8 *)(alphabet->capital + alphabet->selected_character * 2);
            break;
        case 1:
            text = (u8 *)(alphabet->small + alphabet->selected_character * 2);
            break;
        case 2:
            text = (u8 *)(alphabet->signs + alphabet->selected_character * 2);
            break;
        }
        strncpy((char *)buf, (const char *)text, 2);
        fn_1_49410();
        fn_1_494DC(0x2A);
        fn_1_495C8(9);
        fn_1_496FC((321.0f), (178.0f));
        {
            f64 t = (2.1666666666666665) * pulse_scale;
            fn_1_4955C(t, t);
        }
        fn_1_4A0D8((const char *)buf);
        packet = *(FontDrawPacket *)(*(u8 (*)[])&lbl_1_rodata_26F8);
        packet.image = 0x8F03;
        packet.x = (118.0f);
        packet.y = (118.0f);
        packet.z = (0.189999998f);
        fn_1_4F734((FontDrawPacket *)&packet);
        fn_1_49410();
        fn_1_494DC(0x2A);
        fn_1_496FC((140.0f), (118.0f));
        {
            struct NameEntryRGBA color = {0x00, 0xFF, 0xFF, 0x00};
            fn_1_49514(color);
        }
        if (lbl_801A66B4 == 5) {
            fn_1_4955C((0.625f), (0.625f));
        } else {
            fn_1_4955C((0.5f), (0.5f));
            fn_1_49590((0.300000012f));
            fn_1_495B0(0x80000000U);
        }
        fn_1_4A0D8(alphabet->label);
        fn_1_133DBC(1);
    }
}
#undef FZGX_SC
#if !FZGX_IN(4)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
void name_entry_add_letter(u8 index, const u8 *ch, NameEntryRGBA color); /* Gives an empty name the default name and creates its letter objects. */
void name_entry_set_default_name(void);
extern void *fn_1_45D0(u32, u32, const char *, u32);
extern void fn_1_435C(uptr);
extern s32 fn_1_3F8C(char *, void *, void *, u32);
extern void fn_1_47F74(s32);
extern void fn_1_411A4(u32);
extern void fn_10_23990(fn_10_23990_u32 arg0);
extern void fn_10_2406C(void);
extern void fn_10_24BD0(void);
typedef union Word8 {
u32 w;
f32 f;
} Word8;
typedef struct Node {
u8 unk_0;
u8 pad_1[3];
u16 unk_4;
Word8 unk_8;
s8 unk_c;
u8 pad_d[0x5];
u16 unk_12;
u8 pad_14[0x4];
u32 unk_18;
u32 unk_1c;
u8 pad_20[0x1b];
u8 unk_3b;
u32 unk_3c;
} Node; /* Carried from main: this function matches only with the optimizer settings below. */
void fn_10_25610(uptr arg0, uptr arg1, u8 arg2);
__declspec(section ".fzgxpool") static void fzgx_fill_B_fn_10_25610_0(void) {
    volatile f32 s; volatile f64 d; const char *volatile p;  /* fzgx-allow: S2 filler sinks */
    p = "\203G\203t\203[\203\215";
    p = "\202e\201|\202y\202d\202q\202n";
    p = "name_entry_main";
    p = "name_entry_disp_main";
    p = "name_entry_line";
}
static const u32 fzgx_fillt_B_fn_10_25610_1[1] = {0x00FFFF00};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_10_25610_1(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_10_25610_1; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_10_25610_2[1] = {0x00FFFF00};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_10_25610_2(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_10_25610_2; }  /* fzgx-allow: S2 filler keep */
#undef FZGX_SC
#if !FZGX_IN(5)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
typedef sptr fn_10_25888_s32;
extern s32 fn_1_14CEB8(u8 *); /* Carried from main: this function matches only with the optimizer settings below. */
fn_10_25888_s32 fn_10_25888(void);
#undef FZGX_SC
#if !FZGX_IN(6)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
extern void fn_1_426C(u32 value);
extern void fn_1_A8F78(void);
extern void fn_1_48140(int value);
extern void fn_1_412A0(int value);
FZGX_SC
void fn_10_25BC8(void) {
    lbl_10_bss_55CDC = 1;
    fn_1_435C(lbl_10_bss_55CD8->unk_4);
    fn_1_426C(lbl_10_bss_55CD8->unk_18);
    fn_1_A8F78();
    fn_1_48140(0x8f);

    if (lbl_1_bss_960 != 1) {
        if (lbl_1_bss_960 != 3) {
            fn_1_412A0(1);
            fn_1_48140(0x9a);
        }
        fn_1_48140(0x9e);
    }

    fn_1_435C(lbl_10_bss_55CD8->unk_8);
    fn_1_426C(lbl_10_bss_55CD8->unk_1C);
    fn_1_46B4(lbl_801A6410, (void *)lbl_10_bss_55CD8, "name_entry.c", 0x5CA);
    lbl_10_bss_55CD8 = 0;
}
#undef FZGX_SC
#if !FZGX_IN(7)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
void fn_10_25CB0(void);

/* fzgx:begin fn_10_2325C */
/* fzgx:end fn_10_2325C */

/* fzgx:begin fn_10_23990 */
/* fzgx:end fn_10_23990 */

/* fzgx:begin fn_10_2406C */
/* fzgx:end fn_10_2406C */

/* fzgx:begin fn_10_24BD0 */
/* fzgx:end fn_10_24BD0 */

/* fzgx:begin fn_10_25610 */
/* fzgx:end fn_10_25610 */

/* fzgx:begin fn_10_25888 */
/* fzgx:end fn_10_25888 */

/* fzgx:begin fn_10_25BC8 */
/* fzgx:end fn_10_25BC8 */

/* fzgx:begin fn_10_25CB0 */
/* fzgx:end fn_10_25CB0 */
