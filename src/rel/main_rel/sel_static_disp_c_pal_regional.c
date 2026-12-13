/* PAL (GFZP01) regional fragments of rel/main_rel/sel_static_disp_c.c: the USA blocks with the values the PAL retail object carries (data layout offsets,
   source line numbers of assert calls, symbol names of PAL's own data). USA does not build this file. */
#include "types.h"
#include "rel/main_rel/game_task.h"
#include "rel/main_rel/data_str_at.h"
#include "layout_check.h"
#include "mmu_addr.h"
#include "fzgx_interior.h"
#include "fzgx_endian.h"
#include "dolphin/types.h"
#include "rel/main_rel/globals.h"
#include "game/pad.h"
#include "rel/main_rel/sel_static_disp.h"
#include "rel/main_rel/static_disp_record.h"
#include "rel/main_rel/fmi_swap.h"
#include "rel/main_rel/sel_static_disp_bss.h"
#include "game/main_rel/car_types.h"
#include "rel/main_rel/cloth_entry.h"
#include "rel/main_rel/sel_static_disp_work.h"
#include "rel/main_rel/coli_course.h"
#include "font.h"
#include "rel/main_rel/game.h"
#include "rel/main_rel/car_test.h"
#ifndef __MWERKS__
/* sel_static_disp_bss.h: the objects 0x8E51D..0x8E594 are members of lbl_1_bss_8E518 */
#include "rel/main_rel/sel_static_disp_bss.h"
#include "rel/main_rel/game_mode.h"
#define lbl_1_bss_8E51D (lbl_1_bss_8E518.unk_8E51D)
#define lbl_1_bss_8E520 (lbl_1_bss_8E518.unk_8E520)
#define lbl_1_bss_8E528 (lbl_1_bss_8E518.unk_8E528)
#define lbl_1_bss_8E52C (lbl_1_bss_8E518.unk_8E52C)
#define lbl_1_bss_8E540 (lbl_1_bss_8E518.unk_8E540)
#define lbl_1_bss_8E544 (lbl_1_bss_8E518.unk_8E544)
#define lbl_1_bss_8E548 (lbl_1_bss_8E518.unk_8E548)
#endif



typedef float f32;


typedef unsigned char u8;

typedef struct {
    s16 indices[2];
    u8 pad8[4];
    u32 flags;
} Source;

struct Sig_fn_800711A8_fn_800711A8_Entry {
    u8 pad_00[0x24];
    void *field_24;
};

struct Sig_fn_800711A8_fn_800711A8_Arg0 {
    s32 count;
    u8 pad_04[4];
    struct Sig_fn_800711A8_fn_800711A8_Entry **entries;
    u8 pad_0C[4];
    u32 field_10;
    void *field_14;
};

typedef struct {
    u8 data[4];
    f32 value;
    u8 tail[8];
} Fn1_14E9E4Entry;

typedef LightClothEntry fn_1_150C8C_Entry;

typedef struct fn_1_150C8C_Object {
    u8 pad_84[0x84];
    s32 count;
    fn_1_150C8C_Entry entries[1];
} fn_1_150C8C_Object;

typedef struct Fn14E09CValue {
    u32 value;
} Fn14E09CValue;

typedef struct Fn14E09CRef {
    u8 pad8[8];
    Fn14E09CValue *value;
} Fn14E09CRef;

typedef struct DispNode {
    u8 pad[4];
    f32 value;
} DispNode;

typedef struct DispChildList {
    DispNode *child[3];
} DispChildList;

/* a course placement (ColiSub54): `value` is its pos.y and `children` its unk_34 (the pair pointers);
   the pointer at 0x8 moves both where it widens */
typedef struct DispObject {
    u32 flags;
    u8 pad0[LAYOUT_OFFSETOF(ColiSub54, pos) + sizeof(f32) - sizeof(u32)];
    f32 value;
    u8 pad1[LAYOUT_OFFSETOF(ColiSub54, unk_34) - LAYOUT_OFFSETOF(ColiSub54, pos) - 2 * sizeof(f32)];
    DispChildList *children;
} DispObject;
CHECK_OFFSET(DispObject, value, 0x10);
CHECK_OFFSET(DispObject, children, 0x34);
#if !FZGX_RETAIL_LAYOUT
typedef char disp_object_host_check[(__builtin_offsetof(DispObject, value) == __builtin_offsetof(ColiSub54, pos) + sizeof(f32)
                                     && __builtin_offsetof(DispObject, children) == __builtin_offsetof(ColiSub54, unk_34)) ? 1 : -1];
#endif


typedef unsigned short u16;

typedef struct {
u32 value;
} Val;

typedef struct {
u8 pad8[8];
Val *value;
} Ref;

typedef struct CompareEntry {
    s16 index;
    f32 value;
} CompareEntry;

typedef struct {
    u32 words[3];
} Blend3;

typedef struct {
    u32 kind;        /* 0x00: name (MMU window address or FZGX_MMU_HANDLE), byte 3 is the blend key */
    f32 f04;
    f32 f08;
    f32 f0C;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
    f32 f24;
    f32 f28;
    f32 f2C;
    f32 f30;
    f32 f34;
    f32 f38;
    f32 f3C;
    f32 f40;
    f32 f44;
    u8 b48;
    u8 b49;
    u8 pad4A[2];
    f32 f4C;
    f32 f50;
    Blend3 tail[8];  /* 0x54..0xB4 */
} DispEntry;
CHECK_OFFSET_FIXED(DispEntry, f04, 0x4);
CHECK_OFFSET_FIXED(DispEntry, tail, 0x54);
CHECK_SIZE_FIXED(DispEntry, 0xB4);

typedef s32 (*Sig_fn_8007E96C_fn_8007E96C_Compare)(uptr, uptr);

struct Names {
	u8 *p[75];
};

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Fn183D28Vec3;

typedef CarProgress CameraState151054;

typedef LightClothEntry fn_1_150D3C_Entry;

typedef struct Object {
    u8 pad_84[0x84];
    s32 count;
    fn_1_150D3C_Entry entries[1];
} Object;

typedef struct Rotation151054 {
    u32 unk_0;
    f32 unk_4;
} Rotation151054;

/* the same course placement as DispObject below (ColiSub54): unk_10 is its pos.y and unk_34 its pair pointers; the
   pointer at 0x8 moves both where it widens */
typedef struct Display151054 {
    u32 unk_0;
    u8 pad_4[LAYOUT_OFFSETOF(ColiSub54, pos) + sizeof(f32) - sizeof(u32)];
    f32 unk_10;
    u8 pad_14[LAYOUT_OFFSETOF(ColiSub54, unk_34) - LAYOUT_OFFSETOF(ColiSub54, pos) - 2 * sizeof(f32)];
    Rotation151054 **unk_34;
} Display151054;
CHECK_OFFSET(Display151054, unk_10, 0x10);
CHECK_OFFSET(Display151054, unk_34, 0x34);
#if !FZGX_RETAIL_LAYOUT
typedef char display151054_host_check[(__builtin_offsetof(Display151054, unk_10) == __builtin_offsetof(ColiSub54, pos) + sizeof(f32)
                                       && __builtin_offsetof(Display151054, unk_34) == __builtin_offsetof(ColiSub54, unk_34)) ? 1 : -1];
#endif


typedef s32 (*Sig_fn_8007E96C_fn_8007E96C_Compare)(uptr, uptr);
extern u16 lbl_1_bss_50EC[4];
extern u32 lbl_801A66A4;
extern void fn_1_14A1AC(u8 arg);
extern const f32 lbl_1_rodata_99A4;
extern u32 fn_1_5910(void);
extern u32 fn_1_149FB4(s32 index);
extern s32 fn_1_3F864(void);
extern void fn_1_A52B0(s32 index);
extern void fn_1_A2D84(u32 arg0);
extern f64 lbl_1_rodata_99B0;
extern int fn_1_8623C(void);
extern u32 lbl_801A66B4;
extern void fn_1_14E9E4(s16 arg0, void *arg1);
extern int sprintf(char *s, const char *format, ...);
extern char *strcpy(char *dst, const char *src);
extern void fn_1_14A9D0(u8 arg0, s32 arg1, u32 arg2, u32 arg3, s32 arg4, s32 arg5);
extern void fn_1_14BFD8(s16 port, u8 *sel, s32 arg2);
extern void fn_1_14CA4C(void);
extern void fn_1_3FF90(void);
extern void fn_1_C2454(void);
extern s32 fn_1_C24A4(void);
extern u8 fn_1_B7C00(void);
extern void fn_1_320A4(void);
#include "rel/main_rel/data/lbl_1_rodata_9B04.h"
extern sptr fn_1_12ADA0(void *arg0, void *arg1);
extern void fn_1_8019C(void *arg0);
extern s32 fn_1_12A7C4(const char *path, void *dest, u32 size);
extern u8 lbl_8015B200[];
extern size_t strlen(const char *str);
extern void fn_1_12AB38(void *arg0);
extern void *fn_1_D3884(void *name);
extern void fn_1_14D728(Source *source, StaticDispRecord *displays);
extern void fn_80071718(void *arg0);
extern void fn_800711A8(void *arg0);
extern s16 fn_1_14F344(s16);
extern u8 lbl_1_rodata_9CDC[1200];
extern u8 *fn_1_14F608(s16 arg0);
extern void fn_80008BA8(void *dst, void *src, u32 size);
extern u8 lbl_1_rodata_A18C[450 * sizeof(void *)];
extern s32 fn_1_14FE48(void *arg0, void *arg1);
extern void *fn_1_14FDAC(void *arg0, void *arg1, s16 arg2, void *arg3);
#include "rel/main_rel/data/lbl_1_rodata_AF9C.h"
extern u8 lbl_1_rodata_B794[60 * sizeof(void *)];
extern s16 fn_1_14F090(s16, s16);
extern s16 fn_1_14F01C(s16);
extern u32 lbl_1_rodata_99D8[75];
#include "rel/main_rel/data/lbl_1_rodata_CB98.h"
extern s32 fn_1_465D0(char *path, s32 arg1);
extern s32 fn_1_14FD6C(s32 *arg0, s32 *arg1);
extern void qsort(void *arg0, size_t arg1, size_t arg2, int (*callback)(const void *, const void *));
extern char *strtok(char *string, const char *delimiters);
extern void fn_1_150C8C(fn_1_150C8C_Object *obj);
extern void fn_1_150F30(SelStaticDispWork *self);
extern f32 lbl_1_rodata_CF70[54];
extern void fn_1_14BFB8(void);
extern u32 lbl_801A63C0;
extern u32 fn_1_14D6D8(s16 index);
extern void fn_1_14DEC8();
extern void fn_1_14E09C();
extern void fn_1_14E1E0();
#include "rel/main_rel/data/lbl_1_rodata_B884.h"
extern u8 lbl_1_rodata_B8D8[1200];
extern u8 lbl_1_rodata_BD88[2400];
extern u8 lbl_1_rodata_C6E8[1200];
extern u32 lbl_1_rodata_CCDC[77];
extern void fn_1_14FD7C(u32 *, u32);
extern void fn_1_9A508(void);
extern void fn_1_9AD54(void);
extern u32 fn_1_9D260(void);
extern void fn_1_150D3C(Object *obj, void *arg);
extern void fn_1_150654(void);
struct fn_1_150CEC_Object;
extern void fn_1_150CEC(struct fn_1_150CEC_Object *obj);
struct fn_1_150ED0_Object;
extern void fn_1_150ED0(struct fn_1_150ED0_Object *obj, void *arg);
extern void fn_1_9AD88(void);
extern void fn_1_151054(SelStaticDispWork *arg0);
extern void fn_1_103090(void *entry);
extern void fn_1_1030A4(void *entry);
extern void fn_1_103264(void *entry, void *arg);
extern void fn_1_151668(SelStaticDispWork *self);
extern const f32 lbl_1_rodata_CF40[];
extern void fn_1_150F74(SelStaticDispWork *self);
extern void fn_1_3F2A0(void);
extern void fn_1_14BE30(void);
extern s32 fn_1_1555B0(s32 value);
extern void fn_1_1556B4(u8 arg0, u8 arg1);
extern u32 lbl_801A66A0;
extern void fn_1_12EF80(s16 value, s16 *row, s16 *column);
extern s16 fn_1_12EF24(s16 row, s16 column);
extern s32 fn_1_F89E4(u8 value);
extern u32 fn_1_155F8C(void);
extern void fn_1_14CAC8(void);
extern void fn_1_A2DC4(u32 arg0);
extern s32 fn_1_14CEB8(u8 *name);
extern void fn_1_155FB4(char *arg);
extern char *strncpy(char *dst, const char *src, size_t n);
extern s32 strncmp(const char *s1, const char *s2, size_t n);
extern void OSReport(const char *msg, ...);
extern u8 *lbl_1_bss_25CD0[];
extern void fn_80008BEC(void *dest, int value, u32 size);
extern u8 *strstr(const u8 *str, const u8 *needle);
extern u8 lbl_1_bss_8E598[148];
extern u8 lbl_1_bss_8E62C[132];
extern const u8 lbl_1_rodata_9828[172];
extern const u8 lbl_1_rodata_98D4[208];
extern const f32 lbl_1_rodata_9C30;
extern void fn_80072558(void);
extern void fn_1_151C3C(s16 index, s16 row);
extern void fn_1_556B8(void *value);
extern void fn_1_55210(void *value);
extern void fn_1_151C78(void);
extern void lbl_8006E0A4(void *);
extern void lbl_8006DAEC(void);
extern void lbl_8006DBE4(void);
extern void lbl_8006DC20(void);
extern u8 lbl_1_bss_8E6B0[308];
extern u16 lbl_1_bss_8E7E4[722];
extern char * fn_1_14EBF8(s16, char *, s16);
extern char * fn_1_14EA74(s16, char *, s16);
extern char *fn_1_14ED00(s16 arg0, char *arg1, s16 arg2);
extern uptr fn_8007E96C(uptr, uptr, u32, u32, Sig_fn_8007E96C_fn_8007E96C_Compare);
#ifdef __MWERKS__
extern u8 fn_1_14E8A4__fzgx_offset_0[];
extern u8 fn_1_14E8CC__fzgx_offset_0[];
extern u8 fn_1_14E8F4__fzgx_offset_0[];
extern u8 fn_1_14E91C__fzgx_offset_0[];
extern u8 fn_1_14E944__fzgx_offset_0[];
extern u8 fn_1_14E96C__fzgx_offset_0[];
extern u8 fn_1_14E9A8__fzgx_offset_0[];
extern u8 fn_1_14EE00__fzgx_offset_64[];
extern u8 fn_1_14EE00__fzgx_offset_6C[];
extern u8 fn_1_14EE00__fzgx_offset_74[];
extern u8 fn_1_14EE00__fzgx_offset_7C[];
extern u8 fn_1_14EE00__fzgx_offset_84[];
extern u8 fn_1_14EE00__fzgx_offset_88[];
extern u8 lbl_1_data_43E78__fzgx_offset_0[];
extern u8 lbl_1_data_43E84__fzgx_offset_0[];
extern u8 lbl_1_data_43E88__fzgx_offset_0[];
extern u8 lbl_1_data_43E9C__fzgx_offset_0[];
extern u8 lbl_1_data_43EA8__fzgx_offset_0[];
extern u8 lbl_1_data_43EB8__fzgx_offset_0[];
extern u8 lbl_1_data_43EC8__fzgx_offset_0[];
extern u8 lbl_1_data_43EE8__fzgx_offset_0[];
extern u8 lbl_1_data_43EF4__fzgx_offset_0[];
extern u8 lbl_1_data_43F08__fzgx_offset_0[];
extern u8 lbl_1_data_43F18__fzgx_offset_0[];
extern u8 lbl_1_data_43F2C__fzgx_offset_0[];
extern u8 lbl_1_data_43F38__fzgx_offset_0[];
extern u8 lbl_1_data_43F4C__fzgx_offset_0[];
extern u8 lbl_1_data_43F54__fzgx_offset_0[];
extern u8 lbl_1_data_43F64__fzgx_offset_0[];
extern u8 lbl_1_data_43F74__fzgx_offset_0[];
extern u8 lbl_1_data_43F84__fzgx_offset_0[];
extern u8 lbl_1_data_43F90__fzgx_offset_0[];
extern u8 lbl_1_data_43FA0__fzgx_offset_0[];
extern u8 lbl_1_data_43FB0__fzgx_offset_0[];
extern u8 lbl_1_data_43FC8__fzgx_offset_0[];
extern u8 lbl_1_data_43FD8__fzgx_offset_0[];
extern u8 lbl_1_data_43FEC__fzgx_offset_0[];
extern u8 lbl_1_data_43FF8__fzgx_offset_0[];
extern u8 lbl_1_data_44008__fzgx_offset_0[];
extern u8 lbl_1_data_44018__fzgx_offset_0[];
extern u8 lbl_1_data_44030__fzgx_offset_0[];
extern u8 lbl_1_data_44038__fzgx_offset_0[];
extern u8 lbl_1_data_44048__fzgx_offset_0[];
extern u8 lbl_1_data_44054__fzgx_offset_0[];
extern u8 lbl_1_data_44064__fzgx_offset_0[];
extern u8 lbl_1_data_44070__fzgx_offset_0[];
extern u8 lbl_1_data_44084__fzgx_offset_0[];
extern u8 lbl_1_data_44090__fzgx_offset_0[];
extern u8 lbl_1_data_440A4__fzgx_offset_0[];
extern u8 lbl_1_data_440B0__fzgx_offset_0[];
extern u8 lbl_1_data_440C0__fzgx_offset_0[];
extern u8 lbl_1_data_440CC__fzgx_offset_0[];
extern u8 lbl_1_data_440DC__fzgx_offset_0[];
extern u8 lbl_1_data_440EC__fzgx_offset_0[];
extern u8 lbl_1_data_44100__fzgx_offset_0[];
extern u8 lbl_1_data_4410C__fzgx_offset_0[];
extern u8 lbl_1_data_44120__fzgx_offset_0[];
extern u8 lbl_1_data_4412C__fzgx_offset_0[];
extern u8 lbl_1_data_44138__fzgx_offset_0[];
extern u8 lbl_1_data_44144__fzgx_offset_0[];
extern u8 lbl_1_data_44154__fzgx_offset_0[];
extern u8 lbl_1_data_44160__fzgx_offset_0[];
extern u8 lbl_1_data_44170__fzgx_offset_0[];
extern u8 lbl_1_data_4417C__fzgx_offset_0[];
extern u8 lbl_1_data_4418C__fzgx_offset_0[];
extern u8 lbl_1_data_4419C__fzgx_offset_0[];
extern u8 lbl_1_data_441AC__fzgx_offset_0[];
extern u8 lbl_1_data_441B8__fzgx_offset_0[];
extern u8 lbl_1_data_441D0__fzgx_offset_0[];
extern u8 lbl_1_data_441DC__fzgx_offset_0[];
extern u8 lbl_1_data_441EC__fzgx_offset_0[];
extern u8 lbl_1_data_441F8__fzgx_offset_0[];
extern u8 lbl_1_data_4420C__fzgx_offset_0[];
extern u8 lbl_1_data_44220__fzgx_offset_0[];
extern u8 lbl_1_data_4423C__fzgx_offset_0[];
extern u8 lbl_1_data_44244__fzgx_offset_0[];
extern u8 lbl_1_data_44250__fzgx_offset_0[];
extern u8 lbl_1_data_44260__fzgx_offset_0[];
extern u8 lbl_1_data_44270__fzgx_offset_0[];
extern u8 lbl_1_data_4427C__fzgx_offset_0[];
extern u8 lbl_1_data_44290__fzgx_offset_0[];
extern u8 lbl_1_data_4429C__fzgx_offset_0[];
extern u8 lbl_1_data_442AC__fzgx_offset_0[];
extern u8 lbl_1_data_442BC__fzgx_offset_0[];
extern u8 lbl_1_data_442D0__fzgx_offset_0[];
extern u8 lbl_1_data_442E0__fzgx_offset_0[];
extern u8 lbl_1_data_442F4__fzgx_offset_0[];
extern u8 lbl_1_data_44304__fzgx_offset_0[];
extern u8 lbl_1_data_4431C__fzgx_offset_0[];
extern u8 lbl_1_data_44328__fzgx_offset_0[];
extern u8 lbl_1_data_4433C__fzgx_offset_0[];
extern u8 lbl_1_data_4434C__fzgx_offset_0[];
extern u8 lbl_1_data_44360__fzgx_offset_0[];
extern u8 lbl_1_data_4436C__fzgx_offset_0[];
extern u8 lbl_1_data_44378__fzgx_offset_0[];
extern u8 lbl_1_data_44384__fzgx_offset_0[];
extern u8 lbl_1_data_44394__fzgx_offset_0[];
extern u8 lbl_1_data_443A4__fzgx_offset_0[];
extern u8 lbl_1_data_443B8__fzgx_offset_0[];
extern u8 lbl_1_data_443C8__fzgx_offset_0[];
extern u8 lbl_1_data_443DC__fzgx_offset_0[];
extern u8 lbl_1_data_443EC__fzgx_offset_0[];
extern u8 lbl_1_data_44400__fzgx_offset_0[];
extern u8 lbl_1_data_44410__fzgx_offset_0[];
extern u8 lbl_1_data_44424__fzgx_offset_0[];
extern u8 lbl_1_data_44430__fzgx_offset_0[];
extern u8 lbl_1_data_44444__fzgx_offset_0[];
extern u8 lbl_1_data_44450__fzgx_offset_0[];
extern u8 lbl_1_data_4445C__fzgx_offset_0[];
extern u8 lbl_1_data_44468__fzgx_offset_0[];
extern u8 lbl_1_data_44478__fzgx_offset_0[];
extern u8 lbl_1_data_4448C__fzgx_offset_0[];
extern u8 lbl_1_data_444AC__fzgx_offset_0[];
extern u8 lbl_1_data_444BC__fzgx_offset_0[];
extern u8 lbl_1_data_444D0__fzgx_offset_0[];
extern u8 lbl_1_data_444DC__fzgx_offset_0[];
extern u8 lbl_1_data_444F0__fzgx_offset_0[];
extern u8 lbl_1_data_444F8__fzgx_offset_0[];
extern u8 lbl_1_data_44504__fzgx_offset_0[];
extern u8 lbl_1_data_44510__fzgx_offset_0[];
extern u8 lbl_1_data_44520__fzgx_offset_0[];
extern u8 lbl_1_data_4452C__fzgx_offset_0[];
extern u8 lbl_1_data_4453C__fzgx_offset_0[];
extern u8 lbl_1_data_44548__fzgx_offset_0[];
extern u8 lbl_1_data_44558__fzgx_offset_0[];
extern u8 lbl_1_data_44568__fzgx_offset_0[];
extern u8 lbl_1_data_4457C__fzgx_offset_0[];
extern u8 lbl_1_data_4458C__fzgx_offset_0[];
extern u8 lbl_1_data_445A8__fzgx_offset_0[];
extern u8 lbl_1_data_445B8__fzgx_offset_0[];
extern u8 lbl_1_data_445CC__fzgx_offset_0[];
extern u8 lbl_1_data_445D8__fzgx_offset_0[];
extern u8 lbl_1_data_445E8__fzgx_offset_0[];
extern u8 lbl_1_data_445F4__fzgx_offset_0[];
extern u8 lbl_1_data_44608__fzgx_offset_0[];
extern u8 lbl_1_data_44614__fzgx_offset_0[];
extern u8 lbl_1_data_44624__fzgx_offset_0[];
extern u8 lbl_1_data_44630__fzgx_offset_0[];
extern u8 lbl_1_data_44640__fzgx_offset_0[];
extern u8 lbl_1_data_44650__fzgx_offset_0[];
extern u8 lbl_1_data_44664__fzgx_offset_0[];
extern u8 lbl_1_data_44670__fzgx_offset_0[];
extern u8 lbl_1_data_44684__fzgx_offset_0[];
extern u8 lbl_1_data_44690__fzgx_offset_0[];
extern u8 lbl_1_data_446A0__fzgx_offset_0[];
extern u8 lbl_1_data_446B0__fzgx_offset_0[];
extern u8 lbl_1_data_446C8__fzgx_offset_0[];
extern u8 lbl_1_data_446D8__fzgx_offset_0[];
extern u8 lbl_1_data_446EC__fzgx_offset_0[];
extern u8 lbl_1_data_446F8__fzgx_offset_0[];
extern u8 lbl_1_data_44708__fzgx_offset_0[];
extern u8 lbl_1_data_44714__fzgx_offset_0[];
extern u8 lbl_1_data_44728__fzgx_offset_0[];
extern u8 lbl_1_data_44738__fzgx_offset_0[];
extern u8 lbl_1_data_44750__fzgx_offset_0[];
extern u8 lbl_1_data_4475C__fzgx_offset_0[];
extern u8 lbl_1_data_4476C__fzgx_offset_0[];
extern u8 lbl_1_data_44778__fzgx_offset_0[];
extern u8 lbl_1_data_44788__fzgx_offset_0[];
extern u8 lbl_1_data_44794__fzgx_offset_0[];
extern u8 lbl_1_data_447A8__fzgx_offset_0[];
extern u8 lbl_1_data_447B0__fzgx_offset_0[];
extern u8 lbl_1_data_447BC__fzgx_offset_0[];
extern u8 lbl_1_data_447C8__fzgx_offset_0[];
extern u8 lbl_1_data_447DC__fzgx_offset_0[];
extern u8 lbl_1_data_447E8__fzgx_offset_0[];
extern u8 lbl_1_data_447FC__fzgx_offset_0[];
extern u8 lbl_1_data_44808__fzgx_offset_0[];
#else
FZGX_OWNER(fn_1_14E8A4);
FZGX_OWNER(fn_1_14E8CC);
FZGX_OWNER(fn_1_14E8F4);
FZGX_OWNER(fn_1_14E91C);
FZGX_OWNER(fn_1_14E944);
FZGX_OWNER(fn_1_14E96C);
FZGX_OWNER(fn_1_14E9A8);
FZGX_OWNER(lbl_1_data_43E78);
FZGX_OWNER(lbl_1_data_451A8);
FZGX_OWNER(lbl_1_data_45204);
FZGX_OWNER(lbl_1_data_462A4);
FZGX_OWNER(lbl_1_data_46330);
FZGX_OWNER(lbl_1_data_4634C);
FZGX_OWNER(lbl_1_data_462A0);
FZGX_OWNER(lbl_1_data_45200);
FZGX_OWNER(lbl_1_data_43E84);
FZGX_OWNER(lbl_1_data_43E88);
FZGX_OWNER(lbl_1_data_43E9C);
FZGX_OWNER(lbl_1_data_43EA8);
FZGX_OWNER(lbl_1_data_43EB8);
FZGX_OWNER(lbl_1_data_43EC8);
FZGX_OWNER(lbl_1_data_43EE8);
FZGX_OWNER(lbl_1_data_43EF4);
FZGX_OWNER(lbl_1_data_43F08);
FZGX_OWNER(lbl_1_data_43F18);
FZGX_OWNER(lbl_1_data_43F2C);
FZGX_OWNER(lbl_1_data_43F38);
FZGX_OWNER(lbl_1_data_43F4C);
FZGX_OWNER(lbl_1_data_43F54);
FZGX_OWNER(lbl_1_data_43F64);
FZGX_OWNER(lbl_1_data_43F74);
FZGX_OWNER(lbl_1_data_43F84);
FZGX_OWNER(lbl_1_data_43F90);
FZGX_OWNER(lbl_1_data_43FA0);
FZGX_OWNER(lbl_1_data_43FB0);
FZGX_OWNER(lbl_1_data_43FC8);
FZGX_OWNER(lbl_1_data_43FD8);
FZGX_OWNER(lbl_1_data_43FEC);
FZGX_OWNER(lbl_1_data_43FF8);
FZGX_OWNER(lbl_1_data_44008);
FZGX_OWNER(lbl_1_data_44018);
FZGX_OWNER(lbl_1_data_44030);
FZGX_OWNER(lbl_1_data_44038);
FZGX_OWNER(lbl_1_data_44048);
FZGX_OWNER(lbl_1_data_44054);
FZGX_OWNER(lbl_1_data_44064);
FZGX_OWNER(lbl_1_data_44070);
FZGX_OWNER(lbl_1_data_44084);
FZGX_OWNER(lbl_1_data_44090);
FZGX_OWNER(lbl_1_data_440A4);
FZGX_OWNER(lbl_1_data_440B0);
FZGX_OWNER(lbl_1_data_440C0);
FZGX_OWNER(lbl_1_data_440CC);
FZGX_OWNER(lbl_1_data_440DC);
FZGX_OWNER(lbl_1_data_440EC);
FZGX_OWNER(lbl_1_data_44100);
FZGX_OWNER(lbl_1_data_4410C);
FZGX_OWNER(lbl_1_data_44120);
FZGX_OWNER(lbl_1_data_4412C);
FZGX_OWNER(lbl_1_data_44138);
FZGX_OWNER(lbl_1_data_44144);
FZGX_OWNER(lbl_1_data_44154);
FZGX_OWNER(lbl_1_data_44160);
FZGX_OWNER(lbl_1_data_44170);
FZGX_OWNER(lbl_1_data_4417C);
FZGX_OWNER(lbl_1_data_4418C);
FZGX_OWNER(lbl_1_data_4419C);
FZGX_OWNER(lbl_1_data_441AC);
FZGX_OWNER(lbl_1_data_441B8);
FZGX_OWNER(lbl_1_data_441D0);
FZGX_OWNER(lbl_1_data_441DC);
FZGX_OWNER(lbl_1_data_441EC);
FZGX_OWNER(lbl_1_data_441F8);
FZGX_OWNER(lbl_1_data_4420C);
FZGX_OWNER(lbl_1_data_44220);
FZGX_OWNER(lbl_1_data_4423C);
FZGX_OWNER(lbl_1_data_44244);
FZGX_OWNER(lbl_1_data_44250);
FZGX_OWNER(lbl_1_data_44260);
FZGX_OWNER(lbl_1_data_44270);
FZGX_OWNER(lbl_1_data_4427C);
FZGX_OWNER(lbl_1_data_44290);
FZGX_OWNER(lbl_1_data_4429C);
FZGX_OWNER(lbl_1_data_442AC);
FZGX_OWNER(lbl_1_data_442BC);
FZGX_OWNER(lbl_1_data_442D0);
FZGX_OWNER(lbl_1_data_442E0);
FZGX_OWNER(lbl_1_data_442F4);
FZGX_OWNER(lbl_1_data_44304);
FZGX_OWNER(lbl_1_data_4431C);
FZGX_OWNER(lbl_1_data_44328);
FZGX_OWNER(lbl_1_data_4433C);
FZGX_OWNER(lbl_1_data_4434C);
FZGX_OWNER(lbl_1_data_44360);
FZGX_OWNER(lbl_1_data_4436C);
FZGX_OWNER(lbl_1_data_44378);
FZGX_OWNER(lbl_1_data_44384);
FZGX_OWNER(lbl_1_data_44394);
FZGX_OWNER(lbl_1_data_443A4);
FZGX_OWNER(lbl_1_data_443B8);
FZGX_OWNER(lbl_1_data_443C8);
FZGX_OWNER(lbl_1_data_443DC);
FZGX_OWNER(lbl_1_data_443EC);
FZGX_OWNER(lbl_1_data_44400);
FZGX_OWNER(lbl_1_data_44410);
FZGX_OWNER(lbl_1_data_44424);
FZGX_OWNER(lbl_1_data_44430);
FZGX_OWNER(lbl_1_data_44444);
FZGX_OWNER(lbl_1_data_44450);
FZGX_OWNER(lbl_1_data_4445C);
FZGX_OWNER(lbl_1_data_44468);
FZGX_OWNER(lbl_1_data_44478);
FZGX_OWNER(lbl_1_data_4448C);
FZGX_OWNER(lbl_1_data_444AC);
FZGX_OWNER(lbl_1_data_444BC);
FZGX_OWNER(lbl_1_data_444D0);
FZGX_OWNER(lbl_1_data_444DC);
FZGX_OWNER(lbl_1_data_444F0);
FZGX_OWNER(lbl_1_data_444F8);
FZGX_OWNER(lbl_1_data_44504);
FZGX_OWNER(lbl_1_data_44510);
FZGX_OWNER(lbl_1_data_44520);
FZGX_OWNER(lbl_1_data_4452C);
FZGX_OWNER(lbl_1_data_4453C);
FZGX_OWNER(lbl_1_data_44548);
FZGX_OWNER(lbl_1_data_44558);
FZGX_OWNER(lbl_1_data_44568);
FZGX_OWNER(lbl_1_data_4457C);
FZGX_OWNER(lbl_1_data_4458C);
FZGX_OWNER(lbl_1_data_445A8);
FZGX_OWNER(lbl_1_data_445B8);
FZGX_OWNER(lbl_1_data_445CC);
FZGX_OWNER(lbl_1_data_445D8);
FZGX_OWNER(lbl_1_data_445E8);
FZGX_OWNER(lbl_1_data_445F4);
FZGX_OWNER(lbl_1_data_44608);
FZGX_OWNER(lbl_1_data_44614);
FZGX_OWNER(lbl_1_data_44624);
FZGX_OWNER(lbl_1_data_44630);
FZGX_OWNER(lbl_1_data_44640);
FZGX_OWNER(lbl_1_data_44650);
FZGX_OWNER(lbl_1_data_44664);
FZGX_OWNER(lbl_1_data_44670);
FZGX_OWNER(lbl_1_data_44684);
FZGX_OWNER(lbl_1_data_44690);
FZGX_OWNER(lbl_1_data_446A0);
FZGX_OWNER(lbl_1_data_446B0);
FZGX_OWNER(lbl_1_data_446C8);
FZGX_OWNER(lbl_1_data_446D8);
FZGX_OWNER(lbl_1_data_446EC);
FZGX_OWNER(lbl_1_data_446F8);
FZGX_OWNER(lbl_1_data_44708);
FZGX_OWNER(lbl_1_data_44714);
FZGX_OWNER(lbl_1_data_44728);
FZGX_OWNER(lbl_1_data_44738);
FZGX_OWNER(lbl_1_data_44750);
FZGX_OWNER(lbl_1_data_4475C);
FZGX_OWNER(lbl_1_data_4476C);
FZGX_OWNER(lbl_1_data_44778);
FZGX_OWNER(lbl_1_data_44788);
FZGX_OWNER(lbl_1_data_44794);
FZGX_OWNER(lbl_1_data_447A8);
FZGX_OWNER(lbl_1_data_447B0);
FZGX_OWNER(lbl_1_data_447BC);
FZGX_OWNER(lbl_1_data_447C8);
FZGX_OWNER(lbl_1_data_447DC);
FZGX_OWNER(lbl_1_data_447E8);
FZGX_OWNER(lbl_1_data_447FC);
FZGX_OWNER(lbl_1_data_44808);
/* fn_1_14EE00 + 0x64..0x88 are the targets of the jump table MWCC builds for the switch in
   fn_1_14EE00; the only table that names them is the retail .data copy read by the MWCC layout
   primer fn_1_14FEAC_fzgx_data_layout. Other compilers build their own table from the switch. */
#define fn_1_14E8A4__fzgx_offset_0 ((u8 *)(fn_1_14E8A4__fzgx_owner + 0x0))
#define fn_1_14E8CC__fzgx_offset_0 ((u8 *)(fn_1_14E8CC__fzgx_owner + 0x0))
#define fn_1_14E8F4__fzgx_offset_0 ((u8 *)(fn_1_14E8F4__fzgx_owner + 0x0))
#define fn_1_14E91C__fzgx_offset_0 ((u8 *)(fn_1_14E91C__fzgx_owner + 0x0))
#define fn_1_14E944__fzgx_offset_0 ((u8 *)(fn_1_14E944__fzgx_owner + 0x0))
#define fn_1_14E96C__fzgx_offset_0 ((u8 *)(fn_1_14E96C__fzgx_owner + 0x0))
#define fn_1_14E9A8__fzgx_offset_0 ((u8 *)(fn_1_14E9A8__fzgx_owner + 0x0))
#define fn_1_14EE00__fzgx_offset_64 ((u8 *)0)
#define fn_1_14EE00__fzgx_offset_6C ((u8 *)0)
#define fn_1_14EE00__fzgx_offset_74 ((u8 *)0)
#define fn_1_14EE00__fzgx_offset_7C ((u8 *)0)
#define fn_1_14EE00__fzgx_offset_84 ((u8 *)0)
#define fn_1_14EE00__fzgx_offset_88 ((u8 *)0)
#define lbl_1_data_43E78__fzgx_offset_0 ((u8 *)(lbl_1_data_43E78__fzgx_owner + 0x0))
#define lbl_1_data_43E84__fzgx_offset_0 ((u8 *)(lbl_1_data_43E84__fzgx_owner + 0x0))
#define lbl_1_data_43E88__fzgx_offset_0 ((u8 *)(lbl_1_data_43E88__fzgx_owner + 0x0))
#define lbl_1_data_43E9C__fzgx_offset_0 ((u8 *)(lbl_1_data_43E9C__fzgx_owner + 0x0))
#define lbl_1_data_43EA8__fzgx_offset_0 ((u8 *)(lbl_1_data_43EA8__fzgx_owner + 0x0))
#define lbl_1_data_43EB8__fzgx_offset_0 ((u8 *)(lbl_1_data_43EB8__fzgx_owner + 0x0))
#define lbl_1_data_43EC8__fzgx_offset_0 ((u8 *)(lbl_1_data_43EC8__fzgx_owner + 0x0))
#define lbl_1_data_43EE8__fzgx_offset_0 ((u8 *)(lbl_1_data_43EE8__fzgx_owner + 0x0))
#define lbl_1_data_43EF4__fzgx_offset_0 ((u8 *)(lbl_1_data_43EF4__fzgx_owner + 0x0))
#define lbl_1_data_43F08__fzgx_offset_0 ((u8 *)(lbl_1_data_43F08__fzgx_owner + 0x0))
#define lbl_1_data_43F18__fzgx_offset_0 ((u8 *)(lbl_1_data_43F18__fzgx_owner + 0x0))
#define lbl_1_data_43F2C__fzgx_offset_0 ((u8 *)(lbl_1_data_43F2C__fzgx_owner + 0x0))
#define lbl_1_data_43F38__fzgx_offset_0 ((u8 *)(lbl_1_data_43F38__fzgx_owner + 0x0))
#define lbl_1_data_43F4C__fzgx_offset_0 ((u8 *)(lbl_1_data_43F4C__fzgx_owner + 0x0))
#define lbl_1_data_43F54__fzgx_offset_0 ((u8 *)(lbl_1_data_43F54__fzgx_owner + 0x0))
#define lbl_1_data_43F64__fzgx_offset_0 ((u8 *)(lbl_1_data_43F64__fzgx_owner + 0x0))
#define lbl_1_data_43F74__fzgx_offset_0 ((u8 *)(lbl_1_data_43F74__fzgx_owner + 0x0))
#define lbl_1_data_43F84__fzgx_offset_0 ((u8 *)(lbl_1_data_43F84__fzgx_owner + 0x0))
#define lbl_1_data_43F90__fzgx_offset_0 ((u8 *)(lbl_1_data_43F90__fzgx_owner + 0x0))
#define lbl_1_data_43FA0__fzgx_offset_0 ((u8 *)(lbl_1_data_43FA0__fzgx_owner + 0x0))
#define lbl_1_data_43FB0__fzgx_offset_0 ((u8 *)(lbl_1_data_43FB0__fzgx_owner + 0x0))
#define lbl_1_data_43FC8__fzgx_offset_0 ((u8 *)(lbl_1_data_43FC8__fzgx_owner + 0x0))
#define lbl_1_data_43FD8__fzgx_offset_0 ((u8 *)(lbl_1_data_43FD8__fzgx_owner + 0x0))
#define lbl_1_data_43FEC__fzgx_offset_0 ((u8 *)(lbl_1_data_43FEC__fzgx_owner + 0x0))
#define lbl_1_data_43FF8__fzgx_offset_0 ((u8 *)(lbl_1_data_43FF8__fzgx_owner + 0x0))
#define lbl_1_data_44008__fzgx_offset_0 ((u8 *)(lbl_1_data_44008__fzgx_owner + 0x0))
#define lbl_1_data_44018__fzgx_offset_0 ((u8 *)(lbl_1_data_44018__fzgx_owner + 0x0))
#define lbl_1_data_44030__fzgx_offset_0 ((u8 *)(lbl_1_data_44030__fzgx_owner + 0x0))
#define lbl_1_data_44038__fzgx_offset_0 ((u8 *)(lbl_1_data_44038__fzgx_owner + 0x0))
#define lbl_1_data_44048__fzgx_offset_0 ((u8 *)(lbl_1_data_44048__fzgx_owner + 0x0))
#define lbl_1_data_44054__fzgx_offset_0 ((u8 *)(lbl_1_data_44054__fzgx_owner + 0x0))
#define lbl_1_data_44064__fzgx_offset_0 ((u8 *)(lbl_1_data_44064__fzgx_owner + 0x0))
#define lbl_1_data_44070__fzgx_offset_0 ((u8 *)(lbl_1_data_44070__fzgx_owner + 0x0))
#define lbl_1_data_44084__fzgx_offset_0 ((u8 *)(lbl_1_data_44084__fzgx_owner + 0x0))
#define lbl_1_data_44090__fzgx_offset_0 ((u8 *)(lbl_1_data_44090__fzgx_owner + 0x0))
#define lbl_1_data_440A4__fzgx_offset_0 ((u8 *)(lbl_1_data_440A4__fzgx_owner + 0x0))
#define lbl_1_data_440B0__fzgx_offset_0 ((u8 *)(lbl_1_data_440B0__fzgx_owner + 0x0))
#define lbl_1_data_440C0__fzgx_offset_0 ((u8 *)(lbl_1_data_440C0__fzgx_owner + 0x0))
#define lbl_1_data_440CC__fzgx_offset_0 ((u8 *)(lbl_1_data_440CC__fzgx_owner + 0x0))
#define lbl_1_data_440DC__fzgx_offset_0 ((u8 *)(lbl_1_data_440DC__fzgx_owner + 0x0))
#define lbl_1_data_440EC__fzgx_offset_0 ((u8 *)(lbl_1_data_440EC__fzgx_owner + 0x0))
#define lbl_1_data_44100__fzgx_offset_0 ((u8 *)(lbl_1_data_44100__fzgx_owner + 0x0))
#define lbl_1_data_4410C__fzgx_offset_0 ((u8 *)(lbl_1_data_4410C__fzgx_owner + 0x0))
#define lbl_1_data_44120__fzgx_offset_0 ((u8 *)(lbl_1_data_44120__fzgx_owner + 0x0))
#define lbl_1_data_4412C__fzgx_offset_0 ((u8 *)(lbl_1_data_4412C__fzgx_owner + 0x0))
#define lbl_1_data_44138__fzgx_offset_0 ((u8 *)(lbl_1_data_44138__fzgx_owner + 0x0))
#define lbl_1_data_44144__fzgx_offset_0 ((u8 *)(lbl_1_data_44144__fzgx_owner + 0x0))
#define lbl_1_data_44154__fzgx_offset_0 ((u8 *)(lbl_1_data_44154__fzgx_owner + 0x0))
#define lbl_1_data_44160__fzgx_offset_0 ((u8 *)(lbl_1_data_44160__fzgx_owner + 0x0))
#define lbl_1_data_44170__fzgx_offset_0 ((u8 *)(lbl_1_data_44170__fzgx_owner + 0x0))
#define lbl_1_data_4417C__fzgx_offset_0 ((u8 *)(lbl_1_data_4417C__fzgx_owner + 0x0))
#define lbl_1_data_4418C__fzgx_offset_0 ((u8 *)(lbl_1_data_4418C__fzgx_owner + 0x0))
#define lbl_1_data_4419C__fzgx_offset_0 ((u8 *)(lbl_1_data_4419C__fzgx_owner + 0x0))
#define lbl_1_data_441AC__fzgx_offset_0 ((u8 *)(lbl_1_data_441AC__fzgx_owner + 0x0))
#define lbl_1_data_441B8__fzgx_offset_0 ((u8 *)(lbl_1_data_441B8__fzgx_owner + 0x0))
#define lbl_1_data_441D0__fzgx_offset_0 ((u8 *)(lbl_1_data_441D0__fzgx_owner + 0x0))
#define lbl_1_data_441DC__fzgx_offset_0 ((u8 *)(lbl_1_data_441DC__fzgx_owner + 0x0))
#define lbl_1_data_441EC__fzgx_offset_0 ((u8 *)(lbl_1_data_441EC__fzgx_owner + 0x0))
#define lbl_1_data_441F8__fzgx_offset_0 ((u8 *)(lbl_1_data_441F8__fzgx_owner + 0x0))
#define lbl_1_data_4420C__fzgx_offset_0 ((u8 *)(lbl_1_data_4420C__fzgx_owner + 0x0))
#define lbl_1_data_44220__fzgx_offset_0 ((u8 *)(lbl_1_data_44220__fzgx_owner + 0x0))
#define lbl_1_data_4423C__fzgx_offset_0 ((u8 *)(lbl_1_data_4423C__fzgx_owner + 0x0))
#define lbl_1_data_44244__fzgx_offset_0 ((u8 *)(lbl_1_data_44244__fzgx_owner + 0x0))
#define lbl_1_data_44250__fzgx_offset_0 ((u8 *)(lbl_1_data_44250__fzgx_owner + 0x0))
#define lbl_1_data_44260__fzgx_offset_0 ((u8 *)(lbl_1_data_44260__fzgx_owner + 0x0))
#define lbl_1_data_44270__fzgx_offset_0 ((u8 *)(lbl_1_data_44270__fzgx_owner + 0x0))
#define lbl_1_data_4427C__fzgx_offset_0 ((u8 *)(lbl_1_data_4427C__fzgx_owner + 0x0))
#define lbl_1_data_44290__fzgx_offset_0 ((u8 *)(lbl_1_data_44290__fzgx_owner + 0x0))
#define lbl_1_data_4429C__fzgx_offset_0 ((u8 *)(lbl_1_data_4429C__fzgx_owner + 0x0))
#define lbl_1_data_442AC__fzgx_offset_0 ((u8 *)(lbl_1_data_442AC__fzgx_owner + 0x0))
#define lbl_1_data_442BC__fzgx_offset_0 ((u8 *)(lbl_1_data_442BC__fzgx_owner + 0x0))
#define lbl_1_data_442D0__fzgx_offset_0 ((u8 *)(lbl_1_data_442D0__fzgx_owner + 0x0))
#define lbl_1_data_442E0__fzgx_offset_0 ((u8 *)(lbl_1_data_442E0__fzgx_owner + 0x0))
#define lbl_1_data_442F4__fzgx_offset_0 ((u8 *)(lbl_1_data_442F4__fzgx_owner + 0x0))
#define lbl_1_data_44304__fzgx_offset_0 ((u8 *)(lbl_1_data_44304__fzgx_owner + 0x0))
#define lbl_1_data_4431C__fzgx_offset_0 ((u8 *)(lbl_1_data_4431C__fzgx_owner + 0x0))
#define lbl_1_data_44328__fzgx_offset_0 ((u8 *)(lbl_1_data_44328__fzgx_owner + 0x0))
#define lbl_1_data_4433C__fzgx_offset_0 ((u8 *)(lbl_1_data_4433C__fzgx_owner + 0x0))
#define lbl_1_data_4434C__fzgx_offset_0 ((u8 *)(lbl_1_data_4434C__fzgx_owner + 0x0))
#define lbl_1_data_44360__fzgx_offset_0 ((u8 *)(lbl_1_data_44360__fzgx_owner + 0x0))
#define lbl_1_data_4436C__fzgx_offset_0 ((u8 *)(lbl_1_data_4436C__fzgx_owner + 0x0))
#define lbl_1_data_44378__fzgx_offset_0 ((u8 *)(lbl_1_data_44378__fzgx_owner + 0x0))
#define lbl_1_data_44384__fzgx_offset_0 ((u8 *)(lbl_1_data_44384__fzgx_owner + 0x0))
#define lbl_1_data_44394__fzgx_offset_0 ((u8 *)(lbl_1_data_44394__fzgx_owner + 0x0))
#define lbl_1_data_443A4__fzgx_offset_0 ((u8 *)(lbl_1_data_443A4__fzgx_owner + 0x0))
#define lbl_1_data_443B8__fzgx_offset_0 ((u8 *)(lbl_1_data_443B8__fzgx_owner + 0x0))
#define lbl_1_data_443C8__fzgx_offset_0 ((u8 *)(lbl_1_data_443C8__fzgx_owner + 0x0))
#define lbl_1_data_443DC__fzgx_offset_0 ((u8 *)(lbl_1_data_443DC__fzgx_owner + 0x0))
#define lbl_1_data_443EC__fzgx_offset_0 ((u8 *)(lbl_1_data_443EC__fzgx_owner + 0x0))
#define lbl_1_data_44400__fzgx_offset_0 ((u8 *)(lbl_1_data_44400__fzgx_owner + 0x0))
#define lbl_1_data_44410__fzgx_offset_0 ((u8 *)(lbl_1_data_44410__fzgx_owner + 0x0))
#define lbl_1_data_44424__fzgx_offset_0 ((u8 *)(lbl_1_data_44424__fzgx_owner + 0x0))
#define lbl_1_data_44430__fzgx_offset_0 ((u8 *)(lbl_1_data_44430__fzgx_owner + 0x0))
#define lbl_1_data_44444__fzgx_offset_0 ((u8 *)(lbl_1_data_44444__fzgx_owner + 0x0))
#define lbl_1_data_44450__fzgx_offset_0 ((u8 *)(lbl_1_data_44450__fzgx_owner + 0x0))
#define lbl_1_data_4445C__fzgx_offset_0 ((u8 *)(lbl_1_data_4445C__fzgx_owner + 0x0))
#define lbl_1_data_44468__fzgx_offset_0 ((u8 *)(lbl_1_data_44468__fzgx_owner + 0x0))
#define lbl_1_data_44478__fzgx_offset_0 ((u8 *)(lbl_1_data_44478__fzgx_owner + 0x0))
#define lbl_1_data_4448C__fzgx_offset_0 ((u8 *)(lbl_1_data_4448C__fzgx_owner + 0x0))
#define lbl_1_data_444AC__fzgx_offset_0 ((u8 *)(lbl_1_data_444AC__fzgx_owner + 0x0))
#define lbl_1_data_444BC__fzgx_offset_0 ((u8 *)(lbl_1_data_444BC__fzgx_owner + 0x0))
#define lbl_1_data_444D0__fzgx_offset_0 ((u8 *)(lbl_1_data_444D0__fzgx_owner + 0x0))
#define lbl_1_data_444DC__fzgx_offset_0 ((u8 *)(lbl_1_data_444DC__fzgx_owner + 0x0))
#define lbl_1_data_444F0__fzgx_offset_0 ((u8 *)(lbl_1_data_444F0__fzgx_owner + 0x0))
#define lbl_1_data_444F8__fzgx_offset_0 ((u8 *)(lbl_1_data_444F8__fzgx_owner + 0x0))
#define lbl_1_data_44504__fzgx_offset_0 ((u8 *)(lbl_1_data_44504__fzgx_owner + 0x0))
#define lbl_1_data_44510__fzgx_offset_0 ((u8 *)(lbl_1_data_44510__fzgx_owner + 0x0))
#define lbl_1_data_44520__fzgx_offset_0 ((u8 *)(lbl_1_data_44520__fzgx_owner + 0x0))
#define lbl_1_data_4452C__fzgx_offset_0 ((u8 *)(lbl_1_data_4452C__fzgx_owner + 0x0))
#define lbl_1_data_4453C__fzgx_offset_0 ((u8 *)(lbl_1_data_4453C__fzgx_owner + 0x0))
#define lbl_1_data_44548__fzgx_offset_0 ((u8 *)(lbl_1_data_44548__fzgx_owner + 0x0))
#define lbl_1_data_44558__fzgx_offset_0 ((u8 *)(lbl_1_data_44558__fzgx_owner + 0x0))
#define lbl_1_data_44568__fzgx_offset_0 ((u8 *)(lbl_1_data_44568__fzgx_owner + 0x0))
#define lbl_1_data_4457C__fzgx_offset_0 ((u8 *)(lbl_1_data_4457C__fzgx_owner + 0x0))
#define lbl_1_data_4458C__fzgx_offset_0 ((u8 *)(lbl_1_data_4458C__fzgx_owner + 0x0))
#define lbl_1_data_445A8__fzgx_offset_0 ((u8 *)(lbl_1_data_445A8__fzgx_owner + 0x0))
#define lbl_1_data_445B8__fzgx_offset_0 ((u8 *)(lbl_1_data_445B8__fzgx_owner + 0x0))
#define lbl_1_data_445CC__fzgx_offset_0 ((u8 *)(lbl_1_data_445CC__fzgx_owner + 0x0))
#define lbl_1_data_445D8__fzgx_offset_0 ((u8 *)(lbl_1_data_445D8__fzgx_owner + 0x0))
#define lbl_1_data_445E8__fzgx_offset_0 ((u8 *)(lbl_1_data_445E8__fzgx_owner + 0x0))
#define lbl_1_data_445F4__fzgx_offset_0 ((u8 *)(lbl_1_data_445F4__fzgx_owner + 0x0))
#define lbl_1_data_44608__fzgx_offset_0 ((u8 *)(lbl_1_data_44608__fzgx_owner + 0x0))
#define lbl_1_data_44614__fzgx_offset_0 ((u8 *)(lbl_1_data_44614__fzgx_owner + 0x0))
#define lbl_1_data_44624__fzgx_offset_0 ((u8 *)(lbl_1_data_44624__fzgx_owner + 0x0))
#define lbl_1_data_44630__fzgx_offset_0 ((u8 *)(lbl_1_data_44630__fzgx_owner + 0x0))
#define lbl_1_data_44640__fzgx_offset_0 ((u8 *)(lbl_1_data_44640__fzgx_owner + 0x0))
#define lbl_1_data_44650__fzgx_offset_0 ((u8 *)(lbl_1_data_44650__fzgx_owner + 0x0))
#define lbl_1_data_44664__fzgx_offset_0 ((u8 *)(lbl_1_data_44664__fzgx_owner + 0x0))
#define lbl_1_data_44670__fzgx_offset_0 ((u8 *)(lbl_1_data_44670__fzgx_owner + 0x0))
#define lbl_1_data_44684__fzgx_offset_0 ((u8 *)(lbl_1_data_44684__fzgx_owner + 0x0))
#define lbl_1_data_44690__fzgx_offset_0 ((u8 *)(lbl_1_data_44690__fzgx_owner + 0x0))
#define lbl_1_data_446A0__fzgx_offset_0 ((u8 *)(lbl_1_data_446A0__fzgx_owner + 0x0))
#define lbl_1_data_446B0__fzgx_offset_0 ((u8 *)(lbl_1_data_446B0__fzgx_owner + 0x0))
#define lbl_1_data_446C8__fzgx_offset_0 ((u8 *)(lbl_1_data_446C8__fzgx_owner + 0x0))
#define lbl_1_data_446D8__fzgx_offset_0 ((u8 *)(lbl_1_data_446D8__fzgx_owner + 0x0))
#define lbl_1_data_446EC__fzgx_offset_0 ((u8 *)(lbl_1_data_446EC__fzgx_owner + 0x0))
#define lbl_1_data_446F8__fzgx_offset_0 ((u8 *)(lbl_1_data_446F8__fzgx_owner + 0x0))
#define lbl_1_data_44708__fzgx_offset_0 ((u8 *)(lbl_1_data_44708__fzgx_owner + 0x0))
#define lbl_1_data_44714__fzgx_offset_0 ((u8 *)(lbl_1_data_44714__fzgx_owner + 0x0))
#define lbl_1_data_44728__fzgx_offset_0 ((u8 *)(lbl_1_data_44728__fzgx_owner + 0x0))
#define lbl_1_data_44738__fzgx_offset_0 ((u8 *)(lbl_1_data_44738__fzgx_owner + 0x0))
#define lbl_1_data_44750__fzgx_offset_0 ((u8 *)(lbl_1_data_44750__fzgx_owner + 0x0))
#define lbl_1_data_4475C__fzgx_offset_0 ((u8 *)(lbl_1_data_4475C__fzgx_owner + 0x0))
#define lbl_1_data_4476C__fzgx_offset_0 ((u8 *)(lbl_1_data_4476C__fzgx_owner + 0x0))
#define lbl_1_data_44778__fzgx_offset_0 ((u8 *)(lbl_1_data_44778__fzgx_owner + 0x0))
#define lbl_1_data_44788__fzgx_offset_0 ((u8 *)(lbl_1_data_44788__fzgx_owner + 0x0))
#define lbl_1_data_44794__fzgx_offset_0 ((u8 *)(lbl_1_data_44794__fzgx_owner + 0x0))
#define lbl_1_data_447A8__fzgx_offset_0 ((u8 *)(lbl_1_data_447A8__fzgx_owner + 0x0))
#define lbl_1_data_447B0__fzgx_offset_0 ((u8 *)(lbl_1_data_447B0__fzgx_owner + 0x0))
#define lbl_1_data_447BC__fzgx_offset_0 ((u8 *)(lbl_1_data_447BC__fzgx_owner + 0x0))
#define lbl_1_data_447C8__fzgx_offset_0 ((u8 *)(lbl_1_data_447C8__fzgx_owner + 0x0))
#define lbl_1_data_447DC__fzgx_offset_0 ((u8 *)(lbl_1_data_447DC__fzgx_owner + 0x0))
#define lbl_1_data_447E8__fzgx_offset_0 ((u8 *)(lbl_1_data_447E8__fzgx_owner + 0x0))
#define lbl_1_data_447FC__fzgx_offset_0 ((u8 *)(lbl_1_data_447FC__fzgx_owner + 0x0))
#define lbl_1_data_44808__fzgx_offset_0 ((u8 *)(lbl_1_data_44808__fzgx_owner + 0x0))
#endif
extern struct Names lbl_1_rodata_CE10;
extern s16 fn_1_3F0C8(void);
extern void fn_1_1507C4(Fn183D28Vec3 *pos, Fn183D28Vec3 *vel);
extern s32 fn_1_58C4(void);
extern void fn_1_5948(u32 arg0);
extern s16 camera_get_mode(void);
extern void fn_1_627C(s32 index);
extern uptr fn_1_8627C(s32 index);
extern u8 lbl_1_bss_718E0[];
extern u32 fn_1_155F7C(void);
#include "rel/main_rel/data/lbl_1_rodata_A894.h"
extern void *fn_1_36AD0(void);
extern void *fn_1_14F6F8(s16 arg0, s16 arg1, s16 arg2, DispEntry *out);
extern void lbl_8006E1B0(Fn183D28Vec3 *, Fn183D28Vec3 *);
extern s32 fn_1_54E34(void *arg0, f32 arg1);
extern f32 fn_1_A71AC(void);
extern s16 fn_1_58E3C(void *source);
extern u32 lbl_8006DCA4(void);
extern u32 lbl_8006D5F0(void *, void *, f32);
extern void *memset(void *, int, size_t);
extern void fn_1_1030D4(void *entry, void *arg);
extern f32 lbl_8006D188(s32 value);

/* fzgx:begin fn_1_14F344 */
typedef struct {
    u8 unk0[2];
    s16 value;
    u8 unk4[12];
} fn_1_14F344_Entry;

typedef struct {
    fn_1_14F344_Entry entries[75];
} fn_1_14F344_Table;

s16 fn_1_14F344(s16 index) {
    fn_1_14F344_Table table;

    table = *(fn_1_14F344_Table *)lbl_1_rodata_C6E8;
    return FZGX_BE16S_FIELD(table.entries[index].value);
}
/* fzgx:end fn_1_14F344 */

/* fzgx:begin fn_1_14F38C */
typedef struct {
    u8 unk0[2];
    s16 unk2;
    u8 unk4[6];
    u32 flags;
    s16 value;
} fn_1_14F38C_StaticDisp;


static inline s16 find_index(s16 value, s16 table) {
    s16 index;

    for (index = 0; index < fn_1_14F01C(table); index++) {
        if (value == fn_1_14F090(table, index)) {
            return index;
        }
    }
    return -1;
}

void fn_1_14F38C(fn_1_14F38C_StaticDisp *disp, u8 *table) {
    s16 j;
    s16 value;
    u8 *p;
    u8 *cur;
    s16 i;

    if (disp->unk2 > 0x28) {
        p = table;
        cur = (u8 *)disp;
        for (i = 0; i < 3u; i++) {
            *(s16 *)(cur + 0x10) = p[0x81a4];
            value = *(s16 *)(cur + 0x10);
            j = find_index(value, i);
            if (j == -1) {
                *(s16 *)(cur + 0x10) = fn_1_14F090(i, 0);
            }
            p += 8;
            cur += 2;
        }
        disp->flags |= 0x04000000;
    }
}
/* fzgx:end fn_1_14F38C */

/* fzgx:begin fn_1_14F46C */
typedef struct {
    char *entries[75];
} StaticDisplayStrings;

typedef struct {
    u8 unk0[8];
    u32 flags;
} DisplayState;

void fn_1_14F46C(DisplayState *state, void *unused) {
    StaticDisplayStrings strings;
    char buffer0[32];
    char buffer1[32];
    char buffer2[32];
    char *data;
    s16 entry;
    s16 i;
    s16 j;

    data = (((char *)&lbl_1_data_43E78));
    strings = *(StaticDisplayStrings *)&lbl_1_rodata_CB98;

    entry = 0;
    while ((u32)entry < 3) {
        s16 index;
        char *string;
        s16 i;

        index = ((s16 *)state)[entry];
        string = strings.entries[index];
        i = 0;
        while (i < strlen(string)) {
            u8 *p = (u8 *)strings.entries[index];
            int c = p[i];
            if (c == -1) {
                c = -1;
            } else {
                c = lbl_8015B200[c];
            }
            p[i] = c;
            i++;
        }

        sprintf(buffer1, (const char *)FZGX_DATA_STR(data, 0x2510, lbl_1_data_46330, 0xc), strings.entries[index]);
        fn_1_465D0(buffer1, 1);

        j = 0;
        while (j < 4) {
            if (state->flags & (1 << j)) {
                if (j == 0) {
                    sprintf(buffer0, FZGX_DATA_STR(data, 0x1338, lbl_1_data_451A8, 0x8), strings.entries[index]);
                } else {
                    sprintf(buffer0, (const char *)FZGX_DATA_STR(data, 0x1348, lbl_1_data_451A8, 0x18), strings.entries[index], j + 1);
                }
                fn_1_465D0(buffer0, 1);
            }
            j++;
        }

        sprintf(buffer2, (const char *)FZGX_DATA_STR(data, 0x135c, lbl_1_data_451A8, 0x2c), strings.entries[index]);
        fn_1_465D0(buffer2, 1);
        entry++;
    }
}
/* fzgx:end fn_1_14F46C */
