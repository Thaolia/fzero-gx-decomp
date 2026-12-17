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

/* fzgx:begin fn_1_14A028 */
typedef struct {
    u32 unk_0;
#ifdef __MWERKS__
    u8 pal_gap_4[0x10]; /* PAL's record has 0x10 more bytes than the USA layout the host header declares */
#endif
    u8 unk_4;
    u8 unk_5;
    u8 pad_6[6];
    u8 unk_C;
    u8 pad_D[3];
    u32 unk_10;
    u8 unk_14;
} fn_1_14A028_Obj518;

void fn_1_14A028(void) {
    u32 fzgx_value;
    fn_1_14A028_Obj518 *s = (fn_1_14A028_Obj518 *)&lbl_1_bss_8E518;
    int flag = 1;
    u8 tmp_ra2;

    if ((lbl_1_bss_3C30.unk_0 & 0x8) == 0 && (((((0x1000 & lbl_1_bss_3C30.unk_0))) != ((0))))) {
        if ((((lbl_1_bss_38200) != ((0))))) {
            flag = 0;
        } else {
            int n = lbl_1_bss_3C30.unk_8;
            int i = 0;

            while (n > 0) {
                if (lbl_1_bss_50EC[i] != 0) {
                    flag = 0;
                    break;
                }
                i++;
                n--;
            }
        }

        tmp_ra2 = s->unk_C;

        if ((((tmp_ra2) != s->unk_5))) {
            if ((((tmp_ra2) != ((0xFF))))) {
                lbl_1_data_42B94[tmp_ra2].unk_8();
            }

            tmp_ra2 = s->unk_5;
            fzgx_value = lbl_801A66A4;
            s->unk_C = tmp_ra2;
            s->unk_10 = fzgx_value;
            lbl_1_data_42B94[tmp_ra2].unk_0(lbl_1_data_42B94, lbl_801A66A4);
        }

        fn_1_14A1AC(s->unk_5);

        if ((((flag) != ((0))))) {
            lbl_1_data_42B94[s->unk_5].unk_4();
            if (((0) != (((lbl_1_bss_9F8[0].unk_8 >> 4) & 1)))) {
                s->unk_14 ^= 1;
            }
        }
    }
}
/* fzgx:end fn_1_14A028 */

/* fzgx:begin fn_1_14A9CC */
// fn_1_14A9CC: empty in retail (single blr).
void fn_1_14A9CC(void) {
}
/* fzgx:end fn_1_14A9CC */

/* fzgx:begin fn_1_14A9D0 */
typedef double f64;

#pragma section code_type ".fzgxpool"
static const u32 fn_1_14A9D0_fzgx_pool_table1[95] = {0x82A082A2, 0x82A482A6, 0x82A882A9, 0x82AB82AD, 0x82AF82B1, 0x82B382B5, 0x82B782B9, 0x82BB82BD, 0x82BF82C2, 0x82C482C6, 0x82C882C9, 0x82CA82CB, 0x82CC82CD, 0x82D082D3, 0x82D682D9, 0x82DC82DD, 0x82DE82DF, 0x82E082E2, 0x82E482E6, 0x82E782E8, 0x82E982EA, 0x82EB82ED, 0x82EE82EF, 0x82F082F1, 0x82A482AA, 0x82AC82AE, 0x82B082B2, 0x82B482B6, 0x82B882BA, 0x82BC82BE, 0x82C082C3, 0x82C582C7, 0x82CE82D1, 0x82D482D7, 0x82DA82CF, 0x82D282D5, 0x82D882DB, 0x829F82A1, 0x82A382A5, 0x82A782C1, 0x82E182E3, 0x82E582EC, 0x00000000, 0x83418343, 0x83458347, 0x8349834A, 0x834C834E, 0x83508352, 0x83548356, 0x8358835A, 0x835C835E, 0x83608363, 0x83658367, 0x8369836A, 0x836B836C, 0x836D836E, 0x83718374, 0x8377837A, 0x837D837E, 0x83808381, 0x83828384, 0x83868388, 0x8389838A, 0x838B838C, 0x838D838F, 0x83908391, 0x83928393, 0x8394834B, 0x834D834F, 0x83518353, 0x83558357, 0x8359835B, 0x835D835F, 0x83618364, 0x83668368, 0x836F8372, 0x83758378, 0x837B8370, 0x83738376, 0x8379837C, 0x83408342, 0x83448346, 0x83488362, 0x83838385, 0x8387838E, 0x00000000, 0x81968196, 0x81960000, 0x83478374, 0x835B838D, 0x00000000, 0x8265817C, 0x82798264, 0x8271826E, 0x00000000}; /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_14A9D0_fzgx_pool_keep1(void) { const u32 *volatile cp; cp = fn_1_14A9D0_fzgx_pool_table1; } /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_14A9D0_fzgx_pool_prime2(void) {
volatile f32 s; volatile f64 d; /* fzgx-allow: S2 pool primer sinks */
s = 0.0f;
d = 4503599627370496.0;
d = 4503601774854144.0;
s = 0.20000000298023224f;
s = 0.10000000149011612f;
s = 0.05999999865889549f;
s = 0.014999999664723873f;
s = -0.10000000149011612f;
s = 0.05000000074505806f;
s = -0.05000000074505806f;
}
static const u32 fn_1_14A9D0_fzgx_pool_table3[1] = {0x00000000}; /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_14A9D0_fzgx_pool_keep3(void) { const u32 *volatile cp; cp = fn_1_14A9D0_fzgx_pool_table3; } /* fzgx-allow: S2 pool primer sink */
#pragma section code_type ".text"
struct fn_1_14A9D0_lbl_1_bss_8E518 {
#ifdef __MWERKS__
u8 pad_0[0x4 + 0x10]; /* PAL's record has 0x10 more bytes than the USA layout the host header declares */
#else
u8 pad_0[0x4];
#endif
u8 unk_4;
u8 pad_5[0xB];
u32 unk_10;
u8 pad_14[0x4];
f32 unk_18;
f32 unk_1C;
s32 unk_20;
s32 unk_24;
u8 pad_28[0x8];
u8 unk_30;
u8 pad_31[0x3];
f32 unk_34;
u8 unk_38;
u8 pad_39[0x3];
u32 unk_3C;
};

static const u8 fn_1_14A9CC__fzgx_pool_fzgx_unused_rodata_9828[172] = {0x82,0xA0,0x82,0xA2,0x82,0xA4,0x82,0xA6,0x82,0xA8,0x82,0xA9,0x82,0xAB,0x82,0xAD,0x82,0xAF,0x82,0xB1,0x82,0xB3,0x82,0xB5,0x82,0xB7,0x82,0xB9,0x82,0xBB,0x82,0xBD,0x82,0xBF,0x82,0xC2,0x82,0xC4,0x82,0xC6,0x82,0xC8,0x82,0xC9,0x82,0xCA,0x82,0xCB,0x82,0xCC,0x82,0xCD,0x82,0xD0,0x82,0xD3,0x82,0xD6,0x82,0xD9,0x82,0xDC,0x82,0xDD,0x82,0xDE,0x82,0xDF,0x82,0xE0,0x82,0xE2,0x82,0xE4,0x82,0xE6,0x82,0xE7,0x82,0xE8,0x82,0xE9,0x82,0xEA,0x82,0xEB,0x82,0xED,0x82,0xEE,0x82,0xEF,0x82,0xF0,0x82,0xF1,0x82,0xA4,0x82,0xAA,0x82,0xAC,0x82,0xAE,0x82,0xB0,0x82,0xB2,0x82,0xB4,0x82,0xB6,0x82,0xB8,0x82,0xBA,0x82,0xBC,0x82,0xBE,0x82,0xC0,0x82,0xC3,0x82,0xC5,0x82,0xC7,0x82,0xCE,0x82,0xD1,0x82,0xD4,0x82,0xD7,0x82,0xDA,0x82,0xCF,0x82,0xD2,0x82,0xD5,0x82,0xD8,0x82,0xDB,0x82,0x9F,0x82,0xA1,0x82,0xA3,0x82,0xA5,0x82,0xA7,0x82,0xC1,0x82,0xE1,0x82,0xE3,0x82,0xE5,0x82,0xEC,0x00,0x00,0x00,0x00};
const u8 fn_1_14A9CC__fzgx_pool_lbl_1_rodata_98D4[208] = {0x83,0x41,0x83,0x43,0x83,0x45,0x83,0x47,0x83,0x49,0x83,0x4A,0x83,0x4C,0x83,0x4E,0x83,0x50,0x83,0x52,0x83,0x54,0x83,0x56,0x83,0x58,0x83,0x5A,0x83,0x5C,0x83,0x5E,0x83,0x60,0x83,0x63,0x83,0x65,0x83,0x67,0x83,0x69,0x83,0x6A,0x83,0x6B,0x83,0x6C,0x83,0x6D,0x83,0x6E,0x83,0x71,0x83,0x74,0x83,0x77,0x83,0x7A,0x83,0x7D,0x83,0x7E,0x83,0x80,0x83,0x81,0x83,0x82,0x83,0x84,0x83,0x86,0x83,0x88,0x83,0x89,0x83,0x8A,0x83,0x8B,0x83,0x8C,0x83,0x8D,0x83,0x8F,0x83,0x90,0x83,0x91,0x83,0x92,0x83,0x93,0x83,0x94,0x83,0x4B,0x83,0x4D,0x83,0x4F,0x83,0x51,0x83,0x53,0x83,0x55,0x83,0x57,0x83,0x59,0x83,0x5B,0x83,0x5D,0x83,0x5F,0x83,0x61,0x83,0x64,0x83,0x66,0x83,0x68,0x83,0x6F,0x83,0x72,0x83,0x75,0x83,0x78,0x83,0x7B,0x83,0x70,0x83,0x73,0x83,0x76,0x83,0x79,0x83,0x7C,0x83,0x40,0x83,0x42,0x83,0x44,0x83,0x46,0x83,0x48,0x83,0x62,0x83,0x83,0x83,0x85,0x83,0x87,0x83,0x8E,0x00,0x00,0x00,0x00,0x81,0x96,0x81,0x96,0x81,0x96,0x00,0x00,0x83,0x47,0x83,0x74,0x83,0x5B,0x83,0x8D,0x00,0x00,0x00,0x00,0x82,0x65,0x81,0x7C,0x82,0x79,0x82,0x64,0x82,0x71,0x82,0x6E,0x00,0x00,0x00,0x00};
const f32 fn_1_14A9CC__fzgx_pool_lbl_1_rodata_99A4 = 0.0f;
const u8 fn_1_14A9CC__fzgx_pool_lbl_1_rodata_99A8[8] = {0x43,0x30,0x00,0x00,0x00,0x00,0x00,0x00};
const f64 fn_1_14A9CC__fzgx_pool_lbl_1_rodata_99B0 = 4503601774854144.0;
const f32 fn_1_14A9CC__fzgx_pool_lbl_1_rodata_99B0__fzgx_offset_8 = 0.200000003f;
const f32 fn_1_14A9CC__fzgx_pool_lbl_1_rodata_99B0__fzgx_offset_C = 0.100000001f;
const f32 fn_1_14A9CC__fzgx_pool_lbl_1_rodata_99B0__fzgx_offset_10 = 0.0599999987f;
const f32 fn_1_14A9CC__fzgx_pool_lbl_1_rodata_99B0__fzgx_offset_14 = 0.0149999997f;
const f32 fn_1_14A9CC__fzgx_pool_lbl_1_rodata_99B0__fzgx_offset_18 = -0.100000001f;
const f32 fn_1_14A9CC__fzgx_pool_lbl_1_rodata_99B0__fzgx_offset_1C = 0.0500000007f;
const f32 fn_1_14A9CC__fzgx_pool_lbl_1_rodata_99B0__fzgx_offset_20 = -0.0500000007f;
const u8 fn_1_14A9CC__fzgx_pool_lbl_1_rodata_99B0__fzgx_offset_24[4] = {0x00,0x00,0x00,0x00};
/* 1 when x is within eps of n */
/* cursor count that fits on the page */
typedef struct lbl_1_bss_9F8_t {
    u8 pad_0[0x10];
    u16 unk_10;
    u16 unk_12;
    u8 pad_14[0x3c];
} lbl_1_bss_9F8_t;

/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
#ifdef __MWERKS__
lbl_1_bss_9F8_t fn_1_14A9CC__fzgx_obj_lbl_1_bss_9F8;
u32 fn_1_14A9CC__fzgx_obj_lbl_1_bss_A48[16];
u32 fn_1_14A9CC__fzgx_obj_lbl_1_bss_A88[6];
u32 fn_1_14A9CC__fzgx_obj_lbl_1_bss_AA0[84];
#else
FZGX_OWNER(lbl_1_bss_9F8);
#define fn_1_14A9CC__fzgx_obj_lbl_1_bss_9F8 (*(lbl_1_bss_9F8_t *)(lbl_1_bss_9F8__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_A48);
#define fn_1_14A9CC__fzgx_obj_lbl_1_bss_A48 (*(u32 (*)[16])(lbl_1_bss_A48__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_A88);
#define fn_1_14A9CC__fzgx_obj_lbl_1_bss_A88 (*(u32 (*)[6])(lbl_1_bss_A88__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_AA0);
#define fn_1_14A9CC__fzgx_obj_lbl_1_bss_AA0 (*(u32 (*)[84])(lbl_1_bss_AA0__fzgx_owner + 0x0))
#endif
u32 lbl_1_bss_BF0[32];
#ifdef __MWERKS__
u32 fn_1_14A9CC__fzgx_obj_lbl_1_bss_C70[20];
#else
FZGX_OWNER(lbl_1_bss_C70);
#define fn_1_14A9CC__fzgx_obj_lbl_1_bss_C70 (*(u32 (*)[20])(lbl_1_bss_C70__fzgx_owner + 0x0))
#endif

#pragma section code_type ".fzgxpool"
static void fn_1_14A9D0_fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fn_1_14A9CC__fzgx_obj_lbl_1_bss_9F8;
    s = *(u8 *)&fn_1_14A9CC__fzgx_obj_lbl_1_bss_A48;
    s = *(u8 *)&fn_1_14A9CC__fzgx_obj_lbl_1_bss_A88;
    s = *(u8 *)&fn_1_14A9CC__fzgx_obj_lbl_1_bss_AA0;
    s = *(u8 *)&lbl_1_bss_BF0;
    s = *(u8 *)&fn_1_14A9CC__fzgx_obj_lbl_1_bss_C70;
}
#pragma section code_type ".text"

#pragma opt_dead_assignments off
void fn_1_14A9D0(u8 arg0, s32 arg1, u32 arg2, u32 arg3, s32 arg4, s32 arg5) {
struct fn_1_14A9D0_lbl_1_bss_8E518 *p;
f32 *pos;
s32 *target;
s32 n;
u32 elapsed;
f32 x;
struct { f32 value; } cur;
struct { f32 value; } lo;
f32 k;
f32 step;
f32 delta;
s32 near;
p = &(*((struct fn_1_14A9D0_lbl_1_bss_8E518 *)&lbl_1_bss_8E518));
p->unk_38 = arg0;
p->unk_3C = arg3;
if (arg5 != 0) {
pos = &p->unk_1C;
target = &p->unk_24;
} else {
pos = &p->unk_18;
target = &p->unk_20;
}
if ((lbl_801A66A4 - p->unk_10) > arg3) {
if (((fn_1_14A9CC__fzgx_obj_lbl_1_bss_9F8.unk_10 >> 3) & 1) || ((fn_1_14A9CC__fzgx_obj_lbl_1_bss_9F8.unk_12 >> 3) & 1)) {
n = *target;
if (n > 0) {
*target = n - 1;
fn_1_A2D84(0xA9010400U);
}
} else if (((fn_1_14A9CC__fzgx_obj_lbl_1_bss_9F8.unk_10 >> 2) & 1) || ((fn_1_14A9CC__fzgx_obj_lbl_1_bss_9F8.unk_12 >> 2) & 1)) {
n = *target;
if (n < (p->unk_38 - p->unk_30)) {
*target = n + 1;
fn_1_A2D84(0xA9010400U);
}
}
}
elapsed = lbl_801A66A4 - p->unk_10;
if (elapsed > arg2) {
if (elapsed >= p->unk_3C) {
cur.value = *pos;
lo.value = 0.0f;
delta = 0.2f * ((f32)*target - cur.value);
*pos = cur.value + delta;
*pos = (((*pos) < (lo.value)) ? (lo.value) : (((*pos) > (((f32)((p)->unk_38 - (p)->unk_30)))) ? (((f32)((p)->unk_38 - (p)->unk_30))) : (*pos))) ;
n = *target;
x = *pos;
near = ((x > (n) + (0.1f)) ? 0 : ((x < (n) - (0.1f)) ? 0 : 1)) ;
if (near != 0) {
*pos = (f32)n;
}
goto done; /* Retail's settled interpolation path skips the scrolling update below. */
} else if (arg1 != 0) {
if (p->unk_4 != 0) {
k = 0.06f;
} else {
k = 0.015f;
}
step = k * ((f32)*target - *pos);
if (step < 0.0f) {
if (step > -0.1f) {
step = -0.1f;
}
} else if (step < 0.1f) {
step = 0.1f;
}
*pos += step;
} else {
n = *target;
x = *pos;
if (n > x) {
x += 0.05f;
*pos = (((x) < ((f32)n)) ? (x) : ((f32)n)) ;
} else if (n < x) {
x += -0.05f;
*pos = (((x) > ((f32)n)) ? (x) : ((f32)n)) ;
}
}
x = *pos;
*pos = (((x) < (0.0f)) ? (0.0f) : (((x) > (((f32)((p)->unk_38 - (p)->unk_30)))) ? (((f32)((p)->unk_38 - (p)->unk_30))) : (x))) ;
if ((s32)p->unk_34 != (s32)*pos) {
fn_1_A2D84(0xA9010500U);
}
p->unk_34 = *pos;
n = *target;
x = *pos;
near = ((x > (n) + (0.1f)) ? 0 : ((x < (n) - (0.1f)) ? 0 : 1)) ;
if (near != 0) {
*pos = (f32)n;
elapsed = (*(u32 volatile *)&p->unk_3C) /* Retail reloads this field. */;
p->unk_10 = (*(volatile u32 *)&lbl_801A66A4) - elapsed;
}
}
done:
if (arg4 != 0) {
return;
}
}
#pragma opt_dead_assignments reset
/* fzgx:end fn_1_14A9D0 */

/* fzgx:begin fn_1_14AE94 */
void fn_1_14AE94(void) {
    if ((s32)lbl_1_bss_8E540 != 0) {
        lbl_1_bss_8E528 = lbl_801A66A4 - 0xbe;
    }
    if ((s32)lbl_1_bss_8E540 == 0) {
        lbl_1_bss_8E540 = 1;
    }
}
/* fzgx:end fn_1_14AE94 */

/* fzgx:begin fn_1_14AED4 */
/* file-scope objects of the retail TU (from a matched sibling), in retail order: MWCC addresses them off one section base */
#ifdef __MWERKS__
u32 fn_1_14AE94__fzgx_obj_lbl_1_bss_8E518;
u8 fn_1_14AE94__pal_gap_8E51C[0x10];
u8 fn_1_14AE94__lbl_1_bss_8E518__fzgx_offset_4;
u8 fn_1_14AE94__fzgx_obj_lbl_1_bss_8E51D;
#else
#define fn_1_14AE94__fzgx_obj_lbl_1_bss_8E518 (*(u32 *)&lbl_1_bss_8E518.unk_8E518)
#define fn_1_14AE94__lbl_1_bss_8E518__fzgx_offset_4 (*(u8 *)&lbl_1_bss_8E518.unk_8E51C)
#define fn_1_14AE94__fzgx_obj_lbl_1_bss_8E51D (*(u8 *)&lbl_1_bss_8E518.unk_8E51D)
#endif
u16 fn_1_14AE94__fzgx_pool_lbl_1_bss_8E518_gap_8E51E;
#ifdef __MWERKS__
u32 fn_1_14AE94__fzgx_obj_lbl_1_bss_8E520;
u8 fn_1_14AE94__fzgx_obj_lbl_1_bss_8E524;
#else
#define fn_1_14AE94__fzgx_obj_lbl_1_bss_8E520 (*(u32 *)&lbl_1_bss_8E518.unk_8E520)
#define fn_1_14AE94__fzgx_obj_lbl_1_bss_8E524 (*(u8 *)&lbl_1_bss_8E518.unk_8E524)
#endif
u8 fn_1_14AE94__fzgx_pool_lbl_1_bss_8E518_gap_8E525;
u16 fn_1_14AE94__fzgx_pool_lbl_1_bss_8E518_gap_8E525_fill_8E526;
#ifdef __MWERKS__
u32 fn_1_14AE94__fzgx_obj_lbl_1_bss_8E528;
u8 fn_1_14AE94__fzgx_obj_lbl_1_bss_8E52C;
#else
#define fn_1_14AE94__fzgx_obj_lbl_1_bss_8E528 (*(u32 *)&lbl_1_bss_8E518.unk_8E528)
#define fn_1_14AE94__fzgx_obj_lbl_1_bss_8E52C (*(u8 *)&lbl_1_bss_8E518.unk_8E52C)
#endif
u8 fn_1_14AE94__fzgx_pool_lbl_1_bss_8E518_gap_8E52D;
u16 fn_1_14AE94__fzgx_pool_lbl_1_bss_8E518_gap_8E52D_fill_8E52E;
#ifdef __MWERKS__
f32 lbl_1_bss_8E530;
#else
#define lbl_1_bss_8E530 (lbl_1_bss_8E518.unk_8E530)
#endif
#ifdef __MWERKS__
f32 lbl_1_bss_8E534;
#else
#define lbl_1_bss_8E534 (lbl_1_bss_8E518.unk_8E534)
#endif
#ifdef __MWERKS__
s32 lbl_1_bss_8E538;
#else
#define lbl_1_bss_8E538 (lbl_1_bss_8E518.unk_8E538)
#endif
#ifdef __MWERKS__
s32 lbl_1_bss_8E53C;
#else
#define lbl_1_bss_8E53C (lbl_1_bss_8E518.unk_8E53C)
#endif
#ifdef __MWERKS__
s32 fn_1_14AE94__fzgx_obj_lbl_1_bss_8E540;
s32 fn_1_14AE94__fzgx_obj_lbl_1_bss_8E544;
u8 fn_1_14AE94__fzgx_obj_lbl_1_bss_8E548;
u8 fn_1_14AE94__lbl_1_bss_8E548__fzgx_offset_1;
u16 fn_1_14AE94__lbl_1_bss_8E548__fzgx_offset_2;
u32 fn_1_14AE94__lbl_1_bss_8E548__fzgx_offset_4;
#else
#define fn_1_14AE94__fzgx_obj_lbl_1_bss_8E540 (*(s32 *)&lbl_1_bss_8E518.unk_8E540)
#define fn_1_14AE94__fzgx_obj_lbl_1_bss_8E544 (*(s32 *)&lbl_1_bss_8E518.unk_8E544)
#define fn_1_14AE94__fzgx_obj_lbl_1_bss_8E548 (*(u8 *)&lbl_1_bss_8E518.unk_8E548)
#define fn_1_14AE94__lbl_1_bss_8E548__fzgx_offset_1 (*(u8 *)&lbl_1_bss_8E518.unk_8E549)
#define fn_1_14AE94__lbl_1_bss_8E548__fzgx_offset_2 (*(u16 *)&lbl_1_bss_8E518.unk_8E54A)
#define fn_1_14AE94__lbl_1_bss_8E548__fzgx_offset_4 (*(u32 *)&lbl_1_bss_8E518.unk_8E54C)
#endif
#ifdef __MWERKS__
u8 lbl_1_bss_8E550;
#else
#define lbl_1_bss_8E550 (lbl_1_bss_8E518.unk_8E550)
#endif
u8 fn_1_14AE94__fzgx_pool_lbl_1_bss_8E518_gap_8E551;
u16 fn_1_14AE94__fzgx_pool_lbl_1_bss_8E518_gap_8E551_fill_8E552;
#ifdef __MWERKS__
u32 lbl_1_bss_8E554;
#else
#define lbl_1_bss_8E554 (lbl_1_bss_8E518.unk_8E554)
#endif
#ifdef __MWERKS__
u8 fn_1_14AE94__lbl_1_bss_8E554__fzgx_offset_4;
u8 fn_1_14AE94__fzgx_obj_lbl_1_bss_8E559;
#else
#define fn_1_14AE94__lbl_1_bss_8E554__fzgx_offset_4 (*(u8 *)&lbl_1_bss_8E518.unk_8E558)
#define fn_1_14AE94__fzgx_obj_lbl_1_bss_8E559 (*(u8 *)&lbl_1_bss_8E518.unk_8E559)
#endif
u16 fn_1_14AE94__fzgx_pool_lbl_1_bss_8E518_gap_8E55A;
#ifdef __MWERKS__
u32 lbl_1_bss_8E55C;
#else
#define lbl_1_bss_8E55C (lbl_1_bss_8E518.unk_8E55C)
#endif
#ifdef __MWERKS__
u32 lbl_1_bss_8E560[4];
#else
#define lbl_1_bss_8E560 (*(u32 (*)[4])&lbl_1_bss_8E518.unk_8E560)
#endif
#ifdef __MWERKS__
u32 lbl_1_bss_8E570[7];
#else
#define lbl_1_bss_8E570 (*(u32 (*)[7])&lbl_1_bss_8E518.unk_8E570)
#endif
#ifdef __MWERKS__
s32 fn_1_14AE94__lbl_1_bss_8E570__fzgx_offset_1C;
u32 fn_1_14AE94__lbl_1_bss_8E570__fzgx_offset_20;
#else
#define fn_1_14AE94__lbl_1_bss_8E570__fzgx_offset_1C (*(s32 *)((u8 *)&lbl_1_bss_8E518.unk_8E570 + 0x1C))
#define fn_1_14AE94__lbl_1_bss_8E570__fzgx_offset_20 (*(u32 *)((u8 *)&lbl_1_bss_8E518.unk_8E570 + 0x20))
#endif

#pragma section code_type ".fzgxpool"
static void fn_1_14AED4_fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fn_1_14AE94__fzgx_obj_lbl_1_bss_8E518;
#ifdef __MWERKS__
    s = fn_1_14AE94__pal_gap_8E51C[0];  /* the PAL gap object exists for MWCC only */
#endif
    s = fn_1_14AE94__lbl_1_bss_8E518__fzgx_offset_4;
    s = fn_1_14AE94__fzgx_obj_lbl_1_bss_8E51D;
    s = *(u8 *)&fn_1_14AE94__fzgx_pool_lbl_1_bss_8E518_gap_8E51E;
    s = *(u8 *)&fn_1_14AE94__fzgx_obj_lbl_1_bss_8E520;
    s = fn_1_14AE94__fzgx_obj_lbl_1_bss_8E524;
    s = *(u8 *)&fn_1_14AE94__fzgx_pool_lbl_1_bss_8E518_gap_8E525;
    s = *(u8 *)&fn_1_14AE94__fzgx_pool_lbl_1_bss_8E518_gap_8E525_fill_8E526;
    s = *(u8 *)&fn_1_14AE94__fzgx_obj_lbl_1_bss_8E528;
    s = fn_1_14AE94__fzgx_obj_lbl_1_bss_8E52C;
    s = *(u8 *)&fn_1_14AE94__fzgx_pool_lbl_1_bss_8E518_gap_8E52D;
    s = *(u8 *)&fn_1_14AE94__fzgx_pool_lbl_1_bss_8E518_gap_8E52D_fill_8E52E;
    s = *(u8 *)&lbl_1_bss_8E530;
    s = *(u8 *)&lbl_1_bss_8E534;
    s = *(u8 *)&lbl_1_bss_8E538;
    s = *(u8 *)&lbl_1_bss_8E53C;
    s = *(u8 *)&fn_1_14AE94__fzgx_obj_lbl_1_bss_8E540;
    s = *(u8 *)&fn_1_14AE94__fzgx_obj_lbl_1_bss_8E544;
    s = fn_1_14AE94__fzgx_obj_lbl_1_bss_8E548;
    s = fn_1_14AE94__lbl_1_bss_8E548__fzgx_offset_1;
    s = *(u8 *)&fn_1_14AE94__lbl_1_bss_8E548__fzgx_offset_2;
    s = *(u8 *)&fn_1_14AE94__lbl_1_bss_8E548__fzgx_offset_4;
    s = lbl_1_bss_8E550;
    s = *(u8 *)&fn_1_14AE94__fzgx_pool_lbl_1_bss_8E518_gap_8E551;
    s = *(u8 *)&fn_1_14AE94__fzgx_pool_lbl_1_bss_8E518_gap_8E551_fill_8E552;
    s = *(u8 *)&lbl_1_bss_8E554;
    s = fn_1_14AE94__lbl_1_bss_8E554__fzgx_offset_4;
    s = fn_1_14AE94__fzgx_obj_lbl_1_bss_8E559;
    s = *(u8 *)&fn_1_14AE94__fzgx_pool_lbl_1_bss_8E518_gap_8E55A;
    s = *(u8 *)&lbl_1_bss_8E55C;
    s = *(u8 *)&lbl_1_bss_8E560;
    s = *(u8 *)&lbl_1_bss_8E570;
    s = *(u8 *)&fn_1_14AE94__lbl_1_bss_8E570__fzgx_offset_1C;
    s = *(u8 *)&fn_1_14AE94__lbl_1_bss_8E570__fzgx_offset_20;
}
#pragma section code_type ".text"


/* number of selectable entries in the current mode */
static inline u8 fn_1_14AED4_sel_max(void) {
    return fn_1_14AE94__fzgx_obj_lbl_1_bss_8E51D == 4 ? lbl_1_bss_3C30.unk_8 : lbl_1_bss_3C30.unk_9;
}

static inline void fn_1_14AED4_set_from_list(f32 *pos, s32 *value) {
    u8 v;
    fn_1_3F2A0();
    v = lbl_1_bss_3C30.unk_D4[fn_1_8623C()].unk_8;
    lbl_1_bss_8E53C = v;
    lbl_1_bss_8E53C = lbl_1_bss_8E53C - (fn_1_14AE94__fzgx_obj_lbl_1_bss_8E548 / 2 - 1);
    if (*value < 0) {
        *value = 0;
    } else if (*value >= lbl_1_bss_3C30.unk_9 - fn_1_14AE94__fzgx_obj_lbl_1_bss_8E548) {
        *value = lbl_1_bss_3C30.unk_9 - fn_1_14AE94__fzgx_obj_lbl_1_bss_8E548;
    }
    *pos = *value;
}

static inline void fn_1_14AED4_set_from_max(s32 *value, f32 *pos) {
    u8 v;
    fn_1_3F2A0();
    v = lbl_1_bss_3C30.unk_D4[fn_1_8623C()].unk_8;
    lbl_1_bss_8E53C = v;
    lbl_1_bss_8E53C = v - (fn_1_14AE94__fzgx_obj_lbl_1_bss_8E548 / 2 - 1);
    if (*value < 0) {
        *value = 0;
    } else {
        s32 limit = fn_1_14AED4_sel_max() - fn_1_14AE94__fzgx_obj_lbl_1_bss_8E548;
        if (*value >= limit) {
            *value = fn_1_14AED4_sel_max() - fn_1_14AE94__fzgx_obj_lbl_1_bss_8E548;
        }
    }
    *pos = (f32)fn_1_14AED4_sel_max() - (f32)fn_1_14AE94__fzgx_obj_lbl_1_bss_8E548;
}

void fn_1_14AED4(void) {
    Obj_1_bss_9F8 *flags;

    fn_1_14A9D0(fn_1_14AED4_sel_max(), 1, 30, 180, 1, 0);
    flags = lbl_1_bss_9F8;
    if (((flags->unk_8 >> 8) & 1) && !((lbl_1_bss_D58.unk_8 >> 12) & 1)) {
        if ((lbl_801A66A4) - fn_1_14AE94__fzgx_obj_lbl_1_bss_8E528 >= 195) {
            fn_1_14AE94__fzgx_obj_lbl_1_bss_8E51D = 2;
            fn_1_14AE94__lbl_1_bss_8E518__fzgx_offset_4 = 0;
            if (lbl_1_bss_960 == 1) {
                fn_1_14AE94__fzgx_obj_lbl_1_bss_8E548 = 4;
            } else {
                fn_1_14AE94__fzgx_obj_lbl_1_bss_8E548 = lbl_1_bss_3C30.unk_9 < 6 ? lbl_1_bss_3C30.unk_9 : 6;
            }
            if (fn_1_14AE94__fzgx_obj_lbl_1_bss_8E544 != 0) {
                f32 *pos = &lbl_1_bss_8E534;
                s32 *value = (s32 *)&lbl_1_bss_8E53C;
                fn_1_14AED4_set_from_list(pos, value);
            } else {
                s32 *value;
                f32 *pos;
                pos = &lbl_1_bss_8E534;
                value = &lbl_1_bss_8E53C;
                fn_1_14AED4_set_from_max(value, pos);
            }
            fn_1_A2D84(0xA9010400);
        } else {
            fn_1_14CA4C();
        }
    } else if ((flags->unk_8 >> 9) & 1) {
        fn_1_14AE94__fzgx_obj_lbl_1_bss_8E51D = 0;
        fn_1_A2D84(0xA9010400);
    }
}
/* fzgx:end fn_1_14AED4 */

/* fzgx:begin fn_1_14B1B8 */
// fn_1_14B1B8: empty in retail (single blr).
void fn_1_14B1B8(void) {
}
/* fzgx:end fn_1_14B1B8 */

/* fzgx:begin fn_1_14B1BC */
void fn_1_14B1BC(void) {
    int flag = lbl_1_bss_8E544;

    if (flag != 0) {
        lbl_1_bss_8E528 = lbl_801A66A4 - 0xbe;
    }
    if (flag == 0) {
        lbl_1_bss_8E544 = 1;
    }
}
/* fzgx:end fn_1_14B1BC */

/* fzgx:begin fn_1_14B4FC */
// fn_1_14B4FC: empty in retail (single blr).
void fn_1_14B4FC(void) {
}
/* fzgx:end fn_1_14B4FC */

/* fzgx:begin fn_1_14B500 */
/* local view of one 0x38-byte entry of lbl_1_bss_8EF68 */
typedef struct {
    u32 unk_0;
    u32 unk_4;
    u8 pad_8[0x10];
    u16 unk_18;
    u8 unk_1A;
    u8 unk_1B;
    u8 unk_1C;
    u8 pad_1D[0x1B];
} fn_1_14B500_Entry;


void fn_1_14B500(void) {
    s32 i;
    fn_1_14B500_Entry *e;
    GamePlayer *rec;
    s32 flag;

    /* copy the first 10 seats of the list at +0xE and fields of their records */
    for (i = 0; i < 10; i++) {
        e = &((fn_1_14B500_Entry *)&lbl_1_bss_8EF68)[i];
        e->unk_1A = lbl_1_bss_3C30.unk_E[i];
        rec = &lbl_1_bss_3C30.unk_D4[e->unk_1A];
        e->unk_0 = rec->unk_24[lbl_1_bss_3C30.unk_A7];
        e->unk_4 = rec->unk_38[lbl_1_bss_3C30.unk_A7];
        e->unk_18 = rec->unk_18[lbl_1_bss_3C30.unk_A7];
        e->unk_1B = rec->unk_80;
        e->unk_1C = rec->unk_81;
    }
    if (fn_1_3F864() != 0) {
        fn_1_A2D84(0xA9070000);
    }
    flag = lbl_1_bss_8E540;
    if (flag != 0) {
        lbl_1_bss_8E528 = (lbl_801A66A4) - 0xbe;
    }
    if (flag == 0) {
        lbl_1_bss_8E540 = 1;
    }
}
/* fzgx:end fn_1_14B500 */

/* fzgx:begin fn_1_14B62C */
typedef struct {
    u8 pad_0[0x4];
    u8 unk_4;
    u8 unk_5;
    u8 pad_6[0xA];
    u32 unk_10;
    u8 pad_14[0x8];
    f32 unk_1C;
    u8 pad_20[0x4];
    s32 unk_24;
    u8 pad_28[0x4];
    s32 unk_2C;
    u8 unk_30;
} fn_1_14B62C_SelState;


/* file-scope objects of the retail TU (from a matched sibling), in retail order: MWCC addresses them off one section base */
#ifdef __MWERKS__
u32 fn_1_14B4FC__fzgx_obj_lbl_1_bss_8E518;
u8 fn_1_14B4FC__pal_gap_8E51C[0x10];
u8 fn_1_14B4FC__lbl_1_bss_8E518__fzgx_offset_4;
u8 fn_1_14B4FC__fzgx_obj_lbl_1_bss_8E51D;
#else
#define fn_1_14B4FC__fzgx_obj_lbl_1_bss_8E518 (*(u32 *)&lbl_1_bss_8E518.unk_8E518)
#define fn_1_14B4FC__lbl_1_bss_8E518__fzgx_offset_4 (*(u8 *)&lbl_1_bss_8E518.unk_8E51C)
#define fn_1_14B4FC__fzgx_obj_lbl_1_bss_8E51D (*(u8 *)&lbl_1_bss_8E518.unk_8E51D)
#endif
u16 fn_1_14B4FC__fzgx_pool_lbl_1_bss_8E518_gap_8E51E;
#ifdef __MWERKS__
u32 fn_1_14B4FC__fzgx_obj_lbl_1_bss_8E520;
u8 fn_1_14B4FC__fzgx_obj_lbl_1_bss_8E524;
#else
#define fn_1_14B4FC__fzgx_obj_lbl_1_bss_8E520 (*(u32 *)&lbl_1_bss_8E518.unk_8E520)
#define fn_1_14B4FC__fzgx_obj_lbl_1_bss_8E524 (*(u8 *)&lbl_1_bss_8E518.unk_8E524)
#endif
u8 fn_1_14B4FC__fzgx_pool_lbl_1_bss_8E518_gap_8E525;
u16 fn_1_14B4FC__fzgx_pool_lbl_1_bss_8E518_gap_8E525_fill_8E526;
#ifdef __MWERKS__
u32 fn_1_14B4FC__fzgx_obj_lbl_1_bss_8E528;
u8 fn_1_14B4FC__fzgx_obj_lbl_1_bss_8E52C;
#else
#define fn_1_14B4FC__fzgx_obj_lbl_1_bss_8E528 (*(u32 *)&lbl_1_bss_8E518.unk_8E528)
#define fn_1_14B4FC__fzgx_obj_lbl_1_bss_8E52C (*(u8 *)&lbl_1_bss_8E518.unk_8E52C)
#endif
u8 fn_1_14B4FC__fzgx_pool_lbl_1_bss_8E518_gap_8E52D;
u16 fn_1_14B4FC__fzgx_pool_lbl_1_bss_8E518_gap_8E52D_fill_8E52E;
#ifdef __MWERKS__
f32 lbl_1_bss_8E530;
#else
#define lbl_1_bss_8E530 (lbl_1_bss_8E518.unk_8E530)
#endif
#ifdef __MWERKS__
f32 lbl_1_bss_8E534;
#else
#define lbl_1_bss_8E534 (lbl_1_bss_8E518.unk_8E534)
#endif
#ifdef __MWERKS__
s32 lbl_1_bss_8E538;
#else
#define lbl_1_bss_8E538 (lbl_1_bss_8E518.unk_8E538)
#endif
#ifdef __MWERKS__
s32 lbl_1_bss_8E53C;
#else
#define lbl_1_bss_8E53C (lbl_1_bss_8E518.unk_8E53C)
#endif
#ifdef __MWERKS__
s32 fn_1_14B4FC__fzgx_obj_lbl_1_bss_8E540;
s32 fn_1_14B4FC__fzgx_obj_lbl_1_bss_8E544;
u8 fn_1_14B4FC__fzgx_obj_lbl_1_bss_8E548;
u8 fn_1_14B4FC__lbl_1_bss_8E548__fzgx_offset_1;
u16 fn_1_14B4FC__lbl_1_bss_8E548__fzgx_offset_2;
u32 fn_1_14B4FC__lbl_1_bss_8E548__fzgx_offset_4;
#else
#define fn_1_14B4FC__fzgx_obj_lbl_1_bss_8E540 (*(s32 *)&lbl_1_bss_8E518.unk_8E540)
#define fn_1_14B4FC__fzgx_obj_lbl_1_bss_8E544 (*(s32 *)&lbl_1_bss_8E518.unk_8E544)
#define fn_1_14B4FC__fzgx_obj_lbl_1_bss_8E548 (*(u8 *)&lbl_1_bss_8E518.unk_8E548)
#define fn_1_14B4FC__lbl_1_bss_8E548__fzgx_offset_1 (*(u8 *)&lbl_1_bss_8E518.unk_8E549)
#define fn_1_14B4FC__lbl_1_bss_8E548__fzgx_offset_2 (*(u16 *)&lbl_1_bss_8E518.unk_8E54A)
#define fn_1_14B4FC__lbl_1_bss_8E548__fzgx_offset_4 (*(u32 *)&lbl_1_bss_8E518.unk_8E54C)
#endif
#ifdef __MWERKS__
u8 lbl_1_bss_8E550;
#else
#define lbl_1_bss_8E550 (lbl_1_bss_8E518.unk_8E550)
#endif
u8 fn_1_14B4FC__fzgx_pool_lbl_1_bss_8E518_gap_8E551;
u16 fn_1_14B4FC__fzgx_pool_lbl_1_bss_8E518_gap_8E551_fill_8E552;
#ifdef __MWERKS__
u32 lbl_1_bss_8E554;
#else
#define lbl_1_bss_8E554 (lbl_1_bss_8E518.unk_8E554)
#endif
#ifdef __MWERKS__
u8 fn_1_14B4FC__lbl_1_bss_8E554__fzgx_offset_4;
u8 fn_1_14B4FC__fzgx_obj_lbl_1_bss_8E559;
#else
#define fn_1_14B4FC__lbl_1_bss_8E554__fzgx_offset_4 (*(u8 *)&lbl_1_bss_8E518.unk_8E558)
#define fn_1_14B4FC__fzgx_obj_lbl_1_bss_8E559 (*(u8 *)&lbl_1_bss_8E518.unk_8E559)
#endif
u16 fn_1_14B4FC__fzgx_pool_lbl_1_bss_8E518_gap_8E55A;
#ifdef __MWERKS__
u32 lbl_1_bss_8E55C;
#else
#define lbl_1_bss_8E55C (lbl_1_bss_8E518.unk_8E55C)
#endif
#ifdef __MWERKS__
u32 lbl_1_bss_8E560[4];
#else
#define lbl_1_bss_8E560 (*(u32 (*)[4])&lbl_1_bss_8E518.unk_8E560)
#endif
#ifdef __MWERKS__
u32 lbl_1_bss_8E570[7];
#else
#define lbl_1_bss_8E570 (*(u32 (*)[7])&lbl_1_bss_8E518.unk_8E570)
#endif
#ifdef __MWERKS__
s32 fn_1_14B4FC__lbl_1_bss_8E570__fzgx_offset_1C;
u32 fn_1_14B4FC__lbl_1_bss_8E570__fzgx_offset_20;
#else
#define fn_1_14B4FC__lbl_1_bss_8E570__fzgx_offset_1C (*(s32 *)((u8 *)&lbl_1_bss_8E518.unk_8E570 + 0x1C))
#define fn_1_14B4FC__lbl_1_bss_8E570__fzgx_offset_20 (*(u32 *)((u8 *)&lbl_1_bss_8E518.unk_8E570 + 0x20))
#endif

#pragma section code_type ".fzgxpool"
static void fn_1_14B62C_fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fn_1_14B4FC__fzgx_obj_lbl_1_bss_8E518;
#ifdef __MWERKS__
    s = fn_1_14B4FC__pal_gap_8E51C[0];  /* the PAL gap object exists for MWCC only */
#endif
    s = fn_1_14B4FC__lbl_1_bss_8E518__fzgx_offset_4;
    s = fn_1_14B4FC__fzgx_obj_lbl_1_bss_8E51D;
    s = *(u8 *)&fn_1_14B4FC__fzgx_pool_lbl_1_bss_8E518_gap_8E51E;
    s = *(u8 *)&fn_1_14B4FC__fzgx_obj_lbl_1_bss_8E520;
    s = fn_1_14B4FC__fzgx_obj_lbl_1_bss_8E524;
    s = *(u8 *)&fn_1_14B4FC__fzgx_pool_lbl_1_bss_8E518_gap_8E525;
    s = *(u8 *)&fn_1_14B4FC__fzgx_pool_lbl_1_bss_8E518_gap_8E525_fill_8E526;
    s = *(u8 *)&fn_1_14B4FC__fzgx_obj_lbl_1_bss_8E528;
    s = fn_1_14B4FC__fzgx_obj_lbl_1_bss_8E52C;
    s = *(u8 *)&fn_1_14B4FC__fzgx_pool_lbl_1_bss_8E518_gap_8E52D;
    s = *(u8 *)&fn_1_14B4FC__fzgx_pool_lbl_1_bss_8E518_gap_8E52D_fill_8E52E;
    s = *(u8 *)&lbl_1_bss_8E530;
    s = *(u8 *)&lbl_1_bss_8E534;
    s = *(u8 *)&lbl_1_bss_8E538;
    s = *(u8 *)&lbl_1_bss_8E53C;
    s = *(u8 *)&fn_1_14B4FC__fzgx_obj_lbl_1_bss_8E540;
    s = *(u8 *)&fn_1_14B4FC__fzgx_obj_lbl_1_bss_8E544;
    s = fn_1_14B4FC__fzgx_obj_lbl_1_bss_8E548;
    s = fn_1_14B4FC__lbl_1_bss_8E548__fzgx_offset_1;
    s = *(u8 *)&fn_1_14B4FC__lbl_1_bss_8E548__fzgx_offset_2;
    s = *(u8 *)&fn_1_14B4FC__lbl_1_bss_8E548__fzgx_offset_4;
    s = lbl_1_bss_8E550;
    s = *(u8 *)&fn_1_14B4FC__fzgx_pool_lbl_1_bss_8E518_gap_8E551;
    s = *(u8 *)&fn_1_14B4FC__fzgx_pool_lbl_1_bss_8E518_gap_8E551_fill_8E552;
    s = *(u8 *)&lbl_1_bss_8E554;
    s = fn_1_14B4FC__lbl_1_bss_8E554__fzgx_offset_4;
    s = fn_1_14B4FC__fzgx_obj_lbl_1_bss_8E559;
    s = *(u8 *)&fn_1_14B4FC__fzgx_pool_lbl_1_bss_8E518_gap_8E55A;
    s = *(u8 *)&lbl_1_bss_8E55C;
    s = *(u8 *)&lbl_1_bss_8E560;
    s = *(u8 *)&lbl_1_bss_8E570;
    s = *(u8 *)&fn_1_14B4FC__lbl_1_bss_8E570__fzgx_offset_1C;
    s = *(u8 *)&fn_1_14B4FC__lbl_1_bss_8E570__fzgx_offset_20;
}
#pragma section code_type ".text"


static inline u8 fn_1_14B62C_sel_count(fn_1_14B62C_SelState *p) {
    return fn_1_14B4FC__fzgx_obj_lbl_1_bss_8E51D == 4 ? lbl_1_bss_3C30.unk_8 : lbl_1_bss_3C30.unk_9;
}

/* centre the visible window (n rows) on the current entry; the raw index and the
   centred index are distinct values so the raw store can sink below the subtract */
static inline void fn_1_14B62C_scroll_a(fn_1_14B62C_SelState *p, f32 *pos, s32 *top) {
    u8 n;
    s32 raw;
    s32 t;
    fn_1_3F2A0();
    raw = lbl_1_bss_3C30.unk_D4[fn_1_8623C()].unk_8;
    n = fn_1_14B4FC__fzgx_obj_lbl_1_bss_8E548;
    lbl_1_bss_8E53C = raw;
    t = raw - ((n >> 1) - 1);
    lbl_1_bss_8E53C = t;
    if (t < 0) {
        *top = 0;
    } else if (t >= lbl_1_bss_3C30.unk_9 - n) {
        *top = lbl_1_bss_3C30.unk_9 - n;
    }
    *pos = *top;
}

static inline void fn_1_14B62C_scroll_b(fn_1_14B62C_SelState *p, f32 *pos, s32 *top) {
    u8 n;
    s32 raw;
    s32 t;
    fn_1_3F2A0();
    raw = lbl_1_bss_3C30.unk_D4[fn_1_8623C()].unk_8;
    n = fn_1_14B4FC__fzgx_obj_lbl_1_bss_8E548;
    (*(s32 *)&lbl_1_bss_8E53C) = raw;
    t = raw - ((n >> 1) - 1);
    lbl_1_bss_8E53C = t;
    if (t < 0) {
        *top = 0;
    } else if (*top >= fn_1_14B62C_sel_count(p) - n) {
        *top = fn_1_14B62C_sel_count(p) - n;
    }
    *pos = (f32)fn_1_14B62C_sel_count(p) - (f32)fn_1_14B4FC__fzgx_obj_lbl_1_bss_8E548;
}

void fn_1_14B62C(void) {
    fn_1_14B62C_SelState *p = (fn_1_14B62C_SelState *)(&fn_1_14B4FC__fzgx_obj_lbl_1_bss_8E518);

    if (lbl_1_bss_25BA0 != 0) {
        return;
    }
    fn_1_14A9D0(fn_1_14B62C_sel_count(p), 1, 30, 180, 1, 0);
    if ((lbl_1_bss_9F8[0].unk_8 >> 8) & 1) {
        if (!((lbl_1_bss_D58.unk_8 >> 12) & 1)) {
            if ((lbl_801A66A4) - fn_1_14B4FC__fzgx_obj_lbl_1_bss_8E528 >= 195) {
                fn_1_14B4FC__fzgx_obj_lbl_1_bss_8E51D = 4;
                fn_1_14B4FC__lbl_1_bss_8E518__fzgx_offset_4 = 0;
                if (lbl_1_bss_960 == 1) {
                    fn_1_14B4FC__fzgx_obj_lbl_1_bss_8E548 = 4;
                } else {
                    fn_1_14B4FC__fzgx_obj_lbl_1_bss_8E548 = lbl_1_bss_3C30.unk_8 < 6 ? lbl_1_bss_3C30.unk_8 : 6;
                }
                if ((*(s32 *)&fn_1_14B4FC__fzgx_obj_lbl_1_bss_8E544) != 0) {
                    f32 *pos = (f32 *)&lbl_1_bss_8E534;
                    s32 *top = (s32 *)&lbl_1_bss_8E53C;
                    fn_1_14B62C_scroll_a(p, pos, top);
                } else {
                    s32 *top;
                    f32 *pos;
                    pos = (f32 *)&lbl_1_bss_8E534;
                    top = (s32 *)&lbl_1_bss_8E53C;
                    fn_1_14B62C_scroll_b(p, pos, top);
                }
                fn_1_A2D84(0xA9010400);
            } else {
                fn_1_14CA4C();
            }
        }
    }
}
/* fzgx:end fn_1_14B62C */

/* fzgx:begin fn_1_14B8F8 */
// fn_1_14B8F8: empty in retail (single blr).
void fn_1_14B8F8(void) {
}
/* fzgx:end fn_1_14B8F8 */

/* fzgx:begin fn_1_14B8FC */
void fn_1_14B8FC(void) {
    s32 flag = lbl_1_bss_8E544;
    if (flag != 0) {
        lbl_1_bss_8E528 = lbl_801A66A4 - 0xbe;
    }
    if (flag == 0) {
        lbl_1_bss_8E544 = 1;
    }
}
/* fzgx:end fn_1_14B8FC */

/* fzgx:begin fn_1_14BD94 */
typedef struct {
    u32 unk_0;
#ifdef __MWERKS__
    u8 pad_4[0xC + 0x10];
#else
    u8 pad_4[0xC];
#endif
    u32 unk_10;
    u8 pad_14[4];
    f32 unk_18;
    u8 pad_1C[4];
    s32 unk_20;
    u8 pad_24[0xC];
    u8 unk_30;
    u8 pad_31[0xF];
    u8 unk_40;
    u8 unk_41;
} fn_1_14BD94_Obj;

static inline s32 fn_1_14BD94_clamp(s32 value, u8 unk_30) {
    if (value < 0) {
        return 0;
    }
    if (value > 10 - unk_30) {
        value = 10 - unk_30;
    }
    return value;
}

void fn_1_14BD94(const u8 *arg0) {
    fn_1_14BD94_Obj *p = (fn_1_14BD94_Obj *)&lbl_1_bss_8E518;
    u8 unk_30;

    p->unk_20 = 0;
    unk_30 = p->unk_30;
    p->unk_20 = -(((unk_30 >> 1) & 0x7F) - 1);
    p->unk_20 = fn_1_14BD94_clamp(p->unk_20, unk_30);
    p->unk_18 = lbl_1_rodata_99A4;
    fn_1_1555B0(*arg0);
    fn_1_1556B4(p->unk_40, p->unk_41);
    p->unk_0 = 0;
    p->unk_10 = lbl_801A66A4;
}
/* fzgx:end fn_1_14BD94 */

/* fzgx:begin fn_1_14BFD8 */
typedef struct {
    u32 unk_0;
#ifdef __MWERKS__
    u8 pad_4[0xC + 0x10];
#else
    u8 pad_4[0xC];
#endif
    u32 unk_10;
    u8 pad_14[4];
    f32 unk_18;
    u8 pad_1C[4];
    s32 unk_20;
    u8 pad_24[0xC];
    u8 unk_30;
    u8 pad_31[0xF];
    u8 unk_40;
    u8 unk_41;
    u8 pad_42[2];
    u32 unk_44;
    u32 unk_48;
} fn_1_14BFD8_Obj;

static inline s32 fn_1_14BFD8_clamp(s32 value, u8 unk_30) {
    if (value < 0) {
        return 0;
    }
    if (value > 10 - unk_30) {
        value = 10 - unk_30;
    }
    return value;
}

static inline void fn_1_14BFD8_padPressed(s32 port, u16 **out) {
    *out = (u16 *)((u8 *)&lbl_1_bss_9F8[0].unk_8 + port * 20);
}

#pragma opt_propagation off
void fn_1_14BFD8(s16 port, u8 *sel, s32 arg2) {
    s32 right;
    s32 left;
    fn_1_14BFD8_Obj *p = (fn_1_14BFD8_Obj *)&lbl_1_bss_8E518;
    s32 confirm;
    s32 blocked;
    s32 dir;
    s16 result;
    s16 row;
    s16 col;
    s32 changed;
    s32 toggled;
    u32 sound;
    u16 *trig;
    u8 unk_30;

    blocked = __rlwinm(lbl_1_bss_9F8[port].unk_0, 29, 31, 31) || __rlwinm(lbl_1_bss_9F8[port].unk_2, 29, 31, 31) || __rlwinm(lbl_1_bss_9F8[port].unk_0, 30, 31, 31) || __rlwinm(lbl_1_bss_9F8[port].unk_2, 30, 31, 31);
    fn_1_14BFD8_padPressed(port, &trig);
    left = (__rlwinm(lbl_1_bss_9F8[port].unk_10, 0, 31, 31) || __rlwinm(lbl_1_bss_9F8[port].unk_12, 0, 31, 31)) && !blocked;
    right = (__rlwinm(lbl_1_bss_9F8[port].unk_10, 31, 31, 31) || __rlwinm(lbl_1_bss_9F8[port].unk_12, 31, 31, 31)) && !blocked;
    confirm = (*trig >> 10) & 1;

    if (sel != NULL) {
        row = 0;
        col = 0;
        dir = 0;
        result = -1;
        fn_1_12EF80(*sel, &row, &col);
        if (left) {
            dir = -1;
            p->unk_44 = lbl_801A66A0;
        } else if (right) {
            dir = 1;
            p->unk_48 = lbl_801A66A0;
        }
        if (dir != 0) {
            for (col += dir; col >= 0 && col <= 5; col += dir) {
                result = fn_1_12EF24(row, col);
                if (row == 5 && ((col == 5 && !fn_1_F89E4(0)) || (col != 5 && !fn_1_F89E4(col + 1)))) {
                    result = -1;
                }
                if (result != -1) {
                    break;
                }
            }
            if (result != -1 && *sel != result) {
                *sel = result;
                p->unk_20 = 0;
                unk_30 = p->unk_30;
                p->unk_20 = -(((unk_30 >> 1) & 0x7F) - 1);
                p->unk_20 = fn_1_14BFD8_clamp(p->unk_20, unk_30);
                p->unk_18 = lbl_1_rodata_99A4;
                fn_1_1555B0(*sel);
                fn_1_1556B4(p->unk_40, p->unk_41);
                p->unk_0 = 0;
                p->unk_10 = lbl_801A66A4;
                fn_1_A2D84(0xA9010000);
            }
        }
    }

    if (arg2 != 0) {
        changed = 0;
        toggled = 0;
        if (confirm) {
            switch (p->unk_41) {
            case 0:
                p->unk_41 = 2;
                sound = 0xA9121900;
                break;
            case 2:
                p->unk_41 = 1;
                sound = 0xA9121A00;
                break;
            case 1:
                p->unk_41 = 0;
                sound = 0xA9121800;
                break;
            }
            toggled = 1;
            fn_1_A2D84(sound);
        }
        if (changed || toggled) {
            fn_1_1556B4(p->unk_40, p->unk_41);
            p->unk_20 = 0;
            unk_30 = p->unk_30;
            p->unk_20 = -(((unk_30 >> 1) & 0x7F) - 1);
            p->unk_20 = fn_1_14BFD8_clamp(p->unk_20, unk_30);
            p->unk_18 = lbl_1_rodata_99A4;
            p->unk_10 = lbl_801A66A4;
        }
    }
}
#pragma opt_propagation reset
/* fzgx:end fn_1_14BFD8 */

/* fzgx:begin fn_1_14FDAC */
void *fn_1_14FDAC(void *arg0, void *arg1, s16 arg2, void *arg3) {
    u8 local[0x40];
    void *value;
    s16 index;
    void *entry;

    strcpy( (char *)(local), arg0);
    value = local;
    index = 0;
    while ((entry = strtok( value, arg1)) != NULL) {
        if (index == arg2) {
            strcpy( arg3, entry);
            return arg3;
        }
        value = 0;
        index++;
    }
    strcpy( arg3, arg0);
    return arg3;
}
/* fzgx:end fn_1_14FDAC */

/* fzgx:begin fn_1_14FE48 */
s32 fn_1_14FE48(void *arg0, void *arg1) {
    u8 data[64];
    void *value;
    s32 count;

    strcpy( (char *)(data), arg0);
    value = data;
    count = 0;
    while (strtok( value, arg1) != 0) {
        value = 0;
        count += 1;
    }
    return count;
}
/* fzgx:end fn_1_14FE48 */

/* fzgx:begin fn_1_14FEAC */
typedef struct {
    s16 id;
    u32 key;
    char str[0x40];
} fn_1_14FEAC_NameCacheEntry;

typedef struct {
    s16 next;
    fn_1_14FEAC_NameCacheEntry entries[20];
} fn_1_14FEAC_NameCache;

typedef struct {
    u32 flags[75];
} fn_1_14FEAC_NameFlags;

/* The TU's string literals are addressed off one data base in retail; keep each
   base + offset address recomputed at its use instead of CSE'd into a register. */
static u32 fn_1_14FDAC__fzgx_pool_data_lbl_1_data_43E78[616] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x476C6164, 0x6961746F, 0x72000000, 0x0, 0x834F8389, 0x83668342, 0x8347815B, 0x835E815B,
    0x0, 0x4A616262, 0x6572776F, 0x636B0000, 0x83578383, 0x836F8345, 0x83488362, 0x834E0000,
    0x46696E61, 0x6C204576, 0x6F6C7574, 0x696F6E00, 0x83748340, 0x83438369, 0x838B8140, 0x8347837B,
    0x838A8385, 0x815B8356, 0x83878393, 0x0, 0x53757065, 0x72204E6F, 0x76610000, 0x8358815B,  /* fzgx-allow: A1 retail data bytes */
    0x8370815B, 0x8140836D, 0x83948340, 0x0, 0x53617465, 0x6C6C6974, 0x65204F72, 0x62000000,  /* fzgx-allow: A1 retail data bytes */
    0x83548365, 0x83898343, 0x83672083, 0x49815B83, 0x75000000, 0x48617264, 0x2042616E, 0x67657200,
    0x836E815B, 0x83688140, 0x836F8393, 0x834B815B, 0x0, 0x42696720, 0x41636500, 0x83728362,
    0x834F8140, 0x8347815B, 0x83580000, 0x48697070, 0x6F706F74, 0x616D7573, 0x0, 0x8371837C,
    0x8370835E, 0x837D8358, 0x0, 0x446F6E20, 0x51756978, 0x6F746500, 0x83688393, 0x8140834C,  /* fzgx-allow: A1 retail data bytes */
    0x837A815B, 0x83650000, 0x52656420, 0x53616C61, 0x6D616E64, 0x65720000, 0x838C8362, 0x83688140,
    0x83548389, 0x837D8393, 0x835F815B, 0x0, 0x51756565, 0x6E205361, 0x70706869, 0x72650000,
    0x834E8343, 0x815B8393, 0x20835483, 0x74834083, 0x43834100, 0x43656E74, 0x61757275, 0x73000000,  /* fzgx-allow: A1 retail data bytes */
    0x83508393, 0x835E8345, 0x838B8358, 0x0, 0x4772616E, 0x6420456C, 0x65706861, 0x6E740000,
    0x834F8389, 0x83938368, 0x20834783, 0x8C837483, 0x40839383, 0x67000000, 0x54726975, 0x6D706800,
    0x83678389, 0x83438341, 0x83938374, 0x0, 0x53636F72, 0x63686572, 0x0, 0x83588352,
    0x83628360, 0x8383815B, 0x0, 0x426C7565, 0x20537472, 0x65616B00, 0x8375838B, 0x815B8358,  /* fzgx-allow: A1 retail data bytes */
    0x81408367, 0x838A815B, 0x834E0000, 0x57686974, 0x65205379, 0x6C706800, 0x837A838F, 0x83438367,  /* fzgx-allow: A1 retail data bytes */
    0x81408356, 0x838B8374, 0x0, 0x43617262, 0x756E636C, 0x65000000, 0x834A815B, 0x836F8393,  /* fzgx-allow: A1 retail data bytes */
    0x834E838B, 0x0, 0x506C6569, 0x61646573, 0x0, 0x8376838C, 0x83418366, 0x8342815B,
    0x83590000, 0x4368726F, 0x6E6F2053, 0x796D7068, 0x6F6E7900, 0x834E838D, 0x836D2083, 0x56839383,
    0x74834883, 0x6A815B00, 0x49636172, 0x75732057, 0x696E6700, 0x8343834A, 0x838D8358, 0x20834583,
    0x43839383, 0x4F000000, 0x47617267, 0x6F796C65, 0x0, 0x834B815B, 0x83538343, 0x838B0000,
    0x4F757420, 0x52696465, 0x72000000, 0x83418345, 0x83678389, 0x8343835F, 0x815B0000, 0x4C696265,  /* fzgx-allow: A1 retail data bytes */
    0x7261746F, 0x72000000, 0x838A8378, 0x838C8343, 0x835E815B, 0x0, 0x54726963, 0x6B737465,
    0x72000000, 0x8367838A, 0x8362834E, 0x8358835E, 0x815B0000, 0x53617661, 0x6E6E6120, 0x42756767,  /* fzgx-allow: A1 retail data bytes */
    0x79000000, 0x8354836F, 0x83938369, 0x20836F83, 0x4D815B00, 0x426C7565, 0x20556E64, 0x696E6500,
    0x8375838B, 0x815B8140, 0x83458393, 0x83668342, 0x815B836C, 0x0, 0x56616C6B, 0x79726965,  /* fzgx-allow: A1 retail data bytes */
    0x0, 0x83948340, 0x838B834C, 0x838A815B, 0x0, 0x466F7274, 0x69737369, 0x6D6F0000,
    0x83748348, 0x838B8365, 0x83428362, 0x83568382, 0x0, 0x42697264, 0x204F6620, 0x50617261,
    0x64697365, 0x0, 0x836F815B, 0x83688140, 0x83498375, 0x81408370, 0x8389835F, 0x83438358,  /* fzgx-allow: A1 retail data bytes */
    0x0, 0x42616861, 0x6D757400, 0x836F836E, 0x8380815B, 0x83670000, 0x536F7574, 0x6865726E,
    0x2043726F, 0x73730000, 0x83548355, 0x83938140, 0x834E838D, 0x83580000, 0x536F636B, 0x646F6C61,
    0x67657200, 0x835C8362, 0x834E8368, 0x838C8343, 0x834B815B, 0x0, 0x48696768, 0x20526F6C,
    0x6C657200, 0x836E8343, 0x20838D81, 0x5B838981, 0x5B000000, 0x5374726F, 0x6E672047, 0x75737461,
    0x76000000, 0x83588367, 0x838D8393, 0x834F2083, 0x4F835883, 0x5E837400, 0x44657365, 0x72742043,
    0x616D656C, 0x0, 0x83668355, 0x815B8367, 0x8140834C, 0x83838381, 0x838B0000, 0x4D616D6D,  /* fzgx-allow: A1 retail data bytes */
    0x6F746820, 0x496D7061, 0x63740000, 0x837D8393, 0x83828358, 0x81408343, 0x83938370, 0x834E8367,  /* fzgx-allow: A1 retail data bytes */
    0x0, 0x43757269, 0x6F205269, 0x64657200, 0x834E838A, 0x83498140, 0x83898343, 0x835F815B,
    0x0, 0x4D757363, 0x6C652045, 0x6D707265, 0x73730000, 0x837D8362, 0x8358838B, 0x20834783,
    0x93837683, 0x8C835800, 0x4E696768, 0x746D6172, 0x65000000, 0x83698343, 0x83678381, 0x83410000,
    0x416C6D61, 0x67657374, 0x0, 0x8341838B, 0x837D8351, 0x83588367, 0x0, 0x4B696E67,
    0x204E6570, 0x74756E65, 0x0, 0x834C8393, 0x834F2083, 0x6C837683, 0x60838581, 0x5B839300,
    0x42616E64, 0x6572736E, 0x61746368, 0x0, 0x836F8393, 0x835F815B, 0x83588369, 0x83628360,
    0x0, 0x42656174, 0x20546865, 0x20426561, 0x73740000, 0x8372815B, 0x83672083, 0x55208372,
    0x815B8358, 0x83670000, 0x4C696265, 0x72747920, 0x54726974, 0x6F6E0000, 0x838A836F, 0x83658342,  /* fzgx-allow: A1 retail data bytes */
    0x20836783, 0x8A836783, 0x93000000, 0x46697265, 0x2042616C, 0x6C000000, 0x83748340, 0x83438341,
    0x815B8140, 0x837B815B, 0x838B0000, 0x506F7365, 0x69646F6E, 0x0, 0x837C835A, 0x83438368,  /* fzgx-allow: A1 retail data bytes */
    0x83930000, 0x4C657669, 0x61746861, 0x6E000000, 0x838A836F, 0x83438341, 0x83548393, 0x0,
    0x46696E61, 0x6C205265, 0x766F6C75, 0x74696F6E, 0x0, 0x83748340, 0x83438369, 0x838B8140,
    0x838C837B, 0x838A8385, 0x815B8356, 0x83878393, 0x0, 0x4E6F746F, 0x72696F75, 0x73204765,  /* fzgx-allow: A1 retail data bytes */
    0x61720000, 0x836D815B, 0x8367838A, 0x83418358, 0x8140834D, 0x83410000, 0x54726169, 0x6C626C61,  /* fzgx-allow: A1 retail data bytes */
    0x7A657200, 0x8367838C, 0x8343838B, 0x8375838C, 0x83438355, 0x815B0000, 0x456E6967, 0x6D610000,  /* fzgx-allow: A1 retail data bytes */
    0x8347836A, 0x834F837D, 0x0, 0x416C6578, 0x616E6465, 0x72000000, 0x8341838C, 0x834E8354,
    0x8393835F, 0x815B0000, 0x45786361, 0x6C696275, 0x72000000, 0x8347834E, 0x8358834A, 0x838A836F,  /* fzgx-allow: A1 retail data bytes */
    0x815B0000, 0x4865726D, 0x65732053, 0x74617200, 0x8377838B, 0x83818358, 0x20835883, 0x5E815B00,  /* fzgx-allow: A1 retail data bytes */
    0x5468756E, 0x64657220, 0x53746F72, 0x6D000000, 0x83548393, 0x835F815B, 0x81408358, 0x8367815B,  /* fzgx-allow: A1 retail data bytes */
    0x83800000, 0x4372617A, 0x79204D69, 0x6E6F7461, 0x75720000, 0x834E838C, 0x83438357, 0x815B8140,  /* fzgx-allow: A1 retail data bytes */
    0x837E836D, 0x835E8345, 0x83898358, 0x0, 0x4B616C65, 0x69646F73, 0x636F7065, 0x0,
    0x834A838C, 0x83438368, 0x83588352, 0x815B8376, 0x0, 0x456C696D, 0x696E6174, 0x6F720000,  /* fzgx-allow: A1 retail data bytes */
    0x8347838A, 0x837E836C, 0x8343835E, 0x815B0000, 0x4C6F6E67, 0x2053686F, 0x74000000, 0x838D8393,  /* fzgx-allow: A1 retail data bytes */
    0x834F8140, 0x83568387, 0x83628367, 0x0, 0x53616C76, 0x6174696F, 0x6E000000, 0x8354838B,
    0x83788343, 0x83568387, 0x83930000, 0x536C6569, 0x706E6972, 0x0, 0x8358838C, 0x83438376,
    0x836A838B, 0x0, 0x456D6572, 0x616C6420, 0x50656761, 0x73757300, 0x83478381, 0x8389838B,
    0x83682083, 0x79834B83, 0x54835800, 0x4D617374, 0x65722057, 0x6F726B00, 0x837D8358, 0x835E815B,
    0x8140838F, 0x815B834E, 0x0, 0x56616E20, 0x47756172, 0x64000000, 0x83948340, 0x83938140,  /* fzgx-allow: A1 retail data bytes */
    0x834B815B, 0x83680000, 0x53706C61, 0x7368204D, 0x65726D61, 0x69640000, 0x83588376, 0x83898362,
    0x83568385, 0x20837D81, 0x5B838183, 0x43836800, 0x41717561, 0x20477269, 0x6666696E, 0x0,
    0x8341834E, 0x83418140, 0x834F838A, 0x83748342, 0x83930000, 0x54757262, 0x756C656E, 0x63650000,
    0x835E815B, 0x83728385, 0x83898393, 0x83580000, 0x4865726D, 0x69742043, 0x72616200, 0x836E815B,
    0x837E8362, 0x83672083, 0x4E838983, 0x75000000, 0x41737472, 0x6F205363, 0x6F727069, 0x6F6E0000,
    0x83418358, 0x8367838D, 0x81408358, 0x8352815B, 0x83738349, 0x83930000, 0x50726F6D, 0x696E656E,  /* fzgx-allow: A1 retail data bytes */
    0x63650000, 0x8376838D, 0x837E836C, 0x83938358, 0x0, 0x456C2044, 0x6F726164, 0x6F000000,
    0x8347838B, 0x20836883, 0x89815B83, 0x68000000, 0x50617065, 0x72204372, 0x61667400, 0x8379815B,
    0x8370815B, 0x8140834E, 0x83898374, 0x83670000, 0x44726167, 0x6F6F6E00, 0x83688389, 0x834F815B,  /* fzgx-allow: A1 retail data bytes */
    0x83930000, 0x4A756E6B, 0x20526964, 0x65720000, 0x83578383, 0x8393834E, 0x81408389, 0x8343835F,  /* fzgx-allow: A1 retail data bytes */
    0x815B0000, 0x47726F75, 0x6E642057, 0x61766500, 0x834F8389, 0x83938368, 0x81408345, 0x83468343,  /* fzgx-allow: A1 retail data bytes */
    0x83750000, 0x46616E74, 0x61736973, 0x74610000, 0x83748340, 0x8393835E, 0x83578358, 0x835E0000
};
static uptr fn_1_14FDAC__fzgx_pool_data_lbl_1_data_43E78_9A0[464] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    (uptr)lbl_1_data_43E78__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E88__fzgx_offset_0, (uptr)lbl_1_data_43E9C__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0,
    (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43EA8__fzgx_offset_0, (uptr)lbl_1_data_43EB8__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0,
    (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43EC8__fzgx_offset_0, (uptr)lbl_1_data_43EE8__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43EF4__fzgx_offset_0,
    (uptr)lbl_1_data_43F08__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43F18__fzgx_offset_0, (uptr)lbl_1_data_43F2C__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0,
    (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43F38__fzgx_offset_0, (uptr)lbl_1_data_43F4C__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0,
    (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43F54__fzgx_offset_0, (uptr)lbl_1_data_43F64__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43F74__fzgx_offset_0,
    (uptr)lbl_1_data_43F84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43F90__fzgx_offset_0, (uptr)lbl_1_data_43FA0__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0,
    (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43FB0__fzgx_offset_0, (uptr)lbl_1_data_43FC8__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0,
    (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43FD8__fzgx_offset_0, (uptr)lbl_1_data_43FEC__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43FF8__fzgx_offset_0,
    (uptr)lbl_1_data_44008__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_44018__fzgx_offset_0, (uptr)lbl_1_data_44030__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0,
    (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_44038__fzgx_offset_0, (uptr)lbl_1_data_44048__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0,
    (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_44054__fzgx_offset_0, (uptr)lbl_1_data_44064__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_44070__fzgx_offset_0,
    (uptr)lbl_1_data_44084__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_44090__fzgx_offset_0, (uptr)lbl_1_data_440A4__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0,
    (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_440B0__fzgx_offset_0, (uptr)lbl_1_data_440C0__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0,
    (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_440CC__fzgx_offset_0, (uptr)lbl_1_data_440DC__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_440EC__fzgx_offset_0,
    (uptr)lbl_1_data_44100__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_4410C__fzgx_offset_0, (uptr)lbl_1_data_44120__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0,
    (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_4412C__fzgx_offset_0, (uptr)lbl_1_data_44138__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0,
    (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_44144__fzgx_offset_0, (uptr)lbl_1_data_44154__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_44160__fzgx_offset_0,
    (uptr)lbl_1_data_44170__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_4417C__fzgx_offset_0, (uptr)lbl_1_data_4418C__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0,
    (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_4419C__fzgx_offset_0, (uptr)lbl_1_data_441AC__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0,
    (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_441B8__fzgx_offset_0, (uptr)lbl_1_data_441D0__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_441DC__fzgx_offset_0,
    (uptr)lbl_1_data_441EC__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_441F8__fzgx_offset_0, (uptr)lbl_1_data_4420C__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0,
    (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_44220__fzgx_offset_0, (uptr)lbl_1_data_4423C__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0,
    (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_44244__fzgx_offset_0, (uptr)lbl_1_data_44250__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_44260__fzgx_offset_0,
    (uptr)lbl_1_data_44270__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_4427C__fzgx_offset_0, (uptr)lbl_1_data_44290__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0,
    (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_4429C__fzgx_offset_0, (uptr)lbl_1_data_442AC__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0,
    (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_442BC__fzgx_offset_0, (uptr)lbl_1_data_442D0__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_442E0__fzgx_offset_0,
    (uptr)lbl_1_data_442F4__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_44304__fzgx_offset_0, (uptr)lbl_1_data_4431C__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0,
    (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_44328__fzgx_offset_0, (uptr)lbl_1_data_4433C__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0,
    (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_4434C__fzgx_offset_0, (uptr)lbl_1_data_44360__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_4436C__fzgx_offset_0,
    (uptr)lbl_1_data_44378__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_44384__fzgx_offset_0, (uptr)lbl_1_data_44394__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0,
    (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_443A4__fzgx_offset_0, (uptr)lbl_1_data_443B8__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0,
    (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_443C8__fzgx_offset_0, (uptr)lbl_1_data_443DC__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_443EC__fzgx_offset_0,
    (uptr)lbl_1_data_44400__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_44410__fzgx_offset_0, (uptr)lbl_1_data_44424__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0,
    (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_44430__fzgx_offset_0, (uptr)lbl_1_data_44444__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0,
    (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_44450__fzgx_offset_0, (uptr)lbl_1_data_4445C__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_44468__fzgx_offset_0,
    (uptr)lbl_1_data_44478__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_4448C__fzgx_offset_0, (uptr)lbl_1_data_444AC__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0,
    (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_444BC__fzgx_offset_0, (uptr)lbl_1_data_444D0__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0,
    (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_444DC__fzgx_offset_0, (uptr)lbl_1_data_444F0__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_444F8__fzgx_offset_0,
    (uptr)lbl_1_data_44504__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_44510__fzgx_offset_0, (uptr)lbl_1_data_44520__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0,
    (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_4452C__fzgx_offset_0, (uptr)lbl_1_data_4453C__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0,
    (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_44548__fzgx_offset_0, (uptr)lbl_1_data_44558__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_44568__fzgx_offset_0,
    (uptr)lbl_1_data_4457C__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_4458C__fzgx_offset_0, (uptr)lbl_1_data_445A8__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0,
    (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_445B8__fzgx_offset_0, (uptr)lbl_1_data_445CC__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0,
    (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_445D8__fzgx_offset_0, (uptr)lbl_1_data_445E8__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_445F4__fzgx_offset_0,
    (uptr)lbl_1_data_44608__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_44614__fzgx_offset_0, (uptr)lbl_1_data_44624__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0,
    (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_44630__fzgx_offset_0, (uptr)lbl_1_data_44640__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0,
    (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_44650__fzgx_offset_0, (uptr)lbl_1_data_44664__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_44670__fzgx_offset_0,
    (uptr)lbl_1_data_44684__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_44690__fzgx_offset_0, (uptr)lbl_1_data_446A0__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0,
    (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_446B0__fzgx_offset_0, (uptr)lbl_1_data_446C8__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0,
    (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_446D8__fzgx_offset_0, (uptr)lbl_1_data_446EC__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_446F8__fzgx_offset_0,
    (uptr)lbl_1_data_44708__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_44714__fzgx_offset_0, (uptr)lbl_1_data_44728__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0,
    (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_44738__fzgx_offset_0, (uptr)lbl_1_data_44750__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0,
    (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_4475C__fzgx_offset_0, (uptr)lbl_1_data_4476C__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_44778__fzgx_offset_0,
    (uptr)lbl_1_data_44788__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_44794__fzgx_offset_0, (uptr)lbl_1_data_447A8__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0,
    (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_447B0__fzgx_offset_0, (uptr)lbl_1_data_447BC__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0,
    (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_447C8__fzgx_offset_0, (uptr)lbl_1_data_447DC__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_447E8__fzgx_offset_0,
    (uptr)lbl_1_data_447FC__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_43E84__fzgx_offset_0, (uptr)lbl_1_data_44808__fzgx_offset_0, 0xFFFFFFFF, 0xFFFFFFFF
};
static uptr fn_1_14FDAC__fzgx_pool_data_lbl_1_data_44F58[1234] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x42445930, 0x31000000, 0x42445930, 0x32000000, 0x42445930, 0x33000000, 0x42445930, 0x34000000,
    0x42445930, 0x35000000, 0x42445930, 0x36000000, 0x42445930, 0x37000000, 0x42445930, 0x38000000,
    0x42445930, 0x39000000, 0x42445931, 0x30000000, 0x42445931, 0x31000000, 0x42445931, 0x32000000,
    0x42445931, 0x33000000, 0x42445931, 0x34000000, 0x42445931, 0x35000000, 0x42445931, 0x36000000,
    0x42445931, 0x37000000, 0x42445931, 0x38000000, 0x42445931, 0x39000000, 0x42445932, 0x30000000,
    0x42445932, 0x31000000, 0x42445932, 0x32000000, 0x42445932, 0x33000000, 0x42445932, 0x34000000,
    0x42445932, 0x35000000, 0x43505430, 0x31000000, 0x43505430, 0x32000000, 0x43505430, 0x33000000,
    0x43505430, 0x34000000, 0x43505430, 0x35000000, 0x43505430, 0x36000000, 0x43505430, 0x37000000,
    0x43505430, 0x38000000, 0x43505430, 0x39000000, 0x43505431, 0x30000000, 0x43505431, 0x31000000,
    0x43505431, 0x32000000, 0x43505431, 0x33000000, 0x43505431, 0x34000000, 0x43505431, 0x35000000,
    0x43505431, 0x36000000, 0x43505431, 0x37000000, 0x43505431, 0x38000000, 0x43505431, 0x39000000,
    0x43505432, 0x30000000, 0x43505432, 0x31000000, 0x43505432, 0x32000000, 0x43505432, 0x33000000,
    0x43505432, 0x34000000, 0x43505432, 0x35000000, 0x42535430, 0x31000000, 0x42535430, 0x32000000,
    0x42535430, 0x33000000, 0x42535430, 0x34000000, 0x42535430, 0x35000000, 0x42535430, 0x36000000,
    0x42535430, 0x37000000, 0x42535430, 0x38000000, 0x42535430, 0x39000000, 0x42535431, 0x30000000,
    0x42535431, 0x31000000, 0x42535431, 0x32000000, 0x42535431, 0x33000000, 0x42535431, 0x34000000,
    0x42535431, 0x35000000, 0x42535431, 0x36000000, 0x42535431, 0x37000000, 0x42535431, 0x38000000,
    0x42535431, 0x39000000, 0x42535432, 0x30000000, 0x42535432, 0x31000000, 0x42535432, 0x32000000,
    0x42535432, 0x33000000, 0x42535432, 0x34000000, 0x42535432, 0x35000000, 0x70617274, 0x735F2573,
    0x2E676D61, 0x0, 0x70617274, 0x735F2573, 0x5F302564, 0x2E676D61, 0x0, 0x70617274,
    0x735F2573, 0x2E666D69, 0x0, 0x76656869, 0x636C652F, 0x0, 0x63617263, 0x6D6E7465,
    0x782E7470, 0x6C000000, 0x2E2E0000, 0x76656869, 0x636C655F, 0x70617274, 0x732F0000, (uptr)fn_1_14E8A4__fzgx_offset_0,
    (uptr)fn_1_14E8CC__fzgx_offset_0, (uptr)fn_1_14E8F4__fzgx_offset_0, (uptr)fn_1_14E91C__fzgx_offset_0, (uptr)fn_1_14E944__fzgx_offset_0, (uptr)fn_1_14E96C__fzgx_offset_0, (uptr)fn_1_14E9A8__fzgx_offset_0, 0x43000000, 0x83668374,
    0x8348838B, 0x83678F87, 0x0, 0x50000000, 0x837C8343, 0x83938367, 0x8F870000, 0x52500000,
    0x837C8343, 0x83938367, 0x8B748F87, 0x0, 0x90AB945C, 0x8F870000, 0x90AB945C, 0x8B748F87,
    0x0, 0x57000000, 0x83458347, 0x83438367, 0x8F870000, 0x52570000, 0x83458347, 0x83438367,
    0x8B748F87, 0x0, 0x42726176, 0x65204561, 0x676C6520, 0x53747269, 0x6B652043, 0x6F6E646F,
    0x72000000, 0x8375838C, 0x83438375, 0x20834381, 0x5B834F83, 0x8B208358, 0x83678389, 0x8343834E,
    0x20835283, 0x93836883, 0x8B000000, 0x47616C61, 0x78792046, 0x616C636F, 0x6E20436F, 0x736D6F20,
    0x54657263, 0x656C0000, 0x834D8383, 0x8389834E, 0x8356815B, 0x20837483, 0x40838B83, 0x52839320,
    0x83528358, 0x83822083, 0x5E815B83, 0x5A838B00, 0x4769616E, 0x7420506C, 0x616E6574, 0x20436F73,
    0x6D696320, 0x43697263, 0x6C650000, 0x83578383, 0x83438341, 0x83938367, 0x20837683, 0x89836C83,
    0x62836720, 0x83528359, 0x837E8362, 0x834E2083, 0x54815B83, 0x4E838B00, 0x4D656761, 0x6C6F2043,
    0x72756973, 0x65722048, 0x65617679, 0x20427275, 0x69736572, 0x0, 0x8381834B, 0x838D2083,
    0x4E838B81, 0x5B835581, 0x5B208377, 0x8372815B, 0x20837583, 0x8B815B83, 0x55815B00, 0x53706C61,
    0x73682057, 0x68616C65, 0x20466C75, 0x73682047, 0x72616D70, 0x75730000, 0x83588376, 0x83898362,
    0x83568385, 0x20837A83, 0x47815B83, 0x8B208374, 0x83898362, 0x83568385, 0x20834F83, 0x89839383,
    0x70835800, 0x57696C64, 0x20436861, 0x72696F74, 0x20537472, 0x6F6E6720, 0x54616E6B, 0x0,
    0x838F8343, 0x838B8368, 0x20836083, 0x83838A83, 0x49836283, 0x67208358, 0x8367838D, 0x8393834F,
    0x20835E83, 0x93834E00, 0x56616C69, 0x616E7420, 0x4A616775, 0x61722042, 0x65727365, 0x726B2050,
    0x616E7468, 0x65720000, 0x836F838A, 0x83418393, 0x83672083, 0x57838383, 0x4B815B20, 0x836F815B,
    0x8354834E, 0x20837083, 0x93835481, 0x5B000000, 0x486F6C79, 0x20537069, 0x64657220, 0x53616372,
    0x65642047, 0x6C696465, 0x72000000, 0x837A815B, 0x838A815B, 0x20835883, 0x70834383, 0x5F815B20,
    0x835A8343, 0x834E838A, 0x83628368, 0x20834F83, 0x89834383, 0x5F815B00, 0x426C6F6F, 0x64205261,
    0x76656E20, 0x536C6173, 0x68204372, 0x6F770000, 0x83758389, 0x83628368, 0x20838C83, 0x43837583,
    0x93208358, 0x83898362, 0x83568385, 0x20834E83, 0x8D834500, 0x46756E6E, 0x79205377, 0x616C6C6F,
    0x77205072, 0x65747479, 0x20506967, 0x656F6E00, 0x83748340, 0x836A815B, 0x20835883, 0x8F838D81,
    0x5B208376, 0x838A8365, 0x8342815B, 0x20837383, 0x57838783, 0x93000000, 0x4F707469, 0x63616C20,
    0x57696E67, 0x2050686F, 0x746F6E20, 0x426C6164, 0x65000000, 0x83498376, 0x83658342, 0x834A838B,
    0x20834583, 0x42839383, 0x4F208374, 0x83488367, 0x83932083, 0x75838C81, 0x5B836800, 0x4D616420,
    0x42756C6C, 0x20526F77, 0x64792042, 0x6565746C, 0x65000000, 0x837D8362, 0x83682083, 0x75838B20,
    0x83898345, 0x83668342, 0x20837281, 0x5B836783, 0x8B000000, 0x42696720, 0x54797261, 0x6E74204A,
    0x756D626F, 0x20456D70, 0x65726F72, 0x0, 0x83728362, 0x834F2083, 0x5E834383, 0x89839383,
    0x67208357, 0x83838393, 0x837B2083, 0x47839383, 0x79838981, 0x5B000000, 0x4772616E, 0x64204261,
    0x73652047, 0x72656174, 0x2047656E, 0x6572616C, 0x0, 0x834F8389, 0x83938368, 0x20837881,
    0x5B835820, 0x834F838C, 0x815B8367, 0x20835783, 0x46836C83, 0x89838B00, 0x46697265, 0x20576F6C,  /* fzgx-allow: A1 retail data bytes */
    0x66204275, 0x726E696E, 0x6720436F, 0x796F7465, 0x0, 0x83748340, 0x83438384, 0x815B2083,  /* fzgx-allow: A1 retail data bytes */
    0x45838B83, 0x7420836F, 0x815B836A, 0x8393834F, 0x20835283, 0x88815B83, 0x65000000, 0x44726561,  /* fzgx-allow: A1 retail data bytes */
    0x64204861, 0x6D6D6572, 0x2047616C, 0x6C616E74, 0x2047616E, 0x746C6574, 0x0, 0x8368838C,
    0x83628368, 0x20836E83, 0x93837D81, 0x5B20834B, 0x815B8389, 0x83938367, 0x20834B83, 0x93836783,  /* fzgx-allow: A1 retail data bytes */
    0x8C836283, 0x67000000, 0x53696C76, 0x65722053, 0x776F7264, 0x20417263, 0x68204A61, 0x76656C69,
    0x6E000000, 0x8356838B, 0x836F815B, 0x20835C81, 0x5B836820, 0x8341815B, 0x834E2083, 0x57838383,
    0x78838A83, 0x93000000, 0x52616765, 0x204B6E69, 0x67687420, 0x53746F72, 0x6D792042, 0x6F756E63,
    0x65720000, 0x838C8343, 0x83572083, 0x69834383, 0x67208358, 0x8367815B, 0x837E815B, 0x20836F83,
    0x45839383, 0x54815B00, 0x52617069, 0x64204261, 0x7272656C, 0x2053686F, 0x636B204D, 0x61676E75,
    0x6D000000, 0x83898373, 0x83628368, 0x20836F83, 0x8C838B20, 0x83568387, 0x8362834E, 0x20837D83,
    0x4F836983, 0x80000000, 0x536B7920, 0x486F7273, 0x65204163, 0x726F204D, 0x75737461, 0x6E670000,  /* fzgx-allow: A1 retail data bytes */
    0x8358834A, 0x83432083, 0x7A815B83, 0x58208341, 0x834E838D, 0x20838083, 0x58835E83, 0x93834F00,
    0x41717561, 0x20476F6F, 0x73652046, 0x726F7374, 0x20447261, 0x6B650000, 0x8341834E, 0x83412083,
    0x4F815B83, 0x58208374, 0x838D8358, 0x83672083, 0x68838C83, 0x43834E00, 0x53706163, 0x65204361,
    0x6E636572, 0x20417374, 0x726F2043, 0x72616200, 0x83588379, 0x815B8358, 0x20834C83, 0x83839383,  /* fzgx-allow: A1 retail data bytes */
    0x54815B20, 0x83418358, 0x8367838D, 0x20834E83, 0x89837500, 0x4D657461, 0x6C205368, 0x656C6C20,
    0x53746565, 0x6C205475, 0x72746C65, 0x0, 0x8381835E, 0x838B2083, 0x56834683, 0x8B208358,
    0x83658342, 0x815B838B, 0x20835E81, 0x5B836783, 0x8B000000, 0x53706565, 0x64792044, 0x7261676F,  /* fzgx-allow: A1 retail data bytes */
    0x6E205175, 0x69636B20, 0x57797665, 0x726E0000, 0x83588373, 0x815B8366, 0x8342815B, 0x20836883,  /* fzgx-allow: A1 retail data bytes */
    0x89835383, 0x9320834E, 0x83438362, 0x834E2083, 0x8F834383, 0x6F815B83, 0x93000000, 0x4C696265,
    0x72747920, 0x4D616E74, 0x6120466C, 0x79696E67, 0x20537175, 0x69640000, 0x838A836F, 0x83658342,
    0x20837D83, 0x93835E20, 0x83748389, 0x83438393, 0x834F2083, 0x58834E83, 0x43836800, 0x576F6E64,
    0x65722057, 0x6F726D20, 0x4D697261, 0x636C6520, 0x496E7365, 0x63740000, 0x838F8393, 0x835F815B,
    0x20838F81, 0x5B838020, 0x837E8389, 0x834E838B, 0x20834383, 0x93835A83, 0x4E836700, 0x52757368,
    0x20437963, 0x6C6F6E65, 0x20446173, 0x68205477, 0x69737465, 0x72000000, 0x83898362, 0x83568385,
    0x20835483, 0x43834E83, 0x8D839320, 0x835F8362, 0x83568385, 0x20836383, 0x43835883, 0x5E815B00,
    0x436F6D62, 0x61742043, 0x616E6E6F, 0x6E20546F, 0x726E6164, 0x6F204D61, 0x73746572, 0x0,
    0x83528393, 0x836F8362, 0x83672083, 0x4C838383, 0x6D839320, 0x8367838B, 0x836C815B, 0x83682083,
    0x7D835883, 0x5E815B00, 0x4D757363, 0x6C652047, 0x6F72696C, 0x6C612053, 0x70696379, 0x20547573,
    0x6B000000, 0x837D8362, 0x8358838B, 0x20835383, 0x8A838920, 0x83588370, 0x83438356, 0x815B2083,  /* fzgx-allow: A1 retail data bytes */
    0x5E835883, 0x4E000000, 0x43796265, 0x7220466F, 0x78204A65, 0x74205669, 0x78656E00, 0x83548343,
    0x836F815B, 0x20837483, 0x48836283, 0x4E835820, 0x83578346, 0x83628367, 0x20837283, 0x4E835A83,
    0x93000000, 0x48656174, 0x20536E61, 0x6B652046, 0x6C616D65, 0x204C697A, 0x61726400, 0x8371815B,
    0x83672083, 0x58836C81, 0x5B834E20, 0x8374838C, 0x83438380, 0x20838A83, 0x55815B83, 0x68000000,
    0x52617665, 0x20447269, 0x66746572, 0x20416374, 0x69766520, 0x47616D62, 0x6C657200, 0x838C8343,
    0x83752083, 0x68838A83, 0x74835E81, 0x5B208341, 0x834E8365, 0x83428375, 0x20834D83, 0x83839383,
    0x75838981, 0x5B000000, 0x41657269, 0x616C2042, 0x756C6C65, 0x74204169, 0x72205368, 0x6F740000,
    0x83478341, 0x838A8341, 0x838B2083, 0x6F838C83, 0x62836720, 0x83478341, 0x815B2083, 0x56838783,  /* fzgx-allow: A1 retail data bytes */
    0x62836700, 0x53706172, 0x6B204269, 0x72642050, 0x6C61736D, 0x61204B69, 0x74650000, 0x83588370,
    0x815B834E, 0x20836F81, 0x5B836820, 0x83768389, 0x8359837D, 0x20834A83, 0x43836700, 0x426C6173,  /* fzgx-allow: A1 retail data bytes */
    0x74204361, 0x6D656C20, 0x426C617A, 0x65204769, 0x72616666, 0x65000000, 0x83758389, 0x83588367,
    0x20834C83, 0x83838183, 0x8B208375, 0x838C8343, 0x83592083, 0x57838983, 0x74000000, 0x4461726B,
    0x20436861, 0x73657220, 0x53686164, 0x6F772053, 0x6E697065, 0x72000000, 0x835F815B, 0x834E2083,
    0x60834683, 0x43835481, 0x5B208356, 0x83838368, 0x83452083, 0x58836983, 0x43837081, 0x5B000000,
    0x4761726E, 0x65742050, 0x68616E74, 0x6F6D204A, 0x6577656C, 0x204D6972, 0x61676500, 0x834B815B,
    0x836C8362, 0x83672083, 0x74834083, 0x93836783, 0x80208357, 0x83858347, 0x838B2083, 0x7E838981,  /* fzgx-allow: A1 retail data bytes */
    0x5B835783, 0x85000000, 0x42726967, 0x68742053, 0x70656172, 0x20536869, 0x6E696E67, 0x204C616E,
    0x63657200, 0x83758389, 0x83438367, 0x20835883, 0x73834181, 0x5B208356, 0x83838343, 0x836A8393,
    0x834F2083, 0x89839383, 0x54815B00, 0x48797065, 0x72205374, 0x7265616D, 0x20426174, 0x746C6520,
    0x566F7274, 0x65780000, 0x836E8343, 0x8370815B, 0x20835883, 0x67838A81, 0x5B838020, 0x836F8367,
    0x838B2083, 0x7B838B83, 0x65836283, 0x4E835800, 0x53757065, 0x72204C79, 0x6E782055, 0x6C747261,
    0x204C6567, 0x696F6E00, 0x8358815B, 0x8370815B, 0x20838A83, 0x93834E83, 0x58208345, 0x838B8367,
    0x83892083, 0x8C834D83, 0x49839300, 0x43727973, 0x74616C20, 0x45676720, 0x526F7961, 0x6C205269,
    0x64657200, 0x834E838A, 0x8358835E, 0x838B2083, 0x47836283, 0x4F20838D, 0x83438384, 0x838B2083,
    0x89834383, 0x5F815B00, 0x57696E64, 0x79205368, 0x61726B20, 0x536C6173, 0x68205479, 0x70686F6F,
    0x6E000000, 0x83458343, 0x83938366, 0x83422083, 0x56838381, 0x5B834E20, 0x83588389, 0x83628356,
    0x83852083, 0x5E834383, 0x74815B83, 0x93000000, 0x52656420, 0x52657820, 0x4372696D, 0x736F6E20,
    0x4B696E67, 0x0, 0x838C8362, 0x83682083, 0x8C836283, 0x4E835820, 0x834E838A, 0x8380835D,
    0x83932083, 0x4C839383, 0x4F000000, 0x536F6E69, 0x6320536F, 0x6C646965, 0x72204869, 0x67687761,
    0x79204669, 0x67687465, 0x72000000, 0x835C836A, 0x8362834E, 0x20835C83, 0x8B835783, 0x83815B20,
    0x836E8343, 0x83458346, 0x83432083, 0x74834083, 0x43835E81, 0x5B000000, 0x4D617869, 0x6D756D20,
    0x53746172, 0x204F6D65, 0x67612057, 0x697A6172, 0x64000000, 0x837D834C, 0x8356837D, 0x83802083,
    0x58835E81, 0x5B208349, 0x8381834B, 0x20834583, 0x42835581, 0x5B836800, 0x4D6F6F6E, 0x20536E61,
    0x696C204C, 0x756E6172, 0x204C6F62, 0x73746572, 0x0, 0x8380815B, 0x83932083, 0x58836C83,
    0x43838B20, 0x838B8369, 0x815B2083, 0x8D837583, 0x58835E81, 0x5B000000, 0x4372617A, 0x79204275,  /* fzgx-allow: A1 retail data bytes */
    0x6666616C, 0x6F204D69, 0x67687479, 0x20426973, 0x6F6E0000, 0x834E838C, 0x83438357, 0x815B2083,  /* fzgx-allow: A1 retail data bytes */
    0x6F836283, 0x74834083, 0x8D815B20, 0x837D8343, 0x83658342, 0x815B2083, 0x6F834383, 0x5C839300,  /* fzgx-allow: A1 retail data bytes */
    0x53637564, 0x20566970, 0x6572204D, 0x69737479, 0x20536572, 0x70656E74, 0x0, 0x8358834A,
    0x83628368, 0x20836F83, 0x43837081, 0x5B20837E, 0x83588365, 0x83422083, 0x54815B83, 0x79839383,
    0x67000000, 0x526F756E, 0x64204469, 0x736B2046, 0x6C617420, 0x53617563, 0x65720000, 0x83898345,
    0x83938368, 0x20836683, 0x42835883, 0x4E208374, 0x83898362, 0x83672083, 0x5C815B83, 0x54815B00,
    0x456E6572, 0x67792043, 0x72657374, 0x20466576, 0x65722055, 0x6E69636F, 0x726E0000, 0x83478369,
    0x8357815B, 0x20834E83, 0x8C835883, 0x67208374, 0x8342815B, 0x836F815B, 0x20838683, 0x6A835281,
    0x5B839300, 0x4575726F, 0x73202D30, 0x31000000, 0x83478345, 0x838D8358, 0x2D303100, 0x54726961,
    0x6E676C65, 0x202D4754, 0x202D4754, 0x0, 0x83678389, 0x83438341, 0x8393834F, 0x838B2047,
    0x54204754, 0x0, 0x56656C6F, 0x63697479, 0x202D4A20, 0x2D4A0000, 0x8378838D, 0x83568365,
    0x8342204A, 0x204A0000, 0x53756E72, 0x69736520, 0x31343000, 0x83548393, 0x83898343, 0x83592031,
    0x34300000, 0x53617475, 0x726E202D, 0x53470000, 0x8354835E, 0x815B8393, 0x20534700, 0x426C7573,  /* fzgx-allow: A1 retail data bytes */
    0x74657220, 0x2D58202D, 0x58000000, 0x83758389, 0x8358835E, 0x815B2058, 0x20580000, 0x44657669,  /* fzgx-allow: A1 retail data bytes */
    0x6C666973, 0x68202D52, 0x58202D52, 0x58000000, 0x83668372, 0x838B8374, 0x83428362, 0x83568385,
    0x20525820, 0x52580000, 0x4D617273, 0x202D4558, 0x202D4558, 0x0, 0x837D815B, 0x83592045,
    0x58204558, 0x0, 0x54697461, 0x6E202D47, 0x34202D47, 0x34000000, 0x835E8343, 0x835E8393,
    0x20473420, 0x47340000, 0x45787472, 0x656D6520, 0x2D5A5A20, 0x2D5A5A00, 0x8347834E, 0x83588367,
    0x838A815B, 0x8380205A, 0x5A205A5A, 0x0, 0x5468756E, 0x64657262, 0x6F6C7420, 0x2D563220,
    0x2D563200, 0x83548393, 0x835F815B, 0x837B838B, 0x83672056, 0x32205632, 0x0, 0x426F7865,
    0x72202D32, 0x43000000, 0x837B834E, 0x8354815B, 0x20324300, 0x53687574, 0x746C6520, 0x2D4D3220,
    0x2D4D3200, 0x83568383, 0x8367838B, 0x204D3220, 0x4D320000, 0x50756E69, 0x73686572, 0x202D3458,
    0x202D3458, 0x0, 0x8370836A, 0x83568383, 0x815B2034, 0x58203458, 0x0, 0x53636F72,  /* fzgx-allow: A1 retail data bytes */
    0x70696F6E, 0x202D5220, 0x2D520000, 0x83588352, 0x815B8373, 0x83498393, 0x20522052, 0x0,  /* fzgx-allow: A1 retail data bytes */
    0x52616964, 0x656E202D, 0x3838202D, 0x38380000, 0x83898343, 0x83668393, 0x20383820, 0x38380000,
    0x496D7075, 0x6C736520, 0x32323000, 0x83438393, 0x8370838B, 0x83582032, 0x32300000, 0x42617A6F,
    0x6F6B6120, 0x2D595300, 0x836F8359, 0x815B834A, 0x20595300, 0x4D657465, 0x6F72202D, 0x5252202D,  /* fzgx-allow: A1 retail data bytes */
    0x52520000, 0x83818365, 0x83492052, 0x52205252, 0x0, 0x54696765, 0x72202D52, 0x5A000000,
    0x835E8343, 0x834B815B, 0x20525A00, 0x486F726E, 0x6574202D, 0x4658202D, 0x46580000, 0x837A815B,
    0x836C8362, 0x83672046, 0x58204658, 0x0, 0x4A757069, 0x74657220, 0x2D510000, 0x83578385,
    0x8373835E, 0x815B2051, 0x0, 0x436F6D65, 0x74202D56, 0x202D5600, 0x83528381, 0x83628367,  /* fzgx-allow: A1 retail data bytes */
    0x20562056, 0x0, 0x43726F77, 0x6E202D37, 0x37202D37, 0x37000000, 0x834E8389, 0x83458393,
    0x20373720, 0x37370000, 0x54726970, 0x6C65202D, 0x5A202D5A, 0x0, 0x8367838A, 0x8376838B,
    0x205A205A, 0x0
};
#ifdef __MWERKS__
static u32 fn_1_14FDAC__fzgx_pool_data_lbl_1_data_462A0[1] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x20000000
};
#else
FZGX_OWNER(lbl_1_data_462A0);
#define fn_1_14FDAC__fzgx_pool_data_lbl_1_data_462A0 ((u32 *)(lbl_1_data_462A0__fzgx_owner + 0x0))
#endif
static uptr fn_1_14FDAC__fzgx_pool_data_lbl_1_data_462A4[45 + 19] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x25730000, 0x25732573, 0x0, 0x25732025, 0x73000000, 0x412B0000, 0x41000000, 0x422B0000,
    0x42000000, 0x432B0000, 0x442B0000, 0x44000000, 0x452B0000, 0x45000000, (uptr)fn_1_14EE00__fzgx_offset_64, (uptr)fn_1_14EE00__fzgx_offset_88,
    (uptr)fn_1_14EE00__fzgx_offset_6C, (uptr)fn_1_14EE00__fzgx_offset_88, (uptr)fn_1_14EE00__fzgx_offset_74, (uptr)fn_1_14EE00__fzgx_offset_88, (uptr)fn_1_14EE00__fzgx_offset_7C, (uptr)fn_1_14EE00__fzgx_offset_88, (uptr)fn_1_14EE00__fzgx_offset_84, 0x426F6479,
    0x0, 0x837B8366, 0x83420000, 0x436F636B, 0x50697400, 0x83528362, 0x834E8373, 0x83628367,
    0x0, 0x426F6F73, 0x74000000, 0x8375815B, 0x83588367, 0x0, 0x70617274, 0x735F2573,
    0x2E74706C, 0x0, 0x43757374, 0x6F6D697A, 0x65000000
};
#ifdef __MWERKS__
static u32 fn_1_14FDAC__fzgx_pool_data_lbl_1_data_43E78_24E0[28] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x25732025, 0x73257300, 0x70617274, 0x735F2573, 0x5F302564, 0x656D622E, 0x676D6100, 0x70617274,
    0x735F2573, 0x5F656D62, 0x2E676D61, 0x0, 0x505B2564, 0x5D3A2025, 0x73202C20, 0x2573202C,
    0x2025730A, 0x0, 0x505B2564, 0x5D20496E, 0x76616C69, 0x64202E2E, 0x2E0A0000, 0x25336420,
    0x0, 0x2533640A, 0x0, 0x0
};
#else
FZGX_OWNER(lbl_1_data_4634C);
#define fn_1_14FDAC__fzgx_pool_data_lbl_1_data_43E78_24E0 ((u32 *)(lbl_1_data_4634C__fzgx_owner + 0xC))
#endif
#pragma section code_type ".fzgxpool"
static void fn_1_14FEAC_fzgx_data_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: keeps the retail .data objects in retail order */
    s = *(u8 *)fn_1_14FDAC__fzgx_pool_data_lbl_1_data_43E78;
    s = *(u8 *)fn_1_14FDAC__fzgx_pool_data_lbl_1_data_43E78_9A0;
    s = *(u8 *)fn_1_14FDAC__fzgx_pool_data_lbl_1_data_44F58;
    s = *(u8 *)fn_1_14FDAC__fzgx_pool_data_lbl_1_data_462A0;
    s = *(u8 *)fn_1_14FDAC__fzgx_pool_data_lbl_1_data_462A4;
    s = *(u8 *)fn_1_14FDAC__fzgx_pool_data_lbl_1_data_43E78_24E0;
}
#pragma section code_type ".text"

char *fn_1_14FEAC(s16 arg0, s16 arg1, s16 arg2, char *out, s16 arg4) {
    s16 i;
    fn_1_14FEAC_NameCache *cache;
    s16 k;
    char *p0;
    char *p1;
    char *p2;
    u32 code;
    u32 flags;
    sptr n;
    s16 j;
    char *tok;
    char *str;
    char *s2;
    char *s1;
    uptr found;
    s16 idx;
    fn_1_14FEAC_NameFlags table;
    char part2[2][0x20];
    char part1[2][0x20];
    char part0[2][0x20];
    char name2[0x40];
    char name1[0x40];
    char name0[0x40];
    char tok0[0x40];
    char tok1[0x40];
    char tok2[0x40];
    s32 key;

    code = (arg0 << 10) | ((arg1 - 25) << 5) | (arg2 - 50);
    key = (s16)code;
    
    found = fn_8007E96C((uptr)&key, (uptr)lbl_1_bss_8E6B0, 77, 4, (Sig_fn_8007E96C_fn_8007E96C_Compare)fn_1_14FD6C);
    if (found == 0) {
        idx = -1;
    } else {
        idx = ((sptr)found - (sptr)lbl_1_bss_8E6B0) / 4;
    }
    if (idx != -1) {
        strcpy(out, ((char *(*)[6])fn_1_14FDAC__fzgx_pool_data_lbl_1_data_43E78_9A0)[idx][arg4]);
        goto done; /* share the final output return with the cache update path */
    }
    cache = (fn_1_14FEAC_NameCache *)lbl_1_bss_8E7E4;
    for (i = 0; i < 20; i++) {
        if (cache->entries[i].key == code && arg4 == cache->entries[i].id) {
            strcpy(out, cache->entries[i].str);
            return out;
        }
    }
    n = 0;
    table = *(fn_1_14FEAC_NameFlags *)lbl_1_rodata_99D8;
    flags = table.flags[arg2];
    if (flags & 8) {
        fn_1_14EBF8(arg0, name0, arg4);
    } else {
        fn_1_14EA74(arg0, name0, arg4);
    }
    if (flags & 4) {
        fn_1_14EBF8(arg2, name2, arg4);
    } else {
        fn_1_14EA74(arg2, name2, arg4);
    }
    if (flags & 0x10) {
        fn_1_14EBF8(arg1, name1, arg4);
    } else {
        fn_1_14EA74(arg1, name1, arg4);
    }
    p0 = part0[0];
    p1 = part1[0];
    p2 = part2[0];
    for (k = 0; k < 2; k++) {
        /* take the k-th token of each name, or the whole name if it has fewer */
        strcpy(tok0, name0);
        str = tok0;
        for (j = 0; (tok = strtok(str, (char *)((u8 *)fn_1_14FDAC__fzgx_pool_data_lbl_1_data_462A0))) != NULL; j++) {
            if (j == k) {
                strcpy(p0, tok);
                goto found0; /* token found: skip the whole-name fallback */
            }
            str = NULL;
        }
        strcpy(p0, name0);
found0:
        strcpy(tok1, name1);
        str = tok1;
        for (j = 0; (tok = strtok(str, (char *)((u8 *)fn_1_14FDAC__fzgx_pool_data_lbl_1_data_462A0))) != NULL; j++) {
            if (j == k) {
                strcpy(p1, tok);
                goto found1; /* token found: skip the whole-name fallback */
            }
            str = NULL;
        }
        strcpy(p1, name1);
found1:
        strcpy(tok2, name2);
        str = tok2;
        for (j = 0; (tok = strtok(str, (char *)((u8 *)fn_1_14FDAC__fzgx_pool_data_lbl_1_data_462A0))) != NULL; j++) {
            if (j == k) {
                strcpy(p2, tok);
                goto found2; /* token found: skip the whole-name fallback */
            }
            str = NULL;
        }
        strcpy(p2, name2);
found2:
        p0 += 0x20;
        p1 += 0x20;
        p2 += 0x20;
    }
    s1 = part0[0];
    s2 = part1[1];
    if (flags & 1) {
        s1 = part1[0];
        s2 = part0[1];
    }
    if (flags & 2) {
        n = (sptr)fn_1_14ED00(arg2, name2, arg4);
    }
    sprintf(out, (char *)((u8 *)fn_1_14FDAC__fzgx_pool_data_lbl_1_data_43E78_24E0), s1, s2, (char *)n);
    strcpy(cache->entries[cache->next].str, out);
    cache->entries[cache->next].key = code;
    cache->entries[cache->next].id = arg4;
    n = cache->next + 1;
    cache->next = (n > 19) ? 0 : ((n < 0) ? 19 : n);
done:
    return out;
}
/* fzgx:end fn_1_14FEAC */

/* fzgx:begin fn_1_1502BC */
struct fn_1_1502BC_Entry {
	void *a;
	void *b;
};

struct fn_1_1502BC_Group {
	struct fn_1_1502BC_Entry e[6];
};

static inline void fn_1_1502BC_load(struct fn_1_1502BC_Group *g, s16 v, s16 mask, char *data)
{
	s16 j;
	s16 k;
	struct Names names;
	char buf[64];

	names = lbl_1_rodata_CE10;

	for (j = 0; j < strlen((const char *)names.p[v]); j++) {
		u8 c = names.p[v][j];

		names.p[v][j] = (c == -1) ? -1 : lbl_8015B200[c];
	}

	for (k = 0; k < 3; k++) {
		if ((mask & (1 << k)) != 0 && g->e[k].a == 0) {
			if (k != 0) {
				sprintf(buf, FZGX_DATA_STR(data, 0x2534, lbl_1_data_4634C, 0x14), names.p[v], k + 1);
			} else {
				sprintf(buf, FZGX_DATA_STR(data, 0x2548, lbl_1_data_4634C, 0x28), names.p[v]);
			}
			g->e[k].b = 0;
			g->e[k].a = (void *)fn_1_12ADA0(buf, g->e[k].b);
			fn_1_8019C(g->e[k].a);
		}
	}
}

struct fn_1_1502BC_Group *fn_1_1502BC(struct fn_1_1502BC_Group *arg0, s16 *arg1, s16 arg2)
{
	char *data = (char *)lbl_1_data_43E78;
	s16 i;

	fn_1_12AB38(FZGX_DATA_STR(data, 5004, lbl_1_data_45204, 0));

	for (i = 0; i < 3; i++) {
		fn_1_1502BC_load(&arg0[i], arg1[i], arg2, data);
	}

	fn_1_12AB38(FZGX_DATA_STR(data, 5000, lbl_1_data_45200, 0));
	return arg0;
}
/* fzgx:end fn_1_1502BC */

/* fzgx:begin fn_1_150464 */
void fn_1_150464(uptr arg0) {
    uptr v2;
    uptr v1;
    s32 v0;
    struct { s32 value; } v3;
    uptr v4;
    uptr v5;
    v0 = 0;
    v1 = arg0;
    while ((s16)v0 < 3) {
    v2 = v1;
    v3.value = 0;
    while ((s16)v3.value < 3) {
    v4 = *(uptr *)(v2);
    if (v4 != 0) {
    fn_800711A8( ((struct Sig_fn_800711A8_fn_800711A8_Arg0 *)v4));
    *(uptr *)((u8 *)v2 + 0) = 0;
    }
    v5 = *(uptr *)((u8 *)v2 + sizeof(uptr));
    if (v5 != 0) {
    fn_80071718((void *)v5);
    *(uptr *)((u8 *)v2 + sizeof(uptr)) = 0;
    }
    v2 += 2 * sizeof(uptr);
    v3.value++;
    }
    v1 += 6 * 2 * sizeof(uptr);
    v0++;
    }
}
/* fzgx:end fn_1_150464 */
