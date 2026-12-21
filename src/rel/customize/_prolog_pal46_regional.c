/* PAL (GFZP01) code-only regional fragments of rel/customize/_prolog.c: the USA blocks of the functions whose PAL retail code is the same; file-scope data
   definitions are extern declarations (the data stays the retail one), symbol names are PAL's. USA does not build this file. */
#include "types.h"
/* a block compiled without this prologue (noprologue) keeps its own object views; the whole file declares the objects once */
#define PROLOG_C_PROLOGUE
#include "rel/main_rel/task_pool.h"
#include "fzgx_interior.h"
#include "fzgx_run.h"
#include "fzgx_endian.h"
#include "rel/customize/globals.h"
#include "rel/customize/customize_callback.h"
#include "rel/customize/customize_files.h"
#include "rel/customize/customize_entry.h"
#include "rel/main_rel/static_disp_record.h"
#include "rel/main_rel/game_mode.h"
#include "fzgx_layout.h"
/* one static-display set (0xA20 on PowerPC): a literal multiplier is scheduled differently from a sizeof expression */
#if FZGX_RETAIL_LAYOUT
#define PROLOG_STATIC_DISP_STRIDE 0xa20
#else
#define PROLOG_STATIC_DISP_STRIDE ((s32)sizeof(StaticDispSet))
#endif
typedef struct Fn3AF8Arg {
    s16 index;
} Fn3AF8Arg;
typedef struct {
    s32 unk_0;
    u8 unk_4;
} Obj_1_bss_970; /* RGBA bytes, passed by value to the font color calls */
typedef struct {
    u8 r, g, b, a;
} CustomizeColor;
/* lbl_1_bss_9F8: one 0x14-byte entry per pad port. Retail rereads the +0x8, +0x10 and +0x12
 * button words for every test, so they are volatile here. */
typedef struct {
    u16 unk_0;
    u16 unk_2;
    u8 pad_4[0x4];
    volatile u16 unk_8;  /* fzgx-allow: S2 volatile keeps the verified access order */
    u16 unk_A;
    u8 pad_C[0x4];
    volatile u16 unk_10;  /* fzgx-allow: S2 volatile keeps the verified access order */
    volatile u16 unk_12;  /* fzgx-allow: S2 volatile keeps the verified access order */
} CustomizePad;
typedef struct {
    u8 id;
    u8 pad_1[3];
    u32 object[1];
} CustomizePart;
typedef struct {
    s16 count;
    s16 items[26];
} CustomizeChoices; /* lbl_3_bss_20: the part selection being edited (0xD0 bytes) */
typedef struct {
    CustomizePart parts[3];
    s16 category;
    s16 variants[3];
    CustomizeChoices choices[3];
    s16 index;
    s16 scroll;
    s16 sel[3];
    s16 level;
    s16 machine;
} CustomizePanel; /* 0x36-byte entry view of lbl_3_bss_20 (fn_3_78C8 and fn_3_E64) */
typedef struct fn_3_78C8_CustomizeEntry {
    u8 pad[0x20];
    s16 count;
    s16 values[0x0a];
} fn_3_78C8_CustomizeEntry; /* lbl_3_data_1230: one scene per mode, its name and three handlers */
typedef struct {
    char name[32];
    void (*func[3])(void);
} CustomizeScene; /* lbl_3_bss_20860: one 0x440-byte entry per save slot */
#ifdef __MWERKS__
typedef struct {
    u8 pad_0[0x324];
    s32 unk_324;
    u8 pad_328[0x118];
} CustomizeEntry;
#endif
extern void fn_3_0(u32, s32);
extern int fn_3_AF8(Fn3AF8Arg *arg);
extern uptr lbl_1_bss_6D82C;
extern uptr lbl_1_bss_6EAD0;
extern u8 lbl_1_bss_7F0C0[0x5360];
#ifdef __MWERKS__
extern s16 lbl_1_bss_96A;
#endif
extern Obj_1_bss_970 lbl_1_bss_970;
extern CustomizePad lbl_1_bss_9F8[];
extern s32 lbl_3_bss_120[8];
extern CustomizePanel lbl_3_bss_20;
extern uptr lbl_3_bss_20854[3];
extern CustomizeEntry lbl_3_bss_20860[4];
extern u8 lbl_3_bss_21960[4 * sizeof(StaticDispSet)];
extern u8 lbl_3_bss_2437C[44];
extern u32 lbl_3_bss_243A8[6];
extern u32 lbl_3_bss_243C0[0x2070];
#if FZGX_RETAIL_LAYOUT
extern u32 lbl_3_bss_2C7C0[66624];
#else
#include "rel/customize/customize_slot.h"
extern struct CustomizeMachineSlots lbl_3_bss_2C7C0; /* the four slots' pointers widen */
#endif
extern s16 lbl_3_bss_6D8C0[600];
extern u32 lbl_3_bss_6DE20;
extern u8 lbl_3_bss_7DB60[0x520];
extern u8 lbl_3_bss_7E080[0x4];
extern s32 lbl_3_bss_8;
extern s32 lbl_3_data_11D4;
extern s32 lbl_3_data_11D8;
extern char lbl_3_data_15CC[5];
extern s32 lbl_3_data_B8;
extern const char * lbl_3_data_E80[12];
extern u8 lbl_3_rodata_1A4[0xa4];
extern u8 lbl_3_rodata_F8[0xa4];
extern u32 lbl_801A6410;
extern s32 lbl_801A66B4;
extern void fn_3_8F8(void);
extern void fn_3_BA0(void);
extern void fn_3_1308C(uptr *, uptr, uptr);
extern void fn_3_11F60(uptr, uptr);
extern void fn_1_A0680(void);
extern void fn_1_3CF0(void *, u32);
extern void fn_1_5124(uptr, uptr);
extern void fn_80074CF4(f32, f32, f32);
extern void OSReport(const char *format, ...);
extern void *memset(void *, int, size_t);
extern u16 fn_1_A5DB0(void);
extern u16 fn_1_A5D88(void);
extern void fn_1_411A4(u32);
extern u32 fn_1_7BA08(u16, u16, u16);
extern void fn_1_7BA48(u8 *buf);
extern s32 fn_1_465D0(const char *, s32);
extern void fn_1_545B8(void);
extern void fn_1_7BAF8(u8 *buf);
extern u32 lbl_801A66C8[];
extern void fn_3_11FA0(void);
extern void fn_3_130A8(void);
extern void fn_1_3C78(void);
extern void fn_1_41A8(void);
extern void fn_1_6400(void);
extern void fn_1_8D168(void *);
extern void fn_1_412A0(u32);
extern void fn_1_56298(f32, f32, f32, f32);
extern void fn_1_A0AA4(void);
extern s32 fn_1_46DC4(sptr);
extern void fn_1_53C9C(void *color, char *text, f32 x, f32 y, f32 scale, f32 spacing, f32 alpha);
extern void fn_3_968C(void);
extern void fn_3_60C8(void);
extern u8 fn_1_F8C50(s32);
extern void fn_3_7A30(void);
#ifdef __MWERKS__
extern void fzgx_pool_f32(f32);
extern void fzgx_pool_f64(f64);
extern void fzgx_pool_addr(void *);
#endif
extern void fn_3_2BFB4(void);
extern char lbl_3_data_15D8[];
extern void fn_3_3438(void);
extern u32 fn_1_B7F08(void);
extern s32 fn_1_F7954(void);
extern void fn_3_23524(void);
extern void fn_3_78C8(s32);
extern void fn_3_BA74(void);
extern s16 fn_1_F7B80(void);

typedef struct {
    u8 field_0;
    u8 pad[3];
    u32 field_4[1];
} fn_3_0_Part;
typedef struct {
    fn_3_0_Part parts[3];
    u8 pad_18[2];
    volatile s16 indices[3]; /* Preserve the retail reload after calls and stores. */
} fn_3_0_Bss20;
extern void fn_80008BA8(void *, void *, u32);
extern s16 fn_1_14F118(s16, s16);
extern s32 fn_1_F809C(s16);
extern s16 fn_1_14F090(s16, s16);
extern s16 fn_1_14F01C(s16);
extern u32 fn_1_151BE8(s16, s16);
extern s32 fn_1_8D690(s16);
inline void fn_3_0_helper(fn_3_0_Bss20 *bss20);
inline void fn_3_0_helper_b(fn_3_0_Bss20 *bss20);
inline void fn_3_0_helper_c(fn_3_0_Bss20 *bss20);
void fn_3_0(u32 arg0, s32 arg1);
#include "rel/customize/globals.h"
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} PrologVec;
typedef struct {
    s16 unk_0;
    s16 unk_2;
    s16 unk_4;
    s16 unk_6;
    u8 pad_8[4];
} PrologCourse;
#ifdef __MWERKS__
typedef struct {
    u8 pad_0[0x324];
    s32 unk_324;
    u8 pad_328[0x440 - 0x328];
} PrologRec;
#else
typedef CustomizeEntry PrologRec;
#endif
typedef struct {
    u32 flags;
    u16 unk_4;
    u16 unk_6;
    u16 unk_8;
    u16 unk_A;
    u8 pad_C[0x24];
} PrologF0;
typedef struct {
    u8 pad[0x60];
    uptr buffer; /* fn_1_8D0A4: the panel's texture buffer, a pointer */
} PrologSlot;
typedef struct {
    u8 pad_0[0x48F8];
    u32 unk_48F8;
} PrologRecords;
extern void fn_3_844(void);
extern void fn_3_5CE4(void *, void *);
extern void fn_80008BEC(void *, int, u32);
extern void *fn_1_45D0(int, s32, const char *, int);
extern uptr fn_1_435C(uptr);
extern s32 fn_1_3F8C(char *, void *, void *, u32);
extern void fn_1_8CED0(PrologSlot *, u16, u16);
extern void fn_1_8D0A4(PrologSlot *);
extern void fn_1_47F74(s32);
extern void fn_1_F8D5C(s16, void *);
extern int sprintf(char *, const char *, ...);
extern void (*lbl_1_bss_7167C)(void);
extern void (*lbl_1_bss_71680)(void);
extern void (*lbl_1_bss_71684)(void);
#ifdef __MWERKS__
u8 _prolog__fzgx_obj_lbl_3_bss_0[8];
#else
FZGX_OWNER(lbl_3_bss_0);
#define _prolog__fzgx_obj_lbl_3_bss_0 (*(u8 (*)[8])(lbl_3_bss_0__fzgx_owner + 0x0))
#endif
u8 _prolog__fzgx_pool_prolog_bss_8[8];
uptr _prolog__lbl_3_bss_C__fzgx_offset_4;
u8 _prolog__fzgx_pool_prolog_bss_14[0xF0 - 0x14];
#ifdef __MWERKS__
PrologF0 _prolog__fzgx_obj_lbl_3_bss_F0;
#else
FZGX_OWNER(lbl_3_bss_F0);
#define _prolog__fzgx_obj_lbl_3_bss_F0 (*(PrologF0 *)(lbl_3_bss_F0__fzgx_owner + 0x0))
#endif
u8 _prolog__fzgx_pool_prolog_bss_120[0x20];
u8 _prolog__fzgx_pool_prolog_bss_140[0x20700];
uptr *_prolog__lbl_3_bss_140__fzgx_offset_20700;
#ifdef __MWERKS__
u16 _prolog__fzgx_obj_lbl_3_bss_20844;
u32 _prolog__fzgx_obj_lbl_3_bss_20848;
#else
FZGX_OWNER(lbl_3_bss_20844);
#define _prolog__fzgx_obj_lbl_3_bss_20844 (*(u16 *)(lbl_3_bss_20844__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_20848);
#define _prolog__fzgx_obj_lbl_3_bss_20848 (*(u32 *)(lbl_3_bss_20848__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
uptr _prolog__fzgx_obj_lbl_3_bss_2084C;
#else
FZGX_OWNER(lbl_3_bss_2084C);
#define _prolog__fzgx_obj_lbl_3_bss_2084C (*(uptr *)(lbl_3_bss_2084C__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
uptr _prolog__fzgx_obj_lbl_3_bss_20850;
#else
FZGX_OWNER(lbl_3_bss_20850);
#define _prolog__fzgx_obj_lbl_3_bss_20850 (*(uptr *)(lbl_3_bss_20850__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
uptr _prolog__lbl_3_bss_20854__fzgx_offset_0;
u8 _prolog__fzgx_pool_prolog_bss_20858[8];
#else
#define _prolog__lbl_3_bss_20854__fzgx_offset_0 lbl_3_bss_20854[0]
#define _prolog__fzgx_pool_prolog_bss_20858 (*(uptr (*)[2])&lbl_3_bss_20854[1])
#endif
#ifdef __MWERKS__
PrologRec _prolog__fzgx_obj_lbl_3_bss_20860[4];
u8 _prolog__fzgx_obj_lbl_3_bss_21960[0x2880];
PrologSlot _prolog__fzgx_obj_lbl_3_bss_241E0[4];
u32 _prolog__lbl_3_bss_24370__fzgx_offset_0;
#else
#define _prolog__fzgx_obj_lbl_3_bss_20860 lbl_3_bss_20860
FZGX_OWNER(lbl_3_bss_21960);
#define _prolog__fzgx_obj_lbl_3_bss_21960 (*(u8 (*)[4 * sizeof(StaticDispSet)])(lbl_3_bss_21960__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_241E0);
#define _prolog__fzgx_obj_lbl_3_bss_241E0 (*(PrologSlot (*)[4])(lbl_3_bss_241E0__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_24370);
#define _prolog__lbl_3_bss_24370__fzgx_offset_0 (*(u32 *)(lbl_3_bss_24370__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
static u8 _prolog__fzgx_obj_lbl_3_data_0[0xA8] = {1};
#else
FZGX_OWNER(lbl_3_data_0);
#define _prolog__fzgx_obj_lbl_3_data_0 (*(u8 (*)[168])(lbl_3_data_0__fzgx_owner + 0x0))
#endif







#ifdef __MWERKS__
static char _prolog__lbl_3_data_11DC__fzgx_offset_0[0xC] = "customize.c";
static char _prolog__lbl_3_data_11DC__fzgx_offset_C[0xC] = "DrawOrdSys";
static char _prolog__lbl_3_data_11DC__fzgx_offset_18[0x18] = "Start Customize : %d\n";
static char _prolog__lbl_3_data_11DC__fzgx_offset_30[0xC] = "LightMain";
#else
FZGX_OWNER(lbl_3_data_11DC);
#define _prolog__lbl_3_data_11DC__fzgx_offset_0 (*(char (*)[12])(lbl_3_data_11DC__fzgx_owner + 0x0))
#define _prolog__lbl_3_data_11DC__fzgx_offset_C (*(char (*)[12])(lbl_3_data_11DC__fzgx_owner + 0xC))
#define _prolog__lbl_3_data_11DC__fzgx_offset_18 (*(char (*)[24])(lbl_3_data_11DC__fzgx_owner + 0x18))
#define _prolog__lbl_3_data_11DC__fzgx_offset_30 (*(char (*)[12])(lbl_3_data_11DC__fzgx_owner + 0x30))
#endif
const f32 _prolog__fzgx_pool_prolog_rodata_0[10] = { 0.0f, 320.0f, 240.0f, 0.001f, 0.01f, 0.5f, 480.0f, 2.0f, 176.0f, 0.0f };
const PrologVec _prolog__fzgx_pool_init_pos = { 0.0f, 10.0f, 10.0f };
const PrologVec _prolog__fzgx_pool_init_rot = { 0.0f, 0.0f, 0.0f };
#ifdef __MWERKS__
#pragma section RX ".fzgxpool"
__declspec(section ".fzgxpool") void fzgx_data_layout__prolog(void);
__declspec(section ".fzgxpool") void fzgx_rodata_layout__prolog(void);
__declspec(section ".fzgxpool") void fzgx_bss_layout__prolog(void);
#pragma section RX ".text"
#endif
void _prolog(void);
extern void fn_3_2B774(void);
extern void fn_3_BD30(void);
extern void fn_1_4A00(s32, u8, void *);
extern void fn_1_A2D84(u32);
#ifdef __MWERKS__
extern s16 lbl_1_bss_962;
extern s16 lbl_1_bss_968;
#endif
extern u32 lbl_1_bss_6EAB4;
void fn_3_844(void);
extern uptr lbl_3_bss_2084C;
extern uptr fn_1_435C(uptr);
extern void fn_1_407C(void);
extern void fn_1_3CC4(void);
extern void camera_update(void);
void fn_3_8F8(void);
#include "rel/customize/globals.h"
extern void fn_8006CE1C(f32);
extern uptr fn_1_435C(uptr);
extern void fn_1_46B4(int, void *, const char *, int);
extern void fn_1_48140(int);
extern void fn_80008BEC(void *, int, u32);
typedef struct {
    u8 pad[0x60];
    uptr buffer; /* fn_1_8D168 frees it */
} EpilogSlot;
#ifdef __MWERKS__
Obj_3_bss_0 _epilog__lbl_3_bss_0;
#else
FZGX_OWNER(lbl_3_bss_0);
#define _epilog__lbl_3_bss_0 (*(Obj_3_bss_0 *)(lbl_3_bss_0__fzgx_owner + 0x0))
#endif
u8 _epilog__fzgx_pool_epilog_bss_8[8];
#ifdef __MWERKS__
uptr _epilog__lbl_3_bss_C__fzgx_offset_4;
#else
#define _epilog__lbl_3_bss_C__fzgx_offset_4 _prolog__lbl_3_bss_C__fzgx_offset_4
#endif
u8 _epilog__fzgx_pool_epilog_bss_14[0x12C];
#ifdef __MWERKS__
Obj_3_bss_140 _epilog__lbl_3_bss_140;
#else
FZGX_OWNER(lbl_3_bss_140);
#define _epilog__lbl_3_bss_140 (*(Obj_3_bss_140 *)(lbl_3_bss_140__fzgx_owner + 0x0))
#endif
u8 _epilog__fzgx_pool_epilog_bss_20844[8];
#ifdef __MWERKS__
uptr _epilog__fzgx_obj_lbl_3_bss_2084C;
#else
FZGX_OWNER(lbl_3_bss_2084C);
#define _epilog__fzgx_obj_lbl_3_bss_2084C (*(uptr *)(lbl_3_bss_2084C__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
uptr _epilog__fzgx_obj_lbl_3_bss_20850;
#else
FZGX_OWNER(lbl_3_bss_20850);
#define _epilog__fzgx_obj_lbl_3_bss_20850 (*(uptr *)(lbl_3_bss_20850__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
uptr _epilog__lbl_3_bss_20854__fzgx_offset_0;
#else
#define _epilog__lbl_3_bss_20854__fzgx_offset_0 lbl_3_bss_20854[0]
#endif
u8 _epilog__fzgx_pool_epilog_bss_20858[0x241E0 - 0x20858];
#ifdef __MWERKS__
EpilogSlot _epilog__fzgx_obj_lbl_3_bss_241E0[4];
#else
FZGX_OWNER(lbl_3_bss_241E0);
#define _epilog__fzgx_obj_lbl_3_bss_241E0 (*(EpilogSlot (*)[4])(lbl_3_bss_241E0__fzgx_owner + 0x0))
#endif
typedef struct {
    u8 pad0[0x1164];
    char strA[0x1C];
    char strB[0x5C];
    char file[0x3C];
    char fmt[0x10];
} EpilogData;
#pragma section RX ".fzgxpool"
__declspec(section ".fzgxpool") void fzgx_bss_layout__epilog(void);
void _epilog(void);
int fn_3_AF8(Fn3AF8Arg *arg);
int fn_3_B30(Fn3AF8Arg *data);
s32 fn_3_B68(const s16 *value);
typedef struct fn_3_BA0_CustomizeEntry {
    u8 pad[0x20];
    void (*function)(void);
    uptr value24; /* the scene's second handler: a pointer */
    uptr value28; /* its third handler */
} fn_3_BA0_CustomizeEntry;
extern CustomizeScene lbl_3_data_1230[21];
#ifdef __MWERKS__
extern s16 lbl_1_bss_962;
#endif
extern uptr lbl_1_bss_71688;
extern uptr lbl_1_bss_7168C;
void fn_3_BA0(void);
extern char *strcpy(char *, const char *);
extern u8 *strstr(u8 *, const u8 *);
extern size_t strlen(const char *);
extern char *strncpy(char *, const char *, size_t);
extern char *strcat(char *destination, const char *source);
void fn_3_BFC(char *destination, void *unused, const char *source, const char *suffix);
#include "rel/customize/globals.h"
typedef struct fn_3_CB4_CustomizeData {
    u8 pad_0[0x630];
    char *names[6];
    u8 pad_648[0xe80 - 0x648];
    char *paths[1][6];
    u8 pad_e98[0x15cc - 0xe98];
    char suffix[4];
} fn_3_CB4_CustomizeData;
typedef struct CustomizePool {
    f32 values[0x58 / 4];
    u32 color;
    f32 more[9];
} CustomizePool; /* integer address sums keep the table base as its own addi (lwzx form) */
#define PATH(data) (*(char **)(((u32)(data) + 0xe80) + (lbl_3_bss_2437C[0] * 0x18 + lbl_801A66B4 * 4)))
#ifdef __MWERKS__
#define CB4_PATHS(data) ((uptr)(data) + 0xe80)
#define CB4_ROW 0x18
#define CB4_SLOT 4
#define CB4_SUFFIX(data) ((data)->suffix)
#define CB4_NAMES(data) ((data)->names)
#else
extern char *lbl_3_data_630[6];
#define CB4_PATHS(data) ((uptr)lbl_3_data_E80)
#define CB4_ROW (6 * sizeof(char *))
#define CB4_SLOT sizeof(char *)
#define CB4_SUFFIX(data) lbl_3_data_15CC
#define CB4_NAMES(data) lbl_3_data_630
#endif
#include "fzgx_run.h"
extern f32 lbl_3_rodata_0[];
extern f32 lbl_3_rodata_44[1]; /* one f32 (lbl_3_rodata_0.c), read as [0] */
extern const u32 lbl_3_rodata_58;
extern const f32 lbl_3_rodata_5C;
extern const f32 lbl_3_rodata_60;
extern const f32 lbl_3_rodata_64;
extern const f32 lbl_3_rodata_68;
extern const f32 lbl_3_rodata_6C;
extern const f32 lbl_3_rodata_70;
extern const f32 lbl_3_rodata_74;
extern const f32 lbl_3_rodata_78;
extern const f32 lbl_3_rodata_7C;
extern u8 lbl_3_bss_2437C[44];
extern s32 lbl_801A66B4;
extern void fn_3_BFC(char *, void *, const char *, const char *);
extern u32 fn_1_4AEC0(u32);
extern void fn_1_4AEB4(f32);
extern void fn_1_49410(void);
extern void fn_1_4966C(f32, f32);
extern void fn_1_495B0(u32);
extern void fn_1_49590(f32);
void fn_3_CB4(const char *name);
#undef PATH
#undef CB4_PATHS
#undef CB4_ROW
#undef CB4_SLOT
#undef CB4_SUFFIX
#undef CB4_NAMES
#include "rel/customize/globals.h"
extern void fn_3_2B774(void);
extern void fn_3_BD30(void);
extern void fn_1_4A00(s32, u8, void *);
extern void fn_1_A2D84(u32 arg0);
#ifdef __MWERKS__
extern s16 lbl_1_bss_962;
#endif
#ifdef __MWERKS__
extern s16 lbl_1_bss_968;
#endif
extern u32 lbl_1_bss_6EAB4;
extern uptr lbl_3_bss_2084C;
extern uptr fn_1_435C(uptr);
extern void fn_1_407C(void);
extern void fn_1_3CC4(void);
extern void camera_update(void);
extern CustomizeScene lbl_3_data_1230[21];
extern uptr lbl_1_bss_71688;
extern uptr lbl_1_bss_7168C;
extern char *strcpy(char *, const char *);
extern u8 *strstr(u8 *, const u8 *);
extern size_t strlen(const char *);
extern char *strncpy(char *, const char *, size_t);
extern char *strcat(char *dest, const char *src);
extern void fn_3_BFC(char *destination, void *unused, const char *source, const char *suffix);
extern u32 fn_1_4AEC0(u32 value);
extern void fn_1_4AEB4(f32 value);
extern void fn_1_49410(void);
extern void fn_1_4955C(f32 value1, f32 value2);
extern void fn_1_4954C(f32 value);
extern void fn_1_495C8(u8 value);
extern void fn_1_496FC(f32 value1, f32 value2);
extern void fn_1_4966C(f32 value1, f32 value2);
extern void fn_1_495B0(u32 value);
extern void fn_1_49590(f32 value);
extern void fn_1_4A0D8(const char *);
extern void fn_3_E64(u8 *);
extern void fn_1_131004(void);
extern void fn_1_426C(u32);
extern void fn_1_47F74(s32);
extern u32 lbl_3_data_BC[2];
extern void fn_3_4A84(void);
extern void fn_1_48140(int index);
extern void fn_1_130EE8(uptr, uptr);
extern s32 fn_1_3F8C(char *, void *, void *, u32);
extern void fn_3_4218(void);
extern void fn_3_4C58(void);
extern void fn_3_7CF8(void);
extern void fn_3_9800(void);
extern void fn_3_255DC(void);
extern void fn_3_273F4(void);
extern void fn_3_29508(void);
extern void fn_3_29C94(void);
extern void fn_3_2AAF4(void);
extern void fn_1_A176C(void *, s32);
extern void fn_3_2C164(void);
extern void fn_3_5F28(void);
extern s16 lbl_3_data_C4;
extern u32 fn_1_152CB4(s16, s32, s32, void *, s16, s16);
extern u32 fn_1_8D5F0(s16);
extern s32 fn_1_F7BE4(s16);
extern u32 lbl_3_bss_2C584[98];
extern s32 fn_1_152970(s16 *, s16 *, s16, u32, void *, s16, s16);
extern void fn_3_7A08(s16 *, s16 *, int);
extern void fn_3_BD00(s32, s32, s32, u32);
extern s32 fn_3_837C(s16);
extern u32 lbl_3_data_B4;
extern s32 fn_3_4538(void);
extern int fn_1_4C10(void);
extern void fn_80008BA8(void *, void *, u32);
extern void fn_1_1280(u32 arg0);
extern int fn_1_FD324(void *);
extern s32 lbl_3_bss_2C70C[45];
extern int fn_1_FD844(void *, void *);
extern void fn_3_5D84(s32);
extern void *fn_1_7F254(void *, s16);
extern void fn_1_FD27C(void *, void *);
extern void fn_1_FDC00(void *, void *, f32);
extern void fn_80008BEC(void *, int, u32);
extern void fn_3_5E88(s16);
extern void fn_1_7F3AC(void *);
extern u32 lbl_3_bss_6DD70;
extern void fn_3_11FB4(u8, u8, uptr);
extern u8 lbl_3_data_1814[208];
struct fn_3_3AE8_MenuEntry;
extern void fn_3_3AE8(s16, struct fn_3_3AE8_MenuEntry *, s16);
extern f32 lbl_3_rodata_44[1]; /* one f32 (lbl_3_rodata_0.c), read as [0] */
extern void fn_8006CE1C(f32 arg0);
extern u32 lbl_3_rodata_248[6];
extern u32 lbl_3_bss_6DD78[42];
extern f32 fn_1_A6FE8(void);
extern void fn_1_DCE60(void *, f32);
extern void fn_1_80F1C(s32, void *);
extern void fn_1_14DBCC(void *);
extern void fn_80071718(void *);
extern void fn_1_80058(s8, u8 *);
extern u32 fn_1_12A32C(void *);
extern void fn_1_12A2B8(u32);
extern void fn_1_80C18(void *, u8 *, s8);
extern void fn_1_12A734(s32);
extern void fn_1_12A2D0(s32);
extern void fn_1_7F934(void *arg0);
extern void fn_1_15BB34(void *);
extern s32 fn_8006FDEC(void);
extern void fn_1_F7D6C(void);
extern void fn_1_F7E24(void);
extern void fn_1_F7D18(void);
extern void fn_1_F7DC0(void);
extern s32 fn_1_F8A38(u32);
extern void fn_1_F8AD4(u32);
extern void fn_1_F8A58(u32);
extern void fn_1_F83F0(s32);
extern void fn_1_F8C74(s32 value);
extern void fn_1_F8C00(s32 value);
extern u32 fn_1_15BBC4(void);
extern void fn_3_65B0(u32);
extern s16 fn_3_6AC4(void);
extern void fn_1_FDFF4(void);
extern void *lbl_3_bss_7EBA4;
extern uptr lbl_3_bss_7EBA8;
extern u8 lbl_3_data_11DC[84];
extern void fn_1_46B4(int, void *, const char *, int);
extern u8 fn_1_B7C00(void);
extern u32 fn_1_B7C5C(void);
extern u8 lbl_3_bss_7E240[1200];
extern s16 fn_1_14F014(void);
extern s16 fn_3_7360(void);
extern void fn_1_DCED0(void *);
extern s32 lbl_3_bss_C[3];
extern void fn_1_F8580(void);
extern void fn_1_14DC68(void *, s16);
extern s16 lbl_3_data_A8[6];
extern const f32 lbl_3_rodata_260;
extern u8 lbl_3_data_1930[40];
extern void fn_1_4AE0C(const char* format, ...);
extern int fn_1_F8334(s16);
extern u32 fn_1_14D6D8(s16);
extern s16 fn_1_14F344(s16);
extern s32 fn_1_F809C(s16);
extern u32 lbl_3_bss_20848;
extern void fn_1_14E9E4(s16, void *);
extern void fn_1_12AB38(void *);
extern void *fn_1_D3884(void *);
extern void fn_1_12A2C4(u32);
extern void fn_1_14D994(u8 *, u32, int);
extern s32 memcmp(uptr, uptr, u32);
extern void fn_3_7B94(void);
extern void fn_1_151BDC(void *);
extern void fn_1_FE5C4(s16, uptr, uptr, u8);
extern void fn_3_BC60(void);
extern void fn_3_5A50(void);
extern void fn_1_496FC(f32, f32);
extern void fn_1_4AE0C(const char *, ...);
typedef CustomizeColor fn_3_E64_Color; /* Retail .data head (lbl_3_data_0 .. 0xC6): the part index tables. */
#ifdef __MWERKS__
u16 fn_3_E64__fzgx_obj_lbl_3_data_0[0x54] = {
    0x0001, 0x0000, 0x0003, 0x0007, 0x0008, 0x0009, 0x000A, 0x000B, 0x000C, 0x000D,
    0x000E, 0x000F, 0x0010, 0x0011, 0x0012, 0x0013, 0x0014, 0x0015, 0x0016, 0x0017,
    0x0018, 0x0019, 0x001A, 0x001B, 0x001C, 0x001D, 0x001E, 0x001F, 0x0020, 0x0021,
    0x0022, 0x0023, 0x0024, 0x0025, 0x0026, 0x0027, 0x0028, 0xFFFF, 0xFFFF, 0xFFFF,
    0xFFFF, 0xFFFF, 0x0006, 0x0002, 0x0005, 0x0004, 0x0001, 0x0000, 0x0003, 0x0007,
    0x0008, 0x0009, 0x000A, 0x000B, 0x000C, 0x000D, 0x000E, 0x000F, 0x0010, 0x0011,
    0x0012, 0x0013, 0x0014, 0x0015, 0x0016, 0x0017, 0x0018, 0x0019, 0x001A, 0x001B,
    0x001C, 0x001D, 0x001E, 0x001F, 0x0020, 0x0021, 0x0022, 0x0023, 0x0024, 0x0025,
    0x0026, 0x0027, 0x0028, 0xFFFF
};
#else
FZGX_OWNER(lbl_3_data_0);
#define fn_3_E64__fzgx_obj_lbl_3_data_0 (*(u16 (*)[84])(lbl_3_data_0__fzgx_owner + 0x0))
#endif
u16 fn_3_E64__fzgx_pool_probe_head_rest[99 - 0x54] = {
    0xFFFF, 0x0000, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF,
    0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF
};
u8 fn_3_E64__fzgx_pool_probe_pad0[0xE1C - 0xC8] = {1};
#ifdef __MWERKS__
char *fn_3_E64__fzgx_pool_probe_tblA[9] = {0};
char *fn_3_E64__fzgx_pool_probe_tblB[9] = {0};
#else
extern char *lbl_3_data_E1C[6];
extern char *lbl_3_data_E40[6];
#define fn_3_E64__fzgx_pool_probe_tblA lbl_3_data_E1C
#define fn_3_E64__fzgx_pool_probe_tblB lbl_3_data_E40
#endif
u8 fn_3_E64__fzgx_pool_probe_pad1[0x15D4 - 0xE64] = {1};
extern fn_3_E64_Color fn_800081C8(fn_3_E64_Color, fn_3_E64_Color, f32);
extern void fn_1_4955C(f32, f32);
extern void fn_1_495C8(u8);
extern void fn_1_495B0(u32);
extern void fn_1_49590(f32);
extern void fn_1_4966C(f32, f32);
extern void fn_1_4D494(void);
extern void fn_1_49514(fn_3_E64_Color);
extern void fn_1_49528(fn_3_E64_Color);
extern void fn_1_4954C(f32);
extern void fn_1_4D4C8(fn_3_E64_Color, f32, f32); /* Retail literal pool (lbl_3_rodata_0 onward), primed in first-use order. */
#pragma section code_type ".fzgxpool"
void fzgx_base_order_data(void);
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"

__declspec(section ".fzgxpool") void fn_3_E64_fzgx_pool_keep1(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_E64_fzgx_pool_prime2(void);

__declspec(section ".fzgxpool") void fn_3_E64_fzgx_pool_keep3(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_E64_fzgx_pool_prime4(void);

__declspec(section ".fzgxpool") void fn_3_E64_fzgx_pool_keep5(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_E64_fzgx_pool_prime6(void);

__declspec(section ".fzgxpool") void fn_3_E64_fzgx_pool_keep7(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_E64_fzgx_pool_prime8(void);
#pragma section code_type ".text"
void fn_3_E64(u8 *arg0);
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") void fzgx_pool_prime1(void);

__declspec(section ".fzgxpool") void fzgx_pool_keep2(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fzgx_pool_prime3(void);

__declspec(section ".fzgxpool") void fzgx_pool_keep4(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fzgx_pool_prime5(void);

__declspec(section ".fzgxpool") void fzgx_pool_keep6(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fzgx_pool_prime7(void);

__declspec(section ".fzgxpool") void fzgx_pool_keep8(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fzgx_pool_prime9(void);
#pragma section code_type ".text"
typedef CustomizeColor fn_3_10A4_Color;
extern char lbl_3_data_15D4[];
#ifdef __MWERKS__
typedef u32 fn_3_10A4_Blend;
#define FN_3_10A4_SET(col, tmp) ((col).v = (tmp))
#else
extern fn_3_10A4_Color fn_800081C8(fn_3_10A4_Color a, fn_3_10A4_Color b, f32 t);
typedef fn_3_10A4_Color fn_3_10A4_Blend;
#define FN_3_10A4_SET(col, tmp) ((col).c = (tmp))
#endif
extern void fn_1_49410(void);
extern void fn_1_4955C(f32, f32);
extern void fn_1_4954C(f32);
extern void fn_1_495C8(u8);
extern void fn_1_495B0(u32);
extern void fn_1_49590(f32);
extern void fn_1_4966C(f32, f32);
extern void fn_1_496FC(f32, f32);
extern void fn_1_4D494(void);
extern void fn_1_49514(fn_3_10A4_Color c);
extern void fn_1_4AE0C(const char *, ...);
extern void fn_1_4D4C8(fn_3_10A4_Color c, f32, f32);
extern void fn_1_49528(fn_3_10A4_Color c);
void fn_3_10A4(u8 *arg0);
#include "types.h"
#include "dolphin/types.h"
extern void fn_1_53BD8(void *, f32, f32, f32, f32, f32);
typedef struct fn_3_12D4_Color {
    u8 r, g, b, a;
} fn_3_12D4_Color;
#pragma section code_type ".fzgxpool"
#ifdef __MWERKS__
void fzgx_pool_primer0(void);
#endif
#ifdef __MWERKS__
void fzgx_pool_primer1(void);
#endif
#ifdef __MWERKS__
void fzgx_pool_primer2(void);
#endif
#pragma section code_type ".text"
void fn_3_12D4(void);
#pragma section code_type ".fzgxpool"

__declspec(section ".fzgxpool") void fn_3_131C_fzgx_pool_keep1(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_131C_fzgx_pool_prime2(void);

__declspec(section ".fzgxpool") void fn_3_131C_fzgx_pool_keep3(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_131C_fzgx_pool_prime4(void);

__declspec(section ".fzgxpool") void fn_3_131C_fzgx_pool_keep5(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_131C_fzgx_pool_prime6(void);

__declspec(section ".fzgxpool") void fn_3_131C_fzgx_pool_keep7(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_131C_fzgx_pool_prime8(void);
#pragma section code_type ".text"
extern u32 fn_1_4AEC0(u32);
extern void fn_1_4AEB4(f32);
extern void fn_1_49410(void);
extern void fn_1_4955C(f32, f32);
extern void fn_1_4954C(f32);
extern void fn_1_495C8(u8);
extern void fn_1_496FC(f32, f32);
extern void fn_1_4966C(f32, f32);
extern void fn_1_495B0(u32);
extern void fn_1_49590(f32);
extern void fn_1_4A0D8(const char *);
extern void fn_3_BFC(char *, void *, const char *, const char *);
void fn_3_131C(s32 arg0, void *arg1);
extern void fn_3_E64(u8 *);
void fn_3_14C4(u8 *arg0);
extern void fn_1_4A00(s32, u8, void *);
extern void fn_1_130EE8(uptr, uptr);
extern uptr fn_1_435C(uptr);
extern s32 fn_1_3F8C(char *, void *, void *, u32);
extern void fn_1_47F74(s32);
extern void fn_1_A176C(void *, s32);
extern u32 lbl_3_data_BC[2];
#ifdef __MWERKS__
u32 fn_3_131C__fzgx_obj_lbl_3_bss_0[2];
#else
FZGX_OWNER(lbl_3_bss_0);
#define fn_3_131C__fzgx_obj_lbl_3_bss_0 (*(u32 (*)[2])(lbl_3_bss_0__fzgx_owner + 0x0))
#endif
u8 fn_3_131C__fzgx_pool_gap_8[0x20844];
#ifdef __MWERKS__
u32 fn_3_131C__fzgx_obj_lbl_3_bss_2084C;
#else
FZGX_OWNER(lbl_3_bss_2084C);
#define fn_3_131C__fzgx_obj_lbl_3_bss_2084C (*(uptr *)(lbl_3_bss_2084C__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
uptr fn_3_131C__fzgx_obj_lbl_3_bss_20850;
#else
FZGX_OWNER(lbl_3_bss_20850);
#define fn_3_131C__fzgx_obj_lbl_3_bss_20850 (*(uptr *)(lbl_3_bss_20850__fzgx_owner + 0x0))
#endif
u8 fn_3_131C__fzgx_pool_gap_20854[0x3B28];
#ifdef __MWERKS__
u8 fn_3_131C__fzgx_obj_lbl_3_bss_2437C;
u8 fn_3_131C__lbl_3_bss_2437C__fzgx_offset_1;
u8 fn_3_131C__lbl_3_bss_2437C__fzgx_offset_2;
#else
FZGX_OWNER(lbl_3_bss_2437C);
#define fn_3_131C__fzgx_obj_lbl_3_bss_2437C (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x0))
#define fn_3_131C__lbl_3_bss_2437C__fzgx_offset_1 (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x1))
#define fn_3_131C__lbl_3_bss_2437C__fzgx_offset_2 (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x2))
#endif
u8 fn_3_131C__fzgx_pool_gap_2437F;
#ifdef __MWERKS__
u32 fn_3_131C__lbl_3_bss_2437C__fzgx_offset_4;
u32 fn_3_131C__lbl_3_bss_2437C__fzgx_offset_8;
#else
FZGX_OWNER(lbl_3_bss_2437C);
#define fn_3_131C__lbl_3_bss_2437C__fzgx_offset_4 (*(u32 *)(lbl_3_bss_2437C__fzgx_owner + 0x4))
#define fn_3_131C__lbl_3_bss_2437C__fzgx_offset_8 (*(u32 *)(lbl_3_bss_2437C__fzgx_owner + 0x8))
#endif
#pragma section code_type ".fzgxpool"
void fn_3_14E4_fzgx_bss_layout(void);
#pragma section code_type ".text"
void fn_3_14E4(void);
#include "rel/customize/globals.h"
typedef struct {
    u8 pad_0[6];
    s16 controller;
} CustomizeController;
typedef struct {
    u8 pad_0[8];
    u16 pressed;
    u8 pad_A[6];
    u16 repeat;
    u16 held;
} fn_3_15A0_CustomizeInput;
extern s32 lbl_801A66B4;
extern u8 fn_1_B7C00(void);
extern void fn_1_54278(u32, u32);
extern void fn_1_5428C(f32);
extern void fn_80008BEC(void *, int, u32);
extern int fn_1_B7EC4(int);
extern void fn_1_A2D84(u32);
extern void fn_1_53BD8(void *, f32, f32, f32, f32, f32);
extern u32 fn_1_4AEC0(u32);
extern void fn_1_4AEB4(f32);
extern void fn_1_49410(void);
extern void fn_1_4955C(f32, f32);
extern void fn_1_4954C(f32);
extern void fn_1_495C8(u8);
extern void fn_1_496FC(f32, f32);
extern void fn_1_4966C(f32, f32);
extern void fn_1_495B0(u32);
extern void fn_1_49590(f32);
extern void fn_1_4A0D8(const char *);
extern int fn_1_B800C(int);
extern void fn_1_B80F0(int);
extern s32 fn_1_B7C6C(u32);
extern void fn_1_B8338(u32);
extern void fn_1_B8E84(u32, void *, void *, void *);
extern void fn_1_131084(void *, u32);
extern u32 fn_1_B7C5C(void);
extern int fn_1_B7E98(int);
extern int sprintf(char *, const char *, ...);
extern void fn_1_131050(void *, u32);
extern void fn_3_BFC(char *, void *, const char *, const char *);
extern void fn_3_CB4(const char *);
extern void fn_3_10A4(u8 *);
extern void fn_3_E64(u8 *);
#define save_slot           fn_3_15A0__fzgx_obj_lbl_3_bss_2437C
#define save_state          fn_3_15A0__lbl_3_bss_2437C__fzgx_offset_1
#define save_previous_state fn_3_15A0__lbl_3_bss_2437C__fzgx_offset_2
#define save_frame          fn_3_15A0__lbl_3_bss_2437C__fzgx_offset_4
#define save_attempts       fn_3_15A0__lbl_3_bss_2437C__fzgx_offset_8
#define save_error          fn_3_15A0__lbl_3_bss_2437C__fzgx_offset_C
#define save_free_blocks    fn_3_15A0__lbl_3_bss_2437C__fzgx_offset_10
#define save_free_files     fn_3_15A0__lbl_3_bss_2437C__fzgx_offset_14
#define save_result         fn_3_15A0__lbl_3_bss_2437C__fzgx_offset_18
#define save_choice         fn_3_15A0__lbl_3_bss_2437C__fzgx_offset_1C
#define save_timer          fn_3_15A0__lbl_3_bss_2437C__fzgx_offset_20
#define customize_save_move(c, choice) (input_offset = customize_save_move_impl(c, choice))
extern void fn_1_12B4(void);
extern void fn_1_12FC(void);
extern void fn_1_1300(void);
extern void fn_3_11FF0(void);
extern void fn_3_12910(void);
extern void fn_3_12B14(void);
extern void fn_3_1304C(void);
extern void fn_3_13050(void);
extern void fn_3_13054(void);
extern void fn_3_13058(void);
extern void fn_3_1305C(void);
extern void fn_3_13060(void);
extern void fn_3_13064(void);
extern void fn_3_13068(void);
extern void fn_3_1306C(void);
extern void fn_3_13070(void);
extern void fn_3_13074(void);
extern void fn_3_13078(void);
extern void fn_3_130C8(void);
extern void fn_3_1338C(void);
extern void fn_3_1349C(void);
extern void fn_3_14E4(void);
extern void fn_3_15A0(void);
extern void fn_3_33A0(void);
extern void fn_3_368C(void);
extern void fn_3_381C(void);
extern void fn_3_39F0(void);
extern void fn_3_3E58(void);
extern void fn_3_3F20(void);
extern void fn_3_41B0(void);
extern void fn_3_4380(void);
extern void fn_3_48E0(void);
extern void fn_3_4BEC(void);
extern void fn_3_4F08(void);
extern void fn_3_5500(void);
extern void fn_3_5B9C(void);
extern void fn_3_5C4C(void);
extern void fn_3_5C8C(void);
extern void fn_3_5CBC(void);
extern void fn_3_61B8(void);
extern void fn_3_6270(void);
extern void fn_3_6540(void);
extern void fn_3_680C(void);
extern void fn_3_6D2C(void);
extern void fn_3_6E14(void);
extern void fn_3_7038(void);
extern void fn_3_7594(void);
extern void fn_3_7688(void);
extern void fn_3_7770(void);
extern void fn_3_77B0(void);
extern void fn_3_7864(void);
extern void fn_3_7868(void);
extern void fn_3_786C(void);
extern void fn_3_7870(void);
extern void fn_3_7E5C(void);
extern void fn_3_8A90(void);
extern void fn_3_9710(void);
extern void fn_3_990C(void);
extern void fn_3_A12C(void);
extern void fn_3_ACF4(void);
extern void fn_3_AE74(void);
extern void fn_3_B5FC(void);
extern void fn_3_B6E4(void);
s16 lbl_3_data_0[0x54] = {
    0x1, 0x0, 0x3, 0x7, 0x8, 0x9, 0xA, 0xB, 0xC, 0xD, 0xE, 0xF, 0x10, 0x11, 0x12, 0x13,
    0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F, 0x20, 0x21, 0x22, 0x23,
    0x24, 0x25, 0x26, 0x27, 0x28, -1, -1, -1, -1, -1, 0x6, 0x2, 0x5, 0x4, 0x1, 0x0,
    0x3, 0x7, 0x8, 0x9, 0xA, 0xB, 0xC, 0xD, 0xE, 0xF, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15,
    0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25,
    0x26, 0x27, 0x28, -1
};
s16 lbl_3_data_A8[6] = {
    -1, 0, -1, -1, -1, -1
};
u32 lbl_3_data_B4 = 0xFFFFFFFFU;
s32 lbl_3_data_B8 = -1;
u32 lbl_3_data_BC[2] = {
    0xFFFFFFFFU, 0xFFFFFFFFU
};
s16 lbl_3_data_C4 = -1;
/* PAL host text (host-only): the six-language message tables of the customize prologue. PAL fills German, French, Spanish and Italian where USA leaves
   the cells empty; the cells are the PAL retail strings read through the relocation targets of the PAL .data tables (English, German, French, Spanish,
   Italian, Japanese), the same 25 tables in USA order. MWCC and USA keep the text below. */
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
char *lbl_3_data_160[6] = {
    "Return to previous screen\012without saving changes. OK?", "Ohne Speichern zur\374ck zum\012 vorherigen Bildschirm. Einverstanden?", "Voulez-vous retourner \340 l'\351cran\012 pr\351c\351dent sans sauvegarder les changements?", "\277Deseas volver a la pantalla\012 anterior sin guardar los cambios?", "Vuoi tornare allo schermo\012 precedente senza salvare?", "\214\273[\202\260\202\361]\215\335[\202\264\202\242]\202\314\225\317[\202\326\202\361]\215X[\202\261\202\244]\202\360\203Z\201[\203u\202\271\202\270\202\311\012\221O\202\314\211\346\226\312\202\311\226\337[\202\340\202\307]\202\350\202\334\202\267\201B\202\346\202\353\202\265\202\242\202\305\202\267\202\251?\012",
};

char *lbl_3_data_228[6] = {
    "Selected parts and pilot.\012Save and return to\012the previous screen. OK?", "Zubeh\366r und Pilot wurden ausgew\344hlt.\012 Speichern und zum vorherigen\012 Bildschirm zur\374ckkehren?", "Le pilote et les \351l\351ments ont\012 \351t\351 s\351lectionn\351s. Voulez-vous\012 sauvegarder et retourner \340 l'\351cran pr\351c\351dent?", "Has seleccionado m\363dulos y un\012 piloto. \277Deseas guardar los\012 datos y volver a la pantalla anterior?", "Selezionati pezzi e pilota.\012 Vuoi salvare e tornare\012 allo schermo precedente?", "\214\273[\202\260\202\361]\215\335[\202\264\202\242]\202\314\203p\201[\203c\201A\203p\203C\203\215\203b\203g\202\311\214\210\222\350\202\265\202\334\202\267\201B\012\203Z\201[\203u\202\265\202\304\221O\202\314\211\346\226\312\202\311\226\337[\202\340\202\307]\202\350\202\334\202\267\201B\202\346\202\353\202\265\202\242\202\305\202\267\202\251?\012",
};

char *lbl_3_data_2E4[6] = {
    "Select the current color.\012Save and return to\012the previous screen. OK?", "Aktuelle Farbe ausw\344hlen.\012 Speichern und zum vorherigen\012 Bildschirm zur\374ckkehren?", "La couleur actuelle a \351t\351\012 s\351lectionn\351e. Voulez-vous sauvegarder\012 et retourner \340 l'\351cran pr\351c\351dent?", "Han combiado los colores. \277Deseas\012 guardar los datos y volver\012 a la pantalla anterior?", "Colore attuale selezionato.\012 Vuoi salvare e tornare allo\012 schermo precedente?", "\214\273[\202\260\202\361]\215\335[\202\264\202\242]\202\314\203J\203\211\201[\202\311\214\210\222\350\202\265\202\334\202\267\201B\012\203Z\201[\203u\202\265\202\304\221O\202\314\211\346\226\312\202\311\226\337[\202\340\202\307]\202\350\202\334\202\267\201B\202\346\202\353\202\265\202\242\202\305\202\267\202\251?\012",
};

char *lbl_3_data_35C[6] = {
    "Save current changes. OK?", "Aktuelle \304nderungen speichern?", "Voulez-vous sauvegarder\012 les derniers changements?", "\277Deseas guardar los cambios?", "Vuoi salvare i cambiamenti attuali?", "\214\273[\202\260\202\361]\215\335[\202\264\202\242]\202\314\225\317[\202\326\202\361]\215X[\202\261\202\244]\202\360\203Z\201[\203u\202\265\202\334\202\267\201B\012\202\346\202\353\202\265\202\242\202\305\202\267\202\251?",
};

char *lbl_3_data_3EC[6] = {
    "There are %d free blocks of space\012on the Memory Card in SLOT.", "Auf der Memory Card (Speicherkarte)\012 in SLOT stehen %d Bl\366cke zur Verf\374gung.", "Il y a %d blocs libres sur la Memory\012 Card (carte m\351moire) dans le SLOT. ", "El n\372mero de bloques libres que hay en la\012Memory Card (tarjeta de memoria) de la SLOT es %d.", "Blocchi liberi nella Memory Card\012 (Scheda Memoria) nello SLOT: %d.", "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\315\012%d\203u\203\215\203b\203N\202\314\213\363[\202\240]\202\253\202\252\202\240\202\350\202\334\202\267",
};

char *lbl_3_data_448[6] = {
    "Garage Data was not saved.", "Fuhrpark-Daten wurden nicht\012 gespeichert.", "Les donn\351es du garage n'ont\012 pas \351t\351 sauvegard\351es.", "No se han guardado los\012 datos del garaje.", "I dati garage non sono\012 stati salvati.", "\203K\203\214\201[\203W\203f\201[\203^\202\315\203Z\201[\203u\202\263\202\352\202\334\202\271\202\361\202\305\202\265\202\275",
};

char *lbl_3_data_630[6] = {
    "There is not enough free space on the Memory Card in SLOT.\012To save F-ZERO GX Garage Data, you need at least 1 free file and\01218 free blocks. (To manage files on the Memory Card, please go to\012the Nintendo GameCube Memory Card management screen.)", "Es befindet sich nicht gen\374gend freier Platz auf der Memory Card\012(Speicherkarte) in Steckplatz A. F-ZERO GX Fuhrpark-Daten ben\366tigen\012zum Speichern 1 Datei und 18 Bl\366cke. (Bitte rufe den Memory Card\012(Speicherkarten)-Bildschirm auf, um die Inhalte deiner Memory Card\012(Speicherkarte) zu verwalten.)", "Il n'y a pas assez d'espace libre sur la Memory Card (carte\012m\351moire) dans le Slot A. F-ZERO GX n\351cessite au moins 1 fichier\012et 18 blocs pour \352tre sauvegard\351. Pour g\351rer le contenu de\012votre Memory Card (carte m\351moire), utilisez l'Ecran Memory\012Card (carte m\351moire).", "No hay espacio libre suficiente en la Memory Card (tarjeta de\012memoria) de la Ranura A. Para guardar datos del garaje de F-ZERO GX,\012se requiere al menos 1 archivo y 18 bloques libres. Para reorganizar\012el contenido de la Memory Card (tarjeta de memoria), ve a la pantalla\012Memory Card (tarjeta de memoria) de la consola Nintendo GameCube. ", "Lo spazio libero nella Memory Card (Scheda Memoria) nello Slot A\012\350 insufficiente. Per salvare i dati garage di F-ZERO GX sono\012necessari 1 file e 18 blocchi. Per organizzare i file nella Memory\012Card (Scheda Memoria) utilizza lo schermo Memory Card\012(Scheda Memoria) del Nintendo GameCube.", "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\311\202\315\213\363\202\253\227e\227\312\202\252\202\310\202\242\202\251\201A\203t\203@\203C\203\213\220\224\202\314\220\247\214\300\202\360\012\211z\202\246\202\304\202\265\202\334\202\242\202\334\202\267\201B\203Z\201[\203u\202\267\202\351\202\311\202\315\217\255\202\310\202\255\202\306\202\340\203t\203@\203C\203\2131\202\302\202\306\01218\203u\203\215\203b\203N\225K\227v\202\305\202\267\201B(\203\201\203\202\203\212\201[\203J\201[\203h\202\314\223\340\227e\202\360\220\256\227\235\202\267\202\351\202\311\202\315\201A\012\226{\221\314\202\314\203\201\203\202\203\212\201[\203J\201[\203h\211\346\226\312\202\305\215s\202\310\202\301\202\304\202\255\202\276\202\263\202\242)",
};

char *lbl_3_data_6A0[6] = {
    "The Memory Card in SLOT\012is corrupted and cannot be used.", "Die Memory Card (Speicherkarte) in SLOT\012ist besch\344digt und kann\012nicht verwendet werden.", "La Memory Card (carte m\351moire) dans\012le SLOT est endommag\351e et ne\012peut pas \352tre utilis\351e.", "La Memory Card (tarjeta de memoria) de la\012SLOT est\341 da\361ada y no\012puede utilizarse.", "I dati nella Memory Card (Scheda\012Memoria) nello SLOT sono danneggiati\012e non possono essere utilizzati.", "\203G\203\223\203R\201[\203h\202\252\202\250\202\251\202\265\202\242\202\305\202\267\202\346",
};

char *lbl_3_data_73C[6] = {
    "The Memory Card in SLOT\012is damaged and cannot be used.", "Die Memory Card (Speicherkarte) in SLOT\012ist besch\344digt und kann\012nicht verwendet werden.", "La Memory Card (carte m\351moire) dans\012le SLOT est endommag\351e et ne\012peut pas \352tre utilis\351e.", "La Memory Card (tarjeta de memoria) de la\012SLOT est\341 da\361ada y no\012puede utilizarse.", "I dati nella Memory Card (Scheda\012Memoria) nello SLOT sono danneggiati\012e non possono essere utilizzati.", "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\315\201A\203f\201[\203^\202\252\012\202\261\202\355\202\352\202\304\202\242\202\351\202\314\202\305\216g[\202\265]\227p[\202\346\202\244]\202\305\202\253\202\334\202\271\202\361\201B",
};

char *lbl_3_data_7BC[6] = {
    "Please insert a functional Memory Card in SLOT.", "Bitte stecke eine funktionierende\012Memory Card (Speicherkarte) in SLOT.", "Veuillez ins\351rer une Memory Card\012(carte m\351moire) valide dans le SLOT.", "Inserta una Memory Card (tarjeta de\012memoria) v\341lida en la SLOT.", "Inserisci una Memory Card\012(Scheda Memoria) idonea nello SLOT.", "SLOT\202\311\216g[\202\265]\227p[\202\346\202\244]\202\267\202\351\203\201\203\202\203\212\201[\203J\201[\203h\202\360\202\263\202\265\202\304\202\255\202\276\202\263\202\242",
};

char *lbl_3_data_858[6] = {
    "The device in SLOT is not supported.\012Please insert a Memory Card.", "Das Objekt in SLOT wird nicht als Memory Card\012(Speicherkarte) anerkannt. Bitte\012stecke eine Memory Card (Speicherkarte) ein.", "L'objet ins\351r\351 dans le SLOT\012n'est pas valide. Remplacez-le par\012une Memory Card (carte m\351moire).", "El objeto insertado en la SLOT no\012es v\341lido. Inserta una\012Memory Card (tarjeta de memoria).", "L'oggetto presente nello SLOT non \350 idoneo.\012Inserisci una Memory Card (Scheda Memoria) idonea.", "SLOT\202\311\202\315\203\201\203\202\203\212\201[\203J\201[\203h\210\310[\202\242]\212O[\202\252\202\242]\202\314\202\340\202\314\202\252\012\202\263\202\263\202\301\202\304\202\242\202\334\202\267\201B",
};

char *lbl_3_data_8E0[6] = {
    "Please select the Memory Card Slot to be used.", "Bitte w\344hle einen Steckplatz f\374r\012die Memory Card (Speicherkarte) aus.", "Veuillez s\351lectionner le\012Slot que vous voulez utiliser.", "Selecciona la ranura que\012vas a utilizar.", "Seleziona lo Slot per Memory Card\012(Scheda Memoria) da utilizzare.", "\216g[\202\265]\227p[\202\346\202\244]\202\267\202\351\203\201\203\202\203\212\201[\203J\201[\203h\203X\203\215\203b\203g\202\360\012\221I[\202\246\202\347]\202\361\202\305\202\255\202\276\202\263\202\242",
};

char *lbl_3_data_924[6] = {
    "\203\237\201cContinue without saving\012\203\262\201cTry again", "\203\237-Knopf: Ohne Speichern fortfahren\012 \203\262-Knopf: Wiederholen", "Bouton \203\237: Continuer sans sauvegarder\012 Bouton \203\262: R\351essayer", "Bot\363n \203\237: continuar sin guardar\012 Bot\363n \203\262: volver a intentarlo", "Pulsante \203\237: Prosegui senza salvare Pulsante\012 \203\262: Riprova", "",
};

char *lbl_3_data_9B8[6] = {
    "Garage Data cannot be saved.\012Continue without saving?", "Fuhrpark-Daten k\366nnen nicht\012gespeichert werden.\012Fortfahren ohne Speichern?", "Les donn\351es du garage n'ont\012pas pu \352tre sauvegard\351es.\012Voulez-vous continuer sans sauvegarder?", "No se pueden guardar los datos del garaje.\012\277Deseas continuar sin guardar?", "Non \350 possibile salvare i dati garage.\012Continuare senza salvare?", "\202\261\202\314\202\334\202\334\202\305\202\315\201A\203K\203\214\201[\203W\203f\201[\203^\202\360\012\203Z\201[\203u\202\305\202\253\202\334\202\271\202\361\202\252\202\346\202\353\202\265\202\242\202\305\202\267\202\251?",
};

char *lbl_3_data_A60[6] = {
    "No Memory Card was detected.\012Garage Data could not be loaded.", "Es wurde keine Memory Card (Speicherkarte)\012gefunden. Fuhrpark-Daten k\366nnen\012nicht geladen werden.", "Aucune Memory Card (carte m\351moire)\012n'est d\351tect\351e. Les donn\351es du\012garage ne peuvent pas \352tre charg\351es.", "No se ha detectado ninguna Memory\012Card (tarjeta de memoria).\012No se han cargado los datos del garaje.", "Non \350 stata trovata alcuna Memory\012Card (Scheda Memoria).\012Impossibile caricare i dati garage.", "\203\201\203\202\203\212\201[\203J\201[\203h\202\252\214\251[\202\335]\202\302\202\251\202\350\202\334\202\271\202\361\201B\012\203K\203\214\201[\203W\203f\201[\203^\202\360\203\215\201[\203h\202\305\202\253\202\334\202\271\202\361\202\305\202\265\202\275\201B",
};

char *lbl_3_data_AC0[6] = {
    "Garage Data was not loaded.", "Fuhrpark-Daten wurden nicht geladen.", "Les donn\351es du garage\012n'ont pas \351t\351 charg\351es.", "No se han cargado los datos del garaje.", "I dati garage non sono stati caricati.", "\203K\203\214\201[\203W\203f\201[\203^\202\315\203\215\201[\203h\202\263\202\352\202\334\202\271\202\361\202\305\202\265\202\275\201B",
};

char *lbl_3_data_B2C[6] = {
    "Garage Data was not created.", "Fuhrpark-Daten wurden nicht erstellt.", "Les donn\351es du garage\012n'ont pas \351t\351 cr\351\351es.", "No se han creado los datos del garaje.", "I dati garage non sono stati creati.", "\203K\203\214\201[\203W\203f\201[\203^\202\315\215\354[\202\263\202\255]\220\254[\202\271\202\242]\202\263\202\352\202\334\202\271\202\361\202\305\202\265\202\275\201B",
};

char *lbl_3_data_C8C[6] = {
    "There is no Garage Data on the Memory\012Card in SLOT. Would you like to create\012Garage Data on the Memory Card in SLOT?\012(1 free file and 18 free blocks are required.)", "Es befinden sich keine Fuhrpark-Daten auf der\012Memory Card (Speicherkarte) in SLOT. Sollen jetzt\012Fuhrpark-Daten auf der Memory Card (Speicherkarte)\012in SLOT erstellt werden? (Dazu werden 1 Datei und\012 18 Bl\366cke ben\366tigt.)", "Il n'y a pas de donn\351es de garage sur la Memory Card\012(carte m\351moire) dans le SLOT. Voulez-vous cr\351er\012des donn\351es de garage sur la Memory Card (carte\012m\351moire) dans le SLOT? (1 fichier libre et\01218 blocs libres sont n\351cessaires)", "No hay ning\372n archivo de datos del garaje en la\012Memory Card (tarjeta de memoria) de la SLOT.\012\277Quieres crear uno? (Se requiere 1 archivo\012y 18 bloques libres).", "Nella Memory Card (Scheda Memoria) nello SLOT non\012sono presenti dati garage. Vuoi creare i dati garage\012nella Memory Card (Scheda Memoria) nello SLOT?\012Sono necessari 1 file e 18 blocchi liberi.", "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\311\202\315\203K\203\214\201[\203W\203f\201[\203^\202\252\012\202\240\202\350\202\334\202\271\202\361\201BSLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\311\012\203K\203\214\201[\203W\203f\201[\203^\202\360\215\354[\202\263\202\255]\220\254[\202\271\202\242]\202\265\202\304\202\340\202\346\202\353\202\265\202\242\202\305\202\267\202\251?\012(18\203u\203\215\203b\203N\216g[\202\265]\227p[\202\346\202\244]\202\265\202\334\202\267)",
};

char *lbl_3_data_D38[6] = {
    "Once you're ready, press the \203\237 Button.\012Press the \203\240 Button to cancel.", "Sobald du bereit bist, dr\374cke \203\237-Knopf.\012Dr\374cke \203\240-Knopf, um den Vorgang abzubrechen.", "Appuyez sur \203\237 lorsque vous \352tes pr\352t.\012Appuyez sur \203\240 pour annuler.", "Pulsa \203\237 para empezar.\012Pulsa \203\240 para cancelar.", "Una volta terminato premi \203\237.\012 Premi \203\240 per annullare.", "\217\200[\202\266\202\343]\224\365[\202\361\202\321]\202\252\202\305\202\253\202\275\202\347\203\237\202\360\211\237[\202\250]\202\265\202\304\202\255\202\276\202\263\202\242\201B\012\203\240\202\305\203L\203\203\203\223\203Z\203\213\202\265\202\334\202\267\201B",
};

char *lbl_3_data_DA8[6] = {
    "Cancel Memory Card operations.", "Memory Card (Speicherkarten)-Vorg\344nge\012 abgebrochen.", "Annuler les op\351rations sur\012 la Memory Card (carte m\351moire).", "Cancelar las operaciones de la\012 Memory Card (tarjeta de memoria)", "Annulla le operazioni nella\012 Memory Card (Scheda Memoria).", "\203\201\203\202\203\212\201[\203J\201[\203h\202\314\215\354[\202\263\202\254]\213\306[\202\345\202\244]\202\360\203L\203\203\203\223\203Z\203\213\202\265\202\334\202\265\202\275\201B",
};

char *lbl_3_data_DF8[6] = {
    "Please Press the \203\237 Button.", "Bitte dr\374cke \203\237.", "Veuillez appuyer sur \203\237.", "Pulsa \203\237. ", "Premi \203\237.", "\203\237\202\360\211\237[\202\250]\202\265\202\304\202\255\202\276\202\263\202\242\201B",
};

char *lbl_3_data_E1C[6] = {
    "YES", "JA", "OUI", "S\315", "S\315", "\202\315\202\242",
};

char *lbl_3_data_E40[6] = {
    "NO\012", "NEIN", "NON", "NO", "NO", "\202\242\202\242\202\246",
};

const char *lbl_3_data_E80[12] = {
    "Slot A", "Steckplatz A", "Slot A", "Ranura A", "Slot A", "\203X\203\215\203b\203gA",
    "Slot B", "Steckplatz B", "Slot B", "Ranura B", "Slot B", "\203X\203\215\203b\203gB",
};

char *lbl_3_data_F00[6] = {
    "Clearing registration. OK?", "Anmeldung l\366schen?", "Voulez-vous annuler l'enregistrement?", "\277Deseas borrar el registro?", "Vuoi cancellare la registrazione?", "\223o[\202\306\202\244]\230^[\202\353\202\255]\202\360\203N\203\212\203A\202\265\202\334\202\267\201B\012\202\346\202\353\202\265\202\242\202\305\202\267\202\251?",
};
#else
char *lbl_3_data_160[6] = {
    "Return to previous screen\nwithout saving changes. OK?", "", "", "", "", "\214\273[\202\260\202\361]\215\335[\202\264\202\242]\202\314\225\317[\202\326\202\361]\215X[\202\261\202\244]\202\360\203Z\201[\203u\202\271\202\270\202\311\n\221O\202\314\211\346\226\312\202\311\226\337[\202\340\202\307]\202\350\202\334\202\267\201B\202\346\202\353\202\265\202\242\202\305\202\267\202\251?\n",
};
char *lbl_3_data_228[6] = {
    "Selected parts and pilot.\nSave and return to\nthe previous screen. OK?", "", "", "", "", "\214\273[\202\260\202\361]\215\335[\202\264\202\242]\202\314\203p\201[\203c\201A\203p\203C\203\215\203b\203g\202\311\214\210\222\350\202\265\202\334\202\267\201B\n\203Z\201[\203u\202\265\202\304\221O\202\314\211\346\226\312\202\311\226\337[\202\340\202\307]\202\350\202\334\202\267\201B\202\346\202\353\202\265\202\242\202\305\202\267\202\251?\n",
};
char *lbl_3_data_2E4[6] = {
    "Select the current color.\nSave and return to\nthe previous screen. OK?", "", "", "", "", "\214\273[\202\260\202\361]\215\335[\202\264\202\242]\202\314\203J\203\211\201[\202\311\214\210\222\350\202\265\202\334\202\267\201B\n\203Z\201[\203u\202\265\202\304\221O\202\314\211\346\226\312\202\311\226\337[\202\340\202\307]\202\350\202\334\202\267\201B\202\346\202\353\202\265\202\242\202\305\202\267\202\251?\n",
};
char *lbl_3_data_35C[6] = {
    "Save current changes. OK?", "", "", "", "", "\214\273[\202\260\202\361]\215\335[\202\264\202\242]\202\314\225\317[\202\326\202\361]\215X[\202\261\202\244]\202\360\203Z\201[\203u\202\265\202\334\202\267\201B\n\202\346\202\353\202\265\202\242\202\305\202\267\202\251?",
};
char *lbl_3_data_3EC[6] = {
    "There are %d free blocks of space\non the Memory Card in SLOT.", "", "", "", "", "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\315\n%d\203u\203\215\203b\203N\202\314\213\363[\202\240]\202\253\202\252\202\240\202\350\202\334\202\267",
};
char *lbl_3_data_448[6] = {
    "Garage Data was not saved.", "", "", "", "", "\203K\203\214\201[\203W\203f\201[\203^\202\315\203Z\201[\203u\202\263\202\352\202\334\202\271\202\361\202\305\202\265\202\275",
};
char *lbl_3_data_630[6] = {
    "There is not enough free space on the Memory Card in SLOT.\nTo save F-ZERO GX Garage Data, you need at least 1 free file and\n18 free blocks. (To manage files on the Memory Card, please go to\nthe Nintendo GameCube Memory Card management screen.)", "", "", "", "", "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\311\202\315\213\363\202\253\227e\227\312\202\252\202\310\202\242\202\251\201A\203t\203@\203C\203\213\220\224\202\314\220\247\214\300\202\360\n\211z\202\246\202\304\202\265\202\334\202\242\202\334\202\267\201B\203Z\201[\203u\202\267\202\351\202\311\202\315\217\255\202\310\202\255\202\306\202\340\203t\203@\203C\203\2131\202\302\202\306\n18\203u\203\215\203b\203N\225K\227v\202\305\202\267\201B(\203\201\203\202\203\212\201[\203J\201[\203h\202\314\223\340\227e\202\360\220\256\227\235\202\267\202\351\202\311\202\315\201A\n\226{\221\314\202\314\203\201\203\202\203\212\201[\203J\201[\203h\211\346\226\312\202\305\215s\202\310\202\301\202\304\202\255\202\276\202\263\202\242)",
};
char *lbl_3_data_6A0[6] = {
    "The Memory Card in SLOT\nis corrupted and cannot be used.", "", "", "", "", "\203G\203\223\203R\201[\203h\202\252\202\250\202\251\202\265\202\242\202\305\202\267\202\346",
};
char *lbl_3_data_73C[6] = {
    "The Memory Card in SLOT\nis damaged and cannot be used.", "", "", "", "", "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\315\201A\203f\201[\203^\202\252\n\202\261\202\355\202\352\202\304\202\242\202\351\202\314\202\305\216g[\202\265]\227p[\202\346\202\244]\202\305\202\253\202\334\202\271\202\361\201B",
};
char *lbl_3_data_7BC[6] = {
    "Please insert a functional Memory Card in SLOT.", "", "", "", "", "SLOT\202\311\216g[\202\265]\227p[\202\346\202\244]\202\267\202\351\203\201\203\202\203\212\201[\203J\201[\203h\202\360\202\263\202\265\202\304\202\255\202\276\202\263\202\242",
};
char *lbl_3_data_858[6] = {
    "The device in SLOT is not supported.\nPlease insert a Memory Card.", "", "", "", "", "SLOT\202\311\202\315\203\201\203\202\203\212\201[\203J\201[\203h\210\310[\202\242]\212O[\202\252\202\242]\202\314\202\340\202\314\202\252\n\202\263\202\263\202\301\202\304\202\242\202\334\202\267\201B",
};
char *lbl_3_data_8E0[6] = {
    "Please select the Memory Card Slot to be used.", "", "", "", "", "\216g[\202\265]\227p[\202\346\202\244]\202\267\202\351\203\201\203\202\203\212\201[\203J\201[\203h\203X\203\215\203b\203g\202\360\n\221I[\202\246\202\347]\202\361\202\305\202\255\202\276\202\263\202\242",
};
char *lbl_3_data_924[6] = {
    "\203\237\201cContinue without saving\n\203\262\201cTry again", "", "", "", "", "",
};
char *lbl_3_data_9B8[6] = {
    "Garage Data cannot be saved.\nContinue without saving?", "", "", "", "", "\202\261\202\314\202\334\202\334\202\305\202\315\201A\203K\203\214\201[\203W\203f\201[\203^\202\360\n\203Z\201[\203u\202\305\202\253\202\334\202\271\202\361\202\252\202\346\202\353\202\265\202\242\202\305\202\267\202\251?",
};
char *lbl_3_data_A60[6] = {
    "No Memory Card was detected.\nGarage Data could not be loaded.", "", "", "", "", "\203\201\203\202\203\212\201[\203J\201[\203h\202\252\214\251[\202\335]\202\302\202\251\202\350\202\334\202\271\202\361\201B\n\203K\203\214\201[\203W\203f\201[\203^\202\360\203\215\201[\203h\202\305\202\253\202\334\202\271\202\361\202\305\202\265\202\275\201B",
};
char *lbl_3_data_AC0[6] = {
    "Garage Data was not loaded.", "", "", "", "", "\203K\203\214\201[\203W\203f\201[\203^\202\315\203\215\201[\203h\202\263\202\352\202\334\202\271\202\361\202\305\202\265\202\275\201B",
};
char *lbl_3_data_B2C[6] = {
    "Garage Data was not created.", "", "", "", "", "\203K\203\214\201[\203W\203f\201[\203^\202\315\215\354[\202\263\202\255]\220\254[\202\271\202\242]\202\263\202\352\202\334\202\271\202\361\202\305\202\265\202\275\201B",
};
char *lbl_3_data_C8C[6] = {
    "There is no Garage Data on the Memory\nCard in SLOT. Would you like to create\nGarage Data on the Memory Card in SLOT?\n(1 free file and 18 free blocks are required.)", "", "", "", "", "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\311\202\315\203K\203\214\201[\203W\203f\201[\203^\202\252\n\202\240\202\350\202\334\202\271\202\361\201BSLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\311\n\203K\203\214\201[\203W\203f\201[\203^\202\360\215\354[\202\263\202\255]\220\254[\202\271\202\242]\202\265\202\304\202\340\202\346\202\353\202\265\202\242\202\305\202\267\202\251?\n(18\203u\203\215\203b\203N\216g[\202\265]\227p[\202\346\202\244]\202\265\202\334\202\267)",
};
char *lbl_3_data_D38[6] = {
    "Once you're ready, press the \203\237 Button.\nPress the \203\240 Button to cancel.", "", "", "", "", "\217\200[\202\266\202\343]\224\365[\202\361\202\321]\202\252\202\305\202\253\202\275\202\347\203\237\202\360\211\237[\202\250]\202\265\202\304\202\255\202\276\202\263\202\242\201B\n\203\240\202\305\203L\203\203\203\223\203Z\203\213\202\265\202\334\202\267\201B",
};
char *lbl_3_data_DA8[6] = {
    "Cancel Memory Card operations.", "", "", "", "", "\203\201\203\202\203\212\201[\203J\201[\203h\202\314\215\354[\202\263\202\254]\213\306[\202\345\202\244]\202\360\203L\203\203\203\223\203Z\203\213\202\265\202\334\202\265\202\275\201B",
};
char *lbl_3_data_DF8[6] = {
    "Please Press the \203\237 Button.", "", "", "", "", "\203\237\202\360\211\237[\202\250]\202\265\202\304\202\255\202\276\202\263\202\242\201B",
};
char *lbl_3_data_E1C[6] = {
    "YES", "", "", "", "", "\202\315\202\242",
};
char *lbl_3_data_E40[6] = {
    "NO", "", "", "", "", "\202\242\202\242\202\246",
};
const char *lbl_3_data_E80[12] = {
    "Slot A", "", "", "", "", "\203X\203\215\203b\203gA",
    "Slot B", "", "", "", "", "\203X\203\215\203b\203gB",
};
char *lbl_3_data_F00[6] = {
    "Clearing registration. OK?", "", "", "", "", "\223o[\202\306\202\244]\230^[\202\353\202\255]\202\360\203N\203\212\203A\202\265\202\334\202\267\201B\n\202\346\202\353\202\265\202\242\202\305\202\267\202\251?",
};
#endif
u8 lbl_3_data_F18[72] = {
    FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x21U), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x41U), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x81U), FZGX_U8_QUAD(0x01U, 0x00U, 0x01U, 0x01U), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x11U), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x11U), FZGX_U8_QUAD(0x01U, 0x00U, 0x01U, 0x01U), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x81U), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x41U), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x21U), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x11U), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x11U), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x41U), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x41U), FZGX_U8_QUAD(0x01U, 0x00U, 0x01U, 0x01U), FZGX_U8_QUAD(0x01U, 0x00U, 0x01U, 0x01U), FZGX_U8_QUAD(0x01U, 0x00U, 0x01U, 0x01U), FZGX_U8_QUAD(0xFFU, 0xFFU, 0xFFU, 0xFFU)
};
u8 lbl_3_data_F60[68] = {
    FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x11U), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x11U), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x11U), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x21U), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x21U), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x21U), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x21U), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x41U), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x41U), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x81U), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x81U), FZGX_U8_QUAD(0x01U, 0x00U, 0x01U, 0x01U), FZGX_U8_QUAD(0x01U, 0x00U, 0x01U, 0x01U), FZGX_U8_QUAD(0x01U, 0x00U, 0x01U, 0x01U), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x41U), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x41U), FZGX_U8_QUAD(0xFFU, 0xFFU, 0xFFU, 0xFFU)
};
u8 lbl_3_data_FA4[80] = {
    FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x21U), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x21U), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x81U), FZGX_U8_QUAD(0x01U, 0x00U, 0x01U, 0x01U), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x41U), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x11U), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x11U), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x41U), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x81U), FZGX_U8_QUAD(0x01U, 0x00U, 0x01U, 0x01U), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x21U), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x81U), FZGX_U8_QUAD(0x01U, 0x00U, 0x01U, 0x01U), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x11U), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x21U), FZGX_U8_QUAD(0x01U, 0x00U, 0x01U, 0x01U), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x81U), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x41U), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x41U), FZGX_U8_QUAD(0xFFU, 0xFFU, 0xFFU, 0xFFU)
};
u8 lbl_3_data_FF4[36] = {
    FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x2FU), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x1FU), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x4FU), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x1FU), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x2FU), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x1FU), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x4FU), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x2FU), FZGX_U8_QUAD(0xFFU, 0xFFU, 0xFFU, 0xFFU)
};
u8 lbl_3_data_1018[36] = {
    FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x2FU), FZGX_U8_QUAD(0x01U, 0x00U, 0x01U, 0x0FU), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x2FU), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x1FU), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x4FU), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x8FU), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x8FU), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x1FU), FZGX_U8_QUAD(0xFFU, 0xFFU, 0xFFU, 0xFFU)
};
u8 lbl_3_data_103C[36] = {
    FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x8FU), FZGX_U8_QUAD(0x01U, 0x00U, 0x01U, 0x0FU), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x1FU), FZGX_U8_QUAD(0x01U, 0x00U, 0x01U, 0x0FU), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x8FU), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x2FU), FZGX_U8_QUAD(0x01U, 0x00U, 0x01U, 0x0FU), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x1FU), FZGX_U8_QUAD(0xFFU, 0xFFU, 0xFFU, 0xFFU)
};
u8 lbl_3_data_1060[36] = {
    FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x4FU), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x4FU), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x1FU), FZGX_U8_QUAD(0x01U, 0x00U, 0x01U, 0x0FU), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x8FU), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x1FU), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x2FU), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x4FU), FZGX_U8_QUAD(0xFFU, 0xFFU, 0xFFU, 0xFFU)
};
u8 lbl_3_data_1084[36] = {
    FZGX_U8_QUAD(0x01U, 0x00U, 0x01U, 0x0FU), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x1FU), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x2FU), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x8FU), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x8FU), FZGX_U8_QUAD(0x01U, 0x00U, 0x01U, 0x0FU), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x1FU), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x2FU), FZGX_U8_QUAD(0xFFU, 0xFFU, 0xFFU, 0xFFU)
};
u8 lbl_3_data_10A8[72] = {
    FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x11U), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x81U), FZGX_U8_QUAD(0x01U, 0x00U, 0x01U, 0x01U), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x81U), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x11U), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x41U), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x21U), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x11U), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x81U), FZGX_U8_QUAD(0x01U, 0x00U, 0x01U, 0x01U), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x81U), FZGX_U8_QUAD(0x01U, 0x00U, 0x01U, 0x01U), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x11U), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x21U), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x11U), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x21U), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x11U), FZGX_U8_QUAD(0xFFU, 0xFFU, 0xFFU, 0xFFU)
};
u8 lbl_3_data_10F0[68] = {
    FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x21U), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x21U), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x21U), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x41U), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x21U), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x21U), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x21U), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x41U), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x11U), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x11U), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x81U), FZGX_U8_QUAD(0x01U, 0x00U, 0x01U, 0x01U), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x81U), FZGX_U8_QUAD(0x01U, 0x00U, 0x01U, 0x01U), FZGX_U8_QUAD(0x01U, 0x00U, 0x00U, 0x81U), FZGX_U8_QUAD(0x01U, 0x00U, 0x01U, 0x01U), FZGX_U8_QUAD(0xFFU, 0xFFU, 0xFFU, 0xFFU)
};
Data_lbl_3_data_1134 lbl_3_data_1134 = {
    {lbl_3_data_F18, lbl_3_data_F60, lbl_3_data_FA4, lbl_3_data_FF4, lbl_3_data_1018, lbl_3_data_103C, lbl_3_data_1060, lbl_3_data_1084, lbl_3_data_10A8, lbl_3_data_10F0},
    10,
    lbl_3_data_1134.tables,
    "vehicle/vehicle_sel.arc.lz",
    "vehicle_parts/parts_all.arc.lz",
    "%s/selst%02d.tpl.lz",
    "stage",
    "%s/selst%02d.gma.lz",
    1,
    0,
};
s32 lbl_3_data_11D4 = -1;
s32 lbl_3_data_11D8 = -1;
u8 lbl_3_data_11DC[0x54] = {
    0x63U, 0x75U, 0x73U, 0x74U, 0x6FU, 0x6DU, 0x69U, 0x7AU, 0x65U, 0x2EU, 0x63U, 0x00U, 0x44U, 0x72U, 0x61U, 0x77U, 0x4FU, 0x72U, 0x64U, 0x53U, 0x79U, 0x73U, 0x00U, 0x00U, 0x53U, 0x74U, 0x61U, 0x72U, 0x74U, 0x20U, 0x43U, 0x75U, 0x73U, 0x74U, 0x6FU, 0x6DU, 0x69U, 0x7AU, 0x65U, 0x20U, 0x3AU, 0x20U, 0x25U, 0x64U, 0x0AU, 0x00U, 0x00U, 0x00U, 0x4CU, 0x69U, 0x67U, 0x68U, 0x74U, 0x4DU, 0x61U, 0x69U, 0x6EU, 0x00U, 0x00U, 0x00U, 0x45U, 0x6EU, 0x64U, 0x20U, 0x20U, 0x20U, 0x43U, 0x75U, 0x73U, 0x74U, 0x6FU, 0x6DU, 0x69U, 0x7AU, 0x65U, 0x20U, 0x3AU, 0x20U, 0x25U, 0x64U, 0x0AU, 0x00U, 0x00U, 0x00U
};
CustomizeScene lbl_3_data_1230[21] = {
    {"SMD_CUST_TOP", {fn_1_12B4, fn_1_12FC, fn_1_1300}},
    {"SMD_CUST_MENU", {fn_3_3E58, fn_3_3F20, fn_3_41B0}},
    {"SMD_CUST_MEMCARD_SAVE", {fn_3_368C, fn_3_381C, fn_3_39F0}},
    {"SMD_CUST_MEMCARD_LOAD", {fn_3_14E4, fn_3_15A0, fn_3_33A0}},
    {"SMD_CUST_GARAGE", {fn_3_4F08, fn_3_5500, fn_3_5B9C}},
    {"SMD_CUST_FZCAR_SEL", {fn_3_4380, fn_3_48E0, fn_3_4BEC}},
    {"SMD_CUST_GARAGE_MENU", {fn_3_5C4C, fn_3_5C8C, fn_3_5CBC}},
    {"SMD_CUST_EMB_TOPMENU", {fn_3_1304C, fn_3_13050, fn_3_13054}},
    {"SMD_CUST_EMB_MENU", {fn_3_13058, fn_3_1305C, fn_3_13060}},
    {"SMD_CUST_EMB_MAKER", {fn_3_130C8, fn_3_1349C, fn_3_1338C}},
    {"SMD_CUST_EMB_PRO", {fn_3_13064, fn_3_13068, fn_3_1306C}},
    {"SMD_CUST_EMB_MEM", {fn_3_13070, fn_3_13074, fn_3_13078}},
    {"SMD_CUST_SHOP_MENU", {fn_3_7038, fn_3_7594, fn_3_7688}},
    {"SMD_CUST_PASTE", {fn_3_11FF0, fn_3_12910, fn_3_12B14}},
    {"SMD_CUST_MACHINE_NAME", {fn_3_7770, fn_3_77B0, fn_3_7864}},
    {"SMD_CUST_PILOT_SEL", {fn_3_7868, fn_3_786C, fn_3_7870}},
    {"SMD_CUST_PARTS_CUST", {fn_3_7E5C, fn_3_8A90, fn_3_9710}},
    {"SMD_CUST_COLCH_MENU", {fn_3_990C, fn_3_A12C, fn_3_ACF4}},
    {"SMD_CUST_CAR_SHOP_MENU", {fn_3_AE74, fn_3_B5FC, fn_3_B6E4}},
    {"SMD_CUST_SHOP_TOP", {fn_3_61B8, fn_3_6270, fn_3_6540}},
    {"SMD_CUST_ITEM_SHOP", {fn_3_680C, fn_3_6D2C, fn_3_6E14}},
};
char lbl_3_data_15CC[5] = "SLOT";
char lbl_3_data_15D4[] = "%s";
char lbl_3_data_15D8[] = "CustomizeMemcardDisp";
#pragma section code_type ".fzgxpool"
void fzgx_data_layout_lbl_3_data_0(void);
#pragma section code_type ".text"








#pragma section code_type ".fzgxpool"
void fzgx_rodata_layout_a(void);
#pragma section code_type ".text"



#pragma section code_type ".fzgxpool"
void fzgx_rodata_layout_b(void);
#pragma section code_type ".text"




#pragma section code_type ".fzgxpool"
void fzgx_rodata_layout_c(void);
#pragma section code_type ".text"










#pragma section code_type ".fzgxpool"
void fzgx_rodata_layout_d(void);
#pragma section code_type ".text"






#pragma section code_type ".fzgxpool"
void fzgx_rodata_layout_e(void);
#pragma section code_type ".text"





#pragma section code_type ".fzgxpool"
void fzgx_rodata_layout_f(void);
#pragma section code_type ".text"
#ifdef __MWERKS__
u32 fn_3_15A0__fzgx_obj_lbl_3_bss_0[2];
#else
FZGX_OWNER(lbl_3_bss_0);
#define fn_3_15A0__fzgx_obj_lbl_3_bss_0 (*(u32 (*)[2])(lbl_3_bss_0__fzgx_owner + 0x0))
#endif
u8 fn_3_15A0__fzgx_pool_gap_8[0xE8];
#ifdef __MWERKS__
CustomizeController fn_3_15A0__fzgx_obj_lbl_3_bss_F0;
#else
FZGX_OWNER(lbl_3_bss_F0);
#define fn_3_15A0__fzgx_obj_lbl_3_bss_F0 (*(CustomizeController *)(lbl_3_bss_F0__fzgx_owner + 0x0))
#endif
u8 fn_3_15A0__fzgx_pool_gap_F8[0x24284];
#ifdef __MWERKS__
u8 fn_3_15A0__fzgx_obj_lbl_3_bss_2437C;
u8 fn_3_15A0__lbl_3_bss_2437C__fzgx_offset_1;
u8 fn_3_15A0__lbl_3_bss_2437C__fzgx_offset_2;
#else
FZGX_OWNER(lbl_3_bss_2437C);
#define fn_3_15A0__fzgx_obj_lbl_3_bss_2437C (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x0))
#define fn_3_15A0__lbl_3_bss_2437C__fzgx_offset_1 (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x1))
#define fn_3_15A0__lbl_3_bss_2437C__fzgx_offset_2 (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x2))
#endif
u8 fn_3_15A0__fzgx_pool_gap_2437F;
#ifdef __MWERKS__
s32 fn_3_15A0__lbl_3_bss_2437C__fzgx_offset_4;
s32 fn_3_15A0__lbl_3_bss_2437C__fzgx_offset_8;
u8 fn_3_15A0__lbl_3_bss_2437C__fzgx_offset_C;
#else
FZGX_OWNER(lbl_3_bss_2437C);
#define fn_3_15A0__lbl_3_bss_2437C__fzgx_offset_4 (*(s32 *)(lbl_3_bss_2437C__fzgx_owner + 0x4))
#define fn_3_15A0__lbl_3_bss_2437C__fzgx_offset_8 (*(s32 *)(lbl_3_bss_2437C__fzgx_owner + 0x8))
#define fn_3_15A0__lbl_3_bss_2437C__fzgx_offset_C (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0xC))
#endif
u8 fn_3_15A0__fzgx_pool_gap_24389;
u8 fn_3_15A0__fzgx_pool_gap_2438A;
u8 fn_3_15A0__fzgx_pool_gap_2438B;
#ifdef __MWERKS__
s32 fn_3_15A0__lbl_3_bss_2437C__fzgx_offset_10;
s32 fn_3_15A0__lbl_3_bss_2437C__fzgx_offset_14;
s32 fn_3_15A0__lbl_3_bss_2437C__fzgx_offset_18;
u8 fn_3_15A0__lbl_3_bss_2437C__fzgx_offset_1C;
#else
FZGX_OWNER(lbl_3_bss_2437C);
#define fn_3_15A0__lbl_3_bss_2437C__fzgx_offset_10 (*(s32 *)(lbl_3_bss_2437C__fzgx_owner + 0x10))
#define fn_3_15A0__lbl_3_bss_2437C__fzgx_offset_14 (*(s32 *)(lbl_3_bss_2437C__fzgx_owner + 0x14))
#define fn_3_15A0__lbl_3_bss_2437C__fzgx_offset_18 (*(s32 *)(lbl_3_bss_2437C__fzgx_owner + 0x18))
#define fn_3_15A0__lbl_3_bss_2437C__fzgx_offset_1C (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x1C))
#endif
u8 fn_3_15A0__fzgx_pool_gap_24399;
u8 fn_3_15A0__fzgx_pool_gap_2439A;
u8 fn_3_15A0__fzgx_pool_gap_2439B;
#ifdef __MWERKS__
s32 fn_3_15A0__lbl_3_bss_2437C__fzgx_offset_20;
#else
FZGX_OWNER(lbl_3_bss_2437C);
#define fn_3_15A0__lbl_3_bss_2437C__fzgx_offset_20 (*(s32 *)(lbl_3_bss_2437C__fzgx_owner + 0x20))
#endif
#pragma section code_type ".fzgxpool"
void fn_3_15A0_fzgx_bss_layout(void);
#pragma section code_type ".text"
inline void customize_save_panel(void);
inline void customize_save_text(const char *text, f32 y);
inline s32 customize_save_move_impl(s32 controller, u8 *choice);
inline void customize_save_result(int allow_missing);
void fn_3_15A0(void);
#ifndef __MWERKS__
char lbl_3_data_C8[] = "Return to previous screen\nwithout saving changes. OK?";
char lbl_3_data_100[] = "";
char lbl_3_data_104[] = "\214\273[\202\260\202\361]\215\335[\202\264\202\242]\202\314\225\317[\202\326\202\361]\215X[\202\261\202\244]\202\360\203Z\201[\203u\202\271\202\270\202\311\n\221O\202\314\211\346\226\312\202\311\226\337[\202\340\202\307]\202\350\202\334\202\267\201B\202\346\202\353\202\265\202\242\202\305\202\267\202\251?\n";
char lbl_3_data_1C0[] = "\214\273[\202\260\202\361]\215\335[\202\264\202\242]\202\314\203p\201[\203c\201A\203p\203C\203\215\203b\203g\202\311\214\210\222\350\202\265\202\334\202\267\201B\n\203Z\201[\203u\202\265\202\304\221O\202\314\211\346\226\312\202\311\226\337[\202\340\202\307]\202\350\202\334\202\267\201B\202\346\202\353\202\265\202\242\202\305\202\267\202\251?\n";
char lbl_3_data_240[] = "Select the current color.\nSave and return to\nthe previous screen. OK?";
char lbl_3_data_288[] = "\214\273[\202\260\202\361]\215\335[\202\264\202\242]\202\314\203J\203\211\201[\202\311\214\210\222\350\202\265\202\334\202\267\201B\n\203Z\201[\203u\202\265\202\304\221O\202\314\211\346\226\312\202\311\226\337[\202\340\202\307]\202\350\202\334\202\267\201B\202\346\202\353\202\265\202\242\202\305\202\267\202\251?\n";
char lbl_3_data_2FC[] = "Save current changes. OK?";
char lbl_3_data_318[] = "\214\273[\202\260\202\361]\215\335[\202\264\202\242]\202\314\225\317[\202\326\202\361]\215X[\202\261\202\244]\202\360\203Z\201[\203u\202\265\202\334\202\267\201B\n\202\346\202\353\202\265\202\242\202\305\202\267\202\251?";
char lbl_3_data_E58[] = "Slot A";
char lbl_3_data_E60[] = "\203X\203\215\203b\203gA";
char lbl_3_data_E6C[] = "Slot B";
char lbl_3_data_E74[] = "\203X\203\215\203b\203gB";
#endif
extern void fn_1_131004(void);
extern uptr fn_1_435C(uptr);
extern void fn_1_426C(u32);
extern void fn_1_47F74(s32);
extern u32 lbl_3_data_BC[2];
void fn_3_33A0(void);
#undef save_slot
#undef save_state
#undef save_previous_state
#undef save_frame
#undef save_attempts
#undef save_error
#undef save_free_blocks
#undef save_free_files
#undef save_result
#undef save_choice
#undef save_timer
#undef customize_save_move
struct fn_3_3438_lbl_3_bss_F0 {
    u32 unk_0;
};
struct fn_3_3438_fn_3_3438_lbl_3_data_B8 {
    u32 unk_0;
};
struct fn_3_3438_lbl_3_bss_20850 {
    uptr unk_0;
};
extern uptr fn_1_435C(uptr);
extern void fn_3_4A84(void);
extern void fn_1_48140(int);
extern void fn_1_426C(u32);
extern void fn_3_5A50(void);
extern void fn_3_AC4C(void);
void fn_3_3438(void);
#include "types.h"
struct fn_3_368C_lbl_3_data_0 {
    u8 pad_0[0xB8];
    u32 unk_B8;
};
struct fn_3_368C_lbl_3_bss_0 {
    u8 pad_0[0xF0];
    u32 unk_F0;
    u8 pad_F4[0x2C];
    u32 unk_120;
}; /* Block-local views of the retail TU clusters; the collapsed TU already declares these objects. */
#if defined(__MWERKS__) && !defined(PROLOG_C_PROLOGUE)
extern struct fn_3_368C_lbl_3_bss_0 lbl_3_bss_0;
extern struct fn_3_368C_lbl_3_data_0 lbl_3_data_0;
#endif
extern void fn_1_130EE8(uptr, uptr);
extern s32 fn_1_3F8C(char *, void *, void *, u32);
extern void fn_1_47F74(s32);
extern void fn_3_4218(void);
extern void fn_3_4C58(void);
extern void fn_3_7CF8(void);
extern void fn_3_9800(void);
extern void fn_3_255DC(void);
extern void fn_3_273F4(void);
extern void fn_3_29508(void);
extern void fn_3_29C94(void);
extern void fn_3_2AAF4(void);
#include "fzgx_run.h"
extern char lbl_3_data_1668[48];
extern u8 lbl_3_data_1698[380];
#define F368C_SAVE_FLAG FZGX_RUN(*(u8 *)((u8 *)v0 + 17316), lbl_3_bss_2437C[0x28])
#define F368C_SAVE_WORD FZGX_RUN(*(u32 *)((u8 *)v0 + 17312), *(u32 *)&lbl_3_bss_2437C[0x24])
#define F368C_POOL FZGX_RUN(*(uptr *)(v0 + 2124), lbl_3_bss_2084C)
#define F368C_POOL2 FZGX_RUN(*(uptr *)(v0 + 2128), lbl_3_bss_20850)
#define F368C_F0 FZGX_RUN(p_lbl_3_bss_0->unk_F0, *(u32 *)&lbl_3_bss_F0)
#define F368C_120 FZGX_RUN(p_lbl_3_bss_0->unk_120, lbl_3_bss_120[0])
#define F368C_B8 FZGX_RUN(p_lbl_3_data_0->unk_B8, *(u32 *)&lbl_3_data_B8)
#define F368C_NAME(off, name) FZGX_RUN_ADDR((u8 *)p_lbl_3_data_0 + (off), name)
void fn_3_368C(void);
#undef F368C_SAVE_FLAG
#undef F368C_SAVE_WORD
#undef F368C_POOL
#undef F368C_POOL2
#undef F368C_F0
#undef F368C_120
#undef F368C_B8
#undef F368C_NAME
#ifdef __MWERKS__
s32 fn_3_381C__fzgx_obj_lbl_3_bss_0;
s32 fn_3_381C__lbl_3_bss_0__fzgx_offset_4;
s32 fn_3_381C__fzgx_obj_lbl_3_bss_8;
u32 fn_3_381C__fzgx_obj_lbl_3_bss_C[3];
u32 fn_3_381C__fzgx_obj_lbl_3_bss_18[2];
u32 fn_3_381C__fzgx_obj_lbl_3_bss_20[52];
u32 fn_3_381C__fzgx_obj_lbl_3_bss_F0[12];
s32 fn_3_381C__fzgx_obj_lbl_3_bss_120;
u32 fn_3_381C__lbl_3_bss_120__fzgx_offset_4[7];
u32 fn_3_381C__fzgx_obj_lbl_3_bss_140[33217];
u16 fn_3_381C__fzgx_obj_lbl_3_bss_20844;
u32 fn_3_381C__fzgx_obj_lbl_3_bss_20848;
u32 fn_3_381C__fzgx_obj_lbl_3_bss_2084C;
#else
FZGX_OWNER(lbl_3_bss_0);
#define fn_3_381C__fzgx_obj_lbl_3_bss_0 (*(s32 *)(lbl_3_bss_0__fzgx_owner + 0x0))
#define fn_3_381C__lbl_3_bss_0__fzgx_offset_4 (*(s32 *)(lbl_3_bss_0__fzgx_owner + 0x4))
FZGX_OWNER(lbl_3_bss_8);
#define fn_3_381C__fzgx_obj_lbl_3_bss_8 (*(s32 *)(lbl_3_bss_8__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_C);
#define fn_3_381C__fzgx_obj_lbl_3_bss_C (*(u32 (*)[3])(lbl_3_bss_C__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_18);
#define fn_3_381C__fzgx_obj_lbl_3_bss_18 (*(u32 (*)[2])(lbl_3_bss_18__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_20);
#define fn_3_381C__fzgx_obj_lbl_3_bss_20 (*(u32 (*)[52])(lbl_3_bss_20__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_F0);
#define fn_3_381C__fzgx_obj_lbl_3_bss_F0 (*(u32 (*)[12])(lbl_3_bss_F0__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_120);
#define fn_3_381C__fzgx_obj_lbl_3_bss_120 (*(s32 *)(lbl_3_bss_120__fzgx_owner + 0x0))
#define fn_3_381C__lbl_3_bss_120__fzgx_offset_4 (*(u32 (*)[7])(lbl_3_bss_120__fzgx_owner + 0x4))
FZGX_OWNER(lbl_3_bss_140);
#define fn_3_381C__fzgx_obj_lbl_3_bss_140 (*(u32 (*)[33217])(lbl_3_bss_140__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_20844);
#define fn_3_381C__fzgx_obj_lbl_3_bss_20844 (*(u16 *)(lbl_3_bss_20844__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_20848);
#define fn_3_381C__fzgx_obj_lbl_3_bss_20848 (*(u32 *)(lbl_3_bss_20848__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_2084C);
#define fn_3_381C__fzgx_obj_lbl_3_bss_2084C (*(uptr *)(lbl_3_bss_2084C__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
uptr fn_3_381C__fzgx_obj_lbl_3_bss_20850;
#else
FZGX_OWNER(lbl_3_bss_20850);
#define fn_3_381C__fzgx_obj_lbl_3_bss_20850 (*(uptr *)(lbl_3_bss_20850__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
u32 fn_3_381C__fzgx_obj_lbl_3_bss_20854[3];
u32 fn_3_381C__fzgx_obj_lbl_3_bss_20860[1088];
u32 fn_3_381C__fzgx_obj_lbl_3_bss_21960[2592];
u32 fn_3_381C__fzgx_obj_lbl_3_bss_241E0[100];
u32 fn_3_381C__fzgx_obj_lbl_3_bss_24370[3];
u8 fn_3_381C__fzgx_obj_lbl_3_bss_2437C;
u8 fn_3_381C__lbl_3_bss_2437C__fzgx_offset_1;
u8 fn_3_381C__lbl_3_bss_2437C__fzgx_offset_2;
u8 fn_3_381C__lbl_3_bss_2437C__fzgx_offset_3;
u8 fn_3_381C__lbl_3_bss_2437C__fzgx_offset_4;
u8 fn_3_381C__lbl_3_bss_2437C__fzgx_offset_5;
u8 fn_3_381C__lbl_3_bss_2437C__fzgx_offset_6;
u8 fn_3_381C__lbl_3_bss_2437C__fzgx_offset_7;
u8 fn_3_381C__lbl_3_bss_2437C__fzgx_offset_8;
u8 fn_3_381C__lbl_3_bss_2437C__fzgx_offset_9;
u8 fn_3_381C__lbl_3_bss_2437C__fzgx_offset_A;
u8 fn_3_381C__lbl_3_bss_2437C__fzgx_offset_B;
u8 fn_3_381C__lbl_3_bss_2437C__fzgx_offset_C;
u8 fn_3_381C__lbl_3_bss_2437C__fzgx_offset_D;
u8 fn_3_381C__lbl_3_bss_2437C__fzgx_offset_E;
u8 fn_3_381C__lbl_3_bss_2437C__fzgx_offset_F;
u8 fn_3_381C__lbl_3_bss_2437C__fzgx_offset_10;
u8 fn_3_381C__lbl_3_bss_2437C__fzgx_offset_11;
u8 fn_3_381C__lbl_3_bss_2437C__fzgx_offset_12;
u8 fn_3_381C__lbl_3_bss_2437C__fzgx_offset_13;
u8 fn_3_381C__lbl_3_bss_2437C__fzgx_offset_14;
u8 fn_3_381C__lbl_3_bss_2437C__fzgx_offset_15;
u8 fn_3_381C__lbl_3_bss_2437C__fzgx_offset_16;
u8 fn_3_381C__lbl_3_bss_2437C__fzgx_offset_17;
u8 fn_3_381C__lbl_3_bss_2437C__fzgx_offset_18;
u8 fn_3_381C__lbl_3_bss_2437C__fzgx_offset_19;
u8 fn_3_381C__lbl_3_bss_2437C__fzgx_offset_1A;
u8 fn_3_381C__lbl_3_bss_2437C__fzgx_offset_1B;
u8 fn_3_381C__lbl_3_bss_2437C__fzgx_offset_1C;
u8 fn_3_381C__lbl_3_bss_2437C__fzgx_offset_1D;
u8 fn_3_381C__lbl_3_bss_2437C__fzgx_offset_1E;
u8 fn_3_381C__lbl_3_bss_2437C__fzgx_offset_1F;
u8 fn_3_381C__lbl_3_bss_2437C__fzgx_offset_20;
u8 fn_3_381C__lbl_3_bss_2437C__fzgx_offset_21;
u8 fn_3_381C__lbl_3_bss_2437C__fzgx_offset_22;
u8 fn_3_381C__lbl_3_bss_2437C__fzgx_offset_23;
u32 fn_3_381C__lbl_3_bss_2437C__fzgx_offset_24;
u8 fn_3_381C__lbl_3_bss_2437C__fzgx_offset_28;
u8 fn_3_381C__lbl_3_bss_2437C__fzgx_offset_29;
u8 fn_3_381C__lbl_3_bss_2437C__fzgx_offset_2A;
u8 fn_3_381C__lbl_3_bss_2437C__fzgx_offset_2B;
u32 fn_3_381C__fzgx_obj_lbl_3_bss_243A8[6];
#else
FZGX_OWNER(lbl_3_bss_20854);
#define fn_3_381C__fzgx_obj_lbl_3_bss_20854 (*(u32 (*)[3])(lbl_3_bss_20854__fzgx_owner + 0x0))
#define fn_3_381C__fzgx_obj_lbl_3_bss_20860 (*(u32 (*)[sizeof(lbl_3_bss_20860) / sizeof(u32)])lbl_3_bss_20860)
FZGX_OWNER(lbl_3_bss_21960);
#define fn_3_381C__fzgx_obj_lbl_3_bss_21960 (*(u32 (*)[4 * sizeof(StaticDispSet) / 4])(lbl_3_bss_21960__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_241E0);
#define fn_3_381C__fzgx_obj_lbl_3_bss_241E0 (*(u32 (*)[100])(lbl_3_bss_241E0__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_24370);
#define fn_3_381C__fzgx_obj_lbl_3_bss_24370 (*(u32 (*)[3])(lbl_3_bss_24370__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_2437C);
#define fn_3_381C__fzgx_obj_lbl_3_bss_2437C (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x0))
#define fn_3_381C__lbl_3_bss_2437C__fzgx_offset_1 (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x1))
#define fn_3_381C__lbl_3_bss_2437C__fzgx_offset_2 (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x2))
#define fn_3_381C__lbl_3_bss_2437C__fzgx_offset_3 (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x3))
#define fn_3_381C__lbl_3_bss_2437C__fzgx_offset_4 (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x4))
#define fn_3_381C__lbl_3_bss_2437C__fzgx_offset_5 (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x5))
#define fn_3_381C__lbl_3_bss_2437C__fzgx_offset_6 (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x6))
#define fn_3_381C__lbl_3_bss_2437C__fzgx_offset_7 (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x7))
#define fn_3_381C__lbl_3_bss_2437C__fzgx_offset_8 (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x8))
#define fn_3_381C__lbl_3_bss_2437C__fzgx_offset_9 (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x9))
#define fn_3_381C__lbl_3_bss_2437C__fzgx_offset_A (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0xA))
#define fn_3_381C__lbl_3_bss_2437C__fzgx_offset_B (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0xB))
#define fn_3_381C__lbl_3_bss_2437C__fzgx_offset_C (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0xC))
#define fn_3_381C__lbl_3_bss_2437C__fzgx_offset_D (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0xD))
#define fn_3_381C__lbl_3_bss_2437C__fzgx_offset_E (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0xE))
#define fn_3_381C__lbl_3_bss_2437C__fzgx_offset_F (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0xF))
#define fn_3_381C__lbl_3_bss_2437C__fzgx_offset_10 (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x10))
#define fn_3_381C__lbl_3_bss_2437C__fzgx_offset_11 (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x11))
#define fn_3_381C__lbl_3_bss_2437C__fzgx_offset_12 (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x12))
#define fn_3_381C__lbl_3_bss_2437C__fzgx_offset_13 (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x13))
#define fn_3_381C__lbl_3_bss_2437C__fzgx_offset_14 (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x14))
#define fn_3_381C__lbl_3_bss_2437C__fzgx_offset_15 (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x15))
#define fn_3_381C__lbl_3_bss_2437C__fzgx_offset_16 (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x16))
#define fn_3_381C__lbl_3_bss_2437C__fzgx_offset_17 (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x17))
#define fn_3_381C__lbl_3_bss_2437C__fzgx_offset_18 (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x18))
#define fn_3_381C__lbl_3_bss_2437C__fzgx_offset_19 (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x19))
#define fn_3_381C__lbl_3_bss_2437C__fzgx_offset_1A (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x1A))
#define fn_3_381C__lbl_3_bss_2437C__fzgx_offset_1B (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x1B))
#define fn_3_381C__lbl_3_bss_2437C__fzgx_offset_1C (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x1C))
#define fn_3_381C__lbl_3_bss_2437C__fzgx_offset_1D (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x1D))
#define fn_3_381C__lbl_3_bss_2437C__fzgx_offset_1E (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x1E))
#define fn_3_381C__lbl_3_bss_2437C__fzgx_offset_1F (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x1F))
#define fn_3_381C__lbl_3_bss_2437C__fzgx_offset_20 (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x20))
#define fn_3_381C__lbl_3_bss_2437C__fzgx_offset_21 (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x21))
#define fn_3_381C__lbl_3_bss_2437C__fzgx_offset_22 (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x22))
#define fn_3_381C__lbl_3_bss_2437C__fzgx_offset_23 (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x23))
#define fn_3_381C__lbl_3_bss_2437C__fzgx_offset_24 (*(u32 *)(lbl_3_bss_2437C__fzgx_owner + 0x24))
#define fn_3_381C__lbl_3_bss_2437C__fzgx_offset_28 (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x28))
#define fn_3_381C__lbl_3_bss_2437C__fzgx_offset_29 (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x29))
#define fn_3_381C__lbl_3_bss_2437C__fzgx_offset_2A (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x2A))
#define fn_3_381C__lbl_3_bss_2437C__fzgx_offset_2B (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x2B))
FZGX_OWNER(lbl_3_bss_243A8);
#define fn_3_381C__fzgx_obj_lbl_3_bss_243A8 (*(u32 (*)[6])(lbl_3_bss_243A8__fzgx_owner + 0x0))
#endif
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") void fn_3_381C_fzgx_bss_prime(void);
#pragma section code_type ".text"
extern u32 lbl_3_data_B4;
extern s32 fn_1_1310E0(void);
extern int fn_1_4C10(void);
extern void fn_1_131050(void *, u32);
extern void fn_1_1310B8(void);
extern void fn_1_4A00(s32, u8, void *);
void fn_3_381C(void);
#include "rel/customize/globals.h"
extern void fn_80008BA8(void *, void *, u32);
extern void fn_1_131004(void);
struct Selection {
    u8 pad_0[8];
    s16 unk_8;
}; /* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
#ifdef __MWERKS__
s32 fn_3_39F0__fzgx_obj_lbl_3_bss_0;
s32 fn_3_39F0__lbl_3_bss_0__fzgx_offset_4;
u32 fn_3_39F0__fzgx_obj_lbl_3_bss_8;
u32 fn_3_39F0__fzgx_obj_lbl_3_bss_C[3];
u32 fn_3_39F0__fzgx_obj_lbl_3_bss_18[2];
u32 fn_3_39F0__fzgx_obj_lbl_3_bss_20[52];
u32 fn_3_39F0__fzgx_obj_lbl_3_bss_F0[12];
s32 fn_3_39F0__fzgx_obj_lbl_3_bss_120;
u32 fn_3_39F0__lbl_3_bss_120__fzgx_offset_4[7];
u32 fn_3_39F0__fzgx_obj_lbl_3_bss_140[33217];
u16 fn_3_39F0__fzgx_obj_lbl_3_bss_20844;
u32 fn_3_39F0__fzgx_obj_lbl_3_bss_20848;
u32 fn_3_39F0__fzgx_obj_lbl_3_bss_2084C;
#else
FZGX_OWNER(lbl_3_bss_0);
#define fn_3_39F0__fzgx_obj_lbl_3_bss_0 (*(s32 *)(lbl_3_bss_0__fzgx_owner + 0x0))
#define fn_3_39F0__lbl_3_bss_0__fzgx_offset_4 (*(s32 *)(lbl_3_bss_0__fzgx_owner + 0x4))
FZGX_OWNER(lbl_3_bss_8);
#define fn_3_39F0__fzgx_obj_lbl_3_bss_8 (*(u32 *)(lbl_3_bss_8__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_C);
#define fn_3_39F0__fzgx_obj_lbl_3_bss_C (*(u32 (*)[3])(lbl_3_bss_C__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_18);
#define fn_3_39F0__fzgx_obj_lbl_3_bss_18 (*(u32 (*)[2])(lbl_3_bss_18__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_20);
#define fn_3_39F0__fzgx_obj_lbl_3_bss_20 (*(u32 (*)[52])(lbl_3_bss_20__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_F0);
#define fn_3_39F0__fzgx_obj_lbl_3_bss_F0 (*(u32 (*)[12])(lbl_3_bss_F0__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_120);
#define fn_3_39F0__fzgx_obj_lbl_3_bss_120 (*(s32 *)(lbl_3_bss_120__fzgx_owner + 0x0))
#define fn_3_39F0__lbl_3_bss_120__fzgx_offset_4 (*(u32 (*)[7])(lbl_3_bss_120__fzgx_owner + 0x4))
FZGX_OWNER(lbl_3_bss_140);
#define fn_3_39F0__fzgx_obj_lbl_3_bss_140 (*(u32 (*)[33217])(lbl_3_bss_140__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_20844);
#define fn_3_39F0__fzgx_obj_lbl_3_bss_20844 (*(u16 *)(lbl_3_bss_20844__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_20848);
#define fn_3_39F0__fzgx_obj_lbl_3_bss_20848 (*(u32 *)(lbl_3_bss_20848__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_2084C);
#define fn_3_39F0__fzgx_obj_lbl_3_bss_2084C (*(uptr *)(lbl_3_bss_2084C__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
uptr fn_3_39F0__fzgx_obj_lbl_3_bss_20850;
#else
FZGX_OWNER(lbl_3_bss_20850);
#define fn_3_39F0__fzgx_obj_lbl_3_bss_20850 (*(uptr *)(lbl_3_bss_20850__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
u32 fn_3_39F0__fzgx_obj_lbl_3_bss_20854[3];
u32 fn_3_39F0__fzgx_obj_lbl_3_bss_20860[1088];
u32 fn_3_39F0__fzgx_obj_lbl_3_bss_21960[2592];
u32 fn_3_39F0__fzgx_obj_lbl_3_bss_241E0[100];
u32 fn_3_39F0__fzgx_obj_lbl_3_bss_24370;
#else
FZGX_OWNER(lbl_3_bss_20854);
#define fn_3_39F0__fzgx_obj_lbl_3_bss_20854 (*(u32 (*)[3])(lbl_3_bss_20854__fzgx_owner + 0x0))
#define fn_3_39F0__fzgx_obj_lbl_3_bss_20860 (*(u32 (*)[sizeof(lbl_3_bss_20860) / sizeof(u32)])lbl_3_bss_20860)
FZGX_OWNER(lbl_3_bss_21960);
#define fn_3_39F0__fzgx_obj_lbl_3_bss_21960 (*(u32 (*)[4 * sizeof(StaticDispSet) / 4])(lbl_3_bss_21960__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_241E0);
#define fn_3_39F0__fzgx_obj_lbl_3_bss_241E0 (*(u32 (*)[100])(lbl_3_bss_241E0__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_24370);
#define fn_3_39F0__fzgx_obj_lbl_3_bss_24370 (*(u32 *)(lbl_3_bss_24370__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
uptr fn_3_39F0__lbl_3_bss_24370__fzgx_offset_4;
#else
#define fn_3_39F0__lbl_3_bss_24370__fzgx_offset_4 (*(uptr *)&lbl_3_bss_24370.func)
#endif
#ifdef __MWERKS__
u32 fn_3_39F0__lbl_3_bss_24370__fzgx_offset_8;
u8 fn_3_39F0__fzgx_obj_lbl_3_bss_2437C;
u8 fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_1;
u8 fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_2;
u8 fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_3;
u8 fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_4;
u8 fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_5;
u8 fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_6;
u8 fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_7;
u8 fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_8;
u8 fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_9;
u8 fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_A;
u8 fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_B;
u8 fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_C;
u8 fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_D;
u8 fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_E;
u8 fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_F;
u8 fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_10;
u8 fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_11;
u8 fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_12;
u8 fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_13;
u8 fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_14;
u8 fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_15;
u8 fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_16;
u8 fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_17;
u8 fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_18;
u8 fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_19;
u8 fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_1A;
u8 fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_1B;
u8 fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_1C;
u8 fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_1D;
u8 fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_1E;
u8 fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_1F;
u8 fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_20;
u8 fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_21;
u8 fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_22;
u8 fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_23;
s32 fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_24;
u8 fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_28;
u8 fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_29;
u8 fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_2A;
u8 fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_2B;
u32 fn_3_39F0__fzgx_obj_lbl_3_bss_243A8[6];
u32 fn_3_39F0__fzgx_obj_lbl_3_bss_243C0[8304];
#else
FZGX_OWNER(lbl_3_bss_24370);
#define fn_3_39F0__lbl_3_bss_24370__fzgx_offset_8 (*(uptr *)&lbl_3_bss_24370.arg)
FZGX_OWNER(lbl_3_bss_2437C);
#define fn_3_39F0__fzgx_obj_lbl_3_bss_2437C (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x0))
#define fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_1 (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x1))
#define fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_2 (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x2))
#define fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_3 (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x3))
#define fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_4 (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x4))
#define fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_5 (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x5))
#define fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_6 (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x6))
#define fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_7 (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x7))
#define fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_8 (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x8))
#define fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_9 (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x9))
#define fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_A (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0xA))
#define fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_B (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0xB))
#define fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_C (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0xC))
#define fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_D (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0xD))
#define fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_E (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0xE))
#define fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_F (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0xF))
#define fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_10 (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x10))
#define fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_11 (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x11))
#define fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_12 (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x12))
#define fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_13 (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x13))
#define fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_14 (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x14))
#define fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_15 (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x15))
#define fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_16 (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x16))
#define fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_17 (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x17))
#define fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_18 (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x18))
#define fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_19 (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x19))
#define fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_1A (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x1A))
#define fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_1B (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x1B))
#define fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_1C (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x1C))
#define fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_1D (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x1D))
#define fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_1E (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x1E))
#define fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_1F (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x1F))
#define fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_20 (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x20))
#define fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_21 (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x21))
#define fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_22 (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x22))
#define fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_23 (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x23))
#define fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_24 (*(s32 *)(lbl_3_bss_2437C__fzgx_owner + 0x24))
#define fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_28 (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x28))
#define fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_29 (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x29))
#define fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_2A (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x2A))
#define fn_3_39F0__lbl_3_bss_2437C__fzgx_offset_2B (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x2B))
FZGX_OWNER(lbl_3_bss_243A8);
#define fn_3_39F0__fzgx_obj_lbl_3_bss_243A8 (*(u32 (*)[6])(lbl_3_bss_243A8__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_243C0);
#define fn_3_39F0__fzgx_obj_lbl_3_bss_243C0 (*(u32 (*)[8304])(lbl_3_bss_243C0__fzgx_owner + 0x0))
#endif
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") void fn_3_39F0_fzgx_bss_prime(void);
#pragma section code_type ".text"
void fn_3_39F0(void);
typedef struct fn_3_3AE8_MenuEntry {
    u8 unk_0;
    u8 unk_1;
    s16 unk_2;
    char unk_4[0x20];
} fn_3_3AE8_MenuEntry;
extern u32 lbl_1_bss_6EAB4;
extern s16 lbl_3_bss_2C580;
extern int fn_1_4C10(void);
extern void fn_1_4A00(s32, u8, void *);
extern void fn_1_49410(void);
extern void fn_1_495D8(u16, u16, f32);
extern void fn_1_496FC(f32, f32);
extern void fn_1_4AE0C(const char *, ...);
extern void fn_1_49514(CustomizeColor);
extern void fn_1_4A0D8(const char *); /* Retail literal pool (lbl_3_rodata_0 .. 0xF8), primed in first-use order. */
#pragma section code_type ".fzgxpool"

__declspec(section ".fzgxpool") void fn_3_3AE8_pool_keep1(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_3AE8_pool_prime2(void);

__declspec(section ".fzgxpool") void fn_3_3AE8_pool_keep3(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_3AE8_pool_prime4(void);

__declspec(section ".fzgxpool") void fn_3_3AE8_pool_keep5(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_3AE8_pool_prime6(void);

__declspec(section ".fzgxpool") void fn_3_3AE8_pool_keep7(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_3AE8_pool_prime8(void);

__declspec(section ".fzgxpool") void fn_3_3AE8_pool_keep9(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_3AE8_pool_prime10(void);

__declspec(section ".fzgxpool") void fn_3_3AE8_pool_keep11(void); /* fzgx-allow: S2 pool primer sink */


__declspec(section ".fzgxpool") void fn_3_3AE8_pool_keep12(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_3AE8_pool_prime13(void);
#pragma section code_type ".text"
#include "fzgx_run.h"
extern u8 lbl_3_data_1698[380];
#define F3AE8_TIMER FZGX_RUN(*(s16 *)(data + 0xA8), lbl_3_data_A8[0])
#define F3AE8_AT(off, name) FZGX_RUN_ADDR(data + (off), name)
void fn_3_3AE8(s16 arg0, fn_3_3AE8_MenuEntry *arg1, s16 arg2);
#undef F3AE8_TIMER
#undef F3AE8_AT
#include "types.h"
extern uptr lbl_3_bss_20850; /* Block-local views of the retail TU clusters; the collapsed TU already declares these objects. */
#if defined(__MWERKS__) && !defined(PROLOG_C_PROLOGUE)
extern struct fn_3_3E58_lbl_3_data_0 lbl_3_data_0;
#endif
extern s32 fn_1_3F8C(char *, void *, void *, u32);
extern uptr fn_1_435C(uptr);
extern void fn_1_47F74(s32);
extern void fn_1_4A00(s32, u8, void *);
extern void fn_1_A176C(void *, s32);
extern uptr lbl_1_bss_6EAD0;
extern s32 lbl_3_bss_120[8];
extern u32 lbl_3_bss_243A8[6];
extern void fn_3_2C164(void);
struct fn_3_3E58_lbl_3_data_0 {
    u8 pad_0[0xB8];
    u32 unk_B8;
    u8 pad_BC[0x8];
    s16 unk_C4;
};
#include "fzgx_run.h"
extern u8 lbl_3_data_1698[380];
#define F3E58_B8 FZGX_RUN(p_lbl_3_data_0->unk_B8, *(u32 *)&lbl_3_data_B8)
#define F3E58_C4 FZGX_RUN(p_lbl_3_data_0->unk_C4, lbl_3_data_C4)
#define F3E58_NAME(off, name) FZGX_RUN_ADDR((u8 *)p_lbl_3_data_0 + (off), name)
void fn_3_3E58(void);
#undef F3E58_B8
#undef F3E58_C4
#undef F3E58_NAME
extern u32 lbl_801A66A8;
extern int fn_1_4C10(void);
extern void fn_1_4A00(s32, u8, void *);
extern void fn_1_A2D84(u32);
void fn_3_3F20(void);
extern uptr fn_1_435C(uptr);
extern void fn_1_426C(u32);
extern void fn_1_48140(int);
void fn_3_41B0(void);
extern void fn_3_5F28(void);
extern void fn_1_47F74(s32);
void fn_3_4218(void);
#include "types.h"
#if defined(__MWERKS__) && !defined(PROLOG_C_PROLOGUE)
extern u8 lbl_3_bss_140;
extern struct fn_3_4380_lbl_3_data_0 lbl_3_data_0;
#endif
struct fn_3_4380_lbl_3_data_0 {
    u8 pad_0[0xB8];
    s32 unk_B8;
    u8 pad_BC[0x8];
    s16 unk_C4;
};
struct fn_3_4380_lbl_1_bss_8B3A0 {
    u8 pad_0[0x9E];
    u8 unk_9E;
};
typedef struct {
    s16 key;
    u16 pad;
    u32 mask;
} Sig_fn_1_152970_Fn152970Entry;
#ifdef __MWERKS__
extern s16 lbl_1_bss_966;
#endif
extern s32 fn_1_3F8C(char *, void *, void *, u32);
extern s32 fn_8006FDEC(void);
extern struct fn_3_4380_lbl_1_bss_8B3A0 lbl_1_bss_8B3A0;
extern void fn_1_152208(void *, u32, void *, u32, u32);
extern u32 lbl_3_bss_2C584[98];
extern void fn_1_4A00(s32, u8, void *);
extern void fn_3_29508(void);
extern void fn_3_4218(void);
extern void fn_3_7A08(s16 *, s16 *, int);
extern s32 fn_1_152970(s16 *, s16 *, s16, u32, void *, s16, s16); /* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
#ifdef __MWERKS__
u32 fn_3_4380__fzgx_obj_lbl_3_bss_0[2];
#else
#include "fzgx_interior.h"
FZGX_OWNER(lbl_3_bss_0);
#define fn_3_4380__fzgx_obj_lbl_3_bss_0 (*(u32 (*)[2])(lbl_3_bss_0__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
u32 fn_3_4380__lbl_3_bss_8;
u32 fn_3_4380__lbl_3_bss_C[3];
#else
#include "fzgx_interior.h"
FZGX_OWNER(lbl_3_bss_8);
#define fn_3_4380__lbl_3_bss_8 (*(u32 *)(lbl_3_bss_8__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_C);
#define fn_3_4380__lbl_3_bss_C (*(u32 (*)[3])(lbl_3_bss_C__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
u32 fn_3_4380__fzgx_obj_lbl_3_bss_18[2];
s16 fn_3_4380__fzgx_obj_lbl_3_bss_20[0x68];
u8 fn_3_4380__fzgx_obj_lbl_3_bss_F0;
#else
#include "fzgx_interior.h"
FZGX_OWNER(lbl_3_bss_18);
#define fn_3_4380__fzgx_obj_lbl_3_bss_18 (*(u32 (*)[2])(lbl_3_bss_18__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_20);
#define fn_3_4380__fzgx_obj_lbl_3_bss_20 (*(s16 (*)[104])(lbl_3_bss_20__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_F0);
#define fn_3_4380__fzgx_obj_lbl_3_bss_F0 (*(u8 *)(lbl_3_bss_F0__fzgx_owner + 0x0))
#endif
u8 fn_3_4380__fzgx_pool_lbl_3_bss_F0_fill_F1;
u16 fn_3_4380__fzgx_pool_lbl_3_bss_F0_fill_F2;
u32 fn_3_4380__fzgx_pool_lbl_3_bss_F0_fill_F4[11];
#ifdef __MWERKS__
s32 fn_3_4380__lbl_3_bss_120;
#else
#include "fzgx_interior.h"
FZGX_OWNER(lbl_3_bss_120);
#define fn_3_4380__lbl_3_bss_120 (*(s32 *)(lbl_3_bss_120__fzgx_owner + 0x0))
#endif
u32 fn_3_4380__fzgx_pool_lbl_3_bss_120_fill_124[7];
u32 fn_3_4380__fzgx_pool_lbl_3_bss_140_fill_140[32688];
u8 fn_3_4380__fzgx_pool_lbl_3_bss_140_1FEC0;
u8 fn_3_4380__fzgx_pool_lbl_3_bss_140_fill_20001;
u16 fn_3_4380__fzgx_pool_lbl_3_bss_140_fill_20002;
u32 fn_3_4380__fzgx_pool_lbl_3_bss_140_fill_20004[528];
#ifdef __MWERKS__
u16 fn_3_4380__lbl_3_bss_20844;
#else
#include "fzgx_interior.h"
FZGX_OWNER(lbl_3_bss_20844);
#define fn_3_4380__lbl_3_bss_20844 (*(u16 *)(lbl_3_bss_20844__fzgx_owner + 0x0))
#endif
u16 fn_3_4380__fzgx_pool_lbl_3_bss_20844_fill_20846;
#ifdef __MWERKS__
u32 fn_3_4380__lbl_3_bss_20848;
u32 fn_3_4380__lbl_3_bss_2084C;
#else
#include "fzgx_interior.h"
FZGX_OWNER(lbl_3_bss_20848);
#define fn_3_4380__lbl_3_bss_20848 (*(u32 *)(lbl_3_bss_20848__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_2084C);
#define fn_3_4380__lbl_3_bss_2084C (*(uptr *)(lbl_3_bss_2084C__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
uptr fn_3_4380__lbl_3_bss_20850;
#else
FZGX_OWNER(lbl_3_bss_20850);
#define fn_3_4380__lbl_3_bss_20850 (*(uptr *)(lbl_3_bss_20850__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
u32 fn_3_4380__lbl_3_bss_20854[3];
u32 fn_3_4380__lbl_3_bss_20860[0x440];
u8 fn_3_4380__lbl_3_bss_21960[0x2880];
f32 fn_3_4380__lbl_3_bss_241E0[100];
u32 fn_3_4380__lbl_3_bss_24370[3];
u8 fn_3_4380__lbl_3_bss_2437C[0x2C];
u32 fn_3_4380__lbl_3_bss_243A8;
#else
#include "fzgx_interior.h"
FZGX_OWNER(lbl_3_bss_20854);
#define fn_3_4380__lbl_3_bss_20854 (*(u32 (*)[3])(lbl_3_bss_20854__fzgx_owner + 0x0))
#define fn_3_4380__lbl_3_bss_20860 (*(u32 (*)[sizeof(lbl_3_bss_20860) / sizeof(u32)])lbl_3_bss_20860)
FZGX_OWNER(lbl_3_bss_21960);
#define fn_3_4380__lbl_3_bss_21960 (*(u8 (*)[4 * sizeof(StaticDispSet)])(lbl_3_bss_21960__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_241E0);
#define fn_3_4380__lbl_3_bss_241E0 (*(f32 (*)[100])(lbl_3_bss_241E0__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_24370);
#define fn_3_4380__lbl_3_bss_24370 (*(u32 (*)[3])(lbl_3_bss_24370__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_2437C);
#define fn_3_4380__lbl_3_bss_2437C (*(u8 (*)[44])(lbl_3_bss_2437C__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_243A8);
#define fn_3_4380__lbl_3_bss_243A8 (*(u32 *)(lbl_3_bss_243A8__fzgx_owner + 0x0))
#endif
#pragma section code_type ".fzgxpool"
void fzgx_bss_layout(void);
#pragma section code_type ".text"
#include "fzgx_run.h"
extern char lbl_3_data_1668[48];
#define F4380_B8 FZGX_RUN(p_lbl_3_data_0->unk_B8, lbl_3_data_B8)
#define F4380_C4 FZGX_RUN(p_lbl_3_data_0->unk_C4, lbl_3_data_C4)
#define F4380_NAME(off, name) FZGX_RUN_ADDR((uptr)p_lbl_3_data_0 + (off), name)
void fn_3_4380(void);
#undef F4380_B8
#undef F4380_C4
#undef F4380_NAME
extern s16 lbl_3_data_C4;
extern u32 fn_1_152CB4(s16, s32, s32, void *, s16, s16);
extern u32 fn_1_8D5F0(s16);
extern s32 fn_1_F7BE4(s16);
extern u32 lbl_3_bss_2C584[98];
extern void fn_1_A2D84(u32);
extern s32 fn_1_152970(s16 *, s16 *, s16, u32, void *, s16, s16);
extern void fn_3_7A08(s16 *, s16 *, int);
extern void fn_3_BD00(s32, s32, s32, u32);
extern s32 fn_3_837C(s16);
struct fn_3_4538_SaveRecord {
    u8 pad_0[5];
    u8 unk_5;
    u8 pad_6[0x819A];
    u8 machine;
    u8 pad_81A1[0x1F];
};
s32 fn_3_4538(void);
extern u32 lbl_3_data_B4;
extern s32 fn_3_4538(void);
extern int fn_1_4C10(void);
extern void fn_80008BA8(void *, void *, u32);
extern void fn_1_1280(u32);
#ifdef __MWERKS__
Obj_3_bss_0 fn_3_48E0__lbl_3_bss_0;
s32 fn_3_48E0__lbl_3_bss_8;
s32 fn_3_48E0__lbl_3_bss_C[3];
s16 fn_3_48E0__lbl_3_bss_18[4];
CustomizePanel fn_3_48E0__lbl_3_bss_20;
Obj_3_bss_F0 fn_3_48E0__lbl_3_bss_F0;
s32 fn_3_48E0__lbl_3_bss_120[8];
Obj_3_bss_140 fn_3_48E0__lbl_3_bss_140;
u16 fn_3_48E0__lbl_3_bss_20844;
u32 fn_3_48E0__lbl_3_bss_20848;
u32 fn_3_48E0__lbl_3_bss_2084C;
#else
FZGX_OWNER(lbl_3_bss_0);
#define fn_3_48E0__lbl_3_bss_0 (*(Obj_3_bss_0 *)(lbl_3_bss_0__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_8);
#define fn_3_48E0__lbl_3_bss_8 (*(s32 *)(lbl_3_bss_8__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_C);
#define fn_3_48E0__lbl_3_bss_C (*(s32 (*)[3])(lbl_3_bss_C__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_18);
#define fn_3_48E0__lbl_3_bss_18 (*(s16 (*)[4])(lbl_3_bss_18__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_20);
#define fn_3_48E0__lbl_3_bss_20 (*(CustomizePanel *)(lbl_3_bss_20__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_F0);
#define fn_3_48E0__lbl_3_bss_F0 (*(Obj_3_bss_F0 *)(lbl_3_bss_F0__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_120);
#define fn_3_48E0__lbl_3_bss_120 (*(s32 (*)[8])(lbl_3_bss_120__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_140);
#define fn_3_48E0__lbl_3_bss_140 (*(Obj_3_bss_140 *)(lbl_3_bss_140__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_20844);
#define fn_3_48E0__lbl_3_bss_20844 (*(u16 *)(lbl_3_bss_20844__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_20848);
#define fn_3_48E0__lbl_3_bss_20848 (*(u32 *)(lbl_3_bss_20848__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_2084C);
#define fn_3_48E0__lbl_3_bss_2084C (*(uptr *)(lbl_3_bss_2084C__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
u32 fn_3_48E0__lbl_3_bss_20850;
#else
FZGX_OWNER(lbl_3_bss_20850);
#define fn_3_48E0__lbl_3_bss_20850 (*(u32 *)(lbl_3_bss_20850__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
u32 fn_3_48E0__lbl_3_bss_20854[3];
CustomizeEntry fn_3_48E0__lbl_3_bss_20860[4];
u8 fn_3_48E0__lbl_3_bss_21960[10368];
f32 fn_3_48E0__lbl_3_bss_241E0[0x64];
u32 fn_3_48E0__lbl_3_bss_24370;
#else
FZGX_OWNER(lbl_3_bss_20854);
#define fn_3_48E0__lbl_3_bss_20854 (*(u32 (*)[3])(lbl_3_bss_20854__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_20860);
#define fn_3_48E0__lbl_3_bss_20860 (*(CustomizeEntry (*)[4])(lbl_3_bss_20860__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_21960);
#define fn_3_48E0__lbl_3_bss_21960 (*(u8 (*)[4 * sizeof(StaticDispSet)])(lbl_3_bss_21960__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_241E0);
#define fn_3_48E0__lbl_3_bss_241E0 (*(f32 (*)[100])(lbl_3_bss_241E0__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_24370);
#define fn_3_48E0__lbl_3_bss_24370 (*(u32 *)(lbl_3_bss_24370__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
extern int (*lbl_3_bss_24370__fzgx_offset_4)(Fn3AF8Arg *);
void *fn_3_48E0__lbl_3_bss_24370__fzgx_offset_8;
#else
#define fn_3_48E0__lbl_3_bss_24370__fzgx_offset_8 (lbl_3_bss_24370.arg)
#endif
#ifdef __MWERKS__
u8 fn_3_48E0__lbl_3_bss_2437C[0x2C];
u32 fn_3_48E0__lbl_3_bss_243A8[6];
u32 fn_3_48E0__lbl_3_bss_243C0[0x2070];
#else
FZGX_OWNER(lbl_3_bss_2437C);
#define fn_3_48E0__lbl_3_bss_2437C (*(u8 (*)[44])(lbl_3_bss_2437C__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_243A8);
#define fn_3_48E0__lbl_3_bss_243A8 (*(u32 (*)[6])(lbl_3_bss_243A8__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_243C0);
#define fn_3_48E0__lbl_3_bss_243C0 (*(u32 (*)[8304])(lbl_3_bss_243C0__fzgx_owner + 0x0))
#endif
#pragma section code_type ".fzgxpool"
void fn_3_48E0_fzgx_bss_layout(void);
#pragma section code_type ".text"
inline int fn_3_48E0_busy(void);
void fn_3_48E0(void);
extern void fn_1_48140(int);
void fn_3_4A84(void);
extern void fn_1_426C(u32);
extern uptr fn_1_435C(uptr);
extern void fn_3_4A84(void);
void fn_3_4BEC(void);
#include "rel/customize/globals.h"
#ifdef __MWERKS__
typedef struct {
    u8 pad_0[0x390];
    u32 unk_390;
    u8 pad_394[0x3a0 - 0x394];
    void *unk_3A0;
    void *unk_3A4;
    u8 pad_3a8[0x3ba - 0x3a8];
    s16 lod;
    u8 pad_3bc[0x440 - 0x3bc];
} fn_3_4C58_Entry;
#else
typedef CustomizeEntry fn_3_4C58_Entry;
#endif
typedef struct {
    uptr unk_0;
    u8 unk_4;
    u8 pad_5[7];
    u32 unk_c;
    u8 pad_10[0x10420 - 0x10];
    void *unk_420;
    void *unk_424;
    void *unk_428;
    void *unk_42c;
    u8 pad_430[0x10440 - 0x10430];
} Dst;
typedef struct { u32 w[41]; } Copy164;
extern void fn_3_5D84(s32);
extern void fn_80008BEC(void *, int, u32);
extern void fn_1_47F74(s32);
extern void *fn_1_7F254(void *, s16);
extern int fn_1_FD844(void *, void *);
extern int fn_1_FD324(void *);
extern void fn_1_FD27C(void *, void *);
extern void fn_1_FDC00(void *, void *, f32);
extern s32 lbl_3_bss_2C70C[45];
void fn_3_4C58(void);
struct fn_3_4F08_F0 {
    u32 flags;
    u32 pad_4;
    s16 unk_8;
    s16 unk_A;
    s16 unk_C;
};
#ifdef __MWERKS__
extern s16 lbl_1_bss_966;
#endif
extern u8 lbl_3_data_1698[380];
extern void fn_3_6F90(void);
extern void fn_3_5A50(void);
extern void fn_3_4C58(void);
extern void fn_3_29C94(void);
extern void fn_1_14E9E4(s16, void *);
extern s16 fn_1_14F014(void);
extern void fn_1_4A00(s32, u8, void *);
extern s32 fn_8006FDEC(void);
extern void fn_1_A176C(void *, s32);
extern void fn_1_FE004(void);
typedef struct fn_3_4F08_bss_18_t {
    u16 unk_18;
    u8 pad_2[0x6];
} fn_3_4F08_bss_18_t;
typedef struct fn_3_4F08_bss_F0_t {
    u8 fzgx_byte_F0;
    u8 pad_1[0x2f];
} fn_3_4F08_bss_F0_t;
#ifdef __MWERKS__
Obj_3_bss_0 fn_3_4F08__lbl_3_bss_0;
s32 fn_3_4F08__lbl_3_bss_8;
s32 fn_3_4F08__lbl_3_bss_C[3];
#else
FZGX_OWNER(lbl_3_bss_0);
#define fn_3_4F08__lbl_3_bss_0 (*(Obj_3_bss_0 *)(lbl_3_bss_0__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_8);
#define fn_3_4F08__lbl_3_bss_8 (*(s32 *)(lbl_3_bss_8__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_C);
#define fn_3_4F08__lbl_3_bss_C (*(s32 (*)[3])(lbl_3_bss_C__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
fn_3_4F08_bss_18_t fn_3_4F08__fzgx_obj_lbl_3_bss_18;
u32 fn_3_4F08__fzgx_obj_lbl_3_bss_20[52];
fn_3_4F08_bss_F0_t fn_3_4F08__fzgx_obj_lbl_3_bss_F0;
#else
FZGX_OWNER(lbl_3_bss_18);
#define fn_3_4F08__fzgx_obj_lbl_3_bss_18 (*(fn_3_4F08_bss_18_t *)(lbl_3_bss_18__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_20);
#define fn_3_4F08__fzgx_obj_lbl_3_bss_20 (*(u32 (*)[52])(lbl_3_bss_20__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_F0);
#define fn_3_4F08__fzgx_obj_lbl_3_bss_F0 (*(fn_3_4F08_bss_F0_t *)(lbl_3_bss_F0__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
s32 fn_3_4F08__lbl_3_bss_120[8];
#else
FZGX_OWNER(lbl_3_bss_120);
#define fn_3_4F08__lbl_3_bss_120 (*(s32 (*)[8])(lbl_3_bss_120__fzgx_owner + 0x0))
#endif
u8 fn_3_4F08_gap_lbl_3_bss_140[0x20710];
#ifdef __MWERKS__
uptr fn_3_4F08__fzgx_obj_lbl_3_bss_20850;
#else
FZGX_OWNER(lbl_3_bss_20850);
#define fn_3_4F08__fzgx_obj_lbl_3_bss_20850 (*(uptr *)(lbl_3_bss_20850__fzgx_owner + 0x0))
#endif
u8 fn_3_4F08_gap_lbl_3_bss_20854[0x3b54];
#ifdef __MWERKS__
u32 fn_3_4F08__fzgx_obj_lbl_3_bss_243A8;
#else
FZGX_OWNER(lbl_3_bss_243A8);
#define fn_3_4F08__fzgx_obj_lbl_3_bss_243A8 (*(u32 *)(lbl_3_bss_243A8__fzgx_owner + 0x0))
#endif
u8 fn_3_4F08_gap_lbl_3_bss_243AC[0x49514];
#ifdef __MWERKS__
u8 fn_3_4F08__fzgx_obj_lbl_3_bss_6D8C0[0x4b0];
u32 fn_3_4F08__fzgx_obj_lbl_3_bss_6DD70;
#else
FZGX_OWNER(lbl_3_bss_6D8C0);
#define fn_3_4F08__fzgx_obj_lbl_3_bss_6D8C0 (*(u8 (*)[1200])(lbl_3_bss_6D8C0__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_6DD70);
#define fn_3_4F08__fzgx_obj_lbl_3_bss_6DD70 (*(u32 *)(lbl_3_bss_6DD70__fzgx_owner + 0x0))
#endif
#pragma section code_type ".fzgxpool"
void fn_3_4F08_fzgx_bss_layout(void);
#pragma section code_type ".text"
void fn_3_4F08(void);
extern const s16 lbl_3_rodata_19C[4];
extern u8 lbl_3_bss_6DD74;
extern void fn_1_A2D84(u32);
extern void fn_3_BD00(s32, s32, s32, u32);
#pragma pool_data on
#ifdef __MWERKS__
Obj_3_bss_0 fn_3_5070__lbl_3_bss_0;
#else
FZGX_OWNER(lbl_3_bss_0);
#define fn_3_5070__lbl_3_bss_0 (*(Obj_3_bss_0 *)(lbl_3_bss_0__fzgx_owner + 0x0))
#endif
u8 fn_3_5070_gap_lbl_3_bss_8[0x10];
#ifdef __MWERKS__
s16 fn_3_5070__lbl_3_bss_18;
#else
FZGX_OWNER(lbl_3_bss_18);
#define fn_3_5070__lbl_3_bss_18 (*(s16 *)(lbl_3_bss_18__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
u8 fn_3_5070__fn_3_5070_gap_lbl_3_bss_18__fzgx_offset_2[1];
u8 fn_3_5070__lbl_3_bss_18__fzgx_offset_5;
#else
FZGX_OWNER(lbl_3_bss_18);
#define fn_3_5070__fn_3_5070_gap_lbl_3_bss_18__fzgx_offset_2 (*(u8 (*)[1])(lbl_3_bss_18__fzgx_owner + 0x2))
#define fn_3_5070__lbl_3_bss_18__fzgx_offset_5 (*(u8 *)(lbl_3_bss_18__fzgx_owner + 0x5))
#endif
#ifdef __MWERKS__
u8 fn_3_5070__fn_3_5070_gap_lbl_3_bss_18__fzgx_offset_6[0xD0];
#else
FZGX_OWNER(lbl_3_bss_18);
#define fn_3_5070__fn_3_5070_gap_lbl_3_bss_18__fzgx_offset_6 (*(u8 (*)[208])(lbl_3_bss_18__fzgx_owner + 0x6))
#endif
#ifdef __MWERKS__
Obj_3_bss_F0 fn_3_5070__lbl_3_bss_F0;
#else
FZGX_OWNER(lbl_3_bss_F0);
#define fn_3_5070__lbl_3_bss_F0 (*(Obj_3_bss_F0 *)(lbl_3_bss_F0__fzgx_owner + 0x0))
#endif
#pragma section code_type ".fzgxpool"
#pragma force_active on
void fn_3_5070_bss_primer(void);
#pragma force_active reset
#pragma section code_type ".text"
inline s32 fn_3_5070_stepMenuValue(s32 value, s32 delta, s16 lo, s16 hi);
s16 fn_3_5070(void);
#pragma pool_data reset
typedef struct {
    u8 r, g, b, a;
} fn_3_5500_Color; /* retail reads and writes +0x0 as a word (lwz/stw), where globals.h types it as bytes */
typedef struct {
    u32 unk_0;
    s16 unk_4;
    s16 unk_6;
    s16 unk_8;
    u8 pad_A[0x1A];
    u32 unk_24;
    u8 pad_28[0x8];
} fn_3_5500_View_3_bss_F0;
extern s32 lbl_801A66B4;
extern u8 lbl_3_bss_6DD74;
extern u32 lbl_3_bss_6DD70;
extern int fn_1_4C10(void);
extern uptr fn_1_435C(uptr);
extern void fn_1_426C(u32);
extern void fn_3_5A50(void);
extern void fn_1_53BD8(void *, f32, f32, f32, f32, f32);
extern u32 fn_1_4AEC0(u32);
extern void fn_1_4AEB4(f32);
extern void fn_1_49410(void);
extern void fn_1_4955C(f32, f32);
extern void fn_1_4954C(f32);
extern void fn_1_495C8(u8);
extern void fn_1_496FC(f32, f32);
extern void fn_1_4966C(f32, f32);
extern void fn_1_495B0(u32);
extern void fn_1_49590(f32);
extern void fn_1_4A0D8(const char *);
extern void fn_3_BFC(char *, void *, const char *, const char *);
extern void fn_3_E64(u8 *);
extern void fn_1_A2D84(u32);
extern s16 fn_3_5070(void); /* s16 here: retail keeps the result unextended and extsh-es it at each use */
extern void fn_80008BA8(void *, void *, u32);
extern void fn_1_FDFF4(void);
extern void fn_1_4A00(s32, u8, void *);
extern void fn_1_1280(u32);
extern s32 fn_3_B68(const s16 *);
#ifdef __MWERKS__
u16 fn_3_5500__fzgx_obj_lbl_3_data_0[0x54] = {1};
#else
FZGX_OWNER(lbl_3_data_0);
#define fn_3_5500__fzgx_obj_lbl_3_data_0 (*(u16 (*)[84])(lbl_3_data_0__fzgx_owner + 0x0))
#endif
u8 fn_3_5500_gap_A8[0xC] = {1};
#ifdef __MWERKS__
s32 fn_3_5500__fzgx_obj_lbl_3_data_B4 = 1;
s32 fn_3_5500__fzgx_obj_lbl_3_data_B8 = 1;
#else
FZGX_OWNER(lbl_3_data_B4);
#define fn_3_5500__fzgx_obj_lbl_3_data_B4 (*(s32 *)(lbl_3_data_B4__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_data_B8);
#define fn_3_5500__fzgx_obj_lbl_3_data_B8 (*(s32 *)(lbl_3_data_B8__fzgx_owner + 0x0))
#endif
u8 fn_3_5500_gap_BC[0xE80 - 0xBC] = {1};
#ifdef __MWERKS__
char *fn_3_5500__fzgx_obj_lbl_3_data_E80[2][6] = {{0}};
#else
#define fn_3_5500__fzgx_obj_lbl_3_data_E80 (*(char *(*)[2][6])lbl_3_data_E80)
#endif
u8 fn_3_5500_gap_EB0[0x1C] = {1};
u8 fn_3_5500__fzgx_obj_lbl_3_data_ECC[0x34] = {1};
#ifdef __MWERKS__
char *fn_3_5500__lbl_3_data_ECC__fzgx_offset_34[6] = {0};
#else
#define fn_3_5500__lbl_3_data_ECC__fzgx_offset_34 lbl_3_data_F00
#endif
u8 fn_3_5500_gap_F18[0x15CC - 0xF18] = {1}; /* the retail TU's .bss objects this function uses, likewise */
#ifdef __MWERKS__
Obj_3_bss_0 fn_3_5500__fzgx_obj_lbl_3_bss_0;
#else
FZGX_OWNER(lbl_3_bss_0);
#define fn_3_5500__fzgx_obj_lbl_3_bss_0 (*(Obj_3_bss_0 *)(lbl_3_bss_0__fzgx_owner + 0x0))
#endif
u8 fn_3_5500_gap_8[0x10];
#ifdef __MWERKS__
s16 fn_3_5500__fzgx_obj_lbl_3_bss_18;
#else
FZGX_OWNER(lbl_3_bss_18);
#define fn_3_5500__fzgx_obj_lbl_3_bss_18 (*(s16 *)(lbl_3_bss_18__fzgx_owner + 0x0))
#endif
s16 fn_3_5500_gap_1A;
u8 fn_3_5500_gap_1C;
#ifdef __MWERKS__
u8 fn_3_5500__lbl_3_bss_18__fzgx_offset_5;
#else
FZGX_OWNER(lbl_3_bss_18);
#define fn_3_5500__lbl_3_bss_18__fzgx_offset_5 (*(u8 *)(lbl_3_bss_18__fzgx_owner + 0x5))
#endif
u8 fn_3_5500_gap_1E;
u8 fn_3_5500_gap_1F;
u8 fn_3_5500_gap_20[0xD0];
#ifdef __MWERKS__
fn_3_5500_View_3_bss_F0 fn_3_5500__fzgx_obj_lbl_3_bss_F0;
s32 fn_3_5500__fzgx_obj_lbl_3_bss_120;
#else
FZGX_OWNER(lbl_3_bss_F0);
#define fn_3_5500__fzgx_obj_lbl_3_bss_F0 (*(fn_3_5500_View_3_bss_F0 *)(lbl_3_bss_F0__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_120);
#define fn_3_5500__fzgx_obj_lbl_3_bss_120 (*(s32 *)(lbl_3_bss_120__fzgx_owner + 0x0))
#endif
u8 fn_3_5500_gap_124[0x20850 - 0x124];
#ifdef __MWERKS__
uptr fn_3_5500__fzgx_obj_lbl_3_bss_20850;
#else
FZGX_OWNER(lbl_3_bss_20850);
#define fn_3_5500__fzgx_obj_lbl_3_bss_20850 (*(uptr *)(lbl_3_bss_20850__fzgx_owner + 0x0))
#endif
u8 fn_3_5500_gap_20854[0x24370 - 0x20854];
#ifdef __MWERKS__
u32 fn_3_5500__fzgx_obj_lbl_3_bss_24370;
#else
FZGX_OWNER(lbl_3_bss_24370);
#define fn_3_5500__fzgx_obj_lbl_3_bss_24370 (*(u32 *)(lbl_3_bss_24370__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
extern int (*lbl_3_bss_24370__fzgx_offset_4)(Fn3AF8Arg *);
s16 *fn_3_5500__lbl_3_bss_24370__fzgx_offset_8;
#else
#define fn_3_5500__lbl_3_bss_24370__fzgx_offset_8 (*(s16 **)&lbl_3_bss_24370.arg)
#endif
#ifdef __MWERKS__
u8 fn_3_5500__fzgx_obj_lbl_3_bss_2437C[0x2C];
u32 fn_3_5500__fzgx_obj_lbl_3_bss_243A8;
#else
FZGX_OWNER(lbl_3_bss_2437C);
#define fn_3_5500__fzgx_obj_lbl_3_bss_2437C (*(u8 (*)[44])(lbl_3_bss_2437C__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_243A8);
#define fn_3_5500__fzgx_obj_lbl_3_bss_243A8 (*(u32 *)(lbl_3_bss_243A8__fzgx_owner + 0x0))
#endif
u8 fn_3_5500_gap_243AC[0x14];
#ifdef __MWERKS__
u8 fn_3_5500__fzgx_obj_lbl_3_bss_243C0[0x81C0];
#else
FZGX_OWNER(lbl_3_bss_243C0);
#define fn_3_5500__fzgx_obj_lbl_3_bss_243C0 (*(u8 (*)[33216])(lbl_3_bss_243C0__fzgx_owner + 0x0))
#endif
inline void fn_3_5500_inl_131C_body(s32 y, char *text); /* 1 when +0x24 bit 31 is set, +0x24 bit 0 and +0x0 bit 1 are clear, or fn_1_4C10 returns nonzero */
inline s32 fn_3_5500_should_skip(void); /* the shared exit of results 1 to 5: next mode, then fn_1_FDFF4 and fn_1_4A00 */
inline void fn_3_5500_result_exit(s32 next);
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") void fn_3_5500_fzgx_data_layout(void); /* the retail .rodata pool up to this function's literal at 0xDC, primed in first-use order */

__declspec(section ".fzgxpool") void fn_3_5500_pool_keep1(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_5500_pool_prime2(void);

__declspec(section ".fzgxpool") void fn_3_5500_pool_keep3(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_5500_pool_prime4(void); /* fn_3_12D4's body, which retail inlines here; defined at this point of the pool so its colour lands at 0x48 */
inline void fn_3_5500_inl_12D4_body(void);
__declspec(section ".fzgxpool") void fn_3_5500_pool_prime6(void); /* fzgx-allow: S2 pool primer */

__declspec(section ".fzgxpool") void fn_3_5500_pool_keep7(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_5500_pool_prime8(void);

__declspec(section ".fzgxpool") void fn_3_5500_pool_keep9(void); /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") void fn_3_5500_fzgx_bss_layout(void);
#pragma section code_type ".text"
void fn_3_5500(void);
extern void fn_3_5E88(s16);
extern void fn_1_48140(int);
extern void fn_1_7F3AC(void *);
struct fn_3_5A50_InitData { u32 words[41]; };
#ifdef __MWERKS__
typedef struct { u8 pad_390[0x390]; u32 unk_390; u8 pad_394[0x10]; u32 unk_3A4; u8 pad_3a8[0x98]; } fn_3_5A50_Entry;
#else
typedef CustomizeEntry fn_3_5A50_Entry;
#endif
struct Meta { u32 value; u8 pad[0x81bc]; };
extern s32 lbl_3_bss_2C70C[45];
void fn_3_5A50(void);
extern u32 lbl_3_bss_6DD70;
extern void fn_80008BEC(void *, int, u32);
extern void fn_3_11FB4(u8, u8, uptr);
void fn_3_5B9C(void);
extern void fn_1_4A00(s32, u8, void *);
void fn_3_5C4C(void);
extern u8 lbl_3_data_1814[208];
struct fn_3_3AE8_MenuEntry;
extern void fn_3_3AE8(s16, struct fn_3_3AE8_MenuEntry *, s16);
void fn_3_5C8C(void);
extern f32 lbl_3_rodata_44[1]; /* one f32 (lbl_3_rodata_0.c), read as [0] */
extern void fn_8006CE1C(f32);
void fn_3_5CBC(void);
extern u32 lbl_3_rodata_248[6];
extern u32 lbl_3_bss_6DD78[42];
extern void fn_80008BA8(void *, void *, u32);
extern f32 fn_1_A6FE8(void);
extern void fn_1_DCE60(void *, f32);
struct InitBlock {
    u32 first;
    u32 second;
    u32 values[3];
};
void fn_3_5CE4(void *arg0, void *arg1);
typedef struct { u32 unk_0; u8 pad_4[0x1]; u8 unk_5; u8 pad_6[0x81ba]; } fn_3_5D84_Obj_140;
extern u32 lbl_3_bss_20848;
extern s16 fn_1_80CC4(u8, s32, s32, void *);
extern void fn_1_12AB38(void *);
extern void *fn_1_D3884(void *);
extern void fn_1_14DB48(u32 *, void *, u32);
#include "fzgx_run.h"
extern u8 lbl_3_data_1814[208];
#define F5D84_AT(off, name) FZGX_RUN_ADDR(data + (off), name)
void fn_3_5D84(s32 slot);
#undef F5D84_AT
extern void fn_1_80F1C(s32, void *);
extern void fn_1_14DBCC(void *);
extern void fn_80071718(void *);
void fn_3_5E88(s16 arg0);
struct fn_3_5F28_Entry {
    u16 unk_0;
    u8 pad_2[2];
    u32 unk_4;
    u8 unk_8;
    u8 pad_9[0x17];
};
struct Data {
    u8 pad_0[0x11D0];
    s16 unk_11D0;
    u8 pad_11D2[2];
    u32 unk_11D4;
};
#ifdef __MWERKS__
struct Slot {
    u8 pad_0[0x324];
    u32 unk_324;
    u8 pad_328[0x118];
};
typedef struct Slot fn_3_5F28_Slot;
#else
typedef CustomizeEntry fn_3_5F28_Slot;
#endif
struct Base {
    fn_3_5F28_Slot *unk_0;
};
extern void fn_1_80058(s8, u8 *);
extern u32 fn_1_12A32C(void *);
extern void fn_1_12A2B8(u32);
extern void fn_1_80C18(void *, u8 *, s8);
#include "fzgx_run.h"
#define F5F28_SHIFT FZGX_RUN(p_data->unk_11D0, lbl_3_data_1134.at_9C)
#define F5F28_HANDLE FZGX_RUN(p_data->unk_11D4, *(u32 *)&lbl_3_data_11D4)
#define F5F28_ARCHIVE FZGX_RUN_ADDR((u8 *)p_data + 0x1164, lbl_3_data_1134.vehicle_archive)
void fn_3_5F28(void);
#undef F5F28_SHIFT
#undef F5F28_HANDLE
#undef F5F28_ARCHIVE
struct fn_3_60C8_fn_3_60C8_lbl_3_data_11D4 {
    u32 unk_0;
};
struct fn_3_60C8_fn_3_60C8_lbl_3_bss_20854 {
    uptr unk_0;
};
struct fn_3_60C8_fn_3_60C8_lbl_1_bss_6D82C {
    uptr unk_0;
};
extern void fn_1_12A734(s32);
extern void fn_1_12A2B8(u32);
extern void fn_1_12A2D0(s32);
extern void fn_1_7F934(void *);
extern void fn_80071718(void *);
void fn_3_60C8(void);
struct fn_3_61B8_lbl_3_data_0 {
    u8 pad_0[0xB8];
    u32 unk_B8;
};
struct fn_3_61B8_lbl_3_bss_20850 {
    uptr unk_0;
};
struct fn_3_61B8_fn_3_61B8_lbl_3_bss_243A8 {
    u32 unk_0;
};
struct fn_3_61B8_fn_3_61B8_lbl_3_bss_120 {
    u32 unk_0;
};
struct fn_3_61B8_fn_3_61B8_lbl_1_bss_6EAD0 {
    uptr unk_0;
};
extern void fn_1_15BB34(void *);
extern s32 fn_1_3F8C(char *, void *, void *, u32);
extern void fn_1_47F74(s32);
extern void fn_1_4A00(s32, u8, void *);
extern void fn_1_A176C(void *, s32);
extern s32 fn_8006FDEC(void);
extern void fn_3_2AAF4(void);
#include "fzgx_run.h"
extern u8 lbl_3_data_1698[380];
#define F61B8_B8 FZGX_RUN(p_lbl_3_data_0->unk_B8, *(u32 *)&lbl_3_data_B8)
#define F61B8_AT(off, name) FZGX_RUN_ADDR((u8 *)p_lbl_3_data_0 + (off), name)
void fn_3_61B8(void);
#undef F61B8_B8
#undef F61B8_AT
typedef struct {
    u32 unk_0;
    s16 unk_4;
    s16 unk_6;
    u8 pad_8[0x1C];
    u32 unk_24;
    u8 pad_28[0x8];
} fn_3_6270_View_3_bss_F0;
#ifdef __MWERKS__
u8 fn_3_6270__fzgx_obj_lbl_3_bss_0[8];
s32 fn_3_6270__fzgx_obj_lbl_3_bss_8;
#else
FZGX_OWNER(lbl_3_bss_0);
#define fn_3_6270__fzgx_obj_lbl_3_bss_0 (*(u8 (*)[8])(lbl_3_bss_0__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_8);
#define fn_3_6270__fzgx_obj_lbl_3_bss_8 (*(s32 *)(lbl_3_bss_8__fzgx_owner + 0x0))
#endif
u8 fn_3_6270_gap_C[0xE4];
#ifdef __MWERKS__
fn_3_6270_View_3_bss_F0 fn_3_6270__fzgx_obj_lbl_3_bss_F0;
s32 fn_3_6270__fzgx_obj_lbl_3_bss_120;
#else
FZGX_OWNER(lbl_3_bss_F0);
#define fn_3_6270__fzgx_obj_lbl_3_bss_F0 (*(fn_3_6270_View_3_bss_F0 *)(lbl_3_bss_F0__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_120);
#define fn_3_6270__fzgx_obj_lbl_3_bss_120 (*(s32 *)(lbl_3_bss_120__fzgx_owner + 0x0))
#endif
u8 fn_3_6270_gap_124[0x20844 - 0x124];
#ifdef __MWERKS__
s16 fn_3_6270__fzgx_obj_lbl_3_bss_20844;
#else
FZGX_OWNER(lbl_3_bss_20844);
#define fn_3_6270__fzgx_obj_lbl_3_bss_20844 (*(s16 *)(lbl_3_bss_20844__fzgx_owner + 0x0))
#endif
s16 fn_3_6270_gap_20846;
u8 fn_3_6270_gap_20848[8];
#ifdef __MWERKS__
uptr fn_3_6270__fzgx_obj_lbl_3_bss_20850;
#else
FZGX_OWNER(lbl_3_bss_20850);
#define fn_3_6270__fzgx_obj_lbl_3_bss_20850 (*(uptr *)(lbl_3_bss_20850__fzgx_owner + 0x0))
#endif
u8 fn_3_6270_gap_20854[0x243A8 - 0x20854];
#ifdef __MWERKS__
u32 fn_3_6270__fzgx_obj_lbl_3_bss_243A8;
#else
FZGX_OWNER(lbl_3_bss_243A8);
#define fn_3_6270__fzgx_obj_lbl_3_bss_243A8 (*(u32 *)(lbl_3_bss_243A8__fzgx_owner + 0x0))
#endif
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") void fn_3_6270_fzgx_bss_layout(void);
#pragma section code_type ".text"
extern u32 lbl_1_bss_6EAB4;
extern u32 lbl_3_data_B4;
extern u32 lbl_801A66A8;
extern void fn_3_679C(void);
extern int fn_1_4C10(void);
extern void fn_1_1280(u32);
extern void fn_1_4A00(s32, u8, void *);
extern void fn_1_A2D84(u32);
inline int fn_3_6270_input_blocked(fn_3_6270_View_3_bss_F0 *obj); /* the pad part as a helper: its locals take their own registers, as in retail */
inline void fn_3_6270_pad_input(void);
void fn_3_6270(void);
extern uptr fn_1_435C(uptr);
extern void fn_1_426C(u32);
extern void fn_1_48140(int);
void fn_3_6540(void);
u8 lbl_3_data_1698[380] = {
    0x43U, 0x44U, 0x5FU, 0x53U, 0x61U, 0x76U, 0x65U, 0x4EU, 0x6FU, 0x53U, 0x65U, 0x6CU, 0x00U, 0x00U, 0x00U, 0x00U, 0x43U, 0x44U, 0x5FU, 0x53U, 0x68U, 0x6FU, 0x70U, 0x54U, 0x6FU, 0x70U, 0x44U, 0x69U, 0x73U, 0x70U, 0x00U, 0x00U, 0x02U, 0x03U, FZGX_U8_PAIR(0x00U, 0x5FU), 0x83U, 0x4BU, 0x83U, 0x8CU, 0x81U, 0x5BU, 0x83U, 0x57U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x02U, 0x04U, FZGX_U8_PAIR(0x00U, 0x64U), 0x83U, 0x47U, 0x83U, 0x93U, 0x83U, 0x75U, 0x83U, 0x8CU, 0x83U, 0x80U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x02U, 0x05U, FZGX_U8_PAIR(0x00U, 0x6EU), 0x83U, 0x56U, 0x83U, 0x87U, 0x83U, 0x62U, 0x83U, 0x76U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0xFFU, 0xFFU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x02U, 0x03U, FZGX_U8_PAIR(0x00U, 0x61U), 0x83U, 0x47U, 0x83U, 0x66U, 0x83U, 0x42U, 0x83U, 0x62U, 0x83U, 0x67U, 0x83U, 0x4AU, 0x81U, 0x5BU, 0x82U, 0x50U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x02U, 0x04U, FZGX_U8_PAIR(0x00U, 0x61U), 0x83U, 0x47U, 0x83U, 0x66U, 0x83U, 0x42U, 0x83U, 0x62U, 0x83U, 0x67U, 0x83U, 0x4AU, 0x81U, 0x5BU, 0x82U, 0x51U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x02U, 0x05U, FZGX_U8_PAIR(0x00U, 0x61U), 0x83U, 0x47U, 0x83U, 0x66U, 0x83U, 0x42U, 0x83U, 0x62U, 0x83U, 0x67U, 0x83U, 0x4AU, 0x81U, 0x5BU, 0x82U, 0x52U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x02U, 0x06U, FZGX_U8_PAIR(0x00U, 0x61U), 0x83U, 0x47U, 0x83U, 0x66U, 0x83U, 0x42U, 0x83U, 0x62U, 0x83U, 0x67U, 0x83U, 0x4AU, 0x81U, 0x5BU, 0x82U, 0x53U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0xFFU, 0xFFU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x81U, 0x84U, 0x00U, 0x00U, 0x43U, 0x75U, 0x73U, 0x74U, 0x6FU, 0x6DU, 0x69U, 0x7AU, 0x65U, 0x54U, 0x6FU, 0x70U, 0x44U, 0x69U, 0x73U, 0x70U, 0x00U, 0x00U, 0x00U, 0x00U
};
u8 lbl_3_data_1814[208] = {
    0x02U, 0x03U, FZGX_U8_PAIR(0x00U, 0x6CU), 0x83U, 0x4AU, 0x83U, 0x89U, 0x81U, 0x5BU, 0x83U, 0x60U, 0x83U, 0x46U, 0x83U, 0x93U, 0x83U, 0x57U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x02U, 0x04U, FZGX_U8_PAIR(0x00U, 0x6BU), 0x83U, 0x7DU, 0x83U, 0x56U, 0x83U, 0x93U, 0x83U, 0x4AU, 0x83U, 0x58U, 0x83U, 0x5EU, 0x83U, 0x7DU, 0x83U, 0x43U, 0x83U, 0x59U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x02U, 0x05U, FZGX_U8_PAIR(0x00U, 0x68U), 0x83U, 0x47U, 0x83U, 0x93U, 0x83U, 0x75U, 0x83U, 0x8CU, 0x83U, 0x80U, 0x82U, 0xCCU, 0x82U, 0xCDU, 0x82U, 0xE8U, 0x82U, 0xC2U, 0x82U, 0xAFU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0xFFU, 0xFFU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x76U, 0x65U, 0x68U, 0x69U, 0x63U, 0x6CU, 0x65U, 0x2FU, 0x00U, 0x00U, 0x00U, 0x00U, 0x63U, 0x61U, 0x72U, 0x63U, 0x6DU, 0x6EU, 0x74U, 0x65U, 0x78U, 0x2EU, 0x74U, 0x70U, 0x6CU, 0x00U, 0x00U, 0x00U, 0x2EU, 0x2EU, 0x00U, 0x00U, 0x63U, 0x68U, 0x61U, 0x72U, 0x61U, 0x00U, 0x00U, 0x00U, 0x25U, 0x73U, 0x5FU, 0x66U, 0x61U, 0x63U, 0x65U, 0x2EU, 0x74U, 0x70U, 0x6CU, 0x00U, 0x25U, 0x73U, 0x5FU, 0x66U, 0x61U, 0x63U, 0x65U, 0x2EU, 0x67U, 0x6DU, 0x61U, 0x00U
};
extern void fn_1_F7D6C(void);
extern void fn_1_F7E24(void);
extern void fn_1_F7D18(void);
extern void fn_1_F7DC0(void);
extern s32 fn_1_F8A38(u32);
extern void fn_1_F8AD4(u32);
extern void fn_1_F8A58(u32);
extern void fn_1_F83F0(s32);
extern void fn_1_F8C74(s32);
extern void fn_1_F8C00(s32);
void fn_3_65B0(u32 value);
char lbl_3_data_190C[0x24] = "CD_ItemShopDisp\0CD_PartsShopDisp";
struct fn_3_679C_fn_3_679C_lbl_3_bss_7E080 {
    u32 unk_0;
};
extern u32 fn_1_15BBC4(void);
extern void fn_1_A2D84(u32);
extern void fn_3_65B0(u32);
void fn_3_679C(void);
typedef struct {
    u16 unk_0;
    u8 pad_2[0x2];
    u32 unk_4;
    u8 unk_8;
    u8 pad_9[0x17];
} Entry_3_bss_7DB60;
#ifdef __MWERKS__
typedef struct {
    u8 pad_0[0x324];
    u32 unk_324;
    u8 pad_328[0x118];
} Slot_3_bss_20854;
#else
typedef CustomizeEntry Slot_3_bss_20854;
#endif
typedef struct {
    s16 unk_0;
    s16 unk_2;
    s16 unk_4;
    s16 unk_6;
    s16 unk_8;
} fn_3_680C_Entry_3_bss_7E084;
typedef struct {
    u8 pad_0[0xC2];
    s16 unk_C2;
    s16 unk_C4;
    u8 pad_C6[0xA];
} fn_3_680C_Obj_3_bss_20; /* the retail TU's .data objects this function uses, at their retail offsets */
#ifdef __MWERKS__
u8 fn_3_679C__fzgx_obj_lbl_3_data_0[0xA8] = {1};
#else
FZGX_OWNER(lbl_3_data_0);
#define fn_3_679C__fzgx_obj_lbl_3_data_0 (*(u8 (*)[168])(lbl_3_data_0__fzgx_owner + 0x0))
#endif
u8 fn_3_679C__fzgx_pool_gap_A8[0x10] = {1};
#ifdef __MWERKS__
s32 fn_3_679C__fzgx_obj_lbl_3_data_B8 = 1;
#else
FZGX_OWNER(lbl_3_data_B8);
#define fn_3_679C__fzgx_obj_lbl_3_data_B8 (*(s32 *)(lbl_3_data_B8__fzgx_owner + 0x0))
#endif
u8 fn_3_679C__fzgx_pool_gap_BC[0x1134 - 0xBC] = {1};
#ifdef __MWERKS__
u8 fn_3_679C__fzgx_obj_lbl_3_data_1134[0x30] = {1};
#else
FZGX_OWNER(lbl_3_data_1134);
#define fn_3_679C__fzgx_obj_lbl_3_data_1134 (*(u8 (*)[48])(lbl_3_data_1134__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
u8 fn_3_679C__lbl_3_data_1134__fzgx_offset_30[0x6C] = {1};
s16 fn_3_679C__lbl_3_data_1134__fzgx_offset_9C = 1;
#else
#define fn_3_679C__lbl_3_data_1134__fzgx_offset_30 (lbl_3_data_1134.vehicle_archive)
#define fn_3_679C__lbl_3_data_1134__fzgx_offset_9C (lbl_3_data_1134.at_9C)
#endif
u8 fn_3_679C__fzgx_pool_gap_11D2 = 1;
u8 fn_3_679C__fzgx_pool_gap_11D3 = 1;
#ifdef __MWERKS__
u32 fn_3_679C__fzgx_obj_lbl_3_data_11D4 = 1;
#else
FZGX_OWNER(lbl_3_data_11D4);
#define fn_3_679C__fzgx_obj_lbl_3_data_11D4 (*(u32 *)(lbl_3_data_11D4__fzgx_owner + 0x0))
#endif
u8 fn_3_679C__fzgx_pool_gap_11D8[0x190C - 0x11D8] = {1};
#ifdef __MWERKS__
char fn_3_679C__fzgx_obj_lbl_3_data_190C[0x24] = {1};
#else
FZGX_OWNER(lbl_3_data_190C);
#define fn_3_679C__fzgx_obj_lbl_3_data_190C (*(char (*)[36])(lbl_3_data_190C__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
u8 fn_3_679C__fzgx_obj_lbl_3_bss_0[8];
#else
FZGX_OWNER(lbl_3_bss_0);
#define fn_3_679C__fzgx_obj_lbl_3_bss_0 (*(u8 (*)[8])(lbl_3_bss_0__fzgx_owner + 0x0))
#endif
u32 fn_3_679C__fzgx_pool_gap_8;
#ifdef __MWERKS__
u32 fn_3_679C__fzgx_obj_lbl_3_bss_C;
#else
FZGX_OWNER(lbl_3_bss_C);
#define fn_3_679C__fzgx_obj_lbl_3_bss_C (*(u32 *)(lbl_3_bss_C__fzgx_owner + 0x0))
#endif
u8 fn_3_679C__fzgx_pool_gap_10[0x10];
#ifdef __MWERKS__
fn_3_680C_Obj_3_bss_20 fn_3_679C__fzgx_obj_lbl_3_bss_20;
#else
FZGX_OWNER(lbl_3_bss_20);
#define fn_3_679C__fzgx_obj_lbl_3_bss_20 (*(fn_3_680C_Obj_3_bss_20 *)(lbl_3_bss_20__fzgx_owner + 0x0))
#endif
u8 fn_3_679C__fzgx_pool_gap_F0[0x30];
#ifdef __MWERKS__
s32 fn_3_679C__fzgx_obj_lbl_3_bss_120;
#else
FZGX_OWNER(lbl_3_bss_120);
#define fn_3_679C__fzgx_obj_lbl_3_bss_120 (*(s32 *)(lbl_3_bss_120__fzgx_owner + 0x0))
#endif
u8 fn_3_679C__fzgx_pool_gap_124[0x20850 - 0x124];
#ifdef __MWERKS__
uptr fn_3_679C__fzgx_obj_lbl_3_bss_20850;
#else
FZGX_OWNER(lbl_3_bss_20850);
#define fn_3_679C__fzgx_obj_lbl_3_bss_20850 (*(uptr *)(lbl_3_bss_20850__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
Slot_3_bss_20854 *fn_3_679C__fzgx_obj_lbl_3_bss_20854;
#else
#define fn_3_679C__fzgx_obj_lbl_3_bss_20854 (*(Slot_3_bss_20854 **)&lbl_3_bss_20854)
#endif
u8 fn_3_679C__fzgx_pool_gap_20858[0x243A8 - 0x20858];
#ifdef __MWERKS__
u32 fn_3_679C__fzgx_obj_lbl_3_bss_243A8;
#else
FZGX_OWNER(lbl_3_bss_243A8);
#define fn_3_679C__fzgx_obj_lbl_3_bss_243A8 (*(u32 *)(lbl_3_bss_243A8__fzgx_owner + 0x0))
#endif
u8 fn_3_679C__fzgx_pool_gap_243AC[0x7DB60 - 0x243AC];
#ifdef __MWERKS__
Entry_3_bss_7DB60 fn_3_679C__fzgx_obj_lbl_3_bss_7DB60[41];
#else
FZGX_OWNER(lbl_3_bss_7DB60);
#define fn_3_679C__fzgx_obj_lbl_3_bss_7DB60 (*(Entry_3_bss_7DB60 (*)[41])(lbl_3_bss_7DB60__fzgx_owner + 0x0))
#endif
u8 fn_3_679C__fzgx_pool_gap_7E080[4];
#ifdef __MWERKS__
fn_3_680C_Entry_3_bss_7E084 fn_3_679C__fzgx_obj_lbl_3_bss_7E084[44];
s16 fn_3_679C__fzgx_obj_lbl_3_bss_7E23C;
#else
FZGX_OWNER(lbl_3_bss_7E084);
#define fn_3_679C__fzgx_obj_lbl_3_bss_7E084 (*(fn_3_680C_Entry_3_bss_7E084 (*)[44])(lbl_3_bss_7E084__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_7E23C);
#define fn_3_679C__fzgx_obj_lbl_3_bss_7E23C (*(s16 *)(lbl_3_bss_7E23C__fzgx_owner + 0x0))
#endif
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") void fn_3_680C_fzgx_layout(void);
#pragma section code_type ".text"
extern void fn_3_2B268(void);
extern void fn_3_7A08(s16 *, s16 *, int);
extern void fn_1_80058(s8, u8 *);
extern u32 fn_1_12A32C(void *);
extern void fn_1_12A2B8(u32);
extern void fn_1_80C18(void *, u8 *, s8);
extern s32 fn_8006FDEC(void);
extern s32 fn_1_3F8C(char *, void *, void *, u32);
extern void fn_1_4A00(s32, u8, void *);
extern s32 fn_1_F9244(s16);
extern void fn_1_F8D5C(s16, void *);
extern void fn_1_7B2E8(s16);
extern void fn_1_47F74(s32); /* the first part of this setup, as a helper: its locals take their own registers, as in retail */
inline void slots_init(void);
void fn_3_680C(void);
typedef struct {
    s16 unk_0;
    s16 unk_2;
    s16 unk_4;
    s16 unk_6;
    s16 unk_8;
} fn_3_6AC4_Entry_3_bss_7E084;
#ifdef __MWERKS__
Obj_3_bss_0 fn_3_6AC4__fzgx_obj_lbl_3_bss_0;
u32 fn_3_6AC4__fzgx_obj_lbl_3_bss_8;
u32 fn_3_6AC4__fzgx_obj_lbl_3_bss_C;
#else
FZGX_OWNER(lbl_3_bss_0);
#define fn_3_6AC4__fzgx_obj_lbl_3_bss_0 (*(Obj_3_bss_0 *)(lbl_3_bss_0__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_8);
#define fn_3_6AC4__fzgx_obj_lbl_3_bss_8 (*(u32 *)(lbl_3_bss_8__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_C);
#define fn_3_6AC4__fzgx_obj_lbl_3_bss_C (*(u32 *)(lbl_3_bss_C__fzgx_owner + 0x0))
#endif
u8 fn_3_6AC4_gap_10[0x10];
#ifdef __MWERKS__
CustomizePanel fn_3_6AC4__fzgx_obj_lbl_3_bss_20;
Obj_3_bss_F0 fn_3_6AC4__fzgx_obj_lbl_3_bss_F0;
#else
FZGX_OWNER(lbl_3_bss_20);
#define fn_3_6AC4__fzgx_obj_lbl_3_bss_20 (*(CustomizePanel *)(lbl_3_bss_20__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_F0);
#define fn_3_6AC4__fzgx_obj_lbl_3_bss_F0 (*(Obj_3_bss_F0 *)(lbl_3_bss_F0__fzgx_owner + 0x0))
#endif
u8 fn_3_6AC4_gap_120[0x7E084 - 0x120];
#ifdef __MWERKS__
fn_3_6AC4_Entry_3_bss_7E084 fn_3_6AC4__fzgx_obj_lbl_3_bss_7E084[44];
s16 fn_3_6AC4__fzgx_obj_lbl_3_bss_7E23C;
#else
FZGX_OWNER(lbl_3_bss_7E084);
#define fn_3_6AC4__fzgx_obj_lbl_3_bss_7E084 (*(fn_3_6AC4_Entry_3_bss_7E084 (*)[44])(lbl_3_bss_7E084__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_7E23C);
#define fn_3_6AC4__fzgx_obj_lbl_3_bss_7E23C (*(s16 *)(lbl_3_bss_7E23C__fzgx_owner + 0x0))
#endif
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") void fn_3_6AC4_fzgx_bss_layout(void);
#pragma section code_type ".text"
typedef struct {
    u8 pad_0[0x48F8];
    u32 unk_48F8;
} fn_3_6AC4_Obj_1_bss_7F0C0;
extern u32 lbl_801A66A8;
extern void fn_3_7A08(s16 *, s16 *, int);
extern void fn_3_BD00(s32, s32, s32, u32);
extern void fn_1_7B4C0(void);
extern void fn_1_7B2E8(s16);
extern void fn_1_A2D84(u32);
extern s32 fn_1_F9028(s16);
extern void fn_1_F946C(s16);
extern void fn_1_F9888(s16);
s16 fn_3_6AC4(void);
extern int fn_1_4C10(void);
extern s16 fn_3_6AC4(void);
extern void fn_1_4A00(s32, u8, void *);
extern void fn_80008BEC(void *, int, u32);
extern void fn_1_FDFF4(void);
extern void *lbl_3_bss_7EBA4;
extern uptr lbl_3_bss_7EBA8;
extern u8 lbl_3_data_11DC[84];
extern void fn_1_7F3AC(void *);
extern void fn_1_46B4(int, void *, const char *, int);
extern u8 fn_1_B7C00(void);
extern u32 fn_1_B7C5C(void);
void fn_3_6D2C(void);
struct fn_3_6E14_Idx {
    u8 pad_0[0xC2];
    s16 idx;
};
extern u16 lbl_3_bss_7E084[220];
extern void fn_1_7B4C0(void);
extern void fn_1_12A2B8(u32);
extern void fn_1_12A2D0(s32);
extern void fn_1_12A734(s32);
extern void fn_1_7F934(void *);
extern void fn_80071718(void *);
extern u32 fn_1_F9A80(void);
extern uptr fn_1_435C(uptr);
extern void fn_1_426C(u32);
extern void fn_1_48140(int);
typedef struct fn_3_6E14_bss_20_t {
    u8 fzgx_byte_20;
    u8 pad_1[0xcf];
} fn_3_6E14_bss_20_t; /* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
#ifdef __MWERKS__
u32 fn_3_6E14__fzgx_obj_lbl_3_bss_0[2];
#else
FZGX_OWNER(lbl_3_bss_0);
#define fn_3_6E14__fzgx_obj_lbl_3_bss_0 (*(u32 (*)[2])(lbl_3_bss_0__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
s32 fn_3_6E14__lbl_3_bss_8;
s32 fn_3_6E14__lbl_3_bss_C[3];
#else
FZGX_OWNER(lbl_3_bss_8);
#define fn_3_6E14__lbl_3_bss_8 (*(s32 *)(lbl_3_bss_8__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_C);
#define fn_3_6E14__lbl_3_bss_C (*(s32 (*)[3])(lbl_3_bss_C__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
u32 fn_3_6E14__fzgx_obj_lbl_3_bss_18[2];
fn_3_6E14_bss_20_t fn_3_6E14__fzgx_obj_lbl_3_bss_20;
u32 fn_3_6E14__fzgx_obj_lbl_3_bss_F0[12];
#else
FZGX_OWNER(lbl_3_bss_18);
#define fn_3_6E14__fzgx_obj_lbl_3_bss_18 (*(u32 (*)[2])(lbl_3_bss_18__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_20);
#define fn_3_6E14__fzgx_obj_lbl_3_bss_20 (*(fn_3_6E14_bss_20_t *)(lbl_3_bss_20__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_F0);
#define fn_3_6E14__fzgx_obj_lbl_3_bss_F0 (*(u32 (*)[12])(lbl_3_bss_F0__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
s32 fn_3_6E14__lbl_3_bss_120[8];
#else
FZGX_OWNER(lbl_3_bss_120);
#define fn_3_6E14__lbl_3_bss_120 (*(s32 (*)[8])(lbl_3_bss_120__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
u8 fn_3_6E14__fzgx_obj_lbl_3_bss_140[0x20704];
#else
FZGX_OWNER(lbl_3_bss_140);
#define fn_3_6E14__fzgx_obj_lbl_3_bss_140 (*(u8 (*)[132868])(lbl_3_bss_140__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
s16 fn_3_6E14__lbl_3_bss_20844;
u32 fn_3_6E14__lbl_3_bss_20848;
u32 fn_3_6E14__lbl_3_bss_2084C;
#else
FZGX_OWNER(lbl_3_bss_20844);
#define fn_3_6E14__lbl_3_bss_20844 (*(s16 *)(lbl_3_bss_20844__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_20848);
#define fn_3_6E14__lbl_3_bss_20848 (*(u32 *)(lbl_3_bss_20848__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_2084C);
#define fn_3_6E14__lbl_3_bss_2084C (*(uptr *)(lbl_3_bss_2084C__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
u32 fn_3_6E14__lbl_3_bss_20850;
#else
FZGX_OWNER(lbl_3_bss_20850);
#define fn_3_6E14__lbl_3_bss_20850 (*(uptr *)(lbl_3_bss_20850__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
uptr fn_3_6E14__lbl_3_bss_20854[3];
#else
#define fn_3_6E14__lbl_3_bss_20854 (*(uptr (*)[3])&lbl_3_bss_20854)
#endif
#pragma section code_type ".fzgxpool"
void fn_3_6E14_fzgx_bss_layout(void);
#pragma section code_type ".text"
inline void fn_3_6E14_each(void);
void fn_3_6E14(void);
extern u8 lbl_3_bss_7E240[1200];
extern void fn_80008BEC(void *, int, u32);
extern void fn_80008BA8(void *, void *, u32);
extern s16 fn_1_14F014(void);
void fn_3_6F90(void);
typedef struct {
    s16 unk_0;
    s16 unk_2;
    u8 pad_4[0xC];
} fn_3_7038_Entry_3_bss_6D8C0;
typedef struct {
    s16 unk_0;
    s16 unk_2[26];
} fn_3_7038_Group_3_bss_20;
typedef struct {
    u8 unk_0;
    u8 pad_1[0x7];
    u8 unk_8;
    u8 pad_9[0x7];
    u8 unk_10;
    u8 pad_11[0x7];
    s16 unk_18;
    u8 pad_1A[0x6];
    fn_3_7038_Group_3_bss_20 unk_20[3];
    s16 unk_C2;
    s16 unk_C4;
    u8 pad_C6[0xA];
} fn_3_7038_Obj_3_bss_20; /* the retail TU's .data objects this function uses, at their retail offsets */
#ifdef __MWERKS__
u8 fn_3_7038__fzgx_obj_lbl_3_data_0[0xA8] = {1};
#else
FZGX_OWNER(lbl_3_data_0);
#define fn_3_7038__fzgx_obj_lbl_3_data_0 (*(u8 (*)[168])(lbl_3_data_0__fzgx_owner + 0x0))
#endif
u8 fn_3_7038__fzgx_pool_gap_A8[0x10] = {1};
#ifdef __MWERKS__
s32 fn_3_7038__fzgx_obj_lbl_3_data_B8 = 1;
#else
FZGX_OWNER(lbl_3_data_B8);
#define fn_3_7038__fzgx_obj_lbl_3_data_B8 (*(s32 *)(lbl_3_data_B8__fzgx_owner + 0x0))
#endif
u8 fn_3_7038__fzgx_pool_gap_BC[0x1134 - 0xBC] = {1};
#ifdef __MWERKS__
u8 fn_3_7038__fzgx_obj_lbl_3_data_1134[0x4C] = {1};
#else
FZGX_OWNER(lbl_3_data_1134);
#define fn_3_7038__fzgx_obj_lbl_3_data_1134 (*(u8 (*)[76])(lbl_3_data_1134__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
u8 fn_3_7038__lbl_3_data_1134__fzgx_offset_4C[0x54] = {1};
#else
#define fn_3_7038__lbl_3_data_1134__fzgx_offset_4C (lbl_3_data_1134.parts_archive)
#endif
u32 fn_3_7038__fzgx_pool_gap_11D4 = 1;
#ifdef __MWERKS__
u32 fn_3_7038__fzgx_obj_lbl_3_data_11D8 = 1;
#else
FZGX_OWNER(lbl_3_data_11D8);
#define fn_3_7038__fzgx_obj_lbl_3_data_11D8 (*(u32 *)(lbl_3_data_11D8__fzgx_owner + 0x0))
#endif
u8 fn_3_7038__fzgx_pool_gap_11DC[0x1814 - 0x11DC] = {1};
#ifdef __MWERKS__
u8 fn_3_7038__fzgx_obj_lbl_3_data_1814[0x90] = {1};
char fn_3_7038__lbl_3_data_1814__fzgx_offset_90[0xC] = {1};
char fn_3_7038__lbl_3_data_1814__fzgx_offset_9C[0x10] = {1};
char fn_3_7038__lbl_3_data_1814__fzgx_offset_AC[0x24] = {1};
#else
FZGX_OWNER(lbl_3_data_1814);
#define fn_3_7038__fzgx_obj_lbl_3_data_1814 (*(u8 (*)[144])(lbl_3_data_1814__fzgx_owner + 0x0))
#define fn_3_7038__lbl_3_data_1814__fzgx_offset_90 (*(char (*)[12])(lbl_3_data_1814__fzgx_owner + 0x90))
#define fn_3_7038__lbl_3_data_1814__fzgx_offset_9C (*(char (*)[16])(lbl_3_data_1814__fzgx_owner + 0x9C))
#define fn_3_7038__lbl_3_data_1814__fzgx_offset_AC (*(char (*)[36])(lbl_3_data_1814__fzgx_owner + 0xAC))
#endif
u8 fn_3_7038__fzgx_pool_gap_18E4[0x28] = {1};
#ifdef __MWERKS__
char fn_3_7038__fzgx_obj_lbl_3_data_190C[0x10] = {1};
char fn_3_7038__lbl_3_data_190C__fzgx_offset_10[0x14] = {1};
#else
FZGX_OWNER(lbl_3_data_190C);
#define fn_3_7038__fzgx_obj_lbl_3_data_190C (*(char (*)[16])(lbl_3_data_190C__fzgx_owner + 0x0))
#define fn_3_7038__lbl_3_data_190C__fzgx_offset_10 (*(char (*)[20])(lbl_3_data_190C__fzgx_owner + 0x10))
#endif
#ifdef __MWERKS__
u8 fn_3_7038__fzgx_obj_lbl_3_bss_0[8];
#else
FZGX_OWNER(lbl_3_bss_0);
#define fn_3_7038__fzgx_obj_lbl_3_bss_0 (*(u8 (*)[8])(lbl_3_bss_0__fzgx_owner + 0x0))
#endif
u32 fn_3_7038__fzgx_pool_gap_8;
#ifdef __MWERKS__
u32 fn_3_7038__fzgx_obj_lbl_3_bss_C;
#else
FZGX_OWNER(lbl_3_bss_C);
#define fn_3_7038__fzgx_obj_lbl_3_bss_C (*(u32 *)(lbl_3_bss_C__fzgx_owner + 0x0))
#endif
u8 fn_3_7038__fzgx_pool_gap_10[0x10];
#ifdef __MWERKS__
fn_3_7038_Obj_3_bss_20 fn_3_7038__fzgx_obj_lbl_3_bss_20;
#else
FZGX_OWNER(lbl_3_bss_20);
#define fn_3_7038__fzgx_obj_lbl_3_bss_20 (*(fn_3_7038_Obj_3_bss_20 *)(lbl_3_bss_20__fzgx_owner + 0x0))
#endif
u8 fn_3_7038__fzgx_pool_gap_F0[0x30];
#ifdef __MWERKS__
s32 fn_3_7038__fzgx_obj_lbl_3_bss_120;
#else
FZGX_OWNER(lbl_3_bss_120);
#define fn_3_7038__fzgx_obj_lbl_3_bss_120 (*(s32 *)(lbl_3_bss_120__fzgx_owner + 0x0))
#endif
u8 fn_3_7038__fzgx_pool_gap_124[0x20848 - 0x124];
#ifdef __MWERKS__
u32 fn_3_7038__fzgx_obj_lbl_3_bss_20848;
#else
FZGX_OWNER(lbl_3_bss_20848);
#define fn_3_7038__fzgx_obj_lbl_3_bss_20848 (*(u32 *)(lbl_3_bss_20848__fzgx_owner + 0x0))
#endif
u32 fn_3_7038__fzgx_pool_gap_2084C;
#ifdef __MWERKS__
uptr fn_3_7038__fzgx_obj_lbl_3_bss_20850;
#else
FZGX_OWNER(lbl_3_bss_20850);
#define fn_3_7038__fzgx_obj_lbl_3_bss_20850 (*(uptr *)(lbl_3_bss_20850__fzgx_owner + 0x0))
#endif
u8 fn_3_7038__fzgx_pool_gap_20854[0x243A8 - 0x20854];
#ifdef __MWERKS__
u32 fn_3_7038__fzgx_obj_lbl_3_bss_243A8;
#else
FZGX_OWNER(lbl_3_bss_243A8);
#define fn_3_7038__fzgx_obj_lbl_3_bss_243A8 (*(u32 *)(lbl_3_bss_243A8__fzgx_owner + 0x0))
#endif
u8 fn_3_7038__fzgx_pool_gap_243AC[0x6D8C0 - 0x243AC];
#ifdef __MWERKS__
fn_3_7038_Entry_3_bss_6D8C0 fn_3_7038__fzgx_obj_lbl_3_bss_6D8C0[75];
#else
FZGX_OWNER(lbl_3_bss_6D8C0);
#define fn_3_7038__fzgx_obj_lbl_3_bss_6D8C0 (*(fn_3_7038_Entry_3_bss_6D8C0 (*)[75])(lbl_3_bss_6D8C0__fzgx_owner + 0x0))
#endif
u8 fn_3_7038__fzgx_pool_gap_6DD70[0xB0];
#ifdef __MWERKS__
u8 fn_3_7038__fzgx_obj_lbl_3_bss_6DE20[0xFD40];
#else
FZGX_OWNER(lbl_3_bss_6DE20);
#define fn_3_7038__fzgx_obj_lbl_3_bss_6DE20 (*(u8 (*)[64832])(lbl_3_bss_6DE20__fzgx_owner + 0x0))
#endif
u8 fn_3_7038__fzgx_pool_gap_7DB60[0x7E240 - 0x7DB60];
#ifdef __MWERKS__
fn_3_7038_Entry_3_bss_6D8C0 fn_3_7038__fzgx_obj_lbl_3_bss_7E240[3][25];
fn_3_7038_Entry_3_bss_6D8C0 fn_3_7038__fzgx_obj_lbl_3_bss_7E6F0[75];
s16 fn_3_7038__fzgx_obj_lbl_3_bss_7EBA0;
#else
FZGX_OWNER(lbl_3_bss_7E240);
#define fn_3_7038__fzgx_obj_lbl_3_bss_7E240 (*(fn_3_7038_Entry_3_bss_6D8C0 (*)[3][25])(lbl_3_bss_7E240__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_7E6F0);
#define fn_3_7038__fzgx_obj_lbl_3_bss_7E6F0 (*(fn_3_7038_Entry_3_bss_6D8C0 (*)[75])(lbl_3_bss_7E6F0__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_7EBA0);
#define fn_3_7038__fzgx_obj_lbl_3_bss_7EBA0 (*(s16 *)(lbl_3_bss_7EBA0__fzgx_owner + 0x0))
#endif
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") void fn_3_7038_fzgx_layout(void);
#pragma section code_type ".text"
extern void fn_3_7A08(s16 *, s16 *, int);
extern void fn_1_4A00(s32, u8, void *);
extern s32 fn_8006FDEC(void);
extern s32 fn_1_3F8C(char *, void *, void *, u32);
extern void fn_1_14E9E4(s16, void *);
extern s16 fn_1_14F014(void);
extern void fn_80008BEC(void *, int, u32);
extern void fn_80008BA8(void *, void *, u32);
extern void fn_1_12AB38(void *);
extern void *fn_1_D3884(void *);
extern u32 fn_1_12A32C(void *);
extern void fn_1_12A2B8(u32);
extern void fn_1_12A2C4(u32);
extern void fn_1_14D994(u8 *, u32, int);
extern void fn_1_151BDC(void *);
extern void fn_1_47F74(s32);
inline void fn_3_7038_load_entries(void); /* copies each 6D8C0 entry into the 7E240 row its unk_2 names, counting per row in the caller's counts[3] */
inline void fn_3_7038_sort_entries(s16 *counts);
void fn_3_7038(void);
typedef struct {
    s16 unk_0;          /* item id */
    u8 pad_2[0x8];
    s16 unk_A;          /* price */
    u8 pad_C[0x4];
} fn_3_7360_Entry_3_bss_7E6F0;
#ifdef __MWERKS__
Obj_3_bss_0 fn_3_7360__fzgx_obj_lbl_3_bss_0;
u32 fn_3_7360__fzgx_obj_lbl_3_bss_8;
u32 fn_3_7360__fzgx_obj_lbl_3_bss_C;
#else
FZGX_OWNER(lbl_3_bss_0);
#define fn_3_7360__fzgx_obj_lbl_3_bss_0 (*(Obj_3_bss_0 *)(lbl_3_bss_0__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_8);
#define fn_3_7360__fzgx_obj_lbl_3_bss_8 (*(u32 *)(lbl_3_bss_8__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_C);
#define fn_3_7360__fzgx_obj_lbl_3_bss_C (*(u32 *)(lbl_3_bss_C__fzgx_owner + 0x0))
#endif
u8 fn_3_7360_gap_10[0x8];
#ifdef __MWERKS__
s16 fn_3_7360__fzgx_obj_lbl_3_bss_18[4];
CustomizePanel fn_3_7360__fzgx_obj_lbl_3_bss_20;
Obj_3_bss_F0 fn_3_7360__fzgx_obj_lbl_3_bss_F0;
#else
FZGX_OWNER(lbl_3_bss_18);
#define fn_3_7360__fzgx_obj_lbl_3_bss_18 (*(s16 (*)[4])(lbl_3_bss_18__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_20);
#define fn_3_7360__fzgx_obj_lbl_3_bss_20 (*(CustomizePanel *)(lbl_3_bss_20__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_F0);
#define fn_3_7360__fzgx_obj_lbl_3_bss_F0 (*(Obj_3_bss_F0 *)(lbl_3_bss_F0__fzgx_owner + 0x0))
#endif
u8 fn_3_7360_gap_120[0x7E6F0 - 0x120];
#ifdef __MWERKS__
fn_3_7360_Entry_3_bss_7E6F0 fn_3_7360__fzgx_obj_lbl_3_bss_7E6F0[75];
s16 fn_3_7360__fzgx_obj_lbl_3_bss_7EBA0;
#else
FZGX_OWNER(lbl_3_bss_7E6F0);
#define fn_3_7360__fzgx_obj_lbl_3_bss_7E6F0 (*(fn_3_7360_Entry_3_bss_7E6F0 (*)[75])(lbl_3_bss_7E6F0__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_7EBA0);
#define fn_3_7360__fzgx_obj_lbl_3_bss_7EBA0 (*(s16 *)(lbl_3_bss_7EBA0__fzgx_owner + 0x0))
#endif
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") void fn_3_7360_fzgx_bss_layout(void);
#pragma section code_type ".text"
extern s32 fn_1_F809C(s16);
extern void fn_1_F8214(s16);
typedef struct {
    u8 pad_0[0x48F8];
    u32 unk_48F8;
} fn_3_7360_Obj_1_bss_7F0C0;
extern u32 lbl_801A66A8;
extern void fn_3_7A08(s16 *, s16 *, int);
extern void fn_3_BD00(s32, s32, s32, u32);
extern void fn_1_7B4C0(void);
extern void fn_1_7B2E8(s16);
extern void fn_1_A2D84(u32);
extern s32 fn_1_F9028(s16);
extern void fn_1_F946C(s16);
extern void fn_1_F9888(s16);
s16 fn_3_7360(void);
extern int fn_1_4C10(void);
extern s16 fn_3_7360(void);
extern void fn_1_4A00(s32, u8, void *);
extern u32 lbl_3_bss_6DD78[42];
extern void fn_1_DCED0(void *);
void fn_3_7594(void);
extern s32 lbl_3_bss_C[3];
extern void fn_1_F8580(void);
extern void fn_1_12A2B8(u32);
extern void fn_1_12A2D0(s32);
extern void fn_1_14DC68(void *, s16);
extern void fn_1_12A734(s32);
extern uptr fn_1_435C(uptr);
extern void fn_1_426C(u32);
extern void fn_1_48140(int);
void fn_3_7688(void);
extern s16 lbl_3_data_A8[6];
extern void fn_1_4A00(s32, u8, void *);
void fn_3_7770(void);
extern s16 lbl_3_data_A8[6];
extern const f32 lbl_3_rodata_260;
extern u8 lbl_3_data_1930[40];
extern void fn_1_496FC(f32, f32);
extern void fn_1_4AE0C(const char *, ...);
void fn_3_77B0(void);
void fn_3_7864(void);
void fn_3_7868(void);
void fn_3_786C(void);
void fn_3_7870(void);
extern void fn_80008BEC(void *, int, u32);
extern int fn_1_F8334(s16);
extern u32 fn_1_14D6D8(s16);
extern s16 fn_1_14F344(s16);
extern s32 fn_1_F809C(s16);
void fn_3_78C8(s32 enabled);
void fn_3_7A08(s16 *arg0, s16 *arg1, int arg2);
extern void fn_1_47F74(s32);
void fn_3_7A30(void);
extern void fn_1_48140(int);
void fn_3_7B94(void);
extern u8 lbl_3_bss_7E240[1200];
extern u32 lbl_3_bss_20848;
#include "fzgx_run.h"
extern s16 fn_1_14F014(void);
extern void fn_1_14E9E4(s16, void *);
extern void fn_80008BEC(void *, int, u32);
extern void fn_80008BA8(void *, void *, u32);
extern void fn_1_12AB38(void *);
extern void *fn_1_D3884(void *);
extern u32 fn_1_12A32C(void *);
extern void fn_1_12A2B8(u32);
extern void fn_1_12A2C4(u32);
extern void fn_1_14D994(u8 *, u32, int);
extern u8 lbl_3_data_1814[208];
#define F7CF8_AT(off, name) FZGX_RUN_ADDR(data + (off), name)
void fn_3_7CF8(void);
#undef F7CF8_AT
#include "rel/customize/globals.h"
typedef struct {
    s16 unk_0;
    s16 unk_2;
    u8 pad_4[0xC];
} fn_3_7E5C_Entry_3_bss_6D8C0;
typedef struct {
    u8 unk_0;
    u8 pad_1[0x3];
    u32 unk_4[1];
} Part_3_bss_20;
typedef struct {
    s16 unk_0;
    s16 unk_2[26];
} fn_3_7E5C_Group_3_bss_20;
typedef struct {
    Part_3_bss_20 unk_0[3];
    s16 unk_18;
    u8 pad_1A[0x6];
    fn_3_7E5C_Group_3_bss_20 unk_20[3];
    s16 unk_C2;
    s16 unk_C4;
    u8 pad_C6[0xA];
} fn_3_7E5C_Obj_3_bss_20; /* the retail TU's .data objects this function uses, at their retail offsets */
#ifdef __MWERKS__
u8 fn_3_7CF8__fzgx_obj_lbl_3_data_0[0xA8] = {1};
#else
FZGX_OWNER(lbl_3_data_0);
#define fn_3_7CF8__fzgx_obj_lbl_3_data_0 (*(u8 (*)[168])(lbl_3_data_0__fzgx_owner + 0x0))
#endif
u8 fn_3_7CF8__fzgx_pool_gap_A8[0x10] = {1};
#ifdef __MWERKS__
s32 fn_3_7CF8__fzgx_obj_lbl_3_data_B8 = 1;
#else
FZGX_OWNER(lbl_3_data_B8);
#define fn_3_7CF8__fzgx_obj_lbl_3_data_B8 (*(s32 *)(lbl_3_data_B8__fzgx_owner + 0x0))
#endif
u8 fn_3_7CF8__fzgx_pool_gap_BC[0x1134 - 0xBC] = {1};
#ifdef __MWERKS__
u8 fn_3_7CF8__fzgx_obj_lbl_3_data_1134[0x4C] = {1};
#else
FZGX_OWNER(lbl_3_data_1134);
#define fn_3_7CF8__fzgx_obj_lbl_3_data_1134 (*(u8 (*)[76])(lbl_3_data_1134__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
u8 fn_3_7CF8__lbl_3_data_1134__fzgx_offset_4C[0x54] = {1};
#else
#define fn_3_7CF8__lbl_3_data_1134__fzgx_offset_4C (lbl_3_data_1134.parts_archive)
#endif
u32 fn_3_7CF8__fzgx_pool_gap_11D4 = 1;
#ifdef __MWERKS__
u32 fn_3_7CF8__fzgx_obj_lbl_3_data_11D8 = 1;
#else
FZGX_OWNER(lbl_3_data_11D8);
#define fn_3_7CF8__fzgx_obj_lbl_3_data_11D8 (*(u32 *)(lbl_3_data_11D8__fzgx_owner + 0x0))
#endif
u8 fn_3_7CF8__fzgx_pool_gap_11DC[0x1668 - 0x11DC] = {1};
#ifdef __MWERKS__
char fn_3_7CF8__fzgx_obj_lbl_3_data_1668[0x30] = {1};
#else
FZGX_OWNER(lbl_3_data_1668);
#define fn_3_7CF8__fzgx_obj_lbl_3_data_1668 (*(char (*)[48])(lbl_3_data_1668__fzgx_owner + 0x0))
#endif
u8 fn_3_7CF8__fzgx_pool_gap_1698[0x1814 - 0x1698] = {1};
#ifdef __MWERKS__
u8 fn_3_7CF8__fzgx_obj_lbl_3_data_1814[0x90] = {1};
char fn_3_7CF8__lbl_3_data_1814__fzgx_offset_90[0xC] = {1};
char fn_3_7CF8__lbl_3_data_1814__fzgx_offset_9C[0x10] = {1};
char fn_3_7CF8__lbl_3_data_1814__fzgx_offset_AC[0x24] = {1};
#else
FZGX_OWNER(lbl_3_data_1814);
#define fn_3_7CF8__fzgx_obj_lbl_3_data_1814 (*(u8 (*)[144])(lbl_3_data_1814__fzgx_owner + 0x0))
#define fn_3_7CF8__lbl_3_data_1814__fzgx_offset_90 (*(char (*)[12])(lbl_3_data_1814__fzgx_owner + 0x90))
#define fn_3_7CF8__lbl_3_data_1814__fzgx_offset_9C (*(char (*)[16])(lbl_3_data_1814__fzgx_owner + 0x9C))
#define fn_3_7CF8__lbl_3_data_1814__fzgx_offset_AC (*(char (*)[36])(lbl_3_data_1814__fzgx_owner + 0xAC))
#endif
#ifdef __MWERKS__
u8 fn_3_7CF8__fzgx_obj_lbl_3_bss_0[8];
#else
FZGX_OWNER(lbl_3_bss_0);
#define fn_3_7CF8__fzgx_obj_lbl_3_bss_0 (*(u8 (*)[8])(lbl_3_bss_0__fzgx_owner + 0x0))
#endif
u8 fn_3_7CF8__fzgx_pool_gap_8[0x10];
#ifdef __MWERKS__
u16 fn_3_7CF8__fzgx_obj_lbl_3_bss_18;
u8 fn_3_7CF8__lbl_3_bss_18__fzgx_offset_2;
u8 fn_3_7CF8__lbl_3_bss_18__fzgx_offset_3;
u8 fn_3_7CF8__lbl_3_bss_18__fzgx_offset_4;
#else
FZGX_OWNER(lbl_3_bss_18);
#define fn_3_7CF8__fzgx_obj_lbl_3_bss_18 (*(u16 *)(lbl_3_bss_18__fzgx_owner + 0x0))
#define fn_3_7CF8__lbl_3_bss_18__fzgx_offset_2 (*(u8 *)(lbl_3_bss_18__fzgx_owner + 0x2))
#define fn_3_7CF8__lbl_3_bss_18__fzgx_offset_3 (*(u8 *)(lbl_3_bss_18__fzgx_owner + 0x3))
#define fn_3_7CF8__lbl_3_bss_18__fzgx_offset_4 (*(u8 *)(lbl_3_bss_18__fzgx_owner + 0x4))
#endif
u8 fn_3_7CF8__fzgx_pool_gap_1D;
u16 fn_3_7CF8__fzgx_pool_gap_1E;
#ifdef __MWERKS__
fn_3_7E5C_Obj_3_bss_20 fn_3_7CF8__fzgx_obj_lbl_3_bss_20;
Obj_3_bss_F0 fn_3_7CF8__fzgx_obj_lbl_3_bss_F0;
s32 fn_3_7CF8__fzgx_obj_lbl_3_bss_120;
#else
FZGX_OWNER(lbl_3_bss_20);
#define fn_3_7CF8__fzgx_obj_lbl_3_bss_20 (*(fn_3_7E5C_Obj_3_bss_20 *)(lbl_3_bss_20__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_F0);
#define fn_3_7CF8__fzgx_obj_lbl_3_bss_F0 (*(Obj_3_bss_F0 *)(lbl_3_bss_F0__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_120);
#define fn_3_7CF8__fzgx_obj_lbl_3_bss_120 (*(s32 *)(lbl_3_bss_120__fzgx_owner + 0x0))
#endif
u8 fn_3_7CF8__fzgx_pool_gap_124[0x20848 - 0x124];
#ifdef __MWERKS__
u32 fn_3_7CF8__fzgx_obj_lbl_3_bss_20848;
#else
FZGX_OWNER(lbl_3_bss_20848);
#define fn_3_7CF8__fzgx_obj_lbl_3_bss_20848 (*(u32 *)(lbl_3_bss_20848__fzgx_owner + 0x0))
#endif
u32 fn_3_7CF8__fzgx_pool_gap_2084C;
#ifdef __MWERKS__
uptr fn_3_7CF8__fzgx_obj_lbl_3_bss_20850;
#else
FZGX_OWNER(lbl_3_bss_20850);
#define fn_3_7CF8__fzgx_obj_lbl_3_bss_20850 (*(uptr *)(lbl_3_bss_20850__fzgx_owner + 0x0))
#endif
u8 fn_3_7CF8__fzgx_pool_gap_20854[0x243A8 - 0x20854];
#ifdef __MWERKS__
u32 fn_3_7CF8__fzgx_obj_lbl_3_bss_243A8;
#else
FZGX_OWNER(lbl_3_bss_243A8);
#define fn_3_7CF8__fzgx_obj_lbl_3_bss_243A8 (*(u32 *)(lbl_3_bss_243A8__fzgx_owner + 0x0))
#endif
u8 fn_3_7CF8__fzgx_pool_gap_243AC[0x14];
#ifdef __MWERKS__
u8 fn_3_7CF8__fzgx_obj_lbl_3_bss_243C0[0x81C0];
#else
FZGX_OWNER(lbl_3_bss_243C0);
#define fn_3_7CF8__fzgx_obj_lbl_3_bss_243C0 (*(u8 (*)[33216])(lbl_3_bss_243C0__fzgx_owner + 0x0))
#endif
u8 fn_3_7CF8__fzgx_pool_gap_2C580[0x6D8C0 - 0x2C580];
#ifdef __MWERKS__
fn_3_7E5C_Entry_3_bss_6D8C0 fn_3_7CF8__fzgx_obj_lbl_3_bss_6D8C0[75];
#else
FZGX_OWNER(lbl_3_bss_6D8C0);
#define fn_3_7CF8__fzgx_obj_lbl_3_bss_6D8C0 (*(fn_3_7E5C_Entry_3_bss_6D8C0 (*)[75])(lbl_3_bss_6D8C0__fzgx_owner + 0x0))
#endif
u8 fn_3_7CF8__fzgx_pool_gap_6DD70[0xB0];
#ifdef __MWERKS__
u8 fn_3_7CF8__fzgx_obj_lbl_3_bss_6DE20[0xFD40];
#else
FZGX_OWNER(lbl_3_bss_6DE20);
#define fn_3_7CF8__fzgx_obj_lbl_3_bss_6DE20 (*(u8 (*)[64832])(lbl_3_bss_6DE20__fzgx_owner + 0x0))
#endif
u8 fn_3_7CF8__fzgx_pool_gap_7DB60[0x7E240 - 0x7DB60];
#ifdef __MWERKS__
fn_3_7E5C_Entry_3_bss_6D8C0 fn_3_7CF8__fzgx_obj_lbl_3_bss_7E240[3][25];
#else
FZGX_OWNER(lbl_3_bss_7E240);
#define fn_3_7CF8__fzgx_obj_lbl_3_bss_7E240 (*(fn_3_7E5C_Entry_3_bss_6D8C0 (*)[3][25])(lbl_3_bss_7E240__fzgx_owner + 0x0))
#endif
u8 fn_3_7CF8__fzgx_pool_gap_7E6F0[0x7EBAC - 0x7E6F0];
#ifdef __MWERKS__
s16 fn_3_7CF8__fzgx_obj_lbl_3_bss_7EBAC;
#else
FZGX_OWNER(lbl_3_bss_7EBAC);
#define fn_3_7CF8__fzgx_obj_lbl_3_bss_7EBAC (*(s16 *)(lbl_3_bss_7EBAC__fzgx_owner + 0x0))
#endif
u16 fn_3_7CF8__fzgx_pool_gap_7EBAE;
#ifdef __MWERKS__
s16 fn_3_7CF8__fzgx_obj_lbl_3_bss_7EBB0[41];
s16 fn_3_7CF8__fzgx_obj_lbl_3_bss_7EC02;
u32 fn_3_7CF8__fzgx_obj_lbl_3_bss_7EC04;
#else
FZGX_OWNER(lbl_3_bss_7EBB0);
#define fn_3_7CF8__fzgx_obj_lbl_3_bss_7EBB0 (*(s16 (*)[41])(lbl_3_bss_7EBB0__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_7EC02);
#define fn_3_7CF8__fzgx_obj_lbl_3_bss_7EC02 (*(s16 *)(lbl_3_bss_7EC02__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_7EC04);
#define fn_3_7CF8__fzgx_obj_lbl_3_bss_7EC04 (*(u32 *)(lbl_3_bss_7EC04__fzgx_owner + 0x0))
#endif
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") void fn_3_7E5C_fzgx_layout(void);
#pragma section code_type ".text"
#ifdef __MWERKS__
extern s16 lbl_1_bss_966;
#endif
extern void fn_3_255DC(void);
extern void fn_1_4A00(s32, u8, void *);
extern s32 fn_8006FDEC(void);
extern s32 fn_1_3F8C(char *, void *, void *, u32);
extern void fn_1_14E9E4(s16, void *);
extern s16 fn_1_14F014(void);
extern u32 fn_1_12A32C(void *);
extern void fn_1_151BDC(void *);
extern s32 fn_1_F809C(s16);
extern s16 fn_1_14F344(s16);
extern u32 fn_1_151BE8(s16, s16);
extern s32 fn_1_F7BE4(s16);
extern void fn_1_FE5C4(s16, uptr, uptr, u8);
extern void fn_1_FE004(void); /* garage record n of the four at lbl_3_bss_140, 0x81C0 bytes each */
#define RECORD(n) ((Obj_3_bss_140 *)((u8 *)&lbl_3_bss_140 + (n) * 0x81C0))
inline void fn_3_7E5C_load_entries(void); /* copies each 6D8C0 entry into the 7E240 row its unk_2 names, counting per row */
inline void fn_3_7E5C_sort_entries(s16 *counts); /* the position of the selected part in its group's list */
inline s16 find_part(void);
void fn_3_7E5C(void);
extern s32 memcmp(uptr, uptr, u32);
s32 fn_3_837C(s16 arg0);
#undef RECORD
#include "types.h"
#include "rel/customize/globals.h"
typedef struct {
    u8 id;
    u8 pad_1[3];
    u32 object[1];
} fn_3_83CC_CustomizePart;
typedef struct {
    s16 count;
    s16 items[26];
} fn_3_83CC_CustomizeChoices;
typedef struct {
    fn_3_83CC_CustomizePart parts[3];
    s16 category;
    s16 variants[3];
    fn_3_83CC_CustomizeChoices choices[3];
    s16 index;
    s16 scroll;
    u8 pad_C6[8];
    s16 machine;
} fn_3_83CC_CustomizePanel;
#ifdef __MWERKS__
Obj_3_bss_0 fn_3_83CC__lbl_3_bss_0;
#else
FZGX_OWNER(lbl_3_bss_0);
#define fn_3_83CC__lbl_3_bss_0 (*(Obj_3_bss_0 *)(lbl_3_bss_0__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
u8 fn_3_83CC__lbl_3_bss_8__fzgx_offset_0[4];
u8 fn_3_83CC__lbl_3_bss_C__fzgx_offset_0[12];
#else
FZGX_OWNER(lbl_3_bss_8);
#define fn_3_83CC__lbl_3_bss_8__fzgx_offset_0 (*(u8 (*)[4])(lbl_3_bss_8__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_C);
#define fn_3_83CC__lbl_3_bss_C__fzgx_offset_0 (*(u8 (*)[12])(lbl_3_bss_C__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
s16 fn_3_83CC__lbl_3_bss_18;
#else
FZGX_OWNER(lbl_3_bss_18);
#define fn_3_83CC__lbl_3_bss_18 (*(s16 *)(lbl_3_bss_18__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
u8 fn_3_83CC__lbl_3_bss_18__fzgx_offset_4[2];
#else
FZGX_OWNER(lbl_3_bss_18);
#define fn_3_83CC__lbl_3_bss_18__fzgx_offset_4 (*(u8 (*)[2])(lbl_3_bss_18__fzgx_owner + 0x4))
#endif
#ifdef __MWERKS__
fn_3_83CC_CustomizePanel fn_3_83CC__lbl_3_bss_20;
Obj_3_bss_F0 fn_3_83CC__lbl_3_bss_F0;
#else
FZGX_OWNER(lbl_3_bss_20);
#define fn_3_83CC__lbl_3_bss_20 (*(fn_3_83CC_CustomizePanel *)(lbl_3_bss_20__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_F0);
#define fn_3_83CC__lbl_3_bss_F0 (*(Obj_3_bss_F0 *)(lbl_3_bss_F0__fzgx_owner + 0x0))
#endif
extern u32 lbl_801A66A8;
extern u32 lbl_3_bss_243C0[8304];
extern s16 lbl_3_bss_7EBB0[41];
extern s16 lbl_3_bss_7EC02;
extern void fn_1_A2D84(u32);
extern s16 fn_1_14F118(s16, s16);
extern void fn_80008BA8(void *, void *, u32);
extern s32 fn_1_F7BE4(s16);
extern s32 memcmp(uptr, uptr, u32);
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") void fzgx___fzgx_pool_primer(void);
#pragma section code_type ".text"
inline s16 fn_3_83CC_find_part(fn_3_83CC_CustomizePanel *panel);
s16 fn_3_83CC(void);
#include "types.h"
typedef struct Sig_fn_1_53BD8_Fn153BD8Color {
    u8 r, g, b, a;
} Sig_fn_1_53BD8_Fn153BD8Color;
typedef struct Sig_fn_1_DCED0_fn_1_DCED0_Vec3 {
    u32 x;
    u32 y;
    u32 z;
} Sig_fn_1_DCED0_fn_1_DCED0_Vec3;
typedef struct Sig_fn_1_DCED0_BgForObject {
    Sig_fn_1_DCED0_fn_1_DCED0_Vec3 value00;
    Sig_fn_1_DCED0_fn_1_DCED0_Vec3 value0c;
    u8 unk18[0xc];
    u32 value24;
    u8 unk28[0x8];
    f32 value30;
    f32 value34;
    f32 value38;
    f32 value3c;
    u8 unk40[0x30];
    u8 unk70[1];
} Sig_fn_1_DCED0_BgForObject;
typedef struct {
    u8 id;
    u8 pad_1[3];
    u32 object[1];
} fn_3_8A90_CustomizePart;
typedef struct {
    s16 count;
    s16 items[26];
} fn_3_8A90_CustomizeChoices;
typedef struct {
    fn_3_8A90_CustomizePart parts[3];
    s16 category;
    s16 variants[3];
    fn_3_8A90_CustomizeChoices choices[3];
    s16 index;
    s16 scroll;
    u8 pad_C6[8];
    s16 machine;
} fn_3_8A90_CustomizePanel;
typedef struct {
    u32 flags;       /* 0x00 */
    u8 pad4[0x2];
    s16 controller;  /* 0x06 */
    s16 index;       /* 0x08 */
    u8 padA[0x1A];
    u32 status;      /* 0x24 */
} fn_3_8A90_State;
typedef struct {
    u8 data[0x81C0];
} fn_3_8A90_Save;
extern char lbl_3_data_C8[];
extern char lbl_3_data_100[];
extern char lbl_3_data_104[];
extern char lbl_3_data_1C0[];
extern char lbl_3_data_240[];
extern char lbl_3_data_288[];
extern char lbl_3_data_318[];
extern char lbl_3_data_3B4[];
extern char lbl_3_data_404[];
extern char lbl_3_data_420[];
extern char lbl_3_data_460[];
extern char lbl_3_data_554[];
extern char lbl_3_data_648[];
extern char lbl_3_data_684[];
extern char lbl_3_data_6B8[];
extern char lbl_3_data_6F0[];
extern char lbl_3_data_754[];
extern char lbl_3_data_784[];
#ifdef __MWERKS__
extern u8 fn_1_12B4__fzgx_offset_0[];
extern u8 fn_1_12FC__fzgx_offset_0[];
extern u8 fn_1_1300__fzgx_offset_0[];
extern u8 fn_3_11FF0__fzgx_offset_0[];
extern u8 fn_3_12910__fzgx_offset_0[];
extern u8 fn_3_12B14__fzgx_offset_0[];
extern u8 fn_3_1304C__fzgx_offset_0[];
extern u8 fn_3_13050__fzgx_offset_0[];
extern u8 fn_3_13054__fzgx_offset_0[];
extern u8 fn_3_13058__fzgx_offset_0[];
extern u8 fn_3_1305C__fzgx_offset_0[];
extern u8 fn_3_13060__fzgx_offset_0[];
extern u8 fn_3_13064__fzgx_offset_0[];
extern u8 fn_3_13068__fzgx_offset_0[];
extern u8 fn_3_1306C__fzgx_offset_0[];
extern u8 fn_3_13070__fzgx_offset_0[];
extern u8 fn_3_13074__fzgx_offset_0[];
extern u8 fn_3_13078__fzgx_offset_0[];
extern u8 fn_3_130C8__fzgx_offset_0[];
extern u8 fn_3_1338C__fzgx_offset_0[];
extern u8 fn_3_1349C__fzgx_offset_0[];
extern u8 fn_3_14E4__fzgx_offset_0[];
extern u8 fn_3_15A0__fzgx_offset_0[];
extern u8 fn_3_33A0__fzgx_offset_0[];
extern u8 fn_3_368C__fzgx_offset_0[];
extern u8 fn_3_381C__fzgx_offset_0[];
extern u8 fn_3_39F0__fzgx_offset_0[];
extern u8 fn_3_3E58__fzgx_offset_0[];
extern u8 fn_3_3F20__fzgx_offset_0[];
extern u8 fn_3_41B0__fzgx_offset_0[];
extern u8 fn_3_4380__fzgx_offset_0[];
extern u8 fn_3_48E0__fzgx_offset_0[];
extern u8 fn_3_4BEC__fzgx_offset_0[];
extern u8 fn_3_4F08__fzgx_offset_0[];
extern u8 fn_3_5500__fzgx_offset_0[];
extern u8 fn_3_5B9C__fzgx_offset_0[];
extern u8 fn_3_5C4C__fzgx_offset_0[];
extern u8 fn_3_5C8C__fzgx_offset_0[];
extern u8 fn_3_5CBC__fzgx_offset_0[];
extern u8 fn_3_61B8__fzgx_offset_0[];
extern u8 fn_3_6270__fzgx_offset_0[];
extern u8 fn_3_6540__fzgx_offset_0[];
extern u8 fn_3_680C__fzgx_offset_0[];
extern u8 fn_3_6D2C__fzgx_offset_0[];
extern u8 fn_3_6E14__fzgx_offset_0[];
extern u8 fn_3_7038__fzgx_offset_0[];
extern u8 fn_3_7594__fzgx_offset_0[];
extern u8 fn_3_7688__fzgx_offset_0[];
extern u8 fn_3_7770__fzgx_offset_0[];
extern u8 fn_3_77B0__fzgx_offset_0[];
extern u8 fn_3_7864__fzgx_offset_0[];
extern u8 fn_3_7868__fzgx_offset_0[];
extern u8 fn_3_786C__fzgx_offset_0[];
extern u8 fn_3_7870__fzgx_offset_0[];
extern u8 fn_3_7E5C__fzgx_offset_0[];
extern u8 fn_3_8A90__fzgx_offset_0[];
extern u8 fn_3_9710__fzgx_offset_0[];
extern u8 fn_3_990C__fzgx_offset_0[];
extern u8 fn_3_A12C__fzgx_offset_0[];
extern u8 fn_3_ACF4__fzgx_offset_0[];
extern u8 fn_3_AE74__fzgx_offset_0[];
extern u8 fn_3_B5FC__fzgx_offset_0[];
extern u8 fn_3_B6E4__fzgx_offset_0[];
extern u8 lbl_3_data_100__fzgx_offset_0[];
extern u8 lbl_3_data_1018__fzgx_offset_0[];
extern u8 lbl_3_data_103C__fzgx_offset_0[];
extern u8 lbl_3_data_104__fzgx_offset_0[];
extern u8 lbl_3_data_1060__fzgx_offset_0[];
extern u8 lbl_3_data_1084__fzgx_offset_0[];
extern u8 lbl_3_data_10A8__fzgx_offset_0[];
extern u8 lbl_3_data_10F0__fzgx_offset_0[];
extern u8 lbl_3_data_1134__fzgx_offset_0[];
extern u8 lbl_3_data_240__fzgx_offset_0[];
extern u8 lbl_3_data_288__fzgx_offset_0[];
extern u8 lbl_3_data_2FC__fzgx_offset_0[];
extern u8 lbl_3_data_318__fzgx_offset_0[];
extern u8 lbl_3_data_C8__fzgx_offset_0[];
extern u8 lbl_3_data_E58__fzgx_offset_0[];
extern u8 lbl_3_data_E60__fzgx_offset_0[];
extern u8 lbl_3_data_E6C__fzgx_offset_0[];
extern u8 lbl_3_data_E74__fzgx_offset_0[];
extern u8 lbl_3_data_EB0__fzgx_offset_0[];
extern u8 lbl_3_data_ECC__fzgx_offset_0[];
extern u8 lbl_3_data_F18__fzgx_offset_0[];
extern u8 lbl_3_data_F60__fzgx_offset_0[];
extern u8 lbl_3_data_FA4__fzgx_offset_0[];
extern u8 lbl_3_data_FF4__fzgx_offset_0[];
#else
extern u8 fn_1_12B4__fzgx_offset_0[] __asm__("fn_1_12B4");
extern u8 fn_1_12FC__fzgx_offset_0[] __asm__("fn_1_12FC");
extern u8 fn_1_1300__fzgx_offset_0[] __asm__("fn_1_1300");
extern u8 fn_3_11FF0__fzgx_offset_0[] __asm__("fn_3_11FF0");
extern u8 fn_3_12910__fzgx_offset_0[] __asm__("fn_3_12910");
extern u8 fn_3_12B14__fzgx_offset_0[] __asm__("fn_3_12B14");
extern u8 fn_3_1304C__fzgx_offset_0[] __asm__("fn_3_1304C");
extern u8 fn_3_13050__fzgx_offset_0[] __asm__("fn_3_13050");
extern u8 fn_3_13054__fzgx_offset_0[] __asm__("fn_3_13054");
extern u8 fn_3_13058__fzgx_offset_0[] __asm__("fn_3_13058");
extern u8 fn_3_1305C__fzgx_offset_0[] __asm__("fn_3_1305C");
extern u8 fn_3_13060__fzgx_offset_0[] __asm__("fn_3_13060");
extern u8 fn_3_13064__fzgx_offset_0[] __asm__("fn_3_13064");
extern u8 fn_3_13068__fzgx_offset_0[] __asm__("fn_3_13068");
extern u8 fn_3_1306C__fzgx_offset_0[] __asm__("fn_3_1306C");
extern u8 fn_3_13070__fzgx_offset_0[] __asm__("fn_3_13070");
extern u8 fn_3_13074__fzgx_offset_0[] __asm__("fn_3_13074");
extern u8 fn_3_13078__fzgx_offset_0[] __asm__("fn_3_13078");
extern u8 fn_3_130C8__fzgx_offset_0[] __asm__("fn_3_130C8");
extern u8 fn_3_1338C__fzgx_offset_0[] __asm__("fn_3_1338C");
extern u8 fn_3_1349C__fzgx_offset_0[] __asm__("fn_3_1349C");
extern u8 fn_3_14E4__fzgx_offset_0[] __asm__("fn_3_14E4");
extern u8 fn_3_15A0__fzgx_offset_0[] __asm__("fn_3_15A0");
extern u8 fn_3_33A0__fzgx_offset_0[] __asm__("fn_3_33A0");
extern u8 fn_3_368C__fzgx_offset_0[] __asm__("fn_3_368C");
extern u8 fn_3_381C__fzgx_offset_0[] __asm__("fn_3_381C");
extern u8 fn_3_39F0__fzgx_offset_0[] __asm__("fn_3_39F0");
extern u8 fn_3_3E58__fzgx_offset_0[] __asm__("fn_3_3E58");
extern u8 fn_3_3F20__fzgx_offset_0[] __asm__("fn_3_3F20");
extern u8 fn_3_41B0__fzgx_offset_0[] __asm__("fn_3_41B0");
extern u8 fn_3_4380__fzgx_offset_0[] __asm__("fn_3_4380");
extern u8 fn_3_48E0__fzgx_offset_0[] __asm__("fn_3_48E0");
extern u8 fn_3_4BEC__fzgx_offset_0[] __asm__("fn_3_4BEC");
extern u8 fn_3_4F08__fzgx_offset_0[] __asm__("fn_3_4F08");
extern u8 fn_3_5500__fzgx_offset_0[] __asm__("fn_3_5500");
extern u8 fn_3_5B9C__fzgx_offset_0[] __asm__("fn_3_5B9C");
extern u8 fn_3_5C4C__fzgx_offset_0[] __asm__("fn_3_5C4C");
extern u8 fn_3_5C8C__fzgx_offset_0[] __asm__("fn_3_5C8C");
extern u8 fn_3_5CBC__fzgx_offset_0[] __asm__("fn_3_5CBC");
extern u8 fn_3_61B8__fzgx_offset_0[] __asm__("fn_3_61B8");
extern u8 fn_3_6270__fzgx_offset_0[] __asm__("fn_3_6270");
extern u8 fn_3_6540__fzgx_offset_0[] __asm__("fn_3_6540");
extern u8 fn_3_680C__fzgx_offset_0[] __asm__("fn_3_680C");
extern u8 fn_3_6D2C__fzgx_offset_0[] __asm__("fn_3_6D2C");
extern u8 fn_3_6E14__fzgx_offset_0[] __asm__("fn_3_6E14");
extern u8 fn_3_7038__fzgx_offset_0[] __asm__("fn_3_7038");
extern u8 fn_3_7594__fzgx_offset_0[] __asm__("fn_3_7594");
extern u8 fn_3_7688__fzgx_offset_0[] __asm__("fn_3_7688");
extern u8 fn_3_7770__fzgx_offset_0[] __asm__("fn_3_7770");
extern u8 fn_3_77B0__fzgx_offset_0[] __asm__("fn_3_77B0");
extern u8 fn_3_7864__fzgx_offset_0[] __asm__("fn_3_7864");
extern u8 fn_3_7868__fzgx_offset_0[] __asm__("fn_3_7868");
extern u8 fn_3_786C__fzgx_offset_0[] __asm__("fn_3_786C");
extern u8 fn_3_7870__fzgx_offset_0[] __asm__("fn_3_7870");
extern u8 fn_3_7E5C__fzgx_offset_0[] __asm__("fn_3_7E5C");
extern u8 fn_3_8A90__fzgx_offset_0[] __asm__("fn_3_8A90");
extern u8 fn_3_9710__fzgx_offset_0[] __asm__("fn_3_9710");
extern u8 fn_3_990C__fzgx_offset_0[] __asm__("fn_3_990C");
extern u8 fn_3_A12C__fzgx_offset_0[] __asm__("fn_3_A12C");
extern u8 fn_3_ACF4__fzgx_offset_0[] __asm__("fn_3_ACF4");
extern u8 fn_3_AE74__fzgx_offset_0[] __asm__("fn_3_AE74");
extern u8 fn_3_B5FC__fzgx_offset_0[] __asm__("fn_3_B5FC");
extern u8 fn_3_B6E4__fzgx_offset_0[] __asm__("fn_3_B6E4");
extern u8 lbl_3_data_100__fzgx_offset_0[] __asm__("lbl_3_data_100");
extern u8 lbl_3_data_1018__fzgx_offset_0[] __asm__("lbl_3_data_1018");
extern u8 lbl_3_data_103C__fzgx_offset_0[] __asm__("lbl_3_data_103C");
extern u8 lbl_3_data_104__fzgx_offset_0[] __asm__("lbl_3_data_104");
extern u8 lbl_3_data_1060__fzgx_offset_0[] __asm__("lbl_3_data_1060");
extern u8 lbl_3_data_1084__fzgx_offset_0[] __asm__("lbl_3_data_1084");
extern u8 lbl_3_data_10A8__fzgx_offset_0[] __asm__("lbl_3_data_10A8");
extern u8 lbl_3_data_10F0__fzgx_offset_0[] __asm__("lbl_3_data_10F0");
extern u8 lbl_3_data_1134__fzgx_offset_0[] __asm__("lbl_3_data_1134");
extern u8 lbl_3_data_240__fzgx_offset_0[] __asm__("lbl_3_data_240");
extern u8 lbl_3_data_288__fzgx_offset_0[] __asm__("lbl_3_data_288");
extern u8 lbl_3_data_2FC__fzgx_offset_0[] __asm__("lbl_3_data_2FC");
extern u8 lbl_3_data_318__fzgx_offset_0[] __asm__("lbl_3_data_318");
extern u8 lbl_3_data_C8__fzgx_offset_0[] __asm__("lbl_3_data_C8");
extern u8 lbl_3_data_E58__fzgx_offset_0[] __asm__("lbl_3_data_E58");
extern u8 lbl_3_data_E60__fzgx_offset_0[] __asm__("lbl_3_data_E60");
extern u8 lbl_3_data_E6C__fzgx_offset_0[] __asm__("lbl_3_data_E6C");
extern u8 lbl_3_data_E74__fzgx_offset_0[] __asm__("lbl_3_data_E74");
extern u8 lbl_3_data_EB0__fzgx_offset_0[] __asm__("lbl_3_data_EB0");
extern u8 lbl_3_data_ECC__fzgx_offset_0[] __asm__("lbl_3_data_ECC");
extern u8 lbl_3_data_F18__fzgx_offset_0[] __asm__("lbl_3_data_F18");
extern u8 lbl_3_data_F60__fzgx_offset_0[] __asm__("lbl_3_data_F60");
extern u8 lbl_3_data_FA4__fzgx_offset_0[] __asm__("lbl_3_data_FA4");
extern u8 lbl_3_data_FF4__fzgx_offset_0[] __asm__("lbl_3_data_FF4");
#endif
#ifdef __MWERKS__


#endif
#ifdef __MWERKS__
static u32 fn_3_8A90__lbl_3_data_B4 = 0xFFFFFFFF;
#else
FZGX_OWNER(lbl_3_data_B4);
#define fn_3_8A90__lbl_3_data_B4 (*(u32 *)(lbl_3_data_B4__fzgx_owner + 0x0))
#endif
static union { u32 w[42]; u32 v[(0x160-0xB8)/4]; } fzgx_pool_init_fzgx_customize_data_tail = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFF0000, 0x52657475, 0x726E2074, 0x6F207072, 0x6576696F,
    0x75732073, 0x63726565, 0x6E0A7769, 0x74686F75, 0x74207361, 0x76696E67, 0x20636861, 0x6E676573,
    0x2E204F4B, 0x3F000000, 0x0, 0x8CBB5B82, 0xB082F15D, 0x8DDD5B82, 0xB482A25D, 0x82CC95CF,
    0x5B82D682, 0xF15D8D58, 0x5B82B182, 0xA45D82F0, 0x835A815B, 0x837582B9, 0x82B882C9, 0xA914F82,
    0xCC89E696, 0xCA82C996, 0xDF5B82E0, 0x82C75D82, 0xE882DC82, 0xB7814282, 0xE682EB82, 0xB582A282,
    0xC582B782, 0xA93F0A00
}};
static union { struct { void *p_0[6]; } r; u32 w[6]; char *v[6]; } fzgx_pool_init_lbl_3_data_160 = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    lbl_3_data_C8__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_104__fzgx_offset_0
}};
static u32 fn_3_8A90__fzgx_pool_lbl_3_data_178[(0x228-0x178)/4] = { /* fzgx-allow: A1 retail data bytes and bindings */
    FZGX_BE32_WORD(0x53656C65), FZGX_BE32_WORD(0x63746564), FZGX_BE32_WORD(0x20706172), FZGX_BE32_WORD(0x74732061),
    FZGX_BE32_WORD(0x6E642070), FZGX_BE32_WORD(0x696C6F74), FZGX_BE32_WORD(0x2E0A5361), FZGX_BE32_WORD(0x76652061),
    FZGX_BE32_WORD(0x6E642072), FZGX_BE32_WORD(0x65747572), FZGX_BE32_WORD(0x6E20746F), FZGX_BE32_WORD(0x0A746865),
    FZGX_BE32_WORD(0x20707265), FZGX_BE32_WORD(0x76696F75), FZGX_BE32_WORD(0x73207363), FZGX_BE32_WORD(0x7265656E),
    FZGX_BE32_WORD(0x2E204F4B), FZGX_BE32_WORD(0x3F000000), FZGX_BE32_WORD(0x8CBB5B82), FZGX_BE32_WORD(0xB082F15D),
    FZGX_BE32_WORD(0x8DDD5B82), FZGX_BE32_WORD(0xB482A25D), FZGX_BE32_WORD(0x82CC8370), FZGX_BE32_WORD(0x815B8363), /* fzgx-allow: A1 retail data bytes */
    FZGX_BE32_WORD(0x81418370), FZGX_BE32_WORD(0x8343838D), FZGX_BE32_WORD(0x83628367), FZGX_BE32_WORD(0x82C98C88), /* fzgx-allow: A1 retail data bytes */
    FZGX_BE32_WORD(0x92E882B5), FZGX_BE32_WORD(0x82DC82B7), FZGX_BE32_WORD(0x81420A83), FZGX_BE32_WORD(0x5A815B83), /* fzgx-allow: A1 retail data bytes */
    FZGX_BE32_WORD(0x7582B582), FZGX_BE32_WORD(0xC4914F82), FZGX_BE32_WORD(0xCC89E696), FZGX_BE32_WORD(0xCA82C996),
    FZGX_BE32_WORD(0xDF5B82E0), FZGX_BE32_WORD(0x82C75D82), FZGX_BE32_WORD(0xE882DC82), FZGX_BE32_WORD(0xB7814282),
    FZGX_BE32_WORD(0xE682EB82), FZGX_BE32_WORD(0xB582A282), FZGX_BE32_WORD(0xC582B782), FZGX_BE32_WORD(0xA93F0A00),
};
static union { struct { void *p_0[6]; } r; u32 w[6]; char *v[6]; } fzgx_pool_init_lbl_3_data_228 = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    &fn_3_8A90__fzgx_pool_lbl_3_data_178, &lbl_3_data_100, &lbl_3_data_100, &lbl_3_data_100,
    &lbl_3_data_100, &lbl_3_data_1C0
}};

static union { struct { void *p_0[6]; } r; u32 w[6]; char *v[6]; } fzgx_pool_init_lbl_3_data_2E4 = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    lbl_3_data_240__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_288__fzgx_offset_0
}};

static union { struct { void *p_0[6]; } r; u32 w[6]; char *v[6]; } fzgx_pool_init_lbl_3_data_35C = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    lbl_3_data_2FC__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_318__fzgx_offset_0
}};
#ifdef __MWERKS__
extern u8 lbl_3_data_374__fzgx_offset_0[];
extern u8 lbl_3_data_100__fzgx_offset_0[];
extern u8 lbl_3_data_3B4__fzgx_offset_0[];
extern u8 lbl_3_data_404__fzgx_offset_0[];
extern u8 lbl_3_data_420__fzgx_offset_0[];
extern u8 lbl_3_data_460__fzgx_offset_0[];
extern u8 lbl_3_data_554__fzgx_offset_0[];
extern u8 lbl_3_data_648__fzgx_offset_0[];
extern u8 lbl_3_data_684__fzgx_offset_0[];
extern u8 lbl_3_data_6B8__fzgx_offset_0[];
extern u8 lbl_3_data_6F0__fzgx_offset_0[];
extern u8 lbl_3_data_754__fzgx_offset_0[];
extern u8 lbl_3_data_784__fzgx_offset_0[];
extern u8 lbl_3_data_7D4__fzgx_offset_0[];
extern u8 lbl_3_data_818__fzgx_offset_0[];
extern u8 lbl_3_data_870__fzgx_offset_0[];
extern u8 lbl_3_data_8A0__fzgx_offset_0[];
extern u8 lbl_3_data_8F8__fzgx_offset_0[];
extern u8 lbl_3_data_93C__fzgx_offset_0[];
extern u8 lbl_3_data_974__fzgx_offset_0[];
extern u8 lbl_3_data_9D0__fzgx_offset_0[];
extern u8 lbl_3_data_A10__fzgx_offset_0[];
extern u8 lbl_3_data_A78__fzgx_offset_0[];
extern u8 lbl_3_data_A94__fzgx_offset_0[];
extern u8 lbl_3_data_AD8__fzgx_offset_0[];
extern u8 lbl_3_data_AF8__fzgx_offset_0[];
extern u8 lbl_3_data_B44__fzgx_offset_0[];
extern u8 lbl_3_data_BE8__fzgx_offset_0[];
extern u8 lbl_3_data_CA4__fzgx_offset_0[];
extern u8 lbl_3_data_CEC__fzgx_offset_0[];
extern u8 lbl_3_data_D50__fzgx_offset_0[];
extern u8 lbl_3_data_D70__fzgx_offset_0[];
extern u8 lbl_3_data_DC0__fzgx_offset_0[];
extern u8 lbl_3_data_DDC__fzgx_offset_0[];
extern u8 lbl_3_data_E10__fzgx_offset_0[];
extern u8 lbl_3_data_E14__fzgx_offset_0[];
extern u8 lbl_3_data_E34__fzgx_offset_0[];
extern u8 lbl_3_data_E38__fzgx_offset_0[];
#else
extern u8 lbl_3_data_374__fzgx_offset_0[] __asm__("lbl_3_data_374");
extern u8 lbl_3_data_100__fzgx_offset_0[] __asm__("lbl_3_data_100");
extern u8 lbl_3_data_3B4__fzgx_offset_0[] __asm__("lbl_3_data_3B4");
extern u8 lbl_3_data_404__fzgx_offset_0[] __asm__("lbl_3_data_404");
extern u8 lbl_3_data_420__fzgx_offset_0[] __asm__("lbl_3_data_420");
extern u8 lbl_3_data_460__fzgx_offset_0[] __asm__("lbl_3_data_460");
extern u8 lbl_3_data_554__fzgx_offset_0[] __asm__("lbl_3_data_554");
extern u8 lbl_3_data_648__fzgx_offset_0[] __asm__("lbl_3_data_648");
extern u8 lbl_3_data_684__fzgx_offset_0[] __asm__("lbl_3_data_684");
extern u8 lbl_3_data_6B8__fzgx_offset_0[] __asm__("lbl_3_data_6B8");
extern u8 lbl_3_data_6F0__fzgx_offset_0[] __asm__("lbl_3_data_6F0");
extern u8 lbl_3_data_754__fzgx_offset_0[] __asm__("lbl_3_data_754");
extern u8 lbl_3_data_784__fzgx_offset_0[] __asm__("lbl_3_data_784");
extern u8 lbl_3_data_7D4__fzgx_offset_0[] __asm__("lbl_3_data_7D4");
extern u8 lbl_3_data_818__fzgx_offset_0[] __asm__("lbl_3_data_818");
extern u8 lbl_3_data_870__fzgx_offset_0[] __asm__("lbl_3_data_870");
extern u8 lbl_3_data_8A0__fzgx_offset_0[] __asm__("lbl_3_data_8A0");
extern u8 lbl_3_data_8F8__fzgx_offset_0[] __asm__("lbl_3_data_8F8");
extern u8 lbl_3_data_93C__fzgx_offset_0[] __asm__("lbl_3_data_93C");
extern u8 lbl_3_data_974__fzgx_offset_0[] __asm__("lbl_3_data_974");
extern u8 lbl_3_data_9D0__fzgx_offset_0[] __asm__("lbl_3_data_9D0");
extern u8 lbl_3_data_A10__fzgx_offset_0[] __asm__("lbl_3_data_A10");
extern u8 lbl_3_data_A78__fzgx_offset_0[] __asm__("lbl_3_data_A78");
extern u8 lbl_3_data_A94__fzgx_offset_0[] __asm__("lbl_3_data_A94");
extern u8 lbl_3_data_AD8__fzgx_offset_0[] __asm__("lbl_3_data_AD8");
extern u8 lbl_3_data_AF8__fzgx_offset_0[] __asm__("lbl_3_data_AF8");
extern u8 lbl_3_data_B44__fzgx_offset_0[] __asm__("lbl_3_data_B44");
extern u8 lbl_3_data_BE8__fzgx_offset_0[] __asm__("lbl_3_data_BE8");
extern u8 lbl_3_data_CA4__fzgx_offset_0[] __asm__("lbl_3_data_CA4");
extern u8 lbl_3_data_CEC__fzgx_offset_0[] __asm__("lbl_3_data_CEC");
extern u8 lbl_3_data_D50__fzgx_offset_0[] __asm__("lbl_3_data_D50");
extern u8 lbl_3_data_D70__fzgx_offset_0[] __asm__("lbl_3_data_D70");
extern u8 lbl_3_data_DC0__fzgx_offset_0[] __asm__("lbl_3_data_DC0");
extern u8 lbl_3_data_DDC__fzgx_offset_0[] __asm__("lbl_3_data_DDC");
extern u8 lbl_3_data_E10__fzgx_offset_0[] __asm__("lbl_3_data_E10");
extern u8 lbl_3_data_E14__fzgx_offset_0[] __asm__("lbl_3_data_E14");
extern u8 lbl_3_data_E34__fzgx_offset_0[] __asm__("lbl_3_data_E34");
extern u8 lbl_3_data_E38__fzgx_offset_0[] __asm__("lbl_3_data_E38");
#endif
static union { struct { u32 w_0[30]; void *p_78[6]; u32 w_90[17]; void *p_D4[6]; u32 w_EC[116]; void *p_2BC[6]; u32 w_2D4[22]; void *p_32C[6]; u32 w_344[33]; void *p_3C8[6]; u32 w_3E0[26]; void *p_448[6]; u32 w_460[33]; void *p_4E4[6]; u32 w_4FC[28]; void *p_56C[6]; u32 w_584[11]; void *p_5B0[6]; u32 w_5C8[31]; void *p_644[6]; u32 w_65C[36]; void *p_6EC[6]; u32 w_704[18]; void *p_74C[6]; u32 w_764[21]; void *p_7B8[6]; u32 w_7D0[82]; void *p_918[6]; u32 w_930[37]; void *p_9C4[6]; u32 w_9DC[22]; void *p_A34[6]; u32 w_A4C[14]; void *p_A84[6]; u32 w_A9C[3]; void *p_AA8[6]; u32 w_AC0[3]; void *p_ACC[6]; u32 w_AE4[10]; } r; u32 w[707]; u32 v[(0xE80-0x374)/4]; } fzgx_pool_init_lbl_3_data_374 = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    0x54686572, 0x65206172, 0x65202564, 0x20667265, 0x6520626C, 0x6F636B73, 0x206F6620, 0x73706163,
    0x650A6F6E, 0x20746865, 0x204D656D, 0x6F727920, 0x43617264, 0x20696E20, 0x534C4F54, 0x2E000000,
    0x534C4F54, 0x82CC8381, 0x8382838A, 0x815B834A, 0x815B8368, 0x82CD0A25, 0x64837583, 0x8D836283,  /* fzgx-allow: A1 retail data bytes */
    0x4E82CC8B, 0xF35B82A0, 0x5D82AB82, 0xAA82A082, 0xE882DC82, 0xB7000000, lbl_3_data_374__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0,
    lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_3B4__fzgx_offset_0, 0x47617261, 0x67652044, 0x61746120, 0x77617320,
    0x6E6F7420, 0x73617665, 0x642E0000, 0x834B838C, 0x815B8357, 0x8366815B, 0x835E82CD, 0x835A815B,  /* fzgx-allow: A1 retail data bytes */
    0x837582B3, 0x82EA82DC, 0x82B982F1, 0x82C582B5, 0x82BD0000, lbl_3_data_404__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0,
    lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_420__fzgx_offset_0, 0x54686572, 0x65206973, 0x206E6F74, 0x20656E6F, 0x75676820,
    0x66726565, 0x20737061, 0x6365206F, 0x6E207468, 0x65204D65, 0x6D6F7279, 0x20436172, 0x6420696E,
    0x20534C4F, 0x542E0A54, 0x6F207361, 0x76652046, 0x2D5A4552, 0x4F204758, 0x20476172, 0x61676520,
    0x44617461, 0x2C20796F, 0x75206E65, 0x65642061, 0x74206C65, 0x61737420, 0x31206672, 0x65652066,
    0x696C6520, 0x616E640A, 0x31382066, 0x72656520, 0x626C6F63, 0x6B732E20, 0x28546F20, 0x6D616E61,
    0x67652066, 0x696C6573, 0x206F6E20, 0x74686520, 0x4D656D6F, 0x72792043, 0x6172642C, 0x20706C65,
    0x61736520, 0x676F2074, 0x6F0A7468, 0x65204E69, 0x6E74656E, 0x646F2047, 0x616D6543, 0x75626520,
    0x4D656D6F, 0x72792043, 0x61726420, 0x6D616E61, 0x67656D65, 0x6E742073, 0x63726565, 0x6E2E2900,
    0x534C4F54, 0x82CC8381, 0x8382838A, 0x815B834A, 0x815B8368, 0x82C982CD, 0x8BF382AB, 0x976597CA,  /* fzgx-allow: A1 retail data bytes */
    0x82AA82C8, 0x82A282A9, 0x81418374, 0x83408343, 0x838B9094, 0x82CC90A7, 0x8CC082F0, 0xA897A82,  /* fzgx-allow: A1 retail data bytes */
    0xA682C482, 0xB582DC82, 0xA282DC82, 0xB7814283, 0x5A815B83, 0x7582B782, 0xE982C982, 0xCD8FAD82,
    0xC882AD82, 0xC682E083, 0x74834083, 0x43838B31, 0x82C282C6, 0xA313883, 0x75838D83, 0x62834E95,
    0x4B977682, 0xC582B781, 0x42288381, 0x8382838A, 0x815B834A, 0x815B8368, 0x82CC93E0, 0x976582F0,  /* fzgx-allow: A1 retail data bytes */
    0x90AE979D, 0x82B782E9, 0x82C982CD, 0x81410A96, 0x7B91CC82, 0xCC838183, 0x82838A81, 0x5B834A81,  /* fzgx-allow: A1 retail data bytes */
    0x5B836889, 0xE696CA82, 0xC58D7382, 0xC882C182, 0xC482AD82, 0xBE82B382, 0xA2290000, lbl_3_data_460__fzgx_offset_0,
    lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_554__fzgx_offset_0, 0x54686520, 0x4D656D6F, 0x72792043,
    0x61726420, 0x696E2053, 0x4C4F540A, 0x69732063, 0x6F727275, 0x70746564, 0x20616E64, 0x2063616E,
    0x6E6F7420, 0x62652075, 0x7365642E, 0x0, 0x83478393, 0x8352815B, 0x836882AA, 0x82A882A9,
    0x82B582A2, 0x82C582B7, 0x82E60000, lbl_3_data_648__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0,
    lbl_3_data_684__fzgx_offset_0, 0x54686520, 0x4D656D6F, 0x72792043, 0x61726420, 0x696E2053, 0x4C4F540A, 0x69732064,
    0x616D6167, 0x65642061, 0x6E642063, 0x616E6E6F, 0x74206265, 0x20757365, 0x642E0000, 0x534C4F54,
    0x82CC8381, 0x8382838A, 0x815B834A, 0x815B8368, 0x82CD8141, 0x8366815B, 0x835E82AA, 0xA82B182,  /* fzgx-allow: A1 retail data bytes */
    0xED82EA82, 0xC482A282, 0xE982CC82, 0xC58E675B, 0x82B55D97, 0x705B82E6, 0x82A45D82, 0xC582AB82,
    0xDC82B982, 0xF1814200, lbl_3_data_6B8__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_6F0__fzgx_offset_0,
    0x506C6561, 0x73652069, 0x6E736572, 0x74206120, 0x66756E63, 0x74696F6E, 0x616C204D, 0x656D6F72,
    0x79204361, 0x72642069, 0x6E20534C, 0x4F542E00, 0x534C4F54, 0x82C98E67, 0x5B82B55D, 0x97705B82,
    0xE682A45D, 0x82B782E9, 0x83818382, 0x838A815B, 0x834A815B, 0x836882F0, 0x82B382B5, 0x82C482AD,
    0x82BE82B3, 0x82A20000, lbl_3_data_754__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_784__fzgx_offset_0,
    0x54686520, 0x64657669, 0x63652069, 0x6E20534C, 0x4F542069, 0x73206E6F, 0x74207375, 0x70706F72,
    0x7465642E, 0xA506C65, 0x61736520, 0x696E7365, 0x72742061, 0x204D656D, 0x6F727920, 0x43617264,
    0x2E000000, 0x534C4F54, 0x82C982CD, 0x83818382, 0x838A815B, 0x834A815B, 0x836888C8, 0x5B82A25D,
    0x8A4F5B82, 0xAA82A25D, 0x82CC82E0, 0x82CC82AA, 0xA82B382, 0xB382C182, 0xC482A282, 0xDC82B781,
    0x42000000, lbl_3_data_7D4__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_818__fzgx_offset_0, 0x506C6561,
    0x73652073, 0x656C6563, 0x74207468, 0x65204D65, 0x6D6F7279, 0x20436172, 0x6420536C, 0x6F742074,
    0x6F206265, 0x20757365, 0x642E0000, 0x8E675B82, 0xB55D9770, 0x5B82E682, 0xA45D82B7, 0x82E98381,
    0x8382838A, 0x815B834A, 0x815B8368, 0x8358838D, 0x83628367, 0x82F00A91, 0x495B82A6, 0x82E75D82,  /* fzgx-allow: A1 retail data bytes */
    0xF182C582, 0xAD82BE82, 0xB382A200, lbl_3_data_870__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0,
    lbl_3_data_8A0__fzgx_offset_0, 0x839F8163, 0x436F6E74, 0x696E7565, 0x20776974, 0x686F7574, 0x20736176, 0x696E670A,
    0x83B28163, 0x54727920, 0x61676169, 0x6E000000, lbl_3_data_8F8__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0,
    lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, 0x47617261, 0x67652044, 0x61746120, 0x63616E6E, 0x6F742062, 0x65207361,
    0x7665642E, 0xA436F6E, 0x74696E75, 0x65207769, 0x74686F75, 0x74207361, 0x76696E67, 0x3F000000,
    0x82B182CC, 0x82DC82DC, 0x82C582CD, 0x8141834B, 0x838C815B, 0x83578366, 0x815B835E, 0x82F00A83,  /* fzgx-allow: A1 retail data bytes */
    0x5A815B83, 0x7582C582, 0xAB82DC82, 0xB982F182, 0xAA82E682, 0xEB82B582, 0xA282C582, 0xB782A93F,
    0x0, lbl_3_data_93C__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_974__fzgx_offset_0, 0x4E6F204D,
    0x656D6F72, 0x79204361, 0x72642077, 0x61732064, 0x65746563, 0x7465642E, 0xA476172, 0x61676520,
    0x44617461, 0x20636F75, 0x6C64206E, 0x6F742062, 0x65206C6F, 0x61646564, 0x2E000000, 0x83818382,
    0x838A815B, 0x834A815B, 0x836882AA, 0x8CA95B82, 0xDD5D82C2, 0x82A982E8, 0x82DC82B9, 0x82F18142,
    0xA834B83, 0x8C815B83, 0x57836681, 0x5B835E82, 0xF0838D81, 0x5B836882, 0xC582AB82, 0xDC82B982,
    0xF182C582, 0xB582BD81, 0x42000000, lbl_3_data_9D0__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0,
    lbl_3_data_A10__fzgx_offset_0, 0x47617261, 0x67652044, 0x61746120, 0x77617320, 0x6E6F7420, 0x6C6F6164, 0x65642E00,
    0x834B838C, 0x815B8357, 0x8366815B, 0x835E82CD, 0x838D815B, 0x836882B3, 0x82EA82DC, 0x82B982F1,  /* fzgx-allow: A1 retail data bytes */
    0x82C582B5, 0x82BD8142, 0x0, lbl_3_data_A78__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0,
    lbl_3_data_A94__fzgx_offset_0, 0x47617261, 0x67652044, 0x61746120, 0x77617320, 0x6E6F7420, 0x63726561, 0x7465642E,
    0x0, 0x834B838C, 0x815B8357, 0x8366815B, 0x835E82CD, 0x8DEC5B82, 0xB382AD5D, 0x90AC5B82,  /* fzgx-allow: A1 retail data bytes */
    0xB982A25D, 0x82B382EA, 0x82DC82B9, 0x82F182C5, 0x82B582BD, 0x81420000, lbl_3_data_AD8__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0,  /* fzgx-allow: A1 retail data bytes */
    lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_AF8__fzgx_offset_0, 0x54686572, 0x65206973, 0x206E6F20, 0x47617261,
    0x67652044, 0x61746120, 0x6F6E2074, 0x6865204D, 0x656D6F72, 0x790A4361, 0x72642069, 0x6E20534C,
    0x4F542E20, 0x576F756C, 0x6420796F, 0x75206C69, 0x6B652074, 0x6F206372, 0x65617465, 0xA476172,
    0x61676520, 0x44617461, 0x206F6E20, 0x74686520, 0x4D656D6F, 0x72792043, 0x61726420, 0x696E2053,
    0x4C4F543F, 0xA283120, 0x66726565, 0x2066696C, 0x6520616E, 0x64203138, 0x20667265, 0x6520626C,
    0x6F636B73, 0x20617265, 0x20726571, 0x75697265, 0x642E2900, 0x534C4F54, 0x82CC8381, 0x8382838A,
    0x815B834A, 0x815B8368, 0x82C982CD, 0x834B838C, 0x815B8357, 0x8366815B, 0x835E82AA, 0xA82A082,  /* fzgx-allow: A1 retail data bytes */
    0xE882DC82, 0xB982F181, 0x42534C4F, 0x5482CC83, 0x81838283, 0x8A815B83, 0x4A815B83, 0x6882C90A,
    0x834B838C, 0x815B8357, 0x8366815B, 0x835E82F0, 0x8DEC5B82, 0xB382AD5D, 0x90AC5B82, 0xB982A25D,  /* fzgx-allow: A1 retail data bytes */
    0x82B582C4, 0x82E082E6, 0x82EB82B5, 0x82A282C5, 0x82B782A9, 0x3F0A2831, 0x38837583, 0x8D836283,
    0x4E8E675B, 0x82B55D97, 0x705B82E6, 0x82A45D82, 0xB582DC82, 0xB7290000, lbl_3_data_B44__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0,
    lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_BE8__fzgx_offset_0, 0x4F6E6365, 0x20796F75, 0x27726520, 0x72656164,
    0x792C2070, 0x72657373, 0x20746865, 0x20839F20, 0x42757474, 0x6F6E2E0A, 0x50726573, 0x73207468,
    0x652083A0, 0x20427574, 0x746F6E20, 0x746F2063, 0x616E6365, 0x6C2E0000, 0x8F805B82, 0xB682E35D,
    0x94F55B82, 0xF182D15D, 0x82AA82C5, 0x82AB82BD, 0x82E7839F, 0x82F0899F, 0x5B82A85D, 0x82B582C4,
    0x82AD82BE, 0x82B382A2, 0x81420A83, 0xA082C583, 0x4C838383, 0x93835A83, 0x8B82B582, 0xDC82B781,  /* fzgx-allow: A1 retail data bytes */
    0x42000000, lbl_3_data_CA4__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_CEC__fzgx_offset_0, 0x43616E63,
    0x656C204D, 0x656D6F72, 0x79204361, 0x7264206F, 0x70657261, 0x74696F6E, 0x732E0000, 0x83818382,
    0x838A815B, 0x834A815B, 0x836882CC, 0x8DEC5B82, 0xB382AC5D, 0x8BC65B82, 0xE582A45D, 0x82F0834C,
    0x83838393, 0x835A838B, 0x82B582DC, 0x82B582BD, 0x81420000, lbl_3_data_D50__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0,  /* fzgx-allow: A1 retail data bytes */
    lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_D70__fzgx_offset_0, 0x506C6561, 0x73652050, 0x72657373, 0x20746865, 0x20839F20,
    0x42757474, 0x6F6E2E00, 0x839F82F0, 0x899F5B82, 0xA85D82B5, 0x82C482AD, 0x82BE82B3, 0x82A28142,
    0x0, lbl_3_data_DC0__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_DDC__fzgx_offset_0, 0x59455300,
    0x82CD82A2, 0x0, lbl_3_data_E10__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_E14__fzgx_offset_0,
    0x4E4F0000, 0x82A282A2, 0x82A60000, lbl_3_data_E34__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0,
    lbl_3_data_E38__fzgx_offset_0, 0x536C6F74, 0x20410000, 0x8358838D, 0x83628367, 0x41000000, 0x536C6F74, 0x20420000,
    0x8358838D, 0x83628367, 0x42000000
}};
#define lbl_3_data_374 fzgx_pool_init_lbl_3_data_374.v
static union { struct { void *p_0[12]; u32 w_30[6]; } r; u32 w[18]; char *v[3][6]; } fzgx_pool_init_lbl_3_data_E80 = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    lbl_3_data_E58__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_E60__fzgx_offset_0, lbl_3_data_E6C__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0,
    lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_E74__fzgx_offset_0, 0x436C6561, 0x72696E67, 0x20726567, 0x69737472,
    0x6174696F, 0x6E2E204F
}};
static union { struct { u32 w_0[14]; void *p_38[6]; u32 w_50[135]; void *p_26C[10]; u32 w_294[1]; void *p_298[1]; u32 w_29C[59]; void *p_388[3]; u32 w_394[8]; void *p_3B4[3]; u32 w_3C0[8]; void *p_3E0[3]; u32 w_3EC[8]; void *p_40C[3]; u32 w_418[8]; void *p_438[3]; u32 w_444[8]; void *p_464[3]; u32 w_470[8]; void *p_490[3]; u32 w_49C[8]; void *p_4BC[3]; u32 w_4C8[8]; void *p_4E8[3]; u32 w_4F4[8]; void *p_514[3]; u32 w_520[8]; void *p_540[3]; u32 w_54C[8]; void *p_56C[3]; u32 w_578[8]; void *p_598[3]; u32 w_5A4[8]; void *p_5C4[3]; u32 w_5D0[8]; void *p_5F0[3]; u32 w_5FC[8]; void *p_61C[3]; u32 w_628[8]; void *p_648[3]; u32 w_654[8]; void *p_674[3]; u32 w_680[8]; void *p_6A0[3]; u32 w_6AC[8]; void *p_6CC[3]; u32 w_6D8[8]; void *p_6F8[3]; } r; u32 w[449]; u32 v[(0x15CC-0xEC8)/4]; } fzgx_pool_init_lbl_3_data_EC8 = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    0x4B3F0000, 0x936F5B82, 0xC682A45D, 0x985E5B82, 0xEB82AD5D, 0x82F0834E, 0x838A8341, 0x82B582DC,
    0x82B78142, 0xA82E682, 0xEB82B582, 0xA282C582, 0xB782A93F, 0x0, lbl_3_data_EB0__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0,
    lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_ECC__fzgx_offset_0, 0x1000021, 0x1000041, 0x1000081, 0x1000101,
    0x1000011, 0x1000011, 0x1000101, 0x1000081, 0x1000041, 0x1000021, 0x1000011, 0x1000011,
    0x1000041, 0x1000041, 0x1000101, 0x1000101, 0x1000101, 0xFFFFFFFF, 0x1000011, 0x1000011,
    0x1000011, 0x1000021, 0x1000021, 0x1000021, 0x1000021, 0x1000041, 0x1000041, 0x1000081,
    0x1000081, 0x1000101, 0x1000101, 0x1000101, 0x1000041, 0x1000041, 0xFFFFFFFF, 0x1000021,
    0x1000021, 0x1000081, 0x1000101, 0x1000041, 0x1000011, 0x1000011, 0x1000041, 0x1000081,
    0x1000101, 0x1000021, 0x1000081, 0x1000101, 0x1000011, 0x1000021, 0x1000101, 0x1000081,
    0x1000041, 0x1000041, 0xFFFFFFFF, 0x100002F, 0x100001F, 0x100004F, 0x100001F, 0x100002F,
    0x100001F, 0x100004F, 0x100002F, 0xFFFFFFFF, 0x100002F, 0x100010F, 0x100002F, 0x100001F,
    0x100004F, 0x100008F, 0x100008F, 0x100001F, 0xFFFFFFFF, 0x100008F, 0x100010F, 0x100001F,
    0x100010F, 0x100008F, 0x100002F, 0x100010F, 0x100001F, 0xFFFFFFFF, 0x100004F, 0x100004F,
    0x100001F, 0x100010F, 0x100008F, 0x100001F, 0x100002F, 0x100004F, 0xFFFFFFFF, 0x100010F,
    0x100001F, 0x100002F, 0x100008F, 0x100008F, 0x100010F, 0x100001F, 0x100002F, 0xFFFFFFFF,
    0x1000011, 0x1000081, 0x1000101, 0x1000081, 0x1000011, 0x1000041, 0x1000021, 0x1000011,
    0x1000081, 0x1000101, 0x1000081, 0x1000101, 0x1000011, 0x1000021, 0x1000011, 0x1000021,
    0x1000011, 0xFFFFFFFF, 0x1000021, 0x1000021, 0x1000021, 0x1000041, 0x1000021, 0x1000021,
    0x1000021, 0x1000041, 0x1000011, 0x1000011, 0x1000081, 0x1000101, 0x1000081, 0x1000101,
    0x1000081, 0x1000101, 0xFFFFFFFF, lbl_3_data_F18__fzgx_offset_0, lbl_3_data_F60__fzgx_offset_0, lbl_3_data_FA4__fzgx_offset_0, lbl_3_data_FF4__fzgx_offset_0, lbl_3_data_1018__fzgx_offset_0,
    lbl_3_data_103C__fzgx_offset_0, lbl_3_data_1060__fzgx_offset_0, lbl_3_data_1084__fzgx_offset_0, lbl_3_data_10A8__fzgx_offset_0, lbl_3_data_10F0__fzgx_offset_0, 0xA, lbl_3_data_1134__fzgx_offset_0, 0x76656869,
    0x636C652F, 0x76656869, 0x636C655F, 0x73656C2E, 0x6172632E, 0x6C7A0000, 0x76656869, 0x636C655F,
    0x70617274, 0x732F7061, 0x7274735F, 0x616C6C2E, 0x6172632E, 0x6C7A0000, 0x25732F73, 0x656C7374,
    0x25303264, 0x2E74706C, 0x2E6C7A00, 0x73746167, 0x65000000, 0x25732F73, 0x656C7374, 0x25303264,
    0x2E676D61, 0x2E6C7A00, 0x10000, 0xFFFFFFFF, 0xFFFFFFFF, 0x63757374, 0x6F6D697A, 0x652E6300,
    0x44726177, 0x4F726453, 0x79730000, 0x53746172, 0x74204375, 0x73746F6D, 0x697A6520, 0x3A202564,
    0xA000000, 0x4C696768, 0x744D6169, 0x6E000000, 0x456E6420, 0x20204375, 0x73746F6D, 0x697A6520,
    0x3A202564, 0xA000000, 0x534D445F, 0x43555354, 0x5F544F50, 0x0, 0x0, 0x0,
    0x0, 0x0, fn_1_12B4__fzgx_offset_0, fn_1_12FC__fzgx_offset_0, fn_1_1300__fzgx_offset_0, 0x534D445F, 0x43555354, 0x5F4D454E,
    0x55000000, 0x0, 0x0, 0x0, 0x0, fn_3_3E58__fzgx_offset_0, fn_3_3F20__fzgx_offset_0, fn_3_41B0__fzgx_offset_0,
    0x534D445F, 0x43555354, 0x5F4D454D, 0x43415244, 0x5F534156, 0x45000000, 0x0, 0x0,
    fn_3_368C__fzgx_offset_0, fn_3_381C__fzgx_offset_0, fn_3_39F0__fzgx_offset_0, 0x534D445F, 0x43555354, 0x5F4D454D, 0x43415244, 0x5F4C4F41,
    0x44000000, 0x0, 0x0, fn_3_14E4__fzgx_offset_0, fn_3_15A0__fzgx_offset_0, fn_3_33A0__fzgx_offset_0, 0x534D445F, 0x43555354,
    0x5F474152, 0x41474500, 0x0, 0x0, 0x0, 0x0, fn_3_4F08__fzgx_offset_0, fn_3_5500__fzgx_offset_0,
    fn_3_5B9C__fzgx_offset_0, 0x534D445F, 0x43555354, 0x5F465A43, 0x41525F53, 0x454C0000, 0x0, 0x0,
    0x0, fn_3_4380__fzgx_offset_0, fn_3_48E0__fzgx_offset_0, fn_3_4BEC__fzgx_offset_0, 0x534D445F, 0x43555354, 0x5F474152, 0x4147455F,
    0x4D454E55, 0x0, 0x0, 0x0, fn_3_5C4C__fzgx_offset_0, fn_3_5C8C__fzgx_offset_0, fn_3_5CBC__fzgx_offset_0, 0x534D445F,
    0x43555354, 0x5F454D42, 0x5F544F50, 0x4D454E55, 0x0, 0x0, 0x0, fn_3_1304C__fzgx_offset_0,
    fn_3_13050__fzgx_offset_0, fn_3_13054__fzgx_offset_0, 0x534D445F, 0x43555354, 0x5F454D42, 0x5F4D454E, 0x55000000, 0x0,
    0x0, 0x0, fn_3_13058__fzgx_offset_0, fn_3_1305C__fzgx_offset_0, fn_3_13060__fzgx_offset_0, 0x534D445F, 0x43555354, 0x5F454D42,
    0x5F4D414B, 0x45520000, 0x0, 0x0, 0x0, fn_3_130C8__fzgx_offset_0, fn_3_1349C__fzgx_offset_0, fn_3_1338C__fzgx_offset_0,
    0x534D445F, 0x43555354, 0x5F454D42, 0x5F50524F, 0x0, 0x0, 0x0, 0x0,
    fn_3_13064__fzgx_offset_0, fn_3_13068__fzgx_offset_0, fn_3_1306C__fzgx_offset_0, 0x534D445F, 0x43555354, 0x5F454D42, 0x5F4D454D, 0x0,
    0x0, 0x0, 0x0, fn_3_13070__fzgx_offset_0, fn_3_13074__fzgx_offset_0, fn_3_13078__fzgx_offset_0, 0x534D445F, 0x43555354,
    0x5F53484F, 0x505F4D45, 0x4E550000, 0x0, 0x0, 0x0, fn_3_7038__fzgx_offset_0, fn_3_7594__fzgx_offset_0,
    fn_3_7688__fzgx_offset_0, 0x534D445F, 0x43555354, 0x5F504153, 0x54450000, 0x0, 0x0, 0x0,
    0x0, fn_3_11FF0__fzgx_offset_0, fn_3_12910__fzgx_offset_0, fn_3_12B14__fzgx_offset_0, 0x534D445F, 0x43555354, 0x5F4D4143, 0x48494E45,
    0x5F4E414D, 0x45000000, 0x0, 0x0, fn_3_7770__fzgx_offset_0, fn_3_77B0__fzgx_offset_0, fn_3_7864__fzgx_offset_0, 0x534D445F,
    0x43555354, 0x5F50494C, 0x4F545F53, 0x454C0000, 0x0, 0x0, 0x0, fn_3_7868__fzgx_offset_0,
    fn_3_786C__fzgx_offset_0, fn_3_7870__fzgx_offset_0, 0x534D445F, 0x43555354, 0x5F504152, 0x54535F43, 0x55535400, 0x0,
    0x0, 0x0, fn_3_7E5C__fzgx_offset_0, fn_3_8A90__fzgx_offset_0, fn_3_9710__fzgx_offset_0, 0x534D445F, 0x43555354, 0x5F434F4C,
    0x43485F4D, 0x454E5500, 0x0, 0x0, 0x0, fn_3_990C__fzgx_offset_0, fn_3_A12C__fzgx_offset_0, fn_3_ACF4__fzgx_offset_0,
    0x534D445F, 0x43555354, 0x5F434152, 0x5F53484F, 0x505F4D45, 0x4E550000, 0x0, 0x0,
    fn_3_AE74__fzgx_offset_0, fn_3_B5FC__fzgx_offset_0, fn_3_B6E4__fzgx_offset_0, 0x534D445F, 0x43555354, 0x5F53484F, 0x505F544F, 0x50000000,
    0x0, 0x0, 0x0, fn_3_61B8__fzgx_offset_0, fn_3_6270__fzgx_offset_0, fn_3_6540__fzgx_offset_0, 0x534D445F, 0x43555354,
    0x5F495445, 0x4D5F5348, 0x4F500000, 0x0, 0x0, 0x0, fn_3_680C__fzgx_offset_0, fn_3_6D2C__fzgx_offset_0,
    fn_3_6E14__fzgx_offset_0
}};
static union { char v[8]; u32 w[2]; } fzgx_pool_init_lbl_3_data_15CC = {"SLOT"};
#define fzgx_customize_data_prefix fzgx_pool_init_fzgx_customize_data_prefix.v
#define fzgx_customize_data_tail fzgx_pool_init_fzgx_customize_data_tail.v
#define lbl_3_data_160 fzgx_pool_init_lbl_3_data_160.v
#define lbl_3_data_2E4 fzgx_pool_init_lbl_3_data_2E4.v
#define lbl_3_data_35C fzgx_pool_init_lbl_3_data_35C.v
#define lbl_3_data_E80 fzgx_pool_init_lbl_3_data_E80.v
#define lbl_3_data_EC8 fzgx_pool_init_lbl_3_data_EC8.v
#define lbl_3_data_15CC fzgx_pool_init_lbl_3_data_15CC.v
#define lbl_3_data_228 fzgx_pool_init_lbl_3_data_228.v
#define fn_3_8A90_saves ((fn_3_8A90_Save *)&lbl_3_bss_140)
extern int fn_3_B30(struct Fn3AF8Arg *);
extern void fn_3_BFC(char *, void *, const char *, const char *);
extern void fn_3_E64(u8 *);
extern s16 fn_3_83CC(void);
extern void fn_3_B984(void *, void *);
extern void fn_1_FE5C4(s16, uptr, uptr, u8);
extern u32 lbl_3_bss_7EC04;
extern void fn_1_A2D84(u32);
extern void fn_1_1280(u32);
extern void fn_1_FDFF4(void);
extern void fn_1_53BD8(void *, f32, f32, f32, f32, f32);
extern u32 fn_1_4AEC0(u32);
extern void fn_1_4AEB4(f32);
extern void fn_1_49410(void);
extern void fn_1_4955C(f32, f32);
extern void fn_1_4954C(f32);
extern void fn_1_495C8(u8);
extern void fn_1_496FC(f32, f32);
extern void fn_1_4966C(f32, f32);
extern void fn_1_495B0(u32);
extern void fn_1_49590(f32);
extern void fn_1_4A0D8(const char *);
extern int fn_1_4C10(void);
extern void fn_1_DCED0(void *);
extern s32 memcmp(uptr, uptr, u32);
extern void fn_1_4A00(s32, u8, void *); /* The TU's .rodata objects, in retail order. */

static const f32 fn_3_8A90__lbl_3_rodata_0__fzgx_offset_4[1] = { 320.0f };
static const f32 fn_3_8A90__lbl_3_rodata_0__fzgx_offset_8[1] = { 240.0f };

static const f32 fn_3_8A90__lbl_3_rodata_0__fzgx_offset_14[1] = { 0.5f };

static const f32 fn_3_8A90__lbl_3_rodata_44__fzgx_offset_0[1] = { 0.0f };
static const Sig_fn_1_53BD8_Fn153BD8Color fn_3_8A90__lbl_3_rodata_44__fzgx_offset_4 = { 0xFF, 0xFF, 0xFF, 0xFF };
static const f32 fn_3_8A90__lbl_3_rodata_44__fzgx_offset_8[1] = { 500.0f };
static const f32 fn_3_8A90__lbl_3_rodata_44__fzgx_offset_C[1] = { 300.0f };
static const f32 fn_3_8A90__lbl_3_rodata_44__fzgx_offset_10[1] = { 0.1f };

static const f32 fn_3_8A90__lbl_3_rodata_44__fzgx_offset_18[1] = { 1.5f };
static const f32 fn_3_8A90__lbl_3_rodata_44__fzgx_offset_1C[1] = { -1.0f };
static const f32 fn_3_8A90__lbl_3_rodata_44__fzgx_offset_20[1] = { 8.0f };
static const f32 fn_3_8A90__lbl_3_rodata_44__fzgx_offset_24[1] = { 4.0f };

static const f32 fn_3_8A90__lbl_3_rodata_44__fzgx_offset_2C[1] = { 0.09f };

static const f32 fn_3_8A90__lbl_3_rodata_44__fzgx_offset_38[1] = { 0.75f };

static const f32 fn_3_8A90__lbl_3_rodata_44__fzgx_offset_98[1] = { 220.0f };
#define fn_3_8A90__lbl_3_rodata_0__fzgx_offset_4 fn_3_8A90__lbl_3_rodata_0__fzgx_offset_4[0]
#define fn_3_8A90__lbl_3_rodata_0__fzgx_offset_8 fn_3_8A90__lbl_3_rodata_0__fzgx_offset_8[0]
#define fn_3_8A90__lbl_3_rodata_0__fzgx_offset_14 fn_3_8A90__lbl_3_rodata_0__fzgx_offset_14[0]
#define fn_3_8A90__lbl_3_rodata_44__fzgx_offset_0 fn_3_8A90__lbl_3_rodata_44__fzgx_offset_0[0]
#define fn_3_8A90__lbl_3_rodata_44__fzgx_offset_8 fn_3_8A90__lbl_3_rodata_44__fzgx_offset_8[0]
#define fn_3_8A90__lbl_3_rodata_44__fzgx_offset_C fn_3_8A90__lbl_3_rodata_44__fzgx_offset_C[0]
#define fn_3_8A90__lbl_3_rodata_44__fzgx_offset_10 fn_3_8A90__lbl_3_rodata_44__fzgx_offset_10[0]
#define fn_3_8A90__lbl_3_rodata_44__fzgx_offset_18 fn_3_8A90__lbl_3_rodata_44__fzgx_offset_18[0]
#define fn_3_8A90__lbl_3_rodata_44__fzgx_offset_1C fn_3_8A90__lbl_3_rodata_44__fzgx_offset_1C[0]
#define fn_3_8A90__lbl_3_rodata_44__fzgx_offset_20 fn_3_8A90__lbl_3_rodata_44__fzgx_offset_20[0]
#define fn_3_8A90__lbl_3_rodata_44__fzgx_offset_24 fn_3_8A90__lbl_3_rodata_44__fzgx_offset_24[0]
#define fn_3_8A90__lbl_3_rodata_44__fzgx_offset_2C fn_3_8A90__lbl_3_rodata_44__fzgx_offset_2C[0]
#define fn_3_8A90__lbl_3_rodata_44__fzgx_offset_38 fn_3_8A90__lbl_3_rodata_44__fzgx_offset_38[0]
#define fn_3_8A90__lbl_3_rodata_44__fzgx_offset_98 fn_3_8A90__lbl_3_rodata_44__fzgx_offset_98[0]
#ifdef __MWERKS__
static s32 fn_3_8A90__lbl_3_bss_0;
#else
FZGX_OWNER(lbl_3_bss_0);
#define fn_3_8A90__lbl_3_bss_0 (*(s32 *)(lbl_3_bss_0__fzgx_owner + 0x0))
#endif
static u8 fn_3_8A90__fzgx_pool_lbl_3_bss_4[0x16];
#ifdef __MWERKS__
static u8 fn_3_8A90__lbl_3_bss_18__fzgx_offset_2;
static u8 fn_3_8A90__lbl_3_bss_18__fzgx_offset_3;
static u8 fn_3_8A90__lbl_3_bss_18__fzgx_offset_4;
#else
FZGX_OWNER(lbl_3_bss_18);
#define fn_3_8A90__lbl_3_bss_18__fzgx_offset_2 (*(u8 *)(lbl_3_bss_18__fzgx_owner + 0x2))
#define fn_3_8A90__lbl_3_bss_18__fzgx_offset_3 (*(u8 *)(lbl_3_bss_18__fzgx_owner + 0x3))
#define fn_3_8A90__lbl_3_bss_18__fzgx_offset_4 (*(u8 *)(lbl_3_bss_18__fzgx_owner + 0x4))
#endif
#ifdef __MWERKS__
static fn_3_8A90_CustomizePanel fn_3_8A90__lbl_3_bss_20;
static fn_3_8A90_State fn_3_8A90__lbl_3_bss_F0;
#else
FZGX_OWNER(lbl_3_bss_20);
#define fn_3_8A90__lbl_3_bss_20 (*(fn_3_8A90_CustomizePanel *)(lbl_3_bss_20__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_F0);
#define fn_3_8A90__lbl_3_bss_F0 (*(fn_3_8A90_State *)(lbl_3_bss_F0__fzgx_owner + 0x0))
#endif
static u8 fn_3_8A90__fzgx_pool_lbl_3_bss_118[0x8];
#ifdef __MWERKS__
static s32 fn_3_8A90__lbl_3_bss_120;
#else
FZGX_OWNER(lbl_3_bss_120);
#define fn_3_8A90__lbl_3_bss_120 (*(s32 *)(lbl_3_bss_120__fzgx_owner + 0x0))
#endif
static u8 fn_3_8A90__fzgx_pool_lbl_3_bss_124[0x1C];
static u8 fn_3_8A90__fzgx_pool_fzgx_space_140[0x20700]; /* lbl_3_bss_140 (global, addressed by name) */
static u8 fn_3_8A90__fzgx_pool_lbl_3_bss_20840[0x10];
#ifdef __MWERKS__
static uptr fn_3_8A90__lbl_3_bss_20850;
#else
FZGX_OWNER(lbl_3_bss_20850);
#define fn_3_8A90__lbl_3_bss_20850 (*(uptr *)(lbl_3_bss_20850__fzgx_owner + 0x0))
#endif
static u8 fn_3_8A90__fzgx_pool_lbl_3_bss_20854[0x3B20];
#ifdef __MWERKS__
extern int (*lbl_3_bss_24370__fzgx_offset_4)(Fn3AF8Arg *);
static void *fn_3_8A90__lbl_3_bss_24370__fzgx_offset_8;
#else
#define fn_3_8A90__lbl_3_bss_24370__fzgx_offset_8 (lbl_3_bss_24370.arg)
#endif
#ifdef __MWERKS__
static u8 fn_3_8A90__lbl_3_bss_2437C;
#else
FZGX_OWNER(lbl_3_bss_2437C);
#define fn_3_8A90__lbl_3_bss_2437C (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x0))
#endif
static u8 fn_3_8A90__fzgx_pool_lbl_3_bss_24380[0x28];
#ifdef __MWERKS__
static u32 fn_3_8A90__lbl_3_bss_243A8;
#else
FZGX_OWNER(lbl_3_bss_243A8);
#define fn_3_8A90__lbl_3_bss_243A8 (*(u32 *)(lbl_3_bss_243A8__fzgx_owner + 0x0))
#endif
static u8 fn_3_8A90__fzgx_pool_lbl_3_bss_243AC[0x14];
#ifdef __MWERKS__
static fn_3_8A90_Save fn_3_8A90__lbl_3_bss_243C0;
#else
FZGX_OWNER(lbl_3_bss_243C0);
#define fn_3_8A90__lbl_3_bss_243C0 (*(fn_3_8A90_Save *)(lbl_3_bss_243C0__fzgx_owner + 0x0))
#endif
static u8 fn_3_8A90__fzgx_pool_lbl_3_bss_2C580[0x6DD74 - 0x2C580];
#ifdef __MWERKS__
static u8 fn_3_8A90__lbl_3_bss_6DD74;
static Sig_fn_1_DCED0_BgForObject fn_3_8A90__lbl_3_bss_6DD78;
#else
FZGX_OWNER(lbl_3_bss_6DD74);
#define fn_3_8A90__lbl_3_bss_6DD74 (*(u8 *)(lbl_3_bss_6DD74__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_6DD78);
#define fn_3_8A90__lbl_3_bss_6DD78 (*(Sig_fn_1_DCED0_BgForObject *)(lbl_3_bss_6DD78__fzgx_owner + 0x0))
#endif
static u8 fn_3_8A90__fzgx_pool_lbl_3_bss_6DDEC[0x6DE20 - 0x6DDEC];
#ifdef __MWERKS__
static u8 fn_3_8A90__lbl_3_bss_6DE20[0xFD40];
#else
FZGX_OWNER(lbl_3_bss_6DE20);
#define fn_3_8A90__lbl_3_bss_6DE20 (*(u8 (*)[64832])(lbl_3_bss_6DE20__fzgx_owner + 0x0))
#endif
#pragma section code_type ".fzgxpool"
#ifdef __MWERKS__
extern void fzgx_sink(const void *);
void fzgx_data_order(void);
void fzgx_rodata_order(void);
void fzgx_bss_order(void);
#endif
#pragma section code_type ".text"
#define SET_RETURN_CALLBACK()                                          \
    do {                                                               \
        lbl_3_bss_24370__fzgx_offset_4 = fn_3_B30;                     \
        fn_3_8A90__lbl_3_bss_24370__fzgx_offset_8 = &fn_3_8A90__lbl_3_bss_F0.index;          \
        fn_3_8A90__lbl_3_bss_F0.flags |= 0x40000000;                              \
    } while (0)
inline void dialog_cursor(s16 ctrl, u8 *choice); /* Confirm-dialog input: B also selects no; A or B confirms the current choice. */
#define DIALOG_INPUT(CONFIRM)                            \
    do {                                                 \
        u16 *held;                                       \
        dialog_cursor(ctrl, &fn_3_8A90__lbl_3_bss_6DD74);           \
        held = (u16 *)&lbl_1_bss_9F8[ctrl].unk_8;        \
        if ((*held >> 9) & 1) {                          \
            fn_3_8A90__lbl_3_bss_6DD74 = 1;                         \
        }                                                \
        if (((*held >> 8) & 1) || ((*held >> 9) & 1)) {  \
            CONFIRM                                      \
        }                                                \
    } while (0)
#define DIALOG_DRAW(MSGTBL, BUF)                                                           \
    do {                                                                                   \
        color = fn_3_8A90__lbl_3_rodata_44__fzgx_offset_4;                                            \
        fn_1_53BD8(&color, fn_3_8A90__lbl_3_rodata_0__fzgx_offset_4, fn_3_8A90__lbl_3_rodata_0__fzgx_offset_8, fn_3_8A90__lbl_3_rodata_44__fzgx_offset_8, fn_3_8A90__lbl_3_rodata_44__fzgx_offset_C, fn_3_8A90__lbl_3_rodata_44__fzgx_offset_10);                          \
        msg = MSGTBL[lbl_801A66B4];                                                        \
        fn_1_4AEC0(1);                                                                     \
        fn_1_4AEB4(fn_3_8A90__lbl_3_rodata_44__fzgx_offset_18);                                                                  \
        fn_1_49410();                                                                      \
        fn_1_4955C(fn_3_8A90__lbl_3_rodata_44__fzgx_offset_38, fn_3_8A90__lbl_3_rodata_44__fzgx_offset_38);                                                          \
        fn_1_4954C(fn_3_8A90__lbl_3_rodata_44__fzgx_offset_2C);                                                                 \
        fn_1_495C8(9);                                                                     \
        fn_1_496FC(fn_3_8A90__lbl_3_rodata_0__fzgx_offset_4, fn_3_8A90__lbl_3_rodata_44__fzgx_offset_98);                                                        \
        fn_1_4966C(fn_3_8A90__lbl_3_rodata_44__fzgx_offset_1C, fn_3_8A90__lbl_3_rodata_44__fzgx_offset_20);                                                           \
        if (lbl_801A66B4 != 5) {                                                           \
            fn_1_495B0(0x80000000);                                                        \
            fn_1_49590(fn_3_8A90__lbl_3_rodata_0__fzgx_offset_14);                                                              \
            fn_1_4966C(fn_3_8A90__lbl_3_rodata_44__fzgx_offset_1C, fn_3_8A90__lbl_3_rodata_44__fzgx_offset_24);                                                       \
        }                                                                                  \
        fn_3_BFC(BUF, msg, lbl_3_data_15CC, lbl_3_data_E80[fn_3_8A90__lbl_3_bss_2437C][lbl_801A66B4]);        \
        fn_3_BFC(BUF, BUF, lbl_3_data_15CC, lbl_3_data_E80[fn_3_8A90__lbl_3_bss_2437C][lbl_801A66B4]);        \
        fn_3_BFC(BUF, BUF, lbl_3_data_15CC, lbl_3_data_E80[fn_3_8A90__lbl_3_bss_2437C][lbl_801A66B4]);        \
        fn_1_4A0D8(BUF);                                                                   \
        fn_1_4AEC0(0);                                                                     \
        fn_1_4AEB4(fn_3_8A90__lbl_3_rodata_44__fzgx_offset_0);                                                                  \
        fn_3_E64(&fn_3_8A90__lbl_3_bss_6DD74);                                                        \
    } while (0)
inline s32 customize_save_differs(fn_3_8A90_Save *save);
void fn_3_8A90(void);
#undef lbl_3_data_374
#undef fzgx_customize_data_prefix
#undef fzgx_customize_data_tail
#undef lbl_3_data_160
#undef lbl_3_data_2E4
#undef lbl_3_data_35C
#undef lbl_3_data_E80
#undef lbl_3_data_EC8
#undef lbl_3_data_15CC
#undef lbl_3_data_228
#undef fn_3_8A90__lbl_3_rodata_0__fzgx_offset_4
#undef fn_3_8A90__lbl_3_rodata_0__fzgx_offset_8
#undef fn_3_8A90__lbl_3_rodata_0__fzgx_offset_14
#undef fn_3_8A90__lbl_3_rodata_44__fzgx_offset_0
#undef fn_3_8A90__lbl_3_rodata_44__fzgx_offset_8
#undef fn_3_8A90__lbl_3_rodata_44__fzgx_offset_C
#undef fn_3_8A90__lbl_3_rodata_44__fzgx_offset_10
#undef fn_3_8A90__lbl_3_rodata_44__fzgx_offset_18
#undef fn_3_8A90__lbl_3_rodata_44__fzgx_offset_1C
#undef fn_3_8A90__lbl_3_rodata_44__fzgx_offset_20
#undef fn_3_8A90__lbl_3_rodata_44__fzgx_offset_24
#undef fn_3_8A90__lbl_3_rodata_44__fzgx_offset_2C
#undef fn_3_8A90__lbl_3_rodata_44__fzgx_offset_38
#undef fn_3_8A90__lbl_3_rodata_44__fzgx_offset_98
#undef SET_RETURN_CALLBACK
#undef DIALOG_INPUT
#undef DIALOG_DRAW
#undef fn_3_8A90_saves
extern void fn_1_12A2B8(u32);
extern void fn_1_12A2D0(s32);
extern void fn_1_12A734(s32);
extern void fn_1_14DC68(void *, s16);
extern void fn_3_7B94(void);
void fn_3_968C(void);
extern void fn_1_12A734(s32);
extern void fn_1_426C(u32);
extern uptr fn_1_435C(uptr);
extern void fn_1_12A2B8(u32);
extern void fn_1_12A2D0(s32);
extern void fn_1_14DC68(void *, s16);
extern void fn_1_151BDC(void *);
extern void fn_1_FE5C4(s16, uptr, uptr, u8);
extern void fn_3_7B94(void);
extern void fn_3_BC60(void);
void fn_3_9710(void);
typedef struct { u32 unk_0; u8 pad_4[0x1]; u8 unk_5; u8 pad_6[0x81ba]; } fn_3_9800_Obj_140;
extern u32 lbl_3_bss_20848;
extern s16 fn_1_80CC4(u8, s32, s32, void *);
extern void fn_1_12AB38(void *);
extern void *fn_1_D3884(void *);
extern void fn_1_14DB48(u32 *, void *, u32);
#include "fzgx_run.h"
extern u8 lbl_3_data_1814[208];
#define F9800_AT(off, name) FZGX_RUN_ADDR(data + (off), name)
void fn_3_9800(void);
#undef F9800_AT
#include "types.h"
typedef struct {
    u32 flags;
    u8 pad_4;
    u8 unk_5;
    u8 pad_6[0x81A0 - 0x6];
    u8 unk_81A0;
    u8 pad_81A1[3];
    u8 unk_81A4[0x18];
    u8 pad_81BC[0x81C0 - 0x81BC];
} CustomizePlayer;
typedef struct {
    u8 pad_0[0x18];
    s16 unk_18;
    u8 pad_1A[0xC6 - 0x1A];
    s16 unk_C6;
    s16 unk_C8;
    s16 unk_CA;
    s16 unk_CC;
    s16 unk_CE;
} CustomizeSub20;
typedef struct {
    u32 flags;
    u8 pad_4[4];
    s16 idx;
    u8 pad_A[0x28 - 0xA];
} fn_3_990C_CustomizeInput;
#ifdef __MWERKS__
typedef struct {
    u8 pad_0[0x324];
    s32 unk_324;
    u8 pad_328[0x440 - 0x328];
} CustomizeSlot440;
#else
typedef CustomizeEntry CustomizeSlot440;
#endif
typedef struct {
    u8 data[sizeof(StaticDispSet)];
} CustomizeSlotA20;
#ifdef __MWERKS__
typedef struct {
    u8 pad_0[0x390];
    u32 unk_390;
    u8 pad_394[0xC];
    void *unk_3A0;
    void *unk_3A4;
    u8 pad_3A8[0x12];
    s16 lod;
} CustomizeObj;
#else
typedef CustomizeEntry CustomizeObj;
#endif
typedef struct {
    CustomizeObj *obj;
    u8 unk_4;
    u8 pad_5[7];
    u32 unk_C;
    u8 pad_10[0x10420 - 0x10];
    void *unk_10420;
    void *unk_10424;
    void *unk_10428;
    void *unk_1042C;
    u8 pad_10430[0x10440 - 0x10430];
} CustomizeCtx; /* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
#ifdef __MWERKS__
s32 fn_3_990C__fzgx_obj_lbl_3_bss_0;
s32 fn_3_990C__lbl_3_bss_0__fzgx_offset_4;
s32 fn_3_990C__fzgx_obj_lbl_3_bss_8;
u32 fn_3_990C__fzgx_obj_lbl_3_bss_C[3];
u16 fn_3_990C__fzgx_obj_lbl_3_bss_18;
u8 fn_3_990C__lbl_3_bss_18__fzgx_offset_2;
u8 fn_3_990C__lbl_3_bss_18__fzgx_offset_3;
u8 fn_3_990C__lbl_3_bss_18__fzgx_offset_4;
u8 fn_3_990C__lbl_3_bss_18__fzgx_offset_5;
u16 fn_3_990C__lbl_3_bss_7EBAC__fzgx_offset_0;
CustomizeSub20 fn_3_990C__fzgx_obj_lbl_3_bss_20;
fn_3_990C_CustomizeInput fn_3_990C__fzgx_obj_lbl_3_bss_F0;
u32 fn_3_990C__lbl_3_bss_F0__fzgx_offset_28[2];
s32 fn_3_990C__fzgx_obj_lbl_3_bss_120;
u32 fn_3_990C__lbl_3_bss_120__fzgx_offset_4[7];
#else
FZGX_OWNER(lbl_3_bss_0);
#define fn_3_990C__fzgx_obj_lbl_3_bss_0 (*(s32 *)(lbl_3_bss_0__fzgx_owner + 0x0))
#define fn_3_990C__lbl_3_bss_0__fzgx_offset_4 (*(s32 *)(lbl_3_bss_0__fzgx_owner + 0x4))
FZGX_OWNER(lbl_3_bss_8);
#define fn_3_990C__fzgx_obj_lbl_3_bss_8 (*(s32 *)(lbl_3_bss_8__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_C);
#define fn_3_990C__fzgx_obj_lbl_3_bss_C (*(u32 (*)[3])(lbl_3_bss_C__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_18);
#define fn_3_990C__fzgx_obj_lbl_3_bss_18 (*(u16 *)(lbl_3_bss_18__fzgx_owner + 0x0))
#define fn_3_990C__lbl_3_bss_18__fzgx_offset_2 (*(u8 *)(lbl_3_bss_18__fzgx_owner + 0x2))
#define fn_3_990C__lbl_3_bss_18__fzgx_offset_3 (*(u8 *)(lbl_3_bss_18__fzgx_owner + 0x3))
#define fn_3_990C__lbl_3_bss_18__fzgx_offset_4 (*(u8 *)(lbl_3_bss_18__fzgx_owner + 0x4))
#define fn_3_990C__lbl_3_bss_18__fzgx_offset_5 (*(u8 *)(lbl_3_bss_18__fzgx_owner + 0x5))
FZGX_OWNER(lbl_3_bss_7EBAC);
#define fn_3_990C__lbl_3_bss_7EBAC__fzgx_offset_0 (*(u16 *)(lbl_3_bss_7EBAC__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_20);
#define fn_3_990C__fzgx_obj_lbl_3_bss_20 (*(CustomizeSub20 *)(lbl_3_bss_20__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_F0);
#define fn_3_990C__fzgx_obj_lbl_3_bss_F0 (*(fn_3_990C_CustomizeInput *)(lbl_3_bss_F0__fzgx_owner + 0x0))
#define fn_3_990C__lbl_3_bss_F0__fzgx_offset_28 (*(u32 (*)[2])(lbl_3_bss_F0__fzgx_owner + 0x28))
FZGX_OWNER(lbl_3_bss_120);
#define fn_3_990C__fzgx_obj_lbl_3_bss_120 (*(s32 *)(lbl_3_bss_120__fzgx_owner + 0x0))
#define fn_3_990C__lbl_3_bss_120__fzgx_offset_4 (*(u32 (*)[7])(lbl_3_bss_120__fzgx_owner + 0x4))
#endif
#ifdef __MWERKS__
CustomizePlayer fn_3_990C__lbl_3_bss_140[4];
#else
FZGX_OWNER(lbl_3_bss_140);
#define fn_3_990C__lbl_3_bss_140 (*(CustomizePlayer (*)[4])(lbl_3_bss_140__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
u32 fn_3_990C__lbl_3_bss_140__fzgx_offset_20700;
u16 fn_3_990C__fzgx_obj_lbl_3_bss_20844;
#else
FZGX_OWNER(lbl_3_bss_140);
#define fn_3_990C__lbl_3_bss_140__fzgx_offset_20700 (*(u32 *)(lbl_3_bss_140__fzgx_owner + 0x20700))
FZGX_OWNER(lbl_3_bss_20844);
#define fn_3_990C__fzgx_obj_lbl_3_bss_20844 (*(u16 *)(lbl_3_bss_20844__fzgx_owner + 0x0))
#endif
u16 fn_3_990C__fzgx_pool_fzgx_obj_lbl_3_bss_20846;
#ifdef __MWERKS__
u32 fn_3_990C__fzgx_obj_lbl_3_bss_20848;
u32 fn_3_990C__fzgx_obj_lbl_3_bss_2084C;
#else
FZGX_OWNER(lbl_3_bss_20848);
#define fn_3_990C__fzgx_obj_lbl_3_bss_20848 (*(u32 *)(lbl_3_bss_20848__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_2084C);
#define fn_3_990C__fzgx_obj_lbl_3_bss_2084C (*(uptr *)(lbl_3_bss_2084C__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
uptr fn_3_990C__fzgx_obj_lbl_3_bss_20850;
#else
FZGX_OWNER(lbl_3_bss_20850);
#define fn_3_990C__fzgx_obj_lbl_3_bss_20850 (*(uptr *)(lbl_3_bss_20850__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
u32 fn_3_990C__fzgx_obj_lbl_3_bss_20854[3];
CustomizeSlot440 fn_3_990C__fzgx_obj_lbl_3_bss_20860[4];
CustomizeSlotA20 fn_3_990C__fzgx_obj_lbl_3_bss_21960[4];
u32 fn_3_990C__fzgx_obj_lbl_3_bss_241E0[100];
u32 fn_3_990C__fzgx_obj_lbl_3_bss_24370[3];
u32 fn_3_990C__fzgx_obj_lbl_3_bss_2437C[11];
s32 fn_3_990C__fzgx_obj_lbl_3_bss_243A8;
u32 fn_3_990C__lbl_3_bss_243A8__fzgx_offset_4[5];
#else
FZGX_OWNER(lbl_3_bss_20854);
#define fn_3_990C__fzgx_obj_lbl_3_bss_20854 (*(u32 (*)[3])(lbl_3_bss_20854__fzgx_owner + 0x0))
#define fn_3_990C__fzgx_obj_lbl_3_bss_20860 lbl_3_bss_20860
FZGX_OWNER(lbl_3_bss_21960);
#define fn_3_990C__fzgx_obj_lbl_3_bss_21960 (*(CustomizeSlotA20 (*)[4])(lbl_3_bss_21960__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_241E0);
#define fn_3_990C__fzgx_obj_lbl_3_bss_241E0 (*(u32 (*)[100])(lbl_3_bss_241E0__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_24370);
#define fn_3_990C__fzgx_obj_lbl_3_bss_24370 (*(u32 (*)[3])(lbl_3_bss_24370__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_2437C);
#define fn_3_990C__fzgx_obj_lbl_3_bss_2437C (*(u32 (*)[11])(lbl_3_bss_2437C__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_243A8);
#define fn_3_990C__fzgx_obj_lbl_3_bss_243A8 (*(s32 *)(lbl_3_bss_243A8__fzgx_owner + 0x0))
#define fn_3_990C__lbl_3_bss_243A8__fzgx_offset_4 (*(u32 (*)[5])(lbl_3_bss_243A8__fzgx_owner + 0x4))
#endif
u32 fn_3_990C__fzgx_pool_fzgx_obj_lbl_3_bss_243C0[0x2100];
#ifdef __MWERKS__
CustomizeCtx fn_3_990C__lbl_3_bss_2C7C0[4];
#else
#define fn_3_990C__lbl_3_bss_2C7C0 (*(CustomizeCtx (*)[4])&lbl_3_bss_2C7C0)
#endif
u32 fn_3_990C__fzgx_pool_fzgx_obj_lbl_3_bss_6D8C0[0x44B9];
#ifdef __MWERKS__
CustomizeObj *fn_3_990C__lbl_3_bss_7EBA4;
void *fn_3_990C__lbl_3_bss_7EBA8;
#else
#define fn_3_990C__lbl_3_bss_7EBA4 (*(CustomizeObj **)&lbl_3_bss_7EBA4)
#define fn_3_990C__lbl_3_bss_7EBA8 (*(void **)&lbl_3_bss_7EBA8)
#endif
#ifdef __MWERKS__
extern u8 fn_1_12B4__fzgx_offset_0[];
extern u8 fn_1_12FC__fzgx_offset_0[];
extern u8 fn_1_1300__fzgx_offset_0[];
extern u8 fn_3_11FF0__fzgx_offset_0[];
extern u8 fn_3_12910__fzgx_offset_0[];
extern u8 fn_3_12B14__fzgx_offset_0[];
extern u8 fn_3_1304C__fzgx_offset_0[];
extern u8 fn_3_13050__fzgx_offset_0[];
extern u8 fn_3_13054__fzgx_offset_0[];
extern u8 fn_3_13058__fzgx_offset_0[];
extern u8 fn_3_1305C__fzgx_offset_0[];
extern u8 fn_3_13060__fzgx_offset_0[];
extern u8 fn_3_13064__fzgx_offset_0[];
extern u8 fn_3_13068__fzgx_offset_0[];
extern u8 fn_3_1306C__fzgx_offset_0[];
extern u8 fn_3_13070__fzgx_offset_0[];
extern u8 fn_3_13074__fzgx_offset_0[];
extern u8 fn_3_13078__fzgx_offset_0[];
extern u8 fn_3_130C8__fzgx_offset_0[];
extern u8 fn_3_1338C__fzgx_offset_0[];
extern u8 fn_3_1349C__fzgx_offset_0[];
extern u8 fn_3_14E4__fzgx_offset_0[];
extern u8 fn_3_15A0__fzgx_offset_0[];
extern u8 fn_3_15A0__fzgx_offset_10B4[];
extern u8 fn_3_15A0__fzgx_offset_10DC[];
extern u8 fn_3_15A0__fzgx_offset_1110[];
extern u8 fn_3_15A0__fzgx_offset_1130[];
extern u8 fn_3_15A0__fzgx_offset_114[];
extern u8 fn_3_15A0__fzgx_offset_12D8[];
extern u8 fn_3_15A0__fzgx_offset_12F8[];
extern u8 fn_3_15A0__fzgx_offset_1570[];
extern u8 fn_3_15A0__fzgx_offset_158[];
extern u8 fn_3_15A0__fzgx_offset_1720[];
extern u8 fn_3_15A0__fzgx_offset_1738[];
extern u8 fn_3_15A0__fzgx_offset_1934[];
extern u8 fn_3_15A0__fzgx_offset_1ACC[];
extern u8 fn_3_15A0__fzgx_offset_574[];
extern u8 fn_3_15A0__fzgx_offset_580[];
extern u8 fn_3_15A0__fzgx_offset_61C[];
extern u8 fn_3_15A0__fzgx_offset_644[];
extern u8 fn_3_15A0__fzgx_offset_8EC[];
extern u8 fn_3_15A0__fzgx_offset_90C[];
extern u8 fn_3_15A0__fzgx_offset_AFC[];
extern u8 fn_3_15A0__fzgx_offset_B1C[];
extern u8 fn_3_15A0__fzgx_offset_CCC[];
extern u8 fn_3_15A0__fzgx_offset_CE4[];
extern u8 fn_3_15A0__fzgx_offset_D14[];
extern u8 fn_3_15A0__fzgx_offset_D3C[];
extern u8 fn_3_15A0__fzgx_offset_D88[];
extern u8 fn_3_15A0__fzgx_offset_D98[];
extern u8 fn_3_15A0__fzgx_offset_DB0[];
extern u8 fn_3_15A0__fzgx_offset_DEC[];
extern u8 fn_3_15A0__fzgx_offset_E0C[];
extern u8 fn_3_33A0__fzgx_offset_0[];
extern u8 fn_3_368C__fzgx_offset_0[];
extern u8 fn_3_381C__fzgx_offset_0[];
extern u8 fn_3_39F0__fzgx_offset_0[];
extern u8 fn_3_3E58__fzgx_offset_0[];
extern u8 fn_3_3F20__fzgx_offset_0[];
extern u8 fn_3_41B0__fzgx_offset_0[];
extern u8 fn_3_4380__fzgx_offset_0[];
extern u8 fn_3_48E0__fzgx_offset_0[];
extern u8 fn_3_4BEC__fzgx_offset_0[];
extern u8 fn_3_4F08__fzgx_offset_0[];
extern u8 fn_3_5500__fzgx_offset_0[];
extern u8 fn_3_5B9C__fzgx_offset_0[];
extern u8 fn_3_5C4C__fzgx_offset_0[];
extern u8 fn_3_5C8C__fzgx_offset_0[];
extern u8 fn_3_5CBC__fzgx_offset_0[];
extern u8 fn_3_61B8__fzgx_offset_0[];
extern u8 fn_3_6270__fzgx_offset_0[];
extern u8 fn_3_6540__fzgx_offset_0[];
extern u8 fn_3_680C__fzgx_offset_0[];
extern u8 fn_3_6D2C__fzgx_offset_0[];
extern u8 fn_3_6E14__fzgx_offset_0[];
extern u8 fn_3_7038__fzgx_offset_0[];
extern u8 fn_3_7594__fzgx_offset_0[];
extern u8 fn_3_7688__fzgx_offset_0[];
extern u8 fn_3_7770__fzgx_offset_0[];
extern u8 fn_3_77B0__fzgx_offset_0[];
extern u8 fn_3_7864__fzgx_offset_0[];
extern u8 fn_3_7868__fzgx_offset_0[];
extern u8 fn_3_786C__fzgx_offset_0[];
extern u8 fn_3_7870__fzgx_offset_0[];
extern u8 fn_3_7E5C__fzgx_offset_0[];
extern u8 fn_3_8A90__fzgx_offset_0[];
extern u8 fn_3_9710__fzgx_offset_0[];
extern u8 fn_3_990C__fzgx_offset_0[];
extern u8 fn_3_A12C__fzgx_offset_0[];
extern u8 fn_3_ACF4__fzgx_offset_0[];
extern u8 fn_3_AE74__fzgx_offset_0[];
extern u8 fn_3_B5FC__fzgx_offset_0[];
extern u8 fn_3_B6E4__fzgx_offset_0[];
extern u8 lbl_3_data_100__fzgx_offset_0[];
extern u8 lbl_3_data_1018__fzgx_offset_0[];
extern u8 lbl_3_data_103C__fzgx_offset_0[];
extern u8 lbl_3_data_104__fzgx_offset_0[];
extern u8 lbl_3_data_1060__fzgx_offset_0[];
extern u8 lbl_3_data_1084__fzgx_offset_0[];
extern u8 lbl_3_data_10A8__fzgx_offset_0[];
extern u8 lbl_3_data_10F0__fzgx_offset_0[];
extern u8 lbl_3_data_1134__fzgx_offset_0[];
extern u8 lbl_3_data_178__fzgx_offset_0[];
extern u8 lbl_3_data_1C0__fzgx_offset_0[];
extern u8 lbl_3_data_240__fzgx_offset_0[];
extern u8 lbl_3_data_288__fzgx_offset_0[];
extern u8 lbl_3_data_2FC__fzgx_offset_0[];
extern u8 lbl_3_data_318__fzgx_offset_0[];
extern u8 lbl_3_data_374__fzgx_offset_0[];
extern u8 lbl_3_data_3B4__fzgx_offset_0[];
extern u8 lbl_3_data_404__fzgx_offset_0[];
extern u8 lbl_3_data_420__fzgx_offset_0[];
extern u8 lbl_3_data_460__fzgx_offset_0[];
extern u8 lbl_3_data_554__fzgx_offset_0[];
extern u8 lbl_3_data_648__fzgx_offset_0[];
extern u8 lbl_3_data_684__fzgx_offset_0[];
extern u8 lbl_3_data_6B8__fzgx_offset_0[];
extern u8 lbl_3_data_6F0__fzgx_offset_0[];
extern u8 lbl_3_data_754__fzgx_offset_0[];
extern u8 lbl_3_data_784__fzgx_offset_0[];
extern u8 lbl_3_data_7D4__fzgx_offset_0[];
extern u8 lbl_3_data_818__fzgx_offset_0[];
extern u8 lbl_3_data_870__fzgx_offset_0[];
extern u8 lbl_3_data_8A0__fzgx_offset_0[];
extern u8 lbl_3_data_8F8__fzgx_offset_0[];
extern u8 lbl_3_data_93C__fzgx_offset_0[];
extern u8 lbl_3_data_974__fzgx_offset_0[];
extern u8 lbl_3_data_9D0__fzgx_offset_0[];
extern u8 lbl_3_data_A10__fzgx_offset_0[];
extern u8 lbl_3_data_A78__fzgx_offset_0[];
extern u8 lbl_3_data_A94__fzgx_offset_0[];
extern u8 lbl_3_data_AD8__fzgx_offset_0[];
extern u8 lbl_3_data_AF8__fzgx_offset_0[];
extern u8 lbl_3_data_B44__fzgx_offset_0[];
extern u8 lbl_3_data_BE8__fzgx_offset_0[];
extern u8 lbl_3_data_C8__fzgx_offset_0[];
extern u8 lbl_3_data_CA4__fzgx_offset_0[];
extern u8 lbl_3_data_CEC__fzgx_offset_0[];
extern u8 lbl_3_data_D50__fzgx_offset_0[];
extern u8 lbl_3_data_D70__fzgx_offset_0[];
extern u8 lbl_3_data_DC0__fzgx_offset_0[];
extern u8 lbl_3_data_DDC__fzgx_offset_0[];
extern u8 lbl_3_data_E10__fzgx_offset_0[];
extern u8 lbl_3_data_E14__fzgx_offset_0[];
extern u8 lbl_3_data_E34__fzgx_offset_0[];
extern u8 lbl_3_data_E38__fzgx_offset_0[];
extern u8 lbl_3_data_E58__fzgx_offset_0[];
extern u8 lbl_3_data_E60__fzgx_offset_0[];
extern u8 lbl_3_data_E6C__fzgx_offset_0[];
extern u8 lbl_3_data_E74__fzgx_offset_0[];
extern u8 lbl_3_data_EB0__fzgx_offset_0[];
extern u8 lbl_3_data_ECC__fzgx_offset_0[];
extern u8 lbl_3_data_F18__fzgx_offset_0[];
extern u8 lbl_3_data_F60__fzgx_offset_0[];
extern u8 lbl_3_data_FA4__fzgx_offset_0[];
extern u8 lbl_3_data_FF4__fzgx_offset_0[];
#else
extern u8 fn_1_12B4__fzgx_offset_0[] __asm__("fn_1_12B4");
extern u8 fn_1_12FC__fzgx_offset_0[] __asm__("fn_1_12FC");
extern u8 fn_1_1300__fzgx_offset_0[] __asm__("fn_1_1300");
extern u8 fn_3_11FF0__fzgx_offset_0[] __asm__("fn_3_11FF0");
extern u8 fn_3_12910__fzgx_offset_0[] __asm__("fn_3_12910");
extern u8 fn_3_12B14__fzgx_offset_0[] __asm__("fn_3_12B14");
extern u8 fn_3_1304C__fzgx_offset_0[] __asm__("fn_3_1304C");
extern u8 fn_3_13050__fzgx_offset_0[] __asm__("fn_3_13050");
extern u8 fn_3_13054__fzgx_offset_0[] __asm__("fn_3_13054");
extern u8 fn_3_13058__fzgx_offset_0[] __asm__("fn_3_13058");
extern u8 fn_3_1305C__fzgx_offset_0[] __asm__("fn_3_1305C");
extern u8 fn_3_13060__fzgx_offset_0[] __asm__("fn_3_13060");
extern u8 fn_3_13064__fzgx_offset_0[] __asm__("fn_3_13064");
extern u8 fn_3_13068__fzgx_offset_0[] __asm__("fn_3_13068");
extern u8 fn_3_1306C__fzgx_offset_0[] __asm__("fn_3_1306C");
extern u8 fn_3_13070__fzgx_offset_0[] __asm__("fn_3_13070");
extern u8 fn_3_13074__fzgx_offset_0[] __asm__("fn_3_13074");
extern u8 fn_3_13078__fzgx_offset_0[] __asm__("fn_3_13078");
extern u8 fn_3_130C8__fzgx_offset_0[] __asm__("fn_3_130C8");
extern u8 fn_3_1338C__fzgx_offset_0[] __asm__("fn_3_1338C");
extern u8 fn_3_1349C__fzgx_offset_0[] __asm__("fn_3_1349C");
extern u8 fn_3_14E4__fzgx_offset_0[] __asm__("fn_3_14E4");
extern u8 fn_3_15A0__fzgx_offset_0[] __asm__("fn_3_15A0");
FZGX_OWNER(fn_3_15A0);
#define fn_3_15A0__fzgx_offset_10B4 ((u8 *)(fn_3_15A0__fzgx_owner + 0x10B4))
FZGX_OWNER(fn_3_15A0);
#define fn_3_15A0__fzgx_offset_10DC ((u8 *)(fn_3_15A0__fzgx_owner + 0x10DC))
FZGX_OWNER(fn_3_15A0);
#define fn_3_15A0__fzgx_offset_1110 ((u8 *)(fn_3_15A0__fzgx_owner + 0x1110))
FZGX_OWNER(fn_3_15A0);
#define fn_3_15A0__fzgx_offset_1130 ((u8 *)(fn_3_15A0__fzgx_owner + 0x1130))
FZGX_OWNER(fn_3_15A0);
#define fn_3_15A0__fzgx_offset_114 ((u8 *)(fn_3_15A0__fzgx_owner + 0x114))
FZGX_OWNER(fn_3_15A0);
#define fn_3_15A0__fzgx_offset_12D8 ((u8 *)(fn_3_15A0__fzgx_owner + 0x12D8))
FZGX_OWNER(fn_3_15A0);
#define fn_3_15A0__fzgx_offset_12F8 ((u8 *)(fn_3_15A0__fzgx_owner + 0x12F8))
FZGX_OWNER(fn_3_15A0);
#define fn_3_15A0__fzgx_offset_1570 ((u8 *)(fn_3_15A0__fzgx_owner + 0x1570))
FZGX_OWNER(fn_3_15A0);
#define fn_3_15A0__fzgx_offset_158 ((u8 *)(fn_3_15A0__fzgx_owner + 0x158))
FZGX_OWNER(fn_3_15A0);
#define fn_3_15A0__fzgx_offset_1720 ((u8 *)(fn_3_15A0__fzgx_owner + 0x1720))
FZGX_OWNER(fn_3_15A0);
#define fn_3_15A0__fzgx_offset_1738 ((u8 *)(fn_3_15A0__fzgx_owner + 0x1738))
FZGX_OWNER(fn_3_15A0);
#define fn_3_15A0__fzgx_offset_1934 ((u8 *)(fn_3_15A0__fzgx_owner + 0x1934))
FZGX_OWNER(fn_3_15A0);
#define fn_3_15A0__fzgx_offset_1ACC ((u8 *)(fn_3_15A0__fzgx_owner + 0x1ACC))
FZGX_OWNER(fn_3_15A0);
#define fn_3_15A0__fzgx_offset_574 ((u8 *)(fn_3_15A0__fzgx_owner + 0x574))
FZGX_OWNER(fn_3_15A0);
#define fn_3_15A0__fzgx_offset_580 ((u8 *)(fn_3_15A0__fzgx_owner + 0x580))
FZGX_OWNER(fn_3_15A0);
#define fn_3_15A0__fzgx_offset_61C ((u8 *)(fn_3_15A0__fzgx_owner + 0x61C))
FZGX_OWNER(fn_3_15A0);
#define fn_3_15A0__fzgx_offset_644 ((u8 *)(fn_3_15A0__fzgx_owner + 0x644))
FZGX_OWNER(fn_3_15A0);
#define fn_3_15A0__fzgx_offset_8EC ((u8 *)(fn_3_15A0__fzgx_owner + 0x8EC))
FZGX_OWNER(fn_3_15A0);
#define fn_3_15A0__fzgx_offset_90C ((u8 *)(fn_3_15A0__fzgx_owner + 0x90C))
FZGX_OWNER(fn_3_15A0);
#define fn_3_15A0__fzgx_offset_AFC ((u8 *)(fn_3_15A0__fzgx_owner + 0xAFC))
FZGX_OWNER(fn_3_15A0);
#define fn_3_15A0__fzgx_offset_B1C ((u8 *)(fn_3_15A0__fzgx_owner + 0xB1C))
FZGX_OWNER(fn_3_15A0);
#define fn_3_15A0__fzgx_offset_CCC ((u8 *)(fn_3_15A0__fzgx_owner + 0xCCC))
FZGX_OWNER(fn_3_15A0);
#define fn_3_15A0__fzgx_offset_CE4 ((u8 *)(fn_3_15A0__fzgx_owner + 0xCE4))
FZGX_OWNER(fn_3_15A0);
#define fn_3_15A0__fzgx_offset_D14 ((u8 *)(fn_3_15A0__fzgx_owner + 0xD14))
FZGX_OWNER(fn_3_15A0);
#define fn_3_15A0__fzgx_offset_D3C ((u8 *)(fn_3_15A0__fzgx_owner + 0xD3C))
FZGX_OWNER(fn_3_15A0);
#define fn_3_15A0__fzgx_offset_D88 ((u8 *)(fn_3_15A0__fzgx_owner + 0xD88))
FZGX_OWNER(fn_3_15A0);
#define fn_3_15A0__fzgx_offset_D98 ((u8 *)(fn_3_15A0__fzgx_owner + 0xD98))
FZGX_OWNER(fn_3_15A0);
#define fn_3_15A0__fzgx_offset_DB0 ((u8 *)(fn_3_15A0__fzgx_owner + 0xDB0))
FZGX_OWNER(fn_3_15A0);
#define fn_3_15A0__fzgx_offset_DEC ((u8 *)(fn_3_15A0__fzgx_owner + 0xDEC))
FZGX_OWNER(fn_3_15A0);
#define fn_3_15A0__fzgx_offset_E0C ((u8 *)(fn_3_15A0__fzgx_owner + 0xE0C))
extern u8 fn_3_33A0__fzgx_offset_0[] __asm__("fn_3_33A0");
extern u8 fn_3_368C__fzgx_offset_0[] __asm__("fn_3_368C");
extern u8 fn_3_381C__fzgx_offset_0[] __asm__("fn_3_381C");
extern u8 fn_3_39F0__fzgx_offset_0[] __asm__("fn_3_39F0");
extern u8 fn_3_3E58__fzgx_offset_0[] __asm__("fn_3_3E58");
extern u8 fn_3_3F20__fzgx_offset_0[] __asm__("fn_3_3F20");
extern u8 fn_3_41B0__fzgx_offset_0[] __asm__("fn_3_41B0");
extern u8 fn_3_4380__fzgx_offset_0[] __asm__("fn_3_4380");
extern u8 fn_3_48E0__fzgx_offset_0[] __asm__("fn_3_48E0");
extern u8 fn_3_4BEC__fzgx_offset_0[] __asm__("fn_3_4BEC");
extern u8 fn_3_4F08__fzgx_offset_0[] __asm__("fn_3_4F08");
extern u8 fn_3_5500__fzgx_offset_0[] __asm__("fn_3_5500");
extern u8 fn_3_5B9C__fzgx_offset_0[] __asm__("fn_3_5B9C");
extern u8 fn_3_5C4C__fzgx_offset_0[] __asm__("fn_3_5C4C");
extern u8 fn_3_5C8C__fzgx_offset_0[] __asm__("fn_3_5C8C");
extern u8 fn_3_5CBC__fzgx_offset_0[] __asm__("fn_3_5CBC");
extern u8 fn_3_61B8__fzgx_offset_0[] __asm__("fn_3_61B8");
extern u8 fn_3_6270__fzgx_offset_0[] __asm__("fn_3_6270");
extern u8 fn_3_6540__fzgx_offset_0[] __asm__("fn_3_6540");
extern u8 fn_3_680C__fzgx_offset_0[] __asm__("fn_3_680C");
extern u8 fn_3_6D2C__fzgx_offset_0[] __asm__("fn_3_6D2C");
extern u8 fn_3_6E14__fzgx_offset_0[] __asm__("fn_3_6E14");
extern u8 fn_3_7038__fzgx_offset_0[] __asm__("fn_3_7038");
extern u8 fn_3_7594__fzgx_offset_0[] __asm__("fn_3_7594");
extern u8 fn_3_7688__fzgx_offset_0[] __asm__("fn_3_7688");
extern u8 fn_3_7770__fzgx_offset_0[] __asm__("fn_3_7770");
extern u8 fn_3_77B0__fzgx_offset_0[] __asm__("fn_3_77B0");
extern u8 fn_3_7864__fzgx_offset_0[] __asm__("fn_3_7864");
extern u8 fn_3_7868__fzgx_offset_0[] __asm__("fn_3_7868");
extern u8 fn_3_786C__fzgx_offset_0[] __asm__("fn_3_786C");
extern u8 fn_3_7870__fzgx_offset_0[] __asm__("fn_3_7870");
extern u8 fn_3_7E5C__fzgx_offset_0[] __asm__("fn_3_7E5C");
extern u8 fn_3_8A90__fzgx_offset_0[] __asm__("fn_3_8A90");
extern u8 fn_3_9710__fzgx_offset_0[] __asm__("fn_3_9710");
extern u8 fn_3_990C__fzgx_offset_0[] __asm__("fn_3_990C");
extern u8 fn_3_A12C__fzgx_offset_0[] __asm__("fn_3_A12C");
extern u8 fn_3_ACF4__fzgx_offset_0[] __asm__("fn_3_ACF4");
extern u8 fn_3_AE74__fzgx_offset_0[] __asm__("fn_3_AE74");
extern u8 fn_3_B5FC__fzgx_offset_0[] __asm__("fn_3_B5FC");
extern u8 fn_3_B6E4__fzgx_offset_0[] __asm__("fn_3_B6E4");
extern u8 lbl_3_data_100__fzgx_offset_0[] __asm__("lbl_3_data_100");
extern u8 lbl_3_data_1018__fzgx_offset_0[] __asm__("lbl_3_data_1018");
extern u8 lbl_3_data_103C__fzgx_offset_0[] __asm__("lbl_3_data_103C");
extern u8 lbl_3_data_104__fzgx_offset_0[] __asm__("lbl_3_data_104");
extern u8 lbl_3_data_1060__fzgx_offset_0[] __asm__("lbl_3_data_1060");
extern u8 lbl_3_data_1084__fzgx_offset_0[] __asm__("lbl_3_data_1084");
extern u8 lbl_3_data_10A8__fzgx_offset_0[] __asm__("lbl_3_data_10A8");
extern u8 lbl_3_data_10F0__fzgx_offset_0[] __asm__("lbl_3_data_10F0");
extern u8 lbl_3_data_1134__fzgx_offset_0[] __asm__("lbl_3_data_1134");
extern u8 lbl_3_data_178__fzgx_offset_0[] __asm__("lbl_3_data_178");
extern u8 lbl_3_data_1C0__fzgx_offset_0[] __asm__("lbl_3_data_1C0");
extern u8 lbl_3_data_240__fzgx_offset_0[] __asm__("lbl_3_data_240");
extern u8 lbl_3_data_288__fzgx_offset_0[] __asm__("lbl_3_data_288");
extern u8 lbl_3_data_2FC__fzgx_offset_0[] __asm__("lbl_3_data_2FC");
extern u8 lbl_3_data_318__fzgx_offset_0[] __asm__("lbl_3_data_318");
extern u8 lbl_3_data_374__fzgx_offset_0[] __asm__("lbl_3_data_374");
extern u8 lbl_3_data_3B4__fzgx_offset_0[] __asm__("lbl_3_data_3B4");
extern u8 lbl_3_data_404__fzgx_offset_0[] __asm__("lbl_3_data_404");
extern u8 lbl_3_data_420__fzgx_offset_0[] __asm__("lbl_3_data_420");
extern u8 lbl_3_data_460__fzgx_offset_0[] __asm__("lbl_3_data_460");
extern u8 lbl_3_data_554__fzgx_offset_0[] __asm__("lbl_3_data_554");
extern u8 lbl_3_data_648__fzgx_offset_0[] __asm__("lbl_3_data_648");
extern u8 lbl_3_data_684__fzgx_offset_0[] __asm__("lbl_3_data_684");
extern u8 lbl_3_data_6B8__fzgx_offset_0[] __asm__("lbl_3_data_6B8");
extern u8 lbl_3_data_6F0__fzgx_offset_0[] __asm__("lbl_3_data_6F0");
extern u8 lbl_3_data_754__fzgx_offset_0[] __asm__("lbl_3_data_754");
extern u8 lbl_3_data_784__fzgx_offset_0[] __asm__("lbl_3_data_784");
extern u8 lbl_3_data_7D4__fzgx_offset_0[] __asm__("lbl_3_data_7D4");
extern u8 lbl_3_data_818__fzgx_offset_0[] __asm__("lbl_3_data_818");
extern u8 lbl_3_data_870__fzgx_offset_0[] __asm__("lbl_3_data_870");
extern u8 lbl_3_data_8A0__fzgx_offset_0[] __asm__("lbl_3_data_8A0");
extern u8 lbl_3_data_8F8__fzgx_offset_0[] __asm__("lbl_3_data_8F8");
extern u8 lbl_3_data_93C__fzgx_offset_0[] __asm__("lbl_3_data_93C");
extern u8 lbl_3_data_974__fzgx_offset_0[] __asm__("lbl_3_data_974");
extern u8 lbl_3_data_9D0__fzgx_offset_0[] __asm__("lbl_3_data_9D0");
extern u8 lbl_3_data_A10__fzgx_offset_0[] __asm__("lbl_3_data_A10");
extern u8 lbl_3_data_A78__fzgx_offset_0[] __asm__("lbl_3_data_A78");
extern u8 lbl_3_data_A94__fzgx_offset_0[] __asm__("lbl_3_data_A94");
extern u8 lbl_3_data_AD8__fzgx_offset_0[] __asm__("lbl_3_data_AD8");
extern u8 lbl_3_data_AF8__fzgx_offset_0[] __asm__("lbl_3_data_AF8");
extern u8 lbl_3_data_B44__fzgx_offset_0[] __asm__("lbl_3_data_B44");
extern u8 lbl_3_data_BE8__fzgx_offset_0[] __asm__("lbl_3_data_BE8");
extern u8 lbl_3_data_C8__fzgx_offset_0[] __asm__("lbl_3_data_C8");
extern u8 lbl_3_data_CA4__fzgx_offset_0[] __asm__("lbl_3_data_CA4");
extern u8 lbl_3_data_CEC__fzgx_offset_0[] __asm__("lbl_3_data_CEC");
extern u8 lbl_3_data_D50__fzgx_offset_0[] __asm__("lbl_3_data_D50");
extern u8 lbl_3_data_D70__fzgx_offset_0[] __asm__("lbl_3_data_D70");
extern u8 lbl_3_data_DC0__fzgx_offset_0[] __asm__("lbl_3_data_DC0");
extern u8 lbl_3_data_DDC__fzgx_offset_0[] __asm__("lbl_3_data_DDC");
extern u8 lbl_3_data_E10__fzgx_offset_0[] __asm__("lbl_3_data_E10");
extern u8 lbl_3_data_E14__fzgx_offset_0[] __asm__("lbl_3_data_E14");
extern u8 lbl_3_data_E34__fzgx_offset_0[] __asm__("lbl_3_data_E34");
extern u8 lbl_3_data_E38__fzgx_offset_0[] __asm__("lbl_3_data_E38");
extern u8 lbl_3_data_E58__fzgx_offset_0[] __asm__("lbl_3_data_E58");
extern u8 lbl_3_data_E60__fzgx_offset_0[] __asm__("lbl_3_data_E60");
extern u8 lbl_3_data_E6C__fzgx_offset_0[] __asm__("lbl_3_data_E6C");
extern u8 lbl_3_data_E74__fzgx_offset_0[] __asm__("lbl_3_data_E74");
extern u8 lbl_3_data_EB0__fzgx_offset_0[] __asm__("lbl_3_data_EB0");
extern u8 lbl_3_data_ECC__fzgx_offset_0[] __asm__("lbl_3_data_ECC");
extern u8 lbl_3_data_F18__fzgx_offset_0[] __asm__("lbl_3_data_F18");
extern u8 lbl_3_data_F60__fzgx_offset_0[] __asm__("lbl_3_data_F60");
extern u8 lbl_3_data_FA4__fzgx_offset_0[] __asm__("lbl_3_data_FA4");
extern u8 lbl_3_data_FF4__fzgx_offset_0[] __asm__("lbl_3_data_FF4");
#endif
static union { u8 v[0xA8]; u32 w[42]; } fzgx_pool_init_fzgx_obj_lbl_3_data_0 = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    0x00, 0x01, 0x00, 0x00, 0x00, 0x03, 0x00, 0x07, 0x00, 0x08, 0x00, 0x09, 0x00, 0x0A, 0x00, 0x0B,
    0x00, 0x0C, 0x00, 0x0D, 0x00, 0x0E, 0x00, 0x0F, 0x00, 0x10, 0x00, 0x11, 0x00, 0x12, 0x00, 0x13,
    0x00, 0x14, 0x00, 0x15, 0x00, 0x16, 0x00, 0x17, 0x00, 0x18, 0x00, 0x19, 0x00, 0x1A, 0x00, 0x1B,
    0x00, 0x1C, 0x00, 0x1D, 0x00, 0x1E, 0x00, 0x1F, 0x00, 0x20, 0x00, 0x21, 0x00, 0x22, 0x00, 0x23,
    0x00, 0x24, 0x00, 0x25, 0x00, 0x26, 0x00, 0x27, 0x00, 0x28, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0x00, 0x06, 0x00, 0x02, 0x00, 0x05, 0x00, 0x04, 0x00, 0x01, 0x00, 0x00,
    0x00, 0x03, 0x00, 0x07, 0x00, 0x08, 0x00, 0x09, 0x00, 0x0A, 0x00, 0x0B, 0x00, 0x0C, 0x00, 0x0D,
    0x00, 0x0E, 0x00, 0x0F, 0x00, 0x10, 0x00, 0x11, 0x00, 0x12, 0x00, 0x13, 0x00, 0x14, 0x00, 0x15,
    0x00, 0x16, 0x00, 0x17, 0x00, 0x18, 0x00, 0x19, 0x00, 0x1A, 0x00, 0x1B, 0x00, 0x1C, 0x00, 0x1D,
    0x00, 0x1E, 0x00, 0x1F, 0x00, 0x20, 0x00, 0x21, 0x00, 0x22, 0x00, 0x23, 0x00, 0x24, 0x00, 0x25,
    0x00, 0x26, 0x00, 0x27, 0x00, 0x28, 0xFF, 0xFF
}};
#ifdef __MWERKS__
static union { s16 v[6]; u32 w[3]; } fzgx_pool_init_fzgx_obj_lbl_3_data_A8 = {{-1, 0x0, -1, -1, -1, -1}};
#else
FZGX_OWNER(lbl_3_data_A8);
#define fzgx_obj_lbl_3_data_A8 (*(s16 (*)[6])(lbl_3_data_A8__fzgx_owner + 0x0))
#endif
static union { u32 w[1]; s32 v; } fzgx_pool_init_fzgx_obj_lbl_3_data_B4 = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    0xFFFFFFFF
}};
#ifdef __MWERKS__
static union { u32 w[1]; s32 v; } fzgx_pool_init_fzgx_obj_lbl_3_data_B8 = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    0xFFFFFFFF
}};
#else
FZGX_OWNER(lbl_3_data_B8);
#define fzgx_obj_lbl_3_data_B8 (*(s32 *)(lbl_3_data_B8__fzgx_owner + 0x0))
#endif
static union { struct { u32 w_0[41]; void *p_A4[6]; u32 w_BC[44]; void *p_16C[6]; u32 w_184[41]; void *p_228[6]; u32 w_240[24]; void *p_2A0[6]; u32 w_2B8[30]; void *p_330[6]; u32 w_348[17]; void *p_38C[6]; u32 w_3A4[116]; void *p_574[6]; u32 w_58C[22]; void *p_5E4[6]; u32 w_5FC[33]; void *p_680[6]; u32 w_698[26]; void *p_700[6]; u32 w_718[33]; void *p_79C[6]; u32 w_7B4[28]; void *p_824[6]; u32 w_83C[11]; void *p_868[6]; u32 w_880[31]; void *p_8FC[6]; u32 w_914[36]; void *p_9A4[6]; u32 w_9BC[18]; void *p_A04[6]; u32 w_A1C[21]; void *p_A70[6]; u32 w_A88[82]; void *p_BD0[6]; u32 w_BE8[37]; void *p_C7C[6]; u32 w_C94[22]; void *p_CEC[6]; u32 w_D04[14]; void *p_D3C[6]; u32 w_D54[3]; void *p_D60[6]; u32 w_D78[3]; void *p_D84[6]; u32 w_D9C[10]; void *p_DC4[12]; u32 w_DF4[20]; void *p_E44[6]; u32 w_E5C[135]; void *p_1078[10]; u32 w_10A0[1]; void *p_10A4[1]; u32 w_10A8[30]; } r; u32 w[1096]; u8 v[0x11DC - 0xBC]; } fzgx_pool_init_fzgx_obj_lbl_3_data_BC = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    0xFFFFFFFF, 0xFFFFFFFF, 0xFFFF0000, 0x52657475, 0x726E2074, 0x6F207072, 0x6576696F, 0x75732073,
    0x63726565, 0x6E0A7769, 0x74686F75, 0x74207361, 0x76696E67, 0x20636861, 0x6E676573, 0x2E204F4B,
    0x3F000000, 0x0, 0x8CBB5B82, 0xB082F15D, 0x8DDD5B82, 0xB482A25D, 0x82CC95CF, 0x5B82D682,
    0xF15D8D58, 0x5B82B182, 0xA45D82F0, 0x835A815B, 0x837582B9, 0x82B882C9, 0xA914F82, 0xCC89E696,
    0xCA82C996, 0xDF5B82E0, 0x82C75D82, 0xE882DC82, 0xB7814282, 0xE682EB82, 0xB582A282, 0xC582B782,
    0xA93F0A00, lbl_3_data_C8__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_104__fzgx_offset_0, 0x53656C65,
    0x63746564, 0x20706172, 0x74732061, 0x6E642070, 0x696C6F74, 0x2E0A5361, 0x76652061, 0x6E642072,
    0x65747572, 0x6E20746F, 0xA746865, 0x20707265, 0x76696F75, 0x73207363, 0x7265656E, 0x2E204F4B,
    0x3F000000, 0x8CBB5B82, 0xB082F15D, 0x8DDD5B82, 0xB482A25D, 0x82CC8370, 0x815B8363, 0x81418370,  /* fzgx-allow: A1 retail data bytes */
    0x8343838D, 0x83628367, 0x82C98C88, 0x92E882B5, 0x82DC82B7, 0x81420A83, 0x5A815B83, 0x7582B582,  /* fzgx-allow: A1 retail data bytes */
    0xC4914F82, 0xCC89E696, 0xCA82C996, 0xDF5B82E0, 0x82C75D82, 0xE882DC82, 0xB7814282, 0xE682EB82,
    0xB582A282, 0xC582B782, 0xA93F0A00, lbl_3_data_178__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0,
    lbl_3_data_1C0__fzgx_offset_0, 0x53656C65, 0x63742074, 0x68652063, 0x75727265, 0x6E742063, 0x6F6C6F72, 0x2E0A5361,
    0x76652061, 0x6E642072, 0x65747572, 0x6E20746F, 0xA746865, 0x20707265, 0x76696F75, 0x73207363,
    0x7265656E, 0x2E204F4B, 0x3F000000, 0x8CBB5B82, 0xB082F15D, 0x8DDD5B82, 0xB482A25D, 0x82CC834A,
    0x8389815B, 0x82C98C88, 0x92E882B5, 0x82DC82B7, 0x81420A83, 0x5A815B83, 0x7582B582, 0xC4914F82,  /* fzgx-allow: A1 retail data bytes */
    0xCC89E696, 0xCA82C996, 0xDF5B82E0, 0x82C75D82, 0xE882DC82, 0xB7814282, 0xE682EB82, 0xB582A282,
    0xC582B782, 0xA93F0A00, lbl_3_data_240__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_288__fzgx_offset_0,
    0x53617665, 0x20637572, 0x72656E74, 0x20636861, 0x6E676573, 0x2E204F4B, 0x3F000000, 0x8CBB5B82,
    0xB082F15D, 0x8DDD5B82, 0xB482A25D, 0x82CC95CF, 0x5B82D682, 0xF15D8D58, 0x5B82B182, 0xA45D82F0,
    0x835A815B, 0x837582B5, 0x82DC82B7, 0x81420A82, 0xE682EB82, 0xB582A282, 0xC582B782, 0xA93F0000,  /* fzgx-allow: A1 retail data bytes */
    lbl_3_data_2FC__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_318__fzgx_offset_0, 0x54686572, 0x65206172,
    0x65202564, 0x20667265, 0x6520626C, 0x6F636B73, 0x206F6620, 0x73706163, 0x650A6F6E, 0x20746865,
    0x204D656D, 0x6F727920, 0x43617264, 0x20696E20, 0x534C4F54, 0x2E000000, 0x534C4F54, 0x82CC8381,
    0x8382838A, 0x815B834A, 0x815B8368, 0x82CD0A25, 0x64837583, 0x8D836283, 0x4E82CC8B, 0xF35B82A0,  /* fzgx-allow: A1 retail data bytes */
    0x5D82AB82, 0xAA82A082, 0xE882DC82, 0xB7000000, lbl_3_data_374__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0,
    lbl_3_data_100__fzgx_offset_0, lbl_3_data_3B4__fzgx_offset_0, 0x47617261, 0x67652044, 0x61746120, 0x77617320, 0x6E6F7420, 0x73617665,
    0x642E0000, 0x834B838C, 0x815B8357, 0x8366815B, 0x835E82CD, 0x835A815B, 0x837582B3, 0x82EA82DC,  /* fzgx-allow: A1 retail data bytes */
    0x82B982F1, 0x82C582B5, 0x82BD0000, lbl_3_data_404__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0,
    lbl_3_data_420__fzgx_offset_0, 0x54686572, 0x65206973, 0x206E6F74, 0x20656E6F, 0x75676820, 0x66726565, 0x20737061,
    0x6365206F, 0x6E207468, 0x65204D65, 0x6D6F7279, 0x20436172, 0x6420696E, 0x20534C4F, 0x542E0A54,
    0x6F207361, 0x76652046, 0x2D5A4552, 0x4F204758, 0x20476172, 0x61676520, 0x44617461, 0x2C20796F,
    0x75206E65, 0x65642061, 0x74206C65, 0x61737420, 0x31206672, 0x65652066, 0x696C6520, 0x616E640A,
    0x31382066, 0x72656520, 0x626C6F63, 0x6B732E20, 0x28546F20, 0x6D616E61, 0x67652066, 0x696C6573,
    0x206F6E20, 0x74686520, 0x4D656D6F, 0x72792043, 0x6172642C, 0x20706C65, 0x61736520, 0x676F2074,
    0x6F0A7468, 0x65204E69, 0x6E74656E, 0x646F2047, 0x616D6543, 0x75626520, 0x4D656D6F, 0x72792043,
    0x61726420, 0x6D616E61, 0x67656D65, 0x6E742073, 0x63726565, 0x6E2E2900, 0x534C4F54, 0x82CC8381,
    0x8382838A, 0x815B834A, 0x815B8368, 0x82C982CD, 0x8BF382AB, 0x976597CA, 0x82AA82C8, 0x82A282A9,  /* fzgx-allow: A1 retail data bytes */
    0x81418374, 0x83408343, 0x838B9094, 0x82CC90A7, 0x8CC082F0, 0xA897A82, 0xA682C482, 0xB582DC82,  /* fzgx-allow: A1 retail data bytes */
    0xA282DC82, 0xB7814283, 0x5A815B83, 0x7582B782, 0xE982C982, 0xCD8FAD82, 0xC882AD82, 0xC682E083,
    0x74834083, 0x43838B31, 0x82C282C6, 0xA313883, 0x75838D83, 0x62834E95, 0x4B977682, 0xC582B781,
    0x42288381, 0x8382838A, 0x815B834A, 0x815B8368, 0x82CC93E0, 0x976582F0, 0x90AE979D, 0x82B782E9,  /* fzgx-allow: A1 retail data bytes */
    0x82C982CD, 0x81410A96, 0x7B91CC82, 0xCC838183, 0x82838A81, 0x5B834A81, 0x5B836889, 0xE696CA82,  /* fzgx-allow: A1 retail data bytes */
    0xC58D7382, 0xC882C182, 0xC482AD82, 0xBE82B382, 0xA2290000, lbl_3_data_460__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0,
    lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_554__fzgx_offset_0, 0x54686520, 0x4D656D6F, 0x72792043, 0x61726420, 0x696E2053,
    0x4C4F540A, 0x69732063, 0x6F727275, 0x70746564, 0x20616E64, 0x2063616E, 0x6E6F7420, 0x62652075,
    0x7365642E, 0x0, 0x83478393, 0x8352815B, 0x836882AA, 0x82A882A9, 0x82B582A2, 0x82C582B7,
    0x82E60000, lbl_3_data_648__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_684__fzgx_offset_0, 0x54686520,
    0x4D656D6F, 0x72792043, 0x61726420, 0x696E2053, 0x4C4F540A, 0x69732064, 0x616D6167, 0x65642061,
    0x6E642063, 0x616E6E6F, 0x74206265, 0x20757365, 0x642E0000, 0x534C4F54, 0x82CC8381, 0x8382838A,
    0x815B834A, 0x815B8368, 0x82CD8141, 0x8366815B, 0x835E82AA, 0xA82B182, 0xED82EA82, 0xC482A282,  /* fzgx-allow: A1 retail data bytes */
    0xE982CC82, 0xC58E675B, 0x82B55D97, 0x705B82E6, 0x82A45D82, 0xC582AB82, 0xDC82B982, 0xF1814200,
    lbl_3_data_6B8__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_6F0__fzgx_offset_0, 0x506C6561, 0x73652069,
    0x6E736572, 0x74206120, 0x66756E63, 0x74696F6E, 0x616C204D, 0x656D6F72, 0x79204361, 0x72642069,
    0x6E20534C, 0x4F542E00, 0x534C4F54, 0x82C98E67, 0x5B82B55D, 0x97705B82, 0xE682A45D, 0x82B782E9,
    0x83818382, 0x838A815B, 0x834A815B, 0x836882F0, 0x82B382B5, 0x82C482AD, 0x82BE82B3, 0x82A20000,
    lbl_3_data_754__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_784__fzgx_offset_0, 0x54686520, 0x64657669,
    0x63652069, 0x6E20534C, 0x4F542069, 0x73206E6F, 0x74207375, 0x70706F72, 0x7465642E, 0xA506C65,
    0x61736520, 0x696E7365, 0x72742061, 0x204D656D, 0x6F727920, 0x43617264, 0x2E000000, 0x534C4F54,
    0x82C982CD, 0x83818382, 0x838A815B, 0x834A815B, 0x836888C8, 0x5B82A25D, 0x8A4F5B82, 0xAA82A25D,
    0x82CC82E0, 0x82CC82AA, 0xA82B382, 0xB382C182, 0xC482A282, 0xDC82B781, 0x42000000, lbl_3_data_7D4__fzgx_offset_0,
    lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_818__fzgx_offset_0, 0x506C6561, 0x73652073, 0x656C6563,
    0x74207468, 0x65204D65, 0x6D6F7279, 0x20436172, 0x6420536C, 0x6F742074, 0x6F206265, 0x20757365,
    0x642E0000, 0x8E675B82, 0xB55D9770, 0x5B82E682, 0xA45D82B7, 0x82E98381, 0x8382838A, 0x815B834A,  /* fzgx-allow: A1 retail data bytes */
    0x815B8368, 0x8358838D, 0x83628367, 0x82F00A91, 0x495B82A6, 0x82E75D82, 0xF182C582, 0xAD82BE82,  /* fzgx-allow: A1 retail data bytes */
    0xB382A200, lbl_3_data_870__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_8A0__fzgx_offset_0, 0x839F8163,
    0x436F6E74, 0x696E7565, 0x20776974, 0x686F7574, 0x20736176, 0x696E670A, 0x83B28163, 0x54727920,
    0x61676169, 0x6E000000, lbl_3_data_8F8__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0,
    0x47617261, 0x67652044, 0x61746120, 0x63616E6E, 0x6F742062, 0x65207361, 0x7665642E, 0xA436F6E,
    0x74696E75, 0x65207769, 0x74686F75, 0x74207361, 0x76696E67, 0x3F000000, 0x82B182CC, 0x82DC82DC,
    0x82C582CD, 0x8141834B, 0x838C815B, 0x83578366, 0x815B835E, 0x82F00A83, 0x5A815B83, 0x7582C582,  /* fzgx-allow: A1 retail data bytes */
    0xAB82DC82, 0xB982F182, 0xAA82E682, 0xEB82B582, 0xA282C582, 0xB782A93F, 0x0, lbl_3_data_93C__fzgx_offset_0,
    lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_974__fzgx_offset_0, 0x4E6F204D, 0x656D6F72, 0x79204361,
    0x72642077, 0x61732064, 0x65746563, 0x7465642E, 0xA476172, 0x61676520, 0x44617461, 0x20636F75,
    0x6C64206E, 0x6F742062, 0x65206C6F, 0x61646564, 0x2E000000, 0x83818382, 0x838A815B, 0x834A815B,
    0x836882AA, 0x8CA95B82, 0xDD5D82C2, 0x82A982E8, 0x82DC82B9, 0x82F18142, 0xA834B83, 0x8C815B83,
    0x57836681, 0x5B835E82, 0xF0838D81, 0x5B836882, 0xC582AB82, 0xDC82B982, 0xF182C582, 0xB582BD81,
    0x42000000, lbl_3_data_9D0__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_A10__fzgx_offset_0, 0x47617261,
    0x67652044, 0x61746120, 0x77617320, 0x6E6F7420, 0x6C6F6164, 0x65642E00, 0x834B838C, 0x815B8357,  /* fzgx-allow: A1 retail data bytes */
    0x8366815B, 0x835E82CD, 0x838D815B, 0x836882B3, 0x82EA82DC, 0x82B982F1, 0x82C582B5, 0x82BD8142,
    0x0, lbl_3_data_A78__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_A94__fzgx_offset_0, 0x47617261,
    0x67652044, 0x61746120, 0x77617320, 0x6E6F7420, 0x63726561, 0x7465642E, 0x0, 0x834B838C,
    0x815B8357, 0x8366815B, 0x835E82CD, 0x8DEC5B82, 0xB382AD5D, 0x90AC5B82, 0xB982A25D, 0x82B382EA,  /* fzgx-allow: A1 retail data bytes */
    0x82DC82B9, 0x82F182C5, 0x82B582BD, 0x81420000, lbl_3_data_AD8__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0,  /* fzgx-allow: A1 retail data bytes */
    lbl_3_data_100__fzgx_offset_0, lbl_3_data_AF8__fzgx_offset_0, 0x54686572, 0x65206973, 0x206E6F20, 0x47617261, 0x67652044, 0x61746120,
    0x6F6E2074, 0x6865204D, 0x656D6F72, 0x790A4361, 0x72642069, 0x6E20534C, 0x4F542E20, 0x576F756C,
    0x6420796F, 0x75206C69, 0x6B652074, 0x6F206372, 0x65617465, 0xA476172, 0x61676520, 0x44617461,
    0x206F6E20, 0x74686520, 0x4D656D6F, 0x72792043, 0x61726420, 0x696E2053, 0x4C4F543F, 0xA283120,
    0x66726565, 0x2066696C, 0x6520616E, 0x64203138, 0x20667265, 0x6520626C, 0x6F636B73, 0x20617265,
    0x20726571, 0x75697265, 0x642E2900, 0x534C4F54, 0x82CC8381, 0x8382838A, 0x815B834A, 0x815B8368,  /* fzgx-allow: A1 retail data bytes */
    0x82C982CD, 0x834B838C, 0x815B8357, 0x8366815B, 0x835E82AA, 0xA82A082, 0xE882DC82, 0xB982F181,  /* fzgx-allow: A1 retail data bytes */
    0x42534C4F, 0x5482CC83, 0x81838283, 0x8A815B83, 0x4A815B83, 0x6882C90A, 0x834B838C, 0x815B8357,  /* fzgx-allow: A1 retail data bytes */
    0x8366815B, 0x835E82F0, 0x8DEC5B82, 0xB382AD5D, 0x90AC5B82, 0xB982A25D, 0x82B582C4, 0x82E082E6,
    0x82EB82B5, 0x82A282C5, 0x82B782A9, 0x3F0A2831, 0x38837583, 0x8D836283, 0x4E8E675B, 0x82B55D97,
    0x705B82E6, 0x82A45D82, 0xB582DC82, 0xB7290000, lbl_3_data_B44__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0,
    lbl_3_data_100__fzgx_offset_0, lbl_3_data_BE8__fzgx_offset_0, 0x4F6E6365, 0x20796F75, 0x27726520, 0x72656164, 0x792C2070, 0x72657373,
    0x20746865, 0x20839F20, 0x42757474, 0x6F6E2E0A, 0x50726573, 0x73207468, 0x652083A0, 0x20427574,
    0x746F6E20, 0x746F2063, 0x616E6365, 0x6C2E0000, 0x8F805B82, 0xB682E35D, 0x94F55B82, 0xF182D15D,
    0x82AA82C5, 0x82AB82BD, 0x82E7839F, 0x82F0899F, 0x5B82A85D, 0x82B582C4, 0x82AD82BE, 0x82B382A2,
    0x81420A83, 0xA082C583, 0x4C838383, 0x93835A83, 0x8B82B582, 0xDC82B781, 0x42000000, lbl_3_data_CA4__fzgx_offset_0,  /* fzgx-allow: A1 retail data bytes */
    lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_CEC__fzgx_offset_0, 0x43616E63, 0x656C204D, 0x656D6F72,
    0x79204361, 0x7264206F, 0x70657261, 0x74696F6E, 0x732E0000, 0x83818382, 0x838A815B, 0x834A815B,
    0x836882CC, 0x8DEC5B82, 0xB382AC5D, 0x8BC65B82, 0xE582A45D, 0x82F0834C, 0x83838393, 0x835A838B,
    0x82B582DC, 0x82B582BD, 0x81420000, lbl_3_data_D50__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0,  /* fzgx-allow: A1 retail data bytes */
    lbl_3_data_D70__fzgx_offset_0, 0x506C6561, 0x73652050, 0x72657373, 0x20746865, 0x20839F20, 0x42757474, 0x6F6E2E00,
    0x839F82F0, 0x899F5B82, 0xA85D82B5, 0x82C482AD, 0x82BE82B3, 0x82A28142, 0x0, lbl_3_data_DC0__fzgx_offset_0,
    lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_DDC__fzgx_offset_0, 0x59455300, 0x82CD82A2, 0x0,
    lbl_3_data_E10__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_E14__fzgx_offset_0, 0x4E4F0000, 0x82A282A2,
    0x82A60000, lbl_3_data_E34__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_E38__fzgx_offset_0, 0x536C6F74,
    0x20410000, 0x8358838D, 0x83628367, 0x41000000, 0x536C6F74, 0x20420000, 0x8358838D, 0x83628367,
    0x42000000, lbl_3_data_E58__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_E60__fzgx_offset_0, lbl_3_data_E6C__fzgx_offset_0,
    lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_E74__fzgx_offset_0, 0x436C6561, 0x72696E67, 0x20726567,
    0x69737472, 0x6174696F, 0x6E2E204F, 0x4B3F0000, 0x936F5B82, 0xC682A45D, 0x985E5B82, 0xEB82AD5D,
    0x82F0834E, 0x838A8341, 0x82B582DC, 0x82B78142, 0xA82E682, 0xEB82B582, 0xA282C582, 0xB782A93F,
    0x0, lbl_3_data_EB0__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_ECC__fzgx_offset_0, 0x1000021,
    0x1000041, 0x1000081, 0x1000101, 0x1000011, 0x1000011, 0x1000101, 0x1000081, 0x1000041,
    0x1000021, 0x1000011, 0x1000011, 0x1000041, 0x1000041, 0x1000101, 0x1000101, 0x1000101,
    0xFFFFFFFF, 0x1000011, 0x1000011, 0x1000011, 0x1000021, 0x1000021, 0x1000021, 0x1000021,
    0x1000041, 0x1000041, 0x1000081, 0x1000081, 0x1000101, 0x1000101, 0x1000101, 0x1000041,
    0x1000041, 0xFFFFFFFF, 0x1000021, 0x1000021, 0x1000081, 0x1000101, 0x1000041, 0x1000011,
    0x1000011, 0x1000041, 0x1000081, 0x1000101, 0x1000021, 0x1000081, 0x1000101, 0x1000011,
    0x1000021, 0x1000101, 0x1000081, 0x1000041, 0x1000041, 0xFFFFFFFF, 0x100002F, 0x100001F,
    0x100004F, 0x100001F, 0x100002F, 0x100001F, 0x100004F, 0x100002F, 0xFFFFFFFF, 0x100002F,
    0x100010F, 0x100002F, 0x100001F, 0x100004F, 0x100008F, 0x100008F, 0x100001F, 0xFFFFFFFF,
    0x100008F, 0x100010F, 0x100001F, 0x100010F, 0x100008F, 0x100002F, 0x100010F, 0x100001F,
    0xFFFFFFFF, 0x100004F, 0x100004F, 0x100001F, 0x100010F, 0x100008F, 0x100001F, 0x100002F,
    0x100004F, 0xFFFFFFFF, 0x100010F, 0x100001F, 0x100002F, 0x100008F, 0x100008F, 0x100010F,
    0x100001F, 0x100002F, 0xFFFFFFFF, 0x1000011, 0x1000081, 0x1000101, 0x1000081, 0x1000011,
    0x1000041, 0x1000021, 0x1000011, 0x1000081, 0x1000101, 0x1000081, 0x1000101, 0x1000011,
    0x1000021, 0x1000011, 0x1000021, 0x1000011, 0xFFFFFFFF, 0x1000021, 0x1000021, 0x1000021,
    0x1000041, 0x1000021, 0x1000021, 0x1000021, 0x1000041, 0x1000011, 0x1000011, 0x1000081,
    0x1000101, 0x1000081, 0x1000101, 0x1000081, 0x1000101, 0xFFFFFFFF, lbl_3_data_F18__fzgx_offset_0, lbl_3_data_F60__fzgx_offset_0,
    lbl_3_data_FA4__fzgx_offset_0, lbl_3_data_FF4__fzgx_offset_0, lbl_3_data_1018__fzgx_offset_0, lbl_3_data_103C__fzgx_offset_0, lbl_3_data_1060__fzgx_offset_0, lbl_3_data_1084__fzgx_offset_0, lbl_3_data_10A8__fzgx_offset_0, lbl_3_data_10F0__fzgx_offset_0,
    0xA, lbl_3_data_1134__fzgx_offset_0, 0x76656869, 0x636C652F, 0x76656869, 0x636C655F, 0x73656C2E, 0x6172632E,
    0x6C7A0000, 0x76656869, 0x636C655F, 0x70617274, 0x732F7061, 0x7274735F, 0x616C6C2E, 0x6172632E,
    0x6C7A0000, 0x25732F73, 0x656C7374, 0x25303264, 0x2E74706C, 0x2E6C7A00, 0x73746167, 0x65000000,
    0x25732F73, 0x656C7374, 0x25303264, 0x2E676D61, 0x2E6C7A00, 0x10000, 0xFFFFFFFF, 0xFFFFFFFF
}};
#ifdef __MWERKS__
static union { struct { u32 w_0[29]; void *p_74[3]; u32 w_80[8]; void *p_A0[3]; u32 w_AC[8]; void *p_CC[3]; u32 w_D8[8]; void *p_F8[3]; u32 w_104[8]; void *p_124[3]; u32 w_130[8]; void *p_150[3]; u32 w_15C[8]; void *p_17C[3]; u32 w_188[8]; void *p_1A8[3]; u32 w_1B4[8]; void *p_1D4[3]; u32 w_1E0[8]; void *p_200[3]; u32 w_20C[8]; void *p_22C[3]; u32 w_238[8]; void *p_258[3]; u32 w_264[8]; void *p_284[3]; u32 w_290[8]; void *p_2B0[3]; u32 w_2BC[8]; void *p_2DC[3]; u32 w_2E8[8]; void *p_308[3]; u32 w_314[8]; void *p_334[3]; u32 w_340[8]; void *p_360[3]; u32 w_36C[8]; void *p_38C[3]; u32 w_398[8]; void *p_3B8[3]; u32 w_3C4[8]; void *p_3E4[3]; u32 w_3F0[9]; void *p_414[30]; u32 w_48C[4]; } r; u32 w[295]; u8 v[0x1678 - 0x11DC]; } fzgx_pool_init_fzgx_obj_lbl_3_data_11DC = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    FZGX_BE32_WORD(0x63757374), FZGX_BE32_WORD(0x6F6D697A), FZGX_BE32_WORD(0x652E6300), 0x44726177, 0x4F726453, 0x79730000, 0x53746172, 0x74204375,
    0x73746F6D, 0x697A6520, 0x3A202564, 0xA000000, 0x4C696768, 0x744D6169, 0x6E000000, 0x456E6420,
    0x20204375, 0x73746F6D, 0x697A6520, 0x3A202564, 0xA000000, 0x534D445F, 0x43555354, 0x5F544F50,
    0x0, 0x0, 0x0, 0x0, 0x0, fn_1_12B4__fzgx_offset_0, fn_1_12FC__fzgx_offset_0, fn_1_1300__fzgx_offset_0,
    0x534D445F, 0x43555354, 0x5F4D454E, 0x55000000, 0x0, 0x0, 0x0, 0x0,
    fn_3_3E58__fzgx_offset_0, fn_3_3F20__fzgx_offset_0, fn_3_41B0__fzgx_offset_0, 0x534D445F, 0x43555354, 0x5F4D454D, 0x43415244, 0x5F534156,
    0x45000000, 0x0, 0x0, fn_3_368C__fzgx_offset_0, fn_3_381C__fzgx_offset_0, fn_3_39F0__fzgx_offset_0, 0x534D445F, 0x43555354,
    0x5F4D454D, 0x43415244, 0x5F4C4F41, 0x44000000, 0x0, 0x0, fn_3_14E4__fzgx_offset_0, fn_3_15A0__fzgx_offset_0,
    fn_3_33A0__fzgx_offset_0, 0x534D445F, 0x43555354, 0x5F474152, 0x41474500, 0x0, 0x0, 0x0,
    0x0, fn_3_4F08__fzgx_offset_0, fn_3_5500__fzgx_offset_0, fn_3_5B9C__fzgx_offset_0, 0x534D445F, 0x43555354, 0x5F465A43, 0x41525F53,
    0x454C0000, 0x0, 0x0, 0x0, fn_3_4380__fzgx_offset_0, fn_3_48E0__fzgx_offset_0, fn_3_4BEC__fzgx_offset_0, 0x534D445F,
    0x43555354, 0x5F474152, 0x4147455F, 0x4D454E55, 0x0, 0x0, 0x0, fn_3_5C4C__fzgx_offset_0,
    fn_3_5C8C__fzgx_offset_0, fn_3_5CBC__fzgx_offset_0, 0x534D445F, 0x43555354, 0x5F454D42, 0x5F544F50, 0x4D454E55, 0x0,
    0x0, 0x0, fn_3_1304C__fzgx_offset_0, fn_3_13050__fzgx_offset_0, fn_3_13054__fzgx_offset_0, 0x534D445F, 0x43555354, 0x5F454D42,
    0x5F4D454E, 0x55000000, 0x0, 0x0, 0x0, fn_3_13058__fzgx_offset_0, fn_3_1305C__fzgx_offset_0, fn_3_13060__fzgx_offset_0,
    0x534D445F, 0x43555354, 0x5F454D42, 0x5F4D414B, 0x45520000, 0x0, 0x0, 0x0,
    fn_3_130C8__fzgx_offset_0, fn_3_1349C__fzgx_offset_0, fn_3_1338C__fzgx_offset_0, 0x534D445F, 0x43555354, 0x5F454D42, 0x5F50524F, 0x0,
    0x0, 0x0, 0x0, fn_3_13064__fzgx_offset_0, fn_3_13068__fzgx_offset_0, fn_3_1306C__fzgx_offset_0, 0x534D445F, 0x43555354,
    0x5F454D42, 0x5F4D454D, 0x0, 0x0, 0x0, 0x0, fn_3_13070__fzgx_offset_0, fn_3_13074__fzgx_offset_0,
    fn_3_13078__fzgx_offset_0, 0x534D445F, 0x43555354, 0x5F53484F, 0x505F4D45, 0x4E550000, 0x0, 0x0,
    0x0, fn_3_7038__fzgx_offset_0, fn_3_7594__fzgx_offset_0, fn_3_7688__fzgx_offset_0, 0x534D445F, 0x43555354, 0x5F504153, 0x54450000,
    0x0, 0x0, 0x0, 0x0, fn_3_11FF0__fzgx_offset_0, fn_3_12910__fzgx_offset_0, fn_3_12B14__fzgx_offset_0, 0x534D445F,
    0x43555354, 0x5F4D4143, 0x48494E45, 0x5F4E414D, 0x45000000, 0x0, 0x0, fn_3_7770__fzgx_offset_0,
    fn_3_77B0__fzgx_offset_0, fn_3_7864__fzgx_offset_0, 0x534D445F, 0x43555354, 0x5F50494C, 0x4F545F53, 0x454C0000, 0x0,
    0x0, 0x0, fn_3_7868__fzgx_offset_0, fn_3_786C__fzgx_offset_0, fn_3_7870__fzgx_offset_0, 0x534D445F, 0x43555354, 0x5F504152,
    0x54535F43, 0x55535400, 0x0, 0x0, 0x0, fn_3_7E5C__fzgx_offset_0, fn_3_8A90__fzgx_offset_0, fn_3_9710__fzgx_offset_0,
    0x534D445F, 0x43555354, 0x5F434F4C, 0x43485F4D, 0x454E5500, 0x0, 0x0, 0x0,
    fn_3_990C__fzgx_offset_0, fn_3_A12C__fzgx_offset_0, fn_3_ACF4__fzgx_offset_0, 0x534D445F, 0x43555354, 0x5F434152, 0x5F53484F, 0x505F4D45,
    0x4E550000, 0x0, 0x0, fn_3_AE74__fzgx_offset_0, fn_3_B5FC__fzgx_offset_0, fn_3_B6E4__fzgx_offset_0, 0x534D445F, 0x43555354,
    0x5F53484F, 0x505F544F, 0x50000000, 0x0, 0x0, 0x0, fn_3_61B8__fzgx_offset_0, fn_3_6270__fzgx_offset_0,
    fn_3_6540__fzgx_offset_0, 0x534D445F, 0x43555354, 0x5F495445, 0x4D5F5348, 0x4F500000, 0x0, 0x0,
    0x0, fn_3_680C__fzgx_offset_0, fn_3_6D2C__fzgx_offset_0, fn_3_6E14__fzgx_offset_0, 0x534C4F54, 0x0, 0x25730000, 0x43757374,
    0x6F6D697A, 0x654D656D, 0x63617264, 0x44697370, 0x0, fn_3_15A0__fzgx_offset_114, fn_3_15A0__fzgx_offset_158, fn_3_15A0__fzgx_offset_574,
    fn_3_15A0__fzgx_offset_580, fn_3_15A0__fzgx_offset_CCC, fn_3_15A0__fzgx_offset_CE4, fn_3_15A0__fzgx_offset_AFC, fn_3_15A0__fzgx_offset_B1C, fn_3_15A0__fzgx_offset_D14, fn_3_15A0__fzgx_offset_D3C, fn_3_15A0__fzgx_offset_D88,
    fn_3_15A0__fzgx_offset_D98, fn_3_15A0__fzgx_offset_DB0, fn_3_15A0__fzgx_offset_DEC, fn_3_15A0__fzgx_offset_E0C, fn_3_15A0__fzgx_offset_12D8, fn_3_15A0__fzgx_offset_12F8, fn_3_15A0__fzgx_offset_1570, fn_3_15A0__fzgx_offset_10B4,
    fn_3_15A0__fzgx_offset_10DC, fn_3_15A0__fzgx_offset_1110, fn_3_15A0__fzgx_offset_1130, fn_3_15A0__fzgx_offset_1720, fn_3_15A0__fzgx_offset_1738, fn_3_15A0__fzgx_offset_1934, fn_3_15A0__fzgx_offset_1ACC, fn_3_15A0__fzgx_offset_61C,
    fn_3_15A0__fzgx_offset_644, fn_3_15A0__fzgx_offset_8EC, fn_3_15A0__fzgx_offset_90C, 0x43445F50, 0x61727473, 0x53656C44, 0x69737000
}};
#endif
static union { u8 v[0x18A4 - 0x1678]; u32 w[139]; } fzgx_pool_init_fzgx_obj_lbl_3_data_1678 = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    0x43, 0x44, 0x5F, 0x43, 0x6F, 0x6C, 0x43, 0x68, 0x67, 0x44, 0x69, 0x73, 0x70, 0x00, 0x00, 0x00,
    0x43, 0x44, 0x5F, 0x46, 0x5A, 0x43, 0x61, 0x72, 0x53, 0x65, 0x6C, 0x44, 0x69, 0x73, 0x70, 0x00,
    0x43, 0x44, 0x5F, 0x53, 0x61, 0x76, 0x65, 0x4E, 0x6F, 0x53, 0x65, 0x6C, 0x00, 0x00, 0x00, 0x00,
    0x43, 0x44, 0x5F, 0x53, 0x68, 0x6F, 0x70, 0x54, 0x6F, 0x70, 0x44, 0x69, 0x73, 0x70, 0x00, 0x00,
    0x02, 0x03, 0x00, 0x5F, 0x83, 0x4B, 0x83, 0x8C, 0x81, 0x5B, 0x83, 0x57, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x02, 0x04, 0x00, 0x64, 0x83, 0x47, 0x83, 0x93, 0x83, 0x75, 0x83, 0x8C,
    0x83, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x05, 0x00, 0x6E, 0x83, 0x56, 0x83, 0x87,
    0x83, 0x62, 0x83, 0x76, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0xFF,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x02, 0x03, 0x00, 0x61, 0x83, 0x47, 0x83, 0x66, 0x83, 0x42, 0x83, 0x62, 0x83, 0x67, 0x83, 0x4A,
    0x81, 0x5B, 0x82, 0x50, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x02, 0x04, 0x00, 0x61, 0x83, 0x47, 0x83, 0x66, 0x83, 0x42, 0x83, 0x62,
    0x83, 0x67, 0x83, 0x4A, 0x81, 0x5B, 0x82, 0x51, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x05, 0x00, 0x61, 0x83, 0x47, 0x83, 0x66,
    0x83, 0x42, 0x83, 0x62, 0x83, 0x67, 0x83, 0x4A, 0x81, 0x5B, 0x82, 0x52, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x06, 0x00, 0x61,
    0x83, 0x47, 0x83, 0x66, 0x83, 0x42, 0x83, 0x62, 0x83, 0x67, 0x83, 0x4A, 0x81, 0x5B, 0x82, 0x53,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x81, 0x84, 0x00, 0x00, 0x43, 0x75, 0x73, 0x74, 0x6F, 0x6D, 0x69, 0x7A,
    0x65, 0x54, 0x6F, 0x70, 0x44, 0x69, 0x73, 0x70, 0x00, 0x00, 0x00, 0x00, 0x02, 0x03, 0x00, 0x6C,
    0x83, 0x4A, 0x83, 0x89, 0x81, 0x5B, 0x83, 0x60, 0x83, 0x46, 0x83, 0x93, 0x83, 0x57, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x02, 0x04, 0x00, 0x6B, 0x83, 0x7D, 0x83, 0x56, 0x83, 0x93, 0x83, 0x4A, 0x83, 0x58, 0x83, 0x5E,
    0x83, 0x7D, 0x83, 0x43, 0x83, 0x59, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x02, 0x05, 0x00, 0x68, 0x83, 0x47, 0x83, 0x93, 0x83, 0x75, 0x83, 0x8C,
    0x83, 0x80, 0x82, 0xCC, 0x82, 0xCD, 0x82, 0xE8, 0x82, 0xC2, 0x82, 0xAF, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0xFF
}};
static union { char v[0xC]; u32 w[3]; } fzgx_pool_init_fzgx_obj_lbl_3_data_18A4 = {"vehicle/"};
static union { char v[0x10]; u32 w[4]; } fzgx_pool_init_fzgx_obj_lbl_3_data_18B0 = {"carcmntex.tpl"};
static union { char v[0x10]; u32 w[4]; } fzgx_pool_init_fzgx_obj_lbl_3_data_18C0 = {"..\0" "\0" "chara\0" "\0" "\0" "%s_f"};
#define fzgx_obj_lbl_3_data_0 fzgx_pool_init_fzgx_obj_lbl_3_data_0.v
#ifdef __MWERKS__
#define fzgx_obj_lbl_3_data_A8 fzgx_pool_init_fzgx_obj_lbl_3_data_A8.v
#endif
#define fzgx_obj_lbl_3_data_B4 fzgx_pool_init_fzgx_obj_lbl_3_data_B4.v
#ifdef __MWERKS__
#define fzgx_obj_lbl_3_data_B8 fzgx_pool_init_fzgx_obj_lbl_3_data_B8.v
#endif
#define fzgx_obj_lbl_3_data_BC fzgx_pool_init_fzgx_obj_lbl_3_data_BC.v
#ifdef __MWERKS__
#define fzgx_obj_lbl_3_data_11DC fzgx_pool_init_fzgx_obj_lbl_3_data_11DC.v
#else
#define fzgx_obj_lbl_3_data_11DC lbl_3_data_11DC__fzgx_owner
#endif
#define fzgx_obj_lbl_3_data_1678 fzgx_pool_init_fzgx_obj_lbl_3_data_1678.v
#define fzgx_obj_lbl_3_data_18A4 fzgx_pool_init_fzgx_obj_lbl_3_data_18A4.v
#define fzgx_obj_lbl_3_data_18B0 fzgx_pool_init_fzgx_obj_lbl_3_data_18B0.v
#define fzgx_obj_lbl_3_data_18C0 fzgx_pool_init_fzgx_obj_lbl_3_data_18C0.v
#pragma section code_type ".fzgxpool"
void fzgx_data_layout(void);
#pragma section code_type ".text"
#ifdef __MWERKS__
extern s16 lbl_1_bss_966;
#endif
extern void fn_3_273F4(void);
extern void fn_80008BA8(void *, void *, u32);
extern void fn_80008BEC(void *, int, u32);
extern s16 fn_1_80CC4(u8, s32, s32, void *);
extern void fn_1_12AB38(void *);
extern void *fn_1_D3884(void *);
extern void fn_1_14DB48(u32 *, void *, u32);
extern s32 fn_8006FDEC(void);
extern s32 fn_1_3F8C(char *, void *, void *, u32);
extern void fn_1_4A00(s32, u8, void *);
extern void fn_1_151BDC(void *);
extern void *fn_1_45D0(int, s32, const char *, int);
extern void *fn_1_7F254(void *, s16);
extern int fn_1_FD844(void *, void *);
extern void fn_1_FE004(void);
extern void fn_1_FDC00(void *, void *, f32);
extern void fn_1_FDEC8(void *, void *);
extern int fn_1_FD324(void *);
#pragma section code_type ".fzgxpool"
void fn_3_990C_fzgx_bss_layout(void);
#pragma section code_type ".text"
void fn_3_990C(void);
#undef fzgx_obj_lbl_3_data_0
#undef fzgx_obj_lbl_3_data_A8
#undef fzgx_obj_lbl_3_data_B4
#undef fzgx_obj_lbl_3_data_B8
#undef fzgx_obj_lbl_3_data_BC
#undef fzgx_obj_lbl_3_data_11DC
#undef fzgx_obj_lbl_3_data_1678
#undef fzgx_obj_lbl_3_data_18A4
#undef fzgx_obj_lbl_3_data_18B0
#undef fzgx_obj_lbl_3_data_18C0
#include "types.h"
#include "rel/customize/globals.h"
#include "layout_check.h"
typedef struct {
    u32 data[2];
} SelSlot;
typedef struct {
    u32 unk_0;
    union {
        SelSlot slot[3];
        struct {
            SelSlot slot2[2];
            u8 pad_14[0x4];
            s16 cur;
            u8 pad_1A[0x2];
        } n;
    } u;
    u8 pad_1C[0xC6 - 0x1C];
    s16 sel[3];
    s16 level;
    u8 pad_CE[0x2];
} SelState;
CHECK_SIZE_FIXED(SelState, 0xD0);
CHECK_OFFSET_FIXED(SelState, u.n.cur, 0x18);
CHECK_OFFSET_FIXED(SelState, sel, 0xC6);
typedef struct {
    f32 unk_0;
    u8 pad_4[0x1C];
} Entry_BF0; /* Objects of this TU's .bss, defined here so they share one section base. */
#ifdef __MWERKS__
Obj_3_bss_0 fn_3_9CA8__lbl_3_bss_0;
u32 fn_3_9CA8__lbl_3_bss_8;
s32 fn_3_9CA8__lbl_3_bss_C[3];
s16 fn_3_9CA8__lbl_3_bss_18[4];
SelState fn_3_9CA8__lbl_3_bss_20;
Obj_3_bss_F0 fn_3_9CA8__lbl_3_bss_F0;
#else
FZGX_OWNER(lbl_3_bss_0);
#define fn_3_9CA8__lbl_3_bss_0 (*(Obj_3_bss_0 *)(lbl_3_bss_0__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_8);
#define fn_3_9CA8__lbl_3_bss_8 (*(u32 *)(lbl_3_bss_8__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_C);
#define fn_3_9CA8__lbl_3_bss_C (*(s32 (*)[3])(lbl_3_bss_C__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_18);
#define fn_3_9CA8__lbl_3_bss_18 (*(s16 (*)[4])(lbl_3_bss_18__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_20);
#define fn_3_9CA8__lbl_3_bss_20 (*(SelState *)(lbl_3_bss_20__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_F0);
#define fn_3_9CA8__lbl_3_bss_F0 (*(Obj_3_bss_F0 *)(lbl_3_bss_F0__fzgx_owner + 0x0))
#endif
extern const f64 lbl_3_rodata_268;
extern Entry_BF0 lbl_1_bss_BF0[];
extern u32 lbl_801A66A8;
extern s16 lbl_3_bss_7EC08;
extern u32 lbl_3_bss_243C0[8304];
extern void fn_1_A2D84(u32);
extern u32 fn_1_151E20(u32, s16);
extern void fn_1_151E74(u32 *, s16, int);
extern void fn_80008BA8(void *, void *, u32);
extern s32 memcmp(uptr, uptr, u32); /* Layout primer: touches the .bss objects in retail order (dropped at integration). */
#pragma section RX ".fzgxpool" ".fzgxpool"
__declspec(section ".fzgxpool") void fzgx_primer_fn_3_9CA8(void); /* Nonzero when the edited save entry differs from the stored one. */
inline s32 save_changed(u8 *save);
#define WRAP(v, lo, hi) ((v) > (hi) ? (lo) : ((v) < (lo) ? (hi) : (v)))
inline s32 wrap(s32 v, s32 lo, s32 hi);
#define CLAMP(v, lo, hi) ((v) < (lo) ? (lo) : ((v) > (hi) ? (hi) : (v)))
s32 fn_3_9CA8(void);
#undef WRAP
#undef CLAMP
#include "types.h"
typedef struct fn_3_A12C_Fn153BD8Color {
    u8 r, g, b, a;
} fn_3_A12C_Fn153BD8Color;
typedef struct fn_3_A12C_Vec3 {
    u32 x;
    u32 y;
    u32 z;
} fn_3_A12C_Vec3;
typedef struct fn_3_A12C_BgForObject {
    fn_3_A12C_Vec3 value00;
    fn_3_A12C_Vec3 value0c;
    u8 unk18[0xc];
    u32 value24;
    u8 unk28[0x8];
    f32 value30;
    f32 value34;
    f32 value38;
    f32 value3c;
    u8 unk40[0x30];
    u8 unk70[1];
} fn_3_A12C_BgForObject;
typedef struct {
    u32 flags;       /* 0x00 */
    u8 pad4[0x2];
    s16 controller;  /* 0x06 */
    s16 index;       /* 0x08 */
    u8 padA[0x1A];
    u32 status;      /* 0x24 */
} fn_3_A12C_State;
typedef struct {
    u8 data[0x81C0];
} fn_3_A12C_Save;
extern char lbl_3_data_C8[];
extern char lbl_3_data_100[];
extern char lbl_3_data_104[];
extern char lbl_3_data_1C0[];
extern char lbl_3_data_240[];
extern char lbl_3_data_288[];
extern char lbl_3_data_318[];
extern char lbl_3_data_3B4[];
extern char lbl_3_data_404[];
extern char lbl_3_data_420[];
extern char lbl_3_data_460[];
extern char lbl_3_data_554[];
extern char lbl_3_data_648[];
extern char lbl_3_data_684[];
extern char lbl_3_data_6B8[];
extern char lbl_3_data_6F0[];
extern char lbl_3_data_754[];
extern char lbl_3_data_784[];
#ifdef __MWERKS__
extern u8 fn_1_12B4__fzgx_offset_0[];
extern u8 fn_1_12FC__fzgx_offset_0[];
extern u8 fn_1_1300__fzgx_offset_0[];
extern u8 fn_3_11FF0__fzgx_offset_0[];
extern u8 fn_3_12910__fzgx_offset_0[];
extern u8 fn_3_12B14__fzgx_offset_0[];
extern u8 fn_3_1304C__fzgx_offset_0[];
extern u8 fn_3_13050__fzgx_offset_0[];
extern u8 fn_3_13054__fzgx_offset_0[];
extern u8 fn_3_13058__fzgx_offset_0[];
extern u8 fn_3_1305C__fzgx_offset_0[];
extern u8 fn_3_13060__fzgx_offset_0[];
extern u8 fn_3_13064__fzgx_offset_0[];
extern u8 fn_3_13068__fzgx_offset_0[];
extern u8 fn_3_1306C__fzgx_offset_0[];
extern u8 fn_3_13070__fzgx_offset_0[];
extern u8 fn_3_13074__fzgx_offset_0[];
extern u8 fn_3_13078__fzgx_offset_0[];
extern u8 fn_3_130C8__fzgx_offset_0[];
extern u8 fn_3_1338C__fzgx_offset_0[];
extern u8 fn_3_1349C__fzgx_offset_0[];
extern u8 fn_3_14E4__fzgx_offset_0[];
extern u8 fn_3_15A0__fzgx_offset_0[];
extern u8 fn_3_33A0__fzgx_offset_0[];
extern u8 fn_3_368C__fzgx_offset_0[];
extern u8 fn_3_381C__fzgx_offset_0[];
extern u8 fn_3_39F0__fzgx_offset_0[];
extern u8 fn_3_3E58__fzgx_offset_0[];
extern u8 fn_3_3F20__fzgx_offset_0[];
extern u8 fn_3_41B0__fzgx_offset_0[];
extern u8 fn_3_4380__fzgx_offset_0[];
extern u8 fn_3_48E0__fzgx_offset_0[];
extern u8 fn_3_4BEC__fzgx_offset_0[];
extern u8 fn_3_4F08__fzgx_offset_0[];
extern u8 fn_3_5500__fzgx_offset_0[];
extern u8 fn_3_5B9C__fzgx_offset_0[];
extern u8 fn_3_5C4C__fzgx_offset_0[];
extern u8 fn_3_5C8C__fzgx_offset_0[];
extern u8 fn_3_5CBC__fzgx_offset_0[];
extern u8 fn_3_61B8__fzgx_offset_0[];
extern u8 fn_3_6270__fzgx_offset_0[];
extern u8 fn_3_6540__fzgx_offset_0[];
extern u8 fn_3_680C__fzgx_offset_0[];
extern u8 fn_3_6D2C__fzgx_offset_0[];
extern u8 fn_3_6E14__fzgx_offset_0[];
extern u8 fn_3_7038__fzgx_offset_0[];
extern u8 fn_3_7594__fzgx_offset_0[];
extern u8 fn_3_7688__fzgx_offset_0[];
extern u8 fn_3_7770__fzgx_offset_0[];
extern u8 fn_3_77B0__fzgx_offset_0[];
extern u8 fn_3_7864__fzgx_offset_0[];
extern u8 fn_3_7868__fzgx_offset_0[];
extern u8 fn_3_786C__fzgx_offset_0[];
extern u8 fn_3_7870__fzgx_offset_0[];
extern u8 fn_3_7E5C__fzgx_offset_0[];
extern u8 fn_3_8A90__fzgx_offset_0[];
extern u8 fn_3_9710__fzgx_offset_0[];
extern u8 fn_3_990C__fzgx_offset_0[];
extern u8 fn_3_A12C__fzgx_offset_0[];
extern u8 fn_3_ACF4__fzgx_offset_0[];
extern u8 fn_3_AE74__fzgx_offset_0[];
extern u8 fn_3_B5FC__fzgx_offset_0[];
extern u8 fn_3_B6E4__fzgx_offset_0[];
extern u8 lbl_3_data_100__fzgx_offset_0[];
extern u8 lbl_3_data_1018__fzgx_offset_0[];
extern u8 lbl_3_data_103C__fzgx_offset_0[];
extern u8 lbl_3_data_104__fzgx_offset_0[];
extern u8 lbl_3_data_1060__fzgx_offset_0[];
extern u8 lbl_3_data_1084__fzgx_offset_0[];
extern u8 lbl_3_data_10A8__fzgx_offset_0[];
extern u8 lbl_3_data_10F0__fzgx_offset_0[];
extern u8 lbl_3_data_1134__fzgx_offset_0[];
extern u8 lbl_3_data_240__fzgx_offset_0[];
extern u8 lbl_3_data_288__fzgx_offset_0[];
extern u8 lbl_3_data_2FC__fzgx_offset_0[];
extern u8 lbl_3_data_318__fzgx_offset_0[];
extern u8 lbl_3_data_C8__fzgx_offset_0[];
extern u8 lbl_3_data_E58__fzgx_offset_0[];
extern u8 lbl_3_data_E60__fzgx_offset_0[];
extern u8 lbl_3_data_E6C__fzgx_offset_0[];
extern u8 lbl_3_data_E74__fzgx_offset_0[];
extern u8 lbl_3_data_EB0__fzgx_offset_0[];
extern u8 lbl_3_data_ECC__fzgx_offset_0[];
extern u8 lbl_3_data_F18__fzgx_offset_0[];
extern u8 lbl_3_data_F60__fzgx_offset_0[];
extern u8 lbl_3_data_FA4__fzgx_offset_0[];
extern u8 lbl_3_data_FF4__fzgx_offset_0[];
#else
extern u8 fn_1_12B4__fzgx_offset_0[] __asm__("fn_1_12B4");
extern u8 fn_1_12FC__fzgx_offset_0[] __asm__("fn_1_12FC");
extern u8 fn_1_1300__fzgx_offset_0[] __asm__("fn_1_1300");
extern u8 fn_3_11FF0__fzgx_offset_0[] __asm__("fn_3_11FF0");
extern u8 fn_3_12910__fzgx_offset_0[] __asm__("fn_3_12910");
extern u8 fn_3_12B14__fzgx_offset_0[] __asm__("fn_3_12B14");
extern u8 fn_3_1304C__fzgx_offset_0[] __asm__("fn_3_1304C");
extern u8 fn_3_13050__fzgx_offset_0[] __asm__("fn_3_13050");
extern u8 fn_3_13054__fzgx_offset_0[] __asm__("fn_3_13054");
extern u8 fn_3_13058__fzgx_offset_0[] __asm__("fn_3_13058");
extern u8 fn_3_1305C__fzgx_offset_0[] __asm__("fn_3_1305C");
extern u8 fn_3_13060__fzgx_offset_0[] __asm__("fn_3_13060");
extern u8 fn_3_13064__fzgx_offset_0[] __asm__("fn_3_13064");
extern u8 fn_3_13068__fzgx_offset_0[] __asm__("fn_3_13068");
extern u8 fn_3_1306C__fzgx_offset_0[] __asm__("fn_3_1306C");
extern u8 fn_3_13070__fzgx_offset_0[] __asm__("fn_3_13070");
extern u8 fn_3_13074__fzgx_offset_0[] __asm__("fn_3_13074");
extern u8 fn_3_13078__fzgx_offset_0[] __asm__("fn_3_13078");
extern u8 fn_3_130C8__fzgx_offset_0[] __asm__("fn_3_130C8");
extern u8 fn_3_1338C__fzgx_offset_0[] __asm__("fn_3_1338C");
extern u8 fn_3_1349C__fzgx_offset_0[] __asm__("fn_3_1349C");
extern u8 fn_3_14E4__fzgx_offset_0[] __asm__("fn_3_14E4");
extern u8 fn_3_15A0__fzgx_offset_0[] __asm__("fn_3_15A0");
extern u8 fn_3_33A0__fzgx_offset_0[] __asm__("fn_3_33A0");
extern u8 fn_3_368C__fzgx_offset_0[] __asm__("fn_3_368C");
extern u8 fn_3_381C__fzgx_offset_0[] __asm__("fn_3_381C");
extern u8 fn_3_39F0__fzgx_offset_0[] __asm__("fn_3_39F0");
extern u8 fn_3_3E58__fzgx_offset_0[] __asm__("fn_3_3E58");
extern u8 fn_3_3F20__fzgx_offset_0[] __asm__("fn_3_3F20");
extern u8 fn_3_41B0__fzgx_offset_0[] __asm__("fn_3_41B0");
extern u8 fn_3_4380__fzgx_offset_0[] __asm__("fn_3_4380");
extern u8 fn_3_48E0__fzgx_offset_0[] __asm__("fn_3_48E0");
extern u8 fn_3_4BEC__fzgx_offset_0[] __asm__("fn_3_4BEC");
extern u8 fn_3_4F08__fzgx_offset_0[] __asm__("fn_3_4F08");
extern u8 fn_3_5500__fzgx_offset_0[] __asm__("fn_3_5500");
extern u8 fn_3_5B9C__fzgx_offset_0[] __asm__("fn_3_5B9C");
extern u8 fn_3_5C4C__fzgx_offset_0[] __asm__("fn_3_5C4C");
extern u8 fn_3_5C8C__fzgx_offset_0[] __asm__("fn_3_5C8C");
extern u8 fn_3_5CBC__fzgx_offset_0[] __asm__("fn_3_5CBC");
extern u8 fn_3_61B8__fzgx_offset_0[] __asm__("fn_3_61B8");
extern u8 fn_3_6270__fzgx_offset_0[] __asm__("fn_3_6270");
extern u8 fn_3_6540__fzgx_offset_0[] __asm__("fn_3_6540");
extern u8 fn_3_680C__fzgx_offset_0[] __asm__("fn_3_680C");
extern u8 fn_3_6D2C__fzgx_offset_0[] __asm__("fn_3_6D2C");
extern u8 fn_3_6E14__fzgx_offset_0[] __asm__("fn_3_6E14");
extern u8 fn_3_7038__fzgx_offset_0[] __asm__("fn_3_7038");
extern u8 fn_3_7594__fzgx_offset_0[] __asm__("fn_3_7594");
extern u8 fn_3_7688__fzgx_offset_0[] __asm__("fn_3_7688");
extern u8 fn_3_7770__fzgx_offset_0[] __asm__("fn_3_7770");
extern u8 fn_3_77B0__fzgx_offset_0[] __asm__("fn_3_77B0");
extern u8 fn_3_7864__fzgx_offset_0[] __asm__("fn_3_7864");
extern u8 fn_3_7868__fzgx_offset_0[] __asm__("fn_3_7868");
extern u8 fn_3_786C__fzgx_offset_0[] __asm__("fn_3_786C");
extern u8 fn_3_7870__fzgx_offset_0[] __asm__("fn_3_7870");
extern u8 fn_3_7E5C__fzgx_offset_0[] __asm__("fn_3_7E5C");
extern u8 fn_3_8A90__fzgx_offset_0[] __asm__("fn_3_8A90");
extern u8 fn_3_9710__fzgx_offset_0[] __asm__("fn_3_9710");
extern u8 fn_3_990C__fzgx_offset_0[] __asm__("fn_3_990C");
extern u8 fn_3_A12C__fzgx_offset_0[] __asm__("fn_3_A12C");
extern u8 fn_3_ACF4__fzgx_offset_0[] __asm__("fn_3_ACF4");
extern u8 fn_3_AE74__fzgx_offset_0[] __asm__("fn_3_AE74");
extern u8 fn_3_B5FC__fzgx_offset_0[] __asm__("fn_3_B5FC");
extern u8 fn_3_B6E4__fzgx_offset_0[] __asm__("fn_3_B6E4");
extern u8 lbl_3_data_100__fzgx_offset_0[] __asm__("lbl_3_data_100");
extern u8 lbl_3_data_1018__fzgx_offset_0[] __asm__("lbl_3_data_1018");
extern u8 lbl_3_data_103C__fzgx_offset_0[] __asm__("lbl_3_data_103C");
extern u8 lbl_3_data_104__fzgx_offset_0[] __asm__("lbl_3_data_104");
extern u8 lbl_3_data_1060__fzgx_offset_0[] __asm__("lbl_3_data_1060");
extern u8 lbl_3_data_1084__fzgx_offset_0[] __asm__("lbl_3_data_1084");
extern u8 lbl_3_data_10A8__fzgx_offset_0[] __asm__("lbl_3_data_10A8");
extern u8 lbl_3_data_10F0__fzgx_offset_0[] __asm__("lbl_3_data_10F0");
extern u8 lbl_3_data_1134__fzgx_offset_0[] __asm__("lbl_3_data_1134");
extern u8 lbl_3_data_240__fzgx_offset_0[] __asm__("lbl_3_data_240");
extern u8 lbl_3_data_288__fzgx_offset_0[] __asm__("lbl_3_data_288");
extern u8 lbl_3_data_2FC__fzgx_offset_0[] __asm__("lbl_3_data_2FC");
extern u8 lbl_3_data_318__fzgx_offset_0[] __asm__("lbl_3_data_318");
extern u8 lbl_3_data_C8__fzgx_offset_0[] __asm__("lbl_3_data_C8");
extern u8 lbl_3_data_E58__fzgx_offset_0[] __asm__("lbl_3_data_E58");
extern u8 lbl_3_data_E60__fzgx_offset_0[] __asm__("lbl_3_data_E60");
extern u8 lbl_3_data_E6C__fzgx_offset_0[] __asm__("lbl_3_data_E6C");
extern u8 lbl_3_data_E74__fzgx_offset_0[] __asm__("lbl_3_data_E74");
extern u8 lbl_3_data_EB0__fzgx_offset_0[] __asm__("lbl_3_data_EB0");
extern u8 lbl_3_data_ECC__fzgx_offset_0[] __asm__("lbl_3_data_ECC");
extern u8 lbl_3_data_F18__fzgx_offset_0[] __asm__("lbl_3_data_F18");
extern u8 lbl_3_data_F60__fzgx_offset_0[] __asm__("lbl_3_data_F60");
extern u8 lbl_3_data_FA4__fzgx_offset_0[] __asm__("lbl_3_data_FA4");
extern u8 lbl_3_data_FF4__fzgx_offset_0[] __asm__("lbl_3_data_FF4");
#endif
#ifdef __MWERKS__


#endif
#ifdef __MWERKS__
static u32 fn_3_A12C__lbl_3_data_B4 = 0xFFFFFFFF;
#else
FZGX_OWNER(lbl_3_data_B4);
#define fn_3_A12C__lbl_3_data_B4 (*(u32 *)(lbl_3_data_B4__fzgx_owner + 0x0))
#endif
static union { u32 w[42]; u32 v[(0x160-0xB8)/4]; } fn_3_A12C__fzgx_pool_init_fzgx_customize_data_tail = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFF0000, 0x52657475, 0x726E2074, 0x6F207072, 0x6576696F,
    0x75732073, 0x63726565, 0x6E0A7769, 0x74686F75, 0x74207361, 0x76696E67, 0x20636861, 0x6E676573,
    0x2E204F4B, 0x3F000000, 0x0, 0x8CBB5B82, 0xB082F15D, 0x8DDD5B82, 0xB482A25D, 0x82CC95CF,
    0x5B82D682, 0xF15D8D58, 0x5B82B182, 0xA45D82F0, 0x835A815B, 0x837582B9, 0x82B882C9, 0xA914F82,
    0xCC89E696, 0xCA82C996, 0xDF5B82E0, 0x82C75D82, 0xE882DC82, 0xB7814282, 0xE682EB82, 0xB582A282,
    0xC582B782, 0xA93F0A00
}};
static union { struct { void *p_0[6]; } r; u32 w[6]; char *v[6]; } fn_3_A12C__fzgx_pool_init_lbl_3_data_160 = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    lbl_3_data_C8__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_104__fzgx_offset_0
}};

static union { struct { void *p_0[6]; } r; u32 w[6]; char *v[6]; } fn_3_A12C__fzgx_pool_init_lbl_3_data_2E4 = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    lbl_3_data_240__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_288__fzgx_offset_0
}};

static union { struct { void *p_0[6]; } r; u32 w[6]; char *v[6]; } fn_3_A12C__fzgx_pool_init_lbl_3_data_35C = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    lbl_3_data_2FC__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_318__fzgx_offset_0
}};
#ifdef __MWERKS__
extern u8 lbl_3_data_374__fzgx_offset_0[];
extern u8 lbl_3_data_100__fzgx_offset_0[];
extern u8 lbl_3_data_3B4__fzgx_offset_0[];
extern u8 lbl_3_data_404__fzgx_offset_0[];
extern u8 lbl_3_data_420__fzgx_offset_0[];
extern u8 lbl_3_data_460__fzgx_offset_0[];
extern u8 lbl_3_data_554__fzgx_offset_0[];
extern u8 lbl_3_data_648__fzgx_offset_0[];
extern u8 lbl_3_data_684__fzgx_offset_0[];
extern u8 lbl_3_data_6B8__fzgx_offset_0[];
extern u8 lbl_3_data_6F0__fzgx_offset_0[];
extern u8 lbl_3_data_754__fzgx_offset_0[];
extern u8 lbl_3_data_784__fzgx_offset_0[];
extern u8 lbl_3_data_7D4__fzgx_offset_0[];
extern u8 lbl_3_data_818__fzgx_offset_0[];
extern u8 lbl_3_data_870__fzgx_offset_0[];
extern u8 lbl_3_data_8A0__fzgx_offset_0[];
extern u8 lbl_3_data_8F8__fzgx_offset_0[];
extern u8 lbl_3_data_93C__fzgx_offset_0[];
extern u8 lbl_3_data_974__fzgx_offset_0[];
extern u8 lbl_3_data_9D0__fzgx_offset_0[];
extern u8 lbl_3_data_A10__fzgx_offset_0[];
extern u8 lbl_3_data_A78__fzgx_offset_0[];
extern u8 lbl_3_data_A94__fzgx_offset_0[];
extern u8 lbl_3_data_AD8__fzgx_offset_0[];
extern u8 lbl_3_data_AF8__fzgx_offset_0[];
extern u8 lbl_3_data_B44__fzgx_offset_0[];
extern u8 lbl_3_data_BE8__fzgx_offset_0[];
extern u8 lbl_3_data_CA4__fzgx_offset_0[];
extern u8 lbl_3_data_CEC__fzgx_offset_0[];
extern u8 lbl_3_data_D50__fzgx_offset_0[];
extern u8 lbl_3_data_D70__fzgx_offset_0[];
extern u8 lbl_3_data_DC0__fzgx_offset_0[];
extern u8 lbl_3_data_DDC__fzgx_offset_0[];
extern u8 lbl_3_data_E10__fzgx_offset_0[];
extern u8 lbl_3_data_E14__fzgx_offset_0[];
extern u8 lbl_3_data_E34__fzgx_offset_0[];
extern u8 lbl_3_data_E38__fzgx_offset_0[];
#else
extern u8 lbl_3_data_374__fzgx_offset_0[] __asm__("lbl_3_data_374");
extern u8 lbl_3_data_100__fzgx_offset_0[] __asm__("lbl_3_data_100");
extern u8 lbl_3_data_3B4__fzgx_offset_0[] __asm__("lbl_3_data_3B4");
extern u8 lbl_3_data_404__fzgx_offset_0[] __asm__("lbl_3_data_404");
extern u8 lbl_3_data_420__fzgx_offset_0[] __asm__("lbl_3_data_420");
extern u8 lbl_3_data_460__fzgx_offset_0[] __asm__("lbl_3_data_460");
extern u8 lbl_3_data_554__fzgx_offset_0[] __asm__("lbl_3_data_554");
extern u8 lbl_3_data_648__fzgx_offset_0[] __asm__("lbl_3_data_648");
extern u8 lbl_3_data_684__fzgx_offset_0[] __asm__("lbl_3_data_684");
extern u8 lbl_3_data_6B8__fzgx_offset_0[] __asm__("lbl_3_data_6B8");
extern u8 lbl_3_data_6F0__fzgx_offset_0[] __asm__("lbl_3_data_6F0");
extern u8 lbl_3_data_754__fzgx_offset_0[] __asm__("lbl_3_data_754");
extern u8 lbl_3_data_784__fzgx_offset_0[] __asm__("lbl_3_data_784");
extern u8 lbl_3_data_7D4__fzgx_offset_0[] __asm__("lbl_3_data_7D4");
extern u8 lbl_3_data_818__fzgx_offset_0[] __asm__("lbl_3_data_818");
extern u8 lbl_3_data_870__fzgx_offset_0[] __asm__("lbl_3_data_870");
extern u8 lbl_3_data_8A0__fzgx_offset_0[] __asm__("lbl_3_data_8A0");
extern u8 lbl_3_data_8F8__fzgx_offset_0[] __asm__("lbl_3_data_8F8");
extern u8 lbl_3_data_93C__fzgx_offset_0[] __asm__("lbl_3_data_93C");
extern u8 lbl_3_data_974__fzgx_offset_0[] __asm__("lbl_3_data_974");
extern u8 lbl_3_data_9D0__fzgx_offset_0[] __asm__("lbl_3_data_9D0");
extern u8 lbl_3_data_A10__fzgx_offset_0[] __asm__("lbl_3_data_A10");
extern u8 lbl_3_data_A78__fzgx_offset_0[] __asm__("lbl_3_data_A78");
extern u8 lbl_3_data_A94__fzgx_offset_0[] __asm__("lbl_3_data_A94");
extern u8 lbl_3_data_AD8__fzgx_offset_0[] __asm__("lbl_3_data_AD8");
extern u8 lbl_3_data_AF8__fzgx_offset_0[] __asm__("lbl_3_data_AF8");
extern u8 lbl_3_data_B44__fzgx_offset_0[] __asm__("lbl_3_data_B44");
extern u8 lbl_3_data_BE8__fzgx_offset_0[] __asm__("lbl_3_data_BE8");
extern u8 lbl_3_data_CA4__fzgx_offset_0[] __asm__("lbl_3_data_CA4");
extern u8 lbl_3_data_CEC__fzgx_offset_0[] __asm__("lbl_3_data_CEC");
extern u8 lbl_3_data_D50__fzgx_offset_0[] __asm__("lbl_3_data_D50");
extern u8 lbl_3_data_D70__fzgx_offset_0[] __asm__("lbl_3_data_D70");
extern u8 lbl_3_data_DC0__fzgx_offset_0[] __asm__("lbl_3_data_DC0");
extern u8 lbl_3_data_DDC__fzgx_offset_0[] __asm__("lbl_3_data_DDC");
extern u8 lbl_3_data_E10__fzgx_offset_0[] __asm__("lbl_3_data_E10");
extern u8 lbl_3_data_E14__fzgx_offset_0[] __asm__("lbl_3_data_E14");
extern u8 lbl_3_data_E34__fzgx_offset_0[] __asm__("lbl_3_data_E34");
extern u8 lbl_3_data_E38__fzgx_offset_0[] __asm__("lbl_3_data_E38");
#endif
static union { struct { u32 w_0[30]; void *p_78[6]; u32 w_90[17]; void *p_D4[6]; u32 w_EC[116]; void *p_2BC[6]; u32 w_2D4[22]; void *p_32C[6]; u32 w_344[33]; void *p_3C8[6]; u32 w_3E0[26]; void *p_448[6]; u32 w_460[33]; void *p_4E4[6]; u32 w_4FC[28]; void *p_56C[6]; u32 w_584[11]; void *p_5B0[6]; u32 w_5C8[31]; void *p_644[6]; u32 w_65C[36]; void *p_6EC[6]; u32 w_704[18]; void *p_74C[6]; u32 w_764[21]; void *p_7B8[6]; u32 w_7D0[82]; void *p_918[6]; u32 w_930[37]; void *p_9C4[6]; u32 w_9DC[22]; void *p_A34[6]; u32 w_A4C[14]; void *p_A84[6]; u32 w_A9C[3]; void *p_AA8[6]; u32 w_AC0[3]; void *p_ACC[6]; u32 w_AE4[10]; } r; u32 w[707]; u32 v[(0xE80-0x374)/4]; } fn_3_A12C__fzgx_pool_init_lbl_3_data_374 = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    0x54686572, 0x65206172, 0x65202564, 0x20667265, 0x6520626C, 0x6F636B73, 0x206F6620, 0x73706163,
    0x650A6F6E, 0x20746865, 0x204D656D, 0x6F727920, 0x43617264, 0x20696E20, 0x534C4F54, 0x2E000000,
    0x534C4F54, 0x82CC8381, 0x8382838A, 0x815B834A, 0x815B8368, 0x82CD0A25, 0x64837583, 0x8D836283,  /* fzgx-allow: A1 retail data bytes */
    0x4E82CC8B, 0xF35B82A0, 0x5D82AB82, 0xAA82A082, 0xE882DC82, 0xB7000000, lbl_3_data_374__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0,
    lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_3B4__fzgx_offset_0, 0x47617261, 0x67652044, 0x61746120, 0x77617320,
    0x6E6F7420, 0x73617665, 0x642E0000, 0x834B838C, 0x815B8357, 0x8366815B, 0x835E82CD, 0x835A815B,  /* fzgx-allow: A1 retail data bytes */
    0x837582B3, 0x82EA82DC, 0x82B982F1, 0x82C582B5, 0x82BD0000, lbl_3_data_404__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0,
    lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_420__fzgx_offset_0, 0x54686572, 0x65206973, 0x206E6F74, 0x20656E6F, 0x75676820,
    0x66726565, 0x20737061, 0x6365206F, 0x6E207468, 0x65204D65, 0x6D6F7279, 0x20436172, 0x6420696E,
    0x20534C4F, 0x542E0A54, 0x6F207361, 0x76652046, 0x2D5A4552, 0x4F204758, 0x20476172, 0x61676520,
    0x44617461, 0x2C20796F, 0x75206E65, 0x65642061, 0x74206C65, 0x61737420, 0x31206672, 0x65652066,
    0x696C6520, 0x616E640A, 0x31382066, 0x72656520, 0x626C6F63, 0x6B732E20, 0x28546F20, 0x6D616E61,
    0x67652066, 0x696C6573, 0x206F6E20, 0x74686520, 0x4D656D6F, 0x72792043, 0x6172642C, 0x20706C65,
    0x61736520, 0x676F2074, 0x6F0A7468, 0x65204E69, 0x6E74656E, 0x646F2047, 0x616D6543, 0x75626520,
    0x4D656D6F, 0x72792043, 0x61726420, 0x6D616E61, 0x67656D65, 0x6E742073, 0x63726565, 0x6E2E2900,
    0x534C4F54, 0x82CC8381, 0x8382838A, 0x815B834A, 0x815B8368, 0x82C982CD, 0x8BF382AB, 0x976597CA,  /* fzgx-allow: A1 retail data bytes */
    0x82AA82C8, 0x82A282A9, 0x81418374, 0x83408343, 0x838B9094, 0x82CC90A7, 0x8CC082F0, 0xA897A82,  /* fzgx-allow: A1 retail data bytes */
    0xA682C482, 0xB582DC82, 0xA282DC82, 0xB7814283, 0x5A815B83, 0x7582B782, 0xE982C982, 0xCD8FAD82,
    0xC882AD82, 0xC682E083, 0x74834083, 0x43838B31, 0x82C282C6, 0xA313883, 0x75838D83, 0x62834E95,
    0x4B977682, 0xC582B781, 0x42288381, 0x8382838A, 0x815B834A, 0x815B8368, 0x82CC93E0, 0x976582F0,  /* fzgx-allow: A1 retail data bytes */
    0x90AE979D, 0x82B782E9, 0x82C982CD, 0x81410A96, 0x7B91CC82, 0xCC838183, 0x82838A81, 0x5B834A81,  /* fzgx-allow: A1 retail data bytes */
    0x5B836889, 0xE696CA82, 0xC58D7382, 0xC882C182, 0xC482AD82, 0xBE82B382, 0xA2290000, lbl_3_data_460__fzgx_offset_0,
    lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_554__fzgx_offset_0, 0x54686520, 0x4D656D6F, 0x72792043,
    0x61726420, 0x696E2053, 0x4C4F540A, 0x69732063, 0x6F727275, 0x70746564, 0x20616E64, 0x2063616E,
    0x6E6F7420, 0x62652075, 0x7365642E, 0x0, 0x83478393, 0x8352815B, 0x836882AA, 0x82A882A9,
    0x82B582A2, 0x82C582B7, 0x82E60000, lbl_3_data_648__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0,
    lbl_3_data_684__fzgx_offset_0, 0x54686520, 0x4D656D6F, 0x72792043, 0x61726420, 0x696E2053, 0x4C4F540A, 0x69732064,
    0x616D6167, 0x65642061, 0x6E642063, 0x616E6E6F, 0x74206265, 0x20757365, 0x642E0000, 0x534C4F54,
    0x82CC8381, 0x8382838A, 0x815B834A, 0x815B8368, 0x82CD8141, 0x8366815B, 0x835E82AA, 0xA82B182,  /* fzgx-allow: A1 retail data bytes */
    0xED82EA82, 0xC482A282, 0xE982CC82, 0xC58E675B, 0x82B55D97, 0x705B82E6, 0x82A45D82, 0xC582AB82,
    0xDC82B982, 0xF1814200, lbl_3_data_6B8__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_6F0__fzgx_offset_0,
    0x506C6561, 0x73652069, 0x6E736572, 0x74206120, 0x66756E63, 0x74696F6E, 0x616C204D, 0x656D6F72,
    0x79204361, 0x72642069, 0x6E20534C, 0x4F542E00, 0x534C4F54, 0x82C98E67, 0x5B82B55D, 0x97705B82,
    0xE682A45D, 0x82B782E9, 0x83818382, 0x838A815B, 0x834A815B, 0x836882F0, 0x82B382B5, 0x82C482AD,
    0x82BE82B3, 0x82A20000, lbl_3_data_754__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_784__fzgx_offset_0,
    0x54686520, 0x64657669, 0x63652069, 0x6E20534C, 0x4F542069, 0x73206E6F, 0x74207375, 0x70706F72,
    0x7465642E, 0xA506C65, 0x61736520, 0x696E7365, 0x72742061, 0x204D656D, 0x6F727920, 0x43617264,
    0x2E000000, 0x534C4F54, 0x82C982CD, 0x83818382, 0x838A815B, 0x834A815B, 0x836888C8, 0x5B82A25D,
    0x8A4F5B82, 0xAA82A25D, 0x82CC82E0, 0x82CC82AA, 0xA82B382, 0xB382C182, 0xC482A282, 0xDC82B781,
    0x42000000, lbl_3_data_7D4__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_818__fzgx_offset_0, 0x506C6561,
    0x73652073, 0x656C6563, 0x74207468, 0x65204D65, 0x6D6F7279, 0x20436172, 0x6420536C, 0x6F742074,
    0x6F206265, 0x20757365, 0x642E0000, 0x8E675B82, 0xB55D9770, 0x5B82E682, 0xA45D82B7, 0x82E98381,
    0x8382838A, 0x815B834A, 0x815B8368, 0x8358838D, 0x83628367, 0x82F00A91, 0x495B82A6, 0x82E75D82,  /* fzgx-allow: A1 retail data bytes */
    0xF182C582, 0xAD82BE82, 0xB382A200, lbl_3_data_870__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0,
    lbl_3_data_8A0__fzgx_offset_0, 0x839F8163, 0x436F6E74, 0x696E7565, 0x20776974, 0x686F7574, 0x20736176, 0x696E670A,
    0x83B28163, 0x54727920, 0x61676169, 0x6E000000, lbl_3_data_8F8__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0,
    lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, 0x47617261, 0x67652044, 0x61746120, 0x63616E6E, 0x6F742062, 0x65207361,
    0x7665642E, 0xA436F6E, 0x74696E75, 0x65207769, 0x74686F75, 0x74207361, 0x76696E67, 0x3F000000,
    0x82B182CC, 0x82DC82DC, 0x82C582CD, 0x8141834B, 0x838C815B, 0x83578366, 0x815B835E, 0x82F00A83,  /* fzgx-allow: A1 retail data bytes */
    0x5A815B83, 0x7582C582, 0xAB82DC82, 0xB982F182, 0xAA82E682, 0xEB82B582, 0xA282C582, 0xB782A93F,
    0x0, lbl_3_data_93C__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_974__fzgx_offset_0, 0x4E6F204D,
    0x656D6F72, 0x79204361, 0x72642077, 0x61732064, 0x65746563, 0x7465642E, 0xA476172, 0x61676520,
    0x44617461, 0x20636F75, 0x6C64206E, 0x6F742062, 0x65206C6F, 0x61646564, 0x2E000000, 0x83818382,
    0x838A815B, 0x834A815B, 0x836882AA, 0x8CA95B82, 0xDD5D82C2, 0x82A982E8, 0x82DC82B9, 0x82F18142,
    0xA834B83, 0x8C815B83, 0x57836681, 0x5B835E82, 0xF0838D81, 0x5B836882, 0xC582AB82, 0xDC82B982,
    0xF182C582, 0xB582BD81, 0x42000000, lbl_3_data_9D0__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0,
    lbl_3_data_A10__fzgx_offset_0, 0x47617261, 0x67652044, 0x61746120, 0x77617320, 0x6E6F7420, 0x6C6F6164, 0x65642E00,
    0x834B838C, 0x815B8357, 0x8366815B, 0x835E82CD, 0x838D815B, 0x836882B3, 0x82EA82DC, 0x82B982F1,  /* fzgx-allow: A1 retail data bytes */
    0x82C582B5, 0x82BD8142, 0x0, lbl_3_data_A78__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0,
    lbl_3_data_A94__fzgx_offset_0, 0x47617261, 0x67652044, 0x61746120, 0x77617320, 0x6E6F7420, 0x63726561, 0x7465642E,
    0x0, 0x834B838C, 0x815B8357, 0x8366815B, 0x835E82CD, 0x8DEC5B82, 0xB382AD5D, 0x90AC5B82,  /* fzgx-allow: A1 retail data bytes */
    0xB982A25D, 0x82B382EA, 0x82DC82B9, 0x82F182C5, 0x82B582BD, 0x81420000, lbl_3_data_AD8__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0,  /* fzgx-allow: A1 retail data bytes */
    lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_AF8__fzgx_offset_0, 0x54686572, 0x65206973, 0x206E6F20, 0x47617261,
    0x67652044, 0x61746120, 0x6F6E2074, 0x6865204D, 0x656D6F72, 0x790A4361, 0x72642069, 0x6E20534C,
    0x4F542E20, 0x576F756C, 0x6420796F, 0x75206C69, 0x6B652074, 0x6F206372, 0x65617465, 0xA476172,
    0x61676520, 0x44617461, 0x206F6E20, 0x74686520, 0x4D656D6F, 0x72792043, 0x61726420, 0x696E2053,
    0x4C4F543F, 0xA283120, 0x66726565, 0x2066696C, 0x6520616E, 0x64203138, 0x20667265, 0x6520626C,
    0x6F636B73, 0x20617265, 0x20726571, 0x75697265, 0x642E2900, 0x534C4F54, 0x82CC8381, 0x8382838A,
    0x815B834A, 0x815B8368, 0x82C982CD, 0x834B838C, 0x815B8357, 0x8366815B, 0x835E82AA, 0xA82A082,  /* fzgx-allow: A1 retail data bytes */
    0xE882DC82, 0xB982F181, 0x42534C4F, 0x5482CC83, 0x81838283, 0x8A815B83, 0x4A815B83, 0x6882C90A,
    0x834B838C, 0x815B8357, 0x8366815B, 0x835E82F0, 0x8DEC5B82, 0xB382AD5D, 0x90AC5B82, 0xB982A25D,  /* fzgx-allow: A1 retail data bytes */
    0x82B582C4, 0x82E082E6, 0x82EB82B5, 0x82A282C5, 0x82B782A9, 0x3F0A2831, 0x38837583, 0x8D836283,
    0x4E8E675B, 0x82B55D97, 0x705B82E6, 0x82A45D82, 0xB582DC82, 0xB7290000, lbl_3_data_B44__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0,
    lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_BE8__fzgx_offset_0, 0x4F6E6365, 0x20796F75, 0x27726520, 0x72656164,
    0x792C2070, 0x72657373, 0x20746865, 0x20839F20, 0x42757474, 0x6F6E2E0A, 0x50726573, 0x73207468,
    0x652083A0, 0x20427574, 0x746F6E20, 0x746F2063, 0x616E6365, 0x6C2E0000, 0x8F805B82, 0xB682E35D,
    0x94F55B82, 0xF182D15D, 0x82AA82C5, 0x82AB82BD, 0x82E7839F, 0x82F0899F, 0x5B82A85D, 0x82B582C4,
    0x82AD82BE, 0x82B382A2, 0x81420A83, 0xA082C583, 0x4C838383, 0x93835A83, 0x8B82B582, 0xDC82B781,  /* fzgx-allow: A1 retail data bytes */
    0x42000000, lbl_3_data_CA4__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_CEC__fzgx_offset_0, 0x43616E63,
    0x656C204D, 0x656D6F72, 0x79204361, 0x7264206F, 0x70657261, 0x74696F6E, 0x732E0000, 0x83818382,
    0x838A815B, 0x834A815B, 0x836882CC, 0x8DEC5B82, 0xB382AC5D, 0x8BC65B82, 0xE582A45D, 0x82F0834C,
    0x83838393, 0x835A838B, 0x82B582DC, 0x82B582BD, 0x81420000, lbl_3_data_D50__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0,  /* fzgx-allow: A1 retail data bytes */
    lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_D70__fzgx_offset_0, 0x506C6561, 0x73652050, 0x72657373, 0x20746865, 0x20839F20,
    0x42757474, 0x6F6E2E00, 0x839F82F0, 0x899F5B82, 0xA85D82B5, 0x82C482AD, 0x82BE82B3, 0x82A28142,
    0x0, lbl_3_data_DC0__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_DDC__fzgx_offset_0, 0x59455300,
    0x82CD82A2, 0x0, lbl_3_data_E10__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_E14__fzgx_offset_0,
    0x4E4F0000, 0x82A282A2, 0x82A60000, lbl_3_data_E34__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0,
    lbl_3_data_E38__fzgx_offset_0, 0x536C6F74, 0x20410000, 0x8358838D, 0x83628367, 0x41000000, 0x536C6F74, 0x20420000,
    0x8358838D, 0x83628367, 0x42000000
}};
#define lbl_3_data_374 fn_3_A12C__fzgx_pool_init_lbl_3_data_374.v
static union { struct { void *p_0[12]; u32 w_30[6]; } r; u32 w[18]; char *v[3][6]; } fn_3_A12C__fzgx_pool_init_lbl_3_data_E80 = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    lbl_3_data_E58__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_E60__fzgx_offset_0, lbl_3_data_E6C__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0,
    lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_E74__fzgx_offset_0, 0x436C6561, 0x72696E67, 0x20726567, 0x69737472,
    0x6174696F, 0x6E2E204F
}};
static union { struct { u32 w_0[14]; void *p_38[6]; u32 w_50[135]; void *p_26C[10]; u32 w_294[1]; void *p_298[1]; u32 w_29C[59]; void *p_388[3]; u32 w_394[8]; void *p_3B4[3]; u32 w_3C0[8]; void *p_3E0[3]; u32 w_3EC[8]; void *p_40C[3]; u32 w_418[8]; void *p_438[3]; u32 w_444[8]; void *p_464[3]; u32 w_470[8]; void *p_490[3]; u32 w_49C[8]; void *p_4BC[3]; u32 w_4C8[8]; void *p_4E8[3]; u32 w_4F4[8]; void *p_514[3]; u32 w_520[8]; void *p_540[3]; u32 w_54C[8]; void *p_56C[3]; u32 w_578[8]; void *p_598[3]; u32 w_5A4[8]; void *p_5C4[3]; u32 w_5D0[8]; void *p_5F0[3]; u32 w_5FC[8]; void *p_61C[3]; u32 w_628[8]; void *p_648[3]; u32 w_654[8]; void *p_674[3]; u32 w_680[8]; void *p_6A0[3]; u32 w_6AC[8]; void *p_6CC[3]; u32 w_6D8[8]; void *p_6F8[3]; } r; u32 w[449]; u32 v[(0x15CC-0xEC8)/4]; } fn_3_A12C__fzgx_pool_init_lbl_3_data_EC8 = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    0x4B3F0000, 0x936F5B82, 0xC682A45D, 0x985E5B82, 0xEB82AD5D, 0x82F0834E, 0x838A8341, 0x82B582DC,
    0x82B78142, 0xA82E682, 0xEB82B582, 0xA282C582, 0xB782A93F, 0x0, lbl_3_data_EB0__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0,
    lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_100__fzgx_offset_0, lbl_3_data_ECC__fzgx_offset_0, 0x1000021, 0x1000041, 0x1000081, 0x1000101,
    0x1000011, 0x1000011, 0x1000101, 0x1000081, 0x1000041, 0x1000021, 0x1000011, 0x1000011,
    0x1000041, 0x1000041, 0x1000101, 0x1000101, 0x1000101, 0xFFFFFFFF, 0x1000011, 0x1000011,
    0x1000011, 0x1000021, 0x1000021, 0x1000021, 0x1000021, 0x1000041, 0x1000041, 0x1000081,
    0x1000081, 0x1000101, 0x1000101, 0x1000101, 0x1000041, 0x1000041, 0xFFFFFFFF, 0x1000021,
    0x1000021, 0x1000081, 0x1000101, 0x1000041, 0x1000011, 0x1000011, 0x1000041, 0x1000081,
    0x1000101, 0x1000021, 0x1000081, 0x1000101, 0x1000011, 0x1000021, 0x1000101, 0x1000081,
    0x1000041, 0x1000041, 0xFFFFFFFF, 0x100002F, 0x100001F, 0x100004F, 0x100001F, 0x100002F,
    0x100001F, 0x100004F, 0x100002F, 0xFFFFFFFF, 0x100002F, 0x100010F, 0x100002F, 0x100001F,
    0x100004F, 0x100008F, 0x100008F, 0x100001F, 0xFFFFFFFF, 0x100008F, 0x100010F, 0x100001F,
    0x100010F, 0x100008F, 0x100002F, 0x100010F, 0x100001F, 0xFFFFFFFF, 0x100004F, 0x100004F,
    0x100001F, 0x100010F, 0x100008F, 0x100001F, 0x100002F, 0x100004F, 0xFFFFFFFF, 0x100010F,
    0x100001F, 0x100002F, 0x100008F, 0x100008F, 0x100010F, 0x100001F, 0x100002F, 0xFFFFFFFF,
    0x1000011, 0x1000081, 0x1000101, 0x1000081, 0x1000011, 0x1000041, 0x1000021, 0x1000011,
    0x1000081, 0x1000101, 0x1000081, 0x1000101, 0x1000011, 0x1000021, 0x1000011, 0x1000021,
    0x1000011, 0xFFFFFFFF, 0x1000021, 0x1000021, 0x1000021, 0x1000041, 0x1000021, 0x1000021,
    0x1000021, 0x1000041, 0x1000011, 0x1000011, 0x1000081, 0x1000101, 0x1000081, 0x1000101,
    0x1000081, 0x1000101, 0xFFFFFFFF, lbl_3_data_F18__fzgx_offset_0, lbl_3_data_F60__fzgx_offset_0, lbl_3_data_FA4__fzgx_offset_0, lbl_3_data_FF4__fzgx_offset_0, lbl_3_data_1018__fzgx_offset_0,
    lbl_3_data_103C__fzgx_offset_0, lbl_3_data_1060__fzgx_offset_0, lbl_3_data_1084__fzgx_offset_0, lbl_3_data_10A8__fzgx_offset_0, lbl_3_data_10F0__fzgx_offset_0, 0xA, lbl_3_data_1134__fzgx_offset_0, 0x76656869,
    0x636C652F, 0x76656869, 0x636C655F, 0x73656C2E, 0x6172632E, 0x6C7A0000, 0x76656869, 0x636C655F,
    0x70617274, 0x732F7061, 0x7274735F, 0x616C6C2E, 0x6172632E, 0x6C7A0000, 0x25732F73, 0x656C7374,
    0x25303264, 0x2E74706C, 0x2E6C7A00, 0x73746167, 0x65000000, 0x25732F73, 0x656C7374, 0x25303264,
    0x2E676D61, 0x2E6C7A00, 0x10000, 0xFFFFFFFF, 0xFFFFFFFF, 0x63757374, 0x6F6D697A, 0x652E6300,
    0x44726177, 0x4F726453, 0x79730000, 0x53746172, 0x74204375, 0x73746F6D, 0x697A6520, 0x3A202564,
    0xA000000, 0x4C696768, 0x744D6169, 0x6E000000, 0x456E6420, 0x20204375, 0x73746F6D, 0x697A6520,
    0x3A202564, 0xA000000, 0x534D445F, 0x43555354, 0x5F544F50, 0x0, 0x0, 0x0,
    0x0, 0x0, fn_1_12B4__fzgx_offset_0, fn_1_12FC__fzgx_offset_0, fn_1_1300__fzgx_offset_0, 0x534D445F, 0x43555354, 0x5F4D454E,
    0x55000000, 0x0, 0x0, 0x0, 0x0, fn_3_3E58__fzgx_offset_0, fn_3_3F20__fzgx_offset_0, fn_3_41B0__fzgx_offset_0,
    0x534D445F, 0x43555354, 0x5F4D454D, 0x43415244, 0x5F534156, 0x45000000, 0x0, 0x0,
    fn_3_368C__fzgx_offset_0, fn_3_381C__fzgx_offset_0, fn_3_39F0__fzgx_offset_0, 0x534D445F, 0x43555354, 0x5F4D454D, 0x43415244, 0x5F4C4F41,
    0x44000000, 0x0, 0x0, fn_3_14E4__fzgx_offset_0, fn_3_15A0__fzgx_offset_0, fn_3_33A0__fzgx_offset_0, 0x534D445F, 0x43555354,
    0x5F474152, 0x41474500, 0x0, 0x0, 0x0, 0x0, fn_3_4F08__fzgx_offset_0, fn_3_5500__fzgx_offset_0,
    fn_3_5B9C__fzgx_offset_0, 0x534D445F, 0x43555354, 0x5F465A43, 0x41525F53, 0x454C0000, 0x0, 0x0,
    0x0, fn_3_4380__fzgx_offset_0, fn_3_48E0__fzgx_offset_0, fn_3_4BEC__fzgx_offset_0, 0x534D445F, 0x43555354, 0x5F474152, 0x4147455F,
    0x4D454E55, 0x0, 0x0, 0x0, fn_3_5C4C__fzgx_offset_0, fn_3_5C8C__fzgx_offset_0, fn_3_5CBC__fzgx_offset_0, 0x534D445F,
    0x43555354, 0x5F454D42, 0x5F544F50, 0x4D454E55, 0x0, 0x0, 0x0, fn_3_1304C__fzgx_offset_0,
    fn_3_13050__fzgx_offset_0, fn_3_13054__fzgx_offset_0, 0x534D445F, 0x43555354, 0x5F454D42, 0x5F4D454E, 0x55000000, 0x0,
    0x0, 0x0, fn_3_13058__fzgx_offset_0, fn_3_1305C__fzgx_offset_0, fn_3_13060__fzgx_offset_0, 0x534D445F, 0x43555354, 0x5F454D42,
    0x5F4D414B, 0x45520000, 0x0, 0x0, 0x0, fn_3_130C8__fzgx_offset_0, fn_3_1349C__fzgx_offset_0, fn_3_1338C__fzgx_offset_0,
    0x534D445F, 0x43555354, 0x5F454D42, 0x5F50524F, 0x0, 0x0, 0x0, 0x0,
    fn_3_13064__fzgx_offset_0, fn_3_13068__fzgx_offset_0, fn_3_1306C__fzgx_offset_0, 0x534D445F, 0x43555354, 0x5F454D42, 0x5F4D454D, 0x0,
    0x0, 0x0, 0x0, fn_3_13070__fzgx_offset_0, fn_3_13074__fzgx_offset_0, fn_3_13078__fzgx_offset_0, 0x534D445F, 0x43555354,
    0x5F53484F, 0x505F4D45, 0x4E550000, 0x0, 0x0, 0x0, fn_3_7038__fzgx_offset_0, fn_3_7594__fzgx_offset_0,
    fn_3_7688__fzgx_offset_0, 0x534D445F, 0x43555354, 0x5F504153, 0x54450000, 0x0, 0x0, 0x0,
    0x0, fn_3_11FF0__fzgx_offset_0, fn_3_12910__fzgx_offset_0, fn_3_12B14__fzgx_offset_0, 0x534D445F, 0x43555354, 0x5F4D4143, 0x48494E45,
    0x5F4E414D, 0x45000000, 0x0, 0x0, fn_3_7770__fzgx_offset_0, fn_3_77B0__fzgx_offset_0, fn_3_7864__fzgx_offset_0, 0x534D445F,
    0x43555354, 0x5F50494C, 0x4F545F53, 0x454C0000, 0x0, 0x0, 0x0, fn_3_7868__fzgx_offset_0,
    fn_3_786C__fzgx_offset_0, fn_3_7870__fzgx_offset_0, 0x534D445F, 0x43555354, 0x5F504152, 0x54535F43, 0x55535400, 0x0,
    0x0, 0x0, fn_3_7E5C__fzgx_offset_0, fn_3_8A90__fzgx_offset_0, fn_3_9710__fzgx_offset_0, 0x534D445F, 0x43555354, 0x5F434F4C,
    0x43485F4D, 0x454E5500, 0x0, 0x0, 0x0, fn_3_990C__fzgx_offset_0, fn_3_A12C__fzgx_offset_0, fn_3_ACF4__fzgx_offset_0,
    0x534D445F, 0x43555354, 0x5F434152, 0x5F53484F, 0x505F4D45, 0x4E550000, 0x0, 0x0,
    fn_3_AE74__fzgx_offset_0, fn_3_B5FC__fzgx_offset_0, fn_3_B6E4__fzgx_offset_0, 0x534D445F, 0x43555354, 0x5F53484F, 0x505F544F, 0x50000000,
    0x0, 0x0, 0x0, fn_3_61B8__fzgx_offset_0, fn_3_6270__fzgx_offset_0, fn_3_6540__fzgx_offset_0, 0x534D445F, 0x43555354,
    0x5F495445, 0x4D5F5348, 0x4F500000, 0x0, 0x0, 0x0, fn_3_680C__fzgx_offset_0, fn_3_6D2C__fzgx_offset_0,
    fn_3_6E14__fzgx_offset_0
}};
static union { char v[8]; u32 w[2]; } fn_3_A12C__fzgx_pool_init_lbl_3_data_15CC = {"SLOT"};
#define fzgx_customize_data_prefix fn_3_A12C__fzgx_pool_init_fzgx_customize_data_prefix.v
#define fzgx_customize_data_tail fn_3_A12C__fzgx_pool_init_fzgx_customize_data_tail.v
#define lbl_3_data_160 fn_3_A12C__fzgx_pool_init_lbl_3_data_160.v
#define lbl_3_data_2E4 fn_3_A12C__fzgx_pool_init_lbl_3_data_2E4.v
#define lbl_3_data_35C fn_3_A12C__fzgx_pool_init_lbl_3_data_35C.v
#define lbl_3_data_E80 fn_3_A12C__fzgx_pool_init_lbl_3_data_E80.v
#define lbl_3_data_EC8 fn_3_A12C__fzgx_pool_init_lbl_3_data_EC8.v
#define lbl_3_data_15CC fn_3_A12C__fzgx_pool_init_lbl_3_data_15CC.v
#define fn_3_A12C_saves ((fn_3_A12C_Save *)&lbl_3_bss_140)
extern int fn_3_B30(struct Fn3AF8Arg *);
extern void fn_3_BFC(char *, void *, const char *, const char *);
extern void fn_3_E64(u8 *);
extern s32 fn_3_9CA8(void);
extern void fn_1_A2D84(u32);
extern void fn_1_1280(u32);
extern void fn_1_FDFF4(void);
extern void fn_1_53BD8(void *, f32, f32, f32, f32, f32);
extern u32 fn_1_4AEC0(u32);
extern void fn_1_4AEB4(f32);
extern void fn_1_49410(void);
extern void fn_1_4955C(f32, f32);
extern void fn_1_4954C(f32);
extern void fn_1_495C8(u8);
extern void fn_1_496FC(f32, f32);
extern void fn_1_4966C(f32, f32);
extern void fn_1_495B0(u32);
extern void fn_1_49590(f32);
extern void fn_1_4A0D8(const char *);
extern int fn_1_4C10(void);
extern void fn_1_DCED0(void *);
extern s32 memcmp(uptr, uptr, u32);
extern void fn_1_4A00(s32, u8, void *); /* The TU's .rodata objects, in retail order. */

static const f32 fn_3_A12C__lbl_3_rodata_0__fzgx_offset_4[1] = { 320.0f };
static const f32 fn_3_A12C__lbl_3_rodata_0__fzgx_offset_8[1] = { 240.0f };

static const f32 fn_3_A12C__lbl_3_rodata_0__fzgx_offset_14[1] = { 0.5f };

static const f32 fn_3_A12C__lbl_3_rodata_44__fzgx_offset_0[1] = { 0.0f };
static const fn_3_A12C_Fn153BD8Color fn_3_A12C__lbl_3_rodata_44__fzgx_offset_4 = { 0xFF, 0xFF, 0xFF, 0xFF };
static const f32 fn_3_A12C__lbl_3_rodata_44__fzgx_offset_8[1] = { 500.0f };
static const f32 fn_3_A12C__lbl_3_rodata_44__fzgx_offset_C[1] = { 300.0f };
static const f32 fn_3_A12C__lbl_3_rodata_44__fzgx_offset_10[1] = { 0.1f };

static const f32 fn_3_A12C__lbl_3_rodata_44__fzgx_offset_18[1] = { 1.5f };
static const f32 fn_3_A12C__lbl_3_rodata_44__fzgx_offset_1C[1] = { -1.0f };
static const f32 fn_3_A12C__lbl_3_rodata_44__fzgx_offset_20[1] = { 8.0f };
static const f32 fn_3_A12C__lbl_3_rodata_44__fzgx_offset_24[1] = { 4.0f };

static const f32 fn_3_A12C__lbl_3_rodata_44__fzgx_offset_2C[1] = { 0.09f };

static const f32 fn_3_A12C__lbl_3_rodata_44__fzgx_offset_38[1] = { 0.75f };

static const f32 fn_3_A12C__lbl_3_rodata_44__fzgx_offset_98[1] = { 220.0f };
#define fn_3_A12C__lbl_3_rodata_0__fzgx_offset_4 fn_3_A12C__lbl_3_rodata_0__fzgx_offset_4[0]
#define fn_3_A12C__lbl_3_rodata_0__fzgx_offset_8 fn_3_A12C__lbl_3_rodata_0__fzgx_offset_8[0]
#define fn_3_A12C__lbl_3_rodata_0__fzgx_offset_14 fn_3_A12C__lbl_3_rodata_0__fzgx_offset_14[0]
#define fn_3_A12C__lbl_3_rodata_44__fzgx_offset_0 fn_3_A12C__lbl_3_rodata_44__fzgx_offset_0[0]
#define fn_3_A12C__lbl_3_rodata_44__fzgx_offset_8 fn_3_A12C__lbl_3_rodata_44__fzgx_offset_8[0]
#define fn_3_A12C__lbl_3_rodata_44__fzgx_offset_C fn_3_A12C__lbl_3_rodata_44__fzgx_offset_C[0]
#define fn_3_A12C__lbl_3_rodata_44__fzgx_offset_10 fn_3_A12C__lbl_3_rodata_44__fzgx_offset_10[0]
#define fn_3_A12C__lbl_3_rodata_44__fzgx_offset_18 fn_3_A12C__lbl_3_rodata_44__fzgx_offset_18[0]
#define fn_3_A12C__lbl_3_rodata_44__fzgx_offset_1C fn_3_A12C__lbl_3_rodata_44__fzgx_offset_1C[0]
#define fn_3_A12C__lbl_3_rodata_44__fzgx_offset_20 fn_3_A12C__lbl_3_rodata_44__fzgx_offset_20[0]
#define fn_3_A12C__lbl_3_rodata_44__fzgx_offset_24 fn_3_A12C__lbl_3_rodata_44__fzgx_offset_24[0]
#define fn_3_A12C__lbl_3_rodata_44__fzgx_offset_2C fn_3_A12C__lbl_3_rodata_44__fzgx_offset_2C[0]
#define fn_3_A12C__lbl_3_rodata_44__fzgx_offset_38 fn_3_A12C__lbl_3_rodata_44__fzgx_offset_38[0]
#define fn_3_A12C__lbl_3_rodata_44__fzgx_offset_98 fn_3_A12C__lbl_3_rodata_44__fzgx_offset_98[0]
#ifdef __MWERKS__
static s32 fn_3_A12C__lbl_3_bss_0;
#else
FZGX_OWNER(lbl_3_bss_0);
#define fn_3_A12C__lbl_3_bss_0 (*(s32 *)(lbl_3_bss_0__fzgx_owner + 0x0))
#endif
static u8 fn_3_A12C__fzgx_pool_lbl_3_bss_4[0x16];
#ifdef __MWERKS__
static u8 fn_3_A12C__lbl_3_bss_18__fzgx_offset_2;
static u8 fn_3_A12C__lbl_3_bss_18__fzgx_offset_3;
static u8 fn_3_A12C__lbl_3_bss_18__fzgx_offset_4;
#else
FZGX_OWNER(lbl_3_bss_18);
#define fn_3_A12C__lbl_3_bss_18__fzgx_offset_2 (*(u8 *)(lbl_3_bss_18__fzgx_owner + 0x2))
#define fn_3_A12C__lbl_3_bss_18__fzgx_offset_3 (*(u8 *)(lbl_3_bss_18__fzgx_owner + 0x3))
#define fn_3_A12C__lbl_3_bss_18__fzgx_offset_4 (*(u8 *)(lbl_3_bss_18__fzgx_owner + 0x4))
#endif
#ifdef __MWERKS__
static u8 fn_3_A12C__lbl_3_bss_20[0xD0];
static fn_3_A12C_State fn_3_A12C__lbl_3_bss_F0;
#else
FZGX_OWNER(lbl_3_bss_20);
#define fn_3_A12C__lbl_3_bss_20 (*(u8 (*)[208])(lbl_3_bss_20__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_F0);
#define fn_3_A12C__lbl_3_bss_F0 (*(fn_3_A12C_State *)(lbl_3_bss_F0__fzgx_owner + 0x0))
#endif
static u8 fn_3_A12C__fzgx_pool_lbl_3_bss_118[0x8];
#ifdef __MWERKS__
static s32 fn_3_A12C__lbl_3_bss_120;
#else
FZGX_OWNER(lbl_3_bss_120);
#define fn_3_A12C__lbl_3_bss_120 (*(s32 *)(lbl_3_bss_120__fzgx_owner + 0x0))
#endif
static u8 fn_3_A12C__fzgx_pool_lbl_3_bss_124[0x1C];
static u8 fn_3_A12C__fzgx_pool_fzgx_space_140[0x20700]; /* lbl_3_bss_140 (global, addressed by name) */
static u8 fn_3_A12C__fzgx_pool_lbl_3_bss_20840[0x10];
#ifdef __MWERKS__
static uptr fn_3_A12C__lbl_3_bss_20850;
#else
FZGX_OWNER(lbl_3_bss_20850);
#define fn_3_A12C__lbl_3_bss_20850 (*(uptr *)(lbl_3_bss_20850__fzgx_owner + 0x0))
#endif
static u8 fn_3_A12C__fzgx_pool_lbl_3_bss_20854[0x3B20];
#ifdef __MWERKS__
extern int (*lbl_3_bss_24370__fzgx_offset_4)(Fn3AF8Arg *);
static void *fn_3_A12C__lbl_3_bss_24370__fzgx_offset_8;
#else
#define fn_3_A12C__lbl_3_bss_24370__fzgx_offset_8 (lbl_3_bss_24370.arg)
#endif
#ifdef __MWERKS__
static u8 fn_3_A12C__lbl_3_bss_2437C;
#else
FZGX_OWNER(lbl_3_bss_2437C);
#define fn_3_A12C__lbl_3_bss_2437C (*(u8 *)(lbl_3_bss_2437C__fzgx_owner + 0x0))
#endif
static u8 fn_3_A12C__fzgx_pool_lbl_3_bss_24380[0x28];
#ifdef __MWERKS__
static u32 fn_3_A12C__lbl_3_bss_243A8;
#else
FZGX_OWNER(lbl_3_bss_243A8);
#define fn_3_A12C__lbl_3_bss_243A8 (*(u32 *)(lbl_3_bss_243A8__fzgx_owner + 0x0))
#endif
static u8 fn_3_A12C__fzgx_pool_lbl_3_bss_243AC[0x14];
#ifdef __MWERKS__
static fn_3_A12C_Save fn_3_A12C__lbl_3_bss_243C0;
#else
FZGX_OWNER(lbl_3_bss_243C0);
#define fn_3_A12C__lbl_3_bss_243C0 (*(fn_3_A12C_Save *)(lbl_3_bss_243C0__fzgx_owner + 0x0))
#endif
static u8 fn_3_A12C__fzgx_pool_lbl_3_bss_2C580[0x6DD74 - 0x2C580];
#ifdef __MWERKS__
static u8 fn_3_A12C__lbl_3_bss_6DD74;
static fn_3_A12C_BgForObject fn_3_A12C__lbl_3_bss_6DD78;
#else
FZGX_OWNER(lbl_3_bss_6DD74);
#define fn_3_A12C__lbl_3_bss_6DD74 (*(u8 *)(lbl_3_bss_6DD74__fzgx_owner + 0x0))
FZGX_OWNER(lbl_3_bss_6DD78);
#define fn_3_A12C__lbl_3_bss_6DD78 (*(fn_3_A12C_BgForObject *)(lbl_3_bss_6DD78__fzgx_owner + 0x0))
#endif
#pragma section code_type ".fzgxpool"
#ifdef __MWERKS__
extern void fzgx_sink(const void *);
void fn_3_A12C_fzgx_data_order(void);
void fn_3_A12C_fzgx_rodata_order(void);
void fn_3_A12C_fzgx_bss_order(void);
#endif
#pragma section code_type ".text"
#define SET_RETURN_CALLBACK()                              \
    do {                                                   \
        lbl_3_bss_24370__fzgx_offset_4 = fn_3_B30;                        \
        fn_3_A12C__lbl_3_bss_24370__fzgx_offset_8 = &fn_3_A12C__lbl_3_bss_F0.index;             \
        fn_3_A12C__lbl_3_bss_F0.flags |= 0x20000000;                  \
    } while (0)
#define DIALOG_INPUT(CONFIRM)                                                              \
    do {                                                                                   \
        u32 held;                                                                          \
        if ((lbl_1_bss_9F8[ctrl].unk_10 & 1) || (lbl_1_bss_9F8[ctrl].unk_12 & 1)) {          \
            fn_3_A12C__lbl_3_bss_6DD74 = 0;                                                           \
            fn_1_A2D84(0xA9011300);                                                        \
        }                                                                                  \
        if (((lbl_1_bss_9F8[ctrl].unk_10 >> 1) & 1) || ((lbl_1_bss_9F8[ctrl].unk_12 >> 1) & 1)) { \
            fn_3_A12C__lbl_3_bss_6DD74 = 1;                                                           \
            fn_1_A2D84(0xA9011300);                                                        \
        }                                                                                  \
        if ((lbl_1_bss_9F8[ctrl].unk_8 >> 9) & 1) {                                         \
            fn_3_A12C__lbl_3_bss_6DD74 = 1;                                                           \
        }                                                                                  \
        held = lbl_1_bss_9F8[ctrl].unk_8;                                                   \
        if (((held >> 8) & 1) || ((held >> 9) & 1)) {                                      \
            CONFIRM                                                                        \
        }                                                                                  \
    } while (0)
#define data_unk_160 lbl_3_data_160
#define data_unk_2E4 lbl_3_data_2E4
#define data_unk_35C lbl_3_data_35C
#define DIALOG_DRAW(MSGTBL, BUF)                                                           \
    do {                                                                                   \
        color = fn_3_A12C__lbl_3_rodata_44__fzgx_offset_4;                                                           \
        fn_1_53BD8(&color, fn_3_A12C__lbl_3_rodata_0__fzgx_offset_4, fn_3_A12C__lbl_3_rodata_0__fzgx_offset_8, fn_3_A12C__lbl_3_rodata_44__fzgx_offset_8, fn_3_A12C__lbl_3_rodata_44__fzgx_offset_C, fn_3_A12C__lbl_3_rodata_44__fzgx_offset_10); \
        msg = data_##MSGTBL[lbl_801A66B4];                                                     \
        fn_1_4AEC0(1);                                                                     \
        fn_1_4AEB4(fn_3_A12C__lbl_3_rodata_44__fzgx_offset_18);                                                       \
        fn_1_49410();                                                                      \
        fn_1_4955C(fn_3_A12C__lbl_3_rodata_44__fzgx_offset_38, fn_3_A12C__lbl_3_rodata_44__fzgx_offset_38);                                      \
        fn_1_4954C(fn_3_A12C__lbl_3_rodata_44__fzgx_offset_2C);                                                       \
        fn_1_495C8(9);                                                                     \
        fn_1_496FC(fn_3_A12C__lbl_3_rodata_0__fzgx_offset_4, fn_3_A12C__lbl_3_rodata_44__fzgx_offset_98);                                       \
        fn_1_4966C(fn_3_A12C__lbl_3_rodata_44__fzgx_offset_1C, fn_3_A12C__lbl_3_rodata_44__fzgx_offset_20);                                      \
        if (lbl_801A66B4 != 5) {                                                           \
            fn_1_495B0(0x80000000);                                                        \
            fn_1_49590(fn_3_A12C__lbl_3_rodata_0__fzgx_offset_14);                                                   \
            fn_1_4966C(fn_3_A12C__lbl_3_rodata_44__fzgx_offset_1C, fn_3_A12C__lbl_3_rodata_44__fzgx_offset_24);                                  \
        }                                                                                  \
        fn_3_BFC(BUF, msg, lbl_3_data_15CC, lbl_3_data_E80[fn_3_A12C__lbl_3_bss_2437C][lbl_801A66B4]);        \
        fn_3_BFC(BUF, BUF, lbl_3_data_15CC, lbl_3_data_E80[fn_3_A12C__lbl_3_bss_2437C][lbl_801A66B4]);        \
        fn_3_BFC(BUF, BUF, lbl_3_data_15CC, lbl_3_data_E80[fn_3_A12C__lbl_3_bss_2437C][lbl_801A66B4]);        \
        fn_1_4A0D8(BUF);                                                                   \
        fn_1_4AEC0(0);                                                                     \
        fn_1_4AEB4(fn_3_A12C__lbl_3_rodata_44__fzgx_offset_0);                                                       \
        fn_3_E64(&fn_3_A12C__lbl_3_bss_6DD74);                                                        \
    } while (0)
void fn_3_A12C(void);
#undef lbl_3_data_374
#undef fzgx_customize_data_prefix
#undef fzgx_customize_data_tail
#undef lbl_3_data_160
#undef lbl_3_data_2E4
#undef lbl_3_data_35C
#undef lbl_3_data_E80
#undef lbl_3_data_EC8
#undef lbl_3_data_15CC
#undef fn_3_A12C__lbl_3_rodata_0__fzgx_offset_4
#undef fn_3_A12C__lbl_3_rodata_0__fzgx_offset_8
#undef fn_3_A12C__lbl_3_rodata_0__fzgx_offset_14
#undef fn_3_A12C__lbl_3_rodata_44__fzgx_offset_0
#undef fn_3_A12C__lbl_3_rodata_44__fzgx_offset_8
#undef fn_3_A12C__lbl_3_rodata_44__fzgx_offset_C
#undef fn_3_A12C__lbl_3_rodata_44__fzgx_offset_10
#undef fn_3_A12C__lbl_3_rodata_44__fzgx_offset_18
#undef fn_3_A12C__lbl_3_rodata_44__fzgx_offset_1C
#undef fn_3_A12C__lbl_3_rodata_44__fzgx_offset_20
#undef fn_3_A12C__lbl_3_rodata_44__fzgx_offset_24
#undef fn_3_A12C__lbl_3_rodata_44__fzgx_offset_2C
#undef fn_3_A12C__lbl_3_rodata_44__fzgx_offset_38
#undef fn_3_A12C__lbl_3_rodata_44__fzgx_offset_98
#undef SET_RETURN_CALLBACK
#undef DIALOG_INPUT
#undef data_unk_160
#undef data_unk_2E4
#undef data_unk_35C
#undef DIALOG_DRAW
#undef fn_3_A12C_saves
#include "rel/customize/globals.h"
#ifdef __MWERKS__
typedef struct {
    u8 pad[0x324];
    s32 unk_324;
    u8 tail[0x118];
} fn_3_AC4C_CustomizeEntry;
#else
typedef CustomizeEntry fn_3_AC4C_CustomizeEntry;
#endif
extern void fn_1_80F1C(s32, void *);
extern void fn_1_14DBCC(void *);
extern void fn_80071718(void *);
void fn_3_AC4C(void);

/* fzgx:begin fn_3_60C8 */
void fn_3_60C8(void) {
    struct fn_3_60C8_fn_3_60C8_lbl_3_bss_20854 *p_lbl_3_bss_20854;
    u32 v0;
    s32 v2;
    uptr v3;
    uptr v4;
    s32 v5;
    if ((s32)(*(struct fn_3_60C8_fn_3_60C8_lbl_3_data_11D4 *)&lbl_3_data_11D4).unk_0 != -1) {
    v0 = 1;
    fn_1_12A2B8(v0);
    v0 = *(u32 *)&lbl_3_data_11D4;
    fn_1_12A2D0(v0);
    } else {
    v0 = 0;
    fn_1_12A2B8(v0);
    }
    p_lbl_3_bss_20854 = (struct fn_3_60C8_fn_3_60C8_lbl_3_bss_20854 *)&(*(struct fn_3_60C8_fn_3_60C8_lbl_3_bss_20854 *)&lbl_3_bss_20854);
{
    s32 v1;
    v1 = 0;
    v2 = 0;
    while ((s16)v1 < 41) {
    fn_1_7F934((void *)(p_lbl_3_bss_20854->unk_0 + v2));
    v2 += CUSTOMIZE_ENTRY_SIZE;
    v1++;
}
    }
    v3 = (*(struct fn_3_60C8_fn_3_60C8_lbl_1_bss_6D82C *)&lbl_1_bss_6D82C).unk_0;
    v4 = v3;
    if (v3 != 0) {
    fn_80071718((void *)v4);
    (*(struct fn_3_60C8_fn_3_60C8_lbl_1_bss_6D82C *)&lbl_1_bss_6D82C).unk_0 = 0;
    }
    v5 = *(u32 *)&lbl_3_data_11D4;
    if (v5 != -1) {
    fn_1_12A734(v5);
    }
    v5 = 0;
    (*(struct fn_3_60C8_fn_3_60C8_lbl_3_data_11D4 *)&lbl_3_data_11D4).unk_0 = -1;
    fn_1_12A2B8(v5);
}
/* fzgx:end fn_3_60C8 */

/* fzgx:begin fn_3_6540 */
void fn_3_6540(void) {
    if (lbl_1_bss_96A != 0x5d) {
        if (lbl_3_data_B8 != -1) {
            fn_1_435C(lbl_3_bss_20850);
            fn_1_426C(lbl_3_data_B8);
            lbl_3_data_B8 = -1;
        }
        fn_1_48140(0xa3);
    }
}
/* fzgx:end fn_3_6540 */

/* fzgx:begin fn_3_65B0 */
void fn_3_65B0(u32 value) {
    switch ((u16)value) {
    case 0:
        fn_1_F7D6C();
        fn_1_F7E24();
        break;
    case 1:
        fn_1_F7D18();
        fn_1_F7DC0();
        break;
    case 2:
        if (fn_1_F8A38(0) == 0) {
            fn_1_F8AD4(0);
        }
        fn_1_F8A58(0);
        if (fn_1_F8A38(1) == 0) {
            fn_1_F8AD4(1);
        }
        fn_1_F8A58(1);
        if (fn_1_F8A38(2) == 0) {
            fn_1_F8AD4(2);
        }
        fn_1_F8A58(2);
        if (fn_1_F8A38(3) == 0) {
            fn_1_F8AD4(3);
        }
        fn_1_F8A58(3);
        if (fn_1_F8A38(4) == 0) {
            fn_1_F8AD4(4);
        }
        fn_1_F8A58(4);
        if (fn_1_F8A38(5) == 0) {
            fn_1_F8AD4(5);
        }
        fn_1_F8A58(5);
        break;
    case 3:
        fn_1_F83F0(0x11);
        fn_1_F83F0(0x26);
        fn_1_F83F0(0x34);
        break;
    case 4:
        fn_1_F83F0(0x16);
        fn_1_F83F0(0x30);
        fn_1_F83F0(0x3e);
        break;
    case 5:
        fn_1_F83F0(8);
        fn_1_F83F0(0x2c);
        fn_1_F83F0(0x49);
        break;
    case 6:
        fn_1_F83F0(0xb);
        fn_1_F83F0(0x2e);
        fn_1_F83F0(0x39);
        break;
    case 7:
        fn_1_F83F0(1);
        fn_1_F83F0(0x1a);
        fn_1_F83F0(0x46);
        break;
    case 8:
        if (fn_1_F8C50(1) == 0) {
            fn_1_F8C74(1);
        }
        fn_1_F8C00(1);
        break;
    case 9:
        if (fn_1_F8C50(0) == 0) {
            fn_1_F8C74(0);
        }
        fn_1_F8C00(0);
        break;
    }
}
/* fzgx:end fn_3_65B0 */

/* fzgx:begin fn_3_679C */
void fn_3_679C(void) {
    u32 v0;
    u32 t0;

    t0 = fn_1_15BBC4();
    v0 = t0;
    if ((t0 & 0xFFFF) != 65535) {
        if ((s32)(*(struct fn_3_679C_fn_3_679C_lbl_3_bss_7E080 *)&lbl_3_bss_7E080).unk_0 == 0) {
            (*(struct fn_3_679C_fn_3_679C_lbl_3_bss_7E080 *)&lbl_3_bss_7E080).unk_0 = 1;
            fn_3_65B0(v0);
            v0 = 0xA9000000;
            v0 += 1024;
            fn_1_A2D84(v0);
            lbl_3_bss_8 = 1;
        }
    } else {
        (*(struct fn_3_679C_fn_3_679C_lbl_3_bss_7E080 *)&lbl_3_bss_7E080).unk_0 = 0;
    }
}
/* fzgx:end fn_3_679C */

/* fzgx:begin fn_3_837C */
s32 fn_3_837C(s16 arg0) {
    return memcmp((uptr)(&lbl_3_bss_243C0), (uptr)(((u8 *)(&lbl_3_bss_140) + (arg0 * 0x81C0))), 0x81C0U) != 0;
}
#undef RECORD
/* fzgx:end fn_3_837C */
