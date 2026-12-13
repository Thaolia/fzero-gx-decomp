/* PAL (GFZP01) code-only regional fragments of rel/title/operation_c.c: the USA blocks of the functions whose PAL retail code is the same; file-scope data
   definitions are extern declarations (the data stays the retail one), symbol names are PAL's. USA does not build this file. */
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
#else
extern u8 lbl_8_data_A288[0x40];
extern u8 lbl_8_data_A2C8[0x18];
extern u8 lbl_8_data_A2E0[0x70];
#define NAME_ENTRY_TEXT(base, off) \
    ((u8 *)((off) < 0xE0 ? lbl_8_data_A288 + ((off) - 0xA0) \
          : (off) < 0xF8 ? lbl_8_data_A2C8 + ((off) - 0xE0) \
                         : lbl_8_data_A2E0 + ((off) - 0xF8)))
#endif
extern uptr fn_1_4060(void);
extern uptr fn_1_435C(uptr value);
extern void *fn_1_45D0(int heap, s32 size, const char *file, int line);
extern void fn_1_46B4(int heap, void *ptr, const char *file, int line);
extern s32 fn_1_3F8C(char *name, void *func, void *arg, u32 priority);
extern void fn_800793D4(u8 *arg0, u32 arg1, u32 arg2);
extern char *strcpy(char *dst, const char *src);

extern void fn_1_14BD74(void);
extern void fn_1_15555C(void);
extern void fn_1_48140(u32);
void fn_8_D5F4(void);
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
} fn_8_D630_Obj_4_bss_5680_Target; /* lbl_4_data_2F78: .data size 0xA0, referenced by 5 functions, shape {} */
extern u8 lbl_8_data_A1E8[0xA0]; /* lbl_4_bss_5684: .bss size 0x1, referenced by 3 functions, shape {'object': 3} */
extern u8 lbl_8_bss_554;
extern void fn_1_A2D84(u32);
#pragma section code_type ".fzgxpool"
extern const u32 fn_8_D5F4__fzgx_pool_table1[360]; /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") void fzgx_pool_keep1(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fzgx_pool_prime2(void);
extern const u32 fn_8_D5F4__fzgx_pool_table3[65]; /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") void fzgx_pool_keep3(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fzgx_pool_prime4(void);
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
inline s32 fn_4_ADF4_sign(s32 x);
#pragma pool_data reset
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
} fn_8_DD64_Obj_4_bss_5680_Target; /* lbl_4_data_2F78: .data size 0xA0, referenced by 5 functions, shape {} */
extern u8 lbl_8_data_A1E8[0xA0]; /* lbl_4_bss_5684: .bss size 0x1, referenced by 3 functions, shape {'object': 3} */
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
struct Sig_fn_800081C8_Color { u8 r, g, b, a; }; /* fn_1_49514 reads the color through a pointer; this caller hands it a copy */
extern int __abs(int);
#pragma force_active on
extern const u32 fn_8_DD64__fzgx_pool_table_0[];
#pragma force_active reset
#pragma section code_type ".fzgxpool"
f64 fzgx_signed_double(s32 value);
f64 fzgx_unsigned_double(u32 value);
f32 fzgx_glyph_size(s32 index);
#pragma force_active reset
void fn_8_DD64(uptr arg0);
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
void fn_8_E440(void);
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
extern const u32 fn_8_EFA4__fzgx_pool_table1[360]; /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") void fn_8_EFA4__fzgx_pool_keep1(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_EFA4__fzgx_pool_prime2(void);
extern const u32 fn_8_EFA4__fzgx_pool_table3[65]; /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") void fn_8_EFA4__fzgx_pool_keep3(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_EFA4__fzgx_pool_prime4(void);
extern const u32 fn_8_EFA4__fzgx_pool_table5[1]; /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") void fn_8_EFA4__fzgx_pool_keep5(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_EFA4__fzgx_pool_prime6(void);
extern const u32 fn_8_EFA4__fzgx_pool_table7[6]; /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") void fn_8_EFA4__fzgx_pool_keep7(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_EFA4__fzgx_pool_prime8(void);
extern const u32 fn_8_EFA4__fzgx_pool_table9[1]; /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") void fn_8_EFA4__fzgx_pool_keep9(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_EFA4__fzgx_pool_prime10(void);
extern const u32 fn_8_EFA4__fzgx_pool_table11[1]; /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") void fn_8_EFA4__fzgx_pool_keep11(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_EFA4__fzgx_pool_prime12(void);
extern const u32 fn_8_EFA4__fzgx_pool_table13[2]; /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") void fn_8_EFA4__fzgx_pool_keep13(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_EFA4__fzgx_pool_prime14(void);
extern const u32 fn_8_EFA4__fzgx_pool_table15[1]; /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") void fn_8_EFA4__fzgx_pool_keep15(void); /* fzgx-allow: S2 pool primer sink */
extern const u32 fn_8_EFA4__fzgx_pool_table16[1]; /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") void fn_8_EFA4__fzgx_pool_keep16(void); /* fzgx-allow: S2 pool primer sink */
extern const u32 fn_8_EFA4__fzgx_pool_table17[1]; /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") void fn_8_EFA4__fzgx_pool_keep17(void); /* fzgx-allow: S2 pool primer sink */
extern const u32 fn_8_EFA4__fzgx_pool_table18[1]; /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") void fn_8_EFA4__fzgx_pool_keep18(void); /* fzgx-allow: S2 pool primer sink */
extern const u32 fn_8_EFA4__fzgx_pool_table19[1]; /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") void fn_8_EFA4__fzgx_pool_keep19(void); /* fzgx-allow: S2 pool primer sink */
extern const u32 fn_8_EFA4__fzgx_pool_table20[1]; /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") void fn_8_EFA4__fzgx_pool_keep20(void); /* fzgx-allow: S2 pool primer sink */
extern const u32 fn_8_EFA4__fzgx_pool_table21[1]; /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") void fn_8_EFA4__fzgx_pool_keep21(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_EFA4__fzgx_pool_prime22(void);
extern const u32 fn_8_EFA4__fzgx_pool_table23[1]; /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") void fn_8_EFA4__fzgx_pool_keep23(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_8_EFA4__fzgx_pool_prime24(void);
extern const u32 fn_8_EFA4__fzgx_pool_table25[1]; /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") void fn_8_EFA4__fzgx_pool_keep25(void); /* fzgx-allow: S2 pool primer sink */
#pragma section code_type ".text"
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
extern const f32 fn_8_F9E4__lbl_8_rodata_B00__fzgx_offset_8[1];
extern const f32 fn_8_F9E4__lbl_8_rodata_B00__fzgx_offset_C[1];
extern const f32 fn_8_F9E4__lbl_8_rodata_B00__fzgx_offset_10[1];
#ifdef __MWERKS__
extern const u8 fn_8_F9E4__lbl_8_rodata_B00__fzgx_offset_14[76];
#else
FZGX_OWNER(lbl_8_rodata_B14);
#define fn_8_F9E4__lbl_8_rodata_B00__fzgx_offset_14 (*(const u8 (*)[76])(lbl_8_rodata_B14__fzgx_owner + 0x0))
#endif
extern void fn_1_47F74(s32);
extern void fn_1_411A4(u32);
extern void fn_1_A2D84(u32);
#include "rel/title/name_entry_option.h"
#ifdef __MWERKS__
extern NameEntryOption fn_8_F9E4__fzgx_obj_lbl_8_data_A1E8[4];
extern NameEntryOption fn_8_F9E4__lbl_8_data_A1E8__fzgx_offset_50[4];
#else
FZGX_OWNER(lbl_8_data_A1E8);
#define fn_8_F9E4__fzgx_obj_lbl_8_data_A1E8 (*(NameEntryOption (*)[4])lbl_8_data_A1E8__fzgx_owner)
#define fn_8_F9E4__lbl_8_data_A1E8__fzgx_offset_50 (*(NameEntryOption (*)[4])(lbl_8_data_A1E8__fzgx_owner + 4 * sizeof(NameEntryOption)))
#endif
#ifdef __MWERKS__
extern u8 fn_8_F9E4__fzgx_obj_lbl_8_data_A288[64];
extern u8 fn_8_F9E4__fzgx_obj_lbl_8_data_A2C8[24];
extern u8 fn_8_F9E4__fzgx_obj_lbl_8_data_A2E0[56];
extern u8 fn_8_F9E4__lbl_8_data_A2E0__fzgx_offset_38[16];
extern u8 fn_8_F9E4__lbl_8_data_A2E0__fzgx_offset_48[24];
extern u8 fn_8_F9E4__lbl_8_data_A2E0__fzgx_offset_60[16];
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
extern Obj *fn_8_F9E4__fzgx_obj_lbl_8_bss_550;
#else
#define fn_8_F9E4__fzgx_obj_lbl_8_bss_550 (*(Obj **)&lbl_8_bss_550)
#endif
#ifdef __MWERKS__
extern u8 fn_8_F9E4__fzgx_obj_lbl_8_bss_554;
extern u8 fn_8_F9E4__fzgx_obj_lbl_8_bss_555;
#else
FZGX_OWNER(lbl_8_bss_554);
#define fn_8_F9E4__fzgx_obj_lbl_8_bss_554 (*(u8 *)(lbl_8_bss_554__fzgx_owner + 0x0))
FZGX_OWNER(lbl_8_bss_555);
#define fn_8_F9E4__fzgx_obj_lbl_8_bss_555 (*(u8 *)(lbl_8_bss_555__fzgx_owner + 0x0))
#endif
#pragma section code_type ".fzgxpool"
void name_entry_data_layout(void);
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
void name_entry_rodata_layout(void);
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
void name_entry_bss_layout(void);
#pragma section code_type ".text"
inline void clear_name_entry_flag(void);
void fn_8_F9E4(uptr arg0, uptr arg1, u8 arg2);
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
s32 fn_8_FC5C(void);

/* fzgx:begin fn_8_D5F4 */
void fn_8_D5F4(void) {
    fn_1_48140(149);
    fn_1_48140(152);
    fn_1_48140(151);
    fn_1_15555C();
    fn_1_14BD74();
}
/* fzgx:end fn_8_D5F4 */
