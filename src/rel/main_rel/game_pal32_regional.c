/* PAL (GFZP01) code-only regional fragments of rel/main_rel/game.c: the USA blocks of the functions whose PAL retail code is the same; file-scope data
   definitions are extern declarations (the data stays the retail one), symbol names are PAL's. USA does not build this file. */
#include "types.h"
#include "mmu_addr.h"
#include "mmu.h"
#include "fzgx_endian.h"
#include "dolphin/types.h"
#include "dolphin/arq.h"
#include "font.h"
#include "dolphin/hw_regs.h"
#include "psvec.h"
#include "game/pad.h"
#include "fzgx_layout.h"
#include "layout_check.h"
#include "rel/main_rel/coli_work.h"
#include "rel/main_rel/sound_system.h"
#include "game/main_rel/car_types.h"
#include "rel/main_rel/game_slot.h"
#include "rel/main_rel/game_task.h"
#include "rel/main_rel/game_link.h"
#include "rel/main_rel/replay_racer.h"
#ifndef __MWERKS__
/* sel_static_disp_bss.h: the objects 0x8E51D..0x8E594 are members of lbl_1_bss_8E518 */
#include "rel/main_rel/sel_static_disp_bss.h"
#endif
/* Accepted shortcut (for now): the prototypes of functions of other translation units in this file follow the
 * retail call sites of game.c. Some differ from the definition that main has in the other file:
 * s32 result where the other file returns u32 (fn_1_467F4, fn_1_13018, ghost_test_record_flag0, fn_1_F9D44,
 * fn_1_F22D4), u8 fn_1_F45B4, s8 parameter of fn_1_86900 (each call sign-extends the argument), int parameter of
 * fn_1_8627C, GXColor * parameter of fn_1_49F0 and fn_1_49514, char * result of fn_1_7F58C, typed parameters of
 * fn_1_3F8C, fn_1_45D0, fn_1_12F28C, fn_1_12F30C, fn_800713E0 and fn_8004CD70. */
typedef Car GameCar;
typedef struct RaceBuf RaceBuf;
typedef struct BurnerSlot BurnerSlot;
typedef struct Racer Racer;
typedef struct GXColor {
    u8 r, g, b, a;
} GXColor; /* Layouts of objects other TUs own (copied from the generated module headers) */
typedef struct {
    u8 pad_0[0x4];
    u32 unk_4;
    u32 unk_8;
    u32 unk_C;
    u8 pad_10[0x18];
} Obj_1_data_27DE0; /* fn_1_2C97C */
typedef struct PadButtons {
    u16 unk_0;
    u8 pad_2[0x6];
    u16 unk_8;
    u8 pad_A[0x6];
    u16 unk_10;
    u16 unk_12;
} PadButtons;
extern PadButtons lbl_1_bss_9F8[4]; /* fn_1_2CBAC */
typedef struct {
    u16 unk_0;
    u8 unk_2;
    u8 unk_3;
    u8 unk_4[4];
    u16 unk_8[4];
    u16 unk_10;
    u16 unk_12;
    f32 unk_14;
    f32 unk_18;
    f32 unk_1C;
    char unk_20[0xC0];
    u8 unk_E0;
    u8 unk_E1;
    u8 unk_E2;
    u8 unk_E3;
    u8 unk_E4;
    u8 unk_E5;
    u8 unk_E6[5];
    u8 unk_EB;
} Obj5138;
struct Obj3C30; /* fn_1_2DE00 */
typedef CarProgress GameRaceRecord; /* fn_1_2DE00 */
typedef struct {
    u8 pad_0[0x81C0];
} GameRaceBuf; /* fn_1_2FDBC */
struct fn_1_2FDBC_sub {
    u8 pad_0[0xB];
    u8 unk_B;
}; /* fn_1_2FDBC */
struct fn_1_2FDBC_arg {
    u32 unk_0;
    s16 unk_4;
    s16 unk_6;
    f32 unk_8;
    f32 unk_C;
    f32 unk_10;
    f32 unk_14;
    u8 pad_18[0x14];
    f32 unk_2C;
    u8 pad_30[0x1F0];
    f32 unk_220;
    u8 pad_224[0x8];
    f32 unk_22C;
    u8 pad_230[0x244];
    s8 unk_474;
#if FZGX_RETAIL_LAYOUT
    u8 pad_475[0x27];
#else
    /* CarBody's pointer slots at host width (unk_49C is at 0x4B8) */
    u8 pad_475[0xF];
    uptr unk_484;
    void *unk_488[4];
    void *unk_498;
#endif
    CarProgress *unk_49C;
}; /* fn_1_2FDBC */
struct fn_1_2FDBC_loc {
    f32 unk_0;
    f32 unk_4;
    f32 unk_8;
    f32 unk_C;
    f32 unk_10;
    f32 unk_14;
    f32 unk_18;
    f32 unk_1C;
    f32 unk_20;
    u8 pad_24[0x94];
}; /* fn_1_30054 */
typedef struct {
    u32 unk_0;  // 4 loads, 1 stores
    u32 unk_4;  // 4 loads, 1 stores
    u32 unk_8;  // 2 loads, 1 stores
    u32 unk_C;  // 2 loads, 1 stores
    u32 unk_10;  // 2 loads, 1 stores
    u32 unk_14;  // 2 loads, 1 stores
    u32 unk_18;  // 3 loads, 1 stores
    u32 unk_1C;  // 3 loads, 1 stores
    u32 unk_20;  // 3 loads, 1 stores
    u32 unk_24;  // 3 loads, 1 stores
    u32 unk_28;  // 3 loads, 1 stores
    u32 unk_2C;  // 3 loads, 1 stores
    u8 pad_30[0x18];
    u32 unk_48;  // 3 loads, 3 stores
    u32 unk_4C;  // 3 loads, 3 stores
    u32 unk_50;  // 3 loads, 3 stores
    u32 unk_54;  // 3 loads, 3 stores
    u32 unk_58;  // 3 loads, 3 stores
    u32 unk_5C;  // 3 loads, 3 stores
    u8 pad_60[0x4];
    u16 unk_64;  // 2 loads, 2 stores
    u16 unk_66;  // 2 loads, 2 stores
    u16 unk_68;  // 2 loads, 2 stores
    u16 unk_6A;  // 3 loads, 3 stores
    u8 pad_6C[0x8C];
    u32 unk_F8;  // 4 loads, 2 stores
    u32 unk_FC;  // 2 loads, 0 stores
    u32 unk_100;  // 12 loads, 12 stores
    u32 unk_104;  // 5 loads, 2 stores
    u32 unk_108;  // 2 loads, 0 stores
    u32 unk_10C;  // 2 loads, 0 stores
    u32 unk_110;  // 12 loads, 9 stores
    u32 unk_114;  // 6 loads, 3 stores
    u8 pad_118[0x120];
    u32 unk_238;  // 2 loads, 0 stores
    u32 unk_23C;  // 2 loads, 0 stores
    u32 unk_240;  // 2 loads, 0 stores
    u32 unk_244;  // 2 loads, 0 stores
    u32 unk_248;  // 2 loads, 0 stores
    u32 unk_24C;  // 2 loads, 0 stores
    u32 unk_250;  // 2 loads, 0 stores
    u32 unk_254;  // 2 loads, 0 stores
    u16 unk_258;  // 2 loads, 0 stores
    u8 pad_25A[0x5106];
} Obj_1_bss_7F0C0; /* fn_1_30054 */
typedef struct {
    u32 unk_0;
    u32 unk_4;
    u32 unk_8;
    u32 unk_C;
    u32 unk_10;
    u32 unk_14;
    u32 unk_18;
    u32 unk_1C;
} BurnerWork; /* fn_1_3181C */
typedef struct GameEntry {
    u16 unk_0;
    s16 unk_2;
    u32 unk_4;
    u8 unk_8;
    u8 pad_9[0x3];
    u32 unk_C;
    u8 pad_10[0x10];
} GameEntry; /* fn_1_31C3C */
typedef GameTaskRecord Record; /* fn_1_31C3C */
struct BurnerSlot {
    Record ranking[10];
    Record bestLap;
    u16 maxSpeed;
    u8 s162;
    u8 unk_163;
    u8 s164;
    u8 s165;
    u8 s166;
    u8 s167;
    u8 s168;
    u8 pad_169[0x17];
}; /* BurnerSlot: see BurnerSlot */
/* fn_1_327F8 */
/* fn_1_327F8 */
struct fn_1_327F8_lbl_1_bss_25B88 {
    uptr unk_0;
}; /* fn_1_32A40 */
typedef struct {
    f32 unk_0;
    f32 unk_4;
    f32 unk_8;
    f32 unk_C;
    f32 unk_10;
    f32 unk_14;
    u8 flags;
    u8 unk_19;
} RacerStatus; /* fn_1_331EC */
typedef struct Input { u32 head; f32 f4,f8,fc,f10,f14; u8 pad18[0x1c]; f32 f34; u8 pad38[0xc]; f32 f44; u8 pad48[0x70]; } Input; /* fn_1_34924 */
struct Racer {
    u32 unk_0;
    s16 unk_4;
    s16 unk_6;
    f32 unk_8;
    u8 pad_C[0x30];
    u8 unk_3C[0x68];
    f32 unk_A4;
    u8 pad_A8[0x14];
    f32 unk_BC;
    u8 pad_C0[0x18];
    f32 unk_D8;
    u8 pad_DC[0xA0];
    f32 unk_17C;
    u8 pad_180[0x4];
    f32 unk_184;
    u8 pad_188[0x3];
    u8 unk_18B;
    u8 pad_18C[0x68];
    f32 unk_1F4;
    f32 unk_1F8;
    f32 unk_1FC;
    f32 unk_200;
    f32 unk_204;
    u8 pad_208[0x8];
    u16 unk_210;
    u8 pad_212[0x1];
    u8 unk_213;
    u16 unk_214;
    u8 pad_216[0x1];
    u8 unk_217;
    u32 unk_218;
    u8 pad_21C[0x4];
    f32 unk_220;
    f32 unk_224;
    u8 pad_228[0x4];
    f32 unk_22C;
    u8 pad_230[0x244];
    s8 unk_474;
    s8 unk_475;
    u8 pad_476[0xC];
    u8 unk_482;
#if FZGX_RETAIL_LAYOUT
    u8 pad_483[0x19];
#else
    /* CarBody's pointer slots at host width: the machines are the CarBody array fn_1_83070
       allocates, so res[i] must stride and reach members like CarBody */
    u8 pad_483[0x1];
    uptr unk_484;
    void *unk_488[4];
    void *unk_498;
#endif
    GameRaceRecord *unk_49C;
    u8 pad_4A0[0x22];
    u8 unk_4C2;
    u8 pad_4C3[0x19];
    f32 unk_4DC;
    u8 pad_4E0[0x2D];
    u8 unk_50D;
    u8 pad_50E[0x72];
    f32 unk_580;
    u8 pad_584[0x8];
    u32 unk_58C;
    u8 unk_590;
    u8 pad_591[0x48];
    u8 unk_5D9;
    u8 pad_5DA[0x46];
}; /* conflict 0x475: s8 unk_475 (Racer) vs u8 unk_475 (Racer) */
/* conflict 0x49C: GameRaceRecord* unk_49C (Racer) vs void* unk_49C (Racer) */
/* Racer: see Racer */
/* fn_1_34F38 */
typedef struct {
    void *unk_0;
    void *unk_4;
    u8 pad_8[8];
    u8 unk_10[0x4A248];
    u8 unk_4A258[0x4A248];
} InitObj; /* fn_1_359B8 */
typedef struct GameEntrant {
    u8 unk_0;
    u8 name;
    u8 letter;
    u8 pad_3[0x8];
    u8 unk_B;
} GameEntrant; /* fn_1_36330 */
typedef struct {
    u8 pad_0[LAYOUT_OFFSETOF(ColiWork, unk_8B4)];
    u8 unk_8B4;
    u8 unk_8B5;
    u16 unk_8B6;
} Obj_801A66CC;
CHECK_SIZE(GameLinkSlot, 0x1C);
CHECK_SIZE(GameLinkRec, 0x94);
CHECK_SIZE(GameLinkCars, 0x8);
CHECK_SIZE(GameLink, 0x68);
CHECK_OFFSET(GameLink, unk_4, 0x4);
CHECK_OFFSET(GameLink, unk_C, 0xC);
CHECK_OFFSET(GameLink, unk_14, 0x14);
CHECK_OFFSET(GameLink, unk_1C, 0x1C);
CHECK_OFFSET(GameLink, unk_20, 0x20);
CHECK_OFFSET(GameLink, unk_24, 0x24);
CHECK_OFFSET(GameLink, unk_38, 0x38);
CHECK_OFFSET(GameLink, unk_4C, 0x4C);
CHECK_OFFSET(GameLink, unk_50, 0x50);
CHECK_OFFSET(GameLink, unk_60, 0x60);
CHECK_OFFSET(GameLink, unk_64, 0x64); /* fn_1_3867C */
typedef struct GameCarData {
    CarPart parts[3];
} GameCarData; /* fn_1_3867C */
typedef struct GameRecord {
    u8 pad_0[0x2];
    s16 unk_2;
    u8 pad_4[0x4];
    u8 unk_8;
    u8 pad_9[0x17];
} GameRecord; /* fn_1_3867C */
typedef enum { GAME_SHIFT_SINGLE = 0, GAME_SHIFT_MULTI = 4 } GameShift; /* fn_1_38BBC */
typedef struct {
    u32 unk_0;
    u8 pad_4[0xE];
} Obj_1_bss_6EAB4; /* fn_1_3DE80 */
typedef struct {
    f32 x, y, z;
} GameVec; /* fn_1_3F8EC */
typedef struct {
    u32 unk_0;
    u8 pad_4[0x78];
    Vec3 unk_7c;
    u8 pad_88[0x64];
    s32 unk_ec;
    u8 pad_f0[0x124];
    u16 unk_214;
} ObjA; /* fn_1_3F8EC */
typedef struct {
    u8 pad_0[0x50];
    Vec3 unk_50;
} ObjB; /* fn_1_40710 */
typedef struct {
    u8 state;
    u8 enabled;
    u8 applied;
    u8 flags;
    char *text;
    f32 unk_8;
    f32 unk_C;
    f32 unk_10;
    f32 unk_14;
    f32 unk_18;
    f32 unk_1C;
    u32 unk_20;
    u8 pad_24[4];
    GXColor unk_28;
    GXColor unk_2C;
} Fn40710Object;
extern void ADXT_Pause(struct ADXTHandle *, s32);
extern void ADXT_Stop(void *);
extern void DCInvalidateRange(void *addr, u32 nBytes);
extern u32 GXGetTexBufferSize(u32, u32, u32, u32, u32);
extern u32 OSGetTick(void);
extern s64 OSGetTime(void);
extern void OSPanic(const void *, u32, const char *, ...);
extern void VIWaitForRetrace(void);
extern f64 __fabs(f64);
extern s16 camera_get_entry_field_0x2(u32 index);
extern s32 camera_get_flags(void);
extern u32 camera_get_status(void);
extern void camera_set_state_flag(u8);
extern void camera_update(void);
extern u32 fn_1_101C0(void);
extern void fn_1_104710(void);
extern void fn_1_1049E0(void *arg0, f32 arg1);
extern void fn_1_1050D0(void);
extern void fn_1_105724(void);
extern void fn_1_106EB0(void *);
extern void fn_1_1280(s32);
extern void fn_1_128F10(void);
extern void fn_1_128F54(void);
extern void fn_1_12907C(void);
extern void fn_1_12AB38(void *arg0);
extern u32 fn_1_12AF50(u32);
extern u32 fn_1_12AF64(void);
extern void fn_1_12B120(u8 *arg0, void *arg1, void *arg2, s32 *arg3, void *arg4, s32 *arg5);
extern void fn_1_12B3F8(void *arg0, void *arg1, void *arg2, s32 *arg3, void *arg4, s32 *arg5);
extern void fn_1_12B5B4(s16, s16);
extern void fn_1_12C060(GameLinkSlot *);
extern void fn_1_12C0EC(GameLinkSlot *);
extern s16 fn_1_12C7B8(s16);
extern s16 fn_1_12C930(s16);
extern char *fn_1_12D254(s32, s32);
extern s16 fn_1_12EF24(s16 row, s16 column);
extern void fn_1_12EF80(s16, s16 *, s16 *);
extern void fn_1_12F10C(void *);
extern void fn_1_12F194(void);
extern void fn_1_12F28C(void *arg0, s32 *task, s32 priority, u8 *arg3);
extern void fn_1_12F30C(void *arg0, s32 *task);
extern void fn_1_12F308(void);
extern void fn_1_12F358(u16);
extern s32 fn_1_13018(void);
extern void fn_1_14A00C(void);
extern void fn_1_14A028(void);
extern void fn_1_14A17C(void);
extern char *fn_1_14EA74(s16 arg0, char *arg1, s16 arg2);
extern void fn_1_14F38C(GameEntry *, RaceBuf *);
extern void fn_1_154708(uptr);
extern void fn_1_1547FC(void);
extern s32 fn_1_154C84(void);
extern void fn_1_154CC4(s32);
extern void fn_1_1554D0(void);
extern void fn_1_15555C(void);
extern s32 fn_1_1555B0(s32);
extern void fn_1_155F9C(u32);
extern void fn_1_155FA8(u32);
extern void fn_1_1566F8(s32, RacerStatus *);
extern void fn_1_156754(s32);
extern void fn_1_1567A8(s32);
extern void fn_1_159478(s32, s32, s32);
extern void fn_1_1596DC(int);
extern char *fn_1_15BA78(char *name);
extern void fn_1_15C36C(void);
extern void fn_1_15E260(s32 arg0);
extern void fn_1_15E27C(void);
extern void fn_1_15E330(s32 index, u32 value, void *arg);
extern void fn_1_15E3E0(s32 index, u32 value);
extern void fn_1_15E434(uptr value);
extern void fn_1_15E44C(void);
extern void fn_1_15E540(s32 index, void *arg);
extern void fn_1_15E5E4(s32 index, void *arg);
extern void fn_1_15E688(s32 index, u32 value, u8 state, void *arg);
extern void fn_1_15E764(s32 index, void *arg);
extern void fn_1_22B10(void *, f32);
extern void fn_1_22E8C(Racer*,Input*);
extern void fn_1_3308(void);
extern u8 fn_1_3BB0(u32);
extern void fn_1_3C98(void);
extern void fn_1_3CC4(void);
extern void fn_1_3CF0(void *buf, u32 count);
extern s32 fn_1_3F8C(char *name, void *func, void *arg, s32 priority);
extern void *fn_1_4010(s32 arg0, void *arg1);
extern void *fn_1_4030(void *arg0);
extern uptr fn_1_4060(void);
extern void fn_1_407C(void);
extern void fn_1_41A8(void);
extern void fn_1_426C(u32);
extern void fn_1_4310(u32 arg0);
extern void fn_1_4324(u32);
extern u32 fn_1_4338(void);
extern uptr fn_1_434C(void);
extern uptr fn_1_435C(uptr value);
extern void fn_1_43E8(u32);
extern void fn_1_43F4(void);
extern u32 fn_1_44A4(void);
extern u32 fn_1_451C(void);
extern void fn_1_451E4(void);
extern void *fn_1_45D0(u32 heap, u32 size, char *file, s32 line);
extern void *fn_1_4630(u32 heap, u32 size, const char *file, s32 line);
extern void fn_1_465D0(char *value, u32 flag);
extern s32 fn_1_467F4(void);
extern void fn_1_469BC(void);
extern void fn_1_46A60(void);
extern u32 fn_1_46A8C(u32);
extern void fn_1_46B4(int heap, void *ptr, const char *file, int line);
extern s32 fn_1_46B44(void (*)(void *), void *);
extern u32 fn_1_46C60(void);
extern void fn_1_46EA8(u32);
extern void fn_1_46EE8(void);
extern void fn_1_4706C(void);
extern void fn_1_479F0(s16 index);
extern void fn_1_47E54(s32);
extern void fn_1_47F74(s32);
extern void fn_1_48004(s32 index, s32 image);
extern void fn_1_4811C(int arg);
extern void fn_1_48140(int);
extern void fn_1_48164(int);
extern void fn_1_484CC(s32);
extern s32 fn_1_485A8(s32);
extern u16 fn_1_48690(u32);
extern u16 fn_1_486C4(u32);
extern void fn_1_49410(void);
extern void fn_1_494DC(s16);
#include "font_color.h"
#include "rel/main_rel/game_mode.h"
#include "rel/main_rel/task_pool.h"
extern void fn_1_4954C(f32);
extern void fn_1_4955C(f32 value1, f32 value2);
extern void fn_1_49590(f32 value);
extern void fn_1_495A0(f32);
extern void fn_1_495B0(u32 value);
extern void fn_1_495C8(u8 value);
extern void fn_1_495FC(void);
extern void fn_1_49614(void);
extern void fn_1_496FC(f32, f32);
extern void fn_1_49F0(GXColor *color);
extern void fn_1_4A00(s32 enabled, u8 mode, void *value);
extern void fn_1_4A0D8(const char *);
extern u32 fn_1_4AEC0(u32 value);
extern u32 fn_1_4AEE8(u32);
extern void fn_1_4AF10(void *);
extern f32 fn_1_4B068(char *);
extern f32 fn_1_4B090(char *);
extern int fn_1_4C10(void);
extern void fn_1_4CC0(void);
extern void fn_1_4DE04(void);
extern void fn_1_50A90(void *, u32, u32, u32, u32);
extern void fn_1_5124(uptr, uptr);
extern s8 fn_1_5370(s8 arg0, s32 arg1);
extern void fn_1_545B8(void);
extern void fn_1_556B8(void *);
extern void fn_1_55FF0(f32);
extern void fn_1_56018(s32);
extern void fn_1_560F0(s32, void *);
extern void fn_1_56B8(void);
extern void fn_1_584D4(void);
extern void fn_1_58694(void);
extern void fn_1_58854(void);
extern void fn_1_58994(void);
extern u32 fn_1_58C4(void);
extern void fn_1_58C6C(void);
extern void fn_1_58D38(void);
extern u32 fn_1_5910(void);
extern void fn_1_59290(void);
extern void fn_1_5948(u32);
extern void fn_1_627C(s32 index);
extern void fn_1_6400(void);
extern void fn_1_6BC0(void);
extern void fn_1_7269C(u32, u32, void *);
extern void fn_1_76BF8(void);
extern void fn_1_789AC(void);
extern void fn_1_789E8(void);
extern void fn_1_78EBC(void);
extern void fn_1_79100(void);
extern void fn_1_7ACDC(u32);
extern void fn_1_7B084(int, int);
extern u32 fn_1_7BA08(u16 maxLights, u16 maxSpecs, u16 maxSets);
extern void fn_1_7BA48(u8 *buf);
extern void fn_1_7BAF8(u8 *buf);
extern void fn_1_7E9C4(void);
extern void fn_1_7EAE8(void);
extern void *fn_1_7F49C(s16 arg0, s16 arg1, void *arg2);
extern void* fn_1_7F518(s16 car_type, void* car, s32 initialize);
extern char *fn_1_7F58C(s16, void *, u8, s32);
extern void fn_1_8001C(void);
extern void fn_1_80058(u8, GameEntry *);
extern void fn_1_8019C(void *);
extern void fn_1_81164(GameCar *, s16, s16);
extern void fn_1_81408(GameCar *, u8, u8);
extern u32 fn_1_8171C(s32);
extern void fn_1_8176C(void *);
extern void fn_1_81778(void);
extern void fn_1_817C0(void);
extern void fn_1_81808(s8 *);
extern void fn_1_81834(s8, s8, s8);
extern void fn_1_82724(void *, void *, void *, u32, u32);
extern void *fn_1_82EDC(s16, s16, void *);
extern Racer *fn_1_83070(void *, void *, GameEntry *, u32);
extern void fn_1_835E0(void *, void *, void *);
extern f32 fn_1_84038(void *, s16, u8, f32);
extern u8 fn_1_84794(s16);
extern void fn_1_85878(void);
extern void fn_1_8589C(Obj3C30 *);
extern void fn_1_8616C(void);
extern void fn_1_86194(f32);
extern void fn_1_861B4(void);
extern s32 fn_1_8623C(void);
extern Racer *fn_1_86254(s32);
extern uptr fn_1_8627C(int index);
extern s8 fn_1_86624(void);
extern u8 fn_1_86810(s32);
extern GameCar *fn_1_868C0(s8 index);
extern GameCar *fn_1_86900(s8);
extern void fn_1_87074(void);
extern u32 fn_1_8C884(s32);
extern u32 fn_1_8D5F0(s16);
extern int fn_1_8D72C(s16);
extern s16 fn_1_8D7C8(void);
extern void fn_1_8D894(Racer *);
extern void fn_1_8D988(void);
extern void fn_1_8DAB4(void);
extern s32 fn_1_8DB94(void);
extern void fn_1_8DBA4(s32);
extern u32 fn_1_8DBB0(void);
extern void fn_1_8DD54(void);
extern void fn_1_981C4(void);
extern void fn_1_98230(void);
extern void fn_1_982C4(void);
extern void fn_1_9835C(void);
extern void fn_1_98590(void);
extern void fn_1_9A578(void);
extern void fn_1_9A5CC(void);
extern void fn_1_9A770(void);
extern void fn_1_9A7BC(void);
extern void fn_1_9A958(int, int);
extern void fn_1_A0680(void);
extern void fn_1_A0978(void);
extern u32 fn_1_A0AA4(void);
extern void fn_1_A0C68(void);
extern void fn_1_A0D20(void);
extern u32 fn_1_A11EC(void);
extern void fn_1_A1588(void *h, u8 track);
extern void fn_1_A1DCC(u8);
extern void fn_1_A2210(u8);
extern void fn_1_A2D84(u32 arg0);
extern void fn_1_A2DC4(u32 arg0);
extern void fn_1_A2DF4(int arg0, u32 arg1, int arg2);
extern void fn_1_A2E24(int arg0, u32 arg1, int arg2);
extern void fn_1_A4F18(s32);
extern u32 fn_1_A7024(f32, f32, f32, f32);
extern void fn_1_A714C(f32 *a, f32 *b, f32 *c, f32 *d);
extern void fn_1_A75DC(GameCar *, s32);
extern void fn_1_A8F78(void);
extern void fn_1_A96DC(void);
extern void fn_1_A96EC(void);
extern int fn_1_B7E98(int);
extern void fn_1_C3A0C(Racer *machine);
extern void fn_1_C42F4(Racer *cars);
extern void fn_1_C47B4(void);
extern void fn_1_C6F80(u8);
extern void fn_1_C6F8C(void);
extern void fn_1_C7224(void);
extern void fn_1_CB404(u8 value);
extern void fn_1_D0728(void);
extern void fn_1_D0790(void);
extern void fn_1_D07AC(u32, u32);
extern void fn_1_D07C4(u32 arg0, u32 arg1);
extern void fn_1_D1780(void);
extern void fn_1_D17E8(void);
extern void fn_1_D1848(void);
extern void fn_1_D19B8(void *);
extern void fn_1_D1C94(void);
extern void fn_1_D1F88(void);
extern void fn_1_D2404(void);
extern void fn_1_D27B8(void);
extern u32 fn_1_D2FB0(void);
extern void fn_1_D3214(void);
extern void fn_1_D3474(void);
extern void fn_1_DCF54(GameVec *, GameVec *, GameVec *);
extern u32 fn_1_E3324(void);
extern void fn_1_E35F0(void);
extern void fn_1_E3778(void);
extern void fn_1_E38D4(void);
extern void fn_1_E39F0(void);
extern void fn_1_E49D4(void);
extern void fn_1_E95B4(void);
extern void fn_1_E9770(uptr a, uptr b, u8 race_type, u8 course);
extern u16 fn_1_E9CFC(void);
extern void fn_1_EA314(s32);
extern void fn_1_EB074(s32);
extern void fn_1_EB080(int mode);
extern s32 fn_1_EB200(void);
extern s32 fn_1_EB248(void);
extern s32 fn_1_F1B84(void);
extern void fn_1_F2008(s32 arg);
extern void fn_1_F220C(s32);
extern s32 fn_1_F2280(s32);
extern s32 fn_1_F22D4(void);
extern u32 fn_1_F2338(s32, u32);
extern void fn_1_F23D8(void);
extern void fn_1_F23E8(void);
extern void fn_1_F2780(u8 humans, u8 *ports);
extern void fn_1_F2DDC(void);
extern void fn_1_F2E50(s32);
extern void fn_1_F2EB8(void);
extern void fn_1_F2EDC(void);
extern void fn_1_F2EFC(void);
extern s32 fn_1_F2F34(void);
extern s32 fn_1_F2F58(void);
extern void fn_1_F2F84(void);
extern void fn_1_F326C(void *state);
extern void fn_1_F37F4(void);
extern void fn_1_F38C0(void);
extern void fn_1_F3AB0(void *obj);
extern void fn_1_F3BC0(void);
extern u32 fn_1_F4594(void);
extern u32 fn_1_F45A4(void);
extern u8 fn_1_F45B4(void);
extern void fn_1_F70D0(void);
extern void fn_1_F7128(void);
extern void fn_1_F7308(void);
extern void fn_1_F7338(s32, s32, s32);
extern void fn_1_F7578(void);
extern void fn_1_F78AC(void *);
extern void fn_1_F78D8(void *);
extern s32 fn_1_F7EDC(s16);
extern void fn_1_F7F48(s16 value);
extern int fn_1_F8334(s16);
extern void fn_1_F83F0(s16 arg0);
extern int fn_1_F8A38(u8);
extern void fn_1_F8A58(u32 value);
extern void fn_1_F8C00(s32 value);
extern u8 fn_1_F8C50(s32 arg0);
extern u32 fn_1_F8D10(void);
extern void fn_1_F8D38(u32 value);
extern s32 fn_1_F9D44(u32 arg);
extern void fn_1_F9D68(u32 arg);
extern void fn_1_F9DE8(u32 param);
extern void fn_1_F9F2C(u8, u8, u8, u8);
extern void fn_1_F9FB4(void);
extern u32 fn_1_F9FEC(void);
extern void fn_1_FA038(void);
extern u32 fn_1_FA070(void);
extern void fn_1_FA154(u8, u8);
extern int fn_1_FA180(u8, u8);
extern void fn_1_FA67C(s32);
extern void fn_1_FCF74(void);
extern void fn_80006E10(const char *path);
extern void fn_80008BA8(void *dst, void *src, u32 size);
extern void fn_80008BEC(void *dest, int value, u32 size);
extern u32 fn_80008E84(u32);
extern int fn_80008F88(void *start, void *end);
extern void fn_80009064(u32);
extern u32 fn_800090A4(u32 heap);
extern s32 fn_8004BD5C(struct ADXTHandle *);
extern void *fn_8004CD70(s32 arg0, void *arg1, s32 size);
extern void fn_80067344(int arg0, int arg1, u32 arg2, int arg3);
extern void fn_8006CE1C(f32);
extern void fn_8006E294(void *);
extern void fn_8006EF10(void *, s16 *, s16 *);
extern void fn_800713E0(void *, void *);
extern void fn_80072558(void);
extern void fn_80074D18(u32);
extern s32 ghost_test_record_flag0(s32 arg);
#ifdef __MWERKS__
extern u8 lbl_1_bss_17AC;
#else
#include "rel/main_rel/live_camera_state.h"
#endif
extern uptr lbl_1_bss_38460[7];
extern Obj_1_bss_6EAB4 lbl_1_bss_6EAB4;
extern SoundSystem lbl_1_bss_6EAD0;
typedef struct {
    u8 unk_0;
    u8 unk_1;
    u8 unk_2;
    u8 pad_3;
    u8 unk_4;
    u8 unk_5;
    u8 unk_6;
    u8 pad_7;
    u16 unk_8;
    u8 unk_A;
    u8 pad_B;
    f32 unk_C;
    f32 unk_10;
} SoundSlot;
extern SoundSlot lbl_1_bss_6F1E4[4];
extern u32 lbl_1_bss_6F23C;
extern u8 lbl_1_bss_6F316;
extern u8 lbl_1_bss_6F317;
extern u8 lbl_1_bss_6F31A;
extern u8 *lbl_1_bss_718C0;
extern u8 lbl_1_bss_718E0[];
extern Obj_1_bss_7F0C0 lbl_1_bss_7F0C0;
typedef struct {
    u8 pad_0[0x19];
    u8 unk_19;
} Obj_1_bss_8B3A0_AtA4;
typedef struct {
    u8 pad_0[0x2];
    s16 unk_2;
    u8 pad_4[0x4];
    u8 unk_8;
    u8 pad_9[0x17];
} Obj_1_bss_8B3A0_ElemC;
typedef struct {
    s16 unk_0;
    s16 unk_2;
} Obj_1_bss_8B3A0_ElemB0;
typedef struct {
    s16 unk_0;
    s16 unk_2;
} Obj_1_bss_8B3A0_ElemC0;
typedef struct {
    s16 unk_0;
    s16 unk_2;
} Obj_1_bss_8B3A0_ElemD0;
typedef struct {
    s16 unk_0;
    u8 pad_2[0x2];
    s16 unk_4;
    u8 pad_6[0x2];
    s16 unk_8;
    u8 pad_A[0x2];
    Obj_1_bss_8B3A0_ElemC unk_C[4];
    s16 unk_8C;
    u8 pad_8E[0x2];
    s16 unk_90;
    s16 unk_92;
    u32 unk_94;
    u8 pad_98[0x6];
    u8 unk_9E;
    u8 unk_9F[4];
    u8 pad_A3[0x1];
    Obj_1_bss_8B3A0_AtA4 *unk_A4;
    u8 pad_A8[0x8];
    Obj_1_bss_8B3A0_ElemB0 unk_B0[4];
    Obj_1_bss_8B3A0_ElemC0 unk_C0[4];
    Obj_1_bss_8B3A0_ElemD0 unk_D0[4];
    u32 unk_E0[4];
    u32 unk_F0[4];
    u32 unk_100[4];
    u32 unk_110[4];
    u32 unk_120;
    u32 unk_124;
    u8 unk_128;
    u8 unk_129;
    u8 pad_12A[0x2];
    s16 unk_12C;
    s16 unk_12E;
    s16 unk_130;
    s16 unk_132;
    s16 unk_134;
    s16 unk_136;
    s16 unk_138;
    s16 unk_13A;
    s16 unk_13C;
    u8 pad_13E[0x2];
    u32 unk_140;
    u8 pad_144[0x2];
    s16 unk_146;
    s16 unk_148;
    u8 pad_14A[0x2];
} Obj_1_bss_8B3A0;
extern Obj_1_bss_8B3A0 lbl_1_bss_8B3A0;
extern u8 lbl_1_bss_8B5F0;
extern u8 lbl_1_bss_8B5F1;
extern BurnerWork lbl_1_bss_8B5F4;
#ifdef __MWERKS__
extern u8 lbl_1_bss_8E51D;
#else
#define lbl_1_bss_8E51D (lbl_1_bss_8E518.unk_8E51D)
#endif
#ifdef __MWERKS__
extern s16 lbl_1_bss_960;
extern s16 lbl_1_bss_962;
extern s16 lbl_1_bss_968;
extern u16 lbl_1_bss_96A;
#endif
extern char lbl_1_bss_9C[12];
extern u8 lbl_1_data_1A2B4[];
extern u8 lbl_1_data_1EA28[12];
extern void *lbl_1_data_2A8D8[21];
extern void *lbl_1_data_2A92C[21];
extern u8 lbl_1_data_2B0D4[0x70];
extern u8 lbl_1_data_2B60[4],lbl_1_bss_D70[8];
extern char *lbl_1_data_2BD54[][6];
extern const u32 lbl_1_rodata_0[];
extern const FontDrawPacket lbl_1_rodata_26F8;
extern const u32 lbl_1_rodata_28[];
extern const u8 lbl_1_rodata_DB38[32];
extern const u16 lbl_1_rodata_DB58[];
extern const u16 lbl_1_rodata_DB94[];
extern const u16 lbl_1_rodata_DB9C[];
extern const u16 lbl_1_rodata_DBDC[];
extern const u16 lbl_1_rodata_DBE4[4][5][6];
extern const u16 lbl_1_rodata_DCD4[];
extern const u16 lbl_1_rodata_DCDC[4][5][2];
extern const u16 lbl_1_rodata_DD2C[4];
extern const u16 lbl_1_rodata_DD34[6][3];
extern f32 lbl_8006D188(s16 angle);
extern u32 lbl_8006D24C(f32, f32);
extern f32 lbl_8006D6FC(void *, void *);
extern u32 lbl_8006D7F4(f32, f32, f32);
extern void lbl_8006DB74(void *);
extern void lbl_8006DBAC(void *arg0);
extern u32 lbl_8006DCA4(void);
extern void lbl_8006E1B0(void *, void *);
extern u32 lbl_801A63C0;
extern void *lbl_801A63D0;
/* The current heap handle of the DOL's allocator (a locked copy of the SDK's OSAlloc.c: fn_80008EC8 = OSInitAlloc sets it
   to -1, fn_80008E84 = OSSetCurrentHeap). The SDK declares its __OSCurrHeap with the same qualifier. Every real use is
   the load `lis; addi; lwz 0(rX)`. */
/* fzgx-allow: S2 the SDK's OSAlloc.c declares the current heap handle volatile */
extern volatile u32 lbl_801A6410;
void fn_1_2C768(u32 *arg0);
void fn_1_2C7C4(u8 *value, const u8 *target, int step);
uptr fn_1_2C908(void);
s32 fn_1_2C97C(void);
void fn_1_2CBAC(void);
void fn_1_2D038(void);
void fn_1_2D524(Obj5138 *arg0);
void fn_1_2D888(Obj5138 *box);
void fn_1_2DB50(Obj5138 *obj);
void fn_1_2DE00(s32 arg0);
s32 fn_1_2DF98(void);
void fn_1_2E1B8(void);
void fn_1_2E268(void);
void fn_1_2E3B4(GamePlayer *arg0, Racer *arg1);
void fn_1_2E928(Racer *racer);
s32 fn_1_2EBB8(u32 flags, u8 kind);
s32 fn_1_2EE3C(void);
void fn_1_2F294(void);
void fn_1_2FAA0(void);
void fn_1_2FDBC(struct fn_1_2FDBC_arg *arg0);
void fn_1_30054(void);
void fn_1_304A8(void);
void fn_1_30824(void);
void fn_1_30D84(void);
void fn_1_3129C(s32 arg);
void fn_1_3181C(void);
void fn_1_31C3C(u32 player);
void fn_1_320A4(void);
void fn_1_32200(Racer *racer, s32 port);
int fn_1_32600(Racer* obj);
void fn_1_327F8(Racer *arg0, u32 arg1);
void fn_1_32A40(Racer *racer);
void fn_1_331EC(Racer *r);
int fn_1_33890(Obj3C30 *arg0);
void fn_1_33A20(void);
void fn_1_34924(u16 *timer);
void fn_1_34AC0(s8 *arr, s8 start, s8 total, s32 mode);
void fn_1_34E08(void);
void fn_1_34F38(InitObj* obj);
void fn_1_35124(void);
void fn_1_3514C(void* arg0, int arg1);
void fn_1_35174(void);
void fn_1_35178(u32* arg0);
void fn_1_3522C(void);
void fn_1_359B8(void);
void fn_1_35BC4(void);
void fn_1_36330(void);
void fn_1_36A94(u32 arg0, void *arg1);
RaceBuf *fn_1_36AD0(void);
void fn_1_36ADC(void);
void fn_1_36B10(void);
void fn_1_37AA8(void);
void fn_1_37E98(void);
void fn_1_382C4(void);
void fn_1_384E8(void);
void fn_1_385A4(void);
void fn_1_3867C(void);
void fn_1_38BBC(void);
void fn_1_38CF4(void);
void fn_1_3908C(void);
void fn_1_391F0(void);
void fn_1_39420(void);
void fn_1_395CC(void);
void fn_1_39C60(void);
void fn_1_3A044(void);
void fn_1_3A2C4(void);
void fn_1_3A330(void);
void fn_1_3AEC4(void);
void fn_1_3B11C(void);
void fn_1_3B7D4(void);
void fn_1_3C880(void);
void fn_1_3CDB0(void);
void fn_1_3CE94(void);
void fn_1_3DB9C(void);
void fn_1_3DDAC(void);
void fn_1_3DE80(void);
void fn_1_3E5D0(void);
void fn_1_3E628(void);
void fn_1_3E62C(void);
void fn_1_3E66C(void);
void fn_1_3E670(void);
void fn_1_3E6D8(void);
void fn_1_3EA70(void);
void fn_1_3EA90(u8 count, u8 *name_src, u8 *code_src, u32 *value_src);
void fn_1_3EB78(u8 count, u8 *names, u8 *codes, u32 *values);
void fn_1_3EC88(u8 count, GameEntrant *src);
void fn_1_3ED8C(Obj3C30 *setup, u8 unk_4, u8 unk_1404, u8 course, u8 unk_7, u8 racers, u32 flags);
void fn_1_3EF08(u8 value);
void fn_1_3EF8C(u8 value);
s32 fn_1_3EFA8(void);
extern void fn_1_3EFF0(void (*arg1)(struct Obj3C30 *), u8 arg2);
extern void fn_1_3F02C(void (*arg1)(Obj3C30 *gs));
int fn_1_3F038(void);
s16 fn_1_3F0C8(void);
GameRaceRecord *fn_1_3F0D8(u32 index, f32 *value, u8 *flag);
u8 fn_1_3F114(void);
u8 fn_1_3F13C(void);
s32 fn_1_3F164(void);
s32 fn_1_3F1AC(void);
s32 fn_1_3F1D4(void);
u8 fn_1_3F1F8(void);
u8 fn_1_3F23C(u32 index);
u8 fn_1_3F250(u32 index);
u8 fn_1_3F264(u32 index);
void fn_1_3F2A0(void);
s32 fn_1_3F440(u8 index);
void fn_1_3F4B8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, u8 arg5);
void fn_1_3F4FC(void);
void fn_1_3F5F8(void);
void fn_1_3F75C(void);
void fn_1_3F7A0(u32* self);
u32 fn_1_3F7D0(void);
u8 fn_1_3F7E0(void);
void fn_1_3F800(u32 value);
void fn_1_3F810(u8 value, u32 input);
void fn_1_3F834(u8 value);
void fn_1_3F844(u16 value);
u32 fn_1_3F854(void);
u8 fn_1_3F864(void);
void fn_1_3F894(void);
u32 fn_1_3F8C0(void);
void fn_1_3F8D0(void);
void fn_1_3F8EC(f32 arg0);
void fn_1_3FBF4(u32 arg0);
u16 fn_1_3FC18(void);
u32 fn_1_3FC28(void);
u8 fn_1_3FC38(void);
u32 fn_1_3FC48(void);
u32 fn_1_3FC58(void);
void fn_1_3FC68(s32 enabled);
u32 fn_1_3FC8C(void);
u8 fn_1_3FC9C(void);
void fn_1_3FCB0(s32 value);
void fn_1_3FCD4(u32 mask);
void fn_1_3FCF8(void);
void fn_1_3FDA8(uptr arg0, uptr arg1);
void fn_1_3FF90(void);
int fn_1_4017C(void);
int fn_1_40224(void);
s32 fn_1_402A4(u32 index);
int fn_1_402D4(void);
int fn_1_40354(void);
void fn_1_403D4(Fn40710Object *obj);
void fn_1_4068C(Fn40710Object *obj);
void fn_1_40710(Fn40710Object *obj);
void fn_1_408E8(Fn40710Object *obj);
u8 *fn_1_40B14(void);
s32 fn_1_40B20(void);
u8 fn_1_40BB4(void);
void fn_1_40BD4(void);
void fn_1_40BE4(void);
void fn_1_40D44(void);
void fn_1_40E08(u32 arg0);
u8 fn_1_40ED4(void);
u32 fn_1_40EE4(void);
u32 fn_1_40F34(void);
u8 fn_1_40F44(void);
void fn_1_41048(void);
void fn_1_410A0(void);
void fn_1_41104(u32 message_index);
void fn_1_411A4(u32 index);
void fn_1_412A0(u32 index);
struct RaceBuf {
    u32 unk_0;
    GameEntrant unk_4;
    u8 pad_10[0x8190];
    u8 unk_81A0;
    u8 pad_81A1[0x3];
    u8 unk_81A4;
    u8 pad_81A5[0x7];
    u8 unk_81AC;
    u8 pad_81AD[0x7];
    u8 unk_81B4;
    u8 pad_81B5[0xB];
}; /* Objects of other translation units that this file reads. */
// lbl_1_bss_7EFD8: .bss size 0x44, referenced by 22 functions, shape {'object': 121}
// object reached through lbl_1_bss_7EFD8.unk_40
typedef struct {
    u8 unk_0;  // 1 loads, 0 stores
    u8 pad_1[0x97];
    u32 unk_98;  // 1 loads, 1 stores
    u32 unk_9C;  // 1 loads, 1 stores
    u16 unk_A0;  // 5 loads, 4 stores
    u16 unk_A2;  // 1 loads, 0 stores
} Obj_1_bss_7EFD8_At40;
typedef struct {
    u32 unk_0;  // 11 loads, 8 stores
    u32 unk_4;  // 1 loads, 2 stores
    u32 unk_8;  // 2 loads, 1 stores
    u32 unk_C;  // 3 loads, 1 stores
    u32 unk_10;  // 0 loads, 2 stores
    u32 unk_14;  // 2 loads, 2 stores
    u8 unk_18;  // 1 loads, 1 stores
    u8 unk_19;  // 0 loads, 4 stores
    u8 unk_1A;  // 1 loads, 3 stores
    u8 unk_1B;  // 1 loads, 3 stores
    u8 unk_1C;  // 0 loads, 2 stores
    u8 unk_1D;  // 0 loads, 1 stores
    u8 unk_1E;  // 0 loads, 1 stores
    u8 unk_1F;  // 0 loads, 1 stores
    u8 unk_20;  // 0 loads, 3 stores
    u8 unk_21;  // 0 loads, 2 stores
    u8 unk_22;  // 0 loads, 2 stores
    u8 unk_23;  // 0 loads, 2 stores
    u8 unk_24;  // 1 loads, 1 stores
    u8 unk_25;  // 0 loads, 1 stores
    u8 unk_26;  // 0 loads, 1 stores
    u8 unk_27;  // 0 loads, 1 stores
    u32 unk_28;  // 1 loads, 0 stores
    u8 pad_2C[0xC];
    u8 unk_38;  // 1 loads, 0 stores
    u8 pad_39[0x3];
    u8 unk_3C;  // 1 loads, 0 stores
    u8 pad_3D[0x3];
    Obj_1_bss_7EFD8_At40 *unk_40;  // 50 loads, 0 stores
} Obj_1_bss_7EFD8;
// lbl_1_bss_D58: .bss size 0x18, 2 refs from game.c
typedef struct {
    u16 unk_0;  // 4 loads, 0 stores
    u16 unk_2;  // 1 loads, 0 stores
    u8 pad_4[0x4];
    u16 unk_8;  // 24 loads, 0 stores
    u16 unk_A;  // 3 loads, 0 stores
    u8 pad_C[0x4];
    u16 unk_10;  // 18 loads, 0 stores
    u16 unk_12;  // 4 loads, 0 stores
    u8 pad_14[0x4];
} Obj_1_bss_D58;
// lbl_1_data_3D544: .data size 0x10, referenced by 26 functions, shape {'object': 9}
typedef struct {
    u32 unk_0;  // 4 loads, 2 stores
    u8 pad_4[0x4];
    u8 unk_8;  // 1 loads, 0 stores
    u8 pad_9[0x7];
} Obj_1_data_3D544;
extern Obj_1_bss_7EFD8 lbl_1_bss_7EFD8;
extern u32 lbl_1_bss_7F04C;
extern Obj_1_bss_D58 lbl_1_bss_D58;
extern u8 lbl_1_data_2B144[0x18];
extern u32 lbl_1_data_3D544[4];
extern u8 lbl_1_data_644B; /* TU A .rodata starts with this constant (BD8). fn_1_2C97C and fn_1_3A330 copy it. */
extern const GXColor lbl_1_rodata_BD8; /* TU A .data (5730..6640): file-scope objects in retail order. String literals of the functions follow them. */
extern char *lbl_1_data_5778[8];
extern char *lbl_1_data_5998[45];
typedef struct GameMode {
    void (*init)(void);
    void (*update)(void);
    void (*exit)(void);
    char *name;
} GameMode;
extern GameMode lbl_1_data_5ABC[11];
extern f32 lbl_1_data_5B6C;
extern f32 lbl_1_data_5B70;
extern f32 lbl_1_data_5B74;
extern f32 lbl_1_data_5B78;
extern u8 lbl_1_data_5B7C;
extern s32 lbl_1_data_5B80;
extern u8 lbl_1_data_5B84;
extern s16 lbl_1_data_5B86;
extern s32 lbl_1_data_5B88;
extern s32 lbl_1_data_5B8C[2];
extern char *lbl_1_data_5BF8[6];
extern char *lbl_1_data_5C68;
extern char *lbl_1_data_5CBC;
extern char *lbl_1_data_5D18;
extern char *lbl_1_data_5D74;
extern char *lbl_1_data_5DC4;
extern char *lbl_1_data_5E18;
extern char *lbl_1_data_5E38;
extern char *lbl_1_data_5ED0[14];
/* Unknown retail object: .data 5F08 = 01 00 00 00. No retail code reads it (fn_1_2EBB8 only forms the end address of
   lbl_1_data_5ED0, which equals 5F08). Type assumed u8. */
extern u8 lbl_1_data_5F08; /* TU A .bss (3C00..38450): the unit owns these objects (address order) */
extern u8 lbl_1_bss_3C00;
extern u32 lbl_1_bss_3C04;
extern u32 lbl_1_bss_3C08;
extern s32 lbl_1_bss_3C0C;
extern u8 lbl_1_bss_3C10;
extern u8 lbl_1_bss_3C11;
extern u8 lbl_1_bss_3C12;
extern u32 lbl_1_bss_3C14;
extern u32 lbl_1_bss_3C18;
extern void *lbl_1_bss_3C1C;
extern u8 lbl_1_bss_3C20;
extern uptr lbl_1_bss_3C24; /* Unknown retail object: .bss 3C28, 2 bytes. No function of this file reads it. Type assumed u16. */
extern u16 lbl_1_bss_3C28;
extern s16 lbl_1_bss_3C2A;
extern Obj3C30 lbl_1_bss_3C30;
extern s16 lbl_1_bss_50E8;
extern u16 lbl_1_bss_50EC[4];
extern u8 lbl_1_bss_50F4;
extern s32 lbl_1_bss_50F8;
extern s16 lbl_1_bss_50FC;
extern uptr lbl_1_bss_5100;
extern s8 lbl_1_bss_5104;
extern Fn40710Object lbl_1_bss_5108;
extern Obj5138 lbl_1_bss_5138;
extern u8 lbl_1_bss_5224;
extern u32 lbl_1_bss_5228;
extern u32 lbl_1_bss_522C;
extern char *lbl_1_bss_5230;
extern u8 lbl_1_bss_5234;
extern u32 lbl_1_bss_5238;
extern u8 lbl_1_bss_523C[0x20];
extern GameSlotTable lbl_1_bss_525C;
extern s16 lbl_1_bss_53F4;
extern GameEntrant *lbl_1_bss_53F8[0x22];
extern RaceBuf lbl_1_bss_5480[4];
extern u16 lbl_1_bss_25B80;
extern s32 lbl_1_bss_25B84;
extern uptr lbl_1_bss_25B88;
extern u16 *lbl_1_bss_25B8C;
extern s32 lbl_1_bss_25B90;
extern u32 lbl_1_bss_25B94;
extern u16 lbl_1_bss_25B98;
extern s32 lbl_1_bss_25B9C;
extern s32 lbl_1_bss_25BA0;
extern s32 lbl_1_bss_25BA4;
extern u8 lbl_1_bss_25BA8[30];
extern u8 lbl_1_bss_25BC8[30];
extern u16 lbl_1_bss_25BE6;
extern u16 lbl_1_bss_25BE8;
extern u8 lbl_1_bss_25BEA;
extern s32 lbl_1_bss_25BEC;
extern s32 lbl_1_bss_25BF0;
extern s32 lbl_1_bss_25BF4;
extern f32 lbl_1_bss_25BF8;
extern f32 lbl_1_bss_25BFC;
extern GXColor lbl_1_bss_25C00[0xA];
extern GXColor lbl_1_bss_25C28[2];
extern f32 lbl_1_bss_25C30;
extern f32 lbl_1_bss_25C34;
extern s32 lbl_1_bss_25C38;
extern char *lbl_1_bss_25C3C;
extern Fn40710Object *lbl_1_bss_25C40;
extern s32 lbl_1_bss_25C44;
extern s16 lbl_1_bss_25C48[30];
extern u32 lbl_1_bss_25C84[8];
extern uptr lbl_1_bss_25CA4;
extern s32 lbl_1_bss_25CA8;
extern s32 lbl_1_bss_25CAC;
extern s32 lbl_1_bss_25CB0;
extern s32 lbl_1_bss_25CB4;
extern s32 lbl_1_bss_25CB8;
extern s32 lbl_1_bss_25CBC;
extern s32 lbl_1_bss_25CC0;
extern s32 lbl_1_bss_25CC4;
extern s32 lbl_1_bss_25CC8;
extern u32 lbl_1_bss_25CCC;
extern BurnerSlot *lbl_1_bss_25CD0;
extern BurnerSlot lbl_1_bss_25CD4;
extern s32 lbl_1_bss_25E54;
extern s32 lbl_1_bss_25E58;
extern s32 lbl_1_bss_25E5C;
extern s32 lbl_1_bss_25E60;
extern s32 lbl_1_bss_25E64;
extern u32 lbl_1_bss_25E68;
extern s32 lbl_1_bss_25E6C;
extern s32 lbl_1_bss_25E70;
extern void (*lbl_1_bss_25E74)(struct Obj3C30 *);
extern s32 lbl_1_bss_25E78;
extern s32 lbl_1_bss_25E7C;
extern s32 lbl_1_bss_25E80;
extern s32 lbl_1_bss_25E84;
extern s32 lbl_1_bss_25E88;
extern s32 lbl_1_bss_25E8C;
extern u8 lbl_1_bss_25E90;
extern s32 lbl_1_bss_25E94;
extern u8 lbl_1_bss_25E98[4];
extern GameEntry lbl_1_bss_25E9C[30];
extern s8 lbl_1_bss_2625C[0x20];
extern u32 lbl_1_bss_2627C[30];
extern u8 lbl_1_bss_262F4;
extern u32 lbl_1_bss_262F8;
extern u8 lbl_1_bss_262FC[4];
extern s16 lbl_1_bss_26300;
extern f32 lbl_1_bss_26304[4];
extern GameRaceRecord lbl_1_bss_26314[4];
extern u8 lbl_1_bss_26B04[4];
extern u32 lbl_1_bss_26B08;
extern u32 lbl_1_bss_26B0C;
extern u32 lbl_1_bss_26B10;
extern s32 lbl_1_bss_26B14;
extern u8 lbl_1_bss_26B18;
extern u8 lbl_1_bss_26B19;
extern u8 lbl_1_bss_26B1A;
extern u8 lbl_1_bss_26B1B;
extern u8 lbl_1_bss_26B1C;
extern u8 lbl_1_bss_26B1D;
extern u8 lbl_1_bss_26B1E;
extern u8 lbl_1_bss_26B20[30];
extern f32 lbl_1_bss_26B40;
extern f32 lbl_1_bss_26B44;
extern s32 lbl_1_bss_26B48;
extern u32 lbl_1_bss_26B4C;
extern s32 lbl_1_bss_26B50;
extern u8 lbl_1_bss_26B54[4];
extern u32 lbl_1_bss_26B58;
extern s8 lbl_1_bss_26B5C[0x1E];
extern s16 lbl_1_bss_26B7A;
extern u8 lbl_1_bss_26B7C;
extern u8 lbl_1_bss_26B80[30][5];
extern s8 lbl_1_bss_26C16;
extern uptr lbl_1_bss_26C18;
extern s32 lbl_1_bss_26C1C;
extern u32 lbl_1_bss_26C20;
extern u8 lbl_1_bss_26C24;
extern s32 lbl_1_bss_26C28;
extern s32 lbl_1_bss_26C2C;
extern u32 lbl_1_bss_26C30;
extern u32 lbl_1_bss_26C34;
extern u32 lbl_1_bss_26C38;
extern u32 lbl_1_bss_26C3C;
extern uptr lbl_1_bss_26C40;
extern u32 lbl_1_bss_26C44;
extern f32 lbl_1_bss_26C48;
extern f32 lbl_1_bss_26C4C;
extern f32 lbl_1_bss_26C50;
extern f32 lbl_1_bss_26C54;
extern u8 lbl_1_bss_26C58;
extern s32 lbl_1_bss_26C5C;
extern void (*lbl_1_bss_26C60)(void);
extern void (*lbl_1_bss_26C64)(Obj3C30 *gs);
extern u16 lbl_1_bss_26C68;
extern u8 lbl_1_bss_26C6A;
extern s32 lbl_1_bss_26C6C;
extern GameLink lbl_1_bss_26C70;
extern GameLinkSlot lbl_1_bss_26CD8[4];
extern u8 lbl_1_bss_26D48[0x1380];
extern u8 lbl_1_bss_280C8[0x2718];
extern GameCar lbl_1_bss_2A7E0[41];
extern GameCarData lbl_1_bss_35620[4];
extern u8 lbl_1_bss_37EA0[0x190];
extern u8 lbl_1_bss_38030[0x190];
extern s32 lbl_1_bss_381C0[4];
extern s32 lbl_1_bss_381D0[8];
extern s32 lbl_1_bss_381F0;
extern u8 lbl_1_bss_381F4;
extern u8 lbl_1_bss_381F5;
extern u32 lbl_1_bss_381F8;
extern u32 lbl_1_bss_381FC;
extern u8 lbl_1_bss_38200;
extern u16 lbl_1_bss_38204[4];
extern u8 lbl_1_bss_3820C;
extern u32 lbl_1_bss_38210;
extern u32 lbl_1_bss_38214;
extern u8 lbl_1_bss_38218[0x238];

static inline void game_debug_printf(char *format, ...);
static void game_debug_scenario(s32 cup);
void fn_1_2C768(u32 *arg0);
void fn_1_2C7C4(u8 *value, const u8 *target, int step);
uptr fn_1_2C908(void);
extern uptr lbl_1_bss_5100;
extern s8 lbl_1_bss_5104;
static inline int fn_1_2CBAC_active(void);
static inline void fn_1_2CBAC_clear(u8 cup, u8 diff, u8 course);
static inline void fn_1_2CBAC_bonus(Obj5138 *p, s16 rank, s16 cup, s16 diff);
static inline s32 fn_1_2CBAC_pick(Obj5138 *p);
static inline void fn_1_2CBAC_unlock(void);
void fn_1_2CBAC(void);
static void game_message_box_reset(void);
void fn_1_2D038(void);

void fn_1_2D888(Obj5138 *box);
static inline void fn_1_2DB50_transition(Obj5138 *obj, s32 zero, u8 *threshold);
void fn_1_2DB50(Obj5138 *obj);
static void game_slot_table_fill(void);
void fn_1_2DE00(s32 arg0);
extern u16 lbl_1_bss_25B80;
s32 fn_1_2DF98(void);
extern u16 lbl_1_bss_25B98;
void fn_1_2E1B8(void);
void fn_1_2E268(void);
static inline s32 packed_time_difference(u32 t1, u32 t2);
void fn_1_2E3B4(GamePlayer *arg0, Racer *arg1);
void fn_1_2E928(Racer *racer);
typedef struct {
    u8 unk_0;
    u8 unk_1;
    u8 pad_2[2];
    char *unk_4;
    u8 pad_8[0x28];
} Obj5108_2EBB8;
extern s32 lbl_1_bss_25BA0;
extern s32 lbl_1_bss_25BA4;
static void game_start_gameover_event(void);
static void game_copy_names(void);
static inline void fill_colors(GXColor *dst, s32 n, GXColor c);
s32 fn_1_2EBB8(u32 flags, u8 kind);
static inline s32 confirm(char *message);
static inline void fn_1_2F294_init_colors(s32 *i);
static inline s32 fn_1_2FAA0_color_eq(GXColor a, GXColor b);
static inline void fn_1_2FAA0_color_fade(GXColor *color, GXColor target);
void fn_1_2FAA0(void);
static inline void fn_1_2FDBC_set(Obj3C30 *f);
static void game_save_heap_free(u32 heap);
static inline void *fn_1_30054_name(u8 id);
static inline u32 fn_1_30054_rand(void);
static inline void fn_1_30054_prepare(void);
void fn_1_304A8(void);
extern s32 lbl_1_bss_25E78;
extern s32 lbl_1_bss_25E7C;
extern s32 lbl_1_bss_25E80;
extern s32 lbl_1_bss_25E84;
extern s32 lbl_1_bss_25E88;
extern s32 lbl_1_bss_25E8C;
extern u8 lbl_1_bss_25E90;
extern s32 lbl_1_bss_25E94; /* The replay work release that fn_1_30824, fn_1_30D84 and fn_1_3129C share (retail holds one inlined copy in each). */
static inline void game_replay_release(void);
void fn_1_30824(void);
static void game_goto_setting(void);
void fn_1_30D84(void);
static inline void fn_1_3B7D4_copy(Obj3C30 *gs);
static void game_goto_next_stage(void);
void fn_1_3129C(s32 arg);
static void game_restart(s32 mode);
static void game_set_pause_port(void);
typedef struct Obj5138_31C3C {
    u16 mode;
    u8 pad_2[0xE1];
    u8 course;   /* 0xE3 */
} Obj5138_31C3C;
static void game_keep_goal_record(Racer *racer); /* the TU's .bss, addressed off one section base */
static inline s32 fn_1_320A4_grand(u8 mode);
void fn_1_320A4(void);
static inline void fn_1_32200_countdown(Racer *racer, u16 limit, u16 start);
void fn_1_32200(Racer *racer, s32 port);
int fn_1_32600(Racer* obj);
void fn_1_327F8(Racer *arg0, u32 arg1);
typedef struct {
    u32 flags;
    u8 unk_4;
    u8 mode;
    u8 pad_6[2];
    u8 unk_8;
    u8 pad_9[3];
    u8 unk_C;
    u8 unk_D;
    u8 pad_E[0xA4 - 0xE];
    u16 unk_A4;
    u8 pad_A6[0x13F6 - 0xA6];
    u8 unk_13F6;
    u8 pad_13F7[3];
    u16 unk_13FA[4];
    u8 unk_1402;
    u8 unk_1403;
    u8 unk_1404;
    u8 pad_1405[0x1468 - 0x1405];
    u8 unk_1468[0xB];
    u8 unk_1473;
    u8 pad_1474[0x14BC - 0x1474];
} GameSub_32A40;
static void game_goal_slot(Racer *racer);
static void game_goal_flag(Racer *racer);
void fn_1_32A40(Racer *racer);
#define GAME_MAIN_REL_GAME_TYPES_H
#define GAME_MAIN_REL_ADXT_STOP_TYPES_H
static inline f32 track_total(GameRaceRecord *t);
static void apply_handicap(Input *in, Racer *r, f32 diff);
#ifndef __MWERKS__
extern u8 fzgx_replay_racer_side[4][REPLAY_RACER_SLOTS];
#endif
#define REPLAY_STATE38(i) REPLAY_RACER_BYTE((&lbl_1_bss_7EFD8.unk_38), 4, 0, i)
#define REPLAY_STATE3C(i) REPLAY_RACER_BYTE((&lbl_1_bss_7EFD8.unk_3C), 4, 1, i)
#define REPLAY_RUMBLE_D70(i) REPLAY_RACER_BYTE(lbl_1_bss_D70, 8, 2, i)
#define REPLAY_RUMBLE_2B60(i) REPLAY_RACER_BYTE(lbl_1_data_2B60, 4, 3, i)
void fn_1_331EC(Racer *r);
#undef REPLAY_STATE38
#undef REPLAY_STATE3C
#undef REPLAY_RUMBLE_D70
#undef REPLAY_RUMBLE_2B60
int fn_1_33890(Obj3C30 *arg0);
extern u32 lbl_1_bss_26B4C;
void fn_1_33A20(void);
void fn_1_34924(u16 *timer);
static inline s32 fn_1_34AC0_rand(void);
void fn_1_34AC0(s8 *arr, s8 start, s8 total, s32 mode);

static void game_replay_menu_place(void);
extern const u16 lbl_1_rodata_E2C[4];
static inline void sound_slot_pick(s32 i);
void fn_1_34F38(InitObj *obj);
void fn_1_35124(void);
void fn_1_3514C(void* arg0, int arg1);
void fn_1_35174(void);
void fn_1_35178(u32* arg0);
extern u8 lbl_1_data_644B;
extern u8 lbl_1_bss_26B7C;
static void game_set_rival_machines(void);
extern s8 lbl_1_bss_26C16;
extern uptr lbl_1_bss_26C18;
static inline void game_reset_order(void);
void fn_1_359B8(void);

extern s32 lbl_1_bss_26C28;
void fn_1_36A94(u32 arg0, void *arg1);
RaceBuf *fn_1_36AD0(void);
void fn_1_36ADC(void);
static inline s32 fn_1_36B10_ready(void);
static inline void fn_1_36B10_pick(void);
static inline u32 fn_1_36B10_flags(void);
void fn_1_36B10(void);
typedef struct {
    u8 unk_0;
    u8 unk_1;
    u8 pad_2;
    u8 unk_3;
    u32 unk_4;
    u8 pad_8[0x28];
} GameObj5108_37AA8;
void fn_1_37AA8(void);
void fn_1_37E98(void);
extern u8 lbl_1_bss_26C6A;
void fn_1_382C4(void);
void fn_1_384E8(void);
void fn_1_385A4(void);
typedef struct GameEntry_3867C {
    u8 pad_0[0x14];
    u8 unk_14;
    u8 pad_15[0xB];
} GameEntry_3867C;
void fn_1_3867C(void);

void fn_1_38CF4(void);
void fn_1_3908C(void);

void fn_1_39420(void);

void fn_1_39C60(void);
void fn_1_3A044(void);
void fn_1_3A2C4(void);
static inline void game_update_countdown(void);
static inline void game_reset_goal_slots(void);
static inline void game_keep_goal_records(void);
void fn_1_3A330(void);
static inline void game_stage_release(void);
void fn_1_3AEC4(void);
static inline void game_award_points(void);
void fn_1_3B11C(void);
static inline void fn_1_3B7D4_slot(void);
void fn_1_3B7D4(void);
static inline void fn_1_3C880_loop1(void);
static inline void fn_1_3C880_loop2(void);
void fn_1_3C880(void);
void fn_1_3CDB0(void);
void fn_1_3CE94(void);
void fn_1_3DB9C(void);
void fn_1_3DDAC(void);
#define FN_1_3DE80_CLAMP(x) ((x) < 0.0f ? 0.0f : ((x) > 1.0f ? 1.0f : (x)))
void fn_1_3DE80(void);
void fn_1_3E5D0(void);
void fn_1_3E628(void);
void fn_1_3E62C(void);
void fn_1_3E66C(void);
void fn_1_3E670(void);
void fn_1_3E6D8(void);
void fn_1_3EA70(void);
void fn_1_3EA90(u8 count, u8 *name_src, u8 *code_src, u32 *value_src);
void fn_1_3EB78(u8 count, u8 *names, u8 *codes, u32 *values);
void fn_1_3EC88(u8 count, GameEntrant *src);
void fn_1_3ED8C(Obj3C30 *setup, u8 unk_4, u8 unk_1404, u8 course, u8 unk_7, u8 racers, u32 flags);
void fn_1_3EF08(u8 value);
static inline s16 current_mode(void);
void fn_1_3EF14(Obj3C30 *arg1);
void fn_1_3EF8C(u8 value);
s32 fn_1_3EFA8(void);
void fn_1_3EFF0(void (*arg1)(struct Obj3C30 *), u8 arg2);
void fn_1_3F02C(void (*arg1)(Obj3C30 *gs));
int fn_1_3F038(void);
s16 fn_1_3F0C8(void);
GameRaceRecord *fn_1_3F0D8(u32 index, f32 *value, u8 *flag);
u8 fn_1_3F114(void);
u8 fn_1_3F13C(void);
s32 fn_1_3F164(void);
s32 fn_1_3F1AC(void);
s32 fn_1_3F1D4(void);
u8 fn_1_3F1F8(void);
u8 fn_1_3F23C(u32 index);
u8 fn_1_3F250(u32 index);
u8 fn_1_3F264(u32 index);
void fn_1_3F2A0(void);
s32 fn_1_3F440(u8 index);
void fn_1_3F4B8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, u8 arg5);

static inline s8 game_one_player(void);
static inline s32 game_car_lod_base(void);
void fn_1_3F5F8(void);
void fn_1_3F75C(void);
void fn_1_3F7A0(u32* self);
u32 fn_1_3F7D0(void);
u8 fn_1_3F7E0(void);
void fn_1_3F800(u32 value);
void fn_1_3F810(u8 value, u32 input);
void fn_1_3F834(u8 value);
void fn_1_3F844(u16 value);
u32 fn_1_3F854(void);
u8 fn_1_3F864(void);
void fn_1_3F894(void);
u32 fn_1_3F8C0(void);
void fn_1_3F8D0(void);
typedef struct {
    f32 x, y, z;
} Vec3_3F8EC;
void fn_1_3FBF4(u32 arg0);
u16 fn_1_3FC18(void);
u32 fn_1_3FC28(void);
u8 fn_1_3FC38(void);
u32 fn_1_3FC48(void);
u32 fn_1_3FC58(void);
void fn_1_3FC68(s32 enabled);
u32 fn_1_3FC8C(void);
u8 fn_1_3FC9C(void);
void fn_1_3FCB0(s32 value);
void fn_1_3FCD4(u32 mask);
void fn_1_3FCF8(void);
void fn_1_3FDA8(uptr arg0, uptr arg1);
void fn_1_3FF90(void);
int fn_1_4017C(void);
int fn_1_40224(void);
s32 fn_1_402A4(u32 index);
int fn_1_402D4(void);
int fn_1_40354(void);
static inline void game_widget_step_colors(Fn40710Object *self);
void fn_1_4068C(Fn40710Object *obj);
void fn_1_40710(Fn40710Object *obj);
struct fn_1_408E8_lbl_1_rodata_BD8_408E8 {
    u8 pad_0[0x4];
    f32 unk_4;
    u8 pad_8[0x4];
    f32 unk_C;
    u8 pad_10[0x2C];
    f32 unk_3C;
    u8 pad_40[4];
    f32 unk_44;
    u8 pad_48[0x174];
    f32 unk_1BC;
    u8 pad_1C0[0xC];
    f32 unk_1CC;
    u8 pad_1D0[0xC];
    f32 unk_1DC;
    u8 pad_1E0[0x15C];
    u32 unk_33C;
    f32 unk_340;
};
u8 *fn_1_40B14(void);
s32 fn_1_40B20(void);
u8 fn_1_40BB4(void);
void fn_1_40BD4(void);
typedef struct GameCaptureRect {
    s16 x;
    s16 y;
    s16 width;
    s16 height;
    s32 unk_8;
    s32 unk_C;
} GameCaptureRect;
void fn_1_40D44(void);
void fn_1_40E08(u32 arg0);
u8 fn_1_40ED4(void);
u32 fn_1_40EE4(void);
u32 fn_1_40F34(void);
u8 fn_1_40F44(void);
#undef GAME_MAIN_REL_GAME_TYPES_H
#undef GAME_MAIN_REL_ADXT_STOP_TYPES_H
#undef FN_1_3DE80_CLAMP

/* fzgx:begin fn_1_2C768 */
void fn_1_2C768(u32 *arg0) {
    if (lbl_1_bss_3C2A != 0x29 || (lbl_1_bss_3C30.unk_0 & 0x800)) {
        return;
    }
    if (lbl_1_bss_3C30.unk_5 == 2 && *arg0 != lbl_1_bss_3C30.unk_1474) {
        lbl_1_bss_3C30.unk_5 = 6;
    }
    *arg0 += 1;
}
/* fzgx:end fn_1_2C768 */

/* fzgx:begin fn_1_2C7C4 */
void fn_1_2C7C4(u8 *value, const u8 *target, int step) {
    if (value[0] != target[0]) {
        if (value[0] > target[0]) {
            if (value[0] > target[0] + step) {
                value[0] -= step;
            } else {
                value[0] = target[0];
            }
        } else {
            if (value[0] < target[0] - step) {
                value[0] += step;
            } else {
                value[0] = target[0];
            }
        }
    }
    if (value[1] != target[1]) {
        if (value[1] > target[1]) {
            if (value[1] > target[1] + step) {
                value[1] -= step;
            } else {
                value[1] = target[1];
            }
        } else {
            if (value[1] < target[1] - step) {
                value[1] += step;
            } else {
                value[1] = target[1];
            }
        }
    }
    if (value[2] != target[2]) {
        if (value[2] > target[2]) {
            if (value[2] > target[2] + step) {
                value[2] -= step;
            } else {
                value[2] = target[2];
            }
        } else {
            if (value[2] < target[2] - step) {
                value[2] += step;
            } else {
                value[2] = target[2];
            }
        }
    }
    if (value[3] != target[3]) {
        if (value[3] > target[3]) {
            if (value[3] > target[3] + step) {
                value[3] -= step;
            } else {
                value[3] = target[3];
            }
        } else {
            if (value[3] < target[3] - step) {
                value[3] += step;
            } else {
                value[3] = target[3];
            }
        }
    }
}
/* fzgx:end fn_1_2C7C4 */

/* fzgx:begin fn_1_2E268 */
void fn_1_2E268(void) {
    Obj3C30 *state = &lbl_1_bss_3C30;
    s32 i;
    s32 j;
    GamePlayer *player;

    for (i = 0; i < lbl_1_bss_3C30.unk_9; i++) {
        player = &lbl_1_bss_3C30.unk_D4[i];
        player->unk_4 = 0;
        player->unk_78 = 0;
        player->unk_6 = 0;
        if (lbl_1_bss_3C30.unk_5 == 0) {
            player->unk_4 = lbl_1_bss_3C30.unk_1480[i];
            player->unk_9E = lbl_1_bss_3C30.unk_1478[i];
            player->unk_83 = player->unk_8;
        } else {
            for (j = 0; j < lbl_1_bss_3C30.unk_A7; j++) {
                player->unk_4 += player->unk_9[j];
                player->unk_6 += player->unk_13[j];
                player->unk_78 += player->unk_4C[j];
            }
        }
        player->unk_E[lbl_1_bss_3C30.unk_A7] = 0xFF;
    }
    if (state->unk_A7 != 0) {
        fn_1_3F2A0();
    } else {
        for (i = 0; i < state->unk_9; i++) {
            u8 id = ((GameRaceRecord *)state->unk_2C[i])->unk_115;

            lbl_1_bss_3C30.unk_1394[id] = i;
            state->unk_D4[i].unk_8 = id;
        }
    }
}
/* fzgx:end fn_1_2E268 */

/* fzgx:begin fn_1_2E928 */
void fn_1_2E928(Racer *racer) {
    Obj3C30 *st = &lbl_1_bss_3C30;
    GameRaceRecord *info = racer->unk_49C;
    GamePlayer *e = &st->unk_D4[racer->unk_4];
    s32 i;
    s32 mult;

    u8 k = st->unk_A7;

    if (e->unk_E[k] != 0xFE && e->unk_E[k] != 0xFF) {
        return;
    }
    e->unk_24[k] = (info->unk_1D8.min << 20) | (info->unk_1D8.sec << 12) | info->unk_1D8.ms;
    e->unk_38[st->unk_A7] = (info->unk_1CC.min << 20) | (info->unk_1CC.sec << 12) | info->unk_1CC.ms;
    if (racer->unk_D8 > 9999.0f) {
        e->unk_18[st->unk_A7] = 9999;
    } else {
        e->unk_18[st->unk_A7] = racer->unk_D8;
    }
    if (racer->unk_482 > 30) {
        e->unk_13[st->unk_A7] = 30;
    } else {
        e->unk_13[st->unk_A7] = racer->unk_482;
    }
    if (!(racer->unk_0 & 0x10000)) {
        e->unk_E[st->unk_A7] = 0xFE;
        if (lbl_1_bss_3C30.unk_5 != 0) {
            e->unk_9[st->unk_A7] = 0;
            e->unk_4C[st->unk_A7] = 0;
        }
    } else {
        s16 id = racer->unk_4;

        for (i = 0; i < lbl_1_bss_3C30.unk_9; i++) {
            if (id == lbl_1_bss_3C30.unk_E[i]) {
                break;
            }
        }
        e->unk_E[st->unk_A7] = i;
        e->unk_4C[st->unk_A7] = 0;
        if (lbl_1_bss_3C30.unk_5 != 0) {
            if (i < 30) {
                e->unk_9[st->unk_A7] = lbl_1_rodata_DB38[i];
            } else {
                e->unk_9[st->unk_A7] = 0;
            }
        }
        e->unk_4 += e->unk_9[st->unk_A7];
        mult = 4 - e->unk_E[st->unk_A7];
        if (mult < 1) {
            mult = 1;
        } else if (mult == 4) {
            mult++;
        }
        e->unk_4C[st->unk_A7] = mult * (racer->unk_210 + e->unk_9[st->unk_A7] * 2);
        e->unk_78 += e->unk_4C[st->unk_A7];
    }
    fn_1_2E3B4(e, racer);
}
/* fzgx:end fn_1_2E928 */

/* fzgx:begin fn_1_327F8 */
void fn_1_327F8(Racer *arg0, u32 arg1) {
    CarProgress *v0;
    s32 v1;
    u32 v5;
    u32 v2;
    u32 v3;

    v0 = (CarProgress *)arg0->unk_49C;
    v1 = arg0->unk_475;
    v2 = ((v0->unk_160[1].min << 20) | (v0->unk_160[1].sec << 12)) | v0->unk_160[1].ms;
    v3 = ((v0->unk_1D8.min << 20) | (v0->unk_1D8.sec << 12)) | v0->unk_1D8.ms;
    v5 = v0->unk_118;

    if (arg0->unk_475 != -1) {
        if (v5 == 1 && ((*((Obj3C30 *)&lbl_1_bss_3C30)).unk_0 & 0x10) == 0) {
            fn_1_15E540(v1, (void *)lbl_1_bss_25B88);
        }
        if (v5 == ((*((Obj3C30 *)&lbl_1_bss_3C30)).unk_4 - 1) && (*((Obj3C30 *)&lbl_1_bss_3C30)).unk_5 != 3) {
            uptr a = (*((struct fn_1_327F8_lbl_1_bss_25B88 *)&lbl_1_bss_25B88)).unk_0;
            fn_1_15E5E4(arg0->unk_475, (void *)a);
        }
        fn_1_D07C4((u8)arg0->unk_475,
                   (((v0->unk_1CC.min << 20) | (v0->unk_1CC.sec << 12)) | v0->unk_1CC.ms));
        fn_1_CB404(arg0->unk_475);
    }
    if ((s32)arg1 != -1) {
        *((u8 *)&(*((Obj3C30 *)&lbl_1_bss_3C30)) + LAYOUT_OFFSETOF(Obj3C30, unk_1468) + arg1) = (u8)v5;
    }
    if (v5 < 8) {
        *((u32 *)((u8 *)&(*((Obj3C30 *)&lbl_1_bss_3C30)) + LAYOUT_OFFSETOF(Obj3C30, unk_D4[0].unk_58)) + arg0->unk_4 * (sizeof(GamePlayer) / sizeof(u32)) + v5) = v2;
    }
    if (arg0->unk_475 != -1) {
        fn_1_15E688(arg0->unk_475, v2, v5, (void *)lbl_1_bss_25B88);
    }
    if ((*((Obj3C30 *)&lbl_1_bss_3C30)).unk_1474 <= 0x50000 + 0x6ff4) {
        if ((arg0->unk_0 & 0x08000000) != 0) {
            v3 = 0;
        }
        if (v0->unk_115 == 0) {
            if (v5 > (*((Obj3C30 *)&lbl_1_bss_3C30)).unk_13F4) {
                *(u32 *)((u8 *)&(*((Obj3C30 *)&lbl_1_bss_3C30)) + (((v5 - 1) & 3) << 2) + LAYOUT_OFFSETOF(Obj3C30, unk_13B4)) = v3;
                (*((Obj3C30 *)&lbl_1_bss_3C30)).unk_13F4 = v5;
                fn_1_15E3E0(arg0->unk_475, v3);
            }
        } else {
            if (v0->unk_115 == 1) {
                if (v5 > (*((Obj3C30 *)&lbl_1_bss_3C30)).unk_13F5) {
                    *(u32 *)((u8 *)&(*((Obj3C30 *)&lbl_1_bss_3C30)) + (((v5 - 1) & 3) << 2) + LAYOUT_OFFSETOF(Obj3C30, unk_13D4)) = v3;
                    (*((Obj3C30 *)&lbl_1_bss_3C30)).unk_13F5 = v5;
                    fn_1_15E434((*((struct fn_1_327F8_lbl_1_bss_25B88 *)&lbl_1_bss_25B88)).unk_0);
                }
            }
            if (arg0->unk_475 != -1) {
                fn_1_15E330(arg0->unk_475, v3, (void *)((*((struct fn_1_327F8_lbl_1_bss_25B88 *)&lbl_1_bss_25B88)).unk_0));
            }
        }
    }
}
/* fzgx:end fn_1_327F8 */

/* fzgx:begin fn_1_33890 */
int fn_1_33890(Obj3C30 *arg0) {
    u8 count;
    u8 limit;
    u32 flags;

    if (lbl_1_bss_25BA0 != 0) {
        return 0;
    }

    if (((flags = lbl_1_bss_3C30.unk_0) & 0x800) != 0) {
        return 0;
    }

    switch (arg0->unk_5) {
    case 4:
        if (arg0->unk_D == 0 || arg0->unk_A != 1) {
            /* Shared fallback is the irreducible default path. */
            goto fallback;
        }
        return 1;

    case 2:
        if (arg0->unk_C == 0) {
            /* Shared fallback is the irreducible default path. */
            goto fallback;
        }
        return 1;

    case 0:
    case 1:
    case 6:
        count = arg0->unk_C;
        if (count == 0) {
            /* Shared fallback is the irreducible default path. */
            goto fallback;
        }
        limit = arg0->unk_D;
        if (limit <= count) {
            if (lbl_1_bss_25B84 != 0) {
                lbl_1_bss_3C30.unk_0 |= 0x10000;
            }
            return 1;
        }
        if (lbl_1_bss_3C30.unk_5 == 0 && (limit - count) <= 1) {
            lbl_1_bss_25B98++;
            return 1;
        }
        break;

    default:
        break;
    }

fallback:
    if (lbl_1_bss_3C30.unk_8 != 0) {
        if (lbl_1_bss_3C30.unk_D == 0) {
            return -1;
        }
    } else if (lbl_1_bss_3C30.unk_A == 0) {
        return -1;
    }

    if ((flags & 0x04000000) == 0 && lbl_1_bss_3C30.unk_1474 > 0x57030) {
        lbl_1_bss_3C30.unk_0 |= 0x80000;
        return -1;
    }
    return 0;
}
/* fzgx:end fn_1_33890 */

/* fzgx:begin fn_1_34AC0 */
#ifndef FZGX_H_fn_1_34AC0_rand
#define FZGX_H_fn_1_34AC0_rand
static inline s32 fn_1_34AC0_rand(void) {
    lbl_801A63C0 = lbl_801A63C0 * 0x676A4B6B + 0x33CB;
    return (lbl_801A63C0 >> 16) & 0x7FFF;
}
#endif
void fn_1_34AC0(s8 *arr, s8 start, s8 total, s32 mode) {
    u64 mask = 0;
    s32 flag = 0;
    s16 r;
    s16 k;
    s16 j;
    s16 m;
    s16 i;
    s16 a;
    s16 b;
    s32 t;

    if (total > fn_1_8D7C8()) {
        flag = 1;
    }
    if (start == 0) {
        start = 1;
    }
    for (i = 0; i < start; i++) {
        mask |= 1ULL << fn_1_12C7B8(arr[i]);
    }

    if ((mode == 0 && lbl_1_bss_3C30.unk_5 == 1 && lbl_1_bss_3C30.unk_A6 == 5) ||
        (mode == 1 && lbl_1_bss_8B3A0.unk_0 == 1 && lbl_1_bss_8B3A0.unk_8C == 5)) {
        k = start;
        for (j = 0; j < 41; j++) {
            if ((fn_1_8D5F0(j) & 0x10000000) && k < total) {
                if (flag ? 1 : (mask & (1ULL << j)) == 0) {
                    ((u32 *)lbl_1_bss_2627C)[k] = 0;
                    arr[k] = j;
                    mask |= 1ULL << j;
                    k++;
                }
            }
        }
        for (m = 0; m < 30; m++) {
            a = fn_1_34AC0_rand() % k;
            b = fn_1_34AC0_rand() % k;
            if (a >= start && b >= start && a != b) {
                t = arr[a];
                arr[a] = arr[b];
                arr[b] = t;
            }
        }
        start = k;
    }

    for (k = start; k < total; k++) {
        do {
            r = fn_1_34AC0_rand() % 41;
        } while ((flag ? 0 : (mask & (1ULL << r))) != 0 || fn_1_8D72C(r) == 0);
        ((u32 *)lbl_1_bss_2627C)[k] = 0;
        arr[k] = r;
        mask |= 1ULL << r;
    }
}
/* fzgx:end fn_1_34AC0 */

/* fzgx:begin fn_1_35124 */
void fn_1_35124(void) {
    OSGetTick();
    fn_1_A0978();
    OSGetTick();
}
/* fzgx:end fn_1_35124 */

/* fzgx:begin fn_1_3514C */
void fn_1_3514C(void* arg0, int arg1) {
    if (arg1 == 1) {
        fn_1_35174();
    }
}
/* fzgx:end fn_1_3514C */

/* fzgx:begin fn_1_35174 */
void fn_1_35174(void) {
}
/* fzgx:end fn_1_35174 */

/* fzgx:begin fn_1_35178 */
void fn_1_35178(u32* arg0) {
    if (fn_1_3EFA8() == 0) {
        switch (lbl_1_bss_3C2A) {
        case 0x29:
            if ((lbl_1_bss_3C30.unk_0 & 0x00000800) == 0) {
                if (lbl_1_bss_3C30.unk_5 == 2) {
                    u32 value = -(*arg0);

                    if (lbl_1_bss_3C30.unk_14A8 != value) {
                        lbl_1_bss_3C30.unk_14A8 = value;
                    }
                    if (lbl_1_bss_26B7A == -1 ||
                        lbl_1_bss_26300 == -1) {
                        lbl_1_bss_3C30.unk_5 = 6;
                    }
                }
                *arg0 -= 1;
            }
            break;
        default:
            break;
        }
    }
}
/* fzgx:end fn_1_35178 */

/* fzgx:begin fn_1_36A94 */
void fn_1_36A94(u32 arg0, void *arg1) {
    fn_80008BA8(&lbl_1_bss_5480[arg0 & 0xFF], arg1, sizeof(RaceBuf));
}
/* fzgx:end fn_1_36A94 */

/* fzgx:begin fn_1_36AD0 */
RaceBuf *fn_1_36AD0(void) {
    return lbl_1_bss_5480;
}
/* fzgx:end fn_1_36AD0 */

/* fzgx:begin fn_1_36ADC */
void fn_1_36ADC(void) {
    fn_80008BEC(lbl_1_bss_5480, (0), 0x20700);
}
/* fzgx:end fn_1_36ADC */

/* fzgx:begin fn_1_3908C */
void fn_1_3908C(void) {
    u32 v0;
    SoundStreams *v1;
    s32 t7;
    fn_1_435C(lbl_1_bss_25B88);
    fn_1_4310(-1);
    fn_1_435C(lbl_1_bss_25CA4);
    fn_1_4310(-1);
    fn_1_8616C();
    switch (lbl_1_bss_3C30.unk_6) {
case 31: case 32: case 33: case 34: case 35: case 36: {

    v0 = 1;

} break;
default: {

    v0 = 0;

} break;
}
    fn_1_A11EC();
    fn_1_D0790();
    lbl_1_bss_5104 = -1;
    t7 = fn_1_101C0();
    lbl_1_bss_26C28 = t7;    if (t7 < 0) {
    lbl_1_bss_26C28 = 0xf0;
    }
    if (lbl_1_bss_960 == 9 || (v0 & 0xFF) != 0) {
    lbl_1_bss_26C28 = 350;
    fn_1_A1588(lbl_1_bss_6EAD0.unk_0->unk_0, 7);
    } else {
    fn_1_A1588(lbl_1_bss_6EAD0.unk_0->unk_0, 6);
    }
    lbl_1_bss_3C30.unk_1474 = 0;
    v1 = lbl_1_bss_6EAD0.unk_0;
    lbl_1_bss_381F5 = 1;
    ADXT_Pause(v1->unk_0, 1);
    if (lbl_1_bss_3C30.unk_5 == 1) {
    fn_1_48004(187, 1);
    }
}
/* fzgx:end fn_1_3908C */

/* fzgx:begin fn_1_3A2C4 */
void fn_1_3A2C4(void) {

    fn_1_817C0();
    lbl_1_bss_381FC = 0;
    fn_1_EB080(1);
    lbl_1_bss_3C30.unk_1490 = lbl_1_bss_3C30.unk_14A0 = OSGetTime();
    lbl_1_bss_3C30.unk_1498 = 0;
    lbl_1_bss_38200 = 0xff;
}
/* fzgx:end fn_1_3A2C4 */

/* fzgx:begin fn_1_3DDAC */
void fn_1_3DDAC(void) {
    fn_1_4A00(1, 0x1e, (void *)lbl_1_bss_5100);
    fn_1_5370(3, 0);
    fn_1_15E27C();

    lbl_1_bss_26C28 = 0;
    fn_1_D0790();

    lbl_1_bss_3C30.unk_0 |= 0x8;
    lbl_1_bss_6EAB4.unk_0 |= 0x2c;
    fn_1_4811C(0x94);

    fn_1_48004(0x8a, 1);
    fn_1_435C( (lbl_1_bss_25CA4));
    fn_1_4310(0x20000);
    fn_1_435C( (lbl_1_bss_25B88));
    fn_1_4310(0x2c3);

    fn_1_A1588(lbl_1_bss_6EAD0.unk_0->unk_0, 0x1e);
}
/* fzgx:end fn_1_3DDAC */

/* fzgx:begin fn_1_3E5D0 */
void fn_1_3E5D0(void) {
    fn_1_435C( (lbl_1_bss_25B88));
    fn_1_4310(0);
    fn_1_435C( (lbl_1_bss_25CA4));
    fn_1_4310(0);
    fn_1_4811C(0x8a);
    fn_1_A8F78();
}
/* fzgx:end fn_1_3E5D0 */

/* fzgx:begin fn_1_3E628 */
void fn_1_3E628(void) {
}
/* fzgx:end fn_1_3E628 */

/* fzgx:begin fn_1_3E62C */
void fn_1_3E62C(void) {
    if (lbl_1_bss_25BA0 == 0) {
        lbl_1_bss_53F4 = 0xD;
        lbl_1_bss_6EAB4.unk_0 |= 0x2C;
        lbl_1_bss_25BA0 = 1;
    }
}
/* fzgx:end fn_1_3E62C */

/* fzgx:begin fn_1_3E66C */
void fn_1_3E66C(void) {
}
/* fzgx:end fn_1_3E66C */

/* fzgx:begin fn_1_3E670 */
void fn_1_3E670(void) {
    fn_1_4A00(1, 0x1e, (void *)lbl_1_bss_5100);
    lbl_1_bss_26C28 = 0;
    fn_1_D0790();
    lbl_1_bss_3C30.unk_0 |= 8;
    lbl_1_bss_6EAB4.unk_0 |= 0x2c;
}
/* fzgx:end fn_1_3E670 */

/* fzgx:begin fn_1_3EA70 */
void fn_1_3EA70(void) {
    fn_1_A8F78();
}
/* fzgx:end fn_1_3EA70 */

/* fzgx:begin fn_1_3EF08 */
void fn_1_3EF08(u8 value) {
    lbl_1_bss_262F4 = value;
}
/* fzgx:end fn_1_3EF08 */

/* fzgx:begin fn_1_3EF14 */
#ifndef FZGX_H_current_mode
#define FZGX_H_current_mode
static inline s16 current_mode(void) {
    return lbl_1_bss_960;
}
#endif
void fn_1_3EF14(Obj3C30 *arg1) {
    if (lbl_1_bss_3C12 != 0 ||
        (u16)(current_mode() - 13) <= 1 ||
        current_mode() == 10 ||
        current_mode() == 16) {
        fn_80008BA8(arg1, &lbl_1_bss_3C30, sizeof(Obj3C30));
    } else {
        fn_80008BEC(arg1, (0), sizeof(Obj3C30));
    }
}
/* fzgx:end fn_1_3EF14 */

/* fzgx:begin fn_1_3EF8C */
void fn_1_3EF8C(u8 value) {
    if (lbl_1_bss_3C12 == 0) {
        lbl_1_data_5B7C = value;
    }
}
/* fzgx:end fn_1_3EF8C */

/* fzgx:begin fn_1_3EFF0 */
void fn_1_3EFF0(void (*arg1)(struct Obj3C30 *), u8 arg2) {
    lbl_1_bss_25E74 = arg1;
    lbl_1_bss_3C10 = arg2;
    lbl_1_bss_3C11 = 1;
    lbl_1_bss_26C58 = 0;
    lbl_1_bss_26C64 = 0;
}
/* fzgx:end fn_1_3EFF0 */

/* fzgx:begin fn_1_3F02C */
void fn_1_3F02C(void (*arg1)(Obj3C30 *gs)) {
    lbl_1_bss_26C64 = arg1;
}
/* fzgx:end fn_1_3F02C */

/* fzgx:begin fn_1_3F038 */
int fn_1_3F038(void) {
    if (lbl_1_bss_26C58 != 0) {
        return 1;
    }

    if (lbl_1_bss_3C11 != 0) {
        fn_1_36330();
        lbl_1_bss_3C11 = 0;
    }

    fn_1_36B10();
    fn_1_3C98();
    if ((lbl_1_bss_3C30.unk_0 & 4) == 0) {
        fn_1_37AA8();
    }

    if (lbl_1_bss_26C58 != 0) {
        fn_1_37E98();
        return 1;
    }
    return 0;
}
/* fzgx:end fn_1_3F038 */

/* fzgx:begin fn_1_3F0C8 */
s16 fn_1_3F0C8(void) {
    return lbl_1_bss_3C2A;
}
/* fzgx:end fn_1_3F0C8 */

/* fzgx:begin fn_1_3F0D8 */
GameRaceRecord *fn_1_3F0D8(u32 index, f32 *value, u8 *flag) {
    u8 idx = index;
    *value = lbl_1_bss_26304[idx];
    *flag = lbl_1_bss_26B04[idx];
    return &lbl_1_bss_26314[idx];
}
/* fzgx:end fn_1_3F0D8 */

/* fzgx:begin fn_1_3F114 */
u8 fn_1_3F114(void) {
    if (lbl_1_bss_3C12 != 0) {
        return lbl_1_bss_3C30.unk_4;
    }
    return 0;
}
/* fzgx:end fn_1_3F114 */

/* fzgx:begin fn_1_3F13C */
u8 fn_1_3F13C(void) {
    if (lbl_1_bss_3C12 != 0) {
        return lbl_1_bss_3C30.unk_5;
    }
    return 0xff;
}
/* fzgx:end fn_1_3F13C */

/* fzgx:begin fn_1_3F1AC */
s32 fn_1_3F1AC(void) {
    if (lbl_1_bss_3C12 == 0) {
        return 0;
    }
    return (lbl_1_bss_3C30.unk_0 & 2) ? 1 : 0;
}
/* fzgx:end fn_1_3F1AC */

/* fzgx:begin fn_1_3F1D4 */
s32 fn_1_3F1D4(void) {
    if (lbl_1_bss_3C30.unk_5 == 1) {
        return lbl_1_bss_3C30.unk_13F6;
    }
    return -1;
}
/* fzgx:end fn_1_3F1D4 */

/* fzgx:begin fn_1_3F1F8 */
u8 fn_1_3F1F8(void) {
    if (lbl_1_bss_3C30.unk_A6 != 0xff) {
        return fn_1_12EF24(lbl_1_bss_3C30.unk_A6, lbl_1_bss_3C30.unk_A7);
    }
    return lbl_1_bss_3C30.unk_6;
}
/* fzgx:end fn_1_3F1F8 */

/* fzgx:begin fn_1_3F23C */
u8 fn_1_3F23C(u32 index) {
    return lbl_1_bss_2625C[index & 0xff];
}
/* fzgx:end fn_1_3F23C */

/* fzgx:begin fn_1_3F250 */
u8 fn_1_3F250(u32 index) {
    return lbl_1_bss_523C[index & 0xff];
}
/* fzgx:end fn_1_3F250 */

/* fzgx:begin fn_1_3F264 */
u8 fn_1_3F264(u32 index) {
    u32 masked = index & 0xff;
    GameEntrant *entry = lbl_1_bss_53F8[masked];

    if (entry != 0) {
        return entry->unk_B;
    }

    return lbl_1_bss_25C48[masked];
}
/* fzgx:end fn_1_3F264 */

/* fzgx:begin fn_1_3F2A0 */
void fn_1_3F2A0(void)
{
    s32 lim = !((Obj3C30 *)&lbl_1_bss_3C30)->unk_5 ? (s32)((Obj3C30 *)&lbl_1_bss_3C30)->unk_8 : ((Obj3C30 *)&lbl_1_bss_3C30)->unk_9;
    u8 mode;
    s32 kid;
    s32 j;
    s32 i = 0;
    s32 k;
    s32 id;
    s32 cnt;
    s32 score;
    s32 other;
    GamePlayer *p;

    for (j = 0; j < lim; i++, j++) {
        if (!((Obj3C30 *)&lbl_1_bss_3C30)->unk_5) {
            while (((Obj3C30 *)&lbl_1_bss_3C30)->unk_E[i] >= lim) {
                i++;
            }
        }
        id = ((Obj3C30 *)&lbl_1_bss_3C30)->unk_E[i];
        cnt = 0;
        p = &((Obj3C30 *)&lbl_1_bss_3C30)->unk_D4[id];
        if (!((Obj3C30 *)&lbl_1_bss_3C30)->unk_5) {
            score = ((Obj3C30 *)&lbl_1_bss_3C30)->unk_1480[id];
            p->unk_4 = score;
            p->unk_9E = ((Obj3C30 *)&lbl_1_bss_3C30)->unk_1478[id];
        } else {
            score = p->unk_4;
        }
        mode = ((Obj3C30 *)&lbl_1_bss_3C30)->unk_5;
        for (k = 0; k < ((Obj3C30 *)&lbl_1_bss_3C30)->unk_9; k++) {
            if (i == k) {
                continue;
            }
            kid = ((Obj3C30 *)&lbl_1_bss_3C30)->unk_E[k];
            if (!mode) {
                if (kid >= lim) {
                    continue;
                }
                other = ((Obj3C30 *)&lbl_1_bss_3C30)->unk_1480[kid];
            } else {
                other = ((Obj3C30 *)&lbl_1_bss_3C30)->unk_D4[kid].unk_4;
            }
            if (score < other) {
                cnt++;
            } else if (score == other && i > k) {
                cnt++;
            }
        }
        ((Obj3C30 *)&lbl_1_bss_3C30)->unk_1394[cnt] = id;
        p->unk_8 = cnt;
        if (!((Obj3C30 *)&lbl_1_bss_3C30)->unk_A7 && ((Obj3C30 *)&lbl_1_bss_3C30)->unk_5) {
            p->unk_83 = cnt;
        }
    }
}
/* fzgx:end fn_1_3F2A0 */

/* fzgx:begin fn_1_3F4B8 */
void fn_1_3F4B8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, u8 arg5)
{
    lbl_1_bss_3C30.unk_13F8[0] = arg0 * 60;
    lbl_1_bss_3C30.unk_1402 = arg5;
    lbl_1_bss_3C30.unk_13F8[1] = arg1 * 60;
    lbl_1_bss_3C30.unk_13F8[2] = arg2 * 60;
    lbl_1_bss_3C30.unk_13F8[3] = arg3 * 60;
    lbl_1_bss_3C30.unk_13F8[4] = arg4 * 60;
    lbl_1_bss_26C5C = 1;
}
/* fzgx:end fn_1_3F4B8 */

/* fzgx:begin fn_1_3F5F8 */
#ifndef FZGX_H_game_one_player
#define FZGX_H_game_one_player
static inline s8 game_one_player(void)
{
    return lbl_1_bss_3C30.unk_8 == 1;
}
#endif
#ifndef FZGX_H_game_car_lod_base
#define FZGX_H_game_car_lod_base
static inline s32 game_car_lod_base(void)
{
    s32 lod = 4;
    s8 single;

    single = game_one_player();
    if (single) {
        lod = 0;
    }
    return lod;
}
#endif
void fn_1_3F5F8(void)
{
    s16 lod;
    s8 i;
    s16 j;
    s32 mode;
    s16 car;
    u32 name[16];
    s32 path[17];

    lod = game_car_lod_base();
    {
        s32 modes[5] = { 0x40000000, 0x40000000, 0x40000000, 0x20000000, 0x20000000 };

        mode = modes[lbl_1_bss_3C30.unk_8];
    }
    if (lbl_1_bss_960 == 10 || lbl_1_bss_960 == 12) {
        return;
    }
    for (i = 0; i < lbl_1_bss_3C30.unk_8; i++) {
        car = lbl_1_bss_2625C[i];
        if (car <= 40) {
            fn_1_465D0(fn_1_12D254(car, mode), 1);
            fn_80006E10("vehicle/");
            fn_80006E10(fn_1_7F518(car, path, 0));
            for (j = lod; j <= lod + 3; j++) {
                fn_1_465D0(fn_1_7F58C(car, name, j, 0), 1);
            }
            fn_80006E10("../../");
        }
    }
}
/* fzgx:end fn_1_3F5F8 */

/* fzgx:begin fn_1_3F75C */
void fn_1_3F75C(void) {
    while (fn_1_467F4() || fn_1_13018()) {
        fn_1_451E4();
        fn_1_D3214();
        VIWaitForRetrace();
    }
}
/* fzgx:end fn_1_3F75C */

/* fzgx:begin fn_1_3F7A0 */
void fn_1_3F7A0(u32* self) {
    self[0] = fn_1_46C60();
}
/* fzgx:end fn_1_3F7A0 */

/* fzgx:begin fn_1_3F7D0 */
u32 fn_1_3F7D0(void) {
    return lbl_1_bss_26C28;
}
/* fzgx:end fn_1_3F7D0 */

/* fzgx:begin fn_1_3F7E0 */
u8 fn_1_3F7E0(void) {
    if (lbl_1_bss_3C30.unk_0 & 0x00008000) {
        return lbl_1_bss_3C30.unk_9;
    }
    return lbl_1_bss_3C30.unk_A;
}
/* fzgx:end fn_1_3F7E0 */

/* fzgx:begin fn_1_3F800 */
void fn_1_3F800(u32 value) {
    lbl_1_bss_3C30.unk_1464 = value;
}
/* fzgx:end fn_1_3F800 */

/* fzgx:begin fn_1_3F810 */
void fn_1_3F810(u8 value, u32 input) {
    lbl_1_bss_3C30.unk_146C = value;
    lbl_1_bss_3C30.unk_146D = ((input / 5) >> 1);
}
/* fzgx:end fn_1_3F810 */

/* fzgx:begin fn_1_3F834 */
void fn_1_3F834(u8 value) {
    lbl_1_bss_3C30.unk_1470 = value;
}
/* fzgx:end fn_1_3F834 */

/* fzgx:begin fn_1_3F844 */
void fn_1_3F844(u16 value) {
    lbl_1_bss_3C30.unk_146E = value;
}
/* fzgx:end fn_1_3F844 */

/* fzgx:begin fn_1_3F854 */
u32 fn_1_3F854(void) {
    return lbl_1_bss_3C30.unk_8;
}
/* fzgx:end fn_1_3F854 */

/* fzgx:begin fn_1_3F864 */
u8 fn_1_3F864(void) {
    if ((lbl_1_bss_3C30.unk_0 & 0x00100000) != 0 ||
        lbl_1_bss_960 == 0x000c) {
        return 1;
    }
    return 0;
}
/* fzgx:end fn_1_3F864 */

/* fzgx:begin fn_1_3F894 */
void fn_1_3F894(void) {
    lbl_1_bss_53F4 = lbl_1_bss_3C30.unk_7;
    lbl_1_bss_25BA0 = 1;
    lbl_1_bss_26C2C = 1;
}
/* fzgx:end fn_1_3F894 */

/* fzgx:begin fn_1_3F8C0 */
u32 fn_1_3F8C0(void) {
    return lbl_1_bss_262F8;
}
/* fzgx:end fn_1_3F8C0 */

/* fzgx:begin fn_1_3F8D0 */
void fn_1_3F8D0(void) {
    lbl_1_bss_38204[0] = 0;
    lbl_1_bss_38204[1] = 0;
    lbl_1_bss_38204[2] = 0;
    lbl_1_bss_38204[3] = 0;
}
/* fzgx:end fn_1_3F8D0 */

/* fzgx:begin fn_1_3FBF4 */
void fn_1_3FBF4(u32 arg0) {
    u32 v0;
    v0 = (lbl_1_bss_3C30.unk_0 & 0xFFFFFFFD);
    if ((s32)arg0 != 0) {
    v0 = (lbl_1_bss_3C30.unk_0 | 2);
    }
    lbl_1_bss_3C30.unk_0 = v0;
}
/* fzgx:end fn_1_3FBF4 */

/* fzgx:begin fn_1_3FC18 */
u16 fn_1_3FC18(void) {
    return lbl_1_bss_26C68;
}
/* fzgx:end fn_1_3FC18 */

/* fzgx:begin fn_1_3FC28 */
u32 fn_1_3FC28(void) {
    return lbl_1_bss_3C30.unk_0 & 0x00800000;
}
/* fzgx:end fn_1_3FC28 */

/* fzgx:begin fn_1_3FC38 */
u8 fn_1_3FC38(void) {
    return lbl_1_bss_3C12;
}
/* fzgx:end fn_1_3FC38 */

/* fzgx:begin fn_1_3FC48 */
u32 fn_1_3FC48(void) {
    return lbl_1_bss_3C30.unk_0 & 0x100;
}
/* fzgx:end fn_1_3FC48 */

/* fzgx:begin fn_1_3FC58 */
u32 fn_1_3FC58(void) {
    return lbl_1_bss_3C30.unk_0 & 0x01000000;
}
/* fzgx:end fn_1_3FC58 */

/* fzgx:begin fn_1_3FC68 */
void fn_1_3FC68(s32 enabled) {
    lbl_1_bss_3C30.unk_0 = enabled != 0
        ? lbl_1_bss_3C30.unk_0 & ~0x02000000
        : lbl_1_bss_3C30.unk_0 | 0x02000000;
}
/* fzgx:end fn_1_3FC68 */

/* fzgx:begin fn_1_3FC8C */
u32 fn_1_3FC8C(void) {
    return lbl_1_bss_3C30.unk_0 & 0x02000000;
}
/* fzgx:end fn_1_3FC8C */

/* fzgx:begin fn_1_3FC9C */
u8 fn_1_3FC9C(void) {
    return lbl_1_bss_8B3A0.unk_8;
}
/* fzgx:end fn_1_3FC9C */

/* fzgx:begin fn_1_3FCB0 */
void fn_1_3FCB0(s32 value) {
    if (value != 0) {
        lbl_1_bss_3C08 |= value;
    } else {
        lbl_1_bss_3C08 = 0;
    }
}
/* fzgx:end fn_1_3FCB0 */

/* fzgx:begin fn_1_3FCD4 */
void fn_1_3FCD4(u32 mask) {
    if (mask == 0) {
        lbl_1_data_5B80 = 0xffffffff;
    } else {
        lbl_1_data_5B80 &= ~mask;
    }
}
/* fzgx:end fn_1_3FCD4 */

/* fzgx:begin fn_1_3FCF8 */
void fn_1_3FCF8(void) {
    u32 v0;
    uptr v1;
    (*(Obj3C30 *)&lbl_1_bss_3C30).unk_1480[0] = 0;
    (*(Obj3C30 *)&lbl_1_bss_3C30).unk_1478[0] = 0;
    (*(Obj3C30 *)&lbl_1_bss_3C30).unk_1480[1] = 0;
    (*(Obj3C30 *)&lbl_1_bss_3C30).unk_1478[1] = 0;
    (*(Obj3C30 *)&lbl_1_bss_3C30).unk_1480[2] = 0;
    (*(Obj3C30 *)&lbl_1_bss_3C30).unk_1478[2] = 0;
    (*(Obj3C30 *)&lbl_1_bss_3C30).unk_1480[3] = 0;
    (*(Obj3C30 *)&lbl_1_bss_3C30).unk_1478[3] = 0;
    v1 = (uptr)&(*(Obj3C30 *)&lbl_1_bss_3C30);
    for (v0 = 5; v0 != 0; v0--) {
    *(u8 *)((u8 *)v1 + LAYOUT_OFFSETOF(Obj3C30, unk_D4[0].unk_83)) = 0;
    *(u8 *)((u8 *)v1 + LAYOUT_OFFSETOF(Obj3C30, unk_D4[0].unk_8)) = 0;
    *(u16 *)((u8 *)v1 + LAYOUT_OFFSETOF(Obj3C30, unk_D4[0].unk_4)) = 0;
    *(u8 *)((u8 *)v1 + LAYOUT_OFFSETOF(Obj3C30, unk_D4[1].unk_83)) = 0;
    *(u8 *)((u8 *)v1 + LAYOUT_OFFSETOF(Obj3C30, unk_D4[1].unk_8)) = 0;
    *(u16 *)((u8 *)v1 + LAYOUT_OFFSETOF(Obj3C30, unk_D4[1].unk_4)) = 0;
    *(u8 *)((u8 *)v1 + LAYOUT_OFFSETOF(Obj3C30, unk_D4[2].unk_83)) = 0;
    *(u8 *)((u8 *)v1 + LAYOUT_OFFSETOF(Obj3C30, unk_D4[2].unk_8)) = 0;
    *(u16 *)((u8 *)v1 + LAYOUT_OFFSETOF(Obj3C30, unk_D4[2].unk_4)) = 0;
    *(u8 *)((u8 *)v1 + LAYOUT_OFFSETOF(Obj3C30, unk_D4[3].unk_83)) = 0;
    *(u8 *)((u8 *)v1 + LAYOUT_OFFSETOF(Obj3C30, unk_D4[3].unk_8)) = 0;
    *(u16 *)((u8 *)v1 + LAYOUT_OFFSETOF(Obj3C30, unk_D4[3].unk_4)) = 0;
    *(u8 *)((u8 *)v1 + LAYOUT_OFFSETOF(Obj3C30, unk_D4[4].unk_83)) = 0;
    *(u8 *)((u8 *)v1 + LAYOUT_OFFSETOF(Obj3C30, unk_D4[4].unk_8)) = 0;
    *(u16 *)((u8 *)v1 + LAYOUT_OFFSETOF(Obj3C30, unk_D4[4].unk_4)) = 0;
    *(u8 *)((u8 *)v1 + LAYOUT_OFFSETOF(Obj3C30, unk_D4[5].unk_83)) = 0;
    *(u8 *)((u8 *)v1 + LAYOUT_OFFSETOF(Obj3C30, unk_D4[5].unk_8)) = 0;
    *(u16 *)((u8 *)v1 + LAYOUT_OFFSETOF(Obj3C30, unk_D4[5].unk_4)) = 0;
    v1 = (v1 + 6 * sizeof(GamePlayer));
    }
    v1 = 0x80000000;
    fn_800075AC(v1, 8192, 1);
}
/* fzgx:end fn_1_3FCF8 */

/* fzgx:begin fn_1_3FDA8 */
void fn_1_3FDA8(uptr arg0, uptr arg1) {
    s32 condition;
    uptr value;

    if (lbl_1_bss_5138.unk_0 != 0) {
        lbl_1_bss_5138.unk_E1 = 0;
    } else {
        if (lbl_1_bss_5138.unk_E3 == 0xff) {
            condition = 0;
        } else if (ghost_test_record_flag0(lbl_1_bss_3C30.unk_6) != 0) {
            condition = 0;
        } else {
            condition = 1;
        }
        if (condition != 0) {
            lbl_1_bss_5138.unk_E1 = 1;
        } else {
            if (lbl_1_bss_5138.unk_E5 == 0xff) {
                condition = 0;
            } else if (fn_1_F9D44(lbl_1_bss_5138.unk_E5 & 0xf) != 0) {
                condition = 0;
            } else {
                condition = 1;
            }
            if (condition != 0) {
                lbl_1_bss_5138.unk_E1 = 2;
            } else {
                if (lbl_1_bss_5138.unk_EB == 0xff) {
                    condition = 0;
                } else if (fn_1_F8C50(lbl_1_bss_5138.unk_EB) != 0) {
                    condition = 0;
                } else {
                    condition = 1;
                }
                if (condition != 0) {
                    lbl_1_bss_5138.unk_E1 = 3;
                } else if (lbl_1_bss_5138.unk_3 + lbl_1_bss_5138.unk_2 + lbl_1_bss_5138.unk_E4 != 0) {
                    lbl_1_bss_5138.unk_E1 = 4;
                } else {
                    // Skip setup when no state transition is selected.
                    goto done;
                }
            }
        }
    }

    value = fn_1_435C(arg0);
    fn_1_3F8C("ticket_control", fn_1_2DB50, &lbl_1_bss_5138, 30);
    fn_1_435C(arg1);
    fn_1_3F8C("disp_ticket_message", fn_1_2D888, &lbl_1_bss_5138, 30);
    fn_1_435C(value);
    lbl_1_bss_5138.unk_E2 = 1;
    fn_1_2D524(&lbl_1_bss_5138);

done:
    return;
}
/* fzgx:end fn_1_3FDA8 */

/* fzgx:begin fn_1_3FF90 */
void fn_1_3FF90(void) {
    uptr bss_25b88;
    uptr bss_25ca4;
    int flag;

    bss_25ca4 = lbl_1_bss_25CA4;
    bss_25b88 = lbl_1_bss_25B88;
    if (lbl_1_bss_5138.unk_0 != 0) {
        lbl_1_bss_5138.unk_E1 = 0;
    } else {
        if (lbl_1_bss_5138.unk_E3 == 0xff) {
            flag = 0;
        } else if (ghost_test_record_flag0(lbl_1_bss_3C30.unk_6) != 0) {
            flag = 0;
        } else {
            flag = 1;
        }
        if (flag != 0) {
            lbl_1_bss_5138.unk_E1 = 1;
        } else {
            if (lbl_1_bss_5138.unk_E5 == 0xff) {
                flag = 0;
            } else if (fn_1_F9D44(lbl_1_bss_5138.unk_E5 & 0xf) != 0) {
                flag = 0;
            } else {
                flag = 1;
            }
            if (flag != 0) {
                lbl_1_bss_5138.unk_E1 = 2;
            } else {
                if (lbl_1_bss_5138.unk_EB == 0xff) {
                    flag = 0;
                } else if (fn_1_F8C50(lbl_1_bss_5138.unk_EB)) {
                    flag = 0;
                } else {
                    flag = 1;
                }
                if (flag != 0) {
                    lbl_1_bss_5138.unk_E1 = 3;
                } else if ((lbl_1_bss_5138.unk_3 + lbl_1_bss_5138.unk_2 +
                            lbl_1_bss_5138.unk_E4) == 0) {
                    return;
                } else {
                    lbl_1_bss_5138.unk_E1 = 4;
                }
            }
        }
    }

    bss_25b88 = fn_1_435C(bss_25b88);
    fn_1_3F8C("ticket_control", fn_1_2DB50, &lbl_1_bss_5138, 30);
    fn_1_435C(bss_25ca4);
    fn_1_3F8C("disp_ticket_message", fn_1_2D888, &lbl_1_bss_5138, 30);
    bss_25b88 = fn_1_435C(bss_25b88);
    lbl_1_bss_5138.unk_E2 = 1;
    fn_1_2D524(&lbl_1_bss_5138);
}
/* fzgx:end fn_1_3FF90 */

/* fzgx:begin fn_1_4017C */
int fn_1_4017C(void) {
    int i;
    int result1;
    int result2;
    int result3;

    if ((int)fn_1_FA070() != 0) {
        return 1;
    }
    for (i = 0; i < 3; i++) {
        result1 = fn_1_FA180(1, i);
        result2 = fn_1_FA180(2, i);
        result3 = fn_1_FA180(3, i);
        if (result1 == 0 && result2 == 0 && result3 == 0) {
            return 0;
        }
    }
    return 1;
}
/* fzgx:end fn_1_4017C */

/* fzgx:begin fn_1_40224 */
int fn_1_40224(void) {
    int result;

    if ((int)fn_1_F9FEC() != 0) {
        return 1;
    }
    if (fn_1_FA180(2, 0) == 0) {
        return 0;
    }
    if (fn_1_FA180(2, 1) == 0) {
        return 0;
    }
    result = fn_1_FA180(2, 2);
    return result != 0;
}
/* fzgx:end fn_1_40224 */

/* fzgx:begin fn_1_402A4 */
s32 fn_1_402A4(u32 index) {
    static const s16 table[14] = {
        0xB5, 0xB6, 0xAD, 0xB3, 0xB8, 0xB2, 0xB1, 0xAE, 0xB4, 0xB9, 0xB0, 0xAF, 0xB7, -1,
    };

    return table[lbl_1_data_2B144[lbl_1_data_2B0D4[index]] - 1];
}
/* fzgx:end fn_1_402A4 */

/* fzgx:begin fn_1_402D4 */
int fn_1_402D4(void) {
    s32 i;

    if (lbl_1_bss_3C30.unk_8 != 0) {
        for (i = 0; i < lbl_1_bss_3C30.unk_8; i++) {
            if ((lbl_1_bss_9F8[lbl_1_bss_25E98[i]].unk_8 >> 8) & 1) {
                return 1;
            }
        }
    } else if ((lbl_1_bss_9F8[0].unk_8 >> 12) & 1) {
        return 1;
    }
    return 0;
}
/* fzgx:end fn_1_402D4 */

/* fzgx:begin fn_1_40354 */
int fn_1_40354(void) {
    s32 i;

    if (lbl_1_bss_3C30.unk_8 != 0) {
        for (i = 0; i < lbl_1_bss_3C30.unk_8; i++) {
            if ((lbl_1_bss_9F8[lbl_1_bss_25E98[i]].unk_8 >> 12) & 1) {
                return 1;
            }
        }
    } else if ((lbl_1_bss_9F8[0].unk_8 >> 12) & 1) {
        return 1;
    }
    return 0;
}
/* fzgx:end fn_1_40354 */

/* fzgx:begin fn_1_40B14 */
u8 *fn_1_40B14(void) {
    return lbl_1_bss_26B54;
}
/* fzgx:end fn_1_40B14 */

/* fzgx:begin fn_1_40B20 */
s32 fn_1_40B20(void) {
    s32 i;
    s32 n;
    u8 a7;
    u8 min;
    u8 v;

    if (lbl_1_bss_3C30.unk_5 == 5) {
        return *(s8 *)(lbl_1_bss_9C + 6);
    }
    if (lbl_1_bss_3C30.unk_5 != 1) {
        return -1;
    }
    a7 = lbl_1_bss_3C30.unk_A7;
    if (a7 == 0) {
        return -1;
    }
    n = lbl_1_bss_3C30.unk_9;
    min = lbl_1_bss_3C30.unk_8;
    for (i = 0; i < n; i++) {
        v = lbl_1_bss_3C30.unk_1394[i];
        if ((s32)v >= min) {
            if (lbl_1_bss_3C30.unk_D4[v].unk_E[a7] != 254) {
                return v;
            }
        }
    }
    return -1;
}
/* fzgx:end fn_1_40B20 */

/* fzgx:begin fn_1_40BB4 */
u8 fn_1_40BB4(void) {
    return (s8)lbl_1_bss_5104 != -1;
}
/* fzgx:end fn_1_40BB4 */

/* fzgx:begin fn_1_40BD4 */
void fn_1_40BD4(void) {
    lbl_1_bss_3820C = 0;
}
/* fzgx:end fn_1_40BD4 */

/* fzgx:begin fn_1_40D44 */
void fn_1_40D44(void) {
    u32 result;
    void *state;
    void *arg;

    result = fn_1_40EE4();
    state = lbl_1_bss_3C1C;
    if (state == (void *)-1) {
        lbl_1_bss_3C1C = NULL;
        arg = lbl_801A63D0;
    } else {
        arg = state;
    }

    ARQPostRequest((ARQRequest *)lbl_1_bss_38218, 0, 0, 1, (uptr)arg, result,
                lbl_1_bss_26C34, 0);

    lbl_1_bss_3820C = lbl_1_bss_3820C + 1;
    if (lbl_1_bss_3820C > 6 || result >= 0x00f95fff) {
        lbl_1_bss_3820C = 6;
    }

    fn_1_4060();
}
/* fzgx:end fn_1_40D44 */

/* fzgx:begin fn_1_40E08 */
void fn_1_40E08(u32 arg0) {
    u32 value;
    u32 half;
    u32 max;
    u32 remainder;

    if (lbl_1_bss_960 == 0x10) {
        lbl_1_bss_3C1C = (void *)-1;
    }

    lbl_1_bss_38210 = arg0;
    if (arg0 < 5) {
        lbl_1_bss_38210 = 5;
    }

    value = (lbl_801A63C0) * 0x676A4B6B + 0x33CB;
    lbl_801A63C0 = value;

    half = lbl_1_bss_38210 >> 1;
    max = lbl_1_bss_38210 - 5;
    remainder = ((value >> 16) & 0x7FFF) % half;
    lbl_1_bss_38214 = half + remainder;
    if (lbl_1_bss_38214 > max) {
        lbl_1_bss_38214 = max;
    }

    fn_1_3F8C("game_capture", fn_1_40BE4, 0, 1);
}
/* fzgx:end fn_1_40E08 */

/* fzgx:begin fn_1_40ED4 */
u8 fn_1_40ED4(void) {
    return lbl_1_bss_3820C;
}
/* fzgx:end fn_1_40ED4 */

/* fzgx:begin fn_1_40EE4 */
u32 fn_1_40EE4(void) {
    return (((lbl_1_bss_3820C * (((GXGetTexBufferSize(320, 224, 1, 0, 0)) + 31) & ~0x1F)) + 0xF20000) + 16384);
}
/* fzgx:end fn_1_40EE4 */

/* fzgx:begin fn_1_40F34 */
u32 fn_1_40F34(void) {
    return lbl_1_bss_26B4C;
}
/* fzgx:end fn_1_40F34 */

/* fzgx:begin fn_1_40F44 */
u8 fn_1_40F44(void) {
    return lbl_1_bss_25E90;
}
#undef GAME_MAIN_REL_GAME_TYPES_H
#undef GAME_MAIN_REL_ADXT_STOP_TYPES_H
#undef FN_1_3DE80_CLAMP
/* fzgx:end fn_1_40F44 */
