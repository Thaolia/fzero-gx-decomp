#include "types.h"
#include "fzgx_interior.h"
#include "rel_module.h"
#include "dolphin/types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/sound.h"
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
#include "rel/main_rel/car_test.h"






typedef struct SoundPair {
    s8 a;
    s8 b;
} SoundPair;

typedef struct AdxSjdHandle AdxSjdHandle;

typedef struct ADXStream ADXStream;

typedef struct AXRNAHandle AXRNAHandle;

typedef struct ADX_AMP ADX_AMP;

typedef struct LSCObject LSCObject;

typedef struct ADXTHandle {
    s8 used;
    s8 status;
    s8 stream_type;
    s8 maximum_channels;
    AdxSjdHandle *decoder;
    ADXStream *stream;
    AXRNAHandle *rna;
    SJ *stream_sj;
    SJ *input_sj;
    SJ *output_sj[2];
    u8 *input_buffer;
    s32 input_buffer_size;
    s32 input_extra_size;
    u8 *output_buffer;
    s32 output_buffer_size;
    s32 output_buffer_distance;
    s32 server_frequency;
    s16 stream_buffer_sectors;
    s16 minimum_buffer_sectors;
    s16 output_volume;
    s16 output_pan[2];
    s16 field_46;
    s32 maximum_decode_samples;
    s32 loop_count;
    s32 link_data_length;
    s32 field_54;
    s32 field_58;
    s32 field_5C;
    s16 error_code;
    u8 reserved_62[2];
    s32 field_64;
    s16 field_68;
    s16 field_6A;
    s8 stream_loop_enabled;
    s8 auto_receiver;
    u8 reserved_6E[2];
    s8 suppress_playback;
    s8 decoder_ready;
    s8 paused;
    u8 reserved_73;
    ADX_AMP *amplifier;
    SJ *amplifier_input[2];
    SJ *amplifier_output[2];
    s32 time_offset;
    s32 eos_sector;
    s32 loop_sample_count;
    LSCObject *linked_stream_controller;
    s8 link_enabled;
    u8 reserved_99[3];
    u32 playback_time;
    s32 playback_start_vsync;
    s32 linked_decoded_samples;
    s8 pending_stream_start;
    u8 reserved_A9[3];
    u8 *work_end;
    const char *pending_filename;
    void *pending_directory;
    s32 pending_file_offset;
    s32 pending_file_sectors;
} ADXTHandle;

typedef struct {
    u8 unk_0[0x3A0];
    void *unk_3A0;
} SoundObject;

typedef struct {
    u8 unk_0;
    u8 unk_1;
} CounterEntry;

typedef struct {
    u8 b0 : 4;
    u8 b4 : 1;
    u8 b5 : 3;
    u8 pad[5];
} BssA88;

typedef struct {
    u8 b0 : 4;
    u8 b4 : 1;
    u8 b5 : 3;
} BssCC0;

typedef struct SoundCar {
    u8 pad_0[0x4B0];
    s16 unk_4B0;
} SoundCar;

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

typedef struct {
    u8 pad_0[0x3ba];
    s16 state;
    u8 pad_3BC[0x84];
} CarTestCar;

typedef struct {
    u8 pad_0[0x14c];
    Fn183D28Vec3 pos;
    u8 pad_158[0x200 - 0x158];
    f32 unk_200;
} Fn183D28Body;

typedef struct {
    u8 pad_0[0x8];
    Fn183D28Vec3 dir;
    f32 radius;
} Fn183D28Target;

typedef struct {
    s16 limit;
    s16 pad_2;
    Fn183D28Target **target;
    u8 pad_8[4];
} Fn183D28Entry;

typedef struct {
    u8 pad_0[0x8];
    Fn183D28Target **target;
} Fn183D28Slot;

typedef struct {
    u8 pad_0[0x344];
    Fn183D28Slot *slots[1];
} Fn183D28Alt;

typedef struct {
    u8 pad_0[0x320];
    s16 index;
    u8 pad_322[0xa];
    Fn183D28Body *body;
    Fn183D28Entry entries[6];
    u8 pad_378[0x18];
    u32 flags;
    u8 pad_394[0xc];
    Fn183D28Alt *alt;
} Fn183D28Car;
extern const f32 lbl_1_rodata_42E0;
extern u32 lbl_801A6410;
extern u32 OSGetSoundMode(void);
extern u32 fn_1_44A4(void);
extern u32 fn_80020778(void);
extern ADXTHandle *fn_8004CD70(s32, void *, s32);
extern void fn_8004E59C(void *params);
extern void fn_8004EC34(u32 *p);
extern s32 fn_80068BFC();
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
extern void fn_8004B7D4();
extern void fn_8004BBA4(void (*func)(void *obj, const char *msg), void *obj);
extern void fn_80065890();
extern void fn_8006589C(void (*callback)(s32, u32));
extern void fn_800658A8(void (*callback)(u32, u32));
extern int fn_80008E84();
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
extern s32 fn_1_3F864();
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
extern const f64 lbl_1_rodata_42F0;
extern SoundObject *fn_1_86854(s8 arg0);
extern s16 fn_1_3F0C8(void);
extern void fn_1_3EF14(void *arg1);
extern u8 lbl_1_bss_A88[24];
extern u8 lbl_1_bss_CC0[152];
extern u32 fn_1_3F854(void);
extern u32 fn_1_86514(int index);
#ifdef __MWERKS__
/* WARNING: compiler-diff device, not original code: both definitions take an int car index, but declaring
 * them so renumbers this unit's float literals and changes the index setup; MWCC keeps pointer prototypes */
extern void fn_1_862D4(void *, SndVec *);
extern f32 fn_1_8652C(void *);
#define SND_CAR_INDEX(x) ((void *)(x))
#else
extern void fn_1_862D4(int index, SndVec *out);
extern f32 fn_1_8652C(int index);
#define SND_CAR_INDEX(x) ((int)(uptr)(x))
#endif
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
FZGX_OWNER(lbl_1_bss_6EAB4);
#define lbl_1_bss_6EAB4__fzgx_offset_12 (*(Obj_1_bss_6EAC6 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x12))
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
extern u8 lbl_1_bss_6F5C4[44];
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
extern s8 fn_1_84408(CarTestCar *);
extern void fn_1_8E084(CarTestCar *, u32 *, s32);
extern s8 fn_1_84124(Fn183D28Car *, s8, s8, u8 *);
extern void lbl_8006DFE8(Fn183D28Vec3 *);
extern s8 fn_1_84644(Fn183D28Body *);

/* fzgx:begin fn_1_9FE74 */
// Initialize the sound resource and register it with the sound system.
void *fn_1_9FE74(u32 size) {
    void *result;

    fn_1_44A4();
    lbl_1_bss_6EA9C = (u32)fn_80008E84();
    result = fn_1_45D0(lbl_801A6410, size, lbl_1_data_33F1C, 0x94);
    fn_80008E84(lbl_1_bss_6EA9C);
    return result;
}
/* fzgx:end fn_1_9FE74 */

/* fzgx:begin fn_1_9FEE8 */
// Initialize the sound resource and register it with the sound manager.
void fn_1_9FEE8(void *arg) {
    fn_1_44A4();
    lbl_1_bss_6EA9C = (u32)fn_80008E84();
    fn_1_46B4((uptr)lbl_801A6410, (void *)(arg), (const char *)(void *)(&lbl_1_data_33F1C), 0x9c);
    fn_80008E84(lbl_1_bss_6EA9C);
}
/* fzgx:end fn_1_9FEE8 */

/* fzgx:begin fn_1_9FF50 */
// fn_1_9FF50: empty in retail (single blr).
void fn_1_9FF50(void *obj, const char *msg) {
}
/* fzgx:end fn_1_9FF50 */

/* fzgx:begin fn_1_9FF54 */
// fn_1_9FF54: empty in retail (single blr).
void fn_1_9FF54(s32 arg0, u32 arg1) {
}
/* fzgx:end fn_1_9FF54 */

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

/* fzgx:begin fn_1_9FFD8 */
/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
#ifdef __MWERKS__
u32 fn_1_9FFD8__fzgx_obj_lbl_1_bss_6EA98;
u32 fn_1_9FFD8__fzgx_obj_lbl_1_bss_6EA9C[2];
#else
FZGX_OWNER(lbl_1_bss_6EA98);
#define fn_1_9FFD8__fzgx_obj_lbl_1_bss_6EA98 (*(u32 *)(lbl_1_bss_6EA98__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6EA9C);
#define fn_1_9FFD8__fzgx_obj_lbl_1_bss_6EA9C (*(u32 (*)[2])(lbl_1_bss_6EA9C__fzgx_owner + 0x0))
#endif
u8 fn_1_9FFD8__lbl_1_bss_6EAA4;
u8 fn_1_9FFD8__fzgx_pool_lbl_1_bss_6EA98_gap_6EAA5;
s8 fn_1_9FFD8__lbl_1_bss_6EAA6;
u8 fn_1_9FFD8__fzgx_pool_lbl_1_bss_6EA98_gap_6EAA7;
u8 fn_1_9FFD8__lbl_1_bss_6EAA8[8];
u8 fn_1_9FFD8__lbl_1_bss_6EAB0;
u8 fn_1_9FFD8__fzgx_pool_lbl_1_bss_6EA98_gap_6EAB1;
u16 fn_1_9FFD8__fzgx_pool_lbl_1_bss_6EA98_gap_6EAB1_fill_6EAB2;
#ifdef __MWERKS__
u32 fn_1_9FFD8__fzgx_obj_lbl_1_bss_6EAB4;
u16 fn_1_9FFD8__lbl_1_bss_6EAB4__fzgx_offset_4;
u16 fn_1_9FFD8__lbl_1_bss_6EAB4__fzgx_offset_6;
f32 fn_1_9FFD8__lbl_1_bss_6EAB4__fzgx_offset_8;
f32 fn_1_9FFD8__lbl_1_bss_6EAB4__fzgx_offset_C;
u8 fn_1_9FFD8__lbl_1_bss_6EAB4__fzgx_offset_10;
u8 fn_1_9FFD8__lbl_1_bss_6EAB4__fzgx_offset_11;
u8 fn_1_9FFD8__fzgx_obj_lbl_1_bss_6EAC6;
u8 fn_1_9FFD8__lbl_1_bss_6EAC6__fzgx_offset_1;
#else
FZGX_OWNER(lbl_1_bss_6EAB4);
#define fn_1_9FFD8__fzgx_obj_lbl_1_bss_6EAB4 (*(u32 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x0))
#define fn_1_9FFD8__lbl_1_bss_6EAB4__fzgx_offset_4 (*(u16 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x4))
#define fn_1_9FFD8__lbl_1_bss_6EAB4__fzgx_offset_6 (*(u16 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x6))
#define fn_1_9FFD8__lbl_1_bss_6EAB4__fzgx_offset_8 (*(f32 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x8))
#define fn_1_9FFD8__lbl_1_bss_6EAB4__fzgx_offset_C (*(f32 *)(lbl_1_bss_6EAB4__fzgx_owner + 0xC))
#define fn_1_9FFD8__lbl_1_bss_6EAB4__fzgx_offset_10 (*(u8 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x10))
#define fn_1_9FFD8__lbl_1_bss_6EAB4__fzgx_offset_11 (*(u8 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x11))
#define fn_1_9FFD8__fzgx_obj_lbl_1_bss_6EAC6 (*(u8 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x12))
#define fn_1_9FFD8__lbl_1_bss_6EAC6__fzgx_offset_1 (*(u8 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x13))
#endif
uptr fn_1_9FFD8__lbl_1_bss_6EAC6__fzgx_offset_2;
#ifdef __MWERKS__
u32 fn_1_9FFD8__lbl_1_bss_6EAC6__fzgx_offset_6;
#else
FZGX_OWNER(lbl_1_bss_6EAB4);
#define fn_1_9FFD8__lbl_1_bss_6EAC6__fzgx_offset_6 (*(u32 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x18))
#endif
uptr fn_1_9FFD8__fzgx_obj_lbl_1_bss_6EAD0;
u32 fn_1_9FFD8__lbl_1_bss_6EAD0__fzgx_offset_4;
u8 fn_1_9FFD8__lbl_1_bss_6EAD0__fzgx_offset_8;
u8 fn_1_9FFD8__lbl_1_bss_6EAD0__fzgx_offset_9;
u16 fn_1_9FFD8__lbl_1_bss_6EAD0__fzgx_offset_A;
u32 fn_1_9FFD8__lbl_1_bss_6EAD0__fzgx_offset_C[447];

#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
static void fn_1_9FFD8_fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fn_1_9FFD8__fzgx_obj_lbl_1_bss_6EA98;
    s = *(u8 *)&fn_1_9FFD8__fzgx_obj_lbl_1_bss_6EA9C;
    s = fn_1_9FFD8__lbl_1_bss_6EAA4;
    s = *(u8 *)&fn_1_9FFD8__fzgx_pool_lbl_1_bss_6EA98_gap_6EAA5;
    s = fn_1_9FFD8__lbl_1_bss_6EAA6;
    s = *(u8 *)&fn_1_9FFD8__fzgx_pool_lbl_1_bss_6EA98_gap_6EAA7;
    s = *(u8 *)&fn_1_9FFD8__lbl_1_bss_6EAA8;
    s = fn_1_9FFD8__lbl_1_bss_6EAB0;
    s = *(u8 *)&fn_1_9FFD8__fzgx_pool_lbl_1_bss_6EA98_gap_6EAB1;
    s = *(u8 *)&fn_1_9FFD8__fzgx_pool_lbl_1_bss_6EA98_gap_6EAB1_fill_6EAB2;
    s = *(u8 *)&fn_1_9FFD8__fzgx_obj_lbl_1_bss_6EAB4;
    s = *(u8 *)&fn_1_9FFD8__lbl_1_bss_6EAB4__fzgx_offset_4;
    s = *(u8 *)&fn_1_9FFD8__lbl_1_bss_6EAB4__fzgx_offset_6;
    s = *(u8 *)&fn_1_9FFD8__lbl_1_bss_6EAB4__fzgx_offset_8;
    s = *(u8 *)&fn_1_9FFD8__lbl_1_bss_6EAB4__fzgx_offset_C;
    s = fn_1_9FFD8__lbl_1_bss_6EAB4__fzgx_offset_10;
    s = fn_1_9FFD8__lbl_1_bss_6EAB4__fzgx_offset_11;
    s = fn_1_9FFD8__fzgx_obj_lbl_1_bss_6EAC6;
    s = fn_1_9FFD8__lbl_1_bss_6EAC6__fzgx_offset_1;
    s = *(u8 *)&fn_1_9FFD8__lbl_1_bss_6EAC6__fzgx_offset_2;
    s = *(u8 *)&fn_1_9FFD8__lbl_1_bss_6EAC6__fzgx_offset_6;
    s = *(u8 *)&fn_1_9FFD8__fzgx_obj_lbl_1_bss_6EAD0;
    s = *(u8 *)&fn_1_9FFD8__lbl_1_bss_6EAD0__fzgx_offset_4;
    s = fn_1_9FFD8__lbl_1_bss_6EAD0__fzgx_offset_8;
    s = fn_1_9FFD8__lbl_1_bss_6EAD0__fzgx_offset_9;
    s = *(u8 *)&fn_1_9FFD8__lbl_1_bss_6EAD0__fzgx_offset_A;
    s = *(u8 *)&fn_1_9FFD8__lbl_1_bss_6EAD0__fzgx_offset_C;
}
#pragma section code_type ".text"
#endif

void fn_1_9FFD8(void) {
    f32 f0;
    uptr v0;
    uptr v1;
    uptr t11;
    u32 t12;
    u32 t17;
    uptr t19;
    ADXTHandle *t21;
    ADXTHandle *t22;
    u32 t23;
    
    AIInit(0);
    fn_1_9FFD8__fzgx_pool_lbl_1_bss_6EA98_gap_6EAA5 = 0;
    fn_1_9FFD8__lbl_1_bss_6EAA6 = 0;
    AXFXSetHooks((AXFXAllocFunc)fn_1_9FE74, fn_1_9FEE8);
    fn_80020778();
    AXARTInit();
    fn_80025E18();
    AXRegisterCallback(fn_1_9FF58);
    fn_8004EC34(0);
    fn_8004E59C(0);
    fn_800411F4();
    fn_8004BBA4(fn_1_9FF50, 0);
    fn_1_9FFD8__fzgx_obj_lbl_1_bss_6EAB4 = 0;
    fn_1_9FFD8__lbl_1_bss_6EAB4__fzgx_offset_4 = 0;
    fn_1_9FFD8__fzgx_obj_lbl_1_bss_6EAB4 = 0;
    fn_1_9FFD8__lbl_1_bss_6EAB4__fzgx_offset_4 = 0;
    f0 = lbl_1_rodata_42E0;
    fn_1_9FFD8__lbl_1_bss_6EAB4__fzgx_offset_8 = f0;
    fn_1_9FFD8__lbl_1_bss_6EAB4__fzgx_offset_C = f0;
    fn_1_9FFD8__lbl_1_bss_6EAB4__fzgx_offset_10 = 0xff;
    fn_1_9FFD8__lbl_1_bss_6EAB4__fzgx_offset_11 = 0;
    fn_1_9FFD8__fzgx_obj_lbl_1_bss_6EAC6 = 0;
    fn_1_4438();
    t11 = (uptr)fn_1_45D0(lbl_801A6410, 0x28000, lbl_1_data_33F1C, 0xf4);
    fn_1_9FFD8__lbl_1_bss_6EAC6__fzgx_offset_2 = t11;
    t12 = ARAlloc(0x6be000);
    fn_1_9FFD8__lbl_1_bss_6EAC6__fzgx_offset_6 = t12;
    fn_80008BEC((void *)fn_1_9FFD8__lbl_1_bss_6EAC6__fzgx_offset_2, 0, 0x28000);
    fn_80068BFC(1, 0x28000, 0x6be000, fn_1_9FFD8__lbl_1_bss_6EAC6__fzgx_offset_2, fn_1_9FFD8__lbl_1_bss_6EAC6__fzgx_offset_6);
    fn_800658A8(fn_1_A04AC);
    fn_8006589C(fn_1_9FF54);
    t17 = fn_1_44A4();
    fn_80065890(t17);
    t19 = (uptr)fn_1_45D0(lbl_801A6410, 0x974a0, lbl_1_data_33F1C, 0x10b);
    fn_1_9FFD8__fzgx_obj_lbl_1_bss_6EAD0 = t19;
    fn_80008BEC((void *)t19, 0, 0x974a0);
    t21 = fn_8004CD70(2, (void *)(fn_1_9FFD8__fzgx_obj_lbl_1_bss_6EAD0 + 16), 0x4a248);
    v0 = fn_1_9FFD8__fzgx_obj_lbl_1_bss_6EAD0;
    ((ADXTHandle **)v0)[0] = t21;
    t22 = fn_8004CD70(2, (void *)((fn_1_9FFD8__fzgx_obj_lbl_1_bss_6EAD0 + 0x50000) - 0x5da8), 0x4a248);
    v1 = fn_1_9FFD8__fzgx_obj_lbl_1_bss_6EAD0;
    ((ADXTHandle **)v1)[1] = t22;
    *(u32 *)((u8 *)fn_1_9FFD8__fzgx_obj_lbl_1_bss_6EAD0 + 8) = 0;
    *(u32 *)((u8 *)fn_1_9FFD8__fzgx_obj_lbl_1_bss_6EAD0 + 12) = 0;
    t23 = OSGetSoundMode();
    if (t23 == 0) {
        fn_1_A2E24(0, 0xa0000900, 0);
        fn_8004B7D4(1);
    } else {
        fn_1_A2E24(0, 0xa0000800, 0);
    }
    fn_80020724();
    AXInitProfile((AXPROFILE *)&fn_1_9FFD8__lbl_1_bss_6EAD0__fzgx_offset_8, 32);
    fn_1_9FFD8__fzgx_obj_lbl_1_bss_6EA98 = 0;
    fn_1_9FFD8__lbl_1_bss_6EAB0 = 1;
}
/* fzgx:end fn_1_9FFD8 */

/* fzgx:begin fn_1_A0214 */
typedef struct fn_1_A0214_SoundEntry {
    u32 unk_0;
    u8 pad_4[0x2C];
    u32 unk_30;
    u32 unk_34;
} fn_1_A0214_SoundEntry;

/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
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
#else
FZGX_OWNER(lbl_1_bss_6EA98);
#define fn_1_A0214__fzgx_obj_lbl_1_bss_6EA98 (*(u32 *)(lbl_1_bss_6EA98__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6EA9C);
#define fn_1_A0214__fzgx_obj_lbl_1_bss_6EA9C (*(u32 (*)[2])(lbl_1_bss_6EA9C__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6EAA4);
#define fn_1_A0214__fzgx_obj_lbl_1_bss_6EAA4 (*(u8 *)(lbl_1_bss_6EAA4__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6EAA5);
#define fn_1_A0214__lbl_1_bss_6EAA5__fzgx_offset_0 (*(u8 *)(lbl_1_bss_6EAA5__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6EAA6);
#define fn_1_A0214__fzgx_obj_lbl_1_bss_6EAA6 (*(u8 *)(lbl_1_bss_6EAA6__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6EAA8);
#define fn_1_A0214__fzgx_obj_lbl_1_bss_6EAA8 (*(u32 (*)[2])(lbl_1_bss_6EAA8__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6EAB0);
#define fn_1_A0214__fzgx_obj_lbl_1_bss_6EAB0 (*(u8 *)(lbl_1_bss_6EAB0__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6EAB4);
#define fn_1_A0214__fzgx_obj_lbl_1_bss_6EAB4 (*(u8 (*)[18])(lbl_1_bss_6EAB4__fzgx_owner + 0x0))
#define fn_1_A0214__fzgx_obj_lbl_1_bss_6EAC6 (*(u8 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x12))
#define fn_1_A0214__lbl_1_bss_6EAC6__fzgx_offset_1 (*(u8 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x13))
#define fn_1_A0214__lbl_1_bss_6EAC6__fzgx_offset_2 (*(u8 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x14))
#define fn_1_A0214__lbl_1_bss_6EAC6__fzgx_offset_3 (*(u8 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x15))
#define fn_1_A0214__lbl_1_bss_6EAC6__fzgx_offset_4 (*(u8 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x16))
#define fn_1_A0214__lbl_1_bss_6EAC6__fzgx_offset_5 (*(u8 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x17))
#define fn_1_A0214__lbl_1_bss_6EAC6__fzgx_offset_6 (*(u8 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x18))
#define fn_1_A0214__lbl_1_bss_6EAC6__fzgx_offset_7 (*(u8 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x19))
#define fn_1_A0214__lbl_1_bss_6EAC6__fzgx_offset_8 (*(u8 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x1A))
#define fn_1_A0214__lbl_1_bss_6EAC6__fzgx_offset_9 (*(u8 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x1B))
#endif
u32 fn_1_A0214__fzgx_obj_lbl_1_bss_6EAD0[2];
fn_1_A0214_SoundEntry fn_1_A0214__lbl_1_bss_6EAD0__fzgx_offset_8[32];
#ifdef __MWERKS__
u8 fn_1_A0214__fzgx_obj_lbl_1_bss_6F1D8;
u32 fn_1_A0214__fzgx_obj_lbl_1_bss_6F1DC;
#else
FZGX_OWNER(lbl_1_bss_6F1D8);
#define fn_1_A0214__fzgx_obj_lbl_1_bss_6F1D8 (*(u8 *)(lbl_1_bss_6F1D8__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F1DC);
#define fn_1_A0214__fzgx_obj_lbl_1_bss_6F1DC (*(u32 *)(lbl_1_bss_6F1DC__fzgx_owner + 0x0))
#endif

#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_1_A0214_fzgx_bss_prime(void) {
    volatile u32 s;  /* fzgx-allow: S2 primer sink */
    s = fn_1_A0214__fzgx_obj_lbl_1_bss_6EA98;
    s = fn_1_A0214__fzgx_obj_lbl_1_bss_6EA9C[0];
    s = fn_1_A0214__fzgx_obj_lbl_1_bss_6EAA4;
    s = fn_1_A0214__lbl_1_bss_6EAA5__fzgx_offset_0;
    s = fn_1_A0214__fzgx_obj_lbl_1_bss_6EAA6;
    s = fn_1_A0214__fzgx_obj_lbl_1_bss_6EAA8[0];
    s = fn_1_A0214__fzgx_obj_lbl_1_bss_6EAB0;
    s = fn_1_A0214__fzgx_obj_lbl_1_bss_6EAB4[0];
    s = fn_1_A0214__fzgx_obj_lbl_1_bss_6EAC6;
    s = fn_1_A0214__lbl_1_bss_6EAC6__fzgx_offset_1;
    s = fn_1_A0214__lbl_1_bss_6EAC6__fzgx_offset_2;
    s = fn_1_A0214__lbl_1_bss_6EAC6__fzgx_offset_3;
    s = fn_1_A0214__lbl_1_bss_6EAC6__fzgx_offset_4;
    s = fn_1_A0214__lbl_1_bss_6EAC6__fzgx_offset_5;
    s = fn_1_A0214__lbl_1_bss_6EAC6__fzgx_offset_6;
    s = fn_1_A0214__lbl_1_bss_6EAC6__fzgx_offset_7;
    s = fn_1_A0214__lbl_1_bss_6EAC6__fzgx_offset_8;
    s = fn_1_A0214__lbl_1_bss_6EAC6__fzgx_offset_9;
    s = fn_1_A0214__fzgx_obj_lbl_1_bss_6EAD0[0];
    s = fn_1_A0214__lbl_1_bss_6EAD0__fzgx_offset_8[0].unk_0;
    s = fn_1_A0214__fzgx_obj_lbl_1_bss_6F1D8;
    s = fn_1_A0214__fzgx_obj_lbl_1_bss_6F1DC;
}
#pragma section code_type ".text"
#endif

void fn_1_A0214(void) {
    u32 i;
    u32 count;

    if (fn_1_A0214__lbl_1_bss_6EAA5__fzgx_offset_0 == 0) {
        fn_1_A266C();
        fn_1_A0214__fzgx_obj_lbl_1_bss_6F1D8 = fn_1_3F1AC() != 0;
        if (fn_1_A0214__fzgx_obj_lbl_1_bss_6EAD0[0] != 0) {
            fn_8004EBF4();
            count = fn_80023638();
            for (i = 0; i < count; i++) {
                fn_1_A0214__fzgx_obj_lbl_1_bss_6F1DC = fn_1_A0214__lbl_1_bss_6EAD0__fzgx_offset_8[i].unk_30;
            }
        }
    }
}
/* fzgx:end fn_1_A0214 */

/* fzgx:begin fn_1_A02F0 */






/* the retail TU's .bss objects this function uses, at their retail offsets, so MWCC addresses them off one
 * section base; the fzgx_pool_gap_ objects span the retail objects in between, which this function does not touch */
#ifdef __MWERKS__
u32 fn_1_A02F0__fzgx_obj_lbl_1_bss_6EA98;
u32 fn_1_A02F0__fzgx_obj_lbl_1_bss_6EA9C;
#else
FZGX_OWNER(lbl_1_bss_6EA98);
#define fn_1_A02F0__fzgx_obj_lbl_1_bss_6EA98 (*(u32 *)(lbl_1_bss_6EA98__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6EA9C);
#define fn_1_A02F0__fzgx_obj_lbl_1_bss_6EA9C (*(u32 *)(lbl_1_bss_6EA9C__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
/* volatile: the wait loop's start tick and flag; the flag is cleared by the fn_1_9FF58 callback (fn_1_A04C4 registers it) */
volatile OSTick fn_1_A02F0__lbl_1_bss_6EA9C__fzgx_offset_4;
volatile u8 fn_1_A02F0__fzgx_obj_lbl_1_bss_6EAA4; /* fzgx-allow: S2 cleared by the fn_1_9FF58 callback */
u8 fn_1_A02F0__fzgx_obj_lbl_1_bss_6EAA5;
#else
FZGX_OWNER(lbl_1_bss_6EA9C);
#define fn_1_A02F0__lbl_1_bss_6EA9C__fzgx_offset_4 (*(volatile OSTick *)(lbl_1_bss_6EA9C__fzgx_owner + 0x4)) /* volatile as in the MWCC definition */
FZGX_OWNER(lbl_1_bss_6EAA4);
#define fn_1_A02F0__fzgx_obj_lbl_1_bss_6EAA4 (*(volatile u8 *)(lbl_1_bss_6EAA4__fzgx_owner + 0x0)) /* volatile as in the MWCC definition */
FZGX_OWNER(lbl_1_bss_6EAA5);
#define fn_1_A02F0__fzgx_obj_lbl_1_bss_6EAA5 (*(u8 *)(lbl_1_bss_6EAA5__fzgx_owner + 0x0))
#endif
u8 fn_1_A02F0__fzgx_pool_gap_6EAA6;
u8 fn_1_A02F0__fzgx_pool_gap_6EAA7;
u8 fn_1_A02F0__fzgx_pool_gap_6EAA8[0x8];
#ifdef __MWERKS__
u8 fn_1_A02F0__fzgx_obj_lbl_1_bss_6EAB0;
#else
FZGX_OWNER(lbl_1_bss_6EAB0);
#define fn_1_A02F0__fzgx_obj_lbl_1_bss_6EAB0 (*(u8 *)(lbl_1_bss_6EAB0__fzgx_owner + 0x0))
#endif
u8 fn_1_A02F0__fzgx_pool_gap_6EAB1;
u8 fn_1_A02F0__fzgx_pool_gap_6EAB2;
u8 fn_1_A02F0__fzgx_pool_gap_6EAB3;
u8 fn_1_A02F0__fzgx_pool_gap_6EAB4[0x10];
u8 fn_1_A02F0__fzgx_pool_gap_6EAC4;
u8 fn_1_A02F0__fzgx_pool_gap_6EAC5;
#ifdef __MWERKS__
u8 fn_1_A02F0__fzgx_obj_lbl_1_bss_6EAC6;
#else
FZGX_OWNER(lbl_1_bss_6EAB4);
#define fn_1_A02F0__fzgx_obj_lbl_1_bss_6EAC6 (*(u8 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x12))
#endif
u8 fn_1_A02F0__fzgx_pool_gap_6EAC7;
void *fn_1_A02F0__lbl_1_bss_6EAC6__fzgx_offset_2;
#ifdef __MWERKS__
u32 fn_1_A02F0__lbl_1_bss_6EAC6__fzgx_offset_6;
#else
FZGX_OWNER(lbl_1_bss_6EAB4);
#define fn_1_A02F0__lbl_1_bss_6EAC6__fzgx_offset_6 (*(u32 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x18))
#endif
void **fn_1_A02F0__fzgx_obj_lbl_1_bss_6EAD0;

#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
static void fn_1_A02F0_fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fn_1_A02F0__fzgx_obj_lbl_1_bss_6EA98;
    s = *(u8 *)&fn_1_A02F0__fzgx_obj_lbl_1_bss_6EA9C;
    s = *(u8 *)&fn_1_A02F0__lbl_1_bss_6EA9C__fzgx_offset_4;
    s = fn_1_A02F0__fzgx_obj_lbl_1_bss_6EAA4;
    s = fn_1_A02F0__fzgx_obj_lbl_1_bss_6EAA5;
    s = *(u8 *)&fn_1_A02F0__fzgx_pool_gap_6EAA6;
    s = *(u8 *)&fn_1_A02F0__fzgx_pool_gap_6EAA7;
    s = *(u8 *)&fn_1_A02F0__fzgx_pool_gap_6EAA8;
    s = fn_1_A02F0__fzgx_obj_lbl_1_bss_6EAB0;
    s = *(u8 *)&fn_1_A02F0__fzgx_pool_gap_6EAB1;
    s = *(u8 *)&fn_1_A02F0__fzgx_pool_gap_6EAB2;
    s = *(u8 *)&fn_1_A02F0__fzgx_pool_gap_6EAB3;
    s = *(u8 *)&fn_1_A02F0__fzgx_pool_gap_6EAB4;
    s = *(u8 *)&fn_1_A02F0__fzgx_pool_gap_6EAC4;
    s = *(u8 *)&fn_1_A02F0__fzgx_pool_gap_6EAC5;
    s = fn_1_A02F0__fzgx_obj_lbl_1_bss_6EAC6;
    s = *(u8 *)&fn_1_A02F0__fzgx_pool_gap_6EAC7;
    s = *(u8 *)&fn_1_A02F0__lbl_1_bss_6EAC6__fzgx_offset_2;
    s = *(u8 *)&fn_1_A02F0__lbl_1_bss_6EAC6__fzgx_offset_6;
    s = *(u8 *)&fn_1_A02F0__fzgx_obj_lbl_1_bss_6EAD0;
}
#pragma section code_type ".text"
#endif

/* Waits for the callback to clear the flag; after 100 ms, clears it, sets 0x6EAA5 and calls fn_1_A04C4. */
static inline void fn_1_A02F0_wait(void) {
    fn_1_A02F0__lbl_1_bss_6EA9C__fzgx_offset_4 = OSGetTick();
    fn_1_A02F0__fzgx_obj_lbl_1_bss_6EAA4 = 1;
    while (fn_1_A02F0__fzgx_obj_lbl_1_bss_6EAA4 != 0) {
        if (OSGetTick() - fn_1_A02F0__lbl_1_bss_6EA9C__fzgx_offset_4 >= OS_TIMER_CLOCK / 1000 * 100) {
            fn_1_A02F0__fzgx_obj_lbl_1_bss_6EAA4 = 0;
            fn_1_A02F0__fzgx_obj_lbl_1_bss_6EAA5 = 1;
            fn_1_A04C4();
        }
    }
}

void fn_1_A02F0(void) {
    if (fn_1_A02F0__fzgx_obj_lbl_1_bss_6EAB0 == 0) {
        return;
    }
    fn_1_A02F0_wait();
    fn_80065D70(0);
    fn_1_4438();
    fn_1_46B4((uptr)lbl_801A6410, (void *)(fn_1_A02F0__lbl_1_bss_6EAC6__fzgx_offset_2), (const char *)(void *)(&lbl_1_data_33F1C), 0x1BF);
    fn_1_446C();
    fn_80067DE4();
    ARFree(&fn_1_A02F0__lbl_1_bss_6EAC6__fzgx_offset_6);
    if (fn_1_A02F0__fzgx_obj_lbl_1_bss_6EAD0 == NULL) {
        return;
    }
    fn_1_4438();
    if (fn_1_A02F0__fzgx_obj_lbl_1_bss_6EAD0[0] != NULL) {
        fn_8004BF0C( (ADXTHandle *)(void *)(fn_1_A02F0__fzgx_obj_lbl_1_bss_6EAD0[0]), -999);
        ADXT_Stop( (ADXTHandle *)(void *)(fn_1_A02F0__fzgx_obj_lbl_1_bss_6EAD0[0]));
        if (fn_1_D357C() == 0) {
            fn_8004CAC8( (ADXTHandle *)(void *)(fn_1_A02F0__fzgx_obj_lbl_1_bss_6EAD0[0]));
        }
    }
    if (fn_1_A02F0__fzgx_obj_lbl_1_bss_6EAD0[1] != NULL) {
        fn_8004BF0C( (ADXTHandle *)(void *)(fn_1_A02F0__fzgx_obj_lbl_1_bss_6EAD0[1]), -999);
        ADXT_Stop( (ADXTHandle *)(void *)(fn_1_A02F0__fzgx_obj_lbl_1_bss_6EAD0[1]));
        if (fn_1_D357C() == 0) {
            fn_8004CAC8( (ADXTHandle *)(void *)(fn_1_A02F0__fzgx_obj_lbl_1_bss_6EAD0[1]));
        }
    }
    fn_1_A02F0__fzgx_obj_lbl_1_bss_6EAD0[0] = NULL;
    fn_1_A02F0__fzgx_obj_lbl_1_bss_6EAD0[1] = NULL;
    ADXT_Finish();
    fn_8004E4DC();
    fn_1_46B4((uptr)lbl_801A6410, (void *)(fn_1_A02F0__fzgx_obj_lbl_1_bss_6EAD0), (const char *)(void *)(&lbl_1_data_33F1C), 0x1DA);
    fn_1_A02F0__fzgx_obj_lbl_1_bss_6EAD0 = NULL;
    fn_1_446C();
    AXARTQuit();
    fn_80025EE0();
    fn_800207B4();
}
/* fzgx:end fn_1_A02F0 */

/* fzgx:begin fn_1_A04AC */
void fn_1_A04AC(u32 arg0, u32 arg1) {
    lbl_1_bss_6F1E0 = 1;
    lbl_1_bss_6F1E1 = 1;
}
/* fzgx:end fn_1_A04AC */

/* fzgx:begin fn_1_A04C4 */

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


void fn_1_A04C4(void) {
    struct fn_1_A04C4_lbl_1_bss_6EA98 *p_lbl_1_bss_6EA98;
    uptr v1;
    uptr v2;
    uptr v3;
    u32 v4;
    ADXTHandle *t15; ADXTHandle *t16; u32 t17;
    p_lbl_1_bss_6EA98 = (struct fn_1_A04C4_lbl_1_bss_6EA98 *)&lbl_1_bss_6EA98;
    p_lbl_1_bss_6EA98->unk_E = 0;
    AXFXSetHooks((AXFXAllocFunc)fn_1_9FE74, fn_1_9FEE8);
    AXRegisterCallback(fn_1_9FF58);
    fn_8004EC34(0);
    fn_8004E59C(0);
    fn_8004BBA4(fn_1_9FF50, 0);
    p_lbl_1_bss_6EA98->unk_1C = 0;
    p_lbl_1_bss_6EA98->unk_20 = 0;
    p_lbl_1_bss_6EA98->unk_24 = lbl_1_rodata_42E0;
    p_lbl_1_bss_6EA98->unk_28 = lbl_1_rodata_42E0;
    p_lbl_1_bss_6EA98->unk_2C = 255;
    p_lbl_1_bss_6EA98->unk_2D = 0;
    fn_80008BEC((void *)p_lbl_1_bss_6EA98->unk_30, 0, (0x30000 + -32768));
    fn_800658A8(fn_1_A04AC);
    fn_8006589C(fn_1_9FF54);
    fn_1_44A4();
    fn_80065890();
    ADXT_Stop(*(ADXTHandle **)(p_lbl_1_bss_6EA98->unk_38));
    fn_8004CAC8(*(ADXTHandle **)(p_lbl_1_bss_6EA98->unk_38));
    ADXT_Stop(((ADXTHandle **)p_lbl_1_bss_6EA98->unk_38)[1]);
    fn_8004CAC8(((ADXTHandle **)p_lbl_1_bss_6EA98->unk_38)[1]);
    fn_80008BEC((void *)p_lbl_1_bss_6EA98->unk_38, 0, (0x90000 + 29856));
    t15 = fn_8004CD70(2, (void *)(p_lbl_1_bss_6EA98->unk_38 + 16), (0x50000 - 23992));
    v1 = p_lbl_1_bss_6EA98->unk_38;
    ((ADXTHandle **)v1)[0] = t15;
    t16 = fn_8004CD70(2, (void *)((p_lbl_1_bss_6EA98->unk_38 + 0x50000) - 23976), (0x50000 - 23992));
    v2 = p_lbl_1_bss_6EA98->unk_38;
    ((ADXTHandle **)v2)[1] = t16;
    *(u32 *)((u8 *)p_lbl_1_bss_6EA98->unk_38 + 8) = 0;
    v3 = p_lbl_1_bss_6EA98->unk_38;
    *(u32 *)((u8 *)v3 + 12) = 0;
    t17 = OSGetSoundMode();
    v4 = t17;
    if (t17 == 0) {
    v4 = 0;
    fn_1_A2E24(v4, (0xA0000000 + 2304), 0);
    v4 = 1;
    fn_8004B7D4(v4);
    } else {
    v4 = 0;
    fn_1_A2E24(v4, (0xA0000000 + 2048), 0);
    }
    p_lbl_1_bss_6EA98->unk_18 = 1;
    p_lbl_1_bss_6EA98->unk_D = 0;
}
/* fzgx:end fn_1_A04C4 */

/* fzgx:begin fn_1_A0680 */





typedef struct {
    u8 unk_0;
    u8 unk_1;
    u8 unk_2;
    u8 pad_3[0x11];
} fn_1_A0680_Voice;

typedef struct {
    ADXTHandle *unk_0;
    ADXTHandle *unk_4;
    u8 pad_8[0x10 - 2 * sizeof(ADXTHandle *)];
    u8 unk_10[0x4A248];
    u8 unk_4A258[0x4A248];
} fn_1_A0680_Players;


static inline void fn_1_A0680_send(s32 channel, uptr command, s32 value) {
    fn_1_A2DF4(channel, command, value);
}

/* the retail TU's .bss objects this function uses, at their retail offsets, so MWCC addresses them off one
 * section base; the fzgx_pool_gap_ objects span the retail objects in between, which this function does not touch */
#ifdef __MWERKS__
u32 fn_1_A0680__fzgx_obj_lbl_1_bss_6EA98;
u32 fn_1_A0680__fzgx_obj_lbl_1_bss_6EA9C;
#else
FZGX_OWNER(lbl_1_bss_6EA98);
#define fn_1_A0680__fzgx_obj_lbl_1_bss_6EA98 (*(u32 *)(lbl_1_bss_6EA98__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6EA9C);
#define fn_1_A0680__fzgx_obj_lbl_1_bss_6EA9C (*(u32 *)(lbl_1_bss_6EA9C__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
/* volatile: the wait loop's start tick and flag; the flag is cleared by the fn_1_9FF58 callback (fn_1_A04C4 registers it) */
volatile OSTick fn_1_A0680__lbl_1_bss_6EA9C__fzgx_offset_4;
volatile u8 fn_1_A0680__fzgx_obj_lbl_1_bss_6EAA4; /* fzgx-allow: S2 cleared by the fn_1_9FF58 callback */
u8 fn_1_A0680__fzgx_obj_lbl_1_bss_6EAA5;
u8 fn_1_A0680__fzgx_obj_lbl_1_bss_6EAA6;
#else
FZGX_OWNER(lbl_1_bss_6EA9C);
#define fn_1_A0680__lbl_1_bss_6EA9C__fzgx_offset_4 (*(volatile OSTick *)(lbl_1_bss_6EA9C__fzgx_owner + 0x4)) /* volatile as in the MWCC definition */
FZGX_OWNER(lbl_1_bss_6EAA4);
#define fn_1_A0680__fzgx_obj_lbl_1_bss_6EAA4 (*(volatile u8 *)(lbl_1_bss_6EAA4__fzgx_owner + 0x0)) /* volatile as in the MWCC definition */
FZGX_OWNER(lbl_1_bss_6EAA5);
#define fn_1_A0680__fzgx_obj_lbl_1_bss_6EAA5 (*(u8 *)(lbl_1_bss_6EAA5__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6EAA6);
#define fn_1_A0680__fzgx_obj_lbl_1_bss_6EAA6 (*(u8 *)(lbl_1_bss_6EAA6__fzgx_owner + 0x0))
#endif
u8 fn_1_A0680__fzgx_pool_gap_6EAA7;
u8 fn_1_A0680__fzgx_pool_gap_6EAA8[0xC];
#ifdef __MWERKS__
u32 fn_1_A0680__fzgx_obj_lbl_1_bss_6EAB4;
#else
FZGX_OWNER(lbl_1_bss_6EAB4);
#define fn_1_A0680__fzgx_obj_lbl_1_bss_6EAB4 (*(u32 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x0))
#endif
u8 fn_1_A0680__fzgx_pool_gap_6EAB8[0xC];
#ifdef __MWERKS__
u8 fn_1_A0680__lbl_1_bss_6EAB4__fzgx_offset_10;
#else
FZGX_OWNER(lbl_1_bss_6EAB4);
#define fn_1_A0680__lbl_1_bss_6EAB4__fzgx_offset_10 (*(u8 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x10))
#endif
u8 fn_1_A0680__fzgx_pool_gap_6EAC5;
#ifdef __MWERKS__
u8 fn_1_A0680__fzgx_obj_lbl_1_bss_6EAC6;
#else
FZGX_OWNER(lbl_1_bss_6EAB4);
#define fn_1_A0680__fzgx_obj_lbl_1_bss_6EAC6 (*(u8 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x12))
#endif
u8 fn_1_A0680__fzgx_pool_gap_6EAC7;
u8 fn_1_A0680__fzgx_pool_gap_6EAC8[0x8];
fn_1_A0680_Players *fn_1_A0680__fzgx_obj_lbl_1_bss_6EAD0;
u32 fn_1_A0680__lbl_1_bss_6EAD0__fzgx_offset_4;
u8 fn_1_A0680__lbl_1_bss_6EAD0__fzgx_offset_8[0x700];
u8 fn_1_A0680__fzgx_pool_gap_6F1D8[0xC];
#ifdef __MWERKS__
fn_1_A0680_Voice fn_1_A0680__fzgx_obj_lbl_1_bss_6F1E4[4];
u8 fn_1_A0680__lbl_1_bss_6F1E4__fzgx_offset_50[4];
u8 fn_1_A0680__lbl_1_bss_6F1E4__fzgx_offset_54;
u8 fn_1_A0680__fzgx_obj_lbl_1_bss_6F239;
#else
FZGX_OWNER(lbl_1_bss_6F1E4);
#define fn_1_A0680__fzgx_obj_lbl_1_bss_6F1E4 (*(fn_1_A0680_Voice (*)[4])(lbl_1_bss_6F1E4__fzgx_owner + 0x0))
#define fn_1_A0680__lbl_1_bss_6F1E4__fzgx_offset_50 (*(u8 (*)[4])(lbl_1_bss_6F1E4__fzgx_owner + 0x50))
#define fn_1_A0680__lbl_1_bss_6F1E4__fzgx_offset_54 (*(u8 *)(lbl_1_bss_6F1E4__fzgx_owner + 0x54))
FZGX_OWNER(lbl_1_bss_6F239);
#define fn_1_A0680__fzgx_obj_lbl_1_bss_6F239 (*(u8 *)(lbl_1_bss_6F239__fzgx_owner + 0x0))
#endif
u8 fn_1_A0680__fzgx_pool_gap_6F23A;
u8 fn_1_A0680__fzgx_pool_gap_6F23B;
#ifdef __MWERKS__
u32 fn_1_A0680__fzgx_obj_lbl_1_bss_6F23C;
u8 fn_1_A0680__lbl_1_bss_6F23C__fzgx_offset_4;
u8 fn_1_A0680__lbl_1_bss_6F23C__fzgx_offset_5;
u8 fn_1_A0680__lbl_1_bss_6F23C__fzgx_offset_6;
u8 fn_1_A0680__fzgx_obj_lbl_1_bss_6F243;
u8 fn_1_A0680__fzgx_obj_lbl_1_bss_6F244;
u8 fn_1_A0680__lbl_1_bss_6F244__fzgx_offset_1;
#else
FZGX_OWNER(lbl_1_bss_6F23C);
#define fn_1_A0680__fzgx_obj_lbl_1_bss_6F23C (*(u32 *)(lbl_1_bss_6F23C__fzgx_owner + 0x0))
#define fn_1_A0680__lbl_1_bss_6F23C__fzgx_offset_4 (*(u8 *)(lbl_1_bss_6F23C__fzgx_owner + 0x4))
#define fn_1_A0680__lbl_1_bss_6F23C__fzgx_offset_5 (*(u8 *)(lbl_1_bss_6F23C__fzgx_owner + 0x5))
#define fn_1_A0680__lbl_1_bss_6F23C__fzgx_offset_6 (*(u8 *)(lbl_1_bss_6F23C__fzgx_owner + 0x6))
FZGX_OWNER(lbl_1_bss_6F243);
#define fn_1_A0680__fzgx_obj_lbl_1_bss_6F243 (*(u8 *)(lbl_1_bss_6F243__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F244);
#define fn_1_A0680__fzgx_obj_lbl_1_bss_6F244 (*(u8 *)(lbl_1_bss_6F244__fzgx_owner + 0x0))
#define fn_1_A0680__lbl_1_bss_6F244__fzgx_offset_1 (*(u8 *)(lbl_1_bss_6F244__fzgx_owner + 0x1))
#endif
u8 fn_1_A0680__fzgx_pool_gap_6F246;
u8 fn_1_A0680__fzgx_pool_gap_6F247;
#ifdef __MWERKS__
u8 fn_1_A0680__lbl_1_bss_6F244__fzgx_offset_4[4];
#else
FZGX_OWNER(lbl_1_bss_6F244);
#define fn_1_A0680__lbl_1_bss_6F244__fzgx_offset_4 (*(u8 (*)[4])(lbl_1_bss_6F244__fzgx_owner + 0x4))
#endif

#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
static void fn_1_A0680_fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fn_1_A0680__fzgx_obj_lbl_1_bss_6EA98;
    s = *(u8 *)&fn_1_A0680__fzgx_obj_lbl_1_bss_6EA9C;
    s = *(u8 *)&fn_1_A0680__lbl_1_bss_6EA9C__fzgx_offset_4;
    s = fn_1_A0680__fzgx_obj_lbl_1_bss_6EAA4;
    s = fn_1_A0680__fzgx_obj_lbl_1_bss_6EAA5;
    s = fn_1_A0680__fzgx_obj_lbl_1_bss_6EAA6;
    s = *(u8 *)&fn_1_A0680__fzgx_pool_gap_6EAA7;
    s = *(u8 *)&fn_1_A0680__fzgx_pool_gap_6EAA8;
    s = *(u8 *)&fn_1_A0680__fzgx_obj_lbl_1_bss_6EAB4;
    s = *(u8 *)&fn_1_A0680__fzgx_pool_gap_6EAB8;
    s = fn_1_A0680__lbl_1_bss_6EAB4__fzgx_offset_10;
    s = *(u8 *)&fn_1_A0680__fzgx_pool_gap_6EAC5;
    s = fn_1_A0680__fzgx_obj_lbl_1_bss_6EAC6;
    s = *(u8 *)&fn_1_A0680__fzgx_pool_gap_6EAC7;
    s = *(u8 *)&fn_1_A0680__fzgx_pool_gap_6EAC8;
    s = *(u8 *)&fn_1_A0680__fzgx_obj_lbl_1_bss_6EAD0;
    s = *(u8 *)&fn_1_A0680__lbl_1_bss_6EAD0__fzgx_offset_4;
    s = *(u8 *)&fn_1_A0680__lbl_1_bss_6EAD0__fzgx_offset_8;
    s = *(u8 *)&fn_1_A0680__fzgx_pool_gap_6F1D8;
    s = *(u8 *)&fn_1_A0680__fzgx_obj_lbl_1_bss_6F1E4;
    s = *(u8 *)&fn_1_A0680__lbl_1_bss_6F1E4__fzgx_offset_50;
    s = fn_1_A0680__lbl_1_bss_6F1E4__fzgx_offset_54;
    s = fn_1_A0680__fzgx_obj_lbl_1_bss_6F239;
    s = *(u8 *)&fn_1_A0680__fzgx_pool_gap_6F23A;
    s = *(u8 *)&fn_1_A0680__fzgx_pool_gap_6F23B;
    s = *(u8 *)&fn_1_A0680__fzgx_obj_lbl_1_bss_6F23C;
    s = fn_1_A0680__lbl_1_bss_6F23C__fzgx_offset_4;
    s = fn_1_A0680__lbl_1_bss_6F23C__fzgx_offset_5;
    s = fn_1_A0680__lbl_1_bss_6F23C__fzgx_offset_6;
    s = fn_1_A0680__fzgx_obj_lbl_1_bss_6F243;
    s = fn_1_A0680__fzgx_obj_lbl_1_bss_6F244;
    s = fn_1_A0680__lbl_1_bss_6F244__fzgx_offset_1;
    s = *(u8 *)&fn_1_A0680__fzgx_pool_gap_6F246;
    s = *(u8 *)&fn_1_A0680__fzgx_pool_gap_6F247;
    s = *(u8 *)&fn_1_A0680__lbl_1_bss_6F244__fzgx_offset_4;
}
#pragma section code_type ".text"
#endif

/* Waits for the callback to clear the flag; after 100 ms, clears it, sets 0x6EAA5 and calls fn_1_A04C4. */
static inline void fn_1_A0680_wait(void) {
    fn_1_A0680__lbl_1_bss_6EA9C__fzgx_offset_4 = OSGetTick();
    fn_1_A0680__fzgx_obj_lbl_1_bss_6EAA4 = 1;
    while (fn_1_A0680__fzgx_obj_lbl_1_bss_6EAA4 != 0) {
        if (OSGetTick() - fn_1_A0680__lbl_1_bss_6EA9C__fzgx_offset_4 >= OS_TIMER_CLOCK / 1000 * 100) {
            fn_1_A0680__fzgx_obj_lbl_1_bss_6EAA4 = 0;
            fn_1_A0680__fzgx_obj_lbl_1_bss_6EAA5 = 1;
            fn_1_A04C4();
        }
    }
}

/* Unless 0x6EAA5 is set: waits around fn_1_A0D7C, creates the two ADX players if missing, clears the voice
 * tables and sends the sound system its start-up commands. */
void fn_1_A0680(void) {
    s32 i;

    if (fn_1_A0680__fzgx_obj_lbl_1_bss_6EAA5 != 0) {
        return;
    }
    fn_1_A0680_wait();
    fn_1_A0D7C();
    fn_1_A0680_wait();

    if (fn_1_A0680__fzgx_obj_lbl_1_bss_6EAD0 != NULL) {
        if (fn_1_A0680__fzgx_obj_lbl_1_bss_6EAD0->unk_0 == 0) {
            fn_1_A0680__fzgx_obj_lbl_1_bss_6EAD0->unk_0 =
                fn_8004CD70(2, (void *)(fn_1_A0680__fzgx_obj_lbl_1_bss_6EAD0->unk_10), sizeof(fn_1_A0680__fzgx_obj_lbl_1_bss_6EAD0->unk_10));
        }
        if (fn_1_A0680__fzgx_obj_lbl_1_bss_6EAD0->unk_4 == 0) {
            fn_1_A0680__fzgx_obj_lbl_1_bss_6EAD0->unk_4 =
                fn_8004CD70(2, (void *)(fn_1_A0680__fzgx_obj_lbl_1_bss_6EAD0->unk_4A258), sizeof(fn_1_A0680__fzgx_obj_lbl_1_bss_6EAD0->unk_4A258));
        }
    }

    fn_1_A0680__fzgx_obj_lbl_1_bss_6EAC6 = 1;
    fn_1_A0680__fzgx_obj_lbl_1_bss_6EAA6 = 1;
    fn_80008BEC(fn_1_A0680__fzgx_obj_lbl_1_bss_6F1E4, 0, sizeof(fn_1_A0680__fzgx_obj_lbl_1_bss_6F1E4));
    for (i = 0; i < 4; i++) {
        fn_1_A0680__fzgx_obj_lbl_1_bss_6F1E4[i].unk_1 = 0xFF;
        fn_1_A0680__fzgx_obj_lbl_1_bss_6F1E4[i].unk_2 = 0;
        fn_1_A0680__lbl_1_bss_6F1E4__fzgx_offset_50[i] = 0;
    }
    fn_80008BEC(fn_1_A0680__lbl_1_bss_6EAD0__fzgx_offset_8, 0, sizeof(fn_1_A0680__lbl_1_bss_6EAD0__fzgx_offset_8));
    fn_1_A0680__fzgx_obj_lbl_1_bss_6EAB4 = 0;
    fn_1_A0680__lbl_1_bss_6F1E4__fzgx_offset_54 = 0;
    fn_1_A0680__fzgx_obj_lbl_1_bss_6F239 = 0;
    fn_1_A0680__fzgx_obj_lbl_1_bss_6F23C = 0;
    fn_1_A0680__lbl_1_bss_6EAB4__fzgx_offset_10 = 0xFF;
    fn_1_A0680__lbl_1_bss_6F23C__fzgx_offset_4 = 0;
    fn_1_A0680__lbl_1_bss_6F23C__fzgx_offset_5 = 0;
    fn_1_A0680__lbl_1_bss_6F23C__fzgx_offset_6 = 0;
    fn_1_A0680__fzgx_obj_lbl_1_bss_6F243 = 0;
    fn_1_A0680__fzgx_obj_lbl_1_bss_6F244 = 1;
    if (fn_1_A0680__lbl_1_bss_6F244__fzgx_offset_1 != 0) {
        fn_1_A2E24(0x10, 0xA0010000, 0);
    } else {
        fn_1_A2E24(0x10, 0xA0010000, 0x7F);
    }
    fn_1_A2E24(0x10, 0xA0100000, 0x7F);
    fn_1_A0680_send(0x10, 0xA5100000, 0);
    fn_1_A0680_send(0, 0xA6000000, 0);
    fn_1_A0680_send(1, 0xA6000000, 0);
    fn_1_A0680_send(2, 0xA6000000, 0);
    fn_1_A0680_send(3, 0xA6000000, 0);
    fn_1_A0680_send(6, 0xA6000000, 0);
    fn_1_A0680_send(7, 0xA6000000, 0);
    fn_1_A0680_send(5, 0xA6000000, 0);
    fn_1_A0680_send(4, 0xA6000000, 0);
    for (i = 0; i < 4; i++) {
        fn_1_A0680__lbl_1_bss_6F244__fzgx_offset_4[i] = 9;
    }
}
/* fzgx:end fn_1_A0680 */

/* fzgx:begin fn_1_A0978 */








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
} fn_1_A0978_SoundSlot;


/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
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
#else
FZGX_OWNER(lbl_1_bss_6EA98);
#define fn_1_A0978__fzgx_obj_lbl_1_bss_6EA98 (*(u32 *)(lbl_1_bss_6EA98__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6EA9C);
#define fn_1_A0978__fzgx_obj_lbl_1_bss_6EA9C (*(u32 *)(lbl_1_bss_6EA9C__fzgx_owner + 0x0))
#define fn_1_A0978__lbl_1_bss_6EA9C__fzgx_offset_4 (*(u32 *)(lbl_1_bss_6EA9C__fzgx_owner + 0x4))
FZGX_OWNER(lbl_1_bss_6EAA4);
#define fn_1_A0978__fzgx_obj_lbl_1_bss_6EAA4 (*(u8 *)(lbl_1_bss_6EAA4__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6EAA5);
#define fn_1_A0978__lbl_1_bss_6EAA5__fzgx_offset_0 (*(u8 *)(lbl_1_bss_6EAA5__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6EAA6);
#define fn_1_A0978__fzgx_obj_lbl_1_bss_6EAA6 (*(u8 *)(lbl_1_bss_6EAA6__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6EAA8);
#define fn_1_A0978__fzgx_obj_lbl_1_bss_6EAA8 (*(u32 (*)[2])(lbl_1_bss_6EAA8__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6EAB0);
#define fn_1_A0978__fzgx_obj_lbl_1_bss_6EAB0 (*(u8 *)(lbl_1_bss_6EAB0__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6EAB4);
#define fn_1_A0978__fzgx_obj_lbl_1_bss_6EAB4 (*(u32 (*)[4])(lbl_1_bss_6EAB4__fzgx_owner + 0x0))
#define fn_1_A0978__lbl_1_bss_6EAB4__fzgx_offset_10 (*(u8 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x10))
#define fn_1_A0978__lbl_1_bss_6EAB4__fzgx_offset_11 (*(u8 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x11))
#define fn_1_A0978__fzgx_obj_lbl_1_bss_6EAC6 (*(u8 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x12))
#define fn_1_A0978__lbl_1_bss_6EAC6__fzgx_offset_1 (*(u8 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x13))
#define fn_1_A0978__lbl_1_bss_6EAC6__fzgx_offset_2 (*(u8 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x14))
#define fn_1_A0978__lbl_1_bss_6EAC6__fzgx_offset_3 (*(u8 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x15))
#define fn_1_A0978__lbl_1_bss_6EAC6__fzgx_offset_4 (*(u8 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x16))
#define fn_1_A0978__lbl_1_bss_6EAC6__fzgx_offset_5 (*(u8 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x17))
#define fn_1_A0978__lbl_1_bss_6EAC6__fzgx_offset_6 (*(u8 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x18))
#define fn_1_A0978__lbl_1_bss_6EAC6__fzgx_offset_7 (*(u8 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x19))
#define fn_1_A0978__lbl_1_bss_6EAC6__fzgx_offset_8 (*(u8 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x1A))
#define fn_1_A0978__lbl_1_bss_6EAC6__fzgx_offset_9 (*(u8 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x1B))
#endif
u32 fn_1_A0978__fzgx_obj_lbl_1_bss_6EAD0[2];
fn_1_A0978_SoundEntry fn_1_A0978__lbl_1_bss_6EAD0__fzgx_offset_8[32];
#ifdef __MWERKS__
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
FZGX_OWNER(lbl_1_bss_6F1D8);
#define fn_1_A0978__fzgx_obj_lbl_1_bss_6F1D8 (*(u8 *)(lbl_1_bss_6F1D8__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F1DC);
#define fn_1_A0978__fzgx_obj_lbl_1_bss_6F1DC (*(u32 *)(lbl_1_bss_6F1DC__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F1E0);
#define fn_1_A0978__fzgx_obj_lbl_1_bss_6F1E0 (*(u8 *)(lbl_1_bss_6F1E0__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F1E1);
#define fn_1_A0978__fzgx_obj_lbl_1_bss_6F1E1 (*(u8 *)(lbl_1_bss_6F1E1__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F1E4);
#define fn_1_A0978__fzgx_obj_lbl_1_bss_6F1E4 (*(fn_1_A0978_SoundSlot (*)[4])(lbl_1_bss_6F1E4__fzgx_owner + 0x0))
#define fn_1_A0978__lbl_1_bss_6F1E4__fzgx_offset_50 (*(u8 (*)[4])(lbl_1_bss_6F1E4__fzgx_owner + 0x50))
#define fn_1_A0978__lbl_1_bss_6F1E4__fzgx_offset_54 (*(u8 *)(lbl_1_bss_6F1E4__fzgx_owner + 0x54))
FZGX_OWNER(lbl_1_bss_6F239);
#define fn_1_A0978__fzgx_obj_lbl_1_bss_6F239 (*(u8 *)(lbl_1_bss_6F239__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F23C);
#define fn_1_A0978__fzgx_obj_lbl_1_bss_6F23C (*(u32 *)(lbl_1_bss_6F23C__fzgx_owner + 0x0))
#define fn_1_A0978__lbl_1_bss_6F23C__fzgx_offset_4 (*(u8 *)(lbl_1_bss_6F23C__fzgx_owner + 0x4))
#define fn_1_A0978__lbl_1_bss_6F23C__fzgx_offset_5 (*(u8 *)(lbl_1_bss_6F23C__fzgx_owner + 0x5))
#define fn_1_A0978__lbl_1_bss_6F23C__fzgx_offset_6 (*(u8 *)(lbl_1_bss_6F23C__fzgx_owner + 0x6))
FZGX_OWNER(lbl_1_bss_6F243);
#define fn_1_A0978__fzgx_obj_lbl_1_bss_6F243 (*(u8 *)(lbl_1_bss_6F243__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F244);
#define fn_1_A0978__fzgx_obj_lbl_1_bss_6F244 (*(u8 *)(lbl_1_bss_6F244__fzgx_owner + 0x0))
#define fn_1_A0978__lbl_1_bss_6F244__fzgx_offset_1 (*(u8 *)(lbl_1_bss_6F244__fzgx_owner + 0x1))
#define fn_1_A0978__lbl_1_bss_6F244__fzgx_offset_2 (*(u8 *)(lbl_1_bss_6F244__fzgx_owner + 0x2))
#define fn_1_A0978__lbl_1_bss_6F244__fzgx_offset_3 (*(u8 *)(lbl_1_bss_6F244__fzgx_owner + 0x3))
#define fn_1_A0978__lbl_1_bss_6F244__fzgx_offset_4 (*(u8 (*)[4])(lbl_1_bss_6F244__fzgx_owner + 0x4))
#define fn_1_A0978__lbl_1_bss_6F244__fzgx_offset_8 (*(SoundPair (*)[30])(lbl_1_bss_6F244__fzgx_owner + 0x8))
#define fn_1_A0978__lbl_1_bss_6F244__fzgx_offset_44 (*(SoundPair (*)[30])(lbl_1_bss_6F244__fzgx_owner + 0x44))
FZGX_OWNER(lbl_1_bss_6F2C4);
#define fn_1_A0978__fzgx_obj_lbl_1_bss_6F2C4 (*(s8 *)(lbl_1_bss_6F2C4__fzgx_owner + 0x0))
#endif

#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_1_A0978_fzgx_bss_prime(void) {
    volatile u32 s;  /* fzgx-allow: S2 primer sink */
    s = fn_1_A0978__fzgx_obj_lbl_1_bss_6EA98;
    s = fn_1_A0978__fzgx_obj_lbl_1_bss_6EA9C;
    s = fn_1_A0978__lbl_1_bss_6EA9C__fzgx_offset_4;
    s = fn_1_A0978__fzgx_obj_lbl_1_bss_6EAA4;
    s = fn_1_A0978__lbl_1_bss_6EAA5__fzgx_offset_0;
    s = fn_1_A0978__fzgx_obj_lbl_1_bss_6EAA6;
    s = fn_1_A0978__fzgx_obj_lbl_1_bss_6EAA8[0];
    s = fn_1_A0978__fzgx_obj_lbl_1_bss_6EAB0;
    s = fn_1_A0978__fzgx_obj_lbl_1_bss_6EAB4[0];
    s = fn_1_A0978__lbl_1_bss_6EAB4__fzgx_offset_10;
    s = fn_1_A0978__lbl_1_bss_6EAB4__fzgx_offset_11;
    s = fn_1_A0978__fzgx_obj_lbl_1_bss_6EAC6;
    s = fn_1_A0978__lbl_1_bss_6EAC6__fzgx_offset_1;
    s = fn_1_A0978__lbl_1_bss_6EAC6__fzgx_offset_2;
    s = fn_1_A0978__lbl_1_bss_6EAC6__fzgx_offset_3;
    s = fn_1_A0978__lbl_1_bss_6EAC6__fzgx_offset_4;
    s = fn_1_A0978__lbl_1_bss_6EAC6__fzgx_offset_5;
    s = fn_1_A0978__lbl_1_bss_6EAC6__fzgx_offset_6;
    s = fn_1_A0978__lbl_1_bss_6EAC6__fzgx_offset_7;
    s = fn_1_A0978__lbl_1_bss_6EAC6__fzgx_offset_8;
    s = fn_1_A0978__lbl_1_bss_6EAC6__fzgx_offset_9;
    s = fn_1_A0978__fzgx_obj_lbl_1_bss_6EAD0[0];
    s = fn_1_A0978__lbl_1_bss_6EAD0__fzgx_offset_8[0].unk_0;
    s = fn_1_A0978__fzgx_obj_lbl_1_bss_6F1D8;
    s = fn_1_A0978__fzgx_obj_lbl_1_bss_6F1DC;
    s = fn_1_A0978__fzgx_obj_lbl_1_bss_6F1E0;
    s = fn_1_A0978__fzgx_obj_lbl_1_bss_6F1E1;
    s = fn_1_A0978__fzgx_obj_lbl_1_bss_6F1E4[0].unk_0;
    s = fn_1_A0978__lbl_1_bss_6F1E4__fzgx_offset_50[0];
    s = fn_1_A0978__lbl_1_bss_6F1E4__fzgx_offset_54;
    s = fn_1_A0978__fzgx_obj_lbl_1_bss_6F239;
    s = fn_1_A0978__fzgx_obj_lbl_1_bss_6F23C;
    s = fn_1_A0978__lbl_1_bss_6F23C__fzgx_offset_4;
    s = fn_1_A0978__lbl_1_bss_6F23C__fzgx_offset_5;
    s = fn_1_A0978__lbl_1_bss_6F23C__fzgx_offset_6;
    s = fn_1_A0978__fzgx_obj_lbl_1_bss_6F243;
    s = fn_1_A0978__fzgx_obj_lbl_1_bss_6F244;
    s = fn_1_A0978__lbl_1_bss_6F244__fzgx_offset_1;
    s = fn_1_A0978__lbl_1_bss_6F244__fzgx_offset_2;
    s = fn_1_A0978__lbl_1_bss_6F244__fzgx_offset_3;
    s = fn_1_A0978__lbl_1_bss_6F244__fzgx_offset_4[0];
    s = fn_1_A0978__lbl_1_bss_6F244__fzgx_offset_8[0].a;
    s = fn_1_A0978__lbl_1_bss_6F244__fzgx_offset_44[0].a;
    s = fn_1_A0978__fzgx_obj_lbl_1_bss_6F2C4;
}
#pragma section code_type ".text"
#endif


void fn_1_A0978(void) {
    fn_1_A0978_SoundSlot *slot;
    s32 i;
    s32 id;
    u32 flags;

    if (fn_1_3F864() == 0 || fn_1_A0978__lbl_1_bss_6EAA5__fzgx_offset_0 != 0) {
        return;
    }
    fn_1_A3A1C();
    fn_1_A31E4();
    slot = fn_1_A0978__fzgx_obj_lbl_1_bss_6F1E4;
    for (i = 0; i < fn_1_A0978__fzgx_obj_lbl_1_bss_6F2C4; slot++, i++) {
        id = slot->unk_1;
        flags = fn_1_864E8(id);
        if (!(flags & 0x800000)) {
            s8 *count;
            SoundPair *pair;
            pair = &fn_1_A0978__lbl_1_bss_6F244__fzgx_offset_8[id];
            count = &pair->b;
            (*count)++;
            if (*count > 10) {
                pair->a = 0;
                *count = 10;
            }
        }
        if (!(flags & 0x2000000)) {
            s8 *count;
            SoundPair *pair;
            pair = &fn_1_A0978__lbl_1_bss_6F244__fzgx_offset_44[id];
            count = &pair->b;
            (*count)++;
            if (*count > 30) {
                pair->a = 0;
                *count = 30;
            }
        }
    }
    fn_1_A54FC();
    fn_1_A5590();
    fn_1_A24CC();
}
/* fzgx:end fn_1_A0978 */

/* fzgx:begin fn_1_A0AA4 */






static inline void fn_1_A0AA4_send(s32 channel, uptr command, s32 value) {
    fn_1_A2DF4(channel, command, value);
}

/* the retail TU's .bss objects this function uses, at their retail offsets, so MWCC addresses them off one
 * section base; the fzgx_pool_gap_ objects span the retail objects in between, which this function does not touch */
#ifdef __MWERKS__
u32 fn_1_A0AA4__fzgx_obj_lbl_1_bss_6EA98;
u32 fn_1_A0AA4__fzgx_obj_lbl_1_bss_6EA9C;
#else
FZGX_OWNER(lbl_1_bss_6EA98);
#define fn_1_A0AA4__fzgx_obj_lbl_1_bss_6EA98 (*(u32 *)(lbl_1_bss_6EA98__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6EA9C);
#define fn_1_A0AA4__fzgx_obj_lbl_1_bss_6EA9C (*(u32 *)(lbl_1_bss_6EA9C__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
/* volatile: the wait loop's start tick and flag; the flag is cleared by the fn_1_9FF58 callback (fn_1_A04C4 registers it) */
volatile OSTick fn_1_A0AA4__lbl_1_bss_6EA9C__fzgx_offset_4;
volatile u8 fn_1_A0AA4__fzgx_obj_lbl_1_bss_6EAA4; /* fzgx-allow: S2 cleared by the fn_1_9FF58 callback */
u8 fn_1_A0AA4__fzgx_obj_lbl_1_bss_6EAA5;
#else
FZGX_OWNER(lbl_1_bss_6EA9C);
#define fn_1_A0AA4__lbl_1_bss_6EA9C__fzgx_offset_4 (*(volatile OSTick *)(lbl_1_bss_6EA9C__fzgx_owner + 0x4)) /* volatile as in the MWCC definition */
FZGX_OWNER(lbl_1_bss_6EAA4);
#define fn_1_A0AA4__fzgx_obj_lbl_1_bss_6EAA4 (*(volatile u8 *)(lbl_1_bss_6EAA4__fzgx_owner + 0x0)) /* volatile as in the MWCC definition */
FZGX_OWNER(lbl_1_bss_6EAA5);
#define fn_1_A0AA4__fzgx_obj_lbl_1_bss_6EAA5 (*(u8 *)(lbl_1_bss_6EAA5__fzgx_owner + 0x0))
#endif
u8 fn_1_A0AA4__fzgx_pool_gap_6EAA6;
u8 fn_1_A0AA4__fzgx_pool_gap_6EAA7;
u8 fn_1_A0AA4__fzgx_pool_gap_6EAA8[0x1C];
u8 fn_1_A0AA4__fzgx_pool_gap_6EAC4;
u8 fn_1_A0AA4__fzgx_pool_gap_6EAC5;
#ifdef __MWERKS__
u8 fn_1_A0AA4__fzgx_obj_lbl_1_bss_6EAC6;
#else
FZGX_OWNER(lbl_1_bss_6EAB4);
#define fn_1_A0AA4__fzgx_obj_lbl_1_bss_6EAC6 (*(u8 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x12))
#endif
u8 fn_1_A0AA4__fzgx_pool_gap_6EAC7;
u8 fn_1_A0AA4__fzgx_pool_gap_6EAC8[0x8];
void **fn_1_A0AA4__fzgx_obj_lbl_1_bss_6EAD0;

#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
static void fn_1_A0AA4_fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fn_1_A0AA4__fzgx_obj_lbl_1_bss_6EA98;
    s = *(u8 *)&fn_1_A0AA4__fzgx_obj_lbl_1_bss_6EA9C;
    s = *(u8 *)&fn_1_A0AA4__lbl_1_bss_6EA9C__fzgx_offset_4;
    s = fn_1_A0AA4__fzgx_obj_lbl_1_bss_6EAA4;
    s = fn_1_A0AA4__fzgx_obj_lbl_1_bss_6EAA5;
    s = *(u8 *)&fn_1_A0AA4__fzgx_pool_gap_6EAA6;
    s = *(u8 *)&fn_1_A0AA4__fzgx_pool_gap_6EAA7;
    s = *(u8 *)&fn_1_A0AA4__fzgx_pool_gap_6EAA8;
    s = *(u8 *)&fn_1_A0AA4__fzgx_pool_gap_6EAC4;
    s = *(u8 *)&fn_1_A0AA4__fzgx_pool_gap_6EAC5;
    s = fn_1_A0AA4__fzgx_obj_lbl_1_bss_6EAC6;
    s = *(u8 *)&fn_1_A0AA4__fzgx_pool_gap_6EAC7;
    s = *(u8 *)&fn_1_A0AA4__fzgx_pool_gap_6EAC8;
    s = *(u8 *)&fn_1_A0AA4__fzgx_obj_lbl_1_bss_6EAD0;
}
#pragma section code_type ".text"
#endif

/* Waits for the callback to clear the flag; after 100 ms, clears it, sets 0x6EAA5 and calls fn_1_A04C4. */
static inline void fn_1_A0AA4_wait(void) {
    fn_1_A0AA4__lbl_1_bss_6EA9C__fzgx_offset_4 = OSGetTick();
    fn_1_A0AA4__fzgx_obj_lbl_1_bss_6EAA4 = 1;
    while (fn_1_A0AA4__fzgx_obj_lbl_1_bss_6EAA4 != 0) {
        if (OSGetTick() - fn_1_A0AA4__lbl_1_bss_6EA9C__fzgx_offset_4 >= OS_TIMER_CLOCK / 1000 * 100) {
            fn_1_A0AA4__fzgx_obj_lbl_1_bss_6EAA4 = 0;
            fn_1_A0AA4__fzgx_obj_lbl_1_bss_6EAA5 = 1;
            fn_1_A04C4();
        }
    }
}

void fn_1_A0AA4(void) {
    if (fn_1_A0AA4__fzgx_obj_lbl_1_bss_6EAA5 != 0) {
        return;
    }
    if (fn_1_A0AA4__fzgx_obj_lbl_1_bss_6EAC6 != 0) {
        fn_1_A0AA4_send(0x10, 0xA6000000, 0);
        fn_1_A0AA4_send(0x10, 0xA5100000, 0);
        fn_1_A2E24(0x10, 0xA0000300, 0);
        fn_1_A2E24(0x10, 0xA0000400, 0);
        fn_1_A2E24(0x10, 0xA0000100, 0);
        fn_1_A0AA4_wait();
        fn_1_A116C();
        fn_1_A0AA4__fzgx_obj_lbl_1_bss_6EAC6 = 0;
    }
    if (fn_1_A0AA4__fzgx_obj_lbl_1_bss_6EAD0 == NULL) {
        return;
    }
    if (fn_1_D357C() != 0) {
        return;
    }
    if (lbl_1_bss_960 == 1 && lbl_1_bss_962 == 0x10) {
        return;
    }
    if (fn_1_A0AA4__fzgx_obj_lbl_1_bss_6EAD0[0] != NULL) {
        fn_8004BF0C( (ADXTHandle *)(void *)(fn_1_A0AA4__fzgx_obj_lbl_1_bss_6EAD0[0]), -999);
        ADXT_Stop( (ADXTHandle *)(void *)(fn_1_A0AA4__fzgx_obj_lbl_1_bss_6EAD0[0]));
        fn_8004CAC8( (ADXTHandle *)(void *)(fn_1_A0AA4__fzgx_obj_lbl_1_bss_6EAD0[0]));
    }
    if (fn_1_A0AA4__fzgx_obj_lbl_1_bss_6EAD0[1] != NULL) {
        fn_8004BF0C( (ADXTHandle *)(void *)(fn_1_A0AA4__fzgx_obj_lbl_1_bss_6EAD0[1]), -999);
        ADXT_Stop( (ADXTHandle *)(void *)(fn_1_A0AA4__fzgx_obj_lbl_1_bss_6EAD0[1]));
        fn_8004CAC8( (ADXTHandle *)(void *)(fn_1_A0AA4__fzgx_obj_lbl_1_bss_6EAD0[1]));
    }
    fn_1_A0AA4__fzgx_obj_lbl_1_bss_6EAD0[0] = NULL;
    fn_1_A0AA4__fzgx_obj_lbl_1_bss_6EAD0[1] = NULL;
}
/* fzgx:end fn_1_A0AA4 */

/* fzgx:begin fn_1_A0C68 */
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

// Initialize the sound resources once the sound system is enabled.
void fn_1_A0C68(void) {
    fn_1_A0C68_SoundState *state;
    s32 i;

    state = (fn_1_A0C68_SoundState *)&lbl_1_bss_6EA98;
    if (state->unk_2e != 0) {
        fn_1_A2DF4(0x10, ADDR_A6000000, 0);
        fn_1_A2DF4(0x10, ADDR_A5100000, 0);

        for (i = 1; i < 4; i++) {
            fn_1_A2E24(i, ADDR_A0000300, 0);
        }

        fn_1_A2E24(0x10, ADDR_A0000400, 0);
        fn_80008BEC(&state->unk_74c, 0, 0x50);
        state->unk_7ac = 0;
    }
}
/* fzgx:end fn_1_A0C68 */

/* fzgx:begin fn_1_A0D20 */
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
} fn_1_A0D20_SoundSlot;


/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
#ifdef __MWERKS__
u32 fn_1_A0D20__fzgx_obj_lbl_1_bss_6EA98;
u32 fn_1_A0D20__fzgx_obj_lbl_1_bss_6EA9C;
u32 fn_1_A0D20__lbl_1_bss_6EA9C__fzgx_offset_4;
u8 fn_1_A0D20__fzgx_obj_lbl_1_bss_6EAA4;
#else
FZGX_OWNER(lbl_1_bss_6EA98);
#define fn_1_A0D20__fzgx_obj_lbl_1_bss_6EA98 (*(u32 *)(lbl_1_bss_6EA98__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6EA9C);
#define fn_1_A0D20__fzgx_obj_lbl_1_bss_6EA9C (*(u32 *)(lbl_1_bss_6EA9C__fzgx_owner + 0x0))
#define fn_1_A0D20__lbl_1_bss_6EA9C__fzgx_offset_4 (*(u32 *)(lbl_1_bss_6EA9C__fzgx_owner + 0x4))
FZGX_OWNER(lbl_1_bss_6EAA4);
#define fn_1_A0D20__fzgx_obj_lbl_1_bss_6EAA4 (*(u8 *)(lbl_1_bss_6EAA4__fzgx_owner + 0x0))
#endif
u8 fn_1_A0D20__fzgx_pool_lbl_1_bss_6EAA4__fzgx_offset_1;
#ifdef __MWERKS__
u8 fn_1_A0D20__fzgx_obj_lbl_1_bss_6EAA6;
u32 fn_1_A0D20__fzgx_obj_lbl_1_bss_6EAA8[2];
u8 fn_1_A0D20__fzgx_obj_lbl_1_bss_6EAB0;
u32 fn_1_A0D20__fzgx_obj_lbl_1_bss_6EAB4[4];
u8 fn_1_A0D20__lbl_1_bss_6EAB4__fzgx_offset_10;
u8 fn_1_A0D20__lbl_1_bss_6EAB4__fzgx_offset_11;
u8 fn_1_A0D20__fzgx_obj_lbl_1_bss_6EAC6;
#else
FZGX_OWNER(lbl_1_bss_6EAA6);
#define fn_1_A0D20__fzgx_obj_lbl_1_bss_6EAA6 (*(u8 *)(lbl_1_bss_6EAA6__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6EAA8);
#define fn_1_A0D20__fzgx_obj_lbl_1_bss_6EAA8 (*(u32 (*)[2])(lbl_1_bss_6EAA8__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6EAB0);
#define fn_1_A0D20__fzgx_obj_lbl_1_bss_6EAB0 (*(u8 *)(lbl_1_bss_6EAB0__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6EAB4);
#define fn_1_A0D20__fzgx_obj_lbl_1_bss_6EAB4 (*(u32 (*)[4])(lbl_1_bss_6EAB4__fzgx_owner + 0x0))
#define fn_1_A0D20__lbl_1_bss_6EAB4__fzgx_offset_10 (*(u8 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x10))
#define fn_1_A0D20__lbl_1_bss_6EAB4__fzgx_offset_11 (*(u8 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x11))
#define fn_1_A0D20__fzgx_obj_lbl_1_bss_6EAC6 (*(u8 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x12))
#endif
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
#ifdef __MWERKS__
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
#else
FZGX_OWNER(lbl_1_bss_6F1D8);
#define fn_1_A0D20__fzgx_obj_lbl_1_bss_6F1D8 (*(u8 *)(lbl_1_bss_6F1D8__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F1DC);
#define fn_1_A0D20__fzgx_obj_lbl_1_bss_6F1DC (*(u32 *)(lbl_1_bss_6F1DC__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F1E0);
#define fn_1_A0D20__fzgx_obj_lbl_1_bss_6F1E0 (*(u8 *)(lbl_1_bss_6F1E0__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F1E1);
#define fn_1_A0D20__fzgx_obj_lbl_1_bss_6F1E1 (*(u8 *)(lbl_1_bss_6F1E1__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F1E4);
#define fn_1_A0D20__fzgx_obj_lbl_1_bss_6F1E4 (*(fn_1_A0D20_SoundSlot (*)[4])(lbl_1_bss_6F1E4__fzgx_owner + 0x0))
#define fn_1_A0D20__lbl_1_bss_6F1E4__fzgx_offset_50 (*(u8 (*)[4])(lbl_1_bss_6F1E4__fzgx_owner + 0x50))
#define fn_1_A0D20__lbl_1_bss_6F1E4__fzgx_offset_54 (*(u8 *)(lbl_1_bss_6F1E4__fzgx_owner + 0x54))
FZGX_OWNER(lbl_1_bss_6F239);
#define fn_1_A0D20__fzgx_obj_lbl_1_bss_6F239 (*(u8 *)(lbl_1_bss_6F239__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F23C);
#define fn_1_A0D20__fzgx_obj_lbl_1_bss_6F23C (*(u32 *)(lbl_1_bss_6F23C__fzgx_owner + 0x0))
#define fn_1_A0D20__lbl_1_bss_6F23C__fzgx_offset_4 (*(u8 *)(lbl_1_bss_6F23C__fzgx_owner + 0x4))
#define fn_1_A0D20__lbl_1_bss_6F23C__fzgx_offset_5 (*(u8 *)(lbl_1_bss_6F23C__fzgx_owner + 0x5))
#define fn_1_A0D20__lbl_1_bss_6F23C__fzgx_offset_6 (*(u8 *)(lbl_1_bss_6F23C__fzgx_owner + 0x6))
FZGX_OWNER(lbl_1_bss_6F243);
#define fn_1_A0D20__fzgx_obj_lbl_1_bss_6F243 (*(u8 *)(lbl_1_bss_6F243__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F244);
#define fn_1_A0D20__fzgx_obj_lbl_1_bss_6F244 (*(u8 *)(lbl_1_bss_6F244__fzgx_owner + 0x0))
#define fn_1_A0D20__lbl_1_bss_6F244__fzgx_offset_1 (*(u8 *)(lbl_1_bss_6F244__fzgx_owner + 0x1))
#endif
u8 fn_1_A0D20__fzgx_pool_lbl_1_bss_6F244__fzgx_offset_1__b1;
u8 fn_1_A0D20__fzgx_pool_lbl_1_bss_6F244__fzgx_offset_1__b2;
#ifdef __MWERKS__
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
#else
FZGX_OWNER(lbl_1_bss_6F244);
#define fn_1_A0D20__lbl_1_bss_6F244__fzgx_offset_4 (*(u8 (*)[4])(lbl_1_bss_6F244__fzgx_owner + 0x4))
#define fn_1_A0D20__lbl_1_bss_6F244__fzgx_offset_8 (*(SoundPair (*)[30])(lbl_1_bss_6F244__fzgx_owner + 0x8))
#define fn_1_A0D20__lbl_1_bss_6F244__fzgx_offset_44 (*(SoundPair (*)[30])(lbl_1_bss_6F244__fzgx_owner + 0x44))
FZGX_OWNER(lbl_1_bss_6F2C4);
#define fn_1_A0D20__fzgx_obj_lbl_1_bss_6F2C4 (*(s8 *)(lbl_1_bss_6F2C4__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F2C8);
#define fn_1_A0D20__fzgx_obj_lbl_1_bss_6F2C8 (*(u32 (*)[4])(lbl_1_bss_6F2C8__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F2D8);
#define fn_1_A0D20__fzgx_obj_lbl_1_bss_6F2D8 (*(u32 (*)[15])(lbl_1_bss_6F2D8__fzgx_owner + 0x0))
#define fn_1_A0D20__lbl_1_bss_6F2D8__fzgx_offset_3C (*(u8 *)(lbl_1_bss_6F2D8__fzgx_owner + 0x3C))
#define fn_1_A0D20__lbl_1_bss_6F2D8__fzgx_offset_3D (*(u8 *)(lbl_1_bss_6F2D8__fzgx_owner + 0x3D))
FZGX_OWNER(lbl_1_bss_6F316);
#define fn_1_A0D20__fzgx_obj_lbl_1_bss_6F316 (*(u8 *)(lbl_1_bss_6F316__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F317);
#define fn_1_A0D20__fzgx_obj_lbl_1_bss_6F317 (*(u8 *)(lbl_1_bss_6F317__fzgx_owner + 0x0))
#endif
s16 fn_1_A0D20__fzgx_pool_lbl_1_bss_6F316__fzgx_offset_2;

#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_1_A0D20_fzgx_bss_prime(void) {
    volatile u32 s;  /* fzgx-allow: S2 primer sink */
    s = fn_1_A0D20__fzgx_obj_lbl_1_bss_6EA98;
    s = fn_1_A0D20__fzgx_obj_lbl_1_bss_6EA9C;
    s = fn_1_A0D20__lbl_1_bss_6EA9C__fzgx_offset_4;
    s = fn_1_A0D20__fzgx_obj_lbl_1_bss_6EAA4;
    s = fn_1_A0D20__fzgx_pool_lbl_1_bss_6EAA4__fzgx_offset_1;
    s = fn_1_A0D20__fzgx_obj_lbl_1_bss_6EAA6;
    s = fn_1_A0D20__fzgx_obj_lbl_1_bss_6EAA8[0];
    s = fn_1_A0D20__fzgx_obj_lbl_1_bss_6EAB0;
    s = fn_1_A0D20__fzgx_obj_lbl_1_bss_6EAB4[0];
    s = fn_1_A0D20__lbl_1_bss_6EAB4__fzgx_offset_10;
    s = fn_1_A0D20__lbl_1_bss_6EAB4__fzgx_offset_11;
    s = fn_1_A0D20__fzgx_obj_lbl_1_bss_6EAC6;
    s = fn_1_A0D20__fzgx_pool_fzgx_obj_lbl_1_bss_6EAC6__b1;
    s = fn_1_A0D20__fzgx_pool_fzgx_obj_lbl_1_bss_6EAC6__b2;
    s = fn_1_A0D20__fzgx_pool_fzgx_obj_lbl_1_bss_6EAC6__b3;
    s = fn_1_A0D20__fzgx_pool_fzgx_obj_lbl_1_bss_6EAC6__b4;
    s = fn_1_A0D20__fzgx_pool_fzgx_obj_lbl_1_bss_6EAC6__b5;
    s = fn_1_A0D20__fzgx_pool_fzgx_obj_lbl_1_bss_6EAC6__b6;
    s = fn_1_A0D20__fzgx_pool_fzgx_obj_lbl_1_bss_6EAC6__b7;
    s = fn_1_A0D20__fzgx_pool_fzgx_obj_lbl_1_bss_6EAC6__b8;
    s = fn_1_A0D20__fzgx_pool_fzgx_obj_lbl_1_bss_6EAC6__b9;
    s = fn_1_A0D20__fzgx_obj_lbl_1_bss_6EAD0[0];
    s = fn_1_A0D20__lbl_1_bss_6EAD0__fzgx_offset_8[0].unk_0;
    s = fn_1_A0D20__fzgx_obj_lbl_1_bss_6F1D8;
    s = fn_1_A0D20__fzgx_obj_lbl_1_bss_6F1DC;
    s = fn_1_A0D20__fzgx_obj_lbl_1_bss_6F1E0;
    s = fn_1_A0D20__fzgx_obj_lbl_1_bss_6F1E1;
    s = fn_1_A0D20__fzgx_obj_lbl_1_bss_6F1E4[0].unk_0;
    s = fn_1_A0D20__lbl_1_bss_6F1E4__fzgx_offset_50[0];
    s = fn_1_A0D20__lbl_1_bss_6F1E4__fzgx_offset_54;
    s = fn_1_A0D20__fzgx_obj_lbl_1_bss_6F239;
    s = fn_1_A0D20__fzgx_obj_lbl_1_bss_6F23C;
    s = fn_1_A0D20__lbl_1_bss_6F23C__fzgx_offset_4;
    s = fn_1_A0D20__lbl_1_bss_6F23C__fzgx_offset_5;
    s = fn_1_A0D20__lbl_1_bss_6F23C__fzgx_offset_6;
    s = fn_1_A0D20__fzgx_obj_lbl_1_bss_6F243;
    s = fn_1_A0D20__fzgx_obj_lbl_1_bss_6F244;
    s = fn_1_A0D20__lbl_1_bss_6F244__fzgx_offset_1;
    s = fn_1_A0D20__fzgx_pool_lbl_1_bss_6F244__fzgx_offset_1__b1;
    s = fn_1_A0D20__fzgx_pool_lbl_1_bss_6F244__fzgx_offset_1__b2;
    s = fn_1_A0D20__lbl_1_bss_6F244__fzgx_offset_4[0];
    s = fn_1_A0D20__lbl_1_bss_6F244__fzgx_offset_8[0].a;
    s = fn_1_A0D20__lbl_1_bss_6F244__fzgx_offset_44[0].a;
    s = fn_1_A0D20__fzgx_obj_lbl_1_bss_6F2C4;
    s = fn_1_A0D20__fzgx_obj_lbl_1_bss_6F2C8[0];
    s = fn_1_A0D20__fzgx_obj_lbl_1_bss_6F2D8[0];
    s = fn_1_A0D20__lbl_1_bss_6F2D8__fzgx_offset_3C;
    s = fn_1_A0D20__lbl_1_bss_6F2D8__fzgx_offset_3D;
    s = fn_1_A0D20__fzgx_obj_lbl_1_bss_6F316;
    s = fn_1_A0D20__fzgx_obj_lbl_1_bss_6F317;
    s = fn_1_A0D20__fzgx_pool_lbl_1_bss_6F316__fzgx_offset_2;
}
#pragma section code_type ".text"
#endif

void fn_1_A0D20(void) {
    s32 i;

    if (fn_1_A0D20__fzgx_obj_lbl_1_bss_6EAC6 == 0) {
        return;
    }
    fn_1_A0D20__fzgx_obj_lbl_1_bss_6F244 = 1;
    fn_1_A0D20__lbl_1_bss_6F23C__fzgx_offset_4 = 0;
    for (i = 0; i < 4; i++) {
        fn_1_A0D20__fzgx_obj_lbl_1_bss_6F2C8[i] &= ~0x80;
    }
}
/* fzgx:end fn_1_A0D20 */

/* fzgx:begin fn_1_A0D7C noprologue */
#include "types.h"
#include "dolphin/dvd.h"
#include "rel/main_rel/ptclput.h"

extern BOOL DVDOpen(const char *fileName, DVDFileInfo *fileInfo);
extern s16 lbl_1_bss_962;
extern s32 DVDClose(DVDFileInfo *fileInfo);
extern s32 fn_800658B4(s32, u32);
extern u32 lbl_801A6410;
extern u32 fn_80006354(DVDFileInfo *fileInfo, void *addr, u32 length, u32 offset);
extern u32 fn_80066C14(void *, u32);
extern char lbl_1_data_33E9C[];
extern char lbl_1_data_33EB8[];
extern char lbl_1_data_33ED4[];
char lbl_1_data_33EF0[25] = "/snd/normal_se/PACK3.bin";
Obj_1_data_33F0C lbl_1_data_33F0C = {
    (uptr)lbl_1_data_33E9C,
    (uptr)lbl_1_data_33EB8,
    (uptr)lbl_1_data_33ED4,
    (uptr)lbl_1_data_33EF0
};
char lbl_1_data_33F1C[8] = "sound.c";
extern void *fn_1_45D0(int heap, s32 size, const char *file, int line);
extern void fn_1_46B4(int heap, void *ptr, const char *file, int line);
void fn_1_A0D7C(void) {
    DVDFileInfo loc_134;
    DVDFileInfo loc_F8;
    DVDFileInfo loc_BC;
    DVDFileInfo loc_80;
    DVDFileInfo loc_44;
    DVDFileInfo loc_8;
    void *buffer_134;
    u32 length_134;
    u32 length_F8;
    void *buffer_F8;
    u32 length_BC;
    void *buffer_BC;
    u32 length_80;
    void *buffer_80;
    u32 length_44;
    void *buffer_44;
    u32 length_8;
    void *buffer_8;
    switch (lbl_1_bss_960) {
    case 7:
        DVDOpen((const char *)lbl_1_data_33F0C.unk_0, &loc_134);
        length_134 = loc_134.length;
        buffer_134 = (void *)fn_1_45D0(lbl_801A6410, length_134 = (length_134 + 31) & ~31, lbl_1_data_33F1C, 766);
        if (buffer_134) {
            fn_80006354(&loc_134, buffer_134, length_134, 0);
            DVDClose(&loc_134);
            fn_80066C14(buffer_134, 0);
            fn_1_46B4(lbl_801A6410, (void *)buffer_134, lbl_1_data_33F1C, 791);
        }
        fn_800658B4(0xA4000000, 0);
        break;
    case 10:
        DVDOpen((const char *)lbl_1_data_33F0C.unk_0, &loc_F8);
        length_F8 = loc_F8.length;
        buffer_F8 = (void *)fn_1_45D0(lbl_801A6410, length_F8 = (length_F8 + 31) & ~31, lbl_1_data_33F1C, 766);
        if (buffer_F8) {
            fn_80006354(&loc_F8, buffer_F8, length_F8, 0);
            DVDClose(&loc_F8);
            fn_80066C14(buffer_F8, 0);
            fn_1_46B4(lbl_801A6410, (void *)buffer_F8, lbl_1_data_33F1C, 791);
        }
        fn_800658B4(0xA4000000, 0);
        break;
    case 2: case 8: case 9: case 12:
        DVDOpen((const char *)lbl_1_data_33F0C.unk_4, &loc_BC);
        length_BC = loc_BC.length;
        buffer_BC = (void *)fn_1_45D0(lbl_801A6410, length_BC = (length_BC + 31) & ~31, lbl_1_data_33F1C, 766);
        if (buffer_BC) {
            fn_80006354(&loc_BC, buffer_BC, length_BC, 0);
            DVDClose(&loc_BC);
            fn_80066C14(buffer_BC, 1);
            fn_1_46B4(lbl_801A6410, (void *)buffer_BC, lbl_1_data_33F1C, 791);
        }
        break;
    case 1: case 5: case 13:
        DVDOpen((const char *)lbl_1_data_33F0C.unk_8, &loc_80);
        length_80 = loc_80.length;
        buffer_80 = (void *)fn_1_45D0(lbl_801A6410, length_80 = (length_80 + 31) & ~31, lbl_1_data_33F1C, 766);
        if (buffer_80) {
            fn_80006354(&loc_80, buffer_80, length_80, 0);
            DVDClose(&loc_80);
            fn_80066C14(buffer_80, 2);
            fn_1_46B4(lbl_801A6410, (void *)buffer_80, lbl_1_data_33F1C, 791);
        }
        break;
    case 4:
        if (lbl_1_bss_962 == 61) break;
        DVDOpen((const char *)lbl_1_data_33F0C.unk_C, &loc_44);
        length_44 = loc_44.length;
        buffer_44 = (void *)fn_1_45D0(lbl_801A6410, length_44 = (length_44 + 31) & ~31, lbl_1_data_33F1C, 766);
        if (buffer_44) {
            fn_80006354(&loc_44, buffer_44, length_44, 0);
            DVDClose(&loc_44);
            fn_80066C14(buffer_44, 3);
            fn_1_46B4(lbl_801A6410, (void *)buffer_44, lbl_1_data_33F1C, 791);
        }
        break;
    case 14: case 16:
        DVDOpen((const char *)lbl_1_data_33F0C.unk_C, &loc_8);
        length_8 = loc_8.length;
        buffer_8 = (void *)fn_1_45D0(lbl_801A6410, length_8 = (length_8 + 31) & ~31, lbl_1_data_33F1C, 766);
        if (buffer_8) {
            fn_80006354(&loc_8, buffer_8, length_8, 0);
            DVDClose(&loc_8);
            fn_80066C14(buffer_8, 3);
            fn_1_46B4(lbl_801A6410, (void *)buffer_8, lbl_1_data_33F1C, 791);
        }
        break;
    }
}
/* fzgx:end fn_1_A0D7C */

/* fzgx:begin fn_1_A116C */






void fn_1_A116C(void) {
    switch (lbl_1_bss_960) {
    case 2:
    case 8:
    case 9:
    case 12:
        fn_80065D70(1);
        break;
    case 1:
    case 5:
    case 13:
        fn_80065D70(2);
        break;
    case 4:
        if (lbl_1_bss_962 != 0x3D) {
            fn_80065D70(3);
        }
        break;
    case 14:
    case 16:
        fn_80065D70(3);
        break;
    }
}
/* fzgx:end fn_1_A116C */

/* fzgx:begin fn_1_A11EC */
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
} fn_1_A11EC_SoundSlot;


/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
#ifdef __MWERKS__
u32 fn_1_A116C__fzgx_obj_lbl_1_bss_6EA98;
u32 fn_1_A116C__fzgx_obj_lbl_1_bss_6EA9C;
#else
FZGX_OWNER(lbl_1_bss_6EA98);
#define fn_1_A116C__fzgx_obj_lbl_1_bss_6EA98 (*(u32 *)(lbl_1_bss_6EA98__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6EA9C);
#define fn_1_A116C__fzgx_obj_lbl_1_bss_6EA9C (*(u32 *)(lbl_1_bss_6EA9C__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
/* volatile: the wait loop of fn_1_A1364 polls these; the fn_1_9FF58 callback clears the flag */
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
#else
FZGX_OWNER(lbl_1_bss_6EA9C);
#define fn_1_A116C__lbl_1_bss_6EA9C__fzgx_offset_4 (*(volatile u32 *)(lbl_1_bss_6EA9C__fzgx_owner + 0x4)) /* volatile as in the MWCC definition */
FZGX_OWNER(lbl_1_bss_6EAA4);
#define fn_1_A116C__fzgx_obj_lbl_1_bss_6EAA4 (*(volatile u8 *)(lbl_1_bss_6EAA4__fzgx_owner + 0x0)) /* volatile as in the MWCC definition */
FZGX_OWNER(lbl_1_bss_6EAA5);
#define fn_1_A116C__lbl_1_bss_6EAA5__fzgx_offset_0 (*(u8 *)(lbl_1_bss_6EAA5__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6EAA6);
#define fn_1_A116C__fzgx_obj_lbl_1_bss_6EAA6 (*(u8 *)(lbl_1_bss_6EAA6__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6EAA8);
#define fn_1_A116C__fzgx_obj_lbl_1_bss_6EAA8 (*(u32 (*)[2])(lbl_1_bss_6EAA8__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6EAB0);
#define fn_1_A116C__fzgx_obj_lbl_1_bss_6EAB0 (*(u8 *)(lbl_1_bss_6EAB0__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6EAB4);
#define fn_1_A116C__fzgx_obj_lbl_1_bss_6EAB4 (*(u32 (*)[4])(lbl_1_bss_6EAB4__fzgx_owner + 0x0))
#define fn_1_A116C__lbl_1_bss_6EAB4__fzgx_offset_10 (*(u8 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x10))
#define fn_1_A116C__lbl_1_bss_6EAB4__fzgx_offset_11 (*(u8 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x11))
#define fn_1_A116C__fzgx_obj_lbl_1_bss_6EAC6 (*(u8 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x12))
#define fn_1_A116C__lbl_1_bss_6EAC6__fzgx_offset_1 (*(u8 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x13))
#define fn_1_A116C__lbl_1_bss_6EAC6__fzgx_offset_2 (*(u8 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x14))
#define fn_1_A116C__lbl_1_bss_6EAC6__fzgx_offset_3 (*(u8 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x15))
#define fn_1_A116C__lbl_1_bss_6EAC6__fzgx_offset_4 (*(u8 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x16))
#define fn_1_A116C__lbl_1_bss_6EAC6__fzgx_offset_5 (*(u8 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x17))
#define fn_1_A116C__lbl_1_bss_6EAC6__fzgx_offset_6 (*(u8 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x18))
#define fn_1_A116C__lbl_1_bss_6EAC6__fzgx_offset_7 (*(u8 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x19))
#define fn_1_A116C__lbl_1_bss_6EAC6__fzgx_offset_8 (*(u8 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x1A))
#define fn_1_A116C__lbl_1_bss_6EAC6__fzgx_offset_9 (*(u8 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x1B))
#endif
void **fn_1_A116C__fzgx_obj_lbl_1_bss_6EAD0;
u32 fn_1_A116C__fzgx_obj_lbl_1_bss_6EAD4;
fn_1_A11EC_SoundEntry fn_1_A116C__lbl_1_bss_6EAD0__fzgx_offset_8[32];
#ifdef __MWERKS__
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
FZGX_OWNER(lbl_1_bss_6F1D8);
#define fn_1_A116C__fzgx_obj_lbl_1_bss_6F1D8 (*(u8 *)(lbl_1_bss_6F1D8__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F1DC);
#define fn_1_A116C__fzgx_obj_lbl_1_bss_6F1DC (*(u32 *)(lbl_1_bss_6F1DC__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F1E0);
#define fn_1_A116C__fzgx_obj_lbl_1_bss_6F1E0 (*(u8 *)(lbl_1_bss_6F1E0__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F1E1);
#define fn_1_A116C__fzgx_obj_lbl_1_bss_6F1E1 (*(u8 *)(lbl_1_bss_6F1E1__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F1E4);
#define fn_1_A116C__fzgx_obj_lbl_1_bss_6F1E4 (*(fn_1_A11EC_SoundSlot (*)[4])(lbl_1_bss_6F1E4__fzgx_owner + 0x0))
#define fn_1_A116C__lbl_1_bss_6F1E4__fzgx_offset_50 (*(u8 (*)[4])(lbl_1_bss_6F1E4__fzgx_owner + 0x50))
#define fn_1_A116C__lbl_1_bss_6F1E4__fzgx_offset_54 (*(u8 *)(lbl_1_bss_6F1E4__fzgx_owner + 0x54))
FZGX_OWNER(lbl_1_bss_6F239);
#define fn_1_A116C__fzgx_obj_lbl_1_bss_6F239 (*(u8 *)(lbl_1_bss_6F239__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F23C);
#define fn_1_A116C__fzgx_obj_lbl_1_bss_6F23C (*(u32 *)(lbl_1_bss_6F23C__fzgx_owner + 0x0))
#define fn_1_A116C__lbl_1_bss_6F23C__fzgx_offset_4 (*(u8 *)(lbl_1_bss_6F23C__fzgx_owner + 0x4))
#define fn_1_A116C__lbl_1_bss_6F23C__fzgx_offset_5 (*(u8 *)(lbl_1_bss_6F23C__fzgx_owner + 0x5))
#define fn_1_A116C__lbl_1_bss_6F23C__fzgx_offset_6 (*(u8 *)(lbl_1_bss_6F23C__fzgx_owner + 0x6))
FZGX_OWNER(lbl_1_bss_6F243);
#define fn_1_A116C__fzgx_obj_lbl_1_bss_6F243 (*(u8 *)(lbl_1_bss_6F243__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F244);
#define fn_1_A116C__fzgx_obj_lbl_1_bss_6F244 (*(u8 *)(lbl_1_bss_6F244__fzgx_owner + 0x0))
#define fn_1_A116C__lbl_1_bss_6F244__fzgx_offset_1 (*(u8 *)(lbl_1_bss_6F244__fzgx_owner + 0x1))
#define fn_1_A116C__lbl_1_bss_6F244__fzgx_offset_2 (*(u8 *)(lbl_1_bss_6F244__fzgx_owner + 0x2))
#define fn_1_A116C__lbl_1_bss_6F244__fzgx_offset_3 (*(u8 *)(lbl_1_bss_6F244__fzgx_owner + 0x3))
#define fn_1_A116C__lbl_1_bss_6F244__fzgx_offset_4 (*(u8 (*)[4])(lbl_1_bss_6F244__fzgx_owner + 0x4))
#define fn_1_A116C__lbl_1_bss_6F244__fzgx_offset_8 (*(SoundPair (*)[30])(lbl_1_bss_6F244__fzgx_owner + 0x8))
#define fn_1_A116C__lbl_1_bss_6F244__fzgx_offset_44 (*(SoundPair (*)[30])(lbl_1_bss_6F244__fzgx_owner + 0x44))
FZGX_OWNER(lbl_1_bss_6F2C4);
#define fn_1_A116C__fzgx_obj_lbl_1_bss_6F2C4 (*(s8 *)(lbl_1_bss_6F2C4__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F2C8);
#define fn_1_A116C__fzgx_obj_lbl_1_bss_6F2C8 (*(u32 (*)[4])(lbl_1_bss_6F2C8__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F2D8);
#define fn_1_A116C__fzgx_obj_lbl_1_bss_6F2D8 (*(u32 (*)[15])(lbl_1_bss_6F2D8__fzgx_owner + 0x0))
#define fn_1_A116C__lbl_1_bss_6F2D8__fzgx_offset_3C (*(u8 *)(lbl_1_bss_6F2D8__fzgx_owner + 0x3C))
#define fn_1_A116C__lbl_1_bss_6F2D8__fzgx_offset_3D (*(u8 *)(lbl_1_bss_6F2D8__fzgx_owner + 0x3D))
FZGX_OWNER(lbl_1_bss_6F316);
#define fn_1_A116C__fzgx_obj_lbl_1_bss_6F316 (*(u8 *)(lbl_1_bss_6F316__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F317);
#define fn_1_A116C__fzgx_obj_lbl_1_bss_6F317 (*(u8 *)(lbl_1_bss_6F317__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F318);
#define fn_1_A116C__lbl_1_bss_6F318__fzgx_offset_0 (*(s16 *)(lbl_1_bss_6F318__fzgx_owner + 0x0))
#endif

#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_1_A11EC_fzgx_bss_prime(void) {
    volatile u32 s;  /* fzgx-allow: S2 primer sink */
    s = fn_1_A116C__fzgx_obj_lbl_1_bss_6EA98;
    s = fn_1_A116C__fzgx_obj_lbl_1_bss_6EA9C;
    s = fn_1_A116C__lbl_1_bss_6EA9C__fzgx_offset_4;
    s = fn_1_A116C__fzgx_obj_lbl_1_bss_6EAA4;
    s = fn_1_A116C__lbl_1_bss_6EAA5__fzgx_offset_0;
    s = fn_1_A116C__fzgx_obj_lbl_1_bss_6EAA6;
    s = fn_1_A116C__fzgx_obj_lbl_1_bss_6EAA8[0];
    s = fn_1_A116C__fzgx_obj_lbl_1_bss_6EAB0;
    s = fn_1_A116C__fzgx_obj_lbl_1_bss_6EAB4[0];
    s = fn_1_A116C__lbl_1_bss_6EAB4__fzgx_offset_10;
    s = fn_1_A116C__lbl_1_bss_6EAB4__fzgx_offset_11;
    s = fn_1_A116C__fzgx_obj_lbl_1_bss_6EAC6;
    s = fn_1_A116C__lbl_1_bss_6EAC6__fzgx_offset_1;
    s = fn_1_A116C__lbl_1_bss_6EAC6__fzgx_offset_2;
    s = fn_1_A116C__lbl_1_bss_6EAC6__fzgx_offset_3;
    s = fn_1_A116C__lbl_1_bss_6EAC6__fzgx_offset_4;
    s = fn_1_A116C__lbl_1_bss_6EAC6__fzgx_offset_5;
    s = fn_1_A116C__lbl_1_bss_6EAC6__fzgx_offset_6;
    s = fn_1_A116C__lbl_1_bss_6EAC6__fzgx_offset_7;
    s = fn_1_A116C__lbl_1_bss_6EAC6__fzgx_offset_8;
    s = fn_1_A116C__lbl_1_bss_6EAC6__fzgx_offset_9;
    s = (uptr)fn_1_A116C__fzgx_obj_lbl_1_bss_6EAD0;
    s = fn_1_A116C__fzgx_obj_lbl_1_bss_6EAD4;
    s = fn_1_A116C__lbl_1_bss_6EAD0__fzgx_offset_8[0].unk_0;
    s = fn_1_A116C__fzgx_obj_lbl_1_bss_6F1D8;
    s = fn_1_A116C__fzgx_obj_lbl_1_bss_6F1DC;
    s = fn_1_A116C__fzgx_obj_lbl_1_bss_6F1E0;
    s = fn_1_A116C__fzgx_obj_lbl_1_bss_6F1E1;
    s = fn_1_A116C__fzgx_obj_lbl_1_bss_6F1E4[0].unk_0;
    s = fn_1_A116C__lbl_1_bss_6F1E4__fzgx_offset_50[0];
    s = fn_1_A116C__lbl_1_bss_6F1E4__fzgx_offset_54;
    s = fn_1_A116C__fzgx_obj_lbl_1_bss_6F239;
    s = fn_1_A116C__fzgx_obj_lbl_1_bss_6F23C;
    s = fn_1_A116C__lbl_1_bss_6F23C__fzgx_offset_4;
    s = fn_1_A116C__lbl_1_bss_6F23C__fzgx_offset_5;
    s = fn_1_A116C__lbl_1_bss_6F23C__fzgx_offset_6;
    s = fn_1_A116C__fzgx_obj_lbl_1_bss_6F243;
    s = fn_1_A116C__fzgx_obj_lbl_1_bss_6F244;
    s = fn_1_A116C__lbl_1_bss_6F244__fzgx_offset_1;
    s = fn_1_A116C__lbl_1_bss_6F244__fzgx_offset_2;
    s = fn_1_A116C__lbl_1_bss_6F244__fzgx_offset_3;
    s = fn_1_A116C__lbl_1_bss_6F244__fzgx_offset_4[0];
    s = fn_1_A116C__lbl_1_bss_6F244__fzgx_offset_8[0].a;
    s = fn_1_A116C__lbl_1_bss_6F244__fzgx_offset_44[0].a;
    s = fn_1_A116C__fzgx_obj_lbl_1_bss_6F2C4;
    s = fn_1_A116C__fzgx_obj_lbl_1_bss_6F2C8[0];
    s = fn_1_A116C__fzgx_obj_lbl_1_bss_6F2D8[0];
    s = fn_1_A116C__lbl_1_bss_6F2D8__fzgx_offset_3C;
    s = fn_1_A116C__lbl_1_bss_6F2D8__fzgx_offset_3D;
    s = fn_1_A116C__fzgx_obj_lbl_1_bss_6F316;
    s = fn_1_A116C__fzgx_obj_lbl_1_bss_6F317;
    s = fn_1_A116C__lbl_1_bss_6F318__fzgx_offset_0;
}
#pragma section code_type ".text"
#endif


static inline void sound_send_command(s32 channel, uptr command, s32 value) {
    fn_1_A2DF4(channel, command, value);
}

void fn_1_A11EC(void) {
    s32 i;

    if (fn_1_A116C__lbl_1_bss_6EAA5__fzgx_offset_0 != 0) {
        return;
    }
    for (i = 0; i < 4; i++) {
        fn_1_A116C__fzgx_obj_lbl_1_bss_6F1E4[i].unk_2 = 0;
    }
    fn_80008BEC(fn_1_A116C__fzgx_obj_lbl_1_bss_6F2D8, 0, sizeof(fn_1_A116C__fzgx_obj_lbl_1_bss_6F2D8));
    fn_80008BEC(fn_1_A116C__fzgx_obj_lbl_1_bss_6F1E4, 0, sizeof(fn_1_A116C__fzgx_obj_lbl_1_bss_6F1E4));
    for (i = 0; i < 4; i++) {
        fn_1_A116C__fzgx_obj_lbl_1_bss_6F1E4[i].unk_1 = 0xFF;
        fn_1_A116C__fzgx_obj_lbl_1_bss_6F1E4[i].unk_2 = 0;
    }
    fn_1_A116C__fzgx_obj_lbl_1_bss_6EAB4[0] = 0;
    fn_1_A116C__lbl_1_bss_6F2D8__fzgx_offset_3C = 0;
    fn_1_A116C__lbl_1_bss_6F2D8__fzgx_offset_3D = 0;
    fn_1_A116C__fzgx_obj_lbl_1_bss_6F316 = 1;
    fn_1_A116C__fzgx_obj_lbl_1_bss_6F317 = 1;
    fn_1_A116C__fzgx_obj_lbl_1_bss_6F239 = 0;
    fn_1_A116C__fzgx_obj_lbl_1_bss_6F23C = 0;
    fn_1_A116C__lbl_1_bss_6F318__fzgx_offset_0 = 0;
    fn_1_A116C__lbl_1_bss_6F23C__fzgx_offset_4 = 0;
    fn_1_A116C__lbl_1_bss_6F23C__fzgx_offset_5 = 0;
    fn_1_A116C__lbl_1_bss_6F23C__fzgx_offset_6 = 0;
    fn_1_A116C__fzgx_obj_lbl_1_bss_6F243 = 0;
    fn_1_A116C__fzgx_obj_lbl_1_bss_6F244 = 1;
    fn_1_A2E24(0x10, 0xA0000300, 0);
    sound_send_command(6, 0xA6000000, 0);
    sound_send_command(7, 0xA6000000, 0);
    sound_send_command(5, 0xA6000000, 0);
    sound_send_command(4, 0xA6000000, 0);
    fn_1_A2E24(0x10, 0xA0100000, 0x7F);
    for (i = 0; i < 4; i++) {
        fn_1_A116C__lbl_1_bss_6F244__fzgx_offset_4[i] = 9;
    }
}
/* fzgx:end fn_1_A11EC */

/* fzgx:begin fn_1_A1340 */
void fn_1_A1340(void) {
    fn_1_A0680();
}
/* fzgx:end fn_1_A1340 */

/* fzgx:begin fn_1_A1360 */
// fn_1_A1360: empty in retail (single blr).
void fn_1_A1360(void) {
}
/* fzgx:end fn_1_A1360 */

/* fzgx:begin fn_1_A1364 */

/* Waits for the callback to clear the flag; after 100 ms, clears it, sets 0x6EAA5 and calls fn_1_A04C4. */
static inline void fn_1_A1364_wait(void) {
    fn_1_A116C__lbl_1_bss_6EA9C__fzgx_offset_4 = OSGetTick();
    fn_1_A116C__fzgx_obj_lbl_1_bss_6EAA4 = 1;
    while (fn_1_A116C__fzgx_obj_lbl_1_bss_6EAA4 != 0) {
        if (OSGetTick() - fn_1_A116C__lbl_1_bss_6EA9C__fzgx_offset_4 >= OS_TIMER_CLOCK / 1000 * 100) {
            fn_1_A116C__fzgx_obj_lbl_1_bss_6EAA4 = 0;
            fn_1_A116C__lbl_1_bss_6EAA5__fzgx_offset_0 = 1;
            fn_1_A04C4();
        }
    }
}

void fn_1_A1364(void) {
    if (fn_1_A116C__lbl_1_bss_6EAA5__fzgx_offset_0 != 0) {
        return;
    }
    if (fn_1_A116C__fzgx_obj_lbl_1_bss_6EAC6 != 0) {
        sound_send_command(0x10, 0xA6000000, 0);
        sound_send_command(0x10, 0xA5100000, 0);
        fn_1_A2E24(0x10, 0xA0000300, 0);
        fn_1_A2E24(0x10, 0xA0000400, 0);
        fn_1_A2E24(0x10, 0xA0000100, 0);
        fn_1_A1364_wait();
        fn_1_A116C();
        fn_1_A116C__fzgx_obj_lbl_1_bss_6EAC6 = 0;
    }
    if (fn_1_A116C__fzgx_obj_lbl_1_bss_6EAD0 == NULL) {
        return;
    }
    if (fn_1_D357C() != 0) {
        return;
    }
    if (lbl_1_bss_960 == 1 && lbl_1_bss_962 == 0x10) {
        return;
    }
    if (fn_1_A116C__fzgx_obj_lbl_1_bss_6EAD0[0] != NULL) {
        fn_8004BF0C( (ADXTHandle *)(void *)(fn_1_A116C__fzgx_obj_lbl_1_bss_6EAD0[0]), -999);
        ADXT_Stop( (ADXTHandle *)(void *)(fn_1_A116C__fzgx_obj_lbl_1_bss_6EAD0[0]));
        fn_8004CAC8( (ADXTHandle *)(void *)(fn_1_A116C__fzgx_obj_lbl_1_bss_6EAD0[0]));
    }
    if (fn_1_A116C__fzgx_obj_lbl_1_bss_6EAD0[1] != NULL) {
        fn_8004BF0C( (ADXTHandle *)(void *)(fn_1_A116C__fzgx_obj_lbl_1_bss_6EAD0[1]), -999);
        ADXT_Stop( (ADXTHandle *)(void *)(fn_1_A116C__fzgx_obj_lbl_1_bss_6EAD0[1]));
        fn_8004CAC8( (ADXTHandle *)(void *)(fn_1_A116C__fzgx_obj_lbl_1_bss_6EAD0[1]));
    }
    fn_1_A116C__fzgx_obj_lbl_1_bss_6EAD0[0] = NULL;
    fn_1_A116C__fzgx_obj_lbl_1_bss_6EAD0[1] = NULL;
}
/* fzgx:end fn_1_A1364 */

/* fzgx:begin fn_1_A1588 */









/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
#ifdef __MWERKS__
u32 fn_1_A1588__fzgx_obj_lbl_1_bss_6EA98;
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6EA9C[0x8];
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6EAA4;
#else
FZGX_OWNER(lbl_1_bss_6EA98);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6EA98 (*(u32 *)(lbl_1_bss_6EA98__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6EA9C);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6EA9C (*(u8 (*)[8])(lbl_1_bss_6EA9C__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6EAA4);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6EAA4 (*(u8 *)(lbl_1_bss_6EAA4__fzgx_owner + 0x0))
#endif
u8 fn_1_A1588__fzgx_pool_fzgx_pad_6EAA5;
#ifdef __MWERKS__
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
#else
FZGX_OWNER(lbl_1_bss_6EAA6);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6EAA6 (*(u8 *)(lbl_1_bss_6EAA6__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6EAA8);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6EAA8 (*(u8 (*)[8])(lbl_1_bss_6EAA8__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6EAB0);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6EAB0 (*(u8 *)(lbl_1_bss_6EAB0__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6EAB4);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6EAB4 (*(u32 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x0))
#define fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_4 (*(u32 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x4))
#define fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_8 (*(f32 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x8))
#define fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_C (*(f32 *)(lbl_1_bss_6EAB4__fzgx_owner + 0xC))
#define fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_10 (*(u8 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x10))
#define fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_11 (*(u8 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x11))
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6EAC6 (*(s16 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x12))
#endif
uptr fn_1_A1588__lbl_1_bss_6EAC6__fzgx_offset_2;
#ifdef __MWERKS__
u32 fn_1_A1588__lbl_1_bss_6EAC6__fzgx_offset_6;
#else
FZGX_OWNER(lbl_1_bss_6EAB4);
#define fn_1_A1588__lbl_1_bss_6EAC6__fzgx_offset_6 (*(u32 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x18))
#endif
void **fn_1_A1588__fzgx_obj_lbl_1_bss_6EAD0;
u8 fn_1_A1588__lbl_1_bss_6EAD0__fzgx_offset_4[0x704];
#ifdef __MWERKS__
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
#else
FZGX_OWNER(lbl_1_bss_6F1D8);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6F1D8 (*(u8 *)(lbl_1_bss_6F1D8__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F1DC);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6F1DC (*(u32 *)(lbl_1_bss_6F1DC__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F1E0);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6F1E0 (*(u8 *)(lbl_1_bss_6F1E0__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F1E1);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6F1E1 (*(u8 *)(lbl_1_bss_6F1E1__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F1E4);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6F1E4 (*(u8 (*)[85])(lbl_1_bss_6F1E4__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F239);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6F239 (*(u8 *)(lbl_1_bss_6F239__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F23C);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6F23C (*(u8 (*)[7])(lbl_1_bss_6F23C__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F243);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6F243 (*(u8 *)(lbl_1_bss_6F243__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F244);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6F244 (*(u8 (*)[128])(lbl_1_bss_6F244__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F2C4);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6F2C4 (*(u8 *)(lbl_1_bss_6F2C4__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F2C8);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6F2C8 (*(u8 (*)[16])(lbl_1_bss_6F2C8__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F2D8);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6F2D8 (*(u8 (*)[62])(lbl_1_bss_6F2D8__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F316);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6F316 (*(u8 *)(lbl_1_bss_6F316__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F317);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6F317 (*(u8 *)(lbl_1_bss_6F317__fzgx_owner + 0x0))
#endif
u8 fn_1_A1588__fzgx_pool_fzgx_pad_6F318;
u8 fn_1_A1588__fzgx_pool_fzgx_pad_6F319;
#ifdef __MWERKS__
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6F31A;
u8 fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_1;
s16 fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_2[2];
f32 fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_6;
f32 fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_A;
u8 fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_E;
#else
FZGX_OWNER(lbl_1_bss_6F31A);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6F31A (*(u8 *)(lbl_1_bss_6F31A__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F31B);
#define fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_1 (*(u8 *)(lbl_1_bss_6F31B__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F31C);
#define fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_2 (*(s16 (*)[2])(lbl_1_bss_6F31C__fzgx_owner + 0x0))
#define fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_6 (*(f32 *)(lbl_1_bss_6F31C__fzgx_owner + 0x4))
#define fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_A (*(f32 *)(lbl_1_bss_6F31C__fzgx_owner + 0x8))
#define fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_E (*(u8 *)(lbl_1_bss_6F31C__fzgx_owner + 0xC))
#endif
#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
static void fn_1_A1588_fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fn_1_A1588__fzgx_obj_lbl_1_bss_6EA98;
    s = *(u8 *)&fn_1_A1588__fzgx_obj_lbl_1_bss_6EA9C;
    s = fn_1_A1588__fzgx_obj_lbl_1_bss_6EAA4;
    s = *(u8 *)&fn_1_A1588__fzgx_pool_fzgx_pad_6EAA5;
    s = fn_1_A1588__fzgx_obj_lbl_1_bss_6EAA6;
    s = *(u8 *)&fn_1_A1588__fzgx_obj_lbl_1_bss_6EAA8;
    s = fn_1_A1588__fzgx_obj_lbl_1_bss_6EAB0;
    s = *(u8 *)&fn_1_A1588__fzgx_obj_lbl_1_bss_6EAB4;
    s = *(u8 *)&fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_4;
    s = *(u8 *)&fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_8;
    s = *(u8 *)&fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_C;
    s = fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_10;
    s = fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_11;
    s = *(u8 *)&fn_1_A1588__fzgx_obj_lbl_1_bss_6EAC6;
    s = *(u8 *)&fn_1_A1588__lbl_1_bss_6EAC6__fzgx_offset_2;
    s = *(u8 *)&fn_1_A1588__lbl_1_bss_6EAC6__fzgx_offset_6;
    s = *(u8 *)&fn_1_A1588__fzgx_obj_lbl_1_bss_6EAD0;
    s = *(u8 *)&fn_1_A1588__lbl_1_bss_6EAD0__fzgx_offset_4;
    s = fn_1_A1588__fzgx_obj_lbl_1_bss_6F1D8;
    s = *(u8 *)&fn_1_A1588__fzgx_obj_lbl_1_bss_6F1DC;
    s = fn_1_A1588__fzgx_obj_lbl_1_bss_6F1E0;
    s = fn_1_A1588__fzgx_obj_lbl_1_bss_6F1E1;
    s = *(u8 *)&fn_1_A1588__fzgx_obj_lbl_1_bss_6F1E4;
    s = fn_1_A1588__fzgx_obj_lbl_1_bss_6F239;
    s = *(u8 *)&fn_1_A1588__fzgx_obj_lbl_1_bss_6F23C;
    s = fn_1_A1588__fzgx_obj_lbl_1_bss_6F243;
    s = *(u8 *)&fn_1_A1588__fzgx_obj_lbl_1_bss_6F244;
    s = fn_1_A1588__fzgx_obj_lbl_1_bss_6F2C4;
    s = *(u8 *)&fn_1_A1588__fzgx_obj_lbl_1_bss_6F2C8;
    s = *(u8 *)&fn_1_A1588__fzgx_obj_lbl_1_bss_6F2D8;
    s = fn_1_A1588__fzgx_obj_lbl_1_bss_6F316;
    s = fn_1_A1588__fzgx_obj_lbl_1_bss_6F317;
    s = *(u8 *)&fn_1_A1588__fzgx_pool_fzgx_pad_6F318;
    s = *(u8 *)&fn_1_A1588__fzgx_pool_fzgx_pad_6F319;
    s = fn_1_A1588__fzgx_obj_lbl_1_bss_6F31A;
    s = fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_1;
    s = *(u8 *)&fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_2;
    s = *(u8 *)&fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_6;
    s = *(u8 *)&fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_A;
    s = fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_E;
}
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

void fn_1_A1588(void *h, u8 track) {
    void **handles;
    u32 index;
    u32 flags;
    if (S_DISABLED || !h || h == (void *)-1) return;
    handles = S_HANDLES;
    if (h == handles[0]) {
        u32 flags = S_FLAGS;
        S_FLAGS = flags & ~4;
        if (flags & 1) S_VOLUME[0] = ((s16 *)&lbl_1_data_2D93C)[track];
        else {
            S_FADE0 = lbl_1_rodata_42E0;
            S_TARGET0 = ((s16 *)&lbl_1_data_2D93C)[track];
        }
    }
    if (h == handles[1]) {
        u32 flags = S_FLAGS;
        S_FLAGS = flags & ~8;
        if (flags & 2) {
            S_VOLUME[1] = ((s16 *)&lbl_1_data_2D93C)[track];
        } else {
            S_FADE1 = lbl_1_rodata_42E4;
            S_TARGET1 = ((s16 *)&lbl_1_data_2D93C)[track];
        }
    }
    index = track;
    fn_8004D18C(h, ((const char **)&lbl_1_data_2D7B8)[track]);
    flags = S_FLAGS;
    if (flags & 3) {
        if (flags & 1) S_TARGET0 = lbl_1_rodata_42E8;
        if (flags & 2) S_TARGET1 = lbl_1_rodata_42E8;
        fn_8004BF0C( (ADXTHandle *)(void *)(h), -400);
    } else {
        fn_8004BF0C( (ADXTHandle *)(void *)(h), ((s16 *)&lbl_1_data_2D93C)[index]);
    }
    S_TRACK = track;
}
/* fzgx:end fn_1_A1588 */

/* fzgx:begin fn_1_A176C */





/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
#ifdef __MWERKS__
u32 fn_1_A1588__fzgx_obj_lbl_1_bss_6EA98;
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6EA9C[0x8];
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6EAA4;
#else
FZGX_OWNER(lbl_1_bss_6EA98);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6EA98 (*(u32 *)(lbl_1_bss_6EA98__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6EA9C);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6EA9C (*(u8 (*)[8])(lbl_1_bss_6EA9C__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6EAA4);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6EAA4 (*(u8 *)(lbl_1_bss_6EAA4__fzgx_owner + 0x0))
#endif
u8 fn_1_A1588__fzgx_pool_fzgx_pad_6EAA5;
#ifdef __MWERKS__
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
#else
FZGX_OWNER(lbl_1_bss_6EAA6);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6EAA6 (*(u8 *)(lbl_1_bss_6EAA6__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6EAA8);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6EAA8 (*(u8 (*)[8])(lbl_1_bss_6EAA8__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6EAB0);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6EAB0 (*(u8 *)(lbl_1_bss_6EAB0__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6EAB4);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6EAB4 (*(u32 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x0))
#define fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_4 (*(u32 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x4))
#define fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_8 (*(f32 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x8))
#define fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_C (*(f32 *)(lbl_1_bss_6EAB4__fzgx_owner + 0xC))
#define fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_10 (*(u8 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x10))
#define fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_11 (*(u8 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x11))
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6EAC6 (*(s16 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x12))
#endif
uptr fn_1_A1588__lbl_1_bss_6EAC6__fzgx_offset_2;
#ifdef __MWERKS__
u32 fn_1_A1588__lbl_1_bss_6EAC6__fzgx_offset_6;
#else
FZGX_OWNER(lbl_1_bss_6EAB4);
#define fn_1_A1588__lbl_1_bss_6EAC6__fzgx_offset_6 (*(u32 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x18))
#endif
void **fn_1_A1588__fzgx_obj_lbl_1_bss_6EAD0;
u8 fn_1_A1588__lbl_1_bss_6EAD0__fzgx_offset_4[0x704];
#ifdef __MWERKS__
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
#else
FZGX_OWNER(lbl_1_bss_6F1D8);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6F1D8 (*(u8 *)(lbl_1_bss_6F1D8__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F1DC);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6F1DC (*(u32 *)(lbl_1_bss_6F1DC__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F1E0);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6F1E0 (*(u8 *)(lbl_1_bss_6F1E0__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F1E1);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6F1E1 (*(u8 *)(lbl_1_bss_6F1E1__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F1E4);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6F1E4 (*(u8 (*)[85])(lbl_1_bss_6F1E4__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F239);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6F239 (*(u8 *)(lbl_1_bss_6F239__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F23C);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6F23C (*(u8 (*)[7])(lbl_1_bss_6F23C__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F243);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6F243 (*(u8 *)(lbl_1_bss_6F243__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F244);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6F244 (*(u8 (*)[128])(lbl_1_bss_6F244__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F2C4);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6F2C4 (*(u8 *)(lbl_1_bss_6F2C4__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F2C8);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6F2C8 (*(u8 (*)[16])(lbl_1_bss_6F2C8__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F2D8);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6F2D8 (*(u8 (*)[62])(lbl_1_bss_6F2D8__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F316);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6F316 (*(u8 *)(lbl_1_bss_6F316__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F317);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6F317 (*(u8 *)(lbl_1_bss_6F317__fzgx_owner + 0x0))
#endif
u8 fn_1_A1588__fzgx_pool_fzgx_pad_6F318;
u8 fn_1_A1588__fzgx_pool_fzgx_pad_6F319;
#ifdef __MWERKS__
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6F31A;
u8 fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_1;
s16 fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_2[2];
f32 fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_6;
f32 fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_A;
u8 fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_E;
#else
FZGX_OWNER(lbl_1_bss_6F31A);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6F31A (*(u8 *)(lbl_1_bss_6F31A__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F31B);
#define fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_1 (*(u8 *)(lbl_1_bss_6F31B__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F31C);
#define fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_2 (*(s16 (*)[2])(lbl_1_bss_6F31C__fzgx_owner + 0x0))
#define fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_6 (*(f32 *)(lbl_1_bss_6F31C__fzgx_owner + 0x4))
#define fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_A (*(f32 *)(lbl_1_bss_6F31C__fzgx_owner + 0x8))
#define fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_E (*(u8 *)(lbl_1_bss_6F31C__fzgx_owner + 0xC))
#endif
#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
static void fn_1_A176C_fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fn_1_A1588__fzgx_obj_lbl_1_bss_6EA98;
    s = *(u8 *)&fn_1_A1588__fzgx_obj_lbl_1_bss_6EA9C;
    s = fn_1_A1588__fzgx_obj_lbl_1_bss_6EAA4;
    s = *(u8 *)&fn_1_A1588__fzgx_pool_fzgx_pad_6EAA5;
    s = fn_1_A1588__fzgx_obj_lbl_1_bss_6EAA6;
    s = *(u8 *)&fn_1_A1588__fzgx_obj_lbl_1_bss_6EAA8;
    s = fn_1_A1588__fzgx_obj_lbl_1_bss_6EAB0;
    s = *(u8 *)&fn_1_A1588__fzgx_obj_lbl_1_bss_6EAB4;
    s = *(u8 *)&fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_4;
    s = *(u8 *)&fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_8;
    s = *(u8 *)&fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_C;
    s = fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_10;
    s = fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_11;
    s = *(u8 *)&fn_1_A1588__fzgx_obj_lbl_1_bss_6EAC6;
    s = *(u8 *)&fn_1_A1588__lbl_1_bss_6EAC6__fzgx_offset_2;
    s = *(u8 *)&fn_1_A1588__lbl_1_bss_6EAC6__fzgx_offset_6;
    s = *(u8 *)&fn_1_A1588__fzgx_obj_lbl_1_bss_6EAD0;
    s = *(u8 *)&fn_1_A1588__lbl_1_bss_6EAD0__fzgx_offset_4;
    s = fn_1_A1588__fzgx_obj_lbl_1_bss_6F1D8;
    s = *(u8 *)&fn_1_A1588__fzgx_obj_lbl_1_bss_6F1DC;
    s = fn_1_A1588__fzgx_obj_lbl_1_bss_6F1E0;
    s = fn_1_A1588__fzgx_obj_lbl_1_bss_6F1E1;
    s = *(u8 *)&fn_1_A1588__fzgx_obj_lbl_1_bss_6F1E4;
    s = fn_1_A1588__fzgx_obj_lbl_1_bss_6F239;
    s = *(u8 *)&fn_1_A1588__fzgx_obj_lbl_1_bss_6F23C;
    s = fn_1_A1588__fzgx_obj_lbl_1_bss_6F243;
    s = *(u8 *)&fn_1_A1588__fzgx_obj_lbl_1_bss_6F244;
    s = fn_1_A1588__fzgx_obj_lbl_1_bss_6F2C4;
    s = *(u8 *)&fn_1_A1588__fzgx_obj_lbl_1_bss_6F2C8;
    s = *(u8 *)&fn_1_A1588__fzgx_obj_lbl_1_bss_6F2D8;
    s = fn_1_A1588__fzgx_obj_lbl_1_bss_6F316;
    s = fn_1_A1588__fzgx_obj_lbl_1_bss_6F317;
    s = *(u8 *)&fn_1_A1588__fzgx_pool_fzgx_pad_6F318;
    s = *(u8 *)&fn_1_A1588__fzgx_pool_fzgx_pad_6F319;
    s = fn_1_A1588__fzgx_obj_lbl_1_bss_6F31A;
    s = fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_1;
    s = *(u8 *)&fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_2;
    s = *(u8 *)&fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_6;
    s = *(u8 *)&fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_A;
    s = fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_E;
}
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

void fn_1_A176C(void *h, s32 track) {
    void **handles;
    u32 index;
    u32 flags;
    if (S_DISABLED || S_TRACK == (u8)track) return;
    if (!h || h == (void *)-1) return;
    handles = S_HANDLES;
    if (h == handles[0]) {
        u32 flags = S_FLAGS;
        S_FLAGS = flags & ~4;
        if (flags & 1) S_VOLUME[0] = ((s16 *)&lbl_1_data_2D93C)[(u8)track];
        else {
            S_FADE0 = lbl_1_rodata_42E0;
            S_TARGET0 = ((s16 *)&lbl_1_data_2D93C)[(u8)track];
        }
    }
    if (h == handles[1]) {
        u32 flags = S_FLAGS;
        S_FLAGS = flags & ~8;
        if (flags & 2) {
            S_VOLUME[1] = ((s16 *)&lbl_1_data_2D93C)[(u8)track];
        } else {
            S_FADE1 = lbl_1_rodata_42F8;
            S_TARGET1 = ((s16 *)&lbl_1_data_2D93C)[(u8)track];
        }
    }
    index = (u8)track;
    fn_8004D18C(h, ((const char **)&lbl_1_data_2D7B8)[(u8)track]);
    flags = S_FLAGS;
    if (flags & 3) {
        if (flags & 1) S_TARGET0 = lbl_1_rodata_42E8;
        if (flags & 2) S_TARGET1 = lbl_1_rodata_42E8;
        fn_8004BF0C( (ADXTHandle *)(void *)(h), -400);
    } else {
        fn_8004BF0C( (ADXTHandle *)(void *)(h), ((s16 *)&lbl_1_data_2D93C)[index]);
    }
    S_TRACK = track;
}
/* fzgx:end fn_1_A176C */

/* fzgx:begin fn_1_A1964 */
/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
#ifdef __MWERKS__
u32 fn_1_A1588__fzgx_obj_lbl_1_bss_6EA98;
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6EA9C[0x8];
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6EAA4;
#else
FZGX_OWNER(lbl_1_bss_6EA98);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6EA98 (*(u32 *)(lbl_1_bss_6EA98__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6EA9C);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6EA9C (*(u8 (*)[8])(lbl_1_bss_6EA9C__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6EAA4);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6EAA4 (*(u8 *)(lbl_1_bss_6EAA4__fzgx_owner + 0x0))
#endif
u8 fn_1_A1588__fzgx_pool_fzgx_pad_6EAA5;
#ifdef __MWERKS__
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
#else
FZGX_OWNER(lbl_1_bss_6EAA6);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6EAA6 (*(u8 *)(lbl_1_bss_6EAA6__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6EAA8);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6EAA8 (*(u8 (*)[8])(lbl_1_bss_6EAA8__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6EAB0);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6EAB0 (*(u8 *)(lbl_1_bss_6EAB0__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6EAB4);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6EAB4 (*(u32 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x0))
#define fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_4 (*(u32 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x4))
#define fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_8 (*(f32 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x8))
#define fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_C (*(f32 *)(lbl_1_bss_6EAB4__fzgx_owner + 0xC))
#define fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_10 (*(u8 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x10))
#define fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_11 (*(u8 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x11))
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6EAC6 (*(s16 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x12))
#endif
uptr fn_1_A1588__lbl_1_bss_6EAC6__fzgx_offset_2;
#ifdef __MWERKS__
u32 fn_1_A1588__lbl_1_bss_6EAC6__fzgx_offset_6;
#else
FZGX_OWNER(lbl_1_bss_6EAB4);
#define fn_1_A1588__lbl_1_bss_6EAC6__fzgx_offset_6 (*(u32 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x18))
#endif
void **fn_1_A1588__fzgx_obj_lbl_1_bss_6EAD0;
u8 fn_1_A1588__lbl_1_bss_6EAD0__fzgx_offset_4[0x704];
#ifdef __MWERKS__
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
#else
FZGX_OWNER(lbl_1_bss_6F1D8);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6F1D8 (*(u8 *)(lbl_1_bss_6F1D8__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F1DC);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6F1DC (*(u32 *)(lbl_1_bss_6F1DC__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F1E0);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6F1E0 (*(u8 *)(lbl_1_bss_6F1E0__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F1E1);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6F1E1 (*(u8 *)(lbl_1_bss_6F1E1__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F1E4);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6F1E4 (*(u8 (*)[85])(lbl_1_bss_6F1E4__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F239);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6F239 (*(u8 *)(lbl_1_bss_6F239__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F23C);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6F23C (*(u8 (*)[7])(lbl_1_bss_6F23C__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F243);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6F243 (*(u8 *)(lbl_1_bss_6F243__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F244);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6F244 (*(u8 (*)[128])(lbl_1_bss_6F244__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F2C4);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6F2C4 (*(u8 *)(lbl_1_bss_6F2C4__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F2C8);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6F2C8 (*(u8 (*)[16])(lbl_1_bss_6F2C8__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F2D8);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6F2D8 (*(u8 (*)[62])(lbl_1_bss_6F2D8__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F316);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6F316 (*(u8 *)(lbl_1_bss_6F316__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F317);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6F317 (*(u8 *)(lbl_1_bss_6F317__fzgx_owner + 0x0))
#endif
u8 fn_1_A1588__fzgx_pool_fzgx_pad_6F318;
u8 fn_1_A1588__fzgx_pool_fzgx_pad_6F319;
#ifdef __MWERKS__
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6F31A;
u8 fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_1;
s16 fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_2[2];
f32 fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_6;
f32 fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_A;
u8 fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_E;
#else
FZGX_OWNER(lbl_1_bss_6F31A);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6F31A (*(u8 *)(lbl_1_bss_6F31A__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F31B);
#define fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_1 (*(u8 *)(lbl_1_bss_6F31B__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F31C);
#define fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_2 (*(s16 (*)[2])(lbl_1_bss_6F31C__fzgx_owner + 0x0))
#define fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_6 (*(f32 *)(lbl_1_bss_6F31C__fzgx_owner + 0x4))
#define fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_A (*(f32 *)(lbl_1_bss_6F31C__fzgx_owner + 0x8))
#define fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_E (*(u8 *)(lbl_1_bss_6F31C__fzgx_owner + 0xC))
#endif
#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
static void fn_1_A1964_fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fn_1_A1588__fzgx_obj_lbl_1_bss_6EA98;
    s = *(u8 *)&fn_1_A1588__fzgx_obj_lbl_1_bss_6EA9C;
    s = fn_1_A1588__fzgx_obj_lbl_1_bss_6EAA4;
    s = *(u8 *)&fn_1_A1588__fzgx_pool_fzgx_pad_6EAA5;
    s = fn_1_A1588__fzgx_obj_lbl_1_bss_6EAA6;
    s = *(u8 *)&fn_1_A1588__fzgx_obj_lbl_1_bss_6EAA8;
    s = fn_1_A1588__fzgx_obj_lbl_1_bss_6EAB0;
    s = *(u8 *)&fn_1_A1588__fzgx_obj_lbl_1_bss_6EAB4;
    s = *(u8 *)&fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_4;
    s = *(u8 *)&fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_8;
    s = *(u8 *)&fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_C;
    s = fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_10;
    s = fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_11;
    s = *(u8 *)&fn_1_A1588__fzgx_obj_lbl_1_bss_6EAC6;
    s = *(u8 *)&fn_1_A1588__lbl_1_bss_6EAC6__fzgx_offset_2;
    s = *(u8 *)&fn_1_A1588__lbl_1_bss_6EAC6__fzgx_offset_6;
    s = *(u8 *)&fn_1_A1588__fzgx_obj_lbl_1_bss_6EAD0;
    s = *(u8 *)&fn_1_A1588__lbl_1_bss_6EAD0__fzgx_offset_4;
    s = fn_1_A1588__fzgx_obj_lbl_1_bss_6F1D8;
    s = *(u8 *)&fn_1_A1588__fzgx_obj_lbl_1_bss_6F1DC;
    s = fn_1_A1588__fzgx_obj_lbl_1_bss_6F1E0;
    s = fn_1_A1588__fzgx_obj_lbl_1_bss_6F1E1;
    s = *(u8 *)&fn_1_A1588__fzgx_obj_lbl_1_bss_6F1E4;
    s = fn_1_A1588__fzgx_obj_lbl_1_bss_6F239;
    s = *(u8 *)&fn_1_A1588__fzgx_obj_lbl_1_bss_6F23C;
    s = fn_1_A1588__fzgx_obj_lbl_1_bss_6F243;
    s = *(u8 *)&fn_1_A1588__fzgx_obj_lbl_1_bss_6F244;
    s = fn_1_A1588__fzgx_obj_lbl_1_bss_6F2C4;
    s = *(u8 *)&fn_1_A1588__fzgx_obj_lbl_1_bss_6F2C8;
    s = *(u8 *)&fn_1_A1588__fzgx_obj_lbl_1_bss_6F2D8;
    s = fn_1_A1588__fzgx_obj_lbl_1_bss_6F316;
    s = fn_1_A1588__fzgx_obj_lbl_1_bss_6F317;
    s = *(u8 *)&fn_1_A1588__fzgx_pool_fzgx_pad_6F318;
    s = *(u8 *)&fn_1_A1588__fzgx_pool_fzgx_pad_6F319;
    s = fn_1_A1588__fzgx_obj_lbl_1_bss_6F31A;
    s = fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_1;
    s = *(u8 *)&fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_2;
    s = *(u8 *)&fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_6;
    s = *(u8 *)&fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_A;
    s = fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_E;
}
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

/* WARNING: compiler-diff device, not original code: opt_propagation off; removal changes 299 disassembly lines (sound/fn_1_A1964.c) */
#pragma opt_propagation off

static inline void setup(sptr h, u32 *handles, u8 id) {
 u32 flags;
 if (h == handles[0]) {
  flags = S_FLAGS; S_FLAGS = flags & ~4;
  if (flags & 1) S_VOLUME[0] = ((s16 *)&lbl_1_data_2D93C)[id];
  else {
   { f32 speed = lbl_1_rodata_42E0; f32 converted = ((s16 *)&lbl_1_data_2D93C)[id]; S_FADE0 = speed; S_TARGET0 = converted; }
  }
 }
 if (h == handles[1]) {
  flags = S_FLAGS; S_FLAGS = flags & ~8;
  if (flags & 2) S_VOLUME[1] = ((s16 *)&lbl_1_data_2D93C)[id];
  else {
   { f32 speed = lbl_1_rodata_42E4; f32 converted = ((s16 *)&lbl_1_data_2D93C)[id]; S_FADE1 = speed; S_TARGET1 = converted; }
  }
 }
 fn_8004D18C( (void *)((ADXTHandle *)(uptr)(h)), (char *)(uptr)(((uptr *)&lbl_1_data_2D7B8)[id]));
 flags = S_FLAGS;
 if (flags & 3) {
  if (flags & 1) S_TARGET0 = lbl_1_rodata_42E8;
  if (flags & 2) S_TARGET1 = lbl_1_rodata_42E8;
  fn_8004BF0C( (ADXTHandle *)(uptr)(h), -400);
 } else fn_8004BF0C( (ADXTHandle *)(uptr)(h), ((s16 *)&lbl_1_data_2D93C)[id]);
 S_TRACK = id;
}
void fn_1_A1964(u8 arg) {
 u32 *handles = (u32 *)S_HANDLES;
 s8 id;
 u32 h;
 if (!handles) return;
 if (arg >= 41) id = -1;
 else id = lbl_1_rodata_42FC[arg];
 if (id == -1) {
  h = handles[0];
  if (!S_DISABLED && h != 0 && h != -1) setup(h, handles, 66);
 } else {
  h = handles[0];
  if (!S_DISABLED && h != 0 && h != -1) setup(h, handles, id);
 }
}
#pragma opt_propagation reset
/* fzgx:end fn_1_A1964 */

/* fzgx:begin fn_1_A1CE8 */
void fn_1_A1CE8(u32 arg0) {
    s16 v;
    if (lbl_1_bss_6EAD0.unk_0 == NULL || (u8)arg0 >= 0x2D || lbl_1_bss_6F243 != 0) {
        return;
    }
    if (fn_8004C658( (ADXTHandle *)(uptr)(lbl_1_bss_6EAD0.unk_0->unk_0)) == 3) {
        if ((u8)arg0 < 0x29) {
            v = lbl_1_rodata_4328[(u8)arg0];
        } else if ((u8)arg0 == 0x29) {
            v = 0x100;
        } else if ((u8)arg0 == 0x2A) {
            v = 0;
        } else if ((u8)arg0 == 0x2B) {
            v = 0x200;
        } else if ((u8)arg0 == 0x2C) {
            v = 0x300;
        }
        fn_80067898(0xA8000000 | v);
        lbl_1_bss_6F243 = 1;
    }
}
/* fzgx:end fn_1_A1CE8 */

/* fzgx:begin fn_1_A1DCC */









/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
#ifdef __MWERKS__
u32 fn_1_A1588__fzgx_obj_lbl_1_bss_6EA98;
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6EA9C[0x8];
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6EAA4;
#else
FZGX_OWNER(lbl_1_bss_6EA98);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6EA98 (*(u32 *)(lbl_1_bss_6EA98__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6EA9C);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6EA9C (*(u8 (*)[8])(lbl_1_bss_6EA9C__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6EAA4);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6EAA4 (*(u8 *)(lbl_1_bss_6EAA4__fzgx_owner + 0x0))
#endif
u8 fn_1_A1588__fzgx_pool_fzgx_pad_6EAA5;
#ifdef __MWERKS__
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
#else
FZGX_OWNER(lbl_1_bss_6EAA6);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6EAA6 (*(u8 *)(lbl_1_bss_6EAA6__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6EAA8);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6EAA8 (*(u8 (*)[8])(lbl_1_bss_6EAA8__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6EAB0);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6EAB0 (*(u8 *)(lbl_1_bss_6EAB0__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6EAB4);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6EAB4 (*(u32 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x0))
#define fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_4 (*(u32 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x4))
#define fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_8 (*(f32 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x8))
#define fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_C (*(f32 *)(lbl_1_bss_6EAB4__fzgx_owner + 0xC))
#define fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_10 (*(u8 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x10))
#define fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_11 (*(u8 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x11))
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6EAC6 (*(s16 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x12))
#endif
uptr fn_1_A1588__lbl_1_bss_6EAC6__fzgx_offset_2;
#ifdef __MWERKS__
u32 fn_1_A1588__lbl_1_bss_6EAC6__fzgx_offset_6;
#else
FZGX_OWNER(lbl_1_bss_6EAB4);
#define fn_1_A1588__lbl_1_bss_6EAC6__fzgx_offset_6 (*(u32 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x18))
#endif
void **fn_1_A1588__fzgx_obj_lbl_1_bss_6EAD0;
u8 fn_1_A1588__lbl_1_bss_6EAD0__fzgx_offset_4[0x704];
#ifdef __MWERKS__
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
#else
FZGX_OWNER(lbl_1_bss_6F1D8);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6F1D8 (*(u8 *)(lbl_1_bss_6F1D8__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F1DC);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6F1DC (*(u32 *)(lbl_1_bss_6F1DC__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F1E0);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6F1E0 (*(u8 *)(lbl_1_bss_6F1E0__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F1E1);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6F1E1 (*(u8 *)(lbl_1_bss_6F1E1__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F1E4);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6F1E4 (*(u8 (*)[85])(lbl_1_bss_6F1E4__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F239);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6F239 (*(u8 *)(lbl_1_bss_6F239__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F23C);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6F23C (*(u8 (*)[7])(lbl_1_bss_6F23C__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F243);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6F243 (*(u8 *)(lbl_1_bss_6F243__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F244);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6F244 (*(u8 (*)[128])(lbl_1_bss_6F244__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F2C4);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6F2C4 (*(u8 *)(lbl_1_bss_6F2C4__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F2C8);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6F2C8 (*(u8 (*)[16])(lbl_1_bss_6F2C8__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F2D8);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6F2D8 (*(u8 (*)[62])(lbl_1_bss_6F2D8__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F316);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6F316 (*(u8 *)(lbl_1_bss_6F316__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F317);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6F317 (*(u8 *)(lbl_1_bss_6F317__fzgx_owner + 0x0))
#endif
u8 fn_1_A1588__fzgx_pool_fzgx_pad_6F318;
u8 fn_1_A1588__fzgx_pool_fzgx_pad_6F319;
#ifdef __MWERKS__
u8 fn_1_A1588__fzgx_obj_lbl_1_bss_6F31A;
u8 fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_1;
s16 fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_2[2];
f32 fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_6;
f32 fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_A;
u8 fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_E;
#else
FZGX_OWNER(lbl_1_bss_6F31A);
#define fn_1_A1588__fzgx_obj_lbl_1_bss_6F31A (*(u8 *)(lbl_1_bss_6F31A__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F31B);
#define fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_1 (*(u8 *)(lbl_1_bss_6F31B__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F31C);
#define fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_2 (*(s16 (*)[2])(lbl_1_bss_6F31C__fzgx_owner + 0x0))
#define fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_6 (*(f32 *)(lbl_1_bss_6F31C__fzgx_owner + 0x4))
#define fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_A (*(f32 *)(lbl_1_bss_6F31C__fzgx_owner + 0x8))
#define fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_E (*(u8 *)(lbl_1_bss_6F31C__fzgx_owner + 0xC))
#endif
#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
static void fn_1_A1DCC_fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fn_1_A1588__fzgx_obj_lbl_1_bss_6EA98;
    s = *(u8 *)&fn_1_A1588__fzgx_obj_lbl_1_bss_6EA9C;
    s = fn_1_A1588__fzgx_obj_lbl_1_bss_6EAA4;
    s = *(u8 *)&fn_1_A1588__fzgx_pool_fzgx_pad_6EAA5;
    s = fn_1_A1588__fzgx_obj_lbl_1_bss_6EAA6;
    s = *(u8 *)&fn_1_A1588__fzgx_obj_lbl_1_bss_6EAA8;
    s = fn_1_A1588__fzgx_obj_lbl_1_bss_6EAB0;
    s = *(u8 *)&fn_1_A1588__fzgx_obj_lbl_1_bss_6EAB4;
    s = *(u8 *)&fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_4;
    s = *(u8 *)&fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_8;
    s = *(u8 *)&fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_C;
    s = fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_10;
    s = fn_1_A1588__lbl_1_bss_6EAB4__fzgx_offset_11;
    s = *(u8 *)&fn_1_A1588__fzgx_obj_lbl_1_bss_6EAC6;
    s = *(u8 *)&fn_1_A1588__lbl_1_bss_6EAC6__fzgx_offset_2;
    s = *(u8 *)&fn_1_A1588__lbl_1_bss_6EAC6__fzgx_offset_6;
    s = *(u8 *)&fn_1_A1588__fzgx_obj_lbl_1_bss_6EAD0;
    s = *(u8 *)&fn_1_A1588__lbl_1_bss_6EAD0__fzgx_offset_4;
    s = fn_1_A1588__fzgx_obj_lbl_1_bss_6F1D8;
    s = *(u8 *)&fn_1_A1588__fzgx_obj_lbl_1_bss_6F1DC;
    s = fn_1_A1588__fzgx_obj_lbl_1_bss_6F1E0;
    s = fn_1_A1588__fzgx_obj_lbl_1_bss_6F1E1;
    s = *(u8 *)&fn_1_A1588__fzgx_obj_lbl_1_bss_6F1E4;
    s = fn_1_A1588__fzgx_obj_lbl_1_bss_6F239;
    s = *(u8 *)&fn_1_A1588__fzgx_obj_lbl_1_bss_6F23C;
    s = fn_1_A1588__fzgx_obj_lbl_1_bss_6F243;
    s = *(u8 *)&fn_1_A1588__fzgx_obj_lbl_1_bss_6F244;
    s = fn_1_A1588__fzgx_obj_lbl_1_bss_6F2C4;
    s = *(u8 *)&fn_1_A1588__fzgx_obj_lbl_1_bss_6F2C8;
    s = *(u8 *)&fn_1_A1588__fzgx_obj_lbl_1_bss_6F2D8;
    s = fn_1_A1588__fzgx_obj_lbl_1_bss_6F316;
    s = fn_1_A1588__fzgx_obj_lbl_1_bss_6F317;
    s = *(u8 *)&fn_1_A1588__fzgx_pool_fzgx_pad_6F318;
    s = *(u8 *)&fn_1_A1588__fzgx_pool_fzgx_pad_6F319;
    s = fn_1_A1588__fzgx_obj_lbl_1_bss_6F31A;
    s = fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_1;
    s = *(u8 *)&fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_2;
    s = *(u8 *)&fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_6;
    s = *(u8 *)&fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_A;
    s = fn_1_A1588__lbl_1_bss_6F31A__fzgx_offset_E;
}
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

static inline void play(u8 track) {
    void **handles = S_HANDLES;
    void *h = handles[0];
    u32 index;
    u32 flags;
    if (S_DISABLED || !h || h == (void *)-1) return;
    if (h == handles[0]) {
        u32 flags = S_FLAGS;
        S_FLAGS = flags & ~4;
        if (flags & 1) S_VOLUME[0] = ((s16 *)&lbl_1_data_2D93C)[track];
        else {
            f32 fade = lbl_1_rodata_42E0;
            f32 volume = ((s16 *)&lbl_1_data_2D93C)[track];
            S_FADE0 = fade;
            S_TARGET0 = volume;
        }
    }
    if (h == handles[1]) {
        u32 flags = S_FLAGS;
        S_FLAGS = flags & ~8;
        if (flags & 2) {
            S_VOLUME[1] = ((s16 *)&lbl_1_data_2D93C)[track];
        } else {
            f32 fade = lbl_1_rodata_42E4;
            f32 volume = ((s16 *)&lbl_1_data_2D93C)[track];
            S_FADE1 = fade;
            S_TARGET1 = volume;
        }
    }
    index = track;
    fn_8004D18C(h, ((const char **)&lbl_1_data_2D7B8)[track]);
    flags = S_FLAGS;
    if (flags & 3) {
        if (flags & 1) S_TARGET0 = lbl_1_rodata_42E8;
        if (flags & 2) S_TARGET1 = lbl_1_rodata_42E8;
        fn_8004BF0C( (ADXTHandle *)(void *)(h), -400);
    } else {
        fn_8004BF0C( (ADXTHandle *)(void *)(h), ((s16 *)&lbl_1_data_2D93C)[index]);
    }
    S_TRACK = track;
}
/* WARNING: compiler-diff device, not original code: opt_dead_assignments off; removal changes 112 disassembly lines (sound/fn_1_A1DCC.c) */
#pragma opt_dead_assignments off
void fn_1_A1DCC(u8 arg0) {
    s8 track;
    /* All guards share the retail epilogue. */
    if (lbl_1_bss_960 == 10 || !S_HANDLES || (s32)fn_1_F2F34() != 0) goto end;
    S_TRACK = 255;
    if (arg0 > 45) track = -1;
    else if (lbl_1_bss_8CA24 || lbl_1_bss_8B5F0) track = 44;
    else if (lbl_1_bss_8B5F1) track = 43;
    else track = ((lbl_1_rodata_437C)[arg0]);
    if (track == -1) {
        if (++S_CYCLE > 5) S_CYCLE = 0;
        play(lbl_1_rodata_43AC[S_CYCLE]);
    } else {
        play(track);
    }
end:
    return;
}

#pragma opt_dead_assignments reset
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
/* fzgx:end fn_1_A1DCC */

/* fzgx:begin fn_1_A2210 */

typedef struct {
    s8 id;      /* voice line index, -1 = none */
    u8 pad;
    s16 se;     /* sound effect id */
} fn_1_A2210_CueEntry;

/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
#ifdef __MWERKS__
u32 fn_1_A2210__fzgx_obj_lbl_1_bss_6EA98;
u32 fn_1_A2210__fzgx_obj_lbl_1_bss_6EA9C[2];
#else
FZGX_OWNER(lbl_1_bss_6EA98);
#define fn_1_A2210__fzgx_obj_lbl_1_bss_6EA98 (*(u32 *)(lbl_1_bss_6EA98__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6EA9C);
#define fn_1_A2210__fzgx_obj_lbl_1_bss_6EA9C (*(u32 (*)[2])(lbl_1_bss_6EA9C__fzgx_owner + 0x0))
#endif
u8 fn_1_A2210__lbl_1_bss_6EAA4;
u8 fn_1_A2210__fzgx_pool_lbl_1_bss_6EA98_gap_6EAA5;
s8 fn_1_A2210__lbl_1_bss_6EAA6;
u8 fn_1_A2210__fzgx_pool_lbl_1_bss_6EA98_gap_6EAA7;
u8 fn_1_A2210__lbl_1_bss_6EAA8[8];
u8 fn_1_A2210__lbl_1_bss_6EAB0;
u8 fn_1_A2210__fzgx_pool_lbl_1_bss_6EA98_gap_6EAB1;
u16 fn_1_A2210__fzgx_pool_lbl_1_bss_6EA98_gap_6EAB1_fill_6EAB2;
#ifdef __MWERKS__
u32 fn_1_A2210__fzgx_obj_lbl_1_bss_6EAB4;
u32 fn_1_A2210__lbl_1_bss_6EAB4__fzgx_offset_4;
f32 fn_1_A2210__lbl_1_bss_6EAB4__fzgx_offset_8;
f32 fn_1_A2210__lbl_1_bss_6EAB4__fzgx_offset_C;
u8 fn_1_A2210__lbl_1_bss_6EAB4__fzgx_offset_10;
u8 fn_1_A2210__lbl_1_bss_6EAB4__fzgx_offset_11;
u16 fn_1_A2210__fzgx_obj_lbl_1_bss_6EAC6;
u32 fn_1_A2210__lbl_1_bss_6EAC6__fzgx_offset_2[2];
#else
FZGX_OWNER(lbl_1_bss_6EAB4);
#define fn_1_A2210__fzgx_obj_lbl_1_bss_6EAB4 (*(u32 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x0))
#define fn_1_A2210__lbl_1_bss_6EAB4__fzgx_offset_4 (*(u32 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x4))
#define fn_1_A2210__lbl_1_bss_6EAB4__fzgx_offset_8 (*(f32 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x8))
#define fn_1_A2210__lbl_1_bss_6EAB4__fzgx_offset_C (*(f32 *)(lbl_1_bss_6EAB4__fzgx_owner + 0xC))
#define fn_1_A2210__lbl_1_bss_6EAB4__fzgx_offset_10 (*(u8 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x10))
#define fn_1_A2210__lbl_1_bss_6EAB4__fzgx_offset_11 (*(u8 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x11))
#define fn_1_A2210__fzgx_obj_lbl_1_bss_6EAC6 (*(u16 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x12))
#define fn_1_A2210__lbl_1_bss_6EAC6__fzgx_offset_2 (*(u32 (*)[2])(lbl_1_bss_6EAB4__fzgx_owner + 0x14))
#endif
uptr *fn_1_A2210__fzgx_obj_lbl_1_bss_6EAD0;
u32 fn_1_A2210__lbl_1_bss_6EAD0__fzgx_offset_4[449];
#ifdef __MWERKS__
u8 fn_1_A2210__fzgx_obj_lbl_1_bss_6F1D8;
#else
FZGX_OWNER(lbl_1_bss_6F1D8);
#define fn_1_A2210__fzgx_obj_lbl_1_bss_6F1D8 (*(u8 *)(lbl_1_bss_6F1D8__fzgx_owner + 0x0))
#endif
u8 fn_1_A2210__fzgx_pool_lbl_1_bss_6EA98_gap_6F1D9;
u16 fn_1_A2210__fzgx_pool_lbl_1_bss_6EA98_gap_6F1D9_fill_6F1DA;
#ifdef __MWERKS__
u32 fn_1_A2210__fzgx_obj_lbl_1_bss_6F1DC;
u8 fn_1_A2210__fzgx_obj_lbl_1_bss_6F1E0;
#else
FZGX_OWNER(lbl_1_bss_6F1DC);
#define fn_1_A2210__fzgx_obj_lbl_1_bss_6F1DC (*(u32 *)(lbl_1_bss_6F1DC__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F1E0);
#define fn_1_A2210__fzgx_obj_lbl_1_bss_6F1E0 (*(u8 *)(lbl_1_bss_6F1E0__fzgx_owner + 0x0))
#endif
u8 fn_1_A2210__lbl_1_bss_6F1E1;
u16 fn_1_A2210__fzgx_pool_lbl_1_bss_6EA98_gap_6F1E2;
#ifdef __MWERKS__
u32 fn_1_A2210__fzgx_obj_lbl_1_bss_6F1E4[21];
u8 fn_1_A2210__lbl_1_bss_6F1E4__fzgx_offset_54;
#else
FZGX_OWNER(lbl_1_bss_6F1E4);
#define fn_1_A2210__fzgx_obj_lbl_1_bss_6F1E4 (*(u32 (*)[21])(lbl_1_bss_6F1E4__fzgx_owner + 0x0))
#define fn_1_A2210__lbl_1_bss_6F1E4__fzgx_offset_54 (*(u8 *)(lbl_1_bss_6F1E4__fzgx_owner + 0x54))
#endif
u8 fn_1_A2210__lbl_1_bss_6F239;
u16 fn_1_A2210__fzgx_pool_lbl_1_bss_6EA98_gap_6F23A;
u32 fn_1_A2210__lbl_1_bss_6F23C;
#ifdef __MWERKS__
u16 fn_1_A2210__lbl_1_bss_6F23C__fzgx_offset_4;
u8 fn_1_A2210__lbl_1_bss_6F23C__fzgx_offset_6;
u8 fn_1_A2210__fzgx_obj_lbl_1_bss_6F243;
#else
FZGX_OWNER(lbl_1_bss_6F23C);
#define fn_1_A2210__lbl_1_bss_6F23C__fzgx_offset_4 (*(u16 *)(lbl_1_bss_6F23C__fzgx_owner + 0x4))
#define fn_1_A2210__lbl_1_bss_6F23C__fzgx_offset_6 (*(u8 *)(lbl_1_bss_6F23C__fzgx_owner + 0x6))
FZGX_OWNER(lbl_1_bss_6F243);
#define fn_1_A2210__fzgx_obj_lbl_1_bss_6F243 (*(u8 *)(lbl_1_bss_6F243__fzgx_owner + 0x0))
#endif
u32 fn_1_A2210__lbl_1_bss_6F244[32];
u8 fn_1_A2210__lbl_1_bss_6F2C4;
u8 fn_1_A2210__fzgx_pool_lbl_1_bss_6EA98_gap_6F2C5;
u16 fn_1_A2210__fzgx_pool_lbl_1_bss_6EA98_gap_6F2C5_fill_6F2C6;
u32 fn_1_A2210__lbl_1_bss_6F2C8[4];
u8 fn_1_A2210__lbl_1_bss_6F2D8[0x3C];
#ifdef __MWERKS__
u16 fn_1_A2210__lbl_1_bss_6F2D8__fzgx_offset_3C;
#else
FZGX_OWNER(lbl_1_bss_6F2D8);
#define fn_1_A2210__lbl_1_bss_6F2D8__fzgx_offset_3C (*(u16 *)(lbl_1_bss_6F2D8__fzgx_owner + 0x3C))
#endif
u8 fn_1_A2210__lbl_1_bss_6F316;
u8 fn_1_A2210__lbl_1_bss_6F317;
u16 fn_1_A2210__fzgx_pool_lbl_1_bss_6EA98_gap_6F318;
#ifdef __MWERKS__
u8 fn_1_A2210__lbl_1_bss_6F318__fzgx_offset_2;
u8 fn_1_A2210__lbl_1_bss_6F31A__fzgx_offset_1;
s16 fn_1_A2210__lbl_1_bss_6F31A__fzgx_offset_2[2];
f32 fn_1_A2210__lbl_1_bss_6F31A__fzgx_offset_6;  /* retail addresses both floats base-relative: two scalars, not an array */
f32 fn_1_A2210__lbl_1_bss_6F31A__fzgx_offset_A;
u32 fn_1_A2210__lbl_1_bss_6F31A__fzgx_offset_E[31];
#else
FZGX_OWNER(lbl_1_bss_6F31A);
#define fn_1_A2210__lbl_1_bss_6F318__fzgx_offset_2 (*(u8 *)(lbl_1_bss_6F31A__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F31B);
#define fn_1_A2210__lbl_1_bss_6F31A__fzgx_offset_1 (*(u8 *)(lbl_1_bss_6F31B__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F31C);
#define fn_1_A2210__lbl_1_bss_6F31A__fzgx_offset_2 (*(s16 (*)[2])(lbl_1_bss_6F31C__fzgx_owner + 0x0))
#define fn_1_A2210__lbl_1_bss_6F31A__fzgx_offset_6 (*(f32 *)(lbl_1_bss_6F31C__fzgx_owner + 0x4))
#define fn_1_A2210__lbl_1_bss_6F31A__fzgx_offset_A (*(f32 *)(lbl_1_bss_6F31C__fzgx_owner + 0x8))
#define fn_1_A2210__lbl_1_bss_6F31A__fzgx_offset_E (*(u32 (*)[31])(lbl_1_bss_6F31C__fzgx_owner + 0xC))
#endif

#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
static void fn_1_A2210_fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fn_1_A2210__fzgx_obj_lbl_1_bss_6EA98;
    s = *(u8 *)&fn_1_A2210__fzgx_obj_lbl_1_bss_6EA9C;
    s = fn_1_A2210__lbl_1_bss_6EAA4;
    s = *(u8 *)&fn_1_A2210__fzgx_pool_lbl_1_bss_6EA98_gap_6EAA5;
    s = fn_1_A2210__lbl_1_bss_6EAA6;
    s = *(u8 *)&fn_1_A2210__fzgx_pool_lbl_1_bss_6EA98_gap_6EAA7;
    s = *(u8 *)&fn_1_A2210__lbl_1_bss_6EAA8;
    s = fn_1_A2210__lbl_1_bss_6EAB0;
    s = *(u8 *)&fn_1_A2210__fzgx_pool_lbl_1_bss_6EA98_gap_6EAB1;
    s = *(u8 *)&fn_1_A2210__fzgx_pool_lbl_1_bss_6EA98_gap_6EAB1_fill_6EAB2;
    s = *(u8 *)&fn_1_A2210__fzgx_obj_lbl_1_bss_6EAB4;
    s = *(u8 *)&fn_1_A2210__lbl_1_bss_6EAB4__fzgx_offset_4;
    s = *(u8 *)&fn_1_A2210__lbl_1_bss_6EAB4__fzgx_offset_8;
    s = *(u8 *)&fn_1_A2210__lbl_1_bss_6EAB4__fzgx_offset_C;
    s = fn_1_A2210__lbl_1_bss_6EAB4__fzgx_offset_10;
    s = fn_1_A2210__lbl_1_bss_6EAB4__fzgx_offset_11;
    s = *(u8 *)&fn_1_A2210__fzgx_obj_lbl_1_bss_6EAC6;
    s = *(u8 *)&fn_1_A2210__lbl_1_bss_6EAC6__fzgx_offset_2;
    s = *(u8 *)&fn_1_A2210__fzgx_obj_lbl_1_bss_6EAD0;
    s = *(u8 *)&fn_1_A2210__lbl_1_bss_6EAD0__fzgx_offset_4;
    s = fn_1_A2210__fzgx_obj_lbl_1_bss_6F1D8;
    s = *(u8 *)&fn_1_A2210__fzgx_pool_lbl_1_bss_6EA98_gap_6F1D9;
    s = *(u8 *)&fn_1_A2210__fzgx_pool_lbl_1_bss_6EA98_gap_6F1D9_fill_6F1DA;
    s = *(u8 *)&fn_1_A2210__fzgx_obj_lbl_1_bss_6F1DC;
    s = fn_1_A2210__fzgx_obj_lbl_1_bss_6F1E0;
    s = fn_1_A2210__lbl_1_bss_6F1E1;
    s = *(u8 *)&fn_1_A2210__fzgx_pool_lbl_1_bss_6EA98_gap_6F1E2;
    s = *(u8 *)&fn_1_A2210__fzgx_obj_lbl_1_bss_6F1E4;
    s = fn_1_A2210__lbl_1_bss_6F1E4__fzgx_offset_54;
    s = fn_1_A2210__lbl_1_bss_6F239;
    s = *(u8 *)&fn_1_A2210__fzgx_pool_lbl_1_bss_6EA98_gap_6F23A;
    s = *(u8 *)&fn_1_A2210__lbl_1_bss_6F23C;
    s = *(u8 *)&fn_1_A2210__lbl_1_bss_6F23C__fzgx_offset_4;
    s = fn_1_A2210__lbl_1_bss_6F23C__fzgx_offset_6;
    s = fn_1_A2210__fzgx_obj_lbl_1_bss_6F243;
    s = *(u8 *)&fn_1_A2210__lbl_1_bss_6F244;
    s = fn_1_A2210__lbl_1_bss_6F2C4;
    s = *(u8 *)&fn_1_A2210__fzgx_pool_lbl_1_bss_6EA98_gap_6F2C5;
    s = *(u8 *)&fn_1_A2210__fzgx_pool_lbl_1_bss_6EA98_gap_6F2C5_fill_6F2C6;
    s = *(u8 *)&fn_1_A2210__lbl_1_bss_6F2C8;
    s = *(u8 *)&fn_1_A2210__lbl_1_bss_6F2D8;
    s = *(u8 *)&fn_1_A2210__lbl_1_bss_6F2D8__fzgx_offset_3C;
    s = fn_1_A2210__lbl_1_bss_6F316;
    s = fn_1_A2210__lbl_1_bss_6F317;
    s = *(u8 *)&fn_1_A2210__fzgx_pool_lbl_1_bss_6EA98_gap_6F318;
    s = fn_1_A2210__lbl_1_bss_6F318__fzgx_offset_2;
    s = fn_1_A2210__lbl_1_bss_6F31A__fzgx_offset_1;
    s = *(u8 *)&fn_1_A2210__lbl_1_bss_6F31A__fzgx_offset_2;
    s = *(u8 *)&fn_1_A2210__lbl_1_bss_6F31A__fzgx_offset_6;
    s = *(u8 *)&fn_1_A2210__lbl_1_bss_6F31A__fzgx_offset_A;
    s = *(u8 *)&fn_1_A2210__lbl_1_bss_6F31A__fzgx_offset_E;
}
#pragma section code_type ".text"
#endif

void fn_1_A2210(u8 cue)
{
    uptr handle;
    s16 se;
    s8 id;
    uptr *handles;
    u32 flags;
    const fn_1_A2210_CueEntry *entry;

    if (fn_1_A2210__fzgx_obj_lbl_1_bss_6EAD0 == NULL) {
        return;
    }
    if (lbl_1_bss_8CA24) {
        return;
    }
    if (lbl_1_bss_8B5F0) {
        return;
    }
    if (lbl_1_bss_8B5F1 || fn_1_A2210__lbl_1_bss_6F23C__fzgx_offset_6) {
        return;
    }
    if ((s32)fn_1_F2F34() != 0) {
        return;
    }
    if (fn_8004C658((ADXTHandle *)fn_1_A2210__fzgx_obj_lbl_1_bss_6EAD0[0]) != 3) {
        return;
    }

    if (cue > 0x2D) {
        id = -1;
        se = -1;
    } else {
        entry = (const fn_1_A2210_CueEntry *)lbl_1_rodata_43B4;
        id = entry[cue].id;
        se = entry[cue].se;
    }

    if (id != -1) {
        handles = fn_1_A2210__fzgx_obj_lbl_1_bss_6EAD0;
        handle = handles[1];
        if (!fn_1_A2210__lbl_1_bss_6F318__fzgx_offset_2 && handle != 0 && handle != 0xFFFFFFFF) {
            if (handle == handles[0]) {
                flags = fn_1_A2210__fzgx_obj_lbl_1_bss_6EAB4;
                fn_1_A2210__fzgx_obj_lbl_1_bss_6EAB4 = flags & ~4;
                if (flags & 1) {
                    fn_1_A2210__lbl_1_bss_6F31A__fzgx_offset_2[0] = lbl_1_data_2D93C[(u8)id];
                } else {
                    s32 v = lbl_1_data_2D93C[(u8)id];
                    fn_1_A2210__lbl_1_bss_6EAB4__fzgx_offset_8 = lbl_1_rodata_42E0;
                    fn_1_A2210__lbl_1_bss_6F31A__fzgx_offset_6 = v;
                }
            }
            if (handle == handles[1]) {
                flags = fn_1_A2210__fzgx_obj_lbl_1_bss_6EAB4;
                fn_1_A2210__fzgx_obj_lbl_1_bss_6EAB4 = flags & ~8;
                if (flags & 2) {
                    fn_1_A2210__lbl_1_bss_6F31A__fzgx_offset_2[1] = lbl_1_data_2D93C[(u8)id];
                } else {
                    fn_1_A2210__lbl_1_bss_6EAB4__fzgx_offset_C = lbl_1_rodata_42E4;
                    fn_1_A2210__lbl_1_bss_6F31A__fzgx_offset_A = lbl_1_data_2D93C[(u8)id];
                }
            }
            fn_8004D18C((void *)handle, lbl_1_data_2D7B8[(u8)id]);
            flags = fn_1_A2210__fzgx_obj_lbl_1_bss_6EAB4;
            if (flags & 3) {
                if (flags & 1) {
                    fn_1_A2210__lbl_1_bss_6F31A__fzgx_offset_6 = lbl_1_rodata_42E8;
                }
                if (flags & 2) {
                    fn_1_A2210__lbl_1_bss_6F31A__fzgx_offset_A = lbl_1_rodata_42E8;
                }
                fn_8004BF0C((ADXTHandle *)handle, -400);
            } else {
                fn_8004BF0C((ADXTHandle *)handle, lbl_1_data_2D93C[(u8)id]);
            }
            fn_1_A2210__lbl_1_bss_6EAB4__fzgx_offset_10 = id;
        }
        ADXT_Pause((ADXTHandle *)fn_1_A2210__fzgx_obj_lbl_1_bss_6EAD0[1], 1);
        fn_80067898(se | 0xA8000000);
    }
    flags = fn_1_A2210__lbl_1_bss_6F23C;
    fn_1_A2210__lbl_1_bss_6F23C__fzgx_offset_6 = 1;
    fn_1_A2210__lbl_1_bss_6F23C = flags | 0x20;
}
/* fzgx:end fn_1_A2210 */

/* fzgx:begin fn_1_A24CC */

typedef struct {
    ADXTHandle *unk_0;
    ADXTHandle *unk_4;
} fn_1_A24CC_AdxPair;

typedef struct {
    u8 pad_0[0x38];
    fn_1_A24CC_AdxPair *unk_38;
    u8 pad_3C[0x748 - 0x3C];
    u8 unk_748;
    u8 unk_749;
    u8 pad_74A[0x7A4 - 0x74A];
    u32 unk_7A4;
} fn_1_A24CC_SoundState;

typedef struct {
    u8 pad_0[0x118];
    s32 unk_118;
} fn_1_A24CC_Entry;

typedef struct {
    u8 pad_0[4];
    u8 unk_4;
    u8 unk_5;
    u8 unk_6;
    u8 pad_7[7];
    u8 ids[30];
    fn_1_A24CC_Entry *entries[30];
    u8 pad_A4[0x14C0 - 0xA4];
} fn_1_A24CC_RaceInfo;

/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
#ifdef __MWERKS__
u32 fn_1_A24CC__fzgx_obj_lbl_1_bss_6EA98;
u32 fn_1_A24CC__fzgx_obj_lbl_1_bss_6EA9C[2];
#else
FZGX_OWNER(lbl_1_bss_6EA98);
#define fn_1_A24CC__fzgx_obj_lbl_1_bss_6EA98 (*(u32 *)(lbl_1_bss_6EA98__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6EA9C);
#define fn_1_A24CC__fzgx_obj_lbl_1_bss_6EA9C (*(u32 (*)[2])(lbl_1_bss_6EA9C__fzgx_owner + 0x0))
#endif
u8 fn_1_A24CC__lbl_1_bss_6EAA4;
u8 fn_1_A24CC__fzgx_pool_lbl_1_bss_6EA98_gap_6EAA5;
s8 fn_1_A24CC__lbl_1_bss_6EAA6;
u8 fn_1_A24CC__fzgx_pool_lbl_1_bss_6EA98_gap_6EAA7;
u8 fn_1_A24CC__lbl_1_bss_6EAA8[8];
u8 fn_1_A24CC__lbl_1_bss_6EAB0;
u8 fn_1_A24CC__fzgx_pool_lbl_1_bss_6EA98_gap_6EAB1;
u16 fn_1_A24CC__fzgx_pool_lbl_1_bss_6EA98_gap_6EAB1_fill_6EAB2;
#ifdef __MWERKS__
u32 fn_1_A24CC__fzgx_obj_lbl_1_bss_6EAB4[4];
#else
FZGX_OWNER(lbl_1_bss_6EAB4);
#define fn_1_A24CC__fzgx_obj_lbl_1_bss_6EAB4 (*(u32 (*)[4])(lbl_1_bss_6EAB4__fzgx_owner + 0x0))
#endif
u16 fn_1_A24CC__fzgx_pool_lbl_1_bss_6EAB4_fill_6EAC4;
#ifdef __MWERKS__
u16 fn_1_A24CC__fzgx_obj_lbl_1_bss_6EAC6;
#else
FZGX_OWNER(lbl_1_bss_6EAB4);
#define fn_1_A24CC__fzgx_obj_lbl_1_bss_6EAC6 (*(u16 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x12))
#endif
u32 fn_1_A24CC__fzgx_pool_lbl_1_bss_6EAC6_fill_6EAC8[2];
fn_1_A24CC_AdxPair *fn_1_A24CC__fzgx_obj_lbl_1_bss_6EAD0;
u32 fn_1_A24CC__fzgx_pool_lbl_1_bss_6EAD0_fill_6EAD4[449];
#ifdef __MWERKS__
u8 fn_1_A24CC__fzgx_obj_lbl_1_bss_6F1D8;
#else
FZGX_OWNER(lbl_1_bss_6F1D8);
#define fn_1_A24CC__fzgx_obj_lbl_1_bss_6F1D8 (*(u8 *)(lbl_1_bss_6F1D8__fzgx_owner + 0x0))
#endif
u8 fn_1_A24CC__fzgx_pool_lbl_1_bss_6EA98_gap_6F1D9;
u16 fn_1_A24CC__fzgx_pool_lbl_1_bss_6EA98_gap_6F1D9_fill_6F1DA;
#ifdef __MWERKS__
u32 fn_1_A24CC__fzgx_obj_lbl_1_bss_6F1DC;
u8 fn_1_A24CC__fzgx_obj_lbl_1_bss_6F1E0;
#else
FZGX_OWNER(lbl_1_bss_6F1DC);
#define fn_1_A24CC__fzgx_obj_lbl_1_bss_6F1DC (*(u32 *)(lbl_1_bss_6F1DC__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F1E0);
#define fn_1_A24CC__fzgx_obj_lbl_1_bss_6F1E0 (*(u8 *)(lbl_1_bss_6F1E0__fzgx_owner + 0x0))
#endif
u8 fn_1_A24CC__lbl_1_bss_6F1E1;
u16 fn_1_A24CC__fzgx_pool_lbl_1_bss_6EA98_gap_6F1E2;
#ifdef __MWERKS__
u32 fn_1_A24CC__fzgx_obj_lbl_1_bss_6F1E4[21];
#else
FZGX_OWNER(lbl_1_bss_6F1E4);
#define fn_1_A24CC__fzgx_obj_lbl_1_bss_6F1E4 (*(u32 (*)[21])(lbl_1_bss_6F1E4__fzgx_owner + 0x0))
#endif
u8 fn_1_A24CC__fzgx_pool_lbl_1_bss_6F1E4_fill_6F238;
u8 fn_1_A24CC__lbl_1_bss_6F239;
u16 fn_1_A24CC__fzgx_pool_lbl_1_bss_6EA98_gap_6F23A;
u32 fn_1_A24CC__lbl_1_bss_6F23C;
u16 fn_1_A24CC__fzgx_pool_lbl_1_bss_6F23C_fill_6F240;
u8 fn_1_A24CC__fzgx_pool_lbl_1_bss_6F23C_fill_6F242;

#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
static void fn_1_A24CC_fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fn_1_A24CC__fzgx_obj_lbl_1_bss_6EA98;
    s = *(u8 *)&fn_1_A24CC__fzgx_obj_lbl_1_bss_6EA9C;
    s = fn_1_A24CC__lbl_1_bss_6EAA4;
    s = *(u8 *)&fn_1_A24CC__fzgx_pool_lbl_1_bss_6EA98_gap_6EAA5;
    s = fn_1_A24CC__lbl_1_bss_6EAA6;
    s = *(u8 *)&fn_1_A24CC__fzgx_pool_lbl_1_bss_6EA98_gap_6EAA7;
    s = *(u8 *)&fn_1_A24CC__lbl_1_bss_6EAA8;
    s = fn_1_A24CC__lbl_1_bss_6EAB0;
    s = *(u8 *)&fn_1_A24CC__fzgx_pool_lbl_1_bss_6EA98_gap_6EAB1;
    s = *(u8 *)&fn_1_A24CC__fzgx_pool_lbl_1_bss_6EA98_gap_6EAB1_fill_6EAB2;
    s = *(u8 *)&fn_1_A24CC__fzgx_obj_lbl_1_bss_6EAB4;
    s = *(u8 *)&fn_1_A24CC__fzgx_pool_lbl_1_bss_6EAB4_fill_6EAC4;
    s = *(u8 *)&fn_1_A24CC__fzgx_obj_lbl_1_bss_6EAC6;
    s = *(u8 *)&fn_1_A24CC__fzgx_pool_lbl_1_bss_6EAC6_fill_6EAC8;
    s = *(u8 *)&fn_1_A24CC__fzgx_obj_lbl_1_bss_6EAD0;
    s = *(u8 *)&fn_1_A24CC__fzgx_pool_lbl_1_bss_6EAD0_fill_6EAD4;
    s = fn_1_A24CC__fzgx_obj_lbl_1_bss_6F1D8;
    s = *(u8 *)&fn_1_A24CC__fzgx_pool_lbl_1_bss_6EA98_gap_6F1D9;
    s = *(u8 *)&fn_1_A24CC__fzgx_pool_lbl_1_bss_6EA98_gap_6F1D9_fill_6F1DA;
    s = *(u8 *)&fn_1_A24CC__fzgx_obj_lbl_1_bss_6F1DC;
    s = fn_1_A24CC__fzgx_obj_lbl_1_bss_6F1E0;
    s = fn_1_A24CC__lbl_1_bss_6F1E1;
    s = *(u8 *)&fn_1_A24CC__fzgx_pool_lbl_1_bss_6EA98_gap_6F1E2;
    s = *(u8 *)&fn_1_A24CC__fzgx_obj_lbl_1_bss_6F1E4;
    s = *(u8 *)&fn_1_A24CC__fzgx_pool_lbl_1_bss_6F1E4_fill_6F238;
    s = fn_1_A24CC__lbl_1_bss_6F239;
    s = *(u8 *)&fn_1_A24CC__fzgx_pool_lbl_1_bss_6EA98_gap_6F23A;
    s = *(u8 *)&fn_1_A24CC__lbl_1_bss_6F23C;
    s = *(u8 *)&fn_1_A24CC__fzgx_pool_lbl_1_bss_6F23C_fill_6F240;
    s = *(u8 *)&fn_1_A24CC__fzgx_pool_lbl_1_bss_6F23C_fill_6F242;
}
#pragma section code_type ".text"
#endif

void fn_1_A24CC(void) {
    
    fn_1_A24CC_RaceInfo info;
    fn_1_A24CC_Entry *entry;
    s32 id;
    u32 i;
    u8 first;
    s8 slot;
    u32 flags;

    if (lbl_1_bss_960 != 2 && lbl_1_bss_960 != 9) {
        return;
    }
    if (fn_1_3F0C8() != 0x29) {
        return;
    }
    fn_1_3EF14(&info);
    if (lbl_1_bss_8CA24 != 0 || lbl_1_bss_8B5F0 != 0 || lbl_1_bss_8B5F1 != 0 || info.unk_5 == 3 ||
        info.unk_5 == 4 || info.unk_4 == 1) {
        return;
    }
    if ((s32)fn_1_F2F34() != 0) {
        return;
    }

    first = info.unk_6;
    for (i = 0; i < 30; i++) {
        id = info.ids[i];
        flags = fn_1_864E8(id);
        entry = info.entries[i];
        if (!(flags & 0x200)) {
            break;
        }
    }

    if (first > 0x2D) {
        slot = -1;
    } else {
        slot = lbl_1_rodata_43B4[first * 4];
    }

    if (id == 0xFF) {
        return;
    }
    if (entry->unk_118 == (u8)(info.unk_4 - 1) && fn_1_A24CC__fzgx_obj_lbl_1_bss_6F1E0 != 0 && fn_1_A24CC__lbl_1_bss_6F1E1 != 0 && slot != -1) {
        ADXT_Stop(fn_1_A24CC__fzgx_obj_lbl_1_bss_6EAD0->unk_0);
        ADXT_Pause(fn_1_A24CC__fzgx_obj_lbl_1_bss_6EAD0->unk_4, 0);
        flags = fn_1_A24CC__lbl_1_bss_6F23C;
        fn_1_A24CC__lbl_1_bss_6F1E1 = 0;
        fn_1_A24CC__lbl_1_bss_6F23C = flags & ~0x20;
    }
    fn_1_A24CC__fzgx_obj_lbl_1_bss_6F1E0 = 0;
}
/* fzgx:end fn_1_A24CC */

/* fzgx:begin fn_1_A266C */

typedef struct {
    ADXTHandle *unk_0;
    ADXTHandle *unk_4;
} fn_1_A266C_Streams;

typedef struct {
    u8 pad_0[0x2];
    s8 unk_2;
    u8 pad_3[0x11];
} fn_1_A266C_FadeEntry;

/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
#ifdef __MWERKS__
u32 fn_1_A266C__fzgx_obj_lbl_1_bss_6EA98;
u32 fn_1_A266C__fzgx_obj_lbl_1_bss_6EA9C[2];
#else
FZGX_OWNER(lbl_1_bss_6EA98);
#define fn_1_A266C__fzgx_obj_lbl_1_bss_6EA98 (*(u32 *)(lbl_1_bss_6EA98__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6EA9C);
#define fn_1_A266C__fzgx_obj_lbl_1_bss_6EA9C (*(u32 (*)[2])(lbl_1_bss_6EA9C__fzgx_owner + 0x0))
#endif
u8 fn_1_A266C__lbl_1_bss_6EAA4;
u8 fn_1_A266C__fzgx_pool_lbl_1_bss_6EA98_gap_6EAA5;
s8 fn_1_A266C__lbl_1_bss_6EAA6;
u8 fn_1_A266C__fzgx_pool_lbl_1_bss_6EA98_gap_6EAA7;
u8 fn_1_A266C__lbl_1_bss_6EAA8[8];
u8 fn_1_A266C__lbl_1_bss_6EAB0;
u8 fn_1_A266C__fzgx_pool_lbl_1_bss_6EA98_gap_6EAB1;
u16 fn_1_A266C__fzgx_pool_lbl_1_bss_6EA98_gap_6EAB2;
#ifdef __MWERKS__
u32 fn_1_A266C__fzgx_obj_lbl_1_bss_6EAB4;                 /* fade flags */
u16 fn_1_A266C__lbl_1_bss_6EAB4__fzgx_offset_4;
u16 fn_1_A266C__lbl_1_bss_6EAB4__fzgx_offset_6;
f32 fn_1_A266C__lbl_1_bss_6EAB4__fzgx_offset_8;           /* stream 0 fade step */
f32 fn_1_A266C__lbl_1_bss_6EAB4__fzgx_offset_C;           /* stream 1 fade step */
u8 fn_1_A266C__lbl_1_bss_6EAB4__fzgx_offset_10;
u8 fn_1_A266C__lbl_1_bss_6EAB4__fzgx_offset_11;
u8 fn_1_A266C__fzgx_obj_lbl_1_bss_6EAC6;
u8 fn_1_A266C__lbl_1_bss_6EAC6__fzgx_offset_1;
#else
FZGX_OWNER(lbl_1_bss_6EAB4);
#define fn_1_A266C__fzgx_obj_lbl_1_bss_6EAB4 (*(u32 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x0))
#define fn_1_A266C__lbl_1_bss_6EAB4__fzgx_offset_4 (*(u16 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x4))
#define fn_1_A266C__lbl_1_bss_6EAB4__fzgx_offset_6 (*(u16 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x6))
#define fn_1_A266C__lbl_1_bss_6EAB4__fzgx_offset_8 (*(f32 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x8))
#define fn_1_A266C__lbl_1_bss_6EAB4__fzgx_offset_C (*(f32 *)(lbl_1_bss_6EAB4__fzgx_owner + 0xC))
#define fn_1_A266C__lbl_1_bss_6EAB4__fzgx_offset_10 (*(u8 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x10))
#define fn_1_A266C__lbl_1_bss_6EAB4__fzgx_offset_11 (*(u8 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x11))
#define fn_1_A266C__fzgx_obj_lbl_1_bss_6EAC6 (*(u8 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x12))
#define fn_1_A266C__lbl_1_bss_6EAC6__fzgx_offset_1 (*(u8 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x13))
#endif
uptr fn_1_A266C__lbl_1_bss_6EAC6__fzgx_offset_2;
#ifdef __MWERKS__
u32 fn_1_A266C__lbl_1_bss_6EAC6__fzgx_offset_6;
#else
FZGX_OWNER(lbl_1_bss_6EAB4);
#define fn_1_A266C__lbl_1_bss_6EAC6__fzgx_offset_6 (*(u32 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x18))
#endif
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
#ifdef __MWERKS__
fn_1_A266C_FadeEntry fn_1_A266C__fzgx_obj_lbl_1_bss_6F1E4[4];
u8 fn_1_A266C__lbl_1_bss_6F1E4__fzgx_offset_50[5];
#else
FZGX_OWNER(lbl_1_bss_6F1E4);
#define fn_1_A266C__fzgx_obj_lbl_1_bss_6F1E4 (*(fn_1_A266C_FadeEntry (*)[4])(lbl_1_bss_6F1E4__fzgx_owner + 0x0))
#define fn_1_A266C__lbl_1_bss_6F1E4__fzgx_offset_50 (*(u8 (*)[5])(lbl_1_bss_6F1E4__fzgx_owner + 0x50))
#endif
u8 fn_1_A266C__lbl_1_bss_6F239;
u16 fn_1_A266C__fzgx_pool_lbl_1_bss_6EA98_gap_6F23A;
u8 fn_1_A266C__lbl_1_bss_6F23C[7];
u8 fn_1_A266C__lbl_1_bss_6F243;
#ifdef __MWERKS__
u8 fn_1_A266C__fzgx_obj_lbl_1_bss_6F244;
u8 fn_1_A266C__lbl_1_bss_6F244__fzgx_offset_1;
u8 fn_1_A266C__lbl_1_bss_6F244__fzgx_offset_2;
u8 fn_1_A266C__lbl_1_bss_6F244__fzgx_offset_3;
u8 fn_1_A266C__lbl_1_bss_6F244__fzgx_offset_4[4];         /* per-channel volume floor */
u32 fn_1_A266C__lbl_1_bss_6F244__fzgx_offset_8[30];
#else
FZGX_OWNER(lbl_1_bss_6F244);
#define fn_1_A266C__fzgx_obj_lbl_1_bss_6F244 (*(u8 *)(lbl_1_bss_6F244__fzgx_owner + 0x0))
#define fn_1_A266C__lbl_1_bss_6F244__fzgx_offset_1 (*(u8 *)(lbl_1_bss_6F244__fzgx_owner + 0x1))
#define fn_1_A266C__lbl_1_bss_6F244__fzgx_offset_2 (*(u8 *)(lbl_1_bss_6F244__fzgx_owner + 0x2))
#define fn_1_A266C__lbl_1_bss_6F244__fzgx_offset_3 (*(u8 *)(lbl_1_bss_6F244__fzgx_owner + 0x3))
#define fn_1_A266C__lbl_1_bss_6F244__fzgx_offset_4 (*(u8 (*)[4])(lbl_1_bss_6F244__fzgx_owner + 0x4))
#define fn_1_A266C__lbl_1_bss_6F244__fzgx_offset_8 (*(u32 (*)[30])(lbl_1_bss_6F244__fzgx_owner + 0x8))
#endif
u8 fn_1_A266C__lbl_1_bss_6F2C4;
u8 fn_1_A266C__fzgx_pool_lbl_1_bss_6EA98_gap_6F2C5;
u16 fn_1_A266C__fzgx_pool_lbl_1_bss_6EA98_gap_6F2C6;
u32 fn_1_A266C__lbl_1_bss_6F2C8[4];
u8 fn_1_A266C__lbl_1_bss_6F2D8[0x3E];
u8 fn_1_A266C__lbl_1_bss_6F316;
u8 fn_1_A266C__lbl_1_bss_6F317;
u16 fn_1_A266C__fzgx_pool_lbl_1_bss_6EA98_gap_6F318;
#ifdef __MWERKS__
u8 fn_1_A266C__fzgx_obj_lbl_1_bss_6F31A;                  /* fade paused */
u8 fn_1_A266C__lbl_1_bss_6F31A__fzgx_offset_1;
s16 fn_1_A266C__lbl_1_bss_6F31A__fzgx_offset_2[2];        /* fade-in target volumes */
f32 fn_1_A266C__lbl_1_bss_6F31A__fzgx_offset_6;           /* stream 0 fade volume */
f32 fn_1_A266C__lbl_1_bss_6F31A__fzgx_offset_A;           /* stream 1 fade volume */
#else
FZGX_OWNER(lbl_1_bss_6F31A);
#define fn_1_A266C__fzgx_obj_lbl_1_bss_6F31A (*(u8 *)(lbl_1_bss_6F31A__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F31B);
#define fn_1_A266C__lbl_1_bss_6F31A__fzgx_offset_1 (*(u8 *)(lbl_1_bss_6F31B__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F31C);
#define fn_1_A266C__lbl_1_bss_6F31A__fzgx_offset_2 (*(s16 (*)[2])(lbl_1_bss_6F31C__fzgx_owner + 0x0))
#define fn_1_A266C__lbl_1_bss_6F31A__fzgx_offset_6 (*(f32 *)(lbl_1_bss_6F31C__fzgx_owner + 0x4))
#define fn_1_A266C__lbl_1_bss_6F31A__fzgx_offset_A (*(f32 *)(lbl_1_bss_6F31C__fzgx_owner + 0x8))
#endif

#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
static void fn_1_A266C_fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fn_1_A266C__fzgx_obj_lbl_1_bss_6EA98;
    s = *(u8 *)&fn_1_A266C__fzgx_obj_lbl_1_bss_6EA9C;
    s = fn_1_A266C__lbl_1_bss_6EAA4;
    s = *(u8 *)&fn_1_A266C__fzgx_pool_lbl_1_bss_6EA98_gap_6EAA5;
    s = fn_1_A266C__lbl_1_bss_6EAA6;
    s = *(u8 *)&fn_1_A266C__fzgx_pool_lbl_1_bss_6EA98_gap_6EAA7;
    s = *(u8 *)&fn_1_A266C__lbl_1_bss_6EAA8;
    s = fn_1_A266C__lbl_1_bss_6EAB0;
    s = *(u8 *)&fn_1_A266C__fzgx_pool_lbl_1_bss_6EA98_gap_6EAB1;
    s = *(u8 *)&fn_1_A266C__fzgx_pool_lbl_1_bss_6EA98_gap_6EAB2;
    s = *(u8 *)&fn_1_A266C__fzgx_obj_lbl_1_bss_6EAB4;
    s = *(u8 *)&fn_1_A266C__lbl_1_bss_6EAB4__fzgx_offset_4;
    s = *(u8 *)&fn_1_A266C__lbl_1_bss_6EAB4__fzgx_offset_6;
    s = *(u8 *)&fn_1_A266C__lbl_1_bss_6EAB4__fzgx_offset_8;
    s = *(u8 *)&fn_1_A266C__lbl_1_bss_6EAB4__fzgx_offset_C;
    s = fn_1_A266C__lbl_1_bss_6EAB4__fzgx_offset_10;
    s = fn_1_A266C__lbl_1_bss_6EAB4__fzgx_offset_11;
    s = fn_1_A266C__fzgx_obj_lbl_1_bss_6EAC6;
    s = fn_1_A266C__lbl_1_bss_6EAC6__fzgx_offset_1;
    s = *(u8 *)&fn_1_A266C__lbl_1_bss_6EAC6__fzgx_offset_2;
    s = *(u8 *)&fn_1_A266C__lbl_1_bss_6EAC6__fzgx_offset_6;
    s = *(u8 *)&fn_1_A266C__fzgx_obj_lbl_1_bss_6EAD0;
    s = *(u8 *)&fn_1_A266C__lbl_1_bss_6EAD0__fzgx_offset_4;
    s = fn_1_A266C__lbl_1_bss_6EAD0__fzgx_offset_8;
    s = fn_1_A266C__lbl_1_bss_6EAD0__fzgx_offset_9;
    s = *(u8 *)&fn_1_A266C__lbl_1_bss_6EAD0__fzgx_offset_A;
    s = *(u8 *)&fn_1_A266C__lbl_1_bss_6EAD0__fzgx_offset_C;
    s = fn_1_A266C__lbl_1_bss_6F1D8;
    s = *(u8 *)&fn_1_A266C__fzgx_pool_lbl_1_bss_6EA98_gap_6F1D9;
    s = *(u8 *)&fn_1_A266C__fzgx_pool_lbl_1_bss_6EA98_gap_6F1DA;
    s = *(u8 *)&fn_1_A266C__lbl_1_bss_6F1DC;
    s = fn_1_A266C__lbl_1_bss_6F1E0;
    s = fn_1_A266C__lbl_1_bss_6F1E1;
    s = *(u8 *)&fn_1_A266C__fzgx_pool_lbl_1_bss_6EA98_gap_6F1E2;
    s = *(u8 *)&fn_1_A266C__fzgx_obj_lbl_1_bss_6F1E4;
    s = *(u8 *)&fn_1_A266C__lbl_1_bss_6F1E4__fzgx_offset_50;
    s = fn_1_A266C__lbl_1_bss_6F239;
    s = *(u8 *)&fn_1_A266C__fzgx_pool_lbl_1_bss_6EA98_gap_6F23A;
    s = *(u8 *)&fn_1_A266C__lbl_1_bss_6F23C;
    s = fn_1_A266C__lbl_1_bss_6F243;
    s = fn_1_A266C__fzgx_obj_lbl_1_bss_6F244;
    s = fn_1_A266C__lbl_1_bss_6F244__fzgx_offset_1;
    s = fn_1_A266C__lbl_1_bss_6F244__fzgx_offset_2;
    s = fn_1_A266C__lbl_1_bss_6F244__fzgx_offset_3;
    s = *(u8 *)&fn_1_A266C__lbl_1_bss_6F244__fzgx_offset_4;
    s = *(u8 *)&fn_1_A266C__lbl_1_bss_6F244__fzgx_offset_8;
    s = fn_1_A266C__lbl_1_bss_6F2C4;
    s = *(u8 *)&fn_1_A266C__fzgx_pool_lbl_1_bss_6EA98_gap_6F2C5;
    s = *(u8 *)&fn_1_A266C__fzgx_pool_lbl_1_bss_6EA98_gap_6F2C6;
    s = *(u8 *)&fn_1_A266C__lbl_1_bss_6F2C8;
    s = *(u8 *)&fn_1_A266C__lbl_1_bss_6F2D8;
    s = fn_1_A266C__lbl_1_bss_6F316;
    s = fn_1_A266C__lbl_1_bss_6F317;
    s = *(u8 *)&fn_1_A266C__fzgx_pool_lbl_1_bss_6EA98_gap_6F318;
    s = fn_1_A266C__fzgx_obj_lbl_1_bss_6F31A;
    s = fn_1_A266C__lbl_1_bss_6F31A__fzgx_offset_1;
    s = *(u8 *)&fn_1_A266C__lbl_1_bss_6F31A__fzgx_offset_2;
    s = *(u8 *)&fn_1_A266C__lbl_1_bss_6F31A__fzgx_offset_6;
    s = *(u8 *)&fn_1_A266C__lbl_1_bss_6F31A__fzgx_offset_A;
}
#pragma section code_type ".text"
#endif

void fn_1_A266C(void) {
    s32 vol;
    u8 fadedOut;
    u32 i;
    s8 level;
    u8 silent;
    s32 d;
    u32 flags;

    if (fn_1_A266C__fzgx_obj_lbl_1_bss_6EAD0 == 0) {
        return;
    }

    /* stream 0 fade in */
    if ((fn_1_A266C__fzgx_obj_lbl_1_bss_6EAB4 & 1) && fn_1_A266C__fzgx_obj_lbl_1_bss_6EAD0->unk_0 != 0 && fn_1_A266C__fzgx_obj_lbl_1_bss_6F31A == 0) {
        vol = (fn_1_A266C__lbl_1_bss_6F31A__fzgx_offset_6 += fn_1_A266C__lbl_1_bss_6EAB4__fzgx_offset_8);
        if (fn_1_A266C__lbl_1_bss_6F31A__fzgx_offset_2[0] > vol) {
            fn_8004BF0C(fn_1_A266C__fzgx_obj_lbl_1_bss_6EAD0->unk_0, vol);
        } else {
            fn_8004BF0C(fn_1_A266C__fzgx_obj_lbl_1_bss_6EAD0->unk_0, fn_1_A266C__lbl_1_bss_6F31A__fzgx_offset_2[0]);
            fn_1_A266C__fzgx_obj_lbl_1_bss_6EAB4 &= ~1;
        }
    }
    /* stream 1 fade in (retail reads the stream 0 fader for the volume) */
    if ((fn_1_A266C__fzgx_obj_lbl_1_bss_6EAB4 & 2) && fn_1_A266C__fzgx_obj_lbl_1_bss_6EAD0->unk_4 != 0 && fn_1_A266C__fzgx_obj_lbl_1_bss_6F31A == 0) {
        fn_1_A266C__lbl_1_bss_6F31A__fzgx_offset_A += fn_1_A266C__lbl_1_bss_6EAB4__fzgx_offset_C;
        vol = fn_1_A266C__lbl_1_bss_6F31A__fzgx_offset_6;
        if (fn_1_A266C__lbl_1_bss_6F31A__fzgx_offset_2[1] > vol) {
            fn_8004BF0C(fn_1_A266C__fzgx_obj_lbl_1_bss_6EAD0->unk_4, vol);
        } else {
            fn_8004BF0C(fn_1_A266C__fzgx_obj_lbl_1_bss_6EAD0->unk_4, fn_1_A266C__lbl_1_bss_6F31A__fzgx_offset_2[1]);
            fn_1_A266C__fzgx_obj_lbl_1_bss_6EAB4 &= ~2;
        }
    }
    /* stream 0 fade out */
    if ((fn_1_A266C__fzgx_obj_lbl_1_bss_6EAB4 & 4) && fn_1_A266C__fzgx_obj_lbl_1_bss_6EAD0->unk_0 != 0 && fn_1_A266C__fzgx_obj_lbl_1_bss_6F31A == 0) {
        vol = (fn_1_A266C__lbl_1_bss_6F31A__fzgx_offset_6 -= fn_1_A266C__lbl_1_bss_6EAB4__fzgx_offset_8);
        if (vol > -400) {
            fn_8004BF0C(fn_1_A266C__fzgx_obj_lbl_1_bss_6EAD0->unk_0, vol);
        } else {
            ADXT_Stop(fn_1_A266C__fzgx_obj_lbl_1_bss_6EAD0->unk_0);
            fn_1_A266C__fzgx_obj_lbl_1_bss_6EAB4 &= ~4;
        }
    }
    /* stream 1 fade out */
    if ((fn_1_A266C__fzgx_obj_lbl_1_bss_6EAB4 & 8) && fn_1_A266C__fzgx_obj_lbl_1_bss_6EAD0->unk_4 != 0 && fn_1_A266C__fzgx_obj_lbl_1_bss_6F31A == 0) {
        vol = (fn_1_A266C__lbl_1_bss_6F31A__fzgx_offset_A -= fn_1_A266C__lbl_1_bss_6EAB4__fzgx_offset_C);
        if (vol > -400) {
            fn_8004BF0C(fn_1_A266C__fzgx_obj_lbl_1_bss_6EAD0->unk_4, vol);
        } else {
            ADXT_Stop(fn_1_A266C__fzgx_obj_lbl_1_bss_6EAD0->unk_4);
            fn_1_A266C__fzgx_obj_lbl_1_bss_6EAB4 &= ~8;
        }
    }

    flags = fn_1_A266C__fzgx_obj_lbl_1_bss_6EAB4;
    if (!(flags & 0x20)) {
        return;
    }
    fadedOut = 0;
    silent = 0;
    if (flags & 0x80) {
        for (i = 1; (s32)i < 4; i++) {
            d = fn_800672E4(i, 0xa0100000) - fn_1_A266C__lbl_1_bss_6F244__fzgx_offset_4[i];
            if (d < 0) {
                d = 0;
            }
            fn_1_A2E24(i, 0xa0100000, d);
        }
        i = 1;
        silent = 1;
        fadedOut = 1;
        for (; (s32)i < 4; i++) {
            if (fn_800672E4(i, 0xa0100000) == 0) {
                silent++;
            }
        }
        fn_1_A266C__fzgx_obj_lbl_1_bss_6F244 = 0;
    } else {
        for (i = 0; (s32)i < 4; i++) {
            d = fn_800672E4(i, 0xa0100000) - fn_1_A266C__lbl_1_bss_6F244__fzgx_offset_4[i];
            if (d < 0) {
                d = 0;
            }
            fn_1_A2E24(i, 0xa0100000, d);
        }
        for (i = 0; (s32)i < 4; i++) {
            if (fn_800672E4(i, 0xa0100000) == 0) {
                silent++;
            }
        }
    }

    if (fn_1_A266C__fzgx_obj_lbl_1_bss_6EAC6) {
        for (i = 0; (s32)i < 4; i++) {
            /* fzgx-allow: preserve the signed byte read before the narrowing subtraction. */
            /* WARNING: compiler-diff device, not original code: volatile s8 read; a plain read changes 125 disassembly lines */
            level = *(volatile s8 *)&fn_1_A266C__fzgx_obj_lbl_1_bss_6F1E4[i].unk_2;
            level -= 2;
            if (level < 0) {
                level = 0;
                fn_1_A2DF4(i, 0xa6000000, 0);
                fadedOut++;
            }
            fn_1_A2DF4(i, 0xa5100000, level);
            fn_1_A266C__fzgx_obj_lbl_1_bss_6F1E4[i].unk_2 = level;
        }
        if (fadedOut >= 4) {
            fn_1_A2E24(0x10, 0xa0000400, 0);
        }
    } else {
        fadedOut = 4;
    }

    if (silent >= 4 && fadedOut >= 4) {
        fn_1_A2E24(0x10, 0xa0000300, 0);
        fn_1_A2E24(0x10, 0xa0000100, 0);
        fn_1_A2E24(0x10, 0xa0100000, 0x7f);
        fn_1_A266C__fzgx_obj_lbl_1_bss_6EAB4 &= ~0x20;
        fn_1_A4DF4();
    }
}
/* fzgx:end fn_1_A266C */

/* fzgx:begin fn_1_A2A70 */

#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
static const u32 fn_1_A2A70_fzgx_pool_table1[1] = {0x43300000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_A2A70_fzgx_pool_keep1(void) { const u32 *volatile cp; cp = fn_1_A2A70_fzgx_pool_table1; }  /* fzgx-allow: S2 pool primer sink */
static const u32 fn_1_A2A70_fzgx_pool_table2[1] = {0x80000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_A2A70_fzgx_pool_keep2(void) { const u32 *volatile cp; cp = fn_1_A2A70_fzgx_pool_table2; }  /* fzgx-allow: S2 pool primer sink */
#pragma section code_type ".text"
#endif

/* WARNING: compiler-diff device, not original code: opt_common_subs off; removal changes 62 disassembly lines (sound/fn_1_A2A70.c) */
#pragma opt_common_subs off
/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
#ifdef __MWERKS__
u32 fn_1_A2A70__fzgx_obj_lbl_1_bss_6EA98;
u32 fn_1_A2A70__fzgx_obj_lbl_1_bss_6EA9C[2];
#else
FZGX_OWNER(lbl_1_bss_6EA98);
#define fn_1_A2A70__fzgx_obj_lbl_1_bss_6EA98 (*(u32 *)(lbl_1_bss_6EA98__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6EA9C);
#define fn_1_A2A70__fzgx_obj_lbl_1_bss_6EA9C (*(u32 (*)[2])(lbl_1_bss_6EA9C__fzgx_owner + 0x0))
#endif
u8 fn_1_A2A70__lbl_1_bss_6EAA4;
u8 fn_1_A2A70__fzgx_pool_lbl_1_bss_6EA98_gap_6EAA5;
s8 fn_1_A2A70__lbl_1_bss_6EAA6;
u8 fn_1_A2A70__fzgx_pool_lbl_1_bss_6EA98_gap_6EAA7;
u8 fn_1_A2A70__lbl_1_bss_6EAA8[8];
u8 fn_1_A2A70__lbl_1_bss_6EAB0;
u8 fn_1_A2A70__fzgx_pool_lbl_1_bss_6EA98_gap_6EAB1;
u16 fn_1_A2A70__fzgx_pool_lbl_1_bss_6EA98_gap_6EAB1_fill_6EAB2;
#ifdef __MWERKS__
u32 fn_1_A2A70__fzgx_obj_lbl_1_bss_6EAB4;
u32 fn_1_A2A70__lbl_1_bss_6EAB4__fzgx_offset_4;
f32 fn_1_A2A70__lbl_1_bss_6EAB4__fzgx_offset_8;
f32 fn_1_A2A70__lbl_1_bss_6EAB4__fzgx_offset_C;
u16 fn_1_A2A70__lbl_1_bss_6EAB4__fzgx_offset_10;
u16 fn_1_A2A70__fzgx_obj_lbl_1_bss_6EAC6;
u32 fn_1_A2A70__lbl_1_bss_6EAC6__fzgx_offset_2[2];
#else
FZGX_OWNER(lbl_1_bss_6EAB4);
#define fn_1_A2A70__fzgx_obj_lbl_1_bss_6EAB4 (*(u32 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x0))
#define fn_1_A2A70__lbl_1_bss_6EAB4__fzgx_offset_4 (*(u32 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x4))
#define fn_1_A2A70__lbl_1_bss_6EAB4__fzgx_offset_8 (*(f32 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x8))
#define fn_1_A2A70__lbl_1_bss_6EAB4__fzgx_offset_C (*(f32 *)(lbl_1_bss_6EAB4__fzgx_owner + 0xC))
#define fn_1_A2A70__lbl_1_bss_6EAB4__fzgx_offset_10 (*(u16 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x10))
#define fn_1_A2A70__fzgx_obj_lbl_1_bss_6EAC6 (*(u16 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x12))
#define fn_1_A2A70__lbl_1_bss_6EAC6__fzgx_offset_2 (*(u32 (*)[2])(lbl_1_bss_6EAB4__fzgx_owner + 0x14))
#endif
void **fn_1_A2A70__fzgx_obj_lbl_1_bss_6EAD0;
u32 fn_1_A2A70__lbl_1_bss_6EAD0__fzgx_offset_4[449];
#ifdef __MWERKS__
u8 fn_1_A2A70__fzgx_obj_lbl_1_bss_6F1D8;
#else
FZGX_OWNER(lbl_1_bss_6F1D8);
#define fn_1_A2A70__fzgx_obj_lbl_1_bss_6F1D8 (*(u8 *)(lbl_1_bss_6F1D8__fzgx_owner + 0x0))
#endif
u8 fn_1_A2A70__fzgx_pool_lbl_1_bss_6EA98_gap_6F1D9;
u16 fn_1_A2A70__fzgx_pool_lbl_1_bss_6EA98_gap_6F1D9_fill_6F1DA;
#ifdef __MWERKS__
u32 fn_1_A2A70__fzgx_obj_lbl_1_bss_6F1DC;
u8 fn_1_A2A70__fzgx_obj_lbl_1_bss_6F1E0;
#else
FZGX_OWNER(lbl_1_bss_6F1DC);
#define fn_1_A2A70__fzgx_obj_lbl_1_bss_6F1DC (*(u32 *)(lbl_1_bss_6F1DC__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F1E0);
#define fn_1_A2A70__fzgx_obj_lbl_1_bss_6F1E0 (*(u8 *)(lbl_1_bss_6F1E0__fzgx_owner + 0x0))
#endif
u8 fn_1_A2A70__lbl_1_bss_6F1E1;
u16 fn_1_A2A70__fzgx_pool_lbl_1_bss_6EA98_gap_6F1E2;
#ifdef __MWERKS__
u32 fn_1_A2A70__fzgx_obj_lbl_1_bss_6F1E4[21];
u8 fn_1_A2A70__lbl_1_bss_6F1E4__fzgx_offset_54;
#else
FZGX_OWNER(lbl_1_bss_6F1E4);
#define fn_1_A2A70__fzgx_obj_lbl_1_bss_6F1E4 (*(u32 (*)[21])(lbl_1_bss_6F1E4__fzgx_owner + 0x0))
#define fn_1_A2A70__lbl_1_bss_6F1E4__fzgx_offset_54 (*(u8 *)(lbl_1_bss_6F1E4__fzgx_owner + 0x54))
#endif
u8 fn_1_A2A70__lbl_1_bss_6F239;
u16 fn_1_A2A70__fzgx_pool_lbl_1_bss_6EA98_gap_6F23A;
u32 fn_1_A2A70__lbl_1_bss_6F23C;
#ifdef __MWERKS__
u16 fn_1_A2A70__lbl_1_bss_6F23C__fzgx_offset_4;
u8 fn_1_A2A70__lbl_1_bss_6F23C__fzgx_offset_6;
u8 fn_1_A2A70__fzgx_obj_lbl_1_bss_6F243;
u32 fn_1_A2A70__lbl_1_bss_6F244__fzgx_offset_0;
u8 fn_1_A2A70__lbl_1_bss_6F244__fzgx_offset_4[4];
u32 fn_1_A2A70__lbl_1_bss_6F244__fzgx_offset_8[30];
#else
FZGX_OWNER(lbl_1_bss_6F23C);
#define fn_1_A2A70__lbl_1_bss_6F23C__fzgx_offset_4 (*(u16 *)(lbl_1_bss_6F23C__fzgx_owner + 0x4))
#define fn_1_A2A70__lbl_1_bss_6F23C__fzgx_offset_6 (*(u8 *)(lbl_1_bss_6F23C__fzgx_owner + 0x6))
FZGX_OWNER(lbl_1_bss_6F243);
#define fn_1_A2A70__fzgx_obj_lbl_1_bss_6F243 (*(u8 *)(lbl_1_bss_6F243__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F244);
#define fn_1_A2A70__lbl_1_bss_6F244__fzgx_offset_0 (*(u32 *)(lbl_1_bss_6F244__fzgx_owner + 0x0))
#define fn_1_A2A70__lbl_1_bss_6F244__fzgx_offset_4 (*(u8 (*)[4])(lbl_1_bss_6F244__fzgx_owner + 0x4))
#define fn_1_A2A70__lbl_1_bss_6F244__fzgx_offset_8 (*(u32 (*)[30])(lbl_1_bss_6F244__fzgx_owner + 0x8))
#endif
u8 fn_1_A2A70__lbl_1_bss_6F2C4;
u8 fn_1_A2A70__fzgx_pool_lbl_1_bss_6EA98_gap_6F2C5;
u16 fn_1_A2A70__fzgx_pool_lbl_1_bss_6EA98_gap_6F2C5_fill_6F2C6;
u32 fn_1_A2A70__lbl_1_bss_6F2C8[4];
u8 fn_1_A2A70__lbl_1_bss_6F2D8[0x3C];
#ifdef __MWERKS__
u16 fn_1_A2A70__lbl_1_bss_6F2D8__fzgx_offset_3C;
#else
FZGX_OWNER(lbl_1_bss_6F2D8);
#define fn_1_A2A70__lbl_1_bss_6F2D8__fzgx_offset_3C (*(u16 *)(lbl_1_bss_6F2D8__fzgx_owner + 0x3C))
#endif
u8 fn_1_A2A70__lbl_1_bss_6F316;
u8 fn_1_A2A70__lbl_1_bss_6F317;
u16 fn_1_A2A70__fzgx_pool_lbl_1_bss_6EA98_gap_6F318;
u16 fn_1_A2A70__lbl_1_bss_6F31A__fzgx_offset_0;
#ifdef __MWERKS__
u32 fn_1_A2A70__lbl_1_bss_6F31A__fzgx_offset_2;
f32 fn_1_A2A70__lbl_1_bss_6F31A__fzgx_offset_6;
f32 fn_1_A2A70__lbl_1_bss_6F31A__fzgx_offset_A;
u32 fn_1_A2A70__lbl_1_bss_6F31A__fzgx_offset_E[31];
#else
FZGX_OWNER(lbl_1_bss_6F31C);
#define fn_1_A2A70__lbl_1_bss_6F31A__fzgx_offset_2 (*(u32 *)(lbl_1_bss_6F31C__fzgx_owner + 0x0))
#define fn_1_A2A70__lbl_1_bss_6F31A__fzgx_offset_6 (*(f32 *)(lbl_1_bss_6F31C__fzgx_owner + 0x4))
#define fn_1_A2A70__lbl_1_bss_6F31A__fzgx_offset_A (*(f32 *)(lbl_1_bss_6F31C__fzgx_owner + 0x8))
#define fn_1_A2A70__lbl_1_bss_6F31A__fzgx_offset_E (*(u32 (*)[31])(lbl_1_bss_6F31C__fzgx_owner + 0xC))
#endif

#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
static void fn_1_A2A70_fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fn_1_A2A70__fzgx_obj_lbl_1_bss_6EA98;
    s = *(u8 *)&fn_1_A2A70__fzgx_obj_lbl_1_bss_6EA9C;
    s = fn_1_A2A70__lbl_1_bss_6EAA4;
    s = *(u8 *)&fn_1_A2A70__fzgx_pool_lbl_1_bss_6EA98_gap_6EAA5;
    s = fn_1_A2A70__lbl_1_bss_6EAA6;
    s = *(u8 *)&fn_1_A2A70__fzgx_pool_lbl_1_bss_6EA98_gap_6EAA7;
    s = *(u8 *)&fn_1_A2A70__lbl_1_bss_6EAA8;
    s = fn_1_A2A70__lbl_1_bss_6EAB0;
    s = *(u8 *)&fn_1_A2A70__fzgx_pool_lbl_1_bss_6EA98_gap_6EAB1;
    s = *(u8 *)&fn_1_A2A70__fzgx_pool_lbl_1_bss_6EA98_gap_6EAB1_fill_6EAB2;
    s = *(u8 *)&fn_1_A2A70__fzgx_obj_lbl_1_bss_6EAB4;
    s = *(u8 *)&fn_1_A2A70__lbl_1_bss_6EAB4__fzgx_offset_4;
    s = *(u8 *)&fn_1_A2A70__lbl_1_bss_6EAB4__fzgx_offset_8;
    s = *(u8 *)&fn_1_A2A70__lbl_1_bss_6EAB4__fzgx_offset_C;
    s = *(u8 *)&fn_1_A2A70__lbl_1_bss_6EAB4__fzgx_offset_10;
    s = *(u8 *)&fn_1_A2A70__fzgx_obj_lbl_1_bss_6EAC6;
    s = *(u8 *)&fn_1_A2A70__lbl_1_bss_6EAC6__fzgx_offset_2;
    s = *(u8 *)&fn_1_A2A70__fzgx_obj_lbl_1_bss_6EAD0;
    s = *(u8 *)&fn_1_A2A70__lbl_1_bss_6EAD0__fzgx_offset_4;
    s = fn_1_A2A70__fzgx_obj_lbl_1_bss_6F1D8;
    s = *(u8 *)&fn_1_A2A70__fzgx_pool_lbl_1_bss_6EA98_gap_6F1D9;
    s = *(u8 *)&fn_1_A2A70__fzgx_pool_lbl_1_bss_6EA98_gap_6F1D9_fill_6F1DA;
    s = *(u8 *)&fn_1_A2A70__fzgx_obj_lbl_1_bss_6F1DC;
    s = fn_1_A2A70__fzgx_obj_lbl_1_bss_6F1E0;
    s = fn_1_A2A70__lbl_1_bss_6F1E1;
    s = *(u8 *)&fn_1_A2A70__fzgx_pool_lbl_1_bss_6EA98_gap_6F1E2;
    s = *(u8 *)&fn_1_A2A70__fzgx_obj_lbl_1_bss_6F1E4;
    s = fn_1_A2A70__lbl_1_bss_6F1E4__fzgx_offset_54;
    s = fn_1_A2A70__lbl_1_bss_6F239;
    s = *(u8 *)&fn_1_A2A70__fzgx_pool_lbl_1_bss_6EA98_gap_6F23A;
    s = *(u8 *)&fn_1_A2A70__lbl_1_bss_6F23C;
    s = *(u8 *)&fn_1_A2A70__lbl_1_bss_6F23C__fzgx_offset_4;
    s = fn_1_A2A70__lbl_1_bss_6F23C__fzgx_offset_6;
    s = fn_1_A2A70__fzgx_obj_lbl_1_bss_6F243;
    s = *(u8 *)&fn_1_A2A70__lbl_1_bss_6F244__fzgx_offset_0;
    s = *(u8 *)&fn_1_A2A70__lbl_1_bss_6F244__fzgx_offset_4;
    s = *(u8 *)&fn_1_A2A70__lbl_1_bss_6F244__fzgx_offset_8;
    s = fn_1_A2A70__lbl_1_bss_6F2C4;
    s = *(u8 *)&fn_1_A2A70__fzgx_pool_lbl_1_bss_6EA98_gap_6F2C5;
    s = *(u8 *)&fn_1_A2A70__fzgx_pool_lbl_1_bss_6EA98_gap_6F2C5_fill_6F2C6;
    s = *(u8 *)&fn_1_A2A70__lbl_1_bss_6F2C8;
    s = *(u8 *)&fn_1_A2A70__lbl_1_bss_6F2D8;
    s = *(u8 *)&fn_1_A2A70__lbl_1_bss_6F2D8__fzgx_offset_3C;
    s = fn_1_A2A70__lbl_1_bss_6F316;
    s = fn_1_A2A70__lbl_1_bss_6F317;
    s = *(u8 *)&fn_1_A2A70__fzgx_pool_lbl_1_bss_6EA98_gap_6F318;
    s = *(u8 *)&fn_1_A2A70__lbl_1_bss_6F31A__fzgx_offset_0;
    s = *(u8 *)&fn_1_A2A70__lbl_1_bss_6F31A__fzgx_offset_2;
    s = *(u8 *)&fn_1_A2A70__lbl_1_bss_6F31A__fzgx_offset_6;
    s = *(u8 *)&fn_1_A2A70__lbl_1_bss_6F31A__fzgx_offset_A;
    s = *(u8 *)&fn_1_A2A70__lbl_1_bss_6F31A__fzgx_offset_E;
}
#pragma section code_type ".text"
#endif

/* WARNING: compiler-diff device, not original code: opt_dead_assignments off; removal changes 119 disassembly lines (sound/fn_1_A2A70.c) */
#pragma opt_dead_assignments off
void fn_1_A2A70(u32 arg0, s32 arg1) {
    s32 v0_2;
    f32 v1;
    s32 v0;
    /* WARNING: compiler-diff device, not original code: volatile stack slot; a plain s32 changes 178 disassembly lines */
    volatile s32 loc_8;  /* fzgx-allow: S2 retail round-trips the float through a stack slot */
    u8 *v11;
    s32 i;
    
    if (arg1 > 0) {
        if (arg0 & 1) {
            fn_1_A2A70__fzgx_obj_lbl_1_bss_6EAB4 &= ~4;
            fn_1_A2A70__lbl_1_bss_6EAB4__fzgx_offset_8 = lbl_1_rodata_446C / arg1;
        }
        if (arg0 & 2) {
            fn_1_A2A70__fzgx_obj_lbl_1_bss_6EAB4 &= ~8;
            fn_1_A2A70__lbl_1_bss_6EAB4__fzgx_offset_C = lbl_1_rodata_446C / arg1;
        }
        if (arg0 & 4) {
            fn_1_A2A70__lbl_1_bss_6F31A__fzgx_offset_6 = (s32)fn_8004BED0(((void **)fn_1_A2A70__fzgx_obj_lbl_1_bss_6EAD0)[0]);
            v1 = lbl_1_rodata_446C + (s32)fn_8004BED0(((void **)fn_1_A2A70__fzgx_obj_lbl_1_bss_6EAD0)[0]);
            fn_1_A2A70__fzgx_obj_lbl_1_bss_6EAB4 &= ~1;
            fn_1_A2A70__lbl_1_bss_6EAB4__fzgx_offset_8 = v1 / arg1;
        }
        if (arg0 & 8) {
            fn_1_A2A70__lbl_1_bss_6F31A__fzgx_offset_A = (s32)fn_8004BED0(((void **)fn_1_A2A70__fzgx_obj_lbl_1_bss_6EAD0)[1]);
            v1 = lbl_1_rodata_446C + (s32)fn_8004BED0(((void **)fn_1_A2A70__fzgx_obj_lbl_1_bss_6EAD0)[1]);
            fn_1_A2A70__lbl_1_bss_6EAB4__fzgx_offset_C = v1 / arg1;
            if (arg0 & 0x40) {
                v0 = (s32)(fn_8004BED0(((void **)fn_1_A2A70__fzgx_obj_lbl_1_bss_6EAD0)[1]) + 600) / arg1;
                loc_8 = (fn_1_A2A70__lbl_1_bss_6EAB4__fzgx_offset_C = v0);
                fn_1_A2A70__lbl_1_bss_6EAB4__fzgx_offset_C = loc_8;
                if (fn_1_A2A70__lbl_1_bss_6EAB4__fzgx_offset_C < lbl_1_rodata_4470) {
                    fn_1_A2A70__lbl_1_bss_6EAB4__fzgx_offset_C = lbl_1_rodata_4470;
                }
            }
            fn_1_A2A70__fzgx_obj_lbl_1_bss_6EAB4 &= ~2;
        }
        i = 0;
        v11 = fn_1_A2A70__lbl_1_bss_6F244__fzgx_offset_4;
        for (; i < 4; i++) {
            v0_2 = fn_800672E4(i, 0xA0100000) / arg1;
            if (v0_2 <= 0) v0_2 = 0;
            *v11++ = v0_2 + 1;
        }
        if (fn_1_A2A70__lbl_1_bss_6EAB4__fzgx_offset_8 < lbl_1_rodata_4474)
            fn_1_A2A70__lbl_1_bss_6EAB4__fzgx_offset_8 = lbl_1_rodata_4470;
        if (fn_1_A2A70__lbl_1_bss_6EAB4__fzgx_offset_C < lbl_1_rodata_4474)
            fn_1_A2A70__lbl_1_bss_6EAB4__fzgx_offset_C = lbl_1_rodata_4470;
    }
}
#pragma opt_dead_assignments reset

#pragma opt_common_subs reset
/* fzgx:end fn_1_A2A70 */

/* fzgx:begin fn_1_A2D84 */




void fn_1_A2D84(u32 arg0) {
    if (lbl_1_bss_6F1D8 == 0 && lbl_1_bss_6F1DC <= 0x2D) {
        fn_80067898(arg0);
    }
}
/* fzgx:end fn_1_A2D84 */

/* fzgx:begin fn_1_A2DC4 */
void fn_1_A2DC4(u32 arg0) {
    if (lbl_1_bss_6F1DC <= 0x2D) {
        fn_80067898(arg0);
    }
}
/* fzgx:end fn_1_A2DC4 */

/* fzgx:begin fn_1_A2DF4 */
// Forwards the sound event while sound processing is enabled.
void fn_1_A2DF4(s32 arg0, u32 arg1, s32 arg2) {
    if (lbl_1_bss_6EAB4__fzgx_offset_12.unk_0 != 0) {
        fn_80063094(arg0, arg1, arg2);
    }
}
/* fzgx:end fn_1_A2DF4 */

/* fzgx:begin fn_1_A2E24 */
// Notifies the sound system when sound processing is enabled.
void fn_1_A2E24(u32 arg0, u32 arg1, s32 arg2) {
    if (lbl_1_bss_6EAB4__fzgx_offset_12.unk_0 != 0) {
        fn_800674FC(arg0, arg1, arg2);
    }
}
/* fzgx:end fn_1_A2E24 */

/* fzgx:begin fn_1_A2E5C */
typedef struct {
    u8 unk_0[0x740];
    u8 unk_740;
    u8 unk_741[3];
    u32 unk_744;
    u8 unk_748[4];
    u8 unk_74C[0xE0];
    u8 unk_82C;
} fn_1_A2E5C_SoundState;


typedef struct {
    u8 unk_0[0x6C0];
    s16 unk_6C0;
} fn_1_A2E5C_SoundData;




void fn_1_A2E5C(s32 arg0, s32 arg1) {
    fn_1_A2E5C_SoundState *state = &(*((fn_1_A2E5C_SoundState *)&lbl_1_bss_6EA98));
    s16 local[8];
    u8 *entry;
    s8 i;

    if (fn_1_3F864() != 0) {
        entry = &state->unk_74C[0];
        i = 0;
        while (i < (s8)state->unk_82C) {
            if (arg0 == entry[1] && entry[2] != 0) {
                fn_80067344(1, 0x10, 0xB0270000, entry[2]);
                if (arg1 != 0) {
                    if (state->unk_740 == 0 && state->unk_744 <= 0x2D) {
                        fn_80067898(0xA9090B00);
                    }
                } else if (fn_1_86690(arg0) > 0x28) {
                    fn_1_A2E5C_SoundData *data;
                    u32 snd;
                    s16 half;
                    data = (fn_1_A2E5C_SoundData *)fn_1_86854(fn_1_86690(arg0))->unk_3A0;
                    fn_1_14E9E4(data->unk_6C0, local);
                    half = (local[4] >> 1);
                    snd = lbl_1_rodata_451C[half];
                    if (state->unk_740 == 0 && state->unk_744 <= 0x2D) {
                        fn_80067898(snd);
                    }
                } else {
                    u32 snd = lbl_1_rodata_4478[fn_1_86690(arg0)];
                    if (state->unk_740 == 0 && state->unk_744 <= 0x2D) {
                        fn_80067898(snd);
                    }
                }
            }
            entry += 0x14;
            i++;
        }
    }
}
/* fzgx:end fn_1_A2E5C */

/* fzgx:begin fn_1_A2FC8 */
typedef struct {
    u8 unk_0;
    u8 unk_1;
    u8 unk_2;
    u8 unk_3[0x11];
} fn_1_A2FC8_SoundEntry;

typedef struct {
    s8 unk_0;
    s8 unk_1;
} CounterPair;



/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
#ifdef __MWERKS__
u32 fn_1_A2D84__fzgx_obj_lbl_1_bss_6EA98;
u32 fn_1_A2D84__fzgx_obj_lbl_1_bss_6EA9C[2];
#else
FZGX_OWNER(lbl_1_bss_6EA98);
#define fn_1_A2D84__fzgx_obj_lbl_1_bss_6EA98 (*(u32 *)(lbl_1_bss_6EA98__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6EA9C);
#define fn_1_A2D84__fzgx_obj_lbl_1_bss_6EA9C (*(u32 (*)[2])(lbl_1_bss_6EA9C__fzgx_owner + 0x0))
#endif
u8 lbl_1_bss_6EAA4;
u8 fn_1_A2D84__fzgx_pool_lbl_1_bss_6EA98_gap_6EAA5;
s8 lbl_1_bss_6EAA6;
u8 fn_1_A2D84__fzgx_pool_lbl_1_bss_6EA98_gap_6EAA7;
u8 lbl_1_bss_6EAA8[8];
u8 lbl_1_bss_6EAB0;
u8 fn_1_A2D84__fzgx_pool_lbl_1_bss_6EA98_gap_6EAB1;
u16 fn_1_A2D84__fzgx_pool_lbl_1_bss_6EA98_gap_6EAB1_fill_6EAB2;
#ifdef __MWERKS__
u32 fn_1_A2D84__fzgx_obj_lbl_1_bss_6EAB4[4];
u16 fn_1_A2D84__lbl_1_bss_6EAB4__fzgx_offset_10;
u16 fn_1_A2D84__fzgx_obj_lbl_1_bss_6EAC6;
u32 fn_1_A2D84__lbl_1_bss_6EAC6__fzgx_offset_2[2];
#else
FZGX_OWNER(lbl_1_bss_6EAB4);
#define fn_1_A2D84__fzgx_obj_lbl_1_bss_6EAB4 (*(u32 (*)[4])(lbl_1_bss_6EAB4__fzgx_owner + 0x0))
#define fn_1_A2D84__lbl_1_bss_6EAB4__fzgx_offset_10 (*(u16 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x10))
#define fn_1_A2D84__fzgx_obj_lbl_1_bss_6EAC6 (*(u16 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x12))
#define fn_1_A2D84__lbl_1_bss_6EAC6__fzgx_offset_2 (*(u32 (*)[2])(lbl_1_bss_6EAB4__fzgx_owner + 0x14))
#endif
u32 fn_1_A2D84__fzgx_obj_lbl_1_bss_6EAD0[450];
#ifdef __MWERKS__
u8 fn_1_A2D84__fzgx_obj_lbl_1_bss_6F1D8;
#else
FZGX_OWNER(lbl_1_bss_6F1D8);
#define fn_1_A2D84__fzgx_obj_lbl_1_bss_6F1D8 (*(u8 *)(lbl_1_bss_6F1D8__fzgx_owner + 0x0))
#endif
u8 fn_1_A2D84__fzgx_pool_lbl_1_bss_6EA98_gap_6F1D9;
u16 fn_1_A2D84__fzgx_pool_lbl_1_bss_6EA98_gap_6F1D9_fill_6F1DA;
#ifdef __MWERKS__
u32 fn_1_A2D84__fzgx_obj_lbl_1_bss_6F1DC;
#else
FZGX_OWNER(lbl_1_bss_6F1DC);
#define fn_1_A2D84__fzgx_obj_lbl_1_bss_6F1DC (*(u32 *)(lbl_1_bss_6F1DC__fzgx_owner + 0x0))
#endif
u8 lbl_1_bss_6F1E0;
u8 lbl_1_bss_6F1E1;
u16 fn_1_A2D84__fzgx_pool_lbl_1_bss_6EA98_gap_6F1E2;
#ifdef __MWERKS__
u8 fn_1_A2D84__fzgx_obj_lbl_1_bss_6F1E4;
u8 fn_1_A2D84__lbl_1_bss_6F1E4__fzgx_offset_1;
u16 fn_1_A2D84__lbl_1_bss_6F1E4__fzgx_offset_2;
u32 fn_1_A2D84__lbl_1_bss_6F1E4__fzgx_offset_4[20];
u8 fn_1_A2D84__lbl_1_bss_6F1E4__fzgx_offset_54;
#else
FZGX_OWNER(lbl_1_bss_6F1E4);
#define fn_1_A2D84__fzgx_obj_lbl_1_bss_6F1E4 (*(u8 *)(lbl_1_bss_6F1E4__fzgx_owner + 0x0))
#define fn_1_A2D84__lbl_1_bss_6F1E4__fzgx_offset_1 (*(u8 *)(lbl_1_bss_6F1E4__fzgx_owner + 0x1))
#define fn_1_A2D84__lbl_1_bss_6F1E4__fzgx_offset_2 (*(u16 *)(lbl_1_bss_6F1E4__fzgx_owner + 0x2))
#define fn_1_A2D84__lbl_1_bss_6F1E4__fzgx_offset_4 (*(u32 (*)[20])(lbl_1_bss_6F1E4__fzgx_owner + 0x4))
#define fn_1_A2D84__lbl_1_bss_6F1E4__fzgx_offset_54 (*(u8 *)(lbl_1_bss_6F1E4__fzgx_owner + 0x54))
#endif
u8 lbl_1_bss_6F239;
u16 fn_1_A2D84__fzgx_pool_lbl_1_bss_6EA98_gap_6F23A;
u32 lbl_1_bss_6F23C;
#ifdef __MWERKS__
u16 fn_1_A2D84__lbl_1_bss_6F23C__fzgx_offset_4;
u8 fn_1_A2D84__lbl_1_bss_6F23C__fzgx_offset_6;
u8 fn_1_A2D84__fzgx_obj_lbl_1_bss_6F243;
u32 fn_1_A2D84__lbl_1_bss_6F244__fzgx_offset_0[2];
u16 fn_1_A2D84__lbl_1_bss_6F244__fzgx_offset_8;
u8 fn_1_A2D84__lbl_1_bss_6F244__fzgx_offset_A;
u16 fn_1_A2D84__lbl_1_bss_6F244__fzgx_offset_C;
u32 fn_1_A2D84__lbl_1_bss_6F244__fzgx_offset_10[28];
#else
FZGX_OWNER(lbl_1_bss_6F23C);
#define fn_1_A2D84__lbl_1_bss_6F23C__fzgx_offset_4 (*(u16 *)(lbl_1_bss_6F23C__fzgx_owner + 0x4))
#define fn_1_A2D84__lbl_1_bss_6F23C__fzgx_offset_6 (*(u8 *)(lbl_1_bss_6F23C__fzgx_owner + 0x6))
FZGX_OWNER(lbl_1_bss_6F243);
#define fn_1_A2D84__fzgx_obj_lbl_1_bss_6F243 (*(u8 *)(lbl_1_bss_6F243__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F244);
#define fn_1_A2D84__lbl_1_bss_6F244__fzgx_offset_0 (*(u32 (*)[2])(lbl_1_bss_6F244__fzgx_owner + 0x0))
#define fn_1_A2D84__lbl_1_bss_6F244__fzgx_offset_8 (*(u16 *)(lbl_1_bss_6F244__fzgx_owner + 0x8))
#define fn_1_A2D84__lbl_1_bss_6F244__fzgx_offset_A (*(u8 *)(lbl_1_bss_6F244__fzgx_owner + 0xA))
#define fn_1_A2D84__lbl_1_bss_6F244__fzgx_offset_C (*(u16 *)(lbl_1_bss_6F244__fzgx_owner + 0xC))
#define fn_1_A2D84__lbl_1_bss_6F244__fzgx_offset_10 (*(u32 (*)[28])(lbl_1_bss_6F244__fzgx_owner + 0x10))
#endif
s8 lbl_1_bss_6F2C4;

#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
static void fn_1_A2FC8_fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fn_1_A2D84__fzgx_obj_lbl_1_bss_6EA98;
    s = *(u8 *)&fn_1_A2D84__fzgx_obj_lbl_1_bss_6EA9C;
    s = lbl_1_bss_6EAA4;
    s = *(u8 *)&fn_1_A2D84__fzgx_pool_lbl_1_bss_6EA98_gap_6EAA5;
    s = lbl_1_bss_6EAA6;
    s = *(u8 *)&fn_1_A2D84__fzgx_pool_lbl_1_bss_6EA98_gap_6EAA7;
    s = *(u8 *)&lbl_1_bss_6EAA8;
    s = lbl_1_bss_6EAB0;
    s = *(u8 *)&fn_1_A2D84__fzgx_pool_lbl_1_bss_6EA98_gap_6EAB1;
    s = *(u8 *)&fn_1_A2D84__fzgx_pool_lbl_1_bss_6EA98_gap_6EAB1_fill_6EAB2;
    s = *(u8 *)&fn_1_A2D84__fzgx_obj_lbl_1_bss_6EAB4;
    s = *(u8 *)&fn_1_A2D84__lbl_1_bss_6EAB4__fzgx_offset_10;
    s = *(u8 *)&fn_1_A2D84__fzgx_obj_lbl_1_bss_6EAC6;
    s = *(u8 *)&fn_1_A2D84__lbl_1_bss_6EAC6__fzgx_offset_2;
    s = *(u8 *)&fn_1_A2D84__fzgx_obj_lbl_1_bss_6EAD0;
    s = fn_1_A2D84__fzgx_obj_lbl_1_bss_6F1D8;
    s = *(u8 *)&fn_1_A2D84__fzgx_pool_lbl_1_bss_6EA98_gap_6F1D9;
    s = *(u8 *)&fn_1_A2D84__fzgx_pool_lbl_1_bss_6EA98_gap_6F1D9_fill_6F1DA;
    s = *(u8 *)&fn_1_A2D84__fzgx_obj_lbl_1_bss_6F1DC;
    s = lbl_1_bss_6F1E0;
    s = lbl_1_bss_6F1E1;
    s = *(u8 *)&fn_1_A2D84__fzgx_pool_lbl_1_bss_6EA98_gap_6F1E2;
    s = fn_1_A2D84__fzgx_obj_lbl_1_bss_6F1E4;
    s = fn_1_A2D84__lbl_1_bss_6F1E4__fzgx_offset_1;
    s = *(u8 *)&fn_1_A2D84__lbl_1_bss_6F1E4__fzgx_offset_2;
    s = *(u8 *)&fn_1_A2D84__lbl_1_bss_6F1E4__fzgx_offset_4;
    s = fn_1_A2D84__lbl_1_bss_6F1E4__fzgx_offset_54;
    s = lbl_1_bss_6F239;
    s = *(u8 *)&fn_1_A2D84__fzgx_pool_lbl_1_bss_6EA98_gap_6F23A;
    s = *(u8 *)&lbl_1_bss_6F23C;
    s = *(u8 *)&fn_1_A2D84__lbl_1_bss_6F23C__fzgx_offset_4;
    s = fn_1_A2D84__lbl_1_bss_6F23C__fzgx_offset_6;
    s = fn_1_A2D84__fzgx_obj_lbl_1_bss_6F243;
    s = *(u8 *)&fn_1_A2D84__lbl_1_bss_6F244__fzgx_offset_0;
    s = *(u8 *)&fn_1_A2D84__lbl_1_bss_6F244__fzgx_offset_8;
    s = fn_1_A2D84__lbl_1_bss_6F244__fzgx_offset_A;
    s = *(u8 *)&fn_1_A2D84__lbl_1_bss_6F244__fzgx_offset_C;
    s = *(u8 *)&fn_1_A2D84__lbl_1_bss_6F244__fzgx_offset_10;
    s = lbl_1_bss_6F2C4;
}
#pragma section code_type ".text"
#endif

/* WARNING: compiler-diff device, not original code: opt_common_subs off; removal changes 20 disassembly lines (sound/fn_1_A2FC8.c) */
#pragma opt_common_subs off
void fn_1_A2FC8(s32 arg0, f32 arg1) {
    s32 id = arg0;
    u8 snd;
    s32 i;
    s32 found = 0;
    s32 idx;
    f32 f0;
    /* WARNING: compiler-diff device, not original code: one-field f32 carrier; a plain f32 changes 22 disassembly lines */
    struct { f32 value; } f1;

    for (i = 0; i < lbl_1_bss_6F2C4; i++) {
        if (id == ((fn_1_A2FC8_SoundEntry *)&fn_1_A2D84__fzgx_obj_lbl_1_bss_6F1E4)[i].unk_1) {
            idx = i;
            found = 1;
        }
    }
    if (found == 0) {
        return;
    }
    {
        u8 *tab = &fn_1_A2D84__fzgx_obj_lbl_1_bss_6F1E4;
        s32 off = idx * 0x14;

        snd = tab[off + 2];
    }
    if (snd == 0) {
        /* fzgx-allow: S1 no sound assigned: join the shared counter-update tail */
        goto tail;
    }
    if (((CounterPair *)&fn_1_A2D84__lbl_1_bss_6F244__fzgx_offset_8)[id].unk_0 != 0) {
        /* fzgx-allow: S1 already counting: join the shared counter-update tail */
        goto tail;
    }
    if (fn_1_864E8(id) & 0x880) {
        return;
    }
    fn_80067344(1, 0x10, 0xB0270000, snd);

    f0 = arg1 * lbl_1_rodata_4530;
    if (f0 < lbl_1_rodata_4474) {
        f1.value = lbl_1_rodata_4474;
    } else if (f0 > lbl_1_rodata_4470) {
        f1.value = lbl_1_rodata_4470;
    } else {
        f1.value = f0;
    }

    if (f1.value < lbl_1_rodata_4534) {
        if (fn_1_A2D84__fzgx_obj_lbl_1_bss_6F1D8 == 0 && fn_1_A2D84__fzgx_obj_lbl_1_bss_6F1DC <= 0x2D) {
            fn_80067898(0xA9090000);
        }
    } else if (f1.value < lbl_1_rodata_4538) {
        if (fn_1_A2D84__fzgx_obj_lbl_1_bss_6F1D8 == 0 && fn_1_A2D84__fzgx_obj_lbl_1_bss_6F1DC <= 0x2D) {
            fn_80067898(0xA9090200);
        }
    } else if (f1.value < lbl_1_rodata_453C) {
        if (fn_1_A2D84__fzgx_obj_lbl_1_bss_6F1D8 == 0 && fn_1_A2D84__fzgx_obj_lbl_1_bss_6F1DC <= 0x2D) {
            fn_80067898(0xA9090500);
        }
    } else {
        if (fn_1_A2D84__fzgx_obj_lbl_1_bss_6F1D8 == 0 && fn_1_A2D84__fzgx_obj_lbl_1_bss_6F1DC <= 0x2D) {
            fn_80067898(0xA9090600);
        }
    }

tail:
    /* fzgx-allow: S1 shared tail reached from three exits */
    {
        s32 k = id * 2;
        s8 *p = (s8 *)&fn_1_A2D84__lbl_1_bss_6F244__fzgx_offset_8;

        p[k] = ((*((k) + p)) + 1);
        p[k + 1] = 0;
        if (p[k] > 6) {
            p[k] = 0;
        }
    }
}
#pragma opt_common_subs reset
/* fzgx:end fn_1_A2FC8 */

/* fzgx:begin fn_1_A31E4 */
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





void fn_1_A31E4(void) {
    fn_1_A31E4_SoundState *state = &(*((fn_1_A31E4_SoundState *)&lbl_1_bss_6EA98));
    fn_1_A31E4_SoundEntry *tbl;
    s32 n;
    s32 count = 0;
    u8 count2;
    sptr id;
    u32 flags;
    f32 f;
    s32 i;
    count2 = 0;

    if (fn_1_3F864() != 0) {
        n = ((s32)fn_1_3F854());
        tbl = state->unk_74C;
        for (i = 0; i < n; i++) {
            id = tbl[i].unk_1;
            flags = fn_1_864E8(id);
            if (id != 0xFF && !(flags & 0x280)) {
                if ((fn_1_86514(id) >> 27) & 1) {
                    if (!(state->unk_1C & 0x20)) {
                        fn_80067344(1, 7, 0xB0070000, tbl[i].unk_A);
                    }
                    count++;
                }
                if ((((BssA88 *)&lbl_1_bss_A88))[i].b4) {
                    count2++;
                }
                f = fn_1_8652C(SND_CAR_INDEX((sptr)(id)));
                if ((((BssCC0 *)&lbl_1_bss_CC0))[i].b4 && f > lbl_1_rodata_4540.unk_0 && fn_1_3F0C8() != 0x28) {
                    fn_80067344(1, 0x10, 0xB0270000, tbl[i].unk_2);
                    if (state->unk_740 == 0 && state->unk_744 <= 0x2D) {
                        fn_80067898(0xA9091500);
                    }
                }
            }
        }
        if (state->unk_7A8 < (u8)count) {
            if (state->unk_740 == 0 && state->unk_744 <= 0x2D) {
                fn_80067898(0xA9090C00);
            }
        } else if (state->unk_7A8 > (u8)count && (u8)count == 0) {
            if (state->unk_740 == 0 && state->unk_744 <= 0x2D) {
                fn_80067898(0xA9090D00);
            }
        }
        if (state->unk_7A9 > count2 && count2 == 0) {
            if (state->unk_740 == 0 && state->unk_744 <= 0x2D) {
                fn_80067898(0xA9091600);
            }
        }
        state->unk_7A8 = count;
        state->unk_7A9 = count2;
    }
}
/* fzgx:end fn_1_A31E4 */

/* fzgx:begin fn_1_A33F0 */

typedef struct {
    u8 unk_0[0x740];
    u8 unk_740;
    u8 unk_741[3];
    u32 unk_744;
    u8 unk_748[4];
    u8 unk_74C[0xA4];
    CounterEntry unk_7F0[0x800];
} fn_1_A33F0_SoundState;


/* WARNING: compiler-diff device, not original code: opt_propagation off; removal changes 4 disassembly lines (sound/fn_1_A33F0.c) */
#pragma opt_propagation off
void fn_1_A33F0(s32 arg0, f32 arg1) {
    fn_1_A33F0_SoundState *st = (fn_1_A33F0_SoundState *)&lbl_1_bss_6EA98;
    u8 *row;
    u8 *entry;
    u8 *counter_entry;
    s32 off;
    s8 i;
    s8 count;

    count = 0;
    if (fn_1_3F864() == 0) {
        return;
    }

    off = arg0 * 2;
    counter_entry = (u8 *)&st->unk_7F0[0];
    counter_entry += off;
    row = &st->unk_74C[0];
    entry = counter_entry + 1;
    i = 0;
    while (i < *(s8 *)((u8 *)st + 0x82C)) {
        if (arg0 == ((1)[row])) {
            if (count > 2) {
                return;
            }
            if (((2)[row]) != 0) {
                if ((s8)((0)[counter_entry]) == 0) {
                    fn_80067344(1, 0x10, 0xB0270000, ((2)[row]));
                    if (arg1 <= lbl_1_rodata_4544) {
                        if (st->unk_740 == 0 && st->unk_744 <= 0x2D) {
                            fn_80067898(0xA9090200);
                        }
                    } else if (arg1 <= lbl_1_rodata_4548) {
                        if (st->unk_740 == 0 && st->unk_744 <= 0x2D) {
                            fn_80067898(0xA9090200);
                        }
                    } else {
                        if (st->unk_740 == 0 && st->unk_744 <= 0x2D) {
                            fn_80067898(0xA9090600);
                        }
                    }
                    count++;
                }
            }
            counter_entry[0]++;
            entry[0] = 0;
            if ((s8)((0)[counter_entry]) > 6) {
                counter_entry[0] = 0;
            }
        }
        row += 0x14;
        i++;
    }
}
#pragma opt_propagation reset
/* fzgx:end fn_1_A33F0 */

/* fzgx:begin fn_1_A358C */




/* WARNING: compiler-diff device, not original code: opt_propagation off; removal changes 12 disassembly lines (sound/fn_1_A358C.c) */
#pragma opt_propagation off
void fn_1_A358C(s32 arg0) {
    u8* base = (u8*)&lbl_1_bss_6EA98;
    u8* entry;
    u32* flags;
    s32 id = arg0;
    s32 i;
    if (fn_1_3F864() != 0) {
        entry = base + 0x74C;
        flags = (u32*)(base + 0x830);
        i = 0;
        while (i < (s8)base[0x82C]) {
            if (id == entry[1] && entry[2] != 0 && (fn_1_864E8(id) & 0x400) != 0 &&
                (*flags & 0x400) == 0 && base[0x740] == 0 && *(u32*)(base + 0x744) <= 0x2D) {
                fn_80067898(0xA9091000);
            }
            entry += 0x14;
            flags++;
            i++;
        }
    }
}
/* fzgx:end fn_1_A358C */

/* fzgx:begin fn_1_A3654 */




typedef struct SoundCarEntry {
    u8 unk_0;
    u8 unk_1;
    u8 active;
    u8 pad_3[0x11];
} SoundCarEntry;



/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
#ifdef __MWERKS__
u8 fn_1_A358C__fzgx_obj_lbl_1_bss_6EA98[4];
#else
FZGX_OWNER(lbl_1_bss_6EA98);
#define fn_1_A358C__fzgx_obj_lbl_1_bss_6EA98 (*(u8 (*)[4])(lbl_1_bss_6EA98__fzgx_owner + 0x0))
#endif
u8 fn_1_A358C__fzgx_pool_lbl_1_bss_6EA9C_pad[0x73C];
#ifdef __MWERKS__
u8 fn_1_A358C__fzgx_obj_lbl_1_bss_6F1D8;
#else
FZGX_OWNER(lbl_1_bss_6F1D8);
#define fn_1_A358C__fzgx_obj_lbl_1_bss_6F1D8 (*(u8 *)(lbl_1_bss_6F1D8__fzgx_owner + 0x0))
#endif
u8 fn_1_A358C__fzgx_pool_lbl_1_bss_6F1D9_fill;
u16 fn_1_A358C__fzgx_pool_lbl_1_bss_6F1DA_fill;
#ifdef __MWERKS__
u32 fn_1_A358C__fzgx_obj_lbl_1_bss_6F1DC;
u8 fn_1_A358C__fzgx_obj_lbl_1_bss_6F1E0;
u8 fn_1_A358C__fzgx_obj_lbl_1_bss_6F1E1;
#else
FZGX_OWNER(lbl_1_bss_6F1DC);
#define fn_1_A358C__fzgx_obj_lbl_1_bss_6F1DC (*(u32 *)(lbl_1_bss_6F1DC__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F1E0);
#define fn_1_A358C__fzgx_obj_lbl_1_bss_6F1E0 (*(u8 *)(lbl_1_bss_6F1E0__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F1E1);
#define fn_1_A358C__fzgx_obj_lbl_1_bss_6F1E1 (*(u8 *)(lbl_1_bss_6F1E1__fzgx_owner + 0x0))
#endif
u16 fn_1_A358C__fzgx_pool_lbl_1_bss_6F1E2_fill;
SoundCarEntry fn_1_A358C__fzgx_pool_lbl_1_bss_6F1E4[11];
u32 fn_1_A358C__fzgx_pool_lbl_1_bss_6F1E4_fill[2];
u32 lbl_1_bss_6F2C8[4];
#ifdef __MWERKS__
u8 fn_1_A358C__fzgx_obj_lbl_1_bss_6F2D8[0x3E];
#else
FZGX_OWNER(lbl_1_bss_6F2D8);
#define fn_1_A358C__fzgx_obj_lbl_1_bss_6F2D8 (*(u8 (*)[62])(lbl_1_bss_6F2D8__fzgx_owner + 0x0))
#endif
u16 fn_1_A358C__fzgx_pool_lbl_1_bss_6F316_fill;
u32 fn_1_A358C__fzgx_pool_lbl_1_bss_6F318_fill[5];
s16 fn_1_A358C__fzgx_pool_lbl_1_bss_6F32C[4];

#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
static void fn_1_A3654_fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fn_1_A358C__fzgx_obj_lbl_1_bss_6EA98;
    s = *(u8 *)&fn_1_A358C__fzgx_pool_lbl_1_bss_6EA9C_pad;
    s = fn_1_A358C__fzgx_obj_lbl_1_bss_6F1D8;
    s = *(u8 *)&fn_1_A358C__fzgx_pool_lbl_1_bss_6F1D9_fill;
    s = *(u8 *)&fn_1_A358C__fzgx_obj_lbl_1_bss_6F1DC;
    s = fn_1_A358C__fzgx_obj_lbl_1_bss_6F1E0;
    s = fn_1_A358C__fzgx_obj_lbl_1_bss_6F1E1;
    s = *(u8 *)&fn_1_A358C__fzgx_pool_lbl_1_bss_6F1E2_fill;
    s = *(u8 *)&fn_1_A358C__fzgx_pool_lbl_1_bss_6F1E4;
    s = *(u8 *)&fn_1_A358C__fzgx_pool_lbl_1_bss_6F1E4_fill;
    s = *(u8 *)&lbl_1_bss_6F2C8;
    s = *(u8 *)&fn_1_A358C__fzgx_obj_lbl_1_bss_6F2D8;
    s = *(u8 *)&fn_1_A358C__fzgx_pool_lbl_1_bss_6F316_fill;
    s = *(u8 *)&fn_1_A358C__fzgx_pool_lbl_1_bss_6F318_fill;
    s = *(u8 *)&fn_1_A358C__fzgx_pool_lbl_1_bss_6F32C;
}
#pragma section code_type ".text"
#endif

#define PLAY_SE(id)                                                                 \
    if (fn_1_A358C__fzgx_obj_lbl_1_bss_6F1D8 == 0 && fn_1_A358C__fzgx_obj_lbl_1_bss_6F1DC <= 45) {          \
        fn_80067898(id);                                                            \
    }

#define ABS(v) __abs(v)

/* WARNING: compiler-diff device, not original code: opt_propagation off; removal changes 36 disassembly lines (sound/fn_1_A3654.c) */
#pragma opt_propagation off
void fn_1_A3654(void *player, u32 id) {
    f32 speed;
    u32 flags;
    u32 flags2;
    SoundCar *obj;
    void *car = player;

    speed = fn_1_8652C(SND_CAR_INDEX(car));
    flags = fn_1_864E8( (sptr)(void *)(car));
    flags2 = fn_1_864FC( (uptr)(void *)(car));

    if (fn_1_A358C__fzgx_pool_lbl_1_bss_6F1E4[id].active != 0) {
        if ((flags & 0x8) && !(lbl_1_bss_6F2C8[id] & 0x8)) {
            PLAY_SE(0xA9090E00);
        } else if ((flags & 0x20000) && !(lbl_1_bss_6F2C8[id] & 0x20000)) {
            PLAY_SE(0xA9091D00);
        } else if ((flags & 0x80) && !(lbl_1_bss_6F2C8[id] & 0x80) && !(flags & 0x200)) {
            PLAY_SE(0xA9091100);
        }

        if (flags & 0x100000) {
            PLAY_SE(0xA9091300);
        } else if (flags & 0x80000) {
            PLAY_SE(0xA9091400);
        }

        if (flags & 0x200) {
            return;
        }

        if ((flags & 0x10000) && !(lbl_1_bss_6F2C8[id] & 0x10000)) {
            PLAY_SE(0xA9091C00);
            PLAY_SE(0xA9091600);
        }

        obj = ((SoundCar *)fn_1_86254( (int)(sptr)(car)));
        if (ABS((s32)obj->unk_4B0) >= 100 && fn_1_A358C__fzgx_pool_lbl_1_bss_6F32C[id] == 0 && speed > 100.0f) {
            PLAY_SE(0xA9091B00);
            fn_1_A358C__fzgx_pool_lbl_1_bss_6F32C[id] = obj->unk_4B0;
        } else if (ABS((s32)obj->unk_4B0) < 100 && fn_1_A358C__fzgx_pool_lbl_1_bss_6F32C[id] != 0) {
            PLAY_SE(0xA9091C00);
            fn_1_A358C__fzgx_pool_lbl_1_bss_6F32C[id] = 0;
        }
    }

    if ((flags & 0x80) && !(lbl_1_bss_6F2C8[id] & 0x80)) {
        PLAY_SE(0xA9091C00);
        PLAY_SE(0xA9091600);
        fn_1_A358C__fzgx_pool_lbl_1_bss_6F32C[id] = 0;
    }

    if ((flags2 & 0x10) && ((lbl_801A66C8[0] + 1) & 7) == 0) {
        PLAY_SE(0xA9092E00);
        PLAY_SE(0xA9091200);
    }
}
#undef PLAY_SE
#undef ABS
/* fzgx:end fn_1_A3654 */

/* fzgx:begin fn_1_A3A1C */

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

/* WARNING: compiler-diff device, not original code: opt_propagation off; removal changes 38 disassembly lines (sound/fn_1_A3A1C.c) */
#pragma opt_propagation off /* as the other sound.c blocks */
void fn_1_A3A1C(void) {
    fn_1_A3A1C_SoundState *st = (fn_1_A3A1C_SoundState *)&lbl_1_bss_6EA98;
    u8 *row;
    s8 i;
    sptr id;
    u8 *pair;
    u8 *slot;
    u32 flags;
    s32 off;
    u8 volume;
    s32 level;

    row = &st->unk_74C[0];
    i = 0;
    while (i < *(s8 *)((u8 *)st + 0x82C)) {
        id = row[1];
        flags = fn_1_864E8(id);
        if ((flags & 0x10) && fn_1_8652C(SND_CAR_INDEX(id)) > lbl_1_rodata_454C) {
            volume = row[2];
            if (volume != 0) {
                off = id * 2;
                slot = (u8 *)&st->unk_8D0[0];
                if ((s8)slot[off] == 0) {
                    if (flags & 0x200) {
                        fn_80067344(1, 0x10, 0xB0270000, volume);
                        if (st->unk_740 == 0 && st->unk_744 <= 0x2D) {
                            fn_80067898(0xA9090700);
                        }
                    } else {
                        level = volume + 50;
                        level = level < 1 ? 1 : level > 127 ? 127 : level;
                        fn_80067344(1, 0x10, 0xB0270000, (u8)level);
                        if (st->unk_740 == 0 && st->unk_744 <= 0x2D) {
                            fn_80067898(0xA9090800);
                        }
                    }
                }
            }
            off = id * 2;
            slot = (u8 *)&st->unk_8D0[0];
            slot += off;
            slot[0]++;
            slot[1] = 0;
            if ((s8)slot[0] > 6) {
                slot[0] = 0;
            }
        } else {
            off = id * 2;
            pair = (u8 *)&st->unk_8D0[0];
            pair += off;
            slot = pair + 1;
            slot[0]++;
            if ((s8)slot[0] > 60) {
                pair[0] = 0;
                slot[0] = 60;
            }
        }
        row += 0x14;
        i++;
    }
}
#pragma opt_propagation reset
/* fzgx:end fn_1_A3A1C */

/* fzgx:begin fn_1_A3BD8 */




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
} fn_1_A3BD8_SoundSlot;


/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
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
#else
FZGX_OWNER(lbl_1_bss_6EA98);
#define fn_1_A3BD8__fzgx_obj_lbl_1_bss_6EA98 (*(u32 *)(lbl_1_bss_6EA98__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6EA9C);
#define fn_1_A3BD8__fzgx_obj_lbl_1_bss_6EA9C (*(u32 *)(lbl_1_bss_6EA9C__fzgx_owner + 0x0))
#define fn_1_A3BD8__lbl_1_bss_6EA9C__fzgx_offset_4 (*(u32 *)(lbl_1_bss_6EA9C__fzgx_owner + 0x4))
FZGX_OWNER(lbl_1_bss_6EAA4);
#define fn_1_A3BD8__fzgx_obj_lbl_1_bss_6EAA4 (*(u8 *)(lbl_1_bss_6EAA4__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6EAA5);
#define fn_1_A3BD8__lbl_1_bss_6EAA5__fzgx_offset_0 (*(u8 *)(lbl_1_bss_6EAA5__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6EAA6);
#define fn_1_A3BD8__fzgx_obj_lbl_1_bss_6EAA6 (*(u8 *)(lbl_1_bss_6EAA6__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6EAA8);
#define fn_1_A3BD8__fzgx_obj_lbl_1_bss_6EAA8 (*(u32 (*)[2])(lbl_1_bss_6EAA8__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6EAB0);
#define fn_1_A3BD8__fzgx_obj_lbl_1_bss_6EAB0 (*(u8 *)(lbl_1_bss_6EAB0__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6EAB4);
#define fn_1_A3BD8__fzgx_obj_lbl_1_bss_6EAB4 (*(u32 (*)[4])(lbl_1_bss_6EAB4__fzgx_owner + 0x0))
#define fn_1_A3BD8__lbl_1_bss_6EAB4__fzgx_offset_10 (*(u8 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x10))
#define fn_1_A3BD8__lbl_1_bss_6EAB4__fzgx_offset_11 (*(u8 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x11))
#define fn_1_A3BD8__fzgx_obj_lbl_1_bss_6EAC6 (*(u8 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x12))
#define fn_1_A3BD8__lbl_1_bss_6EAC6__fzgx_offset_1 (*(u8 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x13))
#define fn_1_A3BD8__lbl_1_bss_6EAC6__fzgx_offset_2 (*(u8 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x14))
#define fn_1_A3BD8__lbl_1_bss_6EAC6__fzgx_offset_3 (*(u8 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x15))
#define fn_1_A3BD8__lbl_1_bss_6EAC6__fzgx_offset_4 (*(u8 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x16))
#define fn_1_A3BD8__lbl_1_bss_6EAC6__fzgx_offset_5 (*(u8 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x17))
#define fn_1_A3BD8__lbl_1_bss_6EAC6__fzgx_offset_6 (*(u8 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x18))
#define fn_1_A3BD8__lbl_1_bss_6EAC6__fzgx_offset_7 (*(u8 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x19))
#define fn_1_A3BD8__lbl_1_bss_6EAC6__fzgx_offset_8 (*(u8 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x1A))
#define fn_1_A3BD8__lbl_1_bss_6EAC6__fzgx_offset_9 (*(u8 *)(lbl_1_bss_6EAB4__fzgx_owner + 0x1B))
#endif
u32 fn_1_A3BD8__fzgx_obj_lbl_1_bss_6EAD0[2];
fn_1_A3BD8_SoundEntry fn_1_A3BD8__lbl_1_bss_6EAD0__fzgx_offset_8[32];
#ifdef __MWERKS__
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
FZGX_OWNER(lbl_1_bss_6F1D8);
#define fn_1_A3BD8__fzgx_obj_lbl_1_bss_6F1D8 (*(u8 *)(lbl_1_bss_6F1D8__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F1DC);
#define fn_1_A3BD8__fzgx_obj_lbl_1_bss_6F1DC (*(u32 *)(lbl_1_bss_6F1DC__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F1E0);
#define fn_1_A3BD8__fzgx_obj_lbl_1_bss_6F1E0 (*(u8 *)(lbl_1_bss_6F1E0__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F1E1);
#define fn_1_A3BD8__fzgx_obj_lbl_1_bss_6F1E1 (*(u8 *)(lbl_1_bss_6F1E1__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F1E4);
#define fn_1_A3BD8__fzgx_obj_lbl_1_bss_6F1E4 (*(fn_1_A3BD8_SoundSlot (*)[4])(lbl_1_bss_6F1E4__fzgx_owner + 0x0))
#define fn_1_A3BD8__lbl_1_bss_6F1E4__fzgx_offset_50 (*(u8 (*)[4])(lbl_1_bss_6F1E4__fzgx_owner + 0x50))
#define fn_1_A3BD8__lbl_1_bss_6F1E4__fzgx_offset_54 (*(u8 *)(lbl_1_bss_6F1E4__fzgx_owner + 0x54))
FZGX_OWNER(lbl_1_bss_6F239);
#define fn_1_A3BD8__fzgx_obj_lbl_1_bss_6F239 (*(u8 *)(lbl_1_bss_6F239__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F23C);
#define fn_1_A3BD8__fzgx_obj_lbl_1_bss_6F23C (*(u32 *)(lbl_1_bss_6F23C__fzgx_owner + 0x0))
#define fn_1_A3BD8__lbl_1_bss_6F23C__fzgx_offset_4 (*(u8 *)(lbl_1_bss_6F23C__fzgx_owner + 0x4))
#define fn_1_A3BD8__lbl_1_bss_6F23C__fzgx_offset_5 (*(u8 *)(lbl_1_bss_6F23C__fzgx_owner + 0x5))
#define fn_1_A3BD8__lbl_1_bss_6F23C__fzgx_offset_6 (*(u8 *)(lbl_1_bss_6F23C__fzgx_owner + 0x6))
FZGX_OWNER(lbl_1_bss_6F243);
#define fn_1_A3BD8__fzgx_obj_lbl_1_bss_6F243 (*(u8 *)(lbl_1_bss_6F243__fzgx_owner + 0x0))
FZGX_OWNER(lbl_1_bss_6F244);
#define fn_1_A3BD8__fzgx_obj_lbl_1_bss_6F244 (*(u8 *)(lbl_1_bss_6F244__fzgx_owner + 0x0))
#define fn_1_A3BD8__lbl_1_bss_6F244__fzgx_offset_1 (*(u8 *)(lbl_1_bss_6F244__fzgx_owner + 0x1))
#define fn_1_A3BD8__lbl_1_bss_6F244__fzgx_offset_2 (*(u8 *)(lbl_1_bss_6F244__fzgx_owner + 0x2))
#define fn_1_A3BD8__lbl_1_bss_6F244__fzgx_offset_3 (*(u8 *)(lbl_1_bss_6F244__fzgx_owner + 0x3))
#define fn_1_A3BD8__lbl_1_bss_6F244__fzgx_offset_4 (*(u8 (*)[4])(lbl_1_bss_6F244__fzgx_owner + 0x4))
#define fn_1_A3BD8__lbl_1_bss_6F244__fzgx_offset_8 (*(SoundPair (*)[30])(lbl_1_bss_6F244__fzgx_owner + 0x8))
#define fn_1_A3BD8__lbl_1_bss_6F244__fzgx_offset_44 (*(SoundPair (*)[30])(lbl_1_bss_6F244__fzgx_owner + 0x44))
FZGX_OWNER(lbl_1_bss_6F2C4);
#define fn_1_A3BD8__fzgx_obj_lbl_1_bss_6F2C4 (*(s8 *)(lbl_1_bss_6F2C4__fzgx_owner + 0x0))
#endif

#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_1_A3BD8_fzgx_bss_prime(void) {
    volatile u32 s;  /* fzgx-allow: S2 primer sink */
    s = fn_1_A3BD8__fzgx_obj_lbl_1_bss_6EA98;
    s = fn_1_A3BD8__fzgx_obj_lbl_1_bss_6EA9C;
    s = fn_1_A3BD8__lbl_1_bss_6EA9C__fzgx_offset_4;
    s = fn_1_A3BD8__fzgx_obj_lbl_1_bss_6EAA4;
    s = fn_1_A3BD8__lbl_1_bss_6EAA5__fzgx_offset_0;
    s = fn_1_A3BD8__fzgx_obj_lbl_1_bss_6EAA6;
    s = fn_1_A3BD8__fzgx_obj_lbl_1_bss_6EAA8[0];
    s = fn_1_A3BD8__fzgx_obj_lbl_1_bss_6EAB0;
    s = fn_1_A3BD8__fzgx_obj_lbl_1_bss_6EAB4[0];
    s = fn_1_A3BD8__lbl_1_bss_6EAB4__fzgx_offset_10;
    s = fn_1_A3BD8__lbl_1_bss_6EAB4__fzgx_offset_11;
    s = fn_1_A3BD8__fzgx_obj_lbl_1_bss_6EAC6;
    s = fn_1_A3BD8__lbl_1_bss_6EAC6__fzgx_offset_1;
    s = fn_1_A3BD8__lbl_1_bss_6EAC6__fzgx_offset_2;
    s = fn_1_A3BD8__lbl_1_bss_6EAC6__fzgx_offset_3;
    s = fn_1_A3BD8__lbl_1_bss_6EAC6__fzgx_offset_4;
    s = fn_1_A3BD8__lbl_1_bss_6EAC6__fzgx_offset_5;
    s = fn_1_A3BD8__lbl_1_bss_6EAC6__fzgx_offset_6;
    s = fn_1_A3BD8__lbl_1_bss_6EAC6__fzgx_offset_7;
    s = fn_1_A3BD8__lbl_1_bss_6EAC6__fzgx_offset_8;
    s = fn_1_A3BD8__lbl_1_bss_6EAC6__fzgx_offset_9;
    s = fn_1_A3BD8__fzgx_obj_lbl_1_bss_6EAD0[0];
    s = fn_1_A3BD8__lbl_1_bss_6EAD0__fzgx_offset_8[0].unk_0;
    s = fn_1_A3BD8__fzgx_obj_lbl_1_bss_6F1D8;
    s = fn_1_A3BD8__fzgx_obj_lbl_1_bss_6F1DC;
    s = fn_1_A3BD8__fzgx_obj_lbl_1_bss_6F1E0;
    s = fn_1_A3BD8__fzgx_obj_lbl_1_bss_6F1E1;
    s = fn_1_A3BD8__fzgx_obj_lbl_1_bss_6F1E4[0].unk_0;
    s = fn_1_A3BD8__lbl_1_bss_6F1E4__fzgx_offset_50[0];
    s = fn_1_A3BD8__lbl_1_bss_6F1E4__fzgx_offset_54;
    s = fn_1_A3BD8__fzgx_obj_lbl_1_bss_6F239;
    s = fn_1_A3BD8__fzgx_obj_lbl_1_bss_6F23C;
    s = fn_1_A3BD8__lbl_1_bss_6F23C__fzgx_offset_4;
    s = fn_1_A3BD8__lbl_1_bss_6F23C__fzgx_offset_5;
    s = fn_1_A3BD8__lbl_1_bss_6F23C__fzgx_offset_6;
    s = fn_1_A3BD8__fzgx_obj_lbl_1_bss_6F243;
    s = fn_1_A3BD8__fzgx_obj_lbl_1_bss_6F244;
    s = fn_1_A3BD8__lbl_1_bss_6F244__fzgx_offset_1;
    s = fn_1_A3BD8__lbl_1_bss_6F244__fzgx_offset_2;
    s = fn_1_A3BD8__lbl_1_bss_6F244__fzgx_offset_3;
    s = fn_1_A3BD8__lbl_1_bss_6F244__fzgx_offset_4[0];
    s = fn_1_A3BD8__lbl_1_bss_6F244__fzgx_offset_8[0].a;
    s = fn_1_A3BD8__lbl_1_bss_6F244__fzgx_offset_44[0].a;
    s = fn_1_A3BD8__fzgx_obj_lbl_1_bss_6F2C4;
}
#pragma section code_type ".text"
#endif


void fn_1_A3BD8(s32 index, u32 value) {
    u8 on = fn_1_A3BD8__fzgx_obj_lbl_1_bss_6F1E4[index].unk_2;
    s8 level = fn_1_A3BD8__fzgx_obj_lbl_1_bss_6F1E4[index].unk_4;

    if (on != 0) {
        fn_80067344(1, 0x10, 0xB0270000, on);
        fn_80067344(1, 0x10, 0xB02A0000, level);
        if (fn_1_A3BD8__fzgx_obj_lbl_1_bss_6F1D8 == 0 && fn_1_A3BD8__fzgx_obj_lbl_1_bss_6F1DC <= 0x2D) {
            fn_80067898(value);
        }
    }
}
/* fzgx:end fn_1_A3BD8 */

/* fzgx:begin fn_1_A3C78 */

void fn_1_A3C78(s32 arg0, s32 arg1) {
    u8 *base;
    u8 *entry;

    base = (u8 *)&lbl_1_bss_6EA98;
    if (fn_1_3F864(arg0, arg1) != 0) {
        switch (arg1) {
        case 0:
            if ((fn_1_864E8(arg0) & 0x280) == 0) {
                entry = base + 0x74C;
                arg1 = 0;
                while (arg1 < *(s8 *)(base + 0x82C)) {
                    if (arg0 == *(entry + 1) && *(entry + 2) != 0) {
                        fn_80067344(1, 0x10, 0xB0270000, *(entry + 2));
                        if (base[0x740] == 0 && *(u32 *)(base + 0x744) <= 0x2D) {
                            fn_80067898(0xA9090F00);
                        }
                    }
                    entry += 0x14;
                    arg1++;
                }
            }
            break;
        }
    }
}
/* fzgx:end fn_1_A3C78 */

/* fzgx:begin fn_1_A3D5C */


#pragma pool_data off

#define ABS(x) __abs(x)
#define SQ(x) ((x) * (x))
static inline f32 fn_1_A3D5C_CLAMP(f32 x, f32 lo, f32 hi) {
    if (x < lo) {
        return lo;
    }
    if (x > hi) {
        return hi;
    }
    return x;
}

u8 fn_1_A3D5C(void *obj, s8 *pan, s8 *span, u8 *vol) {
    sptr other;
    f32 distSq;
    f32 fade;
    f32 level;
    f32 balance;
    f32 t;
    u8 ret;
    SndVec local;
    SndVec pos;
    SndVec cam;
    s16 pitch;
    s16 yaw;

    other = camera_get_mode();
    fn_1_862D4(SND_CAR_INDEX(obj), &pos);
    fn_1_681C((u8)fn_1_5910(), (u32 *)(SndVec *)(&cam));
    {
        f32 dz, dy, dx;
        /* load-then-subtract keeps each load in its difference's register (retail: fsubs f3, f3, f0) */
        dx = cam.x;
        dx -= pos.x;
        dy = cam.y;
        dy -= pos.y;
        dz = cam.z;
        dz -= pos.z;
        distSq = dx * dx;
        distSq += dy * dy;
        distSq += dz * dz;
    }
    if (distSq > 90000.0f) {
        *pan = 0;
        *span = 0;
        *vol = 0;
        return 0;
    }

    lbl_8006DCA4();
    lbl_8006E1B0( (Fn183D28Vec3 *)(SndVec *)(&pos), (Fn183D28Vec3 *)(SndVec *)(&local));
    fn_8006EF10(&local, &pitch, &yaw);

    balance = fn_1_8652C(SND_CAR_INDEX(obj));
    if (other != -1) {
        t = 0.001f * (balance - fn_1_8652C(SND_CAR_INDEX(other)));
        t = (t < -1.0f) ? -1.0f : ((t > 1.0f) ? 1.0f : t);
        if (t < 0.0f) {
            balance = 1.0f - lbl_8006D188((s16)(0.5f * (32768.0f * -t)));
        } else {
            balance = 1.0f + lbl_8006D188((s16)(0.5f * (32768.0f * t)));
        }
    } else {
        balance = 1.0f;
    }

    level = 0.5f * (32768.0f * (distSq / 90000.0f));
    level = lbl_8006D188((s16)(__OSf32tou16(level) + 0x4000));
    level = fn_1_A3D5C_CLAMP(127.0f * (balance * (level * level)), 0.0f, 127.0f);
    fade = 127.0f * fn_1_A3D5C_CLAMP(1.0f - distSq / 5625.0f, 0.0f, 1.0f);

    switch (fn_1_58C4()) {
    case 1:
        break;
    case 2:
        level *= 0.9f;
        fade *= 0.9f;
        break;
    case 3:
        level *= 0.85f;
        fade *= 0.85f;
        break;
    case 4:
        level *= 0.8f;
        fade *= 0.8f;
        break;
    }

    ret = __OSf32tou8(level);
    *vol = __OSf32tou8(fade);

    if (ABS(yaw) < 0x4000) {
        *pan = (s8)(0.0039f * (f32)(-yaw));
    } else if (yaw > 0) {
        *pan = (s8)(0.0039f * (f32)(-(0x8000 - yaw)));
    } else {
        *pan = (s8)(0.0039f * (f32)(-(-0x8000 - yaw)));
    }
    *span = (s8)(0.0039 * (ABS(yaw) - 0x4000));

    *pan = (*pan < -64) ? -64 : ((*pan > 63) ? 63 : *pan);
    *span = (*span < -64) ? -64 : ((*span > 63) ? 63 : *span);

    if (OSGetSoundMode() == 0) {
        *pan = 0;
    }
    return ret;
}
#undef ABS
#undef SQ
/* fzgx:end fn_1_A3D5C */

/* fzgx:begin fn_1_A4268 */





/* The sound TU's .bss (retail lbl_1_bss_6EA98): retail addresses every
   object below off one section base register, so they are defined here in
   retail order. */
typedef struct {
    u8 flags;
    u8 id;
    u8 unk2;
    u8 vol;
    u8 pad4[0x10];
} fn_1_A4268_Chan;

#ifdef __MWERKS__
static u8 fn_1_A4268__fzgx_obj_lbl_1_bss_6EA98[0x4];
#else
FZGX_OWNER(lbl_1_bss_6EA98);
#define fn_1_A4268__fzgx_obj_lbl_1_bss_6EA98 (*(u8 (*)[4])(lbl_1_bss_6EA98__fzgx_owner + 0x0))
#endif
static u8 fn_1_A4268__fzgx_pool_obj_sound_pad4[0x2A];
static u8 fn_1_A4268__fzgx_pool_obj_sound_enabled;       /* 0x2E */
static u8 fn_1_A4268__fzgx_pool_obj_sound_pad30[0x710];
static u8 fn_1_A4268__fzgx_pool_obj_sound_740;           /* 0x740 */
static u32 fn_1_A4268__fzgx_pool_obj_sound_744;          /* 0x744 */
static u8 fn_1_A4268__fzgx_pool_obj_sound_pad748[0x4];
static fn_1_A4268_Chan fn_1_A4268__fzgx_pool_obj_sound_chans[4]; /* 0x74C */
static u8 fn_1_A4268__fzgx_pool_obj_sound_active[0x94];  /* 0x79C */
static u32 fn_1_A4268__fzgx_pool_obj_sound_mode[0x37];   /* 0x830 */
static f32 fn_1_A4268__fzgx_pool_obj_sound_level[4];     /* 0x90C */


#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
void fzgx_bss_order(void) {
    fzgx_sink(fn_1_A4268__fzgx_obj_lbl_1_bss_6EA98);
    fzgx_sink(fn_1_A4268__fzgx_pool_obj_sound_pad4);
    fzgx_sink(&fn_1_A4268__fzgx_pool_obj_sound_enabled);
    fzgx_sink(fn_1_A4268__fzgx_pool_obj_sound_pad30);
    fzgx_sink(&fn_1_A4268__fzgx_pool_obj_sound_740);
    fzgx_sink(&fn_1_A4268__fzgx_pool_obj_sound_744);
    fzgx_sink(fn_1_A4268__fzgx_pool_obj_sound_pad748);
    fzgx_sink(fn_1_A4268__fzgx_pool_obj_sound_chans);
    fzgx_sink(fn_1_A4268__fzgx_pool_obj_sound_active);
    fzgx_sink(fn_1_A4268__fzgx_pool_obj_sound_mode);
    fzgx_sink(fn_1_A4268__fzgx_pool_obj_sound_level);
}
#pragma section code_type ".text"
#endif


/* Number of the car's four units with bit 2 set. */
#define FN_1_A4268_COUNT(n, car)                                   \
    n = 0;                                                         \
    if ((*(u32 *)((u8 *)(car) + 0x244) & 0x4) != 0) { n = 1; }     \
    if ((*(u32 *)((u8 *)(car) + 0x2A0) & 0x4) != 0) { n++; }       \
    if ((*(u32 *)((u8 *)(car) + 0x2FC) & 0x4) != 0) { n++; }       \
    if ((*(u32 *)((u8 *)(car) + 0x358) & 0x4) != 0) { n++; }

static inline u8 fn_1_A4268_CountUnits(void *id) {
    u8 count = 0;
    void *car = fn_1_86254( (int)(sptr)(id));
    u32 unit;
    for (unit = 0; unit < 4; unit++) {
        if ((*((u8 *)car + 0x244 + unit * 0x5C) & 0x4) != 0) {
            count++;
        }
    }
    return count;
}

void fn_1_A4268(void *arg0, u32 arg1, u32 arg2, u32 arg3) {
    sptr v0;
    f32 v1;
    u32 j;
    u8 v23;
    u32 v19;
    u8 v12;
    u8 v13;
    u8 v4;
    u8 v5;
    u8 v7;
    u32 i;
    void *v14;
    f32 v15;
    u8 v27;
    s8 v30;
    s32 v31;
    f32 v40;
    u8 loc_C;
    u8 loc_8;
    s32 t0;
    void *t2;

    v12 = 0;
    v13 = 0;
    t0 = fn_1_58C4();
    if (fn_1_A4268__fzgx_pool_obj_sound_enabled == 0) {
        return;
    }
    v4 = 0;
    v5 = 0;
    if ((u32)t0 > 1) {
        for (i = 0; i < t0; i++) {
            v0 = fn_1_A4268__fzgx_pool_obj_sound_chans[i].id;
            if ((u32)v0 != 255 && (fn_1_864E8( (sptr)(v0)) & 0x2) != 0) {
                v4 = i;
                break;
            }
        }
        for (j = 0; j < t0; j++) {
            v0 = fn_1_A4268__fzgx_pool_obj_sound_chans[j].id;
            if ((u32)v0 != 255) {
                v7 = 0;
                t2 = fn_1_86254( (int)(v0));
                for (v31 = 0; v31 < 4; v31++) {
                    if ((*(u32 *)((u8 *)t2 + 0x244 + v31 * 0x5C) & 0x4) != 0) {
                        v7++;
                    }
                }
                if (v7 != 0) {
                    v5 = j;
                    break;
                }
            }
        }
    }
    if (v4 == arg2) {
        v12 = 1;
    }
    if (v5 == arg2) {
        v13 = 1;
    }
    v14 = fn_1_86254( (int)(sptr)(arg0));
    if (v12 != 0) {
        if (fn_1_8652C(SND_CAR_INDEX(arg0)) > lbl_1_rodata_454C && fn_1_3F864() != 0 && (arg1 & 0x880) == 0 && (arg1 & 0x2) != 0) {
            v15 = *(f32 *)((u8 *)v14 + 384);
            if (v15 < lbl_1_rodata_4474) {
                v1 = lbl_1_rodata_4588 - (f32)(lbl_1_rodata_458C * v15);
            } else {
                v1 = lbl_1_rodata_4588 + (f32)(lbl_1_rodata_4590 * v15);
            }
            loc_C = __OSf32tou8(v1);
            if (fn_1_A4268__fzgx_pool_obj_sound_enabled != 0) {
                fn_80063094(6, (sptr)(0xA6000000), loc_C); /* fzgx-allow: A2 sound command code */
            }
            if (fn_1_A4268__fzgx_pool_obj_sound_enabled != 0) {
                fn_80063094(6, (sptr)(0xA5100000), arg3 & 0xFF); /* fzgx-allow: A2 sound command code */
            }
            fn_1_A4268__fzgx_pool_obj_sound_chans[arg2].flags |= 8;
        }
        v0 = fn_1_A4268__fzgx_pool_obj_sound_mode[arg2];
        if ((v0 & 0x2) == 0 || ((arg1 & 0x80) != 0 && (v0 & 0x80) == 0) || ((arg1 & 0x800) != 0 && (v0 & 0x800) == 0)) {
            if ((fn_1_A4268__fzgx_pool_obj_sound_chans[arg2].flags & 0x8) != 0) {
                if (fn_1_A4268__fzgx_pool_obj_sound_enabled != 0) {
                    fn_80063094(6, (sptr)(0xA6000000), 0); /* fzgx-allow: A2 sound command code */
                }
                if (fn_1_A4268__fzgx_pool_obj_sound_enabled != 0) {
                    fn_80063094(6, (sptr)(0xA5100000), 0); /* fzgx-allow: A2 sound command code */
                }
                fn_1_A4268__fzgx_pool_obj_sound_chans[arg2].flags &= ~8;
            }
        }
    }
    v19 = (arg1 & 0x80);
    if (v19 != 0) {
        return;
    }
    FN_1_A4268_COUNT(v23, v14);
    if (v23 != 0) {
        v40 = lbl_1_rodata_4564 * fn_1_A4268__fzgx_pool_obj_sound_level[(uptr)arg0];
        loc_8 = __OSf32tou8(v40);
        v27 = fn_1_A4268__fzgx_pool_obj_sound_chans[arg2].vol;
        if (v27 < loc_8) {
            v27++;
        } else if (v27 > loc_8) {
            v27--;
        }
        fn_1_A4268__fzgx_pool_obj_sound_chans[arg2].vol = (v27 > 127) ? 127 : v27;
        if (fn_1_A4268__fzgx_pool_obj_sound_active[arg2] == 0) {
            fn_80067344(1, 16, 0xB0270000, fn_1_A4268__fzgx_pool_obj_sound_chans[arg2].unk2);
            if (fn_1_A4268__fzgx_pool_obj_sound_740 == 0 && fn_1_A4268__fzgx_pool_obj_sound_744 <= 45) {
                fn_80067898(0xA9092900);
            }
        }
        fn_1_A4268__fzgx_pool_obj_sound_active[arg2] = v23;
    } else {
        v30 = (fn_1_A4268__fzgx_pool_obj_sound_chans[arg2].vol = 0);
        if (v30 > 0) {
            v30--;
        }
        fn_1_A4268__fzgx_pool_obj_sound_chans[arg2].vol = v30;
    }
    if (v13 == 0) {
        return;
    }
    if (v23 != 0) {
        v0 = (arg3 & 0xFF) + 50;
        arg3 = ((v0 < 1) ? 1 : ((v0 > 127) ? 127 : v0)) & 0xFF;
        if (v19 != 0 && (fn_1_A4268__fzgx_pool_obj_sound_chans[arg2].flags & 0x10) != 0) {
            if (fn_1_A4268__fzgx_pool_obj_sound_enabled != 0) {
                fn_80063094(7, (sptr)(0xA6000000), 0); /* fzgx-allow: A2 sound command code */
            }
            if (fn_1_A4268__fzgx_pool_obj_sound_enabled != 0) {
                fn_80063094(7, (sptr)(0xA5100000), 0); /* fzgx-allow: A2 sound command code */
            }
            fn_1_A4268__fzgx_pool_obj_sound_chans[arg2].flags &= ~16;
            return;
        }
        v27 = fn_1_A4268__fzgx_pool_obj_sound_chans[arg2].vol;
        if (fn_1_A4268__fzgx_pool_obj_sound_enabled != 0) {
            fn_80063094(7, (sptr)(0xA6000000), v27); /* fzgx-allow: A2 sound command code */
        }
        if (fn_1_A4268__fzgx_pool_obj_sound_enabled != 0) {
            fn_80063094(7, (sptr)(0xA5100000), arg3); /* fzgx-allow: A2 sound command code */
        }
        fn_1_A4268__fzgx_pool_obj_sound_chans[arg2].flags |= 16;
    } else if ((fn_1_A4268__fzgx_pool_obj_sound_chans[arg2].flags & 0x10) != 0) {
        if (fn_1_A4268__fzgx_pool_obj_sound_enabled != 0) {
            fn_80063094(7, (sptr)(0xA6000000), 0); /* fzgx-allow: A2 sound command code */
        }
        if (fn_1_A4268__fzgx_pool_obj_sound_enabled != 0) {
            fn_80063094(7, (sptr)(0xA5100000), 0); /* fzgx-allow: A2 sound command code */
        }
        fn_1_A4268__fzgx_pool_obj_sound_chans[arg2].flags &= ~16;
    }
}
/* fzgx:end fn_1_A4268 */

/* fzgx:begin fn_1_A47F4 */




#pragma pool_data off

static inline f32 fn_1_A47F4_CLAMP(f32 x, f32 lo, f32 hi) {
    if (x < lo) {
        return lo;
    }
    if (x > hi) {
        return hi;
    }
    return x;
}


void fn_1_A47F4(s32 index, u8 vol, u32 player, s8 *pitch, s8 *fine) {
    s32 closer;
    s32 faster;
    u8 id;
    s32 mode;
    s32 state;
    f32 speed;
    f32 bend;
    f32 scale;
    f32 d0;
    f32 d1;
    f32 base;
    f32 dist;
    f32 rel;
    Vec3 pos;
    Vec3 next;
    Vec3 cam;
    Vec3 eye;

    id = lbl_1_bss_6F1E4[index].id;
    fn_1_862D4(SND_CAR_INDEX((uptr)(u8)(id)), (SndVec *)(Vec3 *)(&pos));
    fn_1_8658C(id, &next);
    speed = fn_1_8652C(SND_CAR_INDEX((uptr)(u8)(id)));
    fn_1_681C(player, (u32 *)(Vec3 *)(&cam));
    fn_1_6898(player, (u32 *)(Vec3 *)(&eye));

    dist = 216.0 * lbl_8006D0B4(mathutil_vec_distance_sq(&cam, &eye));
    d1 = mathutil_vec_distance_sq(&next, &eye);
    d0 = mathutil_vec_distance_sq(&pos, &cam);
    if (d0 <= d1) {
        closer = 1;
    } else {
        closer = 0;
    }
    if (dist > speed) {
        faster = 1;
    } else {
        faster = 0;
    }
    base = 1.7322835f * __OSu8tof32(&vol);
    base = 220.0f + base;
    rel = dist - speed;
    if (speed >= 1025.0f) {
        speed = 1025.0f;
    }
    if (dist >= 925.0f) {
        dist = 925.0f;
    }
    speed = 1225.0f - speed;
    dist = 1225.0f - dist;

    mode = camera_get_mode();
    state = camera_get_state();
    if (mode == id && (s8)state != 9) {
        scale = 1.0f;
    } else if (faster) {
        scale = 1.0f;
    } else {
        rel = __fabs(rel);
        if (rel > 50.0f) {
            scale = 50.0f / rel;
        } else {
            scale = 1.0f;
        }
    }
    bend = base * (dist / (speed * scale));
    bend = (bend - base) / 1.0594631;
    bend = 0.01f * bend;
    bend = fn_1_A47F4_CLAMP(bend, -3.0f, 32.0f);
    if (closer | (lbl_1_bss_6F1E4[index].flags & 1)) {
        lbl_1_bss_6F1E4[index].pitch = bend;
    } else {
        bend = lbl_1_bss_6F1E4[index].pitch;
        bend -= 1.0f;
        bend = fn_1_A47F4_CLAMP(bend, -3.0f, 32.0f);
        lbl_1_bss_6F1E4[index].pitch = bend;
    }
    *pitch = __OSf32tos8(bend);
    bend = (bend - __OSs8tof32(pitch)) / 0.015625f;
    *fine = __OSf32tos8(bend);
    *pitch = (*pitch < -3) ? -3 : ((*pitch > 32) ? 32 : *pitch);
    *fine = (*fine < -64) ? -64 : ((*fine > 63) ? 63 : *fine);
}
#undef FN_1_A4268_COUNT
/* fzgx:end fn_1_A47F4 */

/* fzgx:begin fn_1_A4BC8 */
typedef struct {
    u8 pad[0x10C];
    s32 field_10C;
    s32 field_110;
} fn_1_A4BC8_State;

void fn_1_A4BC8(s32 id, u8 index, fn_1_A4BC8_State *state) {
    u32 flags;

    /* WARNING: compiler-diff device, not original code: the (uptr) casts keep retail's r30/r29 assignment; a plain id swaps them */
    flags = fn_1_864E8((uptr)id);
    fn_1_86254((uptr)id);

    if (!(flags & 0x00010880)) {
        if (state->field_10C && state->field_110 &&
            !(lbl_1_bss_6F1D8) && lbl_1_bss_6F1DC <= 0x2D) {
            fn_80067898(0xA9061800);
        }

        if ((flags & 0x00040000) &&
            !(lbl_1_bss_6F1D8) && lbl_1_bss_6F1DC <= 0x2D) {
            fn_80067898(0xA9092000);
        }
    }
}
/* fzgx:end fn_1_A4BC8 */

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
/* fzgx:end fn_1_A4F18 */

/* fzgx:begin fn_1_A50C8 */
void fn_1_A50C8(s32 index) {
    u32 value;

    if (index > 0x28) {
        value = 0xA9100700;
    } else {
        value = lbl_1_rodata_45D0[index * 2];
    }

    fn_80067344(2, 0xF, 0xB0270000, 0x7F);

    if (!lbl_1_bss_6F1D8 && lbl_1_bss_6F1DC <= 0x2D) {
        fn_80067898(value);
    }
}
/* fzgx:end fn_1_A50C8 */

/* fzgx:begin fn_1_A514C */
void fn_1_A514C(s32 index) {
    u32 value;

    if (index <= 0x28) {
        value = lbl_1_rodata_45D0[index * 2 + 1];
        fn_80067344(2, 0xf, 0xb0270000, 0x7f);
        if (lbl_1_bss_6F1D8 == 0 && lbl_1_bss_6F1DC <= 0x2d) {
            fn_80067898(value);
        }
    }
}
/* fzgx:end fn_1_A514C */

/* fzgx:begin fn_1_A51C8 */
void fn_1_A51C8(s16 index) {
    u32 value;

    if (index <= 6) {
        value = lbl_1_rodata_4718[index];
        fn_80067344(2, 0xF, 0xB0270000, 0x7F);

        if (!lbl_1_bss_6F1D8 && lbl_1_bss_6F1DC <= 0x2D) {
            fn_80067898(value);
        }
    }
}
/* fzgx:end fn_1_A51C8 */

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

/* fzgx:begin fn_1_A5344 */
/* WARNING: compiler-diff device, not original code: opt_dead_assignments off; removal changes 62 disassembly lines (sound/fn_1_A4BC8.c) */
#pragma opt_dead_assignments off
void fn_1_A5344(u8 value, s16 index) {
    u8 *table;
    s32 i;

    /* WARNING: compiler-diff device, not original code: retail addresses lbl_1_bss_6F41C/6F1D8/6F1DC off the lbl_1_bss_6EA98 section base; naming the objects changes 205 lines (needs the TU-level section layout) */
    table = (*(u8 (*)[])&lbl_1_bss_6EA98) + 0x984;
    if (table[index] > value) {
        for (i = 0; i < (table[index] - value); i++) {
            if ((value - i) % 10 == 0 &&
                (*(u8 (*)[])&lbl_1_bss_6EA98)[0x740] == 0 &&
                *(u32 *)((*(u8 (*)[])&lbl_1_bss_6EA98) + 0x744) <= 0x2d) {
                fn_80067898(0xa9010300);
            }
        }
    } else if (table[index] < value) {
        for (i = 0; i < (value - table[index]); i++) {
            if ((value - i) % 10 == 0 &&
                (*(u8 (*)[])&lbl_1_bss_6EA98)[0x740] == 0 &&
                *(u32 *)((*(u8 (*)[])&lbl_1_bss_6EA98) + 0x744) <= 0x2d) {
                fn_80067898(0xa9010300);
            }
        }
    }

    table[index] = value;
}
#pragma opt_dead_assignments reset
/* fzgx:end fn_1_A5344 */

/* fzgx:begin fn_1_A5470 */
// Starts the requested sound and suppresses playback when the channel limit is reached.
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

/* fzgx:begin fn_1_A54FC */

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


void fn_1_A54FC(void) {
    u32 flags;

    if (((*(fn_1_A54FC_SoundData *)&lbl_1_bss_6EA98).unk_7a4 & 1) == 0 ||
        (*(fn_1_A54FC_SoundData *)&lbl_1_bss_6EA98).unk_740 != 0) {
        return;
    }

    (*(fn_1_A54FC_SoundData *)&lbl_1_bss_6EA98).unk_880++;
    if ((*(fn_1_A54FC_SoundData *)&lbl_1_bss_6EA98).unk_880 == 0x78) {
        if ((*(fn_1_A54FC_SoundData *)&lbl_1_bss_6EA98).unk_740 == 0 &&
            (*(fn_1_A54FC_SoundData *)&lbl_1_bss_6EA98).unk_744 <= 0x2d) {
            fn_80067898(0xA9065100);
        }
        flags = (*(fn_1_A54FC_SoundData *)&lbl_1_bss_6EA98).unk_7a4;
        (*(fn_1_A54FC_SoundData *)&lbl_1_bss_6EA98).unk_880 = 0;
        (*(fn_1_A54FC_SoundData *)&lbl_1_bss_6EA98).unk_7a4 = flags & ~1;
    }
}
/* fzgx:end fn_1_A54FC */

/* fzgx:begin fn_1_A5590 */
// fn_1_A5590: empty in retail (single blr).
void fn_1_A5590(void) {
}
/* fzgx:end fn_1_A5590 */

/* fzgx:begin fn_1_A5594 */
/* begin game/main_rel/car_test_types.h (deltawave784/fzgx@13b0aeca (CC0)) */
#ifndef GAME_MAIN_REL_CAR_TEST_TYPES_H
#define GAME_MAIN_REL_CAR_TEST_TYPES_H

// Types (and the externs that name them) of car_test.c, hoisted out of its prologue so that
// a block can compile standalone and under the prologue. Hand-owned (librarian).









typedef struct {
    u32 flags;
    u8 pad_4[0x5];
    u8 count;
    u8 pad_A[0x14AE];
    f64 pad_14B8;
} CarTestInfo;



#endif  // GAME_MAIN_REL_CAR_TEST_TYPES_H

/* end game/main_rel/car_test_types.h */


extern const f32 lbl_1_rodata_48C4; /* 250000.0f */
extern const f32 lbl_1_rodata_4470; /* 1.0f */
extern const f32 lbl_1_rodata_4474; /* 0.0f */
extern const f32 lbl_1_rodata_4564; /* 127.0f */
extern const f32 lbl_1_rodata_4578; /* 0.0039f */

static inline f32 clamp_value(f32 x, f32 hi, f32 lo)
{
    return x < lo ? lo : (x > hi ? hi : x);
}

void fn_1_A5594(u32 arg0, Fn183D28Vec3 *pos)
{
    Fn183D28Vec3 rel;
    f32 listener[3];
    s16 dist;
    s16 angle;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 scaled;
    /* WARNING: compiler-diff device, not original code: one-field f32 carrier; a plain f32 changes 14 disassembly lines */
    struct { f32 value; } distance;
    f32 t;
    u8 vol;
    s8 raw;
    s8 pan;

    fn_1_681C((u8)fn_1_5910(), (u32 *)listener);
    dx = listener[0];
    dx = dx - pos->x;
    dy = listener[1] - pos->y;
    dz = listener[2] - pos->z;
    distance.value = dx * dx;
    distance.value = dy * dy + distance.value;
    distance.value = dz * dz + distance.value;
    if (distance.value > lbl_1_rodata_48C4) {
        return;
    }
    lbl_8006DCA4();
    lbl_8006E1B0(pos, &rel);
    fn_8006EF10(&rel, &dist, &angle);
    {
        /* WARNING: compiler-diff device, not original code: one-field f32 carrier; a plain f32 changes 16 disassembly lines */
        struct { f32 value; } hi;
        hi.value = lbl_1_rodata_4470;
        t = hi.value - distance.value / lbl_1_rodata_48C4;
        t = clamp_value(t, hi.value, lbl_1_rodata_4474);
    }
    /* retail: OSFastCast __OSf32tou8 (psq_st ..., 1, qr2; lbz) */
    scaled = lbl_1_rodata_4564 * t;
    vol = __OSf32tou8(scaled);
    if (__abs(angle) < 0x4000) {
        raw = lbl_1_rodata_4578 * -angle;
    } else if (angle > 0) {
        raw = lbl_1_rodata_4578 * -(0x8000 - angle);
    } else {
        raw = lbl_1_rodata_4578 * -(-0x8000 - angle);
    }
    pan = raw < -64 ? -64 : (raw > 63 ? 63 : raw);
    if (OSGetSoundMode() == 0) {
        pan = 0;
    }
    fn_80067344(1, 16, 0xB0270000, vol);
    fn_80067344(1, 16, 0xB02A0000, pan);
    if (lbl_1_bss_6F1D8 == 0 && lbl_1_bss_6F1DC <= 45) {
        fn_80067898(arg0);
    }
    fn_80067344(1, 16, 0xB02A0000, 0);
}
/* fzgx:end fn_1_A5594 */

/* fzgx:begin fn_1_A5848 */
u8 fn_1_A5848(void) {
    return lbl_1_bss_6F1E0;
}
/* fzgx:end fn_1_A5848 */

/* fzgx:begin fn_1_A5858 */
void fn_1_A5858(u8 value) {
    lbl_1_bss_6F1E0 = value;
}
/* fzgx:end fn_1_A5858 */

/* fzgx:begin fn_1_A5864 */




void fn_1_A5864(void) {
    if (lbl_1_bss_6EAD0.unk_0 != 0) {
        if (lbl_1_bss_6EAD0.unk_0->unk_0 != 0 &&
            fn_8004C658( (ADXTHandle *)(uptr)(lbl_1_bss_6EAD0.unk_0->unk_0)) == 3) {
            if (fn_8004BBCC( (ADXTHandle *)(uptr)(lbl_1_bss_6EAD0.unk_0->unk_0)) == 0) {
                ADXT_Pause( (ADXTHandle *)(uptr)(lbl_1_bss_6EAD0.unk_0->unk_0), 1);
            }
        }

        if (lbl_1_bss_6EAD0.unk_0->unk_4 != 0 &&
            fn_8004C658( (ADXTHandle *)(uptr)(lbl_1_bss_6EAD0.unk_0->unk_4)) == 3) {
            if (fn_8004BBCC( (ADXTHandle *)(uptr)(lbl_1_bss_6EAD0.unk_0->unk_4)) == 0) {
                ADXT_Pause( (ADXTHandle *)(uptr)(lbl_1_bss_6EAD0.unk_0->unk_4), 1);
            }
        }

        if (fn_1_3FC38() != 0) {
            if (lbl_1_bss_6EAB4__fzgx_offset_12.unk_0 != 0) {
                fn_800674FC(0x10, 0xA0000300, 0);
            }
            if (lbl_1_bss_6EAB4__fzgx_offset_12.unk_0 != 0) {
                fn_800674FC(0x10, 0xA0000400, 0);
            }
            if (lbl_1_bss_6EAB4__fzgx_offset_12.unk_0 != 0) {
                fn_800674FC(0, 0xA0020000, 0);
            }
        }
    }
}
/* fzgx:end fn_1_A5864 */

/* fzgx:begin fn_1_A59AC */




// Updates active sound handles and emits the sound-system notification when enabled.
void fn_1_A59AC(void) {
    u8 *sound = (u8 *)&lbl_1_bss_6EA98;

    if (*(u32 *)(sound + 0x38) != 0) {
        if (*(u32 *)(*(uptr *)(sound + 0x38)) != 0 &&
            fn_8004C658( (ADXTHandle *)(uptr)(*(uptr *)(*(uptr *)(sound + 0x38)))) == 3 &&
            fn_8004BBCC( (ADXTHandle *)(uptr)(*(uptr *)(*(uptr *)(sound + 0x38)))) != 0) {
            ADXT_Pause( (ADXTHandle *)(uptr)(*(uptr *)(*(uptr *)(sound + 0x38))), 0);
        }

        if (fn_1_3FC38() == 0 || *(sound + 0x749) == 0) {
            if (*(u32 *)(*(uptr *)(sound + 0x38) + 4) != 0 &&
                fn_8004C658( (ADXTHandle *)(uptr)(*(uptr *)(*(uptr *)(sound + 0x38) + 4))) == 3 &&
                fn_8004BBCC( (ADXTHandle *)(uptr)(*(uptr *)(*(uptr *)(sound + 0x38) + 4))) != 0) {
                ADXT_Pause( (ADXTHandle *)(uptr)(*(uptr *)(*(uptr *)(sound + 0x38) + 4)), 0);
            }
        }

        if (fn_1_3FC38() != 0 && *(sound + 0x2e) != 0) {
            fn_800674FC(0, 0xA0030000, 0);
        }
    }
}
/* fzgx:end fn_1_A59AC */

/* fzgx:begin fn_1_A5AA0 */


typedef struct Fn1A5AA0Section {
    u8 pad_0[0x20];
    u32 unk20;
    u8 pad_24[0x10];
    void (*unk34)(void);
    u8 pad_38[0x10];
    u32 unk48;
} Fn1A5AA0Section;

typedef struct Fn1A5AA0Object {
    void *unk0;
    void *unk4;
} Fn1A5AA0Object;

void fn_1_A5AA0(const char *arg0, Fn1A5AA0Object *arg1) {
    u8 *p = (u8 *)&lbl_1_data_33FF0;
    AvFile buf;
    u32 count;
    s32 flag;
    u32 avail;
    uptr link;
    Fn1A5AA0Section *s;
    u32 sz;
    void *b;

    if ((s32)lbl_1_bss_6F5C0 >= 10) {
        OSReport((const char *)(p + 0x148), arg0);
        OSPanic((const char *)(p + 0x150), 0x3b, (const char *)(p + 0x160));
    }

    count = lbl_1_bss_6F5C0;
    lbl_1_bss_6F5C0 = count + 1;
    *(u32 *)((u8 *)&lbl_1_bss_6F5C4 + (count << 2)) = (uptr)arg1;
    arg1->unk0 = 0;
    arg1->unk4 = 0;

    if (fn_80006B70(arg0, &buf) != 0) {
        avail = ((uptr)fn_80006DE8(&buf) + 0x1f) & ~0x1f;
        flag = avail;
        arg1->unk0 = (void *)fn_1_45D0(lbl_801A6410, avail, (const char *)(p + 0x150), 0x48);
        flag = fn_80006D1C(&buf, arg1->unk0, flag, 0);
        fn_80006CE4(&buf);

        if (flag != 0) {
            s = (Fn1A5AA0Section *)arg1->unk0;
            link = ((((0x1f) + ((uptr)s)) + s->unk48)) & ~0x1f;
            sz = (link + s->unk20) - (uptr)s;

            if (sz > avail) {
                flag = ((s32)fn_80009CD4(s, sz, (const char *)(p + 0x150), 0x55));
                if (flag == 0) {
                    b = (void *)fn_1_45D0(lbl_801A6410, ((Fn1A5AA0Section *)arg1->unk0)->unk20, (const char *)(p + 0x150), 0x58);
                    arg1->unk4 = b;
                    link = (uptr)b;
                }
            }

            if (flag != 0) {
                OSLinkFixed(arg1->unk0, (void *)link);
            } else {
                OSLink(arg1->unk0, (void *)link);
            }

            FZGX_MODULE_ENTRY(void (*)(void), arg1->unk0, FZGX_MODULE_PROLOG,
                              ((Fn1A5AA0Section *)arg1->unk0)->unk34)();
        } else {
            OSReport((const char *)(p + 0x148), arg0);
            OSPanic((const char *)(p + 0x150), 0x64, (const char *)(p + 0x17c));
        }
    } else {
        OSReport((const char *)(p + 0x148), arg0);
        OSPanic((const char *)(p + 0x150), 0x69, (const char *)(p + 0x190));
    }
}
/* fzgx:end fn_1_A5AA0 */
