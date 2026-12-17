/* PAL (GFZP01) code-only regional fragments of rel/main_rel/sound.c: the USA blocks of the functions whose PAL retail code is the same; file-scope data
   definitions are extern declarations (the data stays the retail one), symbol names are PAL's. USA does not build this file. */
#include "types.h"
#include "version.h"
#include "game/main_rel/car_types.h"
#include "fzgx_layout.h"
#include "rel/main_rel/game_task.h"
#include "fzgx_interior.h"
#include "rel_module.h"
#include "dolphin/types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/sound.h"
#include "rel/main_rel/sound_state.h"
#include "dolphin/hw_regs.h"
#include "dolphin/os/OSTime.h"
#include "dolphin/ar.h"
#include "dolphin/arq.h"
#include "dolphin/ax.h"
#include "dolphin/axfx.h"
#include "dolphin/mix.h"
#include "dolphin/dvd.h"
#include "dol/avfile.h"
#include "rel/main_rel/ptclput.h"
#include "sofdec/sj.h"
#include "dolphin/os/OSFastCast.h"
#include "game/vec3.h"
#include "mathutil_vec_distance_sq.h"
#include "fzgx_ppcfp_expr.h"
#include "rel/main_rel/car_test.h"
#if VERSION == VERSION_PAL
/* GFZP01's bank files, in retail order (.data 0x344E8-0x34670): per channel a PCM file (.bin) and a header file (.tbl), the two
 * size tables fn_800678E4 lays the pools out from, and the file name the heap calls are given. USA/JP name the same string
 * lbl_1_data_33F1C. */
#define lbl_1_data_33F1C lbl_1_data_34668
#if defined(__MWERKS__) && !defined(FZGX_PAL_ORACLE)
/* The retail data objects (the GFZP01 build links them from its own .data): declarations only. FZGX_PAL_ORACLE is defined by the
 * PAL proof compiles (tools of the PAL sound work), which need the objects in the TU to get retail's base-relative accesses. */
extern char lbl_1_data_344E8[25];
extern char lbl_1_data_34504[25];
extern char lbl_1_data_34520[25];
extern char lbl_1_data_3453C[25];
extern const char *lbl_1_data_34558[4];
extern char lbl_1_data_34568[25];
extern char lbl_1_data_34584[25];
extern char lbl_1_data_345A0[25];
extern char lbl_1_data_345BC[25];
extern const char *lbl_1_data_345D8[4];
extern u32 lbl_1_data_345E8[16];
extern u32 lbl_1_data_34628[16];
extern char lbl_1_data_34668[8];
#else
#ifdef __MWERKS__
/* the sound TU's .data starts 0x7488 bytes earlier: the objects below are reached off that base, as in retail */
char fzgx_pool_pal_data_gap[0x7488] = {1};
#endif
char lbl_1_data_344E8[25] = "/snd/normal_se/PACK0.bin";
char lbl_1_data_34504[25] = "/snd/normal_se/PACK1.bin";
char lbl_1_data_34520[25] = "/snd/normal_se/PACK2.bin";
char lbl_1_data_3453C[25] = "/snd/normal_se/PACK3.bin";
const char *lbl_1_data_34558[4] = {lbl_1_data_344E8, lbl_1_data_34504, lbl_1_data_34520, lbl_1_data_3453C};
char lbl_1_data_34568[25] = "/snd/normal_se/PACK0.tbl";
char lbl_1_data_34584[25] = "/snd/normal_se/PACK1.tbl";
char lbl_1_data_345A0[25] = "/snd/normal_se/PACK2.tbl";
char lbl_1_data_345BC[25] = "/snd/normal_se/PACK3.tbl";
const char *lbl_1_data_345D8[4] = {lbl_1_data_34568, lbl_1_data_34584, lbl_1_data_345A0, lbl_1_data_345BC};
u32 lbl_1_data_345E8[16] = {0x10000, 0x10000}; /* main-memory bytes per bank header buffer */
u32 lbl_1_data_34628[16] = {0x7A140, 0x635F00}; /* ARAM bytes per channel */
char lbl_1_data_34668[8] = "sound.c";
#endif
extern s32 fn_800678E4(u32 *arg0, u32 *arg1);
extern s32 fn_80067EC0(u32 arg0);
extern s32 fn_800686C4(void *data, void *pcm, u32 arg2);
#endif
/* the __LINE__ the retail sound.c passed to the heap allocator: GFZP01's file has more lines above */
#define SND_LINE(usa, pal) VERSION_SELECT(usa, pal, usa)
#if VERSION == VERSION_PAL
#define SND_CHANNELS 2 /* GFZP01 drives two bank channels where USA/JP have four (keys 1-3 and the music one) */
#else
#define SND_CHANNELS 4
#endif
typedef struct SoundPair {
    s8 a;
    s8 b;
} SoundPair;
#include "adx/adxt.h"
#include "rel/main_rel/game_mode.h"
#ifdef __MWERKS__
typedef struct {
    u8 unk_0[0x3A0];
    void *unk_3A0;
} SoundObject;
#else
/* the host Car is wider than retail's (pointers are 8 bytes): unk_3A0 sits at 0x410 there, not 0x3A0 */
typedef Car SoundObject;
#endif
typedef struct {
    u8 unk_0;
    u8 unk_1;
} CounterEntry;
#ifdef __MWERKS__
#define BSS_B4(v) ((v).b4)
#else
/* MWCC allocates bitfields from the MSB (b0 = 0xF0, b4 = 0x08, b5 = 0x07); GCC little-endian from the LSB */
#define BSS_B4(v) (((v).bits >> 3) & 1)
#endif
typedef struct {
#ifdef __MWERKS__
    u8 b0 : 4;
    u8 b4 : 1;
    u8 b5 : 3;
#else
    u8 bits;
#endif
    u8 pad[5];
} BssA88;
typedef struct {
#ifdef __MWERKS__
    u8 b0 : 4;
    u8 b4 : 1;
    u8 b5 : 3;
#else
    u8 bits;
#endif
} BssCC0;
typedef CarBody SoundCar;
typedef struct {
    f32 x, y, z;
} SndVec;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Fn183D28Vec3;
typedef struct {
    u8 flags;
    u8 id;
    u8 pad2[0xE];
    f32 pitch;
} SndSlot;
extern const f32 lbl_1_rodata_42E0;
extern u32 lbl_801A6410;
extern u32 OSGetSoundMode(void);
extern u32 fn_1_44A4(void);
extern u32 fn_80020778(void);
extern ADXTHandle *fn_8004CD70(s32, void *, s32);
extern void fn_8004E59C(void *params);
extern void fn_8004EC34(u32 *p);
#include "sasnd/sasnd_api.h"
extern void *fn_1_45D0(int heap, s32 size, const char *file, int line);
extern void AIInit(u8 *stack);
extern void fn_1_4438(void);
extern void *fn_1_9FE74(u32 size);
extern void fn_1_9FEE8(void *arg);
extern void fn_1_9FF50(void *obj, const char *msg);
extern void fn_1_9FF54(s32 arg0, u32 arg1);
extern void fn_1_9FF58(void);
extern void fn_1_A04AC(u32 arg0, u32 arg1);
extern void fn_1_A2E24(u32 arg0, u32 arg1, s32 arg2);
extern void fn_80008BEC(void *dest, int value, u32 size);
extern void fn_80020724(void);
extern void AXARTInit(void);
extern void fn_800411F4(void);
extern void fn_8004B7D4(u32 value);
extern void fn_8004BBA4(void (*func)(void *obj, const char *msg), void *obj);
extern void fn_80065890(s32 value);
extern void fn_8006589C(void (*callback)(s32, u32));
extern void fn_800658A8(void (*callback)(u32, u32));
extern int fn_80008E84(int heap);
extern void fn_1_46B4(int heap, void *ptr, const char *file, int line);
extern s8 lbl_1_bss_6EAA6;
extern u8 lbl_1_bss_6EAA4;
extern void fn_80067974(void);
extern void AXARTServiceSounds(void);
extern u8 lbl_1_bss_6EAA8[8];
extern u8 lbl_1_bss_6EAB0;
extern u8 lbl_1_bss_6F1E1;
extern void fn_1_A2DF4(s32, u32, s32);
extern void fn_1_A0680(void);
extern s32 fn_80067898(u32 value);
extern void fn_800674FC(u16 arg0, u32 arg1, s16 arg2);
extern s16 camera_get_mode(void);
extern u8 lbl_1_bss_6F2D8[];
extern s32 fn_80067344(u32 arg0, u32 arg1, u32 arg2, u32 arg3);
extern void fn_1_A5470(s32 value);
extern u8 fn_1_3F13C(void);
extern int fn_1_EB0B0(void);
extern u32 fn_1_F1B94(void);
extern u32 lbl_1_rodata_45D0[];
extern u32 lbl_1_rodata_4718[];
extern u32 lbl_1_rodata_4730[];
extern u32 lbl_1_rodata_47A8[];
extern u8 lbl_1_bss_6F41C[260];
extern s8 fn_1_86690(s8 index);
extern const u32 lbl_1_rodata_4820[41];
extern s32 fn_8004C658(ADXTHandle *arg0);
extern s32 fn_8004BBCC(ADXTHandle *object);
extern void ADXT_Pause(ADXTHandle *handle, s32 paused);
extern int fn_1_3FC38(void);
extern s32 fn_80063094(s32 arg0, s32 arg1, s32 arg2);
extern s32 fn_80065D70(u32 arg0);
#if VERSION == VERSION_PAL
/* GFZP01's bank loaders (src/dol/sasnd/sasnd_core.c): a bank per channel, loaded and unloaded together with their callers here */
extern s32 fn_800677D8(u32 arg0);
#endif
extern void fn_1_A266C(void);
extern s32 fn_1_3F1AC(void);
extern void fn_8004EBF4(void);
extern u32 fn_80023638(void);
extern void fn_1_A04C4(void);
extern void fn_1_446C(void);
extern u32 fn_80067DE4(void);
extern void fn_8004BF0C(ADXTHandle *arg0, s32 arg1);
extern void ADXT_Stop(ADXTHandle *handle);
extern s32 fn_1_D357C(void);
extern void fn_8004CAC8(ADXTHandle *arg0);
extern void ADXT_Finish(void);
extern void fn_8004E4DC(void);
extern void AXARTQuit(void);
extern void fn_800207B4(void);
extern void fn_1_A0D7C(void);
extern void fn_1_A3A1C(void);
extern void fn_1_A31E4(void);
extern u32 fn_1_864E8(s32 arg0);
extern void fn_1_A54FC(void);
extern void fn_1_A5590(void);
extern void fn_1_A24CC(void);
extern void fn_1_A116C(void);
extern BOOL DVDOpen(const char *fileName, DVDFileInfo *fileInfo);
extern s32 DVDClose(DVDFileInfo *fileInfo);
extern s32 fn_800658B4(s32 arg0, u32 arg1);
extern u32 fn_80006354(DVDFileInfo *fileInfo, void *addr, u32 length, u32 offset);
extern u32 fn_80066C14(void *, u32);
extern char lbl_1_data_33E9C[];
extern char lbl_1_data_33EB8[];
extern char lbl_1_data_33ED4[];
extern u32 fn_1_F2F34(void);
extern u8 lbl_1_rodata_437C[48];
extern s8 lbl_1_rodata_43AC[8];
extern const f32 lbl_1_rodata_42E4;
extern const f32 lbl_1_rodata_42E8;
extern void fn_8004D18C(void *, const char *);
extern const f32 lbl_1_rodata_42F8;
extern u8 lbl_1_rodata_43B4[184];
extern SoundObject *fn_1_86854(s8 arg0);
extern s16 fn_1_3F0C8(void);
extern u8 lbl_1_bss_A88[24];
extern u8 lbl_1_bss_CC0[152];
extern u32 fn_1_3F854(void);
extern u32 fn_1_86514(int index);
extern void fn_1_14E9E4(int arg0, void *arg1);
extern u32 lbl_1_rodata_451C[5];
extern u32 lbl_1_rodata_4478[41];
extern void *fn_1_86254(int index);
extern void fn_1_A4DF4(void);
extern s32 fn_800672E4(u32 arg0, s32 arg1);
extern const f32 lbl_1_rodata_446C;
extern const f32 lbl_1_rodata_4470;
extern const f32 lbl_1_rodata_4474;
extern s32 fn_8004BED0(ADXTHandle *arg0);
#ifdef __MWERKS__
extern Obj_1_bss_6EAC6 lbl_1_bss_6EAB4__fzgx_offset_12;
#else
/* sound.c's .bss (sound_state.h) by owner: the generated headers keep their own views of the
 * objects other files share, the rest are declared here */
extern u8 lbl_1_bss_6EAA5;
extern u8 lbl_1_bss_6F239;
extern SoundRaceState lbl_1_bss_6F23C;
extern SoundMix lbl_1_bss_6F244;
extern s8 lbl_1_bss_6F2C4;
extern u32 lbl_1_bss_6F2C8[4];
extern u8 lbl_1_bss_6F316;
extern u8 lbl_1_bss_6F317;
extern u16 lbl_1_bss_6F318;
extern u8 lbl_1_bss_6F31A;
extern u8 lbl_1_bss_6F31B;
extern SoundMusic lbl_1_bss_6F31C;
extern f32 lbl_1_bss_6F3A4[30];
#define SND_WAIT lbl_1_bss_6EA9C
#define SND_CONTROL (*(SoundControl *)&lbl_1_bss_6EAB4)
#define SND_SYSTEM (*(SoundSystem *)&lbl_1_bss_6EAD0)
#define SND_SLOTS (*(SoundSlots *)&lbl_1_bss_6F1E4)
#define lbl_1_bss_6EAB4__fzgx_offset_12 (*(Obj_1_bss_6EAC6 *)&SND_CONTROL.started)
#endif
extern const f32 lbl_1_rodata_4544;
extern const f32 lbl_1_rodata_4548;
extern u32 fn_1_864FC(u32 index);
extern u32 lbl_801A66C8[];
extern const f32 lbl_1_rodata_454C;
extern u32 fn_1_5910(void);
extern void fn_1_681C(u32 index, u32 *output);
extern s32 fn_1_58C4(void);
extern u32 lbl_8006DCA4(void);
extern void lbl_8006E1B0(Fn183D28Vec3 *, Fn183D28Vec3 *);
extern void fn_8006EF10(void *arg0, s16 *arg1, s16 *arg2);
extern f32 lbl_8006D188(s32);
#ifdef __MWERKS__
extern void fzgx_sink(void *);
#endif
extern const f32 lbl_1_rodata_4588;
extern const f32 lbl_1_rodata_458C;
extern const f32 lbl_1_rodata_4590;
extern const f32 lbl_1_rodata_4564;
extern SndSlot lbl_1_bss_6F1E4[];
extern void fn_1_8658C(int index, Vec3 *out);
extern void fn_1_6898(u32 index, u32 *output);
extern s32 camera_get_state(void);
extern f32 lbl_8006D0B4(f32);
extern u32 lbl_1_bss_6F5C0;
#ifdef __MWERKS__
extern u8 lbl_1_bss_6F5C4[44];
#else
/* the stack of loaded modules: pointer slots (lbl_1_bss_6F5C0.c) */
extern void *lbl_1_bss_6F5C4[11];
#endif
extern s32 fn_80006B70(const char *, AvFile *);
extern u32 fn_80006DE8(AvFile *);
extern s32 fn_80006D1C(AvFile *, void *, s32, s32);
extern s32 fn_80006CE4(AvFile *);
extern long fn_80009CD4(void *ptr, u32 arg1, const char *file, int line);
extern void OSReport(const char *msg, ...);
extern void OSPanic(const char *file, int line, const char *msg, ...);
extern void OSLink(void *, void *);
extern void OSLinkFixed(void *, void *);
extern char lbl_1_rodata_42FC[42];
extern u8 lbl_1_bss_6F243;
extern u16 lbl_1_rodata_4328[42];
extern const f32 lbl_1_rodata_4530;
extern const f32 lbl_1_rodata_4534;
extern const f32 lbl_1_rodata_4538;
extern const f32 lbl_1_rodata_453C;

void *fn_1_9FE74(u32 size);
void fn_1_9FEE8(void *arg);
void fn_1_9FF50(void *obj, const char *msg);
void fn_1_9FF54(s32 arg0, u32 arg1);
void fn_1_9FF58(void);
void fn_1_9FF9C(void);
#ifdef __MWERKS__
u32 fn_1_9FFD8__fzgx_obj_lbl_1_bss_6EA98;
u32 fn_1_9FFD8__fzgx_obj_lbl_1_bss_6EA9C[2];
u8 fn_1_9FFD8__lbl_1_bss_6EAA4;
u8 fn_1_9FFD8__fzgx_pool_lbl_1_bss_6EA98_gap_6EAA5;
s8 fn_1_9FFD8__lbl_1_bss_6EAA6;
u8 fn_1_9FFD8__fzgx_pool_lbl_1_bss_6EA98_gap_6EAA7;
u8 fn_1_9FFD8__lbl_1_bss_6EAA8[8];
u8 fn_1_9FFD8__lbl_1_bss_6EAB0;
u8 fn_1_9FFD8__fzgx_pool_lbl_1_bss_6EA98_gap_6EAB1;
u16 fn_1_9FFD8__fzgx_pool_lbl_1_bss_6EA98_gap_6EAB1_fill_6EAB2;
u32 fn_1_9FFD8__fzgx_obj_lbl_1_bss_6EAB4;
u16 fn_1_9FFD8__lbl_1_bss_6EAB4__fzgx_offset_4;
u16 fn_1_9FFD8__lbl_1_bss_6EAB4__fzgx_offset_6;
f32 fn_1_9FFD8__lbl_1_bss_6EAB4__fzgx_offset_8;
f32 fn_1_9FFD8__lbl_1_bss_6EAB4__fzgx_offset_C;
u8 fn_1_9FFD8__lbl_1_bss_6EAB4__fzgx_offset_10;
u8 fn_1_9FFD8__lbl_1_bss_6EAB4__fzgx_offset_11;
u8 fn_1_9FFD8__fzgx_obj_lbl_1_bss_6EAC6;
u8 fn_1_9FFD8__lbl_1_bss_6EAC6__fzgx_offset_1;
uptr fn_1_9FFD8__lbl_1_bss_6EAC6__fzgx_offset_2;
u32 fn_1_9FFD8__lbl_1_bss_6EAC6__fzgx_offset_6;
uptr fn_1_9FFD8__fzgx_obj_lbl_1_bss_6EAD0;
u32 fn_1_9FFD8__lbl_1_bss_6EAD0__fzgx_offset_4;
u8 fn_1_9FFD8__lbl_1_bss_6EAD0__fzgx_offset_8;
u8 fn_1_9FFD8__lbl_1_bss_6EAD0__fzgx_offset_9;
u16 fn_1_9FFD8__lbl_1_bss_6EAD0__fzgx_offset_A;
u32 fn_1_9FFD8__lbl_1_bss_6EAD0__fzgx_offset_C[447];
#else
#define fn_1_9FFD8__fzgx_obj_lbl_1_bss_6EA98 (lbl_1_bss_6EA98.unk_0)
#define fn_1_9FFD8__fzgx_pool_lbl_1_bss_6EA98_gap_6EAA5 (lbl_1_bss_6EAA5)
#define fn_1_9FFD8__lbl_1_bss_6EAA6 (lbl_1_bss_6EAA6)
#define fn_1_9FFD8__lbl_1_bss_6EAB0 (lbl_1_bss_6EAB0)
#define fn_1_9FFD8__fzgx_obj_lbl_1_bss_6EAB4 (SND_CONTROL.flags)
#define fn_1_9FFD8__lbl_1_bss_6EAB4__fzgx_offset_4 (SND_CONTROL.unk_4)
#define fn_1_9FFD8__lbl_1_bss_6EAB4__fzgx_offset_8 (SND_CONTROL.fade_step[0])
#define fn_1_9FFD8__lbl_1_bss_6EAB4__fzgx_offset_C (SND_CONTROL.fade_step[1])
#define fn_1_9FFD8__lbl_1_bss_6EAB4__fzgx_offset_10 (SND_CONTROL.track)
#define fn_1_9FFD8__lbl_1_bss_6EAB4__fzgx_offset_11 (SND_CONTROL.unk_11)
#define fn_1_9FFD8__fzgx_obj_lbl_1_bss_6EAC6 (SND_CONTROL.started)
#define fn_1_9FFD8__lbl_1_bss_6EAC6__fzgx_offset_2 (*(uptr *)&SND_CONTROL.work)
#define fn_1_9FFD8__lbl_1_bss_6EAC6__fzgx_offset_6 (SND_CONTROL.aram)
#define fn_1_9FFD8__fzgx_obj_lbl_1_bss_6EAD0 (*(uptr *)&SND_SYSTEM.unk_0)
#define fn_1_9FFD8__lbl_1_bss_6EAD0__fzgx_offset_8 (*(u8 *)&SND_SYSTEM.profile)
#endif
#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
void fn_1_9FFD8_fzgx_bss_layout(void);
#pragma section code_type ".text"
#endif
void fn_1_9FFD8(void);
typedef struct fn_1_A0214_SoundEntry {
    u32 unk_0;
    u8 pad_4[0x2C];
    u32 unk_30;
    u32 unk_34;
} fn_1_A0214_SoundEntry; /* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
#ifdef __MWERKS__
u32 fn_1_A0214__fzgx_obj_lbl_1_bss_6EA98;
u32 fn_1_A0214__fzgx_obj_lbl_1_bss_6EA9C[2];
u8 fn_1_A0214__fzgx_obj_lbl_1_bss_6EAA4;
u8 fn_1_A0214__lbl_1_bss_6EAA5__fzgx_offset_0;
u8 fn_1_A0214__fzgx_obj_lbl_1_bss_6EAA6;
u32 fn_1_A0214__fzgx_obj_lbl_1_bss_6EAA8[2];
u8 fn_1_A0214__fzgx_obj_lbl_1_bss_6EAB0;
u8 fn_1_A0214__fzgx_obj_lbl_1_bss_6EAB4[18];
u8 fn_1_A0214__fzgx_obj_lbl_1_bss_6EAC6;
u8 fn_1_A0214__lbl_1_bss_6EAC6__fzgx_offset_1;
u8 fn_1_A0214__lbl_1_bss_6EAC6__fzgx_offset_2;
u8 fn_1_A0214__lbl_1_bss_6EAC6__fzgx_offset_3;
u8 fn_1_A0214__lbl_1_bss_6EAC6__fzgx_offset_4;
u8 fn_1_A0214__lbl_1_bss_6EAC6__fzgx_offset_5;
u8 fn_1_A0214__lbl_1_bss_6EAC6__fzgx_offset_6;
u8 fn_1_A0214__lbl_1_bss_6EAC6__fzgx_offset_7;
u8 fn_1_A0214__lbl_1_bss_6EAC6__fzgx_offset_8;
u8 fn_1_A0214__lbl_1_bss_6EAC6__fzgx_offset_9;
u32 fn_1_A0214__fzgx_obj_lbl_1_bss_6EAD0[2];
fn_1_A0214_SoundEntry fn_1_A0214__lbl_1_bss_6EAD0__fzgx_offset_8[32];
u8 fn_1_A0214__fzgx_obj_lbl_1_bss_6F1D8;
u32 fn_1_A0214__fzgx_obj_lbl_1_bss_6F1DC;
#else
#define fn_1_A0214__lbl_1_bss_6EAA5__fzgx_offset_0 (lbl_1_bss_6EAA5)
#define fn_1_A0214__fzgx_obj_lbl_1_bss_6EAD0 ((uptr *)&SND_SYSTEM.unk_0)
#define fn_1_A0214__lbl_1_bss_6EAD0__fzgx_offset_8 (*(fn_1_A0214_SoundEntry (*)[32])&SND_SYSTEM.profile)
#define fn_1_A0214__fzgx_obj_lbl_1_bss_6F1D8 (lbl_1_bss_6F1D8)
#define fn_1_A0214__fzgx_obj_lbl_1_bss_6F1DC (lbl_1_bss_6F1DC)
#endif
#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") void fn_1_A0214_fzgx_bss_prime(void);
#pragma section code_type ".text"
#endif
void fn_1_A0214(void);
#ifdef __MWERKS__
u32 fn_1_A02F0__fzgx_obj_lbl_1_bss_6EA98;
u32 fn_1_A02F0__fzgx_obj_lbl_1_bss_6EA9C; /* volatile: the wait loop's start tick and flag; the flag is cleared by the fn_1_9FF58 callback (fn_1_A04C4 registers it) */
volatile OSTick fn_1_A02F0__lbl_1_bss_6EA9C__fzgx_offset_4;
volatile u8 fn_1_A02F0__fzgx_obj_lbl_1_bss_6EAA4; /* fzgx-allow: S2 cleared by the fn_1_9FF58 callback */
u8 fn_1_A02F0__fzgx_obj_lbl_1_bss_6EAA5;
u8 fn_1_A02F0__fzgx_pool_gap_6EAA6;
u8 fn_1_A02F0__fzgx_pool_gap_6EAA7;
u8 fn_1_A02F0__fzgx_pool_gap_6EAA8[0x8];
u8 fn_1_A02F0__fzgx_obj_lbl_1_bss_6EAB0;
u8 fn_1_A02F0__fzgx_pool_gap_6EAB1;
u8 fn_1_A02F0__fzgx_pool_gap_6EAB2;
u8 fn_1_A02F0__fzgx_pool_gap_6EAB3;
u8 fn_1_A02F0__fzgx_pool_gap_6EAB4[0x10];
u8 fn_1_A02F0__fzgx_pool_gap_6EAC4;
u8 fn_1_A02F0__fzgx_pool_gap_6EAC5;
u8 fn_1_A02F0__fzgx_obj_lbl_1_bss_6EAC6;
u8 fn_1_A02F0__fzgx_pool_gap_6EAC7;
void *fn_1_A02F0__lbl_1_bss_6EAC6__fzgx_offset_2;
u32 fn_1_A02F0__lbl_1_bss_6EAC6__fzgx_offset_6;
void **fn_1_A02F0__fzgx_obj_lbl_1_bss_6EAD0;
#else
#define fn_1_A02F0__lbl_1_bss_6EA9C__fzgx_offset_4 (*(volatile OSTick *)&SND_WAIT.wait_start) /* volatile as in the MWCC definition */
#define fn_1_A02F0__fzgx_obj_lbl_1_bss_6EAA4 (*(volatile u8 *)&lbl_1_bss_6EAA4) /* volatile as in the MWCC definition */
#define fn_1_A02F0__fzgx_obj_lbl_1_bss_6EAA5 (lbl_1_bss_6EAA5)
#define fn_1_A02F0__fzgx_obj_lbl_1_bss_6EAB0 (lbl_1_bss_6EAB0)
#define fn_1_A02F0__lbl_1_bss_6EAC6__fzgx_offset_2 (SND_CONTROL.work)
#define fn_1_A02F0__lbl_1_bss_6EAC6__fzgx_offset_6 (SND_CONTROL.aram)
#define fn_1_A02F0__fzgx_obj_lbl_1_bss_6EAD0 (*(void ** *)&SND_SYSTEM.unk_0)
#endif
#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
void fn_1_A02F0_fzgx_bss_layout(void);
#pragma section code_type ".text"
#endif
inline void fn_1_A02F0_wait(void);
void fn_1_A02F0(void);
void fn_1_A04AC(u32 arg0, u32 arg1);
struct fn_1_A04C4_lbl_1_bss_6EA98 {
    u8 pad_0[0xD];
    u8 unk_D;
    u8 unk_E;
    u8 pad_F[0x9];
    u8 unk_18;
    u8 pad_19[0x3];
    u32 unk_1C;
    u16 unk_20;
    u8 pad_22[0x2];
    f32 unk_24;
    f32 unk_28;
    u8 unk_2C;
    u8 unk_2D;
    u8 pad_2E[0x2];
    uptr unk_30;
    u8 pad_34[0x4];
    uptr unk_38;
};
#ifdef __MWERKS__
void fn_1_A04C4(void);
#else
void fn_1_A04C4(void);
#endif
typedef struct {
    u8 unk_0;
    u8 unk_1;
    u8 unk_2;
    u8 pad_3[0x11];
} fn_1_A0680_Voice;
typedef SoundStreams fn_1_A0680_Players;
inline void fn_1_A0680_send(s32 channel, u32 command, s32 value);
#ifdef __MWERKS__
u32 fn_1_A0680__fzgx_obj_lbl_1_bss_6EA98;
u32 fn_1_A0680__fzgx_obj_lbl_1_bss_6EA9C; /* volatile: the wait loop's start tick and flag; the flag is cleared by the fn_1_9FF58 callback (fn_1_A04C4 registers it) */
volatile OSTick fn_1_A0680__lbl_1_bss_6EA9C__fzgx_offset_4;
volatile u8 fn_1_A0680__fzgx_obj_lbl_1_bss_6EAA4; /* fzgx-allow: S2 cleared by the fn_1_9FF58 callback */
u8 fn_1_A0680__fzgx_obj_lbl_1_bss_6EAA5;
u8 fn_1_A0680__fzgx_obj_lbl_1_bss_6EAA6;
u8 fn_1_A0680__fzgx_pool_gap_6EAA7;
u8 fn_1_A0680__fzgx_pool_gap_6EAA8[0xC];
u32 fn_1_A0680__fzgx_obj_lbl_1_bss_6EAB4;
u8 fn_1_A0680__fzgx_pool_gap_6EAB8[0xC];
u8 fn_1_A0680__lbl_1_bss_6EAB4__fzgx_offset_10;
u8 fn_1_A0680__fzgx_pool_gap_6EAC5;
u8 fn_1_A0680__fzgx_obj_lbl_1_bss_6EAC6;
u8 fn_1_A0680__fzgx_pool_gap_6EAC7;
u8 fn_1_A0680__fzgx_pool_gap_6EAC8[0x8];
fn_1_A0680_Players *fn_1_A0680__fzgx_obj_lbl_1_bss_6EAD0;
u32 fn_1_A0680__lbl_1_bss_6EAD0__fzgx_offset_4;
u8 fn_1_A0680__lbl_1_bss_6EAD0__fzgx_offset_8[0x700];
u8 fn_1_A0680__fzgx_pool_gap_6F1D8[0xC];
fn_1_A0680_Voice fn_1_A0680__fzgx_obj_lbl_1_bss_6F1E4[4];
u8 fn_1_A0680__lbl_1_bss_6F1E4__fzgx_offset_50[4];
u8 fn_1_A0680__lbl_1_bss_6F1E4__fzgx_offset_54;
u8 fn_1_A0680__fzgx_obj_lbl_1_bss_6F239;
u8 fn_1_A0680__fzgx_pool_gap_6F23A;
u8 fn_1_A0680__fzgx_pool_gap_6F23B;
u32 fn_1_A0680__fzgx_obj_lbl_1_bss_6F23C;
u8 fn_1_A0680__lbl_1_bss_6F23C__fzgx_offset_4;
u8 fn_1_A0680__lbl_1_bss_6F23C__fzgx_offset_5;
u8 fn_1_A0680__lbl_1_bss_6F23C__fzgx_offset_6;
u8 fn_1_A0680__fzgx_obj_lbl_1_bss_6F243;
u8 fn_1_A0680__fzgx_obj_lbl_1_bss_6F244;
u8 fn_1_A0680__lbl_1_bss_6F244__fzgx_offset_1;
u8 fn_1_A0680__fzgx_pool_gap_6F246;
u8 fn_1_A0680__fzgx_pool_gap_6F247;
u8 fn_1_A0680__lbl_1_bss_6F244__fzgx_offset_4[4];
#else
#define fn_1_A0680__lbl_1_bss_6EA9C__fzgx_offset_4 (*(volatile OSTick *)&SND_WAIT.wait_start) /* volatile as in the MWCC definition */
#define fn_1_A0680__fzgx_obj_lbl_1_bss_6EAA4 (*(volatile u8 *)&lbl_1_bss_6EAA4) /* volatile as in the MWCC definition */
#define fn_1_A0680__fzgx_obj_lbl_1_bss_6EAA5 (lbl_1_bss_6EAA5)
#define fn_1_A0680__fzgx_obj_lbl_1_bss_6EAA6 (*(u8 *)&lbl_1_bss_6EAA6)
#define fn_1_A0680__fzgx_obj_lbl_1_bss_6EAB4 (SND_CONTROL.flags)
#define fn_1_A0680__lbl_1_bss_6EAB4__fzgx_offset_10 (SND_CONTROL.track)
#define fn_1_A0680__fzgx_obj_lbl_1_bss_6EAC6 (SND_CONTROL.started)
#define fn_1_A0680__fzgx_obj_lbl_1_bss_6EAD0 (*(fn_1_A0680_Players * *)&SND_SYSTEM.unk_0)
#define fn_1_A0680__lbl_1_bss_6EAD0__fzgx_offset_8 (*(u8 (*)[0x700])&SND_SYSTEM.profile)
#define fn_1_A0680__fzgx_obj_lbl_1_bss_6F1E4 (*(fn_1_A0680_Voice (*)[4])&SND_SLOTS.slot)
#define fn_1_A0680__lbl_1_bss_6F1E4__fzgx_offset_50 (SND_SLOTS.active)
#define fn_1_A0680__lbl_1_bss_6F1E4__fzgx_offset_54 (SND_SLOTS.unk_54)
#define fn_1_A0680__fzgx_obj_lbl_1_bss_6F239 (lbl_1_bss_6F239)
#define fn_1_A0680__fzgx_obj_lbl_1_bss_6F23C (lbl_1_bss_6F23C.flags)
#define fn_1_A0680__lbl_1_bss_6F23C__fzgx_offset_4 (*(u8 *)&lbl_1_bss_6F23C.unk_4)
#define fn_1_A0680__lbl_1_bss_6F23C__fzgx_offset_5 (*(u8 *)&lbl_1_bss_6F23C.unk_5)
#define fn_1_A0680__lbl_1_bss_6F23C__fzgx_offset_6 (lbl_1_bss_6F23C.unk_6)
#define fn_1_A0680__fzgx_obj_lbl_1_bss_6F243 (lbl_1_bss_6F243)
#define fn_1_A0680__fzgx_obj_lbl_1_bss_6F244 (lbl_1_bss_6F244.unk_0)
#define fn_1_A0680__lbl_1_bss_6F244__fzgx_offset_1 (lbl_1_bss_6F244.unk_1)
#define fn_1_A0680__lbl_1_bss_6F244__fzgx_offset_4 (lbl_1_bss_6F244.fade)
#endif
#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
void fn_1_A0680_fzgx_bss_layout(void);
#pragma section code_type ".text"
#endif
inline void fn_1_A0680_wait(void);
void fn_1_A0680(void);
typedef struct fn_1_A0978_SoundEntry {
    u32 unk_0;
    u8 pad_4[0x2C];
    u32 unk_30;
    u32 unk_34;
} fn_1_A0978_SoundEntry;
typedef struct fn_1_A0978_SoundSlot {
    u8 unk_0;
    u8 unk_1;
    u8 unk_2;
    u8 pad_3[0x11];
} fn_1_A0978_SoundSlot; /* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
#ifdef __MWERKS__
u32 fn_1_A0978__fzgx_obj_lbl_1_bss_6EA98;
u32 fn_1_A0978__fzgx_obj_lbl_1_bss_6EA9C;
u32 fn_1_A0978__lbl_1_bss_6EA9C__fzgx_offset_4;
u8 fn_1_A0978__fzgx_obj_lbl_1_bss_6EAA4;
u8 fn_1_A0978__lbl_1_bss_6EAA5__fzgx_offset_0;
u8 fn_1_A0978__fzgx_obj_lbl_1_bss_6EAA6;
u32 fn_1_A0978__fzgx_obj_lbl_1_bss_6EAA8[2];
u8 fn_1_A0978__fzgx_obj_lbl_1_bss_6EAB0;
u32 fn_1_A0978__fzgx_obj_lbl_1_bss_6EAB4[4];
u8 fn_1_A0978__lbl_1_bss_6EAB4__fzgx_offset_10;
u8 fn_1_A0978__lbl_1_bss_6EAB4__fzgx_offset_11;
u8 fn_1_A0978__fzgx_obj_lbl_1_bss_6EAC6;
u8 fn_1_A0978__lbl_1_bss_6EAC6__fzgx_offset_1;
u8 fn_1_A0978__lbl_1_bss_6EAC6__fzgx_offset_2;
u8 fn_1_A0978__lbl_1_bss_6EAC6__fzgx_offset_3;
u8 fn_1_A0978__lbl_1_bss_6EAC6__fzgx_offset_4;
u8 fn_1_A0978__lbl_1_bss_6EAC6__fzgx_offset_5;
u8 fn_1_A0978__lbl_1_bss_6EAC6__fzgx_offset_6;
u8 fn_1_A0978__lbl_1_bss_6EAC6__fzgx_offset_7;
u8 fn_1_A0978__lbl_1_bss_6EAC6__fzgx_offset_8;
u8 fn_1_A0978__lbl_1_bss_6EAC6__fzgx_offset_9;
u32 fn_1_A0978__fzgx_obj_lbl_1_bss_6EAD0[2];
fn_1_A0978_SoundEntry fn_1_A0978__lbl_1_bss_6EAD0__fzgx_offset_8[32];
u8 fn_1_A0978__fzgx_obj_lbl_1_bss_6F1D8;
u32 fn_1_A0978__fzgx_obj_lbl_1_bss_6F1DC;
u8 fn_1_A0978__fzgx_obj_lbl_1_bss_6F1E0;
u8 fn_1_A0978__fzgx_obj_lbl_1_bss_6F1E1;
fn_1_A0978_SoundSlot fn_1_A0978__fzgx_obj_lbl_1_bss_6F1E4[4];
u8 fn_1_A0978__lbl_1_bss_6F1E4__fzgx_offset_50[4];
u8 fn_1_A0978__lbl_1_bss_6F1E4__fzgx_offset_54;
u8 fn_1_A0978__fzgx_obj_lbl_1_bss_6F239;
u32 fn_1_A0978__fzgx_obj_lbl_1_bss_6F23C;
u8 fn_1_A0978__lbl_1_bss_6F23C__fzgx_offset_4;
u8 fn_1_A0978__lbl_1_bss_6F23C__fzgx_offset_5;
u8 fn_1_A0978__lbl_1_bss_6F23C__fzgx_offset_6;
u8 fn_1_A0978__fzgx_obj_lbl_1_bss_6F243;
u8 fn_1_A0978__fzgx_obj_lbl_1_bss_6F244;
u8 fn_1_A0978__lbl_1_bss_6F244__fzgx_offset_1;
u8 fn_1_A0978__lbl_1_bss_6F244__fzgx_offset_2;
u8 fn_1_A0978__lbl_1_bss_6F244__fzgx_offset_3;
u8 fn_1_A0978__lbl_1_bss_6F244__fzgx_offset_4[4];
SoundPair fn_1_A0978__lbl_1_bss_6F244__fzgx_offset_8[30];
SoundPair fn_1_A0978__lbl_1_bss_6F244__fzgx_offset_44[30];
s8 fn_1_A0978__fzgx_obj_lbl_1_bss_6F2C4;
#else
#define fn_1_A0978__lbl_1_bss_6EAA5__fzgx_offset_0 (lbl_1_bss_6EAA5)
#define fn_1_A0978__fzgx_obj_lbl_1_bss_6F1E4 (*(fn_1_A0978_SoundSlot (*)[4])&SND_SLOTS.slot)
#define fn_1_A0978__lbl_1_bss_6F244__fzgx_offset_8 (*(SoundPair (*)[30])&lbl_1_bss_6F244.recent)
#define fn_1_A0978__lbl_1_bss_6F244__fzgx_offset_44 (*(SoundPair (*)[30])&lbl_1_bss_6F244.idle)
#define fn_1_A0978__fzgx_obj_lbl_1_bss_6F2C4 (lbl_1_bss_6F2C4)
#endif
#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") void fn_1_A0978_fzgx_bss_prime(void);
#pragma section code_type ".text"
#endif
inline void fn_1_A0AA4_send(s32 channel, u32 command, s32 value);
#ifdef __MWERKS__
u32 fn_1_A0AA4__fzgx_obj_lbl_1_bss_6EA98;
u32 fn_1_A0AA4__fzgx_obj_lbl_1_bss_6EA9C; /* volatile: the wait loop's start tick and flag; the flag is cleared by the fn_1_9FF58 callback (fn_1_A04C4 registers it) */
volatile OSTick fn_1_A0AA4__lbl_1_bss_6EA9C__fzgx_offset_4;
volatile u8 fn_1_A0AA4__fzgx_obj_lbl_1_bss_6EAA4; /* fzgx-allow: S2 cleared by the fn_1_9FF58 callback */
u8 fn_1_A0AA4__fzgx_obj_lbl_1_bss_6EAA5;
u8 fn_1_A0AA4__fzgx_pool_gap_6EAA6;
u8 fn_1_A0AA4__fzgx_pool_gap_6EAA7;
u8 fn_1_A0AA4__fzgx_pool_gap_6EAA8[0x1C];
u8 fn_1_A0AA4__fzgx_pool_gap_6EAC4;
u8 fn_1_A0AA4__fzgx_pool_gap_6EAC5;
u8 fn_1_A0AA4__fzgx_obj_lbl_1_bss_6EAC6;
u8 fn_1_A0AA4__fzgx_pool_gap_6EAC7;
u8 fn_1_A0AA4__fzgx_pool_gap_6EAC8[0x8];
void **fn_1_A0AA4__fzgx_obj_lbl_1_bss_6EAD0;
#else
#define fn_1_A0AA4__lbl_1_bss_6EA9C__fzgx_offset_4 (*(volatile OSTick *)&SND_WAIT.wait_start) /* volatile as in the MWCC definition */
#define fn_1_A0AA4__fzgx_obj_lbl_1_bss_6EAA4 (*(volatile u8 *)&lbl_1_bss_6EAA4) /* volatile as in the MWCC definition */
#define fn_1_A0AA4__fzgx_obj_lbl_1_bss_6EAA5 (lbl_1_bss_6EAA5)
#define fn_1_A0AA4__fzgx_obj_lbl_1_bss_6EAC6 (SND_CONTROL.started)
#define fn_1_A0AA4__fzgx_obj_lbl_1_bss_6EAD0 (*(void ** *)&SND_SYSTEM.unk_0)
#endif
#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
void fn_1_A0AA4_fzgx_bss_layout(void);
#pragma section code_type ".text"
#endif
inline void fn_1_A0AA4_wait(void);
void fn_1_A0AA4(void);
enum {
    ADDR_A6000000 = 0xA6000000,
    ADDR_A5100000 = 0xA5100000,
    ADDR_A0000300 = 0xA0000300,
    ADDR_A0000400 = 0xA0000400
};
typedef struct fn_1_A0C68_SoundState {
    u8 pad_2e[0x2e];
    u8 unk_2e;
    u8 pad_74c[0x74c - 0x2f];
    u8 unk_74c[0x50];
    u8 pad_7ac[0x7ac - 0x79c];
    u8 unk_7ac;
} fn_1_A0C68_SoundState;
#ifdef __MWERKS__
void fn_1_A0C68(void);
#else
void fn_1_A0C68(void);
#endif
typedef struct fn_1_A0D20_SoundEntry {
    u32 unk_0;
    u8 pad_4[0x2C];
    u32 unk_30;
    u32 unk_34;
} fn_1_A0D20_SoundEntry;
typedef struct fn_1_A0D20_SoundSlot {
    u8 unk_0;
    u8 unk_1;
    u8 unk_2;
    u8 pad_3[0x11];
} fn_1_A0D20_SoundSlot; /* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
#ifdef __MWERKS__
u32 fn_1_A0D20__fzgx_obj_lbl_1_bss_6EA98;
u32 fn_1_A0D20__fzgx_obj_lbl_1_bss_6EA9C;
u32 fn_1_A0D20__lbl_1_bss_6EA9C__fzgx_offset_4;
u8 fn_1_A0D20__fzgx_obj_lbl_1_bss_6EAA4;
u8 fn_1_A0D20__fzgx_pool_lbl_1_bss_6EAA4__fzgx_offset_1;
u8 fn_1_A0D20__fzgx_obj_lbl_1_bss_6EAA6;
u32 fn_1_A0D20__fzgx_obj_lbl_1_bss_6EAA8[2];
u8 fn_1_A0D20__fzgx_obj_lbl_1_bss_6EAB0;
u32 fn_1_A0D20__fzgx_obj_lbl_1_bss_6EAB4[4];
u8 fn_1_A0D20__lbl_1_bss_6EAB4__fzgx_offset_10;
u8 fn_1_A0D20__lbl_1_bss_6EAB4__fzgx_offset_11;
u8 fn_1_A0D20__fzgx_obj_lbl_1_bss_6EAC6;
u8 fn_1_A0D20__fzgx_pool_fzgx_obj_lbl_1_bss_6EAC6__b1;
u8 fn_1_A0D20__fzgx_pool_fzgx_obj_lbl_1_bss_6EAC6__b2;
u8 fn_1_A0D20__fzgx_pool_fzgx_obj_lbl_1_bss_6EAC6__b3;
u8 fn_1_A0D20__fzgx_pool_fzgx_obj_lbl_1_bss_6EAC6__b4;
u8 fn_1_A0D20__fzgx_pool_fzgx_obj_lbl_1_bss_6EAC6__b5;
u8 fn_1_A0D20__fzgx_pool_fzgx_obj_lbl_1_bss_6EAC6__b6;
u8 fn_1_A0D20__fzgx_pool_fzgx_obj_lbl_1_bss_6EAC6__b7;
u8 fn_1_A0D20__fzgx_pool_fzgx_obj_lbl_1_bss_6EAC6__b8;
u8 fn_1_A0D20__fzgx_pool_fzgx_obj_lbl_1_bss_6EAC6__b9;
u32 fn_1_A0D20__fzgx_obj_lbl_1_bss_6EAD0[2];
fn_1_A0D20_SoundEntry fn_1_A0D20__lbl_1_bss_6EAD0__fzgx_offset_8[32];
u8 fn_1_A0D20__fzgx_obj_lbl_1_bss_6F1D8;
u32 fn_1_A0D20__fzgx_obj_lbl_1_bss_6F1DC;
u8 fn_1_A0D20__fzgx_obj_lbl_1_bss_6F1E0;
u8 fn_1_A0D20__fzgx_obj_lbl_1_bss_6F1E1;
fn_1_A0D20_SoundSlot fn_1_A0D20__fzgx_obj_lbl_1_bss_6F1E4[4];
u8 fn_1_A0D20__lbl_1_bss_6F1E4__fzgx_offset_50[4];
u8 fn_1_A0D20__lbl_1_bss_6F1E4__fzgx_offset_54;
u8 fn_1_A0D20__fzgx_obj_lbl_1_bss_6F239;
u32 fn_1_A0D20__fzgx_obj_lbl_1_bss_6F23C;
u8 fn_1_A0D20__lbl_1_bss_6F23C__fzgx_offset_4;
u8 fn_1_A0D20__lbl_1_bss_6F23C__fzgx_offset_5;
u8 fn_1_A0D20__lbl_1_bss_6F23C__fzgx_offset_6;
u8 fn_1_A0D20__fzgx_obj_lbl_1_bss_6F243;
u8 fn_1_A0D20__fzgx_obj_lbl_1_bss_6F244;
u8 fn_1_A0D20__lbl_1_bss_6F244__fzgx_offset_1;
u8 fn_1_A0D20__fzgx_pool_lbl_1_bss_6F244__fzgx_offset_1__b1;
u8 fn_1_A0D20__fzgx_pool_lbl_1_bss_6F244__fzgx_offset_1__b2;
u8 fn_1_A0D20__lbl_1_bss_6F244__fzgx_offset_4[4];
SoundPair fn_1_A0D20__lbl_1_bss_6F244__fzgx_offset_8[30];
SoundPair fn_1_A0D20__lbl_1_bss_6F244__fzgx_offset_44[30];
s8 fn_1_A0D20__fzgx_obj_lbl_1_bss_6F2C4;
u32 fn_1_A0D20__fzgx_obj_lbl_1_bss_6F2C8[4];
u32 fn_1_A0D20__fzgx_obj_lbl_1_bss_6F2D8[15];
u8 fn_1_A0D20__lbl_1_bss_6F2D8__fzgx_offset_3C;
u8 fn_1_A0D20__lbl_1_bss_6F2D8__fzgx_offset_3D;
u8 fn_1_A0D20__fzgx_obj_lbl_1_bss_6F316;
u8 fn_1_A0D20__fzgx_obj_lbl_1_bss_6F317;
s16 fn_1_A0D20__fzgx_pool_lbl_1_bss_6F316__fzgx_offset_2;
#else
#define fn_1_A0D20__fzgx_obj_lbl_1_bss_6EAC6 (SND_CONTROL.started)
#define fn_1_A0D20__lbl_1_bss_6F23C__fzgx_offset_4 (*(u8 *)&lbl_1_bss_6F23C.unk_4)
#define fn_1_A0D20__fzgx_obj_lbl_1_bss_6F244 (lbl_1_bss_6F244.unk_0)
#define fn_1_A0D20__fzgx_obj_lbl_1_bss_6F2C8 (lbl_1_bss_6F2C8)
#endif
#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") void fn_1_A0D20_fzgx_bss_prime(void);
#pragma section code_type ".text"
#endif
void fn_1_A0D20(void);
#include "types.h"
#include "version.h"
#include "dolphin/dvd.h"
#include "rel/main_rel/ptclput.h"
extern BOOL DVDOpen(const char *fileName, DVDFileInfo *fileInfo);
#ifdef __MWERKS__
extern s16 lbl_1_bss_962;
#endif
extern s32 DVDClose(DVDFileInfo *fileInfo);
extern s32 fn_800658B4(s32, u32);
extern u32 lbl_801A6410;
extern u32 fn_80006354(DVDFileInfo *fileInfo, void *addr, u32 length, u32 offset);
extern u32 fn_80066C14(void *, u32);
extern char lbl_1_data_33E9C[];
extern char lbl_1_data_33EB8[];
extern char lbl_1_data_33ED4[];
#if VERSION != VERSION_PAL
char lbl_1_data_33EF0[25] = "/snd/normal_se/PACK3.bin";
Obj_1_data_33F0C lbl_1_data_33F0C = {
    (uptr)lbl_1_data_33E9C,
    (uptr)lbl_1_data_33EB8,
    (uptr)lbl_1_data_33ED4,
    (uptr)lbl_1_data_33EF0
};
char lbl_1_data_33F1C[8] = "sound.c";
#endif
extern void *fn_1_45D0(int heap, s32 size, const char *file, int line);
extern void fn_1_46B4(int heap, void *ptr, const char *file, int line);
#if VERSION == VERSION_PAL
void fn_1_A0D7C(void);
#else
void fn_1_A0D7C(void);
#endif
#if VERSION == VERSION_PAL
#define SND_BANK_UNLOAD(n) fn_800677D8(1)
#else
#define SND_BANK_UNLOAD(n) fn_80065D70(n)
#endif
void fn_1_A116C(void);
typedef struct fn_1_A11EC_SoundEntry {
    u32 unk_0;
    u8 pad_4[0x2C];
    u32 unk_30;
    u32 unk_34;
} fn_1_A11EC_SoundEntry;
typedef struct fn_1_A11EC_SoundSlot {
    u8 unk_0;
    u8 unk_1;
    u8 unk_2;
    u8 pad_3[0x11];
} fn_1_A11EC_SoundSlot; /* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
#ifdef __MWERKS__
u32 fn_1_A116C__fzgx_obj_lbl_1_bss_6EA98;
u32 fn_1_A116C__fzgx_obj_lbl_1_bss_6EA9C; /* volatile: the wait loop of fn_1_A1364 polls these; the fn_1_9FF58 callback clears the flag */
volatile u32 fn_1_A116C__lbl_1_bss_6EA9C__fzgx_offset_4;
volatile u8 fn_1_A116C__fzgx_obj_lbl_1_bss_6EAA4; /* fzgx-allow: S2 cleared by the fn_1_9FF58 callback */
u8 fn_1_A116C__lbl_1_bss_6EAA5__fzgx_offset_0;
u8 fn_1_A116C__fzgx_obj_lbl_1_bss_6EAA6;
u32 fn_1_A116C__fzgx_obj_lbl_1_bss_6EAA8[2];
u8 fn_1_A116C__fzgx_obj_lbl_1_bss_6EAB0;
u32 fn_1_A116C__fzgx_obj_lbl_1_bss_6EAB4[4];
u8 fn_1_A116C__lbl_1_bss_6EAB4__fzgx_offset_10;
u8 fn_1_A116C__lbl_1_bss_6EAB4__fzgx_offset_11;
u8 fn_1_A116C__fzgx_obj_lbl_1_bss_6EAC6;
u8 fn_1_A116C__lbl_1_bss_6EAC6__fzgx_offset_1;
u8 fn_1_A116C__lbl_1_bss_6EAC6__fzgx_offset_2;
u8 fn_1_A116C__lbl_1_bss_6EAC6__fzgx_offset_3;
u8 fn_1_A116C__lbl_1_bss_6EAC6__fzgx_offset_4;
u8 fn_1_A116C__lbl_1_bss_6EAC6__fzgx_offset_5;
u8 fn_1_A116C__lbl_1_bss_6EAC6__fzgx_offset_6;
u8 fn_1_A116C__lbl_1_bss_6EAC6__fzgx_offset_7;
u8 fn_1_A116C__lbl_1_bss_6EAC6__fzgx_offset_8;
u8 fn_1_A116C__lbl_1_bss_6EAC6__fzgx_offset_9;
void **fn_1_A116C__fzgx_obj_lbl_1_bss_6EAD0;
u32 fn_1_A116C__fzgx_obj_lbl_1_bss_6EAD4;
fn_1_A11EC_SoundEntry fn_1_A116C__lbl_1_bss_6EAD0__fzgx_offset_8[32];
u8 fn_1_A116C__fzgx_obj_lbl_1_bss_6F1D8;
u32 fn_1_A116C__fzgx_obj_lbl_1_bss_6F1DC;
u8 fn_1_A116C__fzgx_obj_lbl_1_bss_6F1E0;
u8 fn_1_A116C__fzgx_obj_lbl_1_bss_6F1E1;
fn_1_A11EC_SoundSlot fn_1_A116C__fzgx_obj_lbl_1_bss_6F1E4[4];
u8 fn_1_A116C__lbl_1_bss_6F1E4__fzgx_offset_50[4];
u8 fn_1_A116C__lbl_1_bss_6F1E4__fzgx_offset_54;
u8 fn_1_A116C__fzgx_obj_lbl_1_bss_6F239;
u32 fn_1_A116C__fzgx_obj_lbl_1_bss_6F23C;
u8 fn_1_A116C__lbl_1_bss_6F23C__fzgx_offset_4;
u8 fn_1_A116C__lbl_1_bss_6F23C__fzgx_offset_5;
u8 fn_1_A116C__lbl_1_bss_6F23C__fzgx_offset_6;
u8 fn_1_A116C__fzgx_obj_lbl_1_bss_6F243;
u8 fn_1_A116C__fzgx_obj_lbl_1_bss_6F244;
u8 fn_1_A116C__lbl_1_bss_6F244__fzgx_offset_1;
u8 fn_1_A116C__lbl_1_bss_6F244__fzgx_offset_2;
u8 fn_1_A116C__lbl_1_bss_6F244__fzgx_offset_3;
u8 fn_1_A116C__lbl_1_bss_6F244__fzgx_offset_4[4];
SoundPair fn_1_A116C__lbl_1_bss_6F244__fzgx_offset_8[30];
SoundPair fn_1_A116C__lbl_1_bss_6F244__fzgx_offset_44[30];
s8 fn_1_A116C__fzgx_obj_lbl_1_bss_6F2C4;
u32 fn_1_A116C__fzgx_obj_lbl_1_bss_6F2C8[4];
u32 fn_1_A116C__fzgx_obj_lbl_1_bss_6F2D8[15];
u8 fn_1_A116C__lbl_1_bss_6F2D8__fzgx_offset_3C;
u8 fn_1_A116C__lbl_1_bss_6F2D8__fzgx_offset_3D;
u8 fn_1_A116C__fzgx_obj_lbl_1_bss_6F316;
u8 fn_1_A116C__fzgx_obj_lbl_1_bss_6F317;
s16 fn_1_A116C__lbl_1_bss_6F318__fzgx_offset_0;
#else
#define fn_1_A116C__lbl_1_bss_6EA9C__fzgx_offset_4 (*(volatile u32 *)&SND_WAIT.wait_start) /* volatile as in the MWCC definition */
#define fn_1_A116C__fzgx_obj_lbl_1_bss_6EAA4 (*(volatile u8 *)&lbl_1_bss_6EAA4) /* volatile as in the MWCC definition */
#define fn_1_A116C__lbl_1_bss_6EAA5__fzgx_offset_0 (lbl_1_bss_6EAA5)
#define fn_1_A116C__fzgx_obj_lbl_1_bss_6EAB4 (*(u32 (*)[4])&SND_CONTROL.flags)
#define fn_1_A116C__fzgx_obj_lbl_1_bss_6EAC6 (SND_CONTROL.started)
#define fn_1_A116C__fzgx_obj_lbl_1_bss_6EAD0 (*(void ** *)&SND_SYSTEM.unk_0)
#define fn_1_A116C__fzgx_obj_lbl_1_bss_6F1E4 (*(fn_1_A11EC_SoundSlot (*)[4])&SND_SLOTS.slot)
#define fn_1_A116C__fzgx_obj_lbl_1_bss_6F239 (lbl_1_bss_6F239)
#define fn_1_A116C__fzgx_obj_lbl_1_bss_6F23C (lbl_1_bss_6F23C.flags)
#define fn_1_A116C__lbl_1_bss_6F23C__fzgx_offset_4 (*(u8 *)&lbl_1_bss_6F23C.unk_4)
#define fn_1_A116C__lbl_1_bss_6F23C__fzgx_offset_5 (*(u8 *)&lbl_1_bss_6F23C.unk_5)
#define fn_1_A116C__lbl_1_bss_6F23C__fzgx_offset_6 (lbl_1_bss_6F23C.unk_6)
#define fn_1_A116C__fzgx_obj_lbl_1_bss_6F243 (lbl_1_bss_6F243)
#define fn_1_A116C__fzgx_obj_lbl_1_bss_6F244 (lbl_1_bss_6F244.unk_0)
#define fn_1_A116C__lbl_1_bss_6F244__fzgx_offset_4 (lbl_1_bss_6F244.fade)
#define fn_1_A116C__fzgx_obj_lbl_1_bss_6F2D8 (*(u32 (*)[15])&lbl_1_bss_6F2D8)
#define fn_1_A116C__lbl_1_bss_6F2D8__fzgx_offset_3C (lbl_1_bss_6F2D8[0x3C])
#define fn_1_A116C__lbl_1_bss_6F2D8__fzgx_offset_3D (lbl_1_bss_6F2D8[0x3D])
#define fn_1_A116C__fzgx_obj_lbl_1_bss_6F316 (lbl_1_bss_6F316)
#define fn_1_A116C__fzgx_obj_lbl_1_bss_6F317 (lbl_1_bss_6F317)
#define fn_1_A116C__lbl_1_bss_6F318__fzgx_offset_0 (*(s16 *)&lbl_1_bss_6F318)
#endif
#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") void fn_1_A11EC_fzgx_bss_prime(void);
#pragma section code_type ".text"
#endif
inline void sound_send_command(s32 channel, u32 command, s32 value);
void fn_1_A11EC(void);
void fn_1_A1340(void);
void fn_1_A1360(void);
inline void fn_1_A1364_wait(void);
void fn_1_A1364(void);
#ifdef __MWERKS__
u32 fn_1_A1588__fzgx_obj_lbl_1_bss_6EA98;
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6EA9C[0x8];
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6EAA4;
u8 fn_1_A1588__fzgx_pool_fzgx_pad_6EAA5;
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6EAA6;
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6EAA8[0x8];
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6EAB0;
u32 fn_1_A1588__fzgx_obj_lbl_1_bss_6EAB4;
u32 fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_4;
f32 fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_8;
f32 fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_C;
u8 fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_10;
u8 fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_11;
s16 fn_1_A1588__fzgx_obj_lbl_1_bss_6EAC6;
uptr fn_1_A1588__lbl_1_bss_6EAC6__fzgx_offset_2;
u32 fn_1_A1588__lbl_1_bss_6EAC6__fzgx_offset_6;
void **fn_1_A1588__fzgx_obj_lbl_1_bss_6EAD0;
u8 fn_1_A1588__lbl_1_bss_6EAD0__fzgx_offset_4[0x704];
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6F1D8;
u32 fn_1_A1588__fzgx_obj_lbl_1_bss_6F1DC;
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6F1E0;
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6F1E1;
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6F1E4[0x55];
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6F239;
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6F23C[0x7];
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6F243;
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6F244[0x80];
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6F2C4;
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6F2C8[0x10];
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6F2D8[0x3E];
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6F316;
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6F317;
u8 fn_1_A1588__fzgx_pool_fzgx_pad_6F318;
u8 fn_1_A1588__fzgx_pool_fzgx_pad_6F319;
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6F31A;
u8 fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_1;
s16 fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_2[2];
f32 fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_6;
f32 fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_A;
u8 fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_E;
#else
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6EAB4 (SND_CONTROL.flags)
#define fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_8 (SND_CONTROL.fade_step[0])
#define fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_C (SND_CONTROL.fade_step[1])
#define fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_10 (SND_CONTROL.track)
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6EAD0 (*(void ** *)&SND_SYSTEM.unk_0)
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6F31A (lbl_1_bss_6F31A)
#define fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_2 (lbl_1_bss_6F31C.volume)
#define fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_6 (lbl_1_bss_6F31C.target[0])
#define fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_A (lbl_1_bss_6F31C.target[1])
#define fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_E (lbl_1_bss_6F31C.cycle)
#endif
#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
void fn_1_A1588_fzgx_bss_layout(void);
#pragma section code_type ".text"
#endif
#define S_FLAGS fn_1_A1588__fzgx_obj_lbl_1_bss_6EAB4
#define S_FADE0 fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_8
#define S_FADE1 fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_C
#define S_TRACK fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_10
#define S_HANDLES fn_1_A1588__fzgx_obj_lbl_1_bss_6EAD0
#define S_DISABLED fn_1_A1588__fzgx_obj_lbl_1_bss_6F31A
#define S_VOLUME fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_2
#define S_TARGET0 fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_6
#define S_TARGET1 fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_A
#define S_CYCLE fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_E
void fn_1_A1588(void *h, u8 track);
#ifdef __MWERKS__
u32 fn_1_A1588__fzgx_obj_lbl_1_bss_6EA98;
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6EA9C[0x8];
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6EAA4;
u8 fn_1_A1588__fzgx_pool_fzgx_pad_6EAA5;
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6EAA6;
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6EAA8[0x8];
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6EAB0;
u32 fn_1_A1588__fzgx_obj_lbl_1_bss_6EAB4;
u32 fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_4;
f32 fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_8;
f32 fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_C;
u8 fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_10;
u8 fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_11;
s16 fn_1_A1588__fzgx_obj_lbl_1_bss_6EAC6;
uptr fn_1_A1588__lbl_1_bss_6EAC6__fzgx_offset_2;
u32 fn_1_A1588__lbl_1_bss_6EAC6__fzgx_offset_6;
void **fn_1_A1588__fzgx_obj_lbl_1_bss_6EAD0;
u8 fn_1_A1588__lbl_1_bss_6EAD0__fzgx_offset_4[0x704];
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6F1D8;
u32 fn_1_A1588__fzgx_obj_lbl_1_bss_6F1DC;
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6F1E0;
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6F1E1;
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6F1E4[0x55];
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6F239;
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6F23C[0x7];
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6F243;
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6F244[0x80];
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6F2C4;
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6F2C8[0x10];
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6F2D8[0x3E];
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6F316;
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6F317;
u8 fn_1_A1588__fzgx_pool_fzgx_pad_6F318;
u8 fn_1_A1588__fzgx_pool_fzgx_pad_6F319;
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6F31A;
u8 fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_1;
s16 fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_2[2];
f32 fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_6;
f32 fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_A;
u8 fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_E;
#else
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6EAB4 (SND_CONTROL.flags)
#define fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_8 (SND_CONTROL.fade_step[0])
#define fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_C (SND_CONTROL.fade_step[1])
#define fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_10 (SND_CONTROL.track)
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6EAD0 (*(void ** *)&SND_SYSTEM.unk_0)
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6F31A (lbl_1_bss_6F31A)
#define fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_2 (lbl_1_bss_6F31C.volume)
#define fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_6 (lbl_1_bss_6F31C.target[0])
#define fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_A (lbl_1_bss_6F31C.target[1])
#define fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_E (lbl_1_bss_6F31C.cycle)
#endif
#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
void fn_1_A176C_fzgx_bss_layout(void);
#pragma section code_type ".text"
#endif
#define S_FLAGS fn_1_A1588__fzgx_obj_lbl_1_bss_6EAB4
#define S_FADE0 fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_8
#define S_FADE1 fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_C
#define S_TRACK fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_10
#define S_HANDLES fn_1_A1588__fzgx_obj_lbl_1_bss_6EAD0
#define S_DISABLED fn_1_A1588__fzgx_obj_lbl_1_bss_6F31A
#define S_VOLUME fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_2
#define S_TARGET0 fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_6
#define S_TARGET1 fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_A
#define S_CYCLE fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_E
void fn_1_A176C(void *h, s32 track);
#ifdef __MWERKS__
u32 fn_1_A1588__fzgx_obj_lbl_1_bss_6EA98;
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6EA9C[0x8];
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6EAA4;
u8 fn_1_A1588__fzgx_pool_fzgx_pad_6EAA5;
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6EAA6;
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6EAA8[0x8];
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6EAB0;
u32 fn_1_A1588__fzgx_obj_lbl_1_bss_6EAB4;
u32 fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_4;
f32 fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_8;
f32 fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_C;
u8 fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_10;
u8 fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_11;
s16 fn_1_A1588__fzgx_obj_lbl_1_bss_6EAC6;
uptr fn_1_A1588__lbl_1_bss_6EAC6__fzgx_offset_2;
u32 fn_1_A1588__lbl_1_bss_6EAC6__fzgx_offset_6;
void **fn_1_A1588__fzgx_obj_lbl_1_bss_6EAD0;
u8 fn_1_A1588__lbl_1_bss_6EAD0__fzgx_offset_4[0x704];
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6F1D8;
u32 fn_1_A1588__fzgx_obj_lbl_1_bss_6F1DC;
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6F1E0;
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6F1E1;
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6F1E4[0x55];
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6F239;
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6F23C[0x7];
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6F243;
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6F244[0x80];
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6F2C4;
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6F2C8[0x10];
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6F2D8[0x3E];
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6F316;
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6F317;
u8 fn_1_A1588__fzgx_pool_fzgx_pad_6F318;
u8 fn_1_A1588__fzgx_pool_fzgx_pad_6F319;
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6F31A;
u8 fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_1;
s16 fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_2[2];
f32 fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_6;
f32 fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_A;
u8 fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_E;
#else
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6EAB4 (SND_CONTROL.flags)
#define fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_8 (SND_CONTROL.fade_step[0])
#define fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_C (SND_CONTROL.fade_step[1])
#define fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_10 (SND_CONTROL.track)
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6EAD0 (*(void ** *)&SND_SYSTEM.unk_0)
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6F31A (lbl_1_bss_6F31A)
#define fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_2 (lbl_1_bss_6F31C.volume)
#define fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_6 (lbl_1_bss_6F31C.target[0])
#define fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_A (lbl_1_bss_6F31C.target[1])
#define fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_E (lbl_1_bss_6F31C.cycle)
#endif
#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
void fn_1_A1964_fzgx_bss_layout(void);
#pragma section code_type ".text"
#endif
#define S_FLAGS fn_1_A1588__fzgx_obj_lbl_1_bss_6EAB4
#define S_FADE0 fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_8
#define S_FADE1 fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_C
#define S_TRACK fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_10
#define S_HANDLES fn_1_A1588__fzgx_obj_lbl_1_bss_6EAD0
#define S_DISABLED fn_1_A1588__fzgx_obj_lbl_1_bss_6F31A
#define S_VOLUME fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_2
#define S_TARGET0 fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_6
#define S_TARGET1 fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_A
inline void setup(sptr h, uptr *handles, u8 id);
void fn_1_A1964(u8 arg);
void fn_1_A1CE8(u32 arg0);
#ifdef __MWERKS__
u32 fn_1_A1588__fzgx_obj_lbl_1_bss_6EA98;
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6EA9C[0x8];
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6EAA4;
u8 fn_1_A1588__fzgx_pool_fzgx_pad_6EAA5;
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6EAA6;
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6EAA8[0x8];
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6EAB0;
u32 fn_1_A1588__fzgx_obj_lbl_1_bss_6EAB4;
u32 fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_4;
f32 fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_8;
f32 fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_C;
u8 fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_10;
u8 fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_11;
s16 fn_1_A1588__fzgx_obj_lbl_1_bss_6EAC6;
uptr fn_1_A1588__lbl_1_bss_6EAC6__fzgx_offset_2;
u32 fn_1_A1588__lbl_1_bss_6EAC6__fzgx_offset_6;
void **fn_1_A1588__fzgx_obj_lbl_1_bss_6EAD0;
u8 fn_1_A1588__lbl_1_bss_6EAD0__fzgx_offset_4[0x704];
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6F1D8;
u32 fn_1_A1588__fzgx_obj_lbl_1_bss_6F1DC;
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6F1E0;
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6F1E1;
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6F1E4[0x55];
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6F239;
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6F23C[0x7];
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6F243;
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6F244[0x80];
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6F2C4;
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6F2C8[0x10];
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6F2D8[0x3E];
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6F316;
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6F317;
u8 fn_1_A1588__fzgx_pool_fzgx_pad_6F318;
u8 fn_1_A1588__fzgx_pool_fzgx_pad_6F319;
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6F31A;
u8 fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_1;
s16 fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_2[2];
f32 fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_6;
f32 fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_A;
u8 fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_E;
#else
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6EAB4 (SND_CONTROL.flags)
#define fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_8 (SND_CONTROL.fade_step[0])
#define fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_C (SND_CONTROL.fade_step[1])
#define fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_10 (SND_CONTROL.track)
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6EAD0 (*(void ** *)&SND_SYSTEM.unk_0)
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6F31A (lbl_1_bss_6F31A)
#define fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_2 (lbl_1_bss_6F31C.volume)
#define fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_6 (lbl_1_bss_6F31C.target[0])
#define fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_A (lbl_1_bss_6F31C.target[1])
#define fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_E (lbl_1_bss_6F31C.cycle)
#endif
#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
void fn_1_A1DCC_fzgx_bss_layout(void);
#pragma section code_type ".text"
#endif
#define S_FLAGS fn_1_A1588__fzgx_obj_lbl_1_bss_6EAB4
#define S_FADE0 fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_8
#define S_FADE1 fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_C
#define S_TRACK fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_10
#define S_HANDLES fn_1_A1588__fzgx_obj_lbl_1_bss_6EAD0
#define S_DISABLED fn_1_A1588__fzgx_obj_lbl_1_bss_6F31A
#define S_VOLUME fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_2
#define S_TARGET0 fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_6
#define S_TARGET1 fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_A
#define S_CYCLE fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_E
inline void play(u8 track);
void fn_1_A1DCC(u8 arg0);
#undef S_FLAGS
#undef S_FADE0
#undef S_FADE1
#undef S_TRACK
#undef S_HANDLES
#undef S_DISABLED
#undef S_VOLUME
#undef S_TARGET0
#undef S_TARGET1
#undef S_CYCLE
typedef struct {
    s8 id;      /* voice line index, -1 = none */
    u8 pad;
    s16 se;     /* sound effect id */
} fn_1_A2210_CueEntry; /* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
#ifdef __MWERKS__
u32 fn_1_A2210__fzgx_obj_lbl_1_bss_6EA98;
u32 fn_1_A2210__fzgx_obj_lbl_1_bss_6EA9C[2];
u8 fn_1_A2210__lbl_1_bss_6EAA4;
u8 fn_1_A2210__fzgx_pool_lbl_1_bss_6EA98_gap_6EAA5;
s8 fn_1_A2210__lbl_1_bss_6EAA6;
u8 fn_1_A2210__fzgx_pool_lbl_1_bss_6EA98_gap_6EAA7;
u8 fn_1_A2210__lbl_1_bss_6EAA8[8];
u8 fn_1_A2210__lbl_1_bss_6EAB0;
u8 fn_1_A2210__fzgx_pool_lbl_1_bss_6EA98_gap_6EAB1;
u16 fn_1_A2210__fzgx_pool_lbl_1_bss_6EA98_gap_6EAB1_fill_6EAB2;
u32 fn_1_A2210__fzgx_obj_lbl_1_bss_6EAB4;
u32 fn_1_A2210__lbl_1_bss_6EAB4__fzgx_offset_4;
f32 fn_1_A2210__lbl_1_bss_6EAB4__fzgx_offset_8;
f32 fn_1_A2210__lbl_1_bss_6EAB4__fzgx_offset_C;
u8 fn_1_A2210__lbl_1_bss_6EAB4__fzgx_offset_10;
u8 fn_1_A2210__lbl_1_bss_6EAB4__fzgx_offset_11;
u16 fn_1_A2210__fzgx_obj_lbl_1_bss_6EAC6;
u32 fn_1_A2210__lbl_1_bss_6EAC6__fzgx_offset_2[2];
uptr *fn_1_A2210__fzgx_obj_lbl_1_bss_6EAD0;
u32 fn_1_A2210__lbl_1_bss_6EAD0__fzgx_offset_4[449];
u8 fn_1_A2210__fzgx_obj_lbl_1_bss_6F1D8;
u8 fn_1_A2210__fzgx_pool_lbl_1_bss_6EA98_gap_6F1D9;
u16 fn_1_A2210__fzgx_pool_lbl_1_bss_6EA98_gap_6F1D9_fill_6F1DA;
u32 fn_1_A2210__fzgx_obj_lbl_1_bss_6F1DC;
u8 fn_1_A2210__fzgx_obj_lbl_1_bss_6F1E0;
u8 fn_1_A2210__lbl_1_bss_6F1E1;
u16 fn_1_A2210__fzgx_pool_lbl_1_bss_6EA98_gap_6F1E2;
u32 fn_1_A2210__fzgx_obj_lbl_1_bss_6F1E4[21];
u8 fn_1_A2210__lbl_1_bss_6F1E4__fzgx_offset_54;
u8 fn_1_A2210__lbl_1_bss_6F239;
u16 fn_1_A2210__fzgx_pool_lbl_1_bss_6EA98_gap_6F23A;
u32 fn_1_A2210__lbl_1_bss_6F23C;
u16 fn_1_A2210__lbl_1_bss_6F23C__fzgx_offset_4;
u8 fn_1_A2210__lbl_1_bss_6F23C__fzgx_offset_6;
u8 fn_1_A2210__fzgx_obj_lbl_1_bss_6F243;
u32 fn_1_A2210__lbl_1_bss_6F244[32];
u8 fn_1_A2210__lbl_1_bss_6F2C4;
u8 fn_1_A2210__fzgx_pool_lbl_1_bss_6EA98_gap_6F2C5;
u16 fn_1_A2210__fzgx_pool_lbl_1_bss_6EA98_gap_6F2C5_fill_6F2C6;
u32 fn_1_A2210__lbl_1_bss_6F2C8[4];
u8 fn_1_A2210__lbl_1_bss_6F2D8[0x3C];
u16 fn_1_A2210__lbl_1_bss_6F2D8__fzgx_offset_3C;
u8 fn_1_A2210__lbl_1_bss_6F316;
u8 fn_1_A2210__lbl_1_bss_6F317;
u16 fn_1_A2210__fzgx_pool_lbl_1_bss_6EA98_gap_6F318;
u8 fn_1_A2210__lbl_1_bss_6F318__fzgx_offset_2;
u8 fn_1_A2210__lbl_1_bss_6F31A__fzgx_offset_1;
s16 fn_1_A2210__lbl_1_bss_6F31A__fzgx_offset_2[2];
f32 fn_1_A2210__lbl_1_bss_6F31A__fzgx_offset_6; /* retail addresses both floats base-relative: two scalars, not an array */
f32 fn_1_A2210__lbl_1_bss_6F31A__fzgx_offset_A;
u32 fn_1_A2210__lbl_1_bss_6F31A__fzgx_offset_E[31];
#else
#define fn_1_A2210__fzgx_obj_lbl_1_bss_6EAB4 (SND_CONTROL.flags)
#define fn_1_A2210__lbl_1_bss_6EAB4__fzgx_offset_8 (SND_CONTROL.fade_step[0])
#define fn_1_A2210__lbl_1_bss_6EAB4__fzgx_offset_C (SND_CONTROL.fade_step[1])
#define fn_1_A2210__lbl_1_bss_6EAB4__fzgx_offset_10 (SND_CONTROL.track)
#define fn_1_A2210__fzgx_obj_lbl_1_bss_6EAD0 (*(uptr * *)&SND_SYSTEM.unk_0)
#define fn_1_A2210__lbl_1_bss_6F23C (lbl_1_bss_6F23C.flags)
#define fn_1_A2210__lbl_1_bss_6F23C__fzgx_offset_6 (lbl_1_bss_6F23C.unk_6)
#define fn_1_A2210__lbl_1_bss_6F318__fzgx_offset_2 (lbl_1_bss_6F31A)
#define fn_1_A2210__lbl_1_bss_6F31A__fzgx_offset_2 (lbl_1_bss_6F31C.volume)
#define fn_1_A2210__lbl_1_bss_6F31A__fzgx_offset_6 (lbl_1_bss_6F31C.target[0])
#define fn_1_A2210__lbl_1_bss_6F31A__fzgx_offset_A (lbl_1_bss_6F31C.target[1])
#endif
#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
void fn_1_A2210_fzgx_bss_layout(void);
#pragma section code_type ".text"
#endif
void fn_1_A2210(u8 cue);
typedef struct {
    ADXTHandle *unk_0;
    ADXTHandle *unk_4;
} fn_1_A24CC_AdxPair;
typedef struct {
    u8 pad_0[0x118];
    s32 unk_118;
} fn_1_A24CC_Entry;
typedef Obj3C30 fn_1_A24CC_RaceInfo; /* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
#ifdef __MWERKS__
u32 fn_1_A24CC__fzgx_obj_lbl_1_bss_6EA98;
u32 fn_1_A24CC__fzgx_obj_lbl_1_bss_6EA9C[2];
u8 fn_1_A24CC__lbl_1_bss_6EAA4;
u8 fn_1_A24CC__fzgx_pool_lbl_1_bss_6EA98_gap_6EAA5;
s8 fn_1_A24CC__lbl_1_bss_6EAA6;
u8 fn_1_A24CC__fzgx_pool_lbl_1_bss_6EA98_gap_6EAA7;
u8 fn_1_A24CC__lbl_1_bss_6EAA8[8];
u8 fn_1_A24CC__lbl_1_bss_6EAB0;
u8 fn_1_A24CC__fzgx_pool_lbl_1_bss_6EA98_gap_6EAB1;
u16 fn_1_A24CC__fzgx_pool_lbl_1_bss_6EA98_gap_6EAB1_fill_6EAB2;
u32 fn_1_A24CC__fzgx_obj_lbl_1_bss_6EAB4[4];
u16 fn_1_A24CC__fzgx_pool_lbl_1_bss_6EAB4_fill_6EAC4;
u16 fn_1_A24CC__fzgx_obj_lbl_1_bss_6EAC6;
u32 fn_1_A24CC__fzgx_pool_lbl_1_bss_6EAC6_fill_6EAC8[2];
fn_1_A24CC_AdxPair *fn_1_A24CC__fzgx_obj_lbl_1_bss_6EAD0;
u32 fn_1_A24CC__fzgx_pool_lbl_1_bss_6EAD0_fill_6EAD4[449];
u8 fn_1_A24CC__fzgx_obj_lbl_1_bss_6F1D8;
u8 fn_1_A24CC__fzgx_pool_lbl_1_bss_6EA98_gap_6F1D9;
u16 fn_1_A24CC__fzgx_pool_lbl_1_bss_6EA98_gap_6F1D9_fill_6F1DA;
u32 fn_1_A24CC__fzgx_obj_lbl_1_bss_6F1DC;
u8 fn_1_A24CC__fzgx_obj_lbl_1_bss_6F1E0;
u8 fn_1_A24CC__lbl_1_bss_6F1E1;
u16 fn_1_A24CC__fzgx_pool_lbl_1_bss_6EA98_gap_6F1E2;
u32 fn_1_A24CC__fzgx_obj_lbl_1_bss_6F1E4[21];
u8 fn_1_A24CC__fzgx_pool_lbl_1_bss_6F1E4_fill_6F238;
u8 fn_1_A24CC__lbl_1_bss_6F239;
u16 fn_1_A24CC__fzgx_pool_lbl_1_bss_6EA98_gap_6F23A;
u32 fn_1_A24CC__lbl_1_bss_6F23C;
u16 fn_1_A24CC__fzgx_pool_lbl_1_bss_6F23C_fill_6F240;
u8 fn_1_A24CC__fzgx_pool_lbl_1_bss_6F23C_fill_6F242;
#else
#define fn_1_A24CC__fzgx_obj_lbl_1_bss_6EAD0 (*(fn_1_A24CC_AdxPair * *)&SND_SYSTEM.unk_0)
#define fn_1_A24CC__fzgx_obj_lbl_1_bss_6F1E0 (lbl_1_bss_6F1E0)
#define fn_1_A24CC__lbl_1_bss_6F1E1 (lbl_1_bss_6F1E1)
#define fn_1_A24CC__lbl_1_bss_6F23C (lbl_1_bss_6F23C.flags)
#endif
#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
void fn_1_A24CC_fzgx_bss_layout(void);
#pragma section code_type ".text"
#endif
void fn_1_A24CC(void);
typedef struct {
    ADXTHandle *unk_0;
    ADXTHandle *unk_4;
} fn_1_A266C_Streams;
typedef struct {
    u8 pad_0[0x2];
    s8 unk_2;
    u8 pad_3[0x11];
} fn_1_A266C_FadeEntry; /* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
#ifdef __MWERKS__
u32 fn_1_A266C__fzgx_obj_lbl_1_bss_6EA98;
u32 fn_1_A266C__fzgx_obj_lbl_1_bss_6EA9C[2];
u8 fn_1_A266C__lbl_1_bss_6EAA4;
u8 fn_1_A266C__fzgx_pool_lbl_1_bss_6EA98_gap_6EAA5;
s8 fn_1_A266C__lbl_1_bss_6EAA6;
u8 fn_1_A266C__fzgx_pool_lbl_1_bss_6EA98_gap_6EAA7;
u8 fn_1_A266C__lbl_1_bss_6EAA8[8];
u8 fn_1_A266C__lbl_1_bss_6EAB0;
u8 fn_1_A266C__fzgx_pool_lbl_1_bss_6EA98_gap_6EAB1;
u16 fn_1_A266C__fzgx_pool_lbl_1_bss_6EA98_gap_6EAB2;
u32 fn_1_A266C__fzgx_obj_lbl_1_bss_6EAB4; /* fade flags */
u16 fn_1_A266C__lbl_1_bss_6EAB4__fzgx_offset_4;
u16 fn_1_A266C__lbl_1_bss_6EAB4__fzgx_offset_6;
f32 fn_1_A266C__lbl_1_bss_6EAB4__fzgx_offset_8; /* stream 0 fade step */
f32 fn_1_A266C__lbl_1_bss_6EAB4__fzgx_offset_C; /* stream 1 fade step */
u8 fn_1_A266C__lbl_1_bss_6EAB4__fzgx_offset_10;
u8 fn_1_A266C__lbl_1_bss_6EAB4__fzgx_offset_11;
u8 fn_1_A266C__fzgx_obj_lbl_1_bss_6EAC6;
u8 fn_1_A266C__lbl_1_bss_6EAC6__fzgx_offset_1;
uptr fn_1_A266C__lbl_1_bss_6EAC6__fzgx_offset_2;
u32 fn_1_A266C__lbl_1_bss_6EAC6__fzgx_offset_6;
fn_1_A266C_Streams *fn_1_A266C__fzgx_obj_lbl_1_bss_6EAD0;
u32 fn_1_A266C__lbl_1_bss_6EAD0__fzgx_offset_4;
u8 fn_1_A266C__lbl_1_bss_6EAD0__fzgx_offset_8;
u8 fn_1_A266C__lbl_1_bss_6EAD0__fzgx_offset_9;
u16 fn_1_A266C__lbl_1_bss_6EAD0__fzgx_offset_A;
u32 fn_1_A266C__lbl_1_bss_6EAD0__fzgx_offset_C[447];
u8 fn_1_A266C__lbl_1_bss_6F1D8;
u8 fn_1_A266C__fzgx_pool_lbl_1_bss_6EA98_gap_6F1D9;
u16 fn_1_A266C__fzgx_pool_lbl_1_bss_6EA98_gap_6F1DA;
u32 fn_1_A266C__lbl_1_bss_6F1DC;
u8 fn_1_A266C__lbl_1_bss_6F1E0;
u8 fn_1_A266C__lbl_1_bss_6F1E1;
u16 fn_1_A266C__fzgx_pool_lbl_1_bss_6EA98_gap_6F1E2;
fn_1_A266C_FadeEntry fn_1_A266C__fzgx_obj_lbl_1_bss_6F1E4[4];
u8 fn_1_A266C__lbl_1_bss_6F1E4__fzgx_offset_50[5];
u8 fn_1_A266C__lbl_1_bss_6F239;
u16 fn_1_A266C__fzgx_pool_lbl_1_bss_6EA98_gap_6F23A;
u8 fn_1_A266C__lbl_1_bss_6F23C[7];
u8 fn_1_A266C__lbl_1_bss_6F243;
u8 fn_1_A266C__fzgx_obj_lbl_1_bss_6F244;
u8 fn_1_A266C__lbl_1_bss_6F244__fzgx_offset_1;
u8 fn_1_A266C__lbl_1_bss_6F244__fzgx_offset_2;
u8 fn_1_A266C__lbl_1_bss_6F244__fzgx_offset_3;
u8 fn_1_A266C__lbl_1_bss_6F244__fzgx_offset_4[4]; /* per-channel volume floor */
u32 fn_1_A266C__lbl_1_bss_6F244__fzgx_offset_8[30];
u8 fn_1_A266C__lbl_1_bss_6F2C4;
u8 fn_1_A266C__fzgx_pool_lbl_1_bss_6EA98_gap_6F2C5;
u16 fn_1_A266C__fzgx_pool_lbl_1_bss_6EA98_gap_6F2C6;
u32 fn_1_A266C__lbl_1_bss_6F2C8[4];
u8 fn_1_A266C__lbl_1_bss_6F2D8[0x3E];
u8 fn_1_A266C__lbl_1_bss_6F316;
u8 fn_1_A266C__lbl_1_bss_6F317;
u16 fn_1_A266C__fzgx_pool_lbl_1_bss_6EA98_gap_6F318;
u8 fn_1_A266C__fzgx_obj_lbl_1_bss_6F31A; /* fade paused */
u8 fn_1_A266C__lbl_1_bss_6F31A__fzgx_offset_1;
s16 fn_1_A266C__lbl_1_bss_6F31A__fzgx_offset_2[2]; /* fade-in target volumes */
f32 fn_1_A266C__lbl_1_bss_6F31A__fzgx_offset_6; /* stream 0 fade volume */
f32 fn_1_A266C__lbl_1_bss_6F31A__fzgx_offset_A; /* stream 1 fade volume */
#else
#define fn_1_A266C__fzgx_obj_lbl_1_bss_6EAB4 (SND_CONTROL.flags)
#define fn_1_A266C__lbl_1_bss_6EAB4__fzgx_offset_8 (SND_CONTROL.fade_step[0])
#define fn_1_A266C__lbl_1_bss_6EAB4__fzgx_offset_C (SND_CONTROL.fade_step[1])
#define fn_1_A266C__fzgx_obj_lbl_1_bss_6EAC6 (SND_CONTROL.started)
#define fn_1_A266C__fzgx_obj_lbl_1_bss_6EAD0 (*(fn_1_A266C_Streams * *)&SND_SYSTEM.unk_0)
#define fn_1_A266C__fzgx_obj_lbl_1_bss_6F1E4 (*(fn_1_A266C_FadeEntry (*)[4])&SND_SLOTS.slot)
#define fn_1_A266C__fzgx_obj_lbl_1_bss_6F244 (lbl_1_bss_6F244.unk_0)
#define fn_1_A266C__lbl_1_bss_6F244__fzgx_offset_4 (lbl_1_bss_6F244.fade)
#define fn_1_A266C__fzgx_obj_lbl_1_bss_6F31A (lbl_1_bss_6F31A)
#define fn_1_A266C__lbl_1_bss_6F31A__fzgx_offset_2 (lbl_1_bss_6F31C.volume)
#define fn_1_A266C__lbl_1_bss_6F31A__fzgx_offset_6 (lbl_1_bss_6F31C.target[0])
#define fn_1_A266C__lbl_1_bss_6F31A__fzgx_offset_A (lbl_1_bss_6F31C.target[1])
#endif
#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
void fn_1_A266C_fzgx_bss_layout(void);
#pragma section code_type ".text"
#endif
void fn_1_A266C(void);
#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
static const u32 fn_1_A2A70_fzgx_pool_table1[1] = {0x43300000}; /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") void fn_1_A2A70_fzgx_pool_keep1(void); /* fzgx-allow: S2 pool primer sink */
static const u32 fn_1_A2A70_fzgx_pool_table2[1] = {0x80000000}; /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") void fn_1_A2A70_fzgx_pool_keep2(void); /* fzgx-allow: S2 pool primer sink */
#pragma section code_type ".text"
#endif
#ifdef __MWERKS__
u32 fn_1_A2A70__fzgx_obj_lbl_1_bss_6EA98;
u32 fn_1_A2A70__fzgx_obj_lbl_1_bss_6EA9C[2];
u8 fn_1_A2A70__lbl_1_bss_6EAA4;
u8 fn_1_A2A70__fzgx_pool_lbl_1_bss_6EA98_gap_6EAA5;
s8 fn_1_A2A70__lbl_1_bss_6EAA6;
u8 fn_1_A2A70__fzgx_pool_lbl_1_bss_6EA98_gap_6EAA7;
u8 fn_1_A2A70__lbl_1_bss_6EAA8[8];
u8 fn_1_A2A70__lbl_1_bss_6EAB0;
u8 fn_1_A2A70__fzgx_pool_lbl_1_bss_6EA98_gap_6EAB1;
u16 fn_1_A2A70__fzgx_pool_lbl_1_bss_6EA98_gap_6EAB1_fill_6EAB2;
u32 fn_1_A2A70__fzgx_obj_lbl_1_bss_6EAB4;
u32 fn_1_A2A70__lbl_1_bss_6EAB4__fzgx_offset_4;
f32 fn_1_A2A70__lbl_1_bss_6EAB4__fzgx_offset_8;
f32 fn_1_A2A70__lbl_1_bss_6EAB4__fzgx_offset_C;
u16 fn_1_A2A70__lbl_1_bss_6EAB4__fzgx_offset_10;
u16 fn_1_A2A70__fzgx_obj_lbl_1_bss_6EAC6;
u32 fn_1_A2A70__lbl_1_bss_6EAC6__fzgx_offset_2[2];
void **fn_1_A2A70__fzgx_obj_lbl_1_bss_6EAD0;
u32 fn_1_A2A70__lbl_1_bss_6EAD0__fzgx_offset_4[449];
u8 fn_1_A2A70__fzgx_obj_lbl_1_bss_6F1D8;
u8 fn_1_A2A70__fzgx_pool_lbl_1_bss_6EA98_gap_6F1D9;
u16 fn_1_A2A70__fzgx_pool_lbl_1_bss_6EA98_gap_6F1D9_fill_6F1DA;
u32 fn_1_A2A70__fzgx_obj_lbl_1_bss_6F1DC;
u8 fn_1_A2A70__fzgx_obj_lbl_1_bss_6F1E0;
u8 fn_1_A2A70__lbl_1_bss_6F1E1;
u16 fn_1_A2A70__fzgx_pool_lbl_1_bss_6EA98_gap_6F1E2;
u32 fn_1_A2A70__fzgx_obj_lbl_1_bss_6F1E4[21];
u8 fn_1_A2A70__lbl_1_bss_6F1E4__fzgx_offset_54;
u8 fn_1_A2A70__lbl_1_bss_6F239;
u16 fn_1_A2A70__fzgx_pool_lbl_1_bss_6EA98_gap_6F23A;
u32 fn_1_A2A70__lbl_1_bss_6F23C;
u16 fn_1_A2A70__lbl_1_bss_6F23C__fzgx_offset_4;
u8 fn_1_A2A70__lbl_1_bss_6F23C__fzgx_offset_6;
u8 fn_1_A2A70__fzgx_obj_lbl_1_bss_6F243;
u32 fn_1_A2A70__lbl_1_bss_6F244__fzgx_offset_0;
u8 fn_1_A2A70__lbl_1_bss_6F244__fzgx_offset_4[4];
u32 fn_1_A2A70__lbl_1_bss_6F244__fzgx_offset_8[30];
u8 fn_1_A2A70__lbl_1_bss_6F2C4;
u8 fn_1_A2A70__fzgx_pool_lbl_1_bss_6EA98_gap_6F2C5;
u16 fn_1_A2A70__fzgx_pool_lbl_1_bss_6EA98_gap_6F2C5_fill_6F2C6;
u32 fn_1_A2A70__lbl_1_bss_6F2C8[4];
u8 fn_1_A2A70__lbl_1_bss_6F2D8[0x3C];
u16 fn_1_A2A70__lbl_1_bss_6F2D8__fzgx_offset_3C;
u8 fn_1_A2A70__lbl_1_bss_6F316;
u8 fn_1_A2A70__lbl_1_bss_6F317;
u16 fn_1_A2A70__fzgx_pool_lbl_1_bss_6EA98_gap_6F318;
u16 fn_1_A2A70__lbl_1_bss_6F31A__fzgx_offset_0;
u32 fn_1_A2A70__lbl_1_bss_6F31A__fzgx_offset_2;
f32 fn_1_A2A70__lbl_1_bss_6F31A__fzgx_offset_6;
f32 fn_1_A2A70__lbl_1_bss_6F31A__fzgx_offset_A;
u32 fn_1_A2A70__lbl_1_bss_6F31A__fzgx_offset_E[31];
#else
#define fn_1_A2A70__fzgx_obj_lbl_1_bss_6EAB4 (SND_CONTROL.flags)
#define fn_1_A2A70__lbl_1_bss_6EAB4__fzgx_offset_8 (SND_CONTROL.fade_step[0])
#define fn_1_A2A70__lbl_1_bss_6EAB4__fzgx_offset_C (SND_CONTROL.fade_step[1])
#define fn_1_A2A70__fzgx_obj_lbl_1_bss_6EAD0 (*(void ** *)&SND_SYSTEM.unk_0)
#define fn_1_A2A70__lbl_1_bss_6F244__fzgx_offset_4 (lbl_1_bss_6F244.fade)
#define fn_1_A2A70__lbl_1_bss_6F31A__fzgx_offset_6 (lbl_1_bss_6F31C.target[0])
#define fn_1_A2A70__lbl_1_bss_6F31A__fzgx_offset_A (lbl_1_bss_6F31C.target[1])
#endif
#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
void fn_1_A2A70_fzgx_bss_layout(void);
#pragma section code_type ".text"
#endif
void fn_1_A2A70(u32 arg0, s32 arg1);
void fn_1_A2D84(u32 arg0);
void fn_1_A2DC4(u32 arg0);
void fn_1_A2DF4(s32 arg0, u32 arg1, s32 arg2);
void fn_1_A2E24(u32 arg0, u32 arg1, s32 arg2);
typedef struct {
    u8 unk_0[0x740];
    u8 unk_740;
    u8 unk_741[3];
    u32 unk_744;
    u8 unk_748[4];
    u8 unk_74C[0xE0];
    u8 unk_82C;
} fn_1_A2E5C_SoundState; /* unk_6C0 is the first member of the third CarPart of the machine's part set: 2 * 0x360 on retail, 2 * sizeof(CarPart) where pointers are 8 bytes */
#if FZGX_RETAIL_LAYOUT
typedef char fn_1_A2E5C_part_size_check[(sizeof(CarPart) == 0x360) ? 1 : -1];
#endif
typedef struct {
    CarPart unk_0[2];
    s16 unk_6C0;
} fn_1_A2E5C_SoundData;
#ifdef __MWERKS__
#else
#endif
typedef struct {
    u8 unk_0;
    u8 unk_1;
    u8 unk_2;
    u8 unk_3[0x11];
} fn_1_A2FC8_SoundEntry;
typedef struct {
    s8 unk_0;
    s8 unk_1;
} CounterPair; /* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
#ifdef __MWERKS__
u32 fn_1_A2D84__fzgx_obj_lbl_1_bss_6EA98;
u32 fn_1_A2D84__fzgx_obj_lbl_1_bss_6EA9C[2];
extern u8 lbl_1_bss_6EAA4;
u8 fn_1_A2D84__fzgx_pool_lbl_1_bss_6EA98_gap_6EAA5;
extern s8 lbl_1_bss_6EAA6;
u8 fn_1_A2D84__fzgx_pool_lbl_1_bss_6EA98_gap_6EAA7;
extern u8 lbl_1_bss_6EAA8[8];
extern u8 lbl_1_bss_6EAB0;
u8 fn_1_A2D84__fzgx_pool_lbl_1_bss_6EA98_gap_6EAB1;
u16 fn_1_A2D84__fzgx_pool_lbl_1_bss_6EA98_gap_6EAB1_fill_6EAB2;
u32 fn_1_A2D84__fzgx_obj_lbl_1_bss_6EAB4[4];
u16 fn_1_A2D84__lbl_1_bss_6EAB4__fzgx_offset_10;
u16 fn_1_A2D84__fzgx_obj_lbl_1_bss_6EAC6;
u32 fn_1_A2D84__lbl_1_bss_6EAC6__fzgx_offset_2[2];
u32 fn_1_A2D84__fzgx_obj_lbl_1_bss_6EAD0[450];
u8 fn_1_A2D84__fzgx_obj_lbl_1_bss_6F1D8;
u8 fn_1_A2D84__fzgx_pool_lbl_1_bss_6EA98_gap_6F1D9;
u16 fn_1_A2D84__fzgx_pool_lbl_1_bss_6EA98_gap_6F1D9_fill_6F1DA;
u32 fn_1_A2D84__fzgx_obj_lbl_1_bss_6F1DC;
extern u8 lbl_1_bss_6F1E0;
extern u8 lbl_1_bss_6F1E1;
u16 fn_1_A2D84__fzgx_pool_lbl_1_bss_6EA98_gap_6F1E2;
u8 fn_1_A2D84__fzgx_obj_lbl_1_bss_6F1E4;
u8 fn_1_A2D84__lbl_1_bss_6F1E4__fzgx_offset_1;
u16 fn_1_A2D84__lbl_1_bss_6F1E4__fzgx_offset_2;
u32 fn_1_A2D84__lbl_1_bss_6F1E4__fzgx_offset_4[20];
u8 fn_1_A2D84__lbl_1_bss_6F1E4__fzgx_offset_54;
extern u8 lbl_1_bss_6F239;
u16 fn_1_A2D84__fzgx_pool_lbl_1_bss_6EA98_gap_6F23A;
extern u32 lbl_1_bss_6F23C;
u16 fn_1_A2D84__lbl_1_bss_6F23C__fzgx_offset_4;
u8 fn_1_A2D84__lbl_1_bss_6F23C__fzgx_offset_6;
u8 fn_1_A2D84__fzgx_obj_lbl_1_bss_6F243;
u32 fn_1_A2D84__lbl_1_bss_6F244__fzgx_offset_0[2];
u16 fn_1_A2D84__lbl_1_bss_6F244__fzgx_offset_8;
u8 fn_1_A2D84__lbl_1_bss_6F244__fzgx_offset_A;
u16 fn_1_A2D84__lbl_1_bss_6F244__fzgx_offset_C;
u32 fn_1_A2D84__lbl_1_bss_6F244__fzgx_offset_10[28];
extern s8 lbl_1_bss_6F2C4;
#else
extern u8 lbl_1_bss_6EAA4;
extern s8 lbl_1_bss_6EAA6;
extern u8 lbl_1_bss_6EAA8[8];
extern u8 lbl_1_bss_6EAB0;
#define fn_1_A2D84__fzgx_obj_lbl_1_bss_6F1D8 (lbl_1_bss_6F1D8)
#define fn_1_A2D84__fzgx_obj_lbl_1_bss_6F1DC (lbl_1_bss_6F1DC)
extern u8 lbl_1_bss_6F1E0;
extern u8 lbl_1_bss_6F1E1;
#define fn_1_A2D84__fzgx_obj_lbl_1_bss_6F1E4 (*(u8 *)&SND_SLOTS.slot)
extern u8 lbl_1_bss_6F239;
#define fn_1_A2D84__lbl_1_bss_6F244__fzgx_offset_8 (*(u16 *)&lbl_1_bss_6F244.recent)
extern s8 lbl_1_bss_6F2C4;
#endif
#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
void fn_1_A2FC8_fzgx_bss_layout(void);
#pragma section code_type ".text"
#endif
void fn_1_A2FC8(s32 arg0, f32 arg1);
extern const struct fn_1_A31E4_lbl_1_rodata_4540_pool {
    f32 unk_0;
} lbl_1_rodata_4540;
typedef struct {
    u8 unk_0;
    u8 unk_1;
    u8 unk_2;
    u8 unk_3[7];
    u8 unk_A;
    u8 unk_B[9];
} fn_1_A31E4_SoundEntry;
typedef struct {
    u8 unk_0[0x1C];
    u32 unk_1C;
    s8 unk_20[0x720];
    u8 unk_740;
    u8 unk_741[3];
    u32 unk_744;
    u8 unk_748[4];
    fn_1_A31E4_SoundEntry unk_74C[4];
    u8 unk_79C[0xC];
    s8 unk_7A8;
    s8 unk_7A9;
} fn_1_A31E4_SoundState;
#ifdef __MWERKS__
#else
#endif
typedef struct {
    u8 unk_0[0x740];
    u8 unk_740;
    u8 unk_741[3];
    u32 unk_744;
    u8 unk_748[4];
    u8 unk_74C[0xA4];
    CounterEntry unk_7F0[0x800];
} fn_1_A33F0_SoundState;
#ifdef __MWERKS__
#else
#endif
#ifdef __MWERKS__
#else
#endif
typedef struct SoundCarEntry {
    u8 unk_0;
    u8 unk_1;
    u8 active;
    u8 pad_3[0x11];
} SoundCarEntry; /* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
#ifdef __MWERKS__
u8 fn_1_A358C__fzgx_obj_lbl_1_bss_6EA98[4];
u8 fn_1_A358C__fzgx_pool_lbl_1_bss_6EA9C_pad[0x73C];
u8 fn_1_A358C__fzgx_obj_lbl_1_bss_6F1D8;
u8 fn_1_A358C__fzgx_pool_lbl_1_bss_6F1D9_fill;
u16 fn_1_A358C__fzgx_pool_lbl_1_bss_6F1DA_fill;
u32 fn_1_A358C__fzgx_obj_lbl_1_bss_6F1DC;
u8 fn_1_A358C__fzgx_obj_lbl_1_bss_6F1E0;
u8 fn_1_A358C__fzgx_obj_lbl_1_bss_6F1E1;
u16 fn_1_A358C__fzgx_pool_lbl_1_bss_6F1E2_fill;
SoundCarEntry fn_1_A358C__fzgx_pool_lbl_1_bss_6F1E4[11];
u32 fn_1_A358C__fzgx_pool_lbl_1_bss_6F1E4_fill[2];
extern u32 lbl_1_bss_6F2C8[4];
u8 fn_1_A358C__fzgx_obj_lbl_1_bss_6F2D8[0x3E];
u16 fn_1_A358C__fzgx_pool_lbl_1_bss_6F316_fill;
u32 fn_1_A358C__fzgx_pool_lbl_1_bss_6F318_fill[5];
s16 fn_1_A358C__fzgx_pool_lbl_1_bss_6F32C[4];
#else
#define fn_1_A358C__fzgx_obj_lbl_1_bss_6F1D8 (lbl_1_bss_6F1D8)
#define fn_1_A358C__fzgx_obj_lbl_1_bss_6F1DC (lbl_1_bss_6F1DC)
#define fn_1_A358C__fzgx_pool_lbl_1_bss_6F1E4 (*(SoundCarEntry (*)[11])&SND_SLOTS.slot)
extern u32 lbl_1_bss_6F2C8[4];
#define fn_1_A358C__fzgx_pool_lbl_1_bss_6F32C (lbl_1_bss_6F31C.unk_10)
#endif
#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
void fn_1_A3654_fzgx_bss_layout(void);
#pragma section code_type ".text"
#endif
#define PLAY_SE(id)                                                                 \
    if (fn_1_A358C__fzgx_obj_lbl_1_bss_6F1D8 == 0 && fn_1_A358C__fzgx_obj_lbl_1_bss_6F1DC <= 45) {          \
        fn_80067898(id);                                                            \
    }
#define ABS(v) __abs(v)
#undef PLAY_SE
#undef ABS
typedef struct {
    u8 unk_0[0x740];
    u8 unk_740;
    u8 unk_741[3];
    u32 unk_744;
    u8 unk_748[4];
    u8 unk_74C[0xE0];
    s8 unk_82C;
    u8 pad_82D[0xA3];
    CounterEntry unk_8D0[0x100]; /* per-sound {busy count, idle count} */
} fn_1_A3A1C_SoundState;
#ifdef __MWERKS__
#else
#endif
typedef struct fn_1_A3BD8_SoundEntry {
    u32 unk_0;
    u8 pad_4[0x2C];
    u32 unk_30;
    u32 unk_34;
} fn_1_A3BD8_SoundEntry;
typedef struct fn_1_A3BD8_SoundSlot {
    u8 unk_0;
    u8 unk_1;
    u8 unk_2;
    u8 pad_3;
    s8 unk_4;
    u8 pad_5[0xF];
} fn_1_A3BD8_SoundSlot; /* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
#ifdef __MWERKS__
u32 fn_1_A3BD8__fzgx_obj_lbl_1_bss_6EA98;
u32 fn_1_A3BD8__fzgx_obj_lbl_1_bss_6EA9C;
u32 fn_1_A3BD8__lbl_1_bss_6EA9C__fzgx_offset_4;
u8 fn_1_A3BD8__fzgx_obj_lbl_1_bss_6EAA4;
u8 fn_1_A3BD8__lbl_1_bss_6EAA5__fzgx_offset_0;
u8 fn_1_A3BD8__fzgx_obj_lbl_1_bss_6EAA6;
u32 fn_1_A3BD8__fzgx_obj_lbl_1_bss_6EAA8[2];
u8 fn_1_A3BD8__fzgx_obj_lbl_1_bss_6EAB0;
u32 fn_1_A3BD8__fzgx_obj_lbl_1_bss_6EAB4[4];
u8 fn_1_A3BD8__lbl_1_bss_6EAB4__fzgx_offset_10;
u8 fn_1_A3BD8__lbl_1_bss_6EAB4__fzgx_offset_11;
u8 fn_1_A3BD8__fzgx_obj_lbl_1_bss_6EAC6;
u8 fn_1_A3BD8__lbl_1_bss_6EAC6__fzgx_offset_1;
u8 fn_1_A3BD8__lbl_1_bss_6EAC6__fzgx_offset_2;
u8 fn_1_A3BD8__lbl_1_bss_6EAC6__fzgx_offset_3;
u8 fn_1_A3BD8__lbl_1_bss_6EAC6__fzgx_offset_4;
u8 fn_1_A3BD8__lbl_1_bss_6EAC6__fzgx_offset_5;
u8 fn_1_A3BD8__lbl_1_bss_6EAC6__fzgx_offset_6;
u8 fn_1_A3BD8__lbl_1_bss_6EAC6__fzgx_offset_7;
u8 fn_1_A3BD8__lbl_1_bss_6EAC6__fzgx_offset_8;
u8 fn_1_A3BD8__lbl_1_bss_6EAC6__fzgx_offset_9;
u32 fn_1_A3BD8__fzgx_obj_lbl_1_bss_6EAD0[2];
fn_1_A3BD8_SoundEntry fn_1_A3BD8__lbl_1_bss_6EAD0__fzgx_offset_8[32];
u8 fn_1_A3BD8__fzgx_obj_lbl_1_bss_6F1D8;
u32 fn_1_A3BD8__fzgx_obj_lbl_1_bss_6F1DC;
u8 fn_1_A3BD8__fzgx_obj_lbl_1_bss_6F1E0;
u8 fn_1_A3BD8__fzgx_obj_lbl_1_bss_6F1E1;
fn_1_A3BD8_SoundSlot fn_1_A3BD8__fzgx_obj_lbl_1_bss_6F1E4[4];
u8 fn_1_A3BD8__lbl_1_bss_6F1E4__fzgx_offset_50[4];
u8 fn_1_A3BD8__lbl_1_bss_6F1E4__fzgx_offset_54;
u8 fn_1_A3BD8__fzgx_obj_lbl_1_bss_6F239;
u32 fn_1_A3BD8__fzgx_obj_lbl_1_bss_6F23C;
u8 fn_1_A3BD8__lbl_1_bss_6F23C__fzgx_offset_4;
u8 fn_1_A3BD8__lbl_1_bss_6F23C__fzgx_offset_5;
u8 fn_1_A3BD8__lbl_1_bss_6F23C__fzgx_offset_6;
u8 fn_1_A3BD8__fzgx_obj_lbl_1_bss_6F243;
u8 fn_1_A3BD8__fzgx_obj_lbl_1_bss_6F244;
u8 fn_1_A3BD8__lbl_1_bss_6F244__fzgx_offset_1;
u8 fn_1_A3BD8__lbl_1_bss_6F244__fzgx_offset_2;
u8 fn_1_A3BD8__lbl_1_bss_6F244__fzgx_offset_3;
u8 fn_1_A3BD8__lbl_1_bss_6F244__fzgx_offset_4[4];
SoundPair fn_1_A3BD8__lbl_1_bss_6F244__fzgx_offset_8[30];
SoundPair fn_1_A3BD8__lbl_1_bss_6F244__fzgx_offset_44[30];
s8 fn_1_A3BD8__fzgx_obj_lbl_1_bss_6F2C4;
#else
#define fn_1_A3BD8__fzgx_obj_lbl_1_bss_6F1D8 (lbl_1_bss_6F1D8)
#define fn_1_A3BD8__fzgx_obj_lbl_1_bss_6F1DC (lbl_1_bss_6F1DC)
#define fn_1_A3BD8__fzgx_obj_lbl_1_bss_6F1E4 (*(fn_1_A3BD8_SoundSlot (*)[4])&SND_SLOTS.slot)
#endif
#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") void fn_1_A3BD8_fzgx_bss_prime(void);
#pragma section code_type ".text"
#endif
void fn_1_A3BD8(s32 index, u32 value);
#ifdef __MWERKS__
#else
#endif
#pragma pool_data off
#define ABS(x) __abs(x)
#define SQ(x) ((x) * (x))
inline f32 fn_1_A3D5C_CLAMP(f32 x, f32 lo, f32 hi);
#undef ABS
#undef SQ
typedef struct {
    u8 flags;
    u8 id;
    u8 unk2;
    u8 vol;
    u8 pad4[0x10];
} fn_1_A4268_Chan;
#ifdef __MWERKS__
static u8 fn_1_A4268__fzgx_obj_lbl_1_bss_6EA98[0x4];
static u8 fn_1_A4268__fzgx_pool_obj_sound_pad4[0x2A];
static u8 fn_1_A4268__fzgx_pool_obj_sound_enabled; /* 0x2E */
static u8 fn_1_A4268__fzgx_pool_obj_sound_pad30[0x710];
static u8 fn_1_A4268__fzgx_pool_obj_sound_740; /* 0x740 */
static u32 fn_1_A4268__fzgx_pool_obj_sound_744; /* 0x744 */
static u8 fn_1_A4268__fzgx_pool_obj_sound_pad748[0x4];
static fn_1_A4268_Chan fn_1_A4268__fzgx_pool_obj_sound_chans[4]; /* 0x74C */
static u8 fn_1_A4268__fzgx_pool_obj_sound_active[0x94]; /* 0x79C */
static u32 fn_1_A4268__fzgx_pool_obj_sound_mode[0x37]; /* 0x830 */
static f32 fn_1_A4268__fzgx_pool_obj_sound_level[4]; /* 0x90C */
#else
#define fn_1_A4268__fzgx_pool_obj_sound_enabled (SND_CONTROL.started)
#define fn_1_A4268__fzgx_pool_obj_sound_740 (lbl_1_bss_6F1D8)
#define fn_1_A4268__fzgx_pool_obj_sound_744 (lbl_1_bss_6F1DC)
#define fn_1_A4268__fzgx_pool_obj_sound_chans (*(fn_1_A4268_Chan (*)[4])&SND_SLOTS.slot)
#define fn_1_A4268__fzgx_pool_obj_sound_active (SND_SLOTS.active)
#define fn_1_A4268__fzgx_pool_obj_sound_mode (lbl_1_bss_6F2C8)
#define fn_1_A4268__fzgx_pool_obj_sound_level (lbl_1_bss_6F3A4)
#endif
#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
void fzgx_bss_order(void);
#pragma section code_type ".text"
#endif
#define FN_1_A4268_COUNT(n, car)                                   \
    n = 0;                                                         \
    if ((((CarBody *)(car))->unk_244[0].unk_0 & 0x4) != 0) { n = 1; }     \
    if ((((CarBody *)(car))->unk_244[1].unk_0 & 0x4) != 0) { n++; }       \
    if ((((CarBody *)(car))->unk_244[2].unk_0 & 0x4) != 0) { n++; }       \
    if ((((CarBody *)(car))->unk_244[3].unk_0 & 0x4) != 0) { n++; }
inline u8 fn_1_A4268_CountUnits(void *id);
#pragma pool_data off
inline f32 fn_1_A47F4_CLAMP(f32 x, f32 lo, f32 hi);
#undef FN_1_A4268_COUNT
typedef CarProgress fn_1_A4BC8_State; /* unk_10C/unk_110 sit past two pointers on LP64 */
void fn_1_A4BC8(s32 id, u8 index, fn_1_A4BC8_State *state);
void fn_1_A4C9C(s32 index, u8 value);
void fn_1_A4DF4(void);
#ifdef __MWERKS__
void fn_1_A4F18(s32 value);
#else
void fn_1_A4F18(s32 value);
#endif
void fn_1_A50C8(s32 index);
void fn_1_A514C(s32 index);
void fn_1_A51C8(s16 index);
void fn_1_A5244(u8 index);
void fn_1_A52B0(s32 index);
void fn_1_A5330(u8 value, s16 index);
#ifdef __MWERKS__
void fn_1_A5344(u8 value, s16 index);
#else
void fn_1_A5344(u8 value, s16 index);
#endif
void fn_1_A5470(s32 value);
typedef struct fn_1_A54FC_SoundData {
    u8 pad_000[0x740];
    u8 unk_740;
    u8 pad_741[3];
    u32 unk_744;
    u8 pad_748[0x5c];
    u32 unk_7a4;
    u8 pad_7a8[0xd8];
    s16 unk_880;
} fn_1_A54FC_SoundData;
#ifdef __MWERKS__
void fn_1_A54FC(void);
#else
void fn_1_A54FC(void);
#endif
void fn_1_A5590(void);
#ifndef GAME_MAIN_REL_CAR_TEST_TYPES_H
#define GAME_MAIN_REL_CAR_TEST_TYPES_H
typedef struct {
    u32 flags;
    u8 pad_4[0x5];
    u8 count;
    u8 pad_A[0x14AE];
    f64 pad_14B8;
} CarTestInfo;
#endif  // GAME_MAIN_REL_CAR_TEST_TYPES_H
extern const f32 lbl_1_rodata_48C4; /* 250000.0f */
extern const f32 lbl_1_rodata_4470; /* 1.0f */
extern const f32 lbl_1_rodata_4474; /* 0.0f */
extern const f32 lbl_1_rodata_4564; /* 127.0f */
extern const f32 lbl_1_rodata_4578; /* 0.0039f */
inline f32 clamp_value(f32 x, f32 hi, f32 lo);
void fn_1_A5594(u32 arg0, Fn183D28Vec3 *pos);
u8 fn_1_A5848(void);
void fn_1_A5858(u8 value);
void fn_1_A5864(void);
#ifdef __MWERKS__
void fn_1_A59AC(void);
#else
void fn_1_A59AC(void);
#endif
/* .bss objects in retail address order */
#pragma section RX ".fzgxpool"
u8 lbl_1_bss_6EAA4;
s8 lbl_1_bss_6EAA6;
u8 lbl_1_bss_6EAA8[8];
u8 lbl_1_bss_6EAB0;
u8 lbl_1_bss_6F1E0;
u8 lbl_1_bss_6F1E1;
u8 lbl_1_bss_6F239;
#ifdef __MWERKS__
u32 lbl_1_bss_6F23C;
#endif
s8 lbl_1_bss_6F2C4;
u32 lbl_1_bss_6F2C8[4];
__declspec(section ".fzgxpool") static void fzgx_bss_layout_0(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&lbl_1_bss_6EAA4;
    s = *(u8 *)&lbl_1_bss_6EAA6;
    s = *(u8 *)&lbl_1_bss_6EAA8;
    s = *(u8 *)&lbl_1_bss_6EAB0;
    s = *(u8 *)&lbl_1_bss_6F1E0;
    s = *(u8 *)&lbl_1_bss_6F1E1;
    s = *(u8 *)&lbl_1_bss_6F239;
    s = *(u8 *)&lbl_1_bss_6F23C;
    s = *(u8 *)&lbl_1_bss_6F2C4;
    s = *(u8 *)&lbl_1_bss_6F2C8;
}

extern void fzgx_pool_sink(const void *, f32);
extern void fzgx_pool_sink_d(const void *, f64);
/* fzgx:begin fn_1_9FF58 */
void fn_1_9FF58(void) {
    if (lbl_1_bss_6EAA6) {
        fn_80067974();
        AXARTServiceSounds();
        fn_80026FE0();
    }
    lbl_1_bss_6EAA4 = 0;
}
/* fzgx:end fn_1_9FF58 */

/* fzgx:begin fn_1_9FF9C */
void fn_1_9FF9C(void) {
    ARInit( (u32 *)(u8 *)(lbl_1_bss_6EAA8), 2);
    ARQInit();
    lbl_1_bss_6EAB0 = 0;
}
/* fzgx:end fn_1_9FF9C */

/* fzgx:begin fn_1_A4C9C */
void fn_1_A4C9C(s32 index, u8 value) {
    s32 mode;

    mode = camera_get_mode();
    if (value == lbl_1_bss_6F2D8[index * 2]) {
        return;
    }

    fn_80067344(1, 2, 0xB0270000, 0x7F);

    switch (value) {
    case 2:
        fn_1_A5470(mode);
        lbl_1_bss_6F2D8[index * 2] = value;
        break;
    case 1:
        lbl_1_bss_6F2D8[index * 2] = value;
        break;
    case 3:
        if (((u32)fn_1_3F13C() & 0xFF) == 2 && (u32)fn_1_EB0B0() != 0) {
            if ((s32)fn_1_F1B94() == 1) {
                if (lbl_1_bss_6F1DC <= 0x2D) {
                    fn_80067898(0xA9064E00);
                }
                lbl_1_bss_6F2D8[index * 2] = value;
            } else if ((s32)fn_1_F1B94() == 3) {
                if (lbl_1_bss_6F1DC <= 0x2D) {
                    fn_80067898(0xA9064F00);
                }
                lbl_1_bss_6F2D8[index * 2] = value;
            }
        } else {
            if (lbl_1_bss_6F1DC <= 0x2D) {
                fn_80067898(0xA9062200);
            }
            lbl_1_bss_6F2D8[index * 2] = value;
        }
        break;
    }
}
/* fzgx:end fn_1_A4C9C */

/* fzgx:begin fn_1_A4DF4 */
void fn_1_A4DF4(void) {
    u32 v0;
    u32 v1;
    u32 v2;
    u32 v3;
    u32 v4;
    u32 v5;
    if (lbl_1_bss_6F1D8 == 0 && lbl_1_bss_6F1DC <= 45) {
    v0 = 0xA9090000;
    v0 += 4608;
    fn_80067898(v0);
    }
    if (lbl_1_bss_6F1D8 == 0 && lbl_1_bss_6F1DC <= 45) {
    v1 = 0xA9090000;
    v1 += 5632;
    fn_80067898(v1);
    }
    if (lbl_1_bss_6F1D8 == 0 && lbl_1_bss_6F1DC <= 45) {
    v2 = 0xA9090000;
    v2 += 7168;
    fn_80067898(v2);
    }
    if (lbl_1_bss_6F1D8 == 0 && lbl_1_bss_6F1DC <= 45) {
    v3 = 0xA9090000;
    v3 += 9216;
    fn_80067898(v3);
    }
    if (lbl_1_bss_6F1D8 == 0 && lbl_1_bss_6F1DC <= 45) {
    v4 = 0xA9090000;
    v4 += 11776;
    fn_80067898(v4);
    }
    if (lbl_1_bss_6F1D8 == 0 && lbl_1_bss_6F1DC <= 45) {
    v5 = 0xA9090000;
    v5 += 3328;
    fn_80067898(v5);
    }
}
/* fzgx:end fn_1_A4DF4 */

/* fzgx:begin fn_1_A4F18 */
#ifdef __MWERKS__
void fn_1_A4F18(s32 value) {
    u8 *state = (u8 *)&lbl_1_bss_6EA98;

    if (state[0x7A0] != (u8)value) {
        fn_80067344(1, 0x10, 0xB0270000, 0x7F);

        switch ((u8)value) {
        case 3:
            if (!state[0x740] && *(u32 *)(state + 0x744) <= 0x2D) {
                fn_80067898(0xA9091A00);
            }
            if (!state[0x740] && *(u32 *)(state + 0x744) <= 0x2D) {
                fn_80067898(0xA9060000);
            }
            break;
        case 2:
            if (!state[0x740] && *(u32 *)(state + 0x744) <= 0x2D) {
                fn_80067898(0xA9091A00);
            }
            if (!state[0x740] && *(u32 *)(state + 0x744) <= 0x2D) {
                fn_80067898(0xA9060100);
            }
            break;
        case 1:
            if (!state[0x740] && *(u32 *)(state + 0x744) <= 0x2D) {
                fn_80067898(0xA9091A00);
            }
            if (!state[0x740] && *(u32 *)(state + 0x744) <= 0x2D) {
                fn_80067898(0xA9060200);
            }
            break;
        case 0:
            if (!state[0x740] && *(u32 *)(state + 0x744) <= 0x2D) {
                fn_80067898(0xA9091A00);
            }
            if (!state[0x740] && *(u32 *)(state + 0x744) <= 0x2D) {
                fn_80067898(0xA9060300);
            }
            break;
        }
    }

    state[0x7A0] = value;
}
#else
void fn_1_A4F18(s32 value) {

    if (SND_SLOTS.unk_54 != (u8)value) {
        fn_80067344(1, 0x10, 0xB0270000, 0x7F);

        switch ((u8)value) {
        case 3:
            if (!lbl_1_bss_6F1D8 && lbl_1_bss_6F1DC <= 0x2D) {
                fn_80067898(0xA9091A00);
            }
            if (!lbl_1_bss_6F1D8 && lbl_1_bss_6F1DC <= 0x2D) {
                fn_80067898(0xA9060000);
            }
            break;
        case 2:
            if (!lbl_1_bss_6F1D8 && lbl_1_bss_6F1DC <= 0x2D) {
                fn_80067898(0xA9091A00);
            }
            if (!lbl_1_bss_6F1D8 && lbl_1_bss_6F1DC <= 0x2D) {
                fn_80067898(0xA9060100);
            }
            break;
        case 1:
            if (!lbl_1_bss_6F1D8 && lbl_1_bss_6F1DC <= 0x2D) {
                fn_80067898(0xA9091A00);
            }
            if (!lbl_1_bss_6F1D8 && lbl_1_bss_6F1DC <= 0x2D) {
                fn_80067898(0xA9060200);
            }
            break;
        case 0:
            if (!lbl_1_bss_6F1D8 && lbl_1_bss_6F1DC <= 0x2D) {
                fn_80067898(0xA9091A00);
            }
            if (!lbl_1_bss_6F1D8 && lbl_1_bss_6F1DC <= 0x2D) {
                fn_80067898(0xA9060300);
            }
            break;
        }
    }

    SND_SLOTS.unk_54 = value;
}
#endif
/* fzgx:end fn_1_A4F18 */

/* fzgx:begin fn_1_A5244 */
void fn_1_A5244(u8 index) {
    u32 value;

    if (index <= 0x1D) {
        value = lbl_1_rodata_4730[index];
        fn_80067344(1, 2, 0xB0270000, 0x7F);

        if (lbl_1_bss_6F1DC <= 0x2D) {
            fn_80067898(value);
        }
    }
}
/* fzgx:end fn_1_A5244 */

/* fzgx:begin fn_1_A52B0 */
void fn_1_A52B0(s32 index) {
    u32 value;

    if ((u8)index > 0x1E) {
        return;
    }

    value = lbl_1_rodata_47A8[(u8)index - 1];

    fn_80067344(1, 0xF, 0xB0270000, 0x7F);

    if (!lbl_1_bss_6F1D8 && lbl_1_bss_6F1DC <= 0x2D) {
        fn_80067898(value);
    }
}
/* fzgx:end fn_1_A52B0 */

/* fzgx:begin fn_1_A5330 */
void fn_1_A5330(u8 value, s16 index) {
    lbl_1_bss_6F41C[index] = value;
}
/* fzgx:end fn_1_A5330 */

/* fzgx:begin fn_1_A5470 */
void fn_1_A5470(s32 value) {
    s32 sound_id;
    u32 sound_resource;

    if (value == -1) {
        return;
    }

    sound_id = (s8)value;
    sound_id = fn_1_86690(sound_id);
    sound_resource = lbl_1_rodata_4820[(s8)sound_id];

    fn_80067344(1, 0x10, 0xB0270000, 0x7F);
    if (sound_resource != 0 && lbl_1_bss_6F1D8 == 0 &&
        lbl_1_bss_6F1DC <= 0x2D) {
        fn_80067898(sound_resource);
    }
}
/* fzgx:end fn_1_A5470 */
