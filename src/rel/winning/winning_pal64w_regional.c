#include "types.h"
#include "fzgx_layout.h"
#include "mmu_addr.h"
#include "rel/main_rel/task_pool.h"
#include "font.h"
#include "game/main_rel/car_types.h"
#include "rel/main_rel/game_slot.h"
#include "rel/main_rel/game_task.h"
#include "rel/main_rel/rob_offsets.h"
#include "rel/main_rel/rob_size.h"
#include "rel/main_rel/coli_course.h"
/* winning.c: the winning run and the award scene (fze.winning.rel, one translation unit) */
typedef struct GXColor {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} GXColor; /* one pad's button words: held, trigger and repeat */
typedef struct PadInput {
    u16 unk_0;
    u16 unk_2;
    u8 pad_4[4];
    u16 unk_8;
    u16 unk_A;
    u8 pad_C[4];
    u16 unk_10;
    u16 unk_12;
} PadInput;
typedef struct LightObj {
    u8 data[0x40];
} LightObj;
typedef struct CameraState {
    u8 pad_0[0x1C];
    f32 unk_1C;
    s16 unk_20;
} CameraState;
typedef struct LiveCamera {
    u8 pad_0[0x5C];
    s16 unk_5C;
} LiveCamera; /* the machine data of a custom machine */
typedef struct WinMachine {
    u32 flags;
    u8 pad_4[0x819C];
    u8 unk_81A0;
    u8 pad_81A1[3];
    u8 unk_81A4;
    u8 pad_81A5[7];
    u8 unk_81AC;
    u8 pad_81AD[7];
    u8 unk_81B4;
} WinMachine;
typedef struct RobMotion {
    u8 pad_0[0x8];
    u8 *data;
} RobMotion;
/* A robot (staff roll machine) object, 0x4E0 bytes on PowerPC: a view of Fn8E7D0Car (rob_car.h, rob_offsets.h) whose pads
 * take each member's offset from the shared type (the pointers before +0x148 widen on LP64). */
#define WIN_ROB_OFF(ppc, m) ROB_VIEW_OFF(ppc, m)
/* the animation state of a robot (0x37C bytes): Fn8E7D0Part's slot 0 and what follows to the blink byte.
 * On LP64 the span to the blink byte is not a multiple of the pointer alignment: the struct stops 4 short. */
#if FZGX_RETAIL_LAYOUT
#define WIN_ROB_ANIM_SIZE 0x37C
#else
#define WIN_ROB_ANIM_SIZE (WIN_ROB_OFF(0x4BC, unk_4BC) + 8 - WIN_ROB_OFF(0x148, unk_148) - 4)
#endif
typedef struct RobAnim {
    u8 pad_0[ROB_VIEW_OFF(0x8, part_unk_8)];
    RobMotion *motion;
    u8 pad_C[WIN_ROB_ANIM_SIZE - ROB_VIEW_OFF(0x8, part_unk_8) - sizeof(RobMotion *)];
} RobAnim;
typedef struct WinRob {
    u8 pad_0[WIN_ROB_OFF(0x18, unk_18)];
    u32 flags;
    u8 pad_1C[WIN_ROB_OFF(0x88, unk_88) - WIN_ROB_OFF(0x18, unk_18) - 4];
    s32 unk_88;
    u32 unk_8C;
    u8 pad_90[0x8];
    u8 unk_98;
    u8 pad_99[0xF];
    Vec3 unk_A8;
    u8 pad_B4[0x4];
    f32 unk_B8;
    u8 pad_BC[WIN_ROB_OFF(0x148, unk_148) - WIN_ROB_OFF(0x88, unk_88) - 0x34];
    RobAnim anim;
#if !FZGX_RETAIL_LAYOUT
    u8 pad_4C0[4];
#endif
    u8 unk_4C4;
    u8 pad_4C5[FZGX_ROB_SIZE - WIN_ROB_OFF(0x4BC, unk_4BC) - 9];
} WinRob;
typedef struct WinModel {
    u32 flags;
    u8 pad_4[0x8];
    f32 unk_C;
    u8 pad_10[0x22];
    u8 unk_32;
} WinModel; /* a race machine object, 0x620 bytes */
typedef struct WinCar {
    u32 flags;
    u8 pad_4[0x8];
    f32 unk_C;
    u8 pad_10[0x6C];
    f32 unk_7C;
    u8 pad_80[0x4];
    f32 unk_84;
    u8 pad_88[0xC];
    f32 unk_94;
    f32 unk_98;
    f32 unk_9C;
    u8 pad_A0[0x3C];
    f32 unk_DC;
    u8 pad_E0[0x120];
    f32 unk_200;
    u8 pad_204[0x280];
    WinModel *model;
#if FZGX_RETAIL_LAYOUT
    u8 pad_488[0x198];
#else
    u8 pad_490[0x640 - 0x490]; /* CarBody's size when pointers are 8 bytes: lbl_15_bss_4C is walked by element */
#endif
} WinCar;
#if !FZGX_RETAIL_LAYOUT
_Static_assert(sizeof(WinCar) == sizeof(CarBody), "WinCar view size");
#endif
typedef struct CarParam {
    u8 data[0xB4];
} CarParam;
typedef Car RaceCar; /* one machine entry for fn_1_80058 / fn_1_83070 (0x20 bytes) */
typedef struct CarEntry {
    s16 index;
    s16 id;
    s32 type;
    u8 color;
    u8 pad_9[3];
    u32 flags;
    u16 parts[4];
    s32 type_copy;
    u8 pad_1C[4];
} CarEntry;
typedef struct AdxWork {
    void *adxt0;
    void *adxt1;
    u8 pad_8[0x8];
    u8 work0[0x4A248];
    u8 work1[0x4A248];
    u8 work2[0x3000];
} AdxWork;
/* a course placement (ColiSub54): its pointer at 0x8 widens, so pos moves with it */
typedef struct StageDst {
    u8 pad_0[LAYOUT_OFFSETOF(ColiSub54, pos)];
    Vec3 pos;
} StageDst;
typedef struct StageInfo {
    u8 pad_0[0x10];
    u8 mtx[0xC];
    Vec3 unk_1C;
    Vec3 unk_28;
    Vec3 unk_34;
    u8 pad_40[0xC];
    StageDst *unk_4C[4];   /* indexed by the racer slot (0..3): the placements WINNER01..04 */
} StageInfo;
/* Obj_1_data_2A7E0 (the owner, globals.h) holds pointers before unk_3C: 0x50 where pointers are 8 bytes;
   src/rel/main_rel/data/lbl_1_data_2A7E0.c checks it */
#if FZGX_RETAIL_LAYOUT
#define STAGE_INFO_AT 0x3C
#else
#define STAGE_INFO_AT 0x50
#endif
typedef struct StageData {
    u8 pad_0[STAGE_INFO_AT];
    StageInfo *info;
} StageData;
typedef struct StageModel {
    u32 model;
    u32 unk_4;
} StageModel;
typedef struct StageModelList {
    u8 pad_0[0x8];
    StageModel *models;
} StageModelList;
typedef struct WinningScene {
    char *name;
    void (*init)(void);
    void (*main)(void);
    void (*exit)(void);
} WinningScene;
typedef struct WinningTimeline {
    u32 unk_0;
    s32 results_start;
    s32 results_end;
    s32 hide_result_at;
    s32 exit_at;
} WinningTimeline;
typedef struct InputStatus {
    u8 pad_0[0xE0];
    u8 held_frames;
    u8 unk_E1;
    u8 skip;
} InputStatus;
typedef struct ResultAnimation {
    f32 ease;
    f32 acceleration;
    f32 velocity;
    f32 x;
    f32 y;
    s16 unk_14;
    char label[20];
    char value[50];
} ResultAnimation;
typedef struct ResultRow {
    u32 unk_0;
    ResultAnimation anim;
} ResultRow;
extern u32 lbl_801A6410;
extern u32 lbl_801A63C0;
extern s32 lbl_801A66B4;
extern PadInput lbl_1_bss_D58;
extern PadInput lbl_1_bss_9F8[4];
#include "game/pad.h"
#include "rel/main_rel/game_mode.h"
extern u8 lbl_1_bss_25E98;
extern InputStatus lbl_1_bss_5138;
extern AdxWork *lbl_1_bss_6EAD0;
extern StageModelList *lbl_1_bss_38458;
extern u32 lbl_1_bss_6EAB4;
#ifdef __MWERKS__
extern s16 lbl_1_bss_960;
extern s16 lbl_1_bss_962;
extern s16 lbl_1_bss_964;
extern u16 lbl_1_bss_968;
extern u16 lbl_1_bss_96A;
#endif
extern void (*lbl_1_bss_7167C)(void);
extern void (*lbl_1_bss_71680)(void);
extern void (*lbl_1_bss_71684)(void);
extern void (*lbl_1_bss_71688)(void);
extern void (*lbl_1_bss_7168C)(void);
extern char *lbl_1_data_20B14[];
#include "rel/main_rel/data/lbl_1_data_28060.h"
extern struct MachineParameterTable lbl_1_data_28060;
extern StageData lbl_1_data_2A7E0;
extern u8 lbl_1_data_2B0D4[];
extern char *lbl_1_data_2BD54[][6];
extern const FontDrawPacket lbl_1_rodata_26F8;
extern void *memset(void *, int, u32);
extern void *memcpy(void *, const void *, u32);
extern int sprintf(char *, const char *, ...);
extern f64 __fabs(f64);
extern void *fn_1_4630(u32, u32, const char *, s32);
extern void *fn_1_45D0(int, s32, const char *, int);
extern void fn_1_46B4(int, void *, const char *, int);
extern void fn_1_3CF0(void *, u32);
extern s32 fn_1_3F8C(const char *, void (*)(), void *, s32);
extern uptr fn_1_435C(uptr);
extern void fn_1_407C(void);
extern void fn_1_3CC4(void);
extern void fn_1_41A8(void);
extern void fn_1_4310(u32);
extern void fn_1_4A00(s32, u8, void *);
extern int fn_1_4C10(void);
extern void fn_1_5124(uptr, uptr);
extern void fn_1_5370(s32, s32);
extern u32 fn_1_58C4(void);
extern void fn_1_5948(s16);
extern void fn_1_627C(s32 index);
extern void fn_1_6400(void);
extern void fn_1_3FDA8(uptr, uptr);
extern u32 fn_1_3FC9C(void);
extern void fn_1_41048(void);
extern void fn_1_410A0(void);
extern void fn_1_469BC(void);
extern u32 fn_1_467F4(void);
extern void fn_1_4706C(void);
extern void fn_1_479F0(u32);
extern void fn_1_47A60(u32);
extern void fn_1_47F74(u32);
extern void fn_1_48140(u32);
extern u16 fn_1_48690(u32);
extern void fn_1_49410(void);
extern void fn_1_494DC(s16);
extern void fn_1_4954C(f32);
extern void fn_1_4955C(f32, f32);
extern void fn_1_49590(f32);
extern void fn_1_495A0(f32);
extern void fn_1_495B0(u32);
extern void fn_1_495C8(u8);
extern void fn_1_495FC(void);
extern void fn_1_4962C(void);
extern void fn_1_496FC(f32, f32);
extern void fn_1_50A90(FontDrawPacket *, s32, s32, s32, s32);
extern void fn_1_52070(u32);
extern void fn_1_520A0(void);
extern void fn_1_520CC(void);
extern char *fn_1_5415C(s32, s32);
extern void fn_1_584D4(void);
extern void fn_1_58854(void);
extern void fn_1_7BA48(u8 *buf);
extern u32 fn_1_7BA08(u32, u32, u32);
extern void fn_1_7BAF8(u8 *buf);
extern void fn_1_7BB80(LightObj *, int);
extern void fn_1_7BCCC(Vec3 *);
extern void fn_1_7BD6C(int);
extern void fn_1_789E8(void);
extern void fn_1_78EBC(void);
extern u32 fn_1_79100(void);
extern void fn_1_7ACDC(u32);
extern void fn_1_7E9C4(void);
extern void fn_1_7EAE8(void);
extern void *fn_1_7F49C(s16, s16, void *);
extern void fn_1_80058(s8, CarEntry *);
extern void fn_1_817C0(void);
extern void fn_1_81834(u8, s8, s8);
extern void fn_1_82724(void *, void *, CarEntry *, u32, u32);
extern WinCar *fn_1_83070(void *, void *, CarEntry *, u32);
extern void fn_1_835E0(void *, void *, void *);
extern void fn_1_85878(void);
extern void fn_1_86194(f32);
extern void fn_1_861B4(void);
extern void *fn_1_86254(u32);
extern RaceCar *fn_1_868C0(s8);
extern s32 fn_1_8DB94(void);
extern void fn_1_8E4A4(s32 id, u32 flags, u32 arg);
extern void fn_1_8E728(WinRob *, u8);
extern void fn_1_8F198(WinRob *, s32, u32, u32);
extern void fn_1_8F45C(WinRob *, s32, u32, u32);
extern void fn_1_8F494(void *);
extern void fn_1_8F62C(WinRob *);
extern void fn_1_92530(WinRob *);
extern void fn_1_934CC(WinRob *, RobAnim *, const char *);
extern void fn_1_981C4(void);
extern void fn_1_982C4(void);
extern void fn_1_98230(void);
extern void fn_1_9835C(void);
extern void fn_1_9A578(void);
extern void fn_1_9A5CC(void);
extern void fn_1_9A770(void);
extern void fn_1_9A7BC(void);
extern void fn_1_A0680(void);
extern void fn_1_A0AA4(void);
extern void fn_1_A1588(void *, u32);
extern void fn_1_A2A70(s32, s16);
extern void fn_1_A2D84(u32);
extern f32 fn_1_A71AC(void);
extern void fn_1_A8DD4(const char *, ...);
extern void fn_1_A8E78(const char *);
extern void fn_1_A8EB0(int, int);
extern void fn_1_A8F40(u8);
extern u8 fn_1_B7C00(void);
extern void fn_1_C2454(void);
extern s32 fn_1_C24A4(void);
extern void fn_1_C3A0C(void *);
extern void fn_1_C42F4(void *cars);
extern void fn_1_C47B4(void);
extern void fn_1_C6F80(u32);
extern void fn_1_CFCA4(f32, f32, const char *, f32);
extern void fn_1_DCF54(Vec3 *, Vec3 *, Vec3 *);
extern s32 fn_1_FA004(void);
extern void fn_1_FA01C(void);
extern s32 fn_1_FA088(void);
extern void fn_1_FA0A0(void);
extern void fn_1_106EB0(void *);
extern void fn_1_129D9C(void *, Vec3 *, u8 *, void *, u8, u8, u8, f32);
extern s16 fn_1_12C710(s32);
extern s16 fn_1_12C7B8(s32);
extern s16 fn_1_12C930(s16);
extern s16 fn_1_12CB04(s16);
extern s16 fn_1_12CCB0(s16, s16);
extern s16 fn_1_12EF24(s16, s16);
extern void fn_1_141360(u8, s32, s32, s32, f32, f32);
extern void fn_1_15B544(void);
extern void fn_1_15B588(void);
extern void fn_1_15B5CC(void);
extern void fn_1_15B610(void);
extern void fn_1_15B654(void);
extern void fn_1_157820(void);
extern void fn_1_1577D0(u32, u32, f32);
extern void fn_1_1578C4(void);
extern void fn_1_22E8C(WinCar *, CarParam *);
extern void fn_80008BA8(void *, void *, u32);
extern void fn_80008BEC(void *, int, u32);
extern void fn_8004BF0C(void *, s32);
extern void *fn_8004CD70(u32, void *, u32);
extern void fn_80051E64(void *, void *, u32);
extern void fn_800674FC(u32, u32, s16);
extern void fn_80067898(u32);
extern void fn_8006CE1C(f32);
extern void fn_80074CF4(f32, f32, f32);
extern void fn_80035420(LightObj *, f32, int);
extern void fn_80035680(LightObj *, f32, f32, f32);
extern void fn_80035690(LightObj *, f32, f32, f32);
extern void fn_800356AC(LightObj *, GXColor);
extern void GXInitLightDistAttn(LightObj *, f32, f32, int);
extern void ADXT_Pause(void *, s32);
extern void ADXT_Stop(void *);
extern void lbl_8006D758(void);
extern void lbl_8006D7DC(void *);
extern void lbl_8006DB74(void *);
extern void lbl_8006DFC4(void *);
extern void lbl_8006E1B0(Vec3 *, Vec3 *);
extern void mathutil_mtxA_rotate_x(s32);
extern void mathutil_mtxA_rotate_y(s32);
extern s32 camera_get_flags(void);
extern void camera_update(void);
extern void camera_enable_flags(void);
extern void camera_disable_flags(void);
extern void camera_set_state_flag(u8);
extern void camera_set_entry_field_0xa8(u8, s16);
extern CameraState *camera_get_state_object(void);
extern BOOL camera_are_flags_enabled(void);
extern LiveCamera *live_camera_get(void);
void fn_15_1F4(void);
void fn_15_260(void);
void fn_15_350(void);
void fn_15_3AC(void);
void fn_15_644(void);
void fn_15_B8C(void);
void fn_15_B90(void);
void fn_15_DD8(void);
void fn_15_FCC(void);
void fn_15_11DC(void);
void fn_15_1D7C(void);
void fn_15_1DF4(void);
void fn_15_1EE0(void);
void fn_15_1F28(uptr arg0, uptr arg1);
void fn_15_2228(void);
void fn_15_2274(void);
void fn_15_236C(uptr arg0, uptr arg1);
void fn_15_2458(s16 id, s16 slot, s16 index, u32 kind);
void fn_15_2620(WinRob *rob);
void fn_15_27D4(WinRob *rob);
void fn_15_2AE4(void);
void fn_15_2CEC(void);
void fn_15_2CF0(void);
void fn_15_2D74(void);
void fn_15_2E8C(void);
void fn_15_30E8(void);
void fn_15_3174(WinRob *rob);
void fn_15_3368(s32 racer);
void fn_15_38FC(void);
void fn_15_398C(void);
void fn_15_3A14(void);
void fn_15_3AFC(void);
void fn_15_3B00(void);
void fn_15_3B24(void);
void fn_15_401C(void);
void fn_15_405C(void);
void fn_15_4060(void);
void fn_15_4124(void);
void fn_15_435C(void);
void fn_15_4568(void);
void fn_15_4578(void);
void fn_15_537C(void);
void fn_15_545C(void);
void fn_15_5460(f32 alpha);
void fn_15_5730(f32 alpha);

/* PAL (GFZP01) regional fragments of rel/winning/winning.c: the whole USA translation unit, compiled as USA compiles it (the data it defines fixes the section-base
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
u32 lbl_15_bss_0 = 0;
u8 lbl_15_bss_4 = 0;
uptr lbl_15_bss_8 = 0;
uptr lbl_15_bss_C;
uptr lbl_15_bss_10;
u32 lbl_15_bss_14;
s32 lbl_15_bss_18;
s32 lbl_15_bss_1C;
u8 lbl_15_bss_20;
u8 lbl_15_bss_21;
u8 lbl_15_bss_22;
u8 lbl_15_bss_23;
uptr lbl_15_bss_24;
uptr lbl_15_bss_28;
GameSlotTable *lbl_15_bss_2C;
int lbl_15_bss_30;
u8 lbl_15_bss_34;
u8 lbl_15_bss_35;
u8 lbl_15_bss_36;
s16 lbl_15_bss_38;
s16 lbl_15_bss_3A;
s16 lbl_15_bss_3C;
u8 lbl_15_bss_3E;
u16 lbl_15_bss_40;
f32 lbl_15_bss_44;
f32 lbl_15_bss_48;
WinCar *lbl_15_bss_4C;
s32 lbl_15_bss_50;
s32 lbl_15_bss_54;
s32 lbl_15_bss_58;
u32 lbl_15_bss_5C;
f32 lbl_15_bss_60;
u32 lbl_15_bss_64;
s32 lbl_15_bss_68;
int lbl_15_bss_6C;
s32 lbl_15_bss_70;
uptr lbl_15_bss_74;
uptr lbl_15_bss_78;
Vec3 lbl_15_bss_7C;
Vec3 lbl_15_bss_88;
s16 lbl_15_bss_94;
s16 lbl_15_bss_96;
s16 lbl_15_bss_98;
WinRob *lbl_15_bss_9C[12];
s16 lbl_15_bss_CC;
s16 lbl_15_bss_CE;
u8 lbl_15_bss_D0;
WinRob *lbl_15_bss_D4[30];
s16 lbl_15_bss_14C;
u32 *lbl_15_bss_150;
s16 lbl_15_bss_154;
ResultRow lbl_15_bss_158[7];
LightObj lbl_15_bss_3F8;
u8 lbl_15_bss_438[0x48];
__declspec(section ".fzgxpool") static void fzgx_bss_layout_0(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&lbl_15_bss_C;
    s = *(u8 *)&lbl_15_bss_10;
    s = *(u8 *)&lbl_15_bss_14;
    s = *(u8 *)&lbl_15_bss_18;
    s = *(u8 *)&lbl_15_bss_1C;
    s = *(u8 *)&lbl_15_bss_20;
    s = *(u8 *)&lbl_15_bss_21;
    s = *(u8 *)&lbl_15_bss_22;
    s = *(u8 *)&lbl_15_bss_23;
    s = *(u8 *)&lbl_15_bss_24;
    s = *(u8 *)&lbl_15_bss_28;
    s = *(u8 *)&lbl_15_bss_2C;
    s = *(u8 *)&lbl_15_bss_30;
    s = *(u8 *)&lbl_15_bss_34;
    s = *(u8 *)&lbl_15_bss_35;
    s = *(u8 *)&lbl_15_bss_36;
    s = *(u8 *)&lbl_15_bss_38;
    s = *(u8 *)&lbl_15_bss_3A;
    s = *(u8 *)&lbl_15_bss_3C;
    s = *(u8 *)&lbl_15_bss_3E;
    s = *(u8 *)&lbl_15_bss_40;
    s = *(u8 *)&lbl_15_bss_44;
    s = *(u8 *)&lbl_15_bss_48;
    s = *(u8 *)&lbl_15_bss_4C;
    s = *(u8 *)&lbl_15_bss_50;
    s = *(u8 *)&lbl_15_bss_54;
    s = *(u8 *)&lbl_15_bss_58;
    s = *(u8 *)&lbl_15_bss_5C;
    s = *(u8 *)&lbl_15_bss_60;
    s = *(u8 *)&lbl_15_bss_64;
    s = *(u8 *)&lbl_15_bss_68;
    s = *(u8 *)&lbl_15_bss_6C;
    s = *(u8 *)&lbl_15_bss_70;
    s = *(u8 *)&lbl_15_bss_74;
    s = *(u8 *)&lbl_15_bss_78;
    s = *(u8 *)&lbl_15_bss_7C;
    s = *(u8 *)&lbl_15_bss_88;
    s = *(u8 *)&lbl_15_bss_94;
    s = *(u8 *)&lbl_15_bss_96;
    s = *(u8 *)&lbl_15_bss_98;
    s = *(u8 *)&lbl_15_bss_9C;
    s = *(u8 *)&lbl_15_bss_CC;
    s = *(u8 *)&lbl_15_bss_CE;
    s = *(u8 *)&lbl_15_bss_D0;
    s = *(u8 *)&lbl_15_bss_D4;
    s = *(u8 *)&lbl_15_bss_14C;
    s = *(u8 *)&lbl_15_bss_150;
    s = *(u8 *)&lbl_15_bss_154;
    s = *(u8 *)&lbl_15_bss_158;
    s = *(u8 *)&lbl_15_bss_3F8;
    s = *(u8 *)&lbl_15_bss_438;
}
#undef FZGX_SC
#if !FZGX_IN(0)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
char *lbl_15_data_20[4] = {"WIN_1ST", "WIN_2ND", "WIN_3RD", "WIN_4TH"};
char *lbl_15_data_50[4] = {"BLACK", "GRAY", "BLUE", "WHITE?"};
WinningScene lbl_15_data_70[2] = {
    {"menu", fn_15_3AC, fn_15_644, fn_15_B8C},
    {"winning", fn_15_1D7C, fn_15_1DF4, fn_15_1EE0},
};
WinningTimeline lbl_15_data_90 = {0, 4680, 4860, 4990, 6600};
extern u32 lbl_15_bss_0;
extern u8 lbl_15_bss_4;
extern uptr lbl_15_bss_8;
extern uptr lbl_15_bss_C;
extern uptr lbl_15_bss_10;
extern u32 lbl_15_bss_14;
extern s32 lbl_15_bss_18;
extern s32 lbl_15_bss_1C;
extern u8 lbl_15_bss_20;
extern u8 lbl_15_bss_21;
extern u8 lbl_15_bss_22;
extern u8 lbl_15_bss_23;
extern uptr lbl_15_bss_24;
extern uptr lbl_15_bss_28;
extern GameSlotTable *lbl_15_bss_2C;
extern int lbl_15_bss_30;
extern u8 lbl_15_bss_34;
extern u8 lbl_15_bss_35;
extern u8 lbl_15_bss_36;
extern s16 lbl_15_bss_38;
extern s16 lbl_15_bss_3A;
extern s16 lbl_15_bss_3C;
extern u8 lbl_15_bss_3E;
extern u16 lbl_15_bss_40;
extern f32 lbl_15_bss_44;
extern f32 lbl_15_bss_48;
extern WinCar *lbl_15_bss_4C;
extern s32 lbl_15_bss_50;
extern s32 lbl_15_bss_54;
extern s32 lbl_15_bss_58;
extern u32 lbl_15_bss_5C;
extern f32 lbl_15_bss_60;
extern u32 lbl_15_bss_64;
extern s32 lbl_15_bss_68;
extern int lbl_15_bss_6C;
extern s32 lbl_15_bss_70;
extern uptr lbl_15_bss_74;
extern uptr lbl_15_bss_78;
extern Vec3 lbl_15_bss_7C;
extern Vec3 lbl_15_bss_88;
extern s16 lbl_15_bss_94;
extern s16 lbl_15_bss_96;
extern s16 lbl_15_bss_98;
extern WinRob *lbl_15_bss_9C[12];
extern s16 lbl_15_bss_CC;
extern s16 lbl_15_bss_CE;
extern u8 lbl_15_bss_D0;
extern WinRob *lbl_15_bss_D4[30];
extern s16 lbl_15_bss_14C;
extern u32 *lbl_15_bss_150;
extern s16 lbl_15_bss_154;
extern ResultRow lbl_15_bss_158[7];
extern LightObj lbl_15_bss_3F8;
extern u8 lbl_15_bss_438[0x48];
FZGX_SC
void _prolog(void) {
    lbl_15_bss_C = (uptr)fn_1_45D0(lbl_801A6410, TASK_POOL_SIZE(0x80), "winning.c", 0x158);
    lbl_15_bss_10 = (uptr)fn_1_45D0(lbl_801A6410, TASK_POOL_SIZE(0x80), "winning.c", 0x159);
    fn_1_3CF0((void *)lbl_15_bss_C, 0x80);
    fn_1_3CF0((void *)lbl_15_bss_10, 0x80);
    fn_1_479F0(0xE);
    fn_1_47F74(0x8C);
    fn_1_47F74(0xBB);
    lbl_15_bss_14 = 0;
    lbl_15_bss_14 |= 0x40000000;
    lbl_15_bss_18 = 0;
    lbl_15_bss_1C = 30;
    lbl_15_bss_20 = 1;
    lbl_15_bss_21 = 0;
    lbl_15_bss_22 = 0;
    lbl_15_bss_23 = 0;
    lbl_1_bss_96A = 0xB7;
    fn_1_4A00(1, 30, (void *)lbl_15_bss_10);
    fn_1_C2454();
    lbl_1_bss_7167C = fn_15_1F4;
    lbl_1_bss_71680 = fn_15_260;
    lbl_1_bss_71684 = fn_15_350;
}
#undef FZGX_SC
#if !FZGX_IN(1)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void _epilog(void) {
    fn_8006CE1C(0.0f);
    lbl_1_bss_6EAB4 &= ~0x28;
    fn_1_435C(lbl_15_bss_C);
    fn_1_41A8();
    fn_1_435C(lbl_15_bss_10);
    fn_1_41A8();
    fn_1_47A60(0xE);
    fn_1_48140(0x8C);
    fn_1_48140(0xBB);
    fn_1_46B4(lbl_801A6410, (void *)lbl_15_bss_C, "winning.c", 0x192);
    fn_1_46B4(lbl_801A6410, (void *)lbl_15_bss_10, "winning.c", 0x193);
}
#undef FZGX_SC
#if !FZGX_IN(2)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
const GXColor lbl_15_rodata_4[3] = {
    {0x00, 0xFF, 0x00, 0xFF},
    {0x80, 0x80, 0x80, 0xFF},
    {0xFF, 0xFF, 0xFF, 0xFF},
};
FZGX_SC
void fn_15_1F4(void) {
    if (lbl_15_bss_14 & 0x10000000) {
        if (lbl_15_bss_1C != 0) {
            lbl_15_bss_1C--;
        }
        if (lbl_15_bss_1C == 0) {
            lbl_15_bss_14 &= ~0x10000000;
            fn_15_B90();
        }
    }
}
#undef FZGX_SC
#if !FZGX_IN(3)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_15_260(void) {
    u32 count;
    s16 index;
    s32 i;

    if (lbl_15_bss_21 != 0) {
        fn_1_435C(lbl_15_bss_24);
        fn_1_407C();
    }
    fn_1_435C(lbl_15_bss_C);
    fn_1_407C();
    fn_1_3CC4();
    if (fn_1_8DB94() != 0) {
        fn_1_106EB0(fn_1_86254(0));
    }
    if (camera_get_flags() != 0) {
        camera_update();
    }
    count = fn_1_58C4();
    i = 0;
    while ((s16)i < count) {
        index = i;
        fn_1_5948(index);
        fn_1_9A770();
        if (lbl_15_bss_21 != 0) {
            fn_1_435C(lbl_15_bss_28);
            fn_1_407C();
        }
        fn_1_435C(lbl_15_bss_10);
        fn_1_407C();
        fn_1_627C(index);
        i++;
    }
}
#undef FZGX_SC
#if !FZGX_IN(4)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_15_350(void) {
    WinningScene *scene = lbl_15_data_70;

#ifdef VERSION_GFZJ01
    scene += lbl_1_bss_962 - 0xB7;
#else
    scene += lbl_1_bss_962 - 0xB8;
#endif

    lbl_1_bss_71688 = scene->main;
    lbl_1_bss_7168C = scene->exit;
    scene->init();
}
#undef FZGX_SC
#if !FZGX_IN(5)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_15_3AC(void) {
    u32 r;
    GameSlotEntry *slot;
    s32 i;
    u64 mask;
    GameSlotTable *entry;
    s16 idx;

    lbl_15_bss_2C = &lbl_1_bss_525C;
    entry = lbl_15_bss_2C;
    slot = entry->entries;
    mask = 0;
    lbl_15_bss_30 = 0;
    lbl_15_bss_20 = 1;
    lbl_15_bss_23 = 0;
    lbl_15_bss_4 = 0;
    lbl_15_bss_34 = 0;
    lbl_15_bss_35 = 0;
    lbl_15_bss_36 = 0;
    lbl_15_bss_38 = 3;
    fn_1_469BC();
    fn_1_4706C();
    if (lbl_1_bss_964 == 10) {
        memset(lbl_15_bss_2C, 0, sizeof(GameSlotTable));
        lbl_15_bss_3A = 3;
        lbl_15_bss_14 |= 0x20000000;
        lbl_15_bss_2C->unk_192 = 3;
        lbl_15_bss_3C = 0;
        lbl_15_bss_34 = 1;
        lbl_15_bss_35 = 1;
        lbl_15_bss_36 = 1;
        for (i = 0; (s16)i < 4; i++, slot++) {
            slot->unk_4 = i;
            slot->unk_5 = i;
            slot->unk_6 = 0x10;
            idx = fn_1_12C7B8(slot->unk_5);
            mask |= (u64)1 << idx;
        }
        for (; (s16)i < 30; i++, slot++) {
            r = lbl_801A63C0;
            do {
                r = r * 0x676A4B6B + 0x33CB;
                idx = ((s32)((r >> 16) & 0x7FFF) % 41);
            } while ((mask & ((u64)1 << idx)) != 0);
            lbl_801A63C0 = r;
            mask |= (u64)1 << idx;
            slot->unk_4 = idx;
            slot->unk_5 = idx;
            slot->unk_6 = 0x10;
        }
    } else {
        lbl_15_bss_14 &= ~0xFE;
        lbl_15_bss_14 |= 1;
        lbl_15_bss_3C = (u8)fn_1_3FC9C();
        if (lbl_15_bss_2C->unk_191 & 2) {
            lbl_15_bss_14 |= 0x80;
            lbl_15_bss_38 = lbl_15_bss_2C->unk_192;
        } else {
            switch (entry->player.unk_8) {
            case 0:
                lbl_15_bss_14 |= 0x8;
                break;
            case 1:
                lbl_15_bss_14 |= 0x10;
                break;
            case 2:
                lbl_15_bss_14 |= 0x20;
                break;
            default:
                lbl_15_bss_14 |= 0x40;
                break;
            }
        }
        lbl_15_bss_3A = (lbl_15_bss_14 & 0x40) ? 1 : 3;
        lbl_1_bss_96A = 0xB8;
    }
}
#undef FZGX_SC
#if !FZGX_IN(6)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
#if defined(__MWERKS__) && !defined(VERSION_GFZJ01)
s32 cursor_move(s32 *cursor, s32 dir, s32 count);
#else
/* Host: retail inlines this helper (USA winning.c defines it static inline), and this unit has no out-of-line copy. */
static inline s32 cursor_move(s32 *cursor, s32 dir, s32 count) {
    *cursor = (*cursor + dir + count) % count;
    return *cursor;
}
#endif
void fn_15_644(void);
__declspec(section ".fzgxpool") static void fzgx_fill_B_fn_15_644_0(void) {
    volatile f32 s; volatile f64 d; const char *volatile p;  /* fzgx-allow: S2 filler sinks */
    p = "Push <A> to winning run mode!\n";
    p = "CAR:%2d, TYPE:%2d ";
    p = " %s(%s) \n";
    p = "SEL: ON\n";
    p = "SEL: OFF\n";
    p = "SEQ: GC WINNING RUN\n";
    p = "SEQ: GC VS : %1d\n";
    p = "SEQ: AC 1st\n";
    p = "SEQ: AC END\n";
}
#undef FZGX_SC
#if !FZGX_IN(7)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_15_B8C(void) {
}
#undef FZGX_SC
#if !FZGX_IN(8)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_15_B90(void) {
    GamePlayer result;
    u32 flags;
    GameSlotTable *entry;

    flags = lbl_15_bss_14;
    lbl_1_bss_6EAB4 &= ~0x28;
    if (!(flags & 0x20000000)) {
        if (flags & 0x80) {
            lbl_1_bss_968 = lbl_15_bss_2C->unk_190;
        } else {
            entry = lbl_15_bss_2C;
            result = entry->player;
            if (result.unk_8 == 0 && lbl_15_bss_3E == 0) {
                lbl_1_bss_968 = 0x10;
            } else if (lbl_15_bss_40 < 1) {
                lbl_15_bss_40 = 1;
                lbl_15_bss_18 = lbl_15_data_90.results_start;
                camera_disable_flags();
                fn_1_5370(3, 0);
                {
                    Vec3 pos = {-345.869f, 504.895f, 656.313f};
                    Vec3 look = {-346.419f, 508.693f, 656.996f};
                    Vec3 up = {0.0f, 1.0f, 0.0f};

                    fn_1_DCF54(&pos, &look, &up);
                }
                fn_1_4A00(1, 30, (void *)lbl_15_bss_10);
            } else {
                lbl_1_bss_968 = entry->unk_190;
            }
        }
    } else if (flags & 0x80) {
#ifdef VERSION_GFZJ01
        lbl_1_bss_96A = 0xB7;
#else
        lbl_1_bss_96A = 0xB8;
#endif
    } else if (lbl_15_bss_40 < 1) {
        lbl_15_bss_40 = 1;
        lbl_15_bss_18 = lbl_15_data_90.results_start;
        camera_disable_flags();
        fn_1_5370(3, 0);
        {
            Vec3 pos = {-345.869f, 504.895f, 656.313f};
            Vec3 look = {-346.419f, 508.693f, 656.996f};
            Vec3 up = {0.0f, 1.0f, 0.0f};

            fn_1_DCF54(&pos, &look, &up);
        }
        fn_1_4A00(1, 30, (void *)lbl_15_bss_10);
    } else {
#ifdef VERSION_GFZJ01
        lbl_1_bss_96A = 0xB7;
#else
        lbl_1_bss_96A = 0xB8;
#endif
    }
}
#undef FZGX_SC
#if !FZGX_IN(9)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_15_DD8(void) {
    s32 time;
    u32 flags;
    u32 busy;
    GamePlayer result;

    if (fn_1_4C10() != 0) {
        return;
    }
    flags = lbl_15_bss_14;
    busy = flags & 0x10000000;
    if (busy == 0 && ((flags & 1) == 0 || lbl_15_bss_18 >= 60)) {
        if ((lbl_15_bss_34 != 0 || lbl_15_bss_35 != 0) && lbl_15_bss_36 != 0 && lbl_15_bss_40 >= 1) {
            return;
        }
        result = lbl_15_bss_2C->player;
        time = (lbl_15_bss_23 != 0) ? 480 : 30;
        if ((result.unk_8 == 0 && lbl_15_bss_3E == 0) || lbl_15_bss_40 < 1 || (flags & 0x80) != 0) {
            if (busy == 0) {
                lbl_15_bss_1C = (s16)time;
                lbl_15_bss_14 |= 0x10000000;
            }
            lbl_1_bss_6EAB4 |= 0xAC;
            fn_1_A2A70(12, time);
            fn_1_4A00(0, time, (void *)lbl_15_bss_10);
        } else {
            if (lbl_15_bss_22 == 0) {
                fn_1_3FDA8(lbl_15_bss_C, lbl_15_bss_10);
            }
            lbl_15_bss_22 = 1;
            if ((s32)lbl_1_bss_5138.skip == 0 && fn_1_C24A4() == 0 && fn_1_B7C00() == 0) {
                if ((lbl_15_bss_14 & 0x10000000) == 0) {
                    lbl_15_bss_1C = (s16)time;
                    lbl_15_bss_14 |= 0x10000000;
                }
                lbl_15_bss_14 |= 0x10000000;
                lbl_1_bss_6EAB4 |= 0xAC;
                fn_1_A2A70(12, time);
                fn_1_4A00(0, time, (void *)lbl_15_bss_10);
                lbl_15_bss_22 = 0;
            }
        }
    }
}
#undef FZGX_SC
#if !FZGX_IN(10)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_15_FCC(void) {
    CarParam param;
    u8 *preset;
    s16 i;
    WinCar *car;
    WinModel *model;
    f32 zero;
    f32 scale;
    u32 flags;

    lbl_15_bss_18 = 0;
    lbl_15_bss_40 = 0;
    lbl_15_bss_44 = 0.0f;
    lbl_15_bss_48 = 0.0f;
    camera_enable_flags();
    if (lbl_15_bss_14 & 6) {
        car = lbl_15_bss_4C;
        scale = 200.0f;
        zero = 0.0f;
        preset = (u8 *)&lbl_1_data_28060.entries[6];
        i = 0;
        while (i < lbl_15_bss_3A) {
            fn_80008BA8(&param, preset, sizeof(CarParam));
            fn_1_22E8C(car, &param);
            model = car->model;
            i++;
            car->unk_C = scale;
            car->unk_200 = zero;
            model->unk_C = zero;
            car->unk_DC = zero;
            car->flags |= 0x100000 | 0x8001;
            car++;
        }
    }
    if (lbl_15_bss_14 & 2) {
        fn_1_1577D0(1, 1, 1.0f);
        fn_1_435C(lbl_15_bss_C);
        fn_1_3F8C("StaffRollMain", fn_1_157820, NULL, 2);
        fn_1_435C(lbl_15_bss_10);
        fn_1_3F8C("StaffRollDisp", fn_1_1578C4, NULL, 2);
    }
    flags = lbl_15_bss_14;
    lbl_15_bss_50 = 0;
    lbl_15_bss_54 = 0;
    lbl_15_bss_58 = 0;
    lbl_15_bss_5C = 0;
    if (flags & 0x78) {
        lbl_15_bss_14 &= ~0x04000000;
        lbl_15_bss_14 |= 0x40000000;
        fn_1_5370(0, 0);
    } else if (flags & 0x80) {
        lbl_15_bss_14 = flags | 0x04000000;
        fn_1_5370(4, 0);
    } else {
        lbl_15_bss_14 = flags & 0xBBFFFFFF;
        fn_1_5370(0, 0);
    }
    fn_15_4568();
    fn_1_15B610();
    ADXT_Pause(lbl_1_bss_6EAD0->adxt0, 0);
    fn_80067898(0xA91A0000);
    fn_80067898(0xA91A0200);
}
#undef FZGX_SC
#if !FZGX_IN(11)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
f32 winning_clamp(f32 value, f32 low, f32 high);
void fn_15_11DC(void);
static const u32 fzgx_fillt_B_fn_15_11DC_0[1] = {0xFFC800FF};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_15_11DC_0(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_15_11DC_0; }  /* fzgx-allow: S2 filler keep */
__declspec(section ".fzgxpool") static void fzgx_fill_B_fn_15_11DC_1(void) {
    volatile f32 s; volatile f64 d; const char *volatile p;  /* fzgx-allow: S2 filler sinks */
    s = 30.0f;
    d = 0.01;
    s = 2.0f;
    s = 320.0f;
    s = 240.0f;
    s = 20.0f;
    s = 10.0f;
    s = 0.5f;
    s = 3.0f;
    s = 0.04f;
    d = 4503601774854144.0;
}
#undef FZGX_SC
#if !FZGX_IN(12)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_15_1D7C(void) {
    if ((lbl_15_bss_14 & 0x78) == 0) {
        fn_1_4A00(1, 30, (void *)lbl_15_bss_10);
    } else {
        fn_1_4A00(0, 0, (void *)lbl_15_bss_10);
    }
    fn_15_1F28(lbl_15_bss_C, lbl_15_bss_10);
    if (lbl_15_bss_14 & 1) {
        fn_15_FCC();
    }
}
#undef FZGX_SC
#if !FZGX_IN(13)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_15_1DF4(void) {
    s32 skip;
    s32 pressed;

    if (lbl_15_bss_14 & 1) {
        fn_15_11DC();
    }
    if ((((lbl_1_bss_9F8[lbl_1_bss_25E98].unk_8 >> 8) & 1) || ((lbl_1_bss_9F8[lbl_1_bss_25E98].unk_8 >> 12) & 1)) &&
        fn_1_B7C00() == 0 && lbl_15_bss_20 != 0 || lbl_15_bss_22 != 0) {
        fn_15_DD8();
    }
    skip = lbl_1_bss_5138.skip;
    if (skip != 0) {
        pressed = (lbl_1_bss_9F8[lbl_1_bss_25E98].unk_8 >> 8) & 1;
        if (lbl_1_bss_5138.skip != 0 && pressed != 0 &&
            lbl_1_bss_5138.held_frames >= 15 && lbl_1_bss_5138.held_frames <= 120) {
            lbl_1_bss_5138.held_frames = 120;
        }
    }
}
#undef FZGX_SC
#if !FZGX_IN(14)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_15_1EE0(void) {
    fn_15_236C(lbl_15_bss_C, lbl_15_bss_10);
    if (lbl_15_bss_14 & 1) {
        camera_enable_flags();
    }
}
#undef FZGX_SC
#if !FZGX_IN(15)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_15_1F28(uptr arg0, uptr arg1) {
    lbl_15_bss_64 = 0;
    lbl_15_bss_68 = 0;
    lbl_15_bss_6C = 0;
    lbl_15_bss_70 = 0;
    lbl_15_bss_3E = 0;
    fn_1_A0680();
    fn_1_41048();
    lbl_15_bss_74 = arg0;
    lbl_15_bss_78 = arg1;
    fn_15_2AE4();
    if (!(lbl_15_bss_14 & 0x80)) {
        fn_15_2E8C();
    }
    lbl_15_bss_8 = (uptr)fn_1_45D0(lbl_801A6410, fn_1_7BA08(0x20, 0x20, 0x40), "winning.c", 0x647);
    fn_1_435C(arg0);
    fn_1_3F8C("WinningCalc", fn_15_2228, NULL, 5);
    fn_1_435C(arg1);
    fn_1_7BA48((u8 *)lbl_15_bss_8);
    fn_1_3F8C("LightMain", fn_1_7BAF8, (void *)lbl_15_bss_8, 3);
    fn_1_3F8C("mot_light_calc", fn_15_537C, NULL, 5);
    fn_1_3F8C("WinningDisp", fn_15_2274, NULL, 10);
    fn_1_3F8C("mot_light_disp", fn_15_545C, NULL, 11);
    fn_15_3A14();
    {
        Vec3 dir = {0.0f, 0.0f, 200.0f};

        lbl_15_bss_7C = lbl_15_bss_88 = dir;
    }
    lbl_15_bss_94 = -0x2000;
    lbl_15_bss_96 = 0x2000;
    lbl_8006D758();
    mathutil_mtxA_rotate_y(lbl_15_bss_96);
    mathutil_mtxA_rotate_x(lbl_15_bss_94);
    lbl_8006E1B0(&lbl_15_bss_7C, &lbl_15_bss_88);
    fn_80074CF4(0.6f, 0.6f, 0.6f);
    if (lbl_1_bss_6EAD0->adxt0 == NULL) {
        lbl_1_bss_6EAD0->adxt0 = fn_8004CD70(2, lbl_1_bss_6EAD0->work0, sizeof(lbl_1_bss_6EAD0->work0));
    }
    if (lbl_1_bss_6EAD0->adxt1 == NULL) {
        lbl_1_bss_6EAD0->adxt1 = fn_8004CD70(2, lbl_1_bss_6EAD0->work1, sizeof(lbl_1_bss_6EAD0->work1));
    }
    fn_80051E64(lbl_1_bss_6EAD0->adxt1, lbl_1_bss_6EAD0->work2, sizeof(lbl_1_bss_6EAD0->work2));
    fn_1_A1588(lbl_1_bss_6EAD0->adxt0, 0x35);
    ADXT_Pause(lbl_1_bss_6EAD0->adxt0, 1);
    lbl_15_bss_98 = 0;
    fn_8004BF0C(lbl_1_bss_6EAD0->adxt0, -0x50);
    fn_8004BF0C(lbl_1_bss_6EAD0->adxt1, -0x50);
    camera_set_state_flag(1);
    fn_1_5124(arg0, arg1);
    if (!(lbl_15_bss_14 & 1)) {
        fn_1_5370(4, 0);
    }
    fn_1_9A578();
    if (!(lbl_15_bss_14 & 0x80)) {
        fn_15_3B24();
    }
}
#undef FZGX_SC
#if !FZGX_IN(16)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_15_2228(void) {
    if (lbl_15_bss_14 & 0x80000000) {
        fn_15_4124();
    }
    fn_15_2CEC();
    fn_15_3AFC();
    if (lbl_15_bss_21 != 0) {
        fn_15_401C();
    }
}
#undef FZGX_SC
#if !FZGX_IN(17)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
#ifdef VERSION_GFZJ01 /* fn_15_2274: the USA block (no device in it) */
#ifndef __MWERKS__
extern void fn_80007AB4(GXColor);   /* host only: MWCC compiles this arm without the prototype, as before */
#endif
FZGX_SC
void fn_15_2274(void) {
    if (lbl_15_bss_14 & 0x80000000) {
        fn_15_435C();
    }
    switch (lbl_15_bss_70) {
    case 0: {
        GXColor color = {0x00, 0x00, 0x00, 0xFF};
#ifdef __MWERKS__
        fn_80007AB4(&color);
#else
        fn_80007AB4(color);
#endif
        break;
    }
    case 1: {
        GXColor color = {0x40, 0x40, 0x40, 0xFF};
#ifdef __MWERKS__
        fn_80007AB4(&color);
#else
        fn_80007AB4(color);
#endif
        break;
    }
    case 2: {
        GXColor color = {0x40, 0x40, 0x88, 0xFF};
#ifdef __MWERKS__
        fn_80007AB4(&color);
#else
        fn_80007AB4(color);
#endif
        break;
    }
    case 3: {
        GXColor color = {0xAA, 0xAA, 0xAA, 0xFF};
#ifdef __MWERKS__
        fn_80007AB4(&color);
#else
        fn_80007AB4(color);
#endif
        break;
    }
    default: {
        GXColor color = {0xFF, 0x00, 0x00, 0xFF};
#ifdef __MWERKS__
        fn_80007AB4(&color);
#else
        fn_80007AB4(color);
#endif
        break;
    }
    }
    if (lbl_15_bss_21 != 0) {
        fn_15_405C();
    }
    if (lbl_15_bss_14 & 0x80) {
        fn_15_2D74();
    }
}
#else
static const u32 fzgx_fillt_B_fn_15_2274_0[1] = {0x000000FF};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_15_2274_0(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_15_2274_0; }  /* fzgx-allow: S2 filler keep */
__declspec(section ".fzgxpool") static void fzgx_fill_B_fn_15_2274_1(void) {
    volatile f32 s; volatile f64 d; const char *volatile p;  /* fzgx-allow: S2 filler sinks */
    s = 3.003967f;
    s = 3.0083616f;
    s = -3.031672e-13f;
    s = -1.7014636e+38f;
}
#endif
#undef FZGX_SC
#if !FZGX_IN(18)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_15_236C(uptr arg0, uptr arg1) {
    fn_1_469BC();
    ADXT_Stop(lbl_1_bss_6EAD0->adxt0);
    ADXT_Stop(lbl_1_bss_6EAD0->adxt1);
    fn_1_A0AA4();
    fn_15_2CF0();
    if (!(lbl_15_bss_14 & 0x80)) {
        fn_15_38FC();
    }
    fn_15_3B00();
    if (lbl_15_bss_21 != 0) {
        fn_15_4060();
    }
    if (lbl_15_bss_8 != 0) {
        fn_1_46B4(lbl_801A6410, (void *)lbl_15_bss_8, "winning.c", 0x6E8);
        lbl_15_bss_8 = 0;
    }
    fn_1_435C(arg0);
    fn_1_41A8();
    fn_1_435C(arg1);
    fn_1_41A8();
    fn_1_410A0();
    fn_1_6400();
}
#undef FZGX_SC
#if !FZGX_IN(19)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_15_2458(s16 id, s16 slot, s16 index, u32 kind) {
    u32 color;
    WinRob *rob;

    switch ((31 - __cntlzw(lbl_15_bss_2C->entries[index].unk_6)) & 3) {
    case 0:
        color = 0x80000000;
        break;
    case 1:
        color = 0x40000000;
        break;
    case 2:
        color = 0x20000000;
        break;
    case 3:
        color = 0x10000000;
        break;
    default:
        color = 0x80000000;
        break;
    }
    lbl_15_bss_9C[slot] = fn_1_4630(lbl_801A6410, sizeof(WinRob), "winning.c", 0x719);
    rob = lbl_15_bss_9C[slot];
    if (kind == 0x30000000 || kind == 0x30000000) {
        if (lbl_15_bss_14 & 0x80) {
            fn_1_8F45C(rob, id, kind, color);
        } else {
            fn_1_8F198(rob, id, kind, color);
        }
    } else {
        fn_1_8F198(rob, id, kind, color);
    }
    fn_1_934CC(rob, &rob->anim, lbl_15_data_20[index]);
    rob->flags |= 0xC0000000U;
    rob->unk_4C4 = index;
    fn_1_435C(lbl_15_bss_74);
    fn_1_3F8C("RobExec", fn_1_8F62C, rob, 10);
    fn_1_3F8C("set_winner_rank", fn_15_27D4, rob, 11);
    fn_1_435C(lbl_15_bss_78);
    fn_1_3F8C("RobDispClip", fn_1_92530, rob, 10);
}
#undef FZGX_SC
#if !FZGX_IN(20)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_15_2620(WinRob *rob) {
    u32 color;

    switch (rob->unk_88) {
    case 33:
    case 42:
    case 43:
        if (lbl_15_bss_54 != 0 && rob->unk_4C4 == lbl_15_bss_50) {
            rob->unk_8C = 2;
        } else {
            rob->unk_8C = 3;
        }
        break;
    case 21:
    case 41:
        if (lbl_15_bss_54 != 0 && rob->unk_4C4 == lbl_15_bss_50) {
            rob->unk_8C = 2;
        } else {
            rob->unk_8C = 3;
        }
        break;
    default:
        if ((lbl_15_bss_14 & 0x04000000) && !(lbl_15_bss_14 & 0x80)) {
            if (lbl_15_bss_54 != 0 && rob->unk_4C4 == lbl_15_bss_50) {
                rob->unk_8C = 1;
            } else {
                rob->unk_8C = 2;
            }
        } else {
            rob->unk_8C = 1;
        }
        break;
    }
    if (lbl_15_bss_58 != 0) {
        rob->flags &= ~0x20000000;
    } else {
        rob->flags |= 0x20000000;
    }
    switch ((31 - __cntlzw(lbl_15_bss_2C->entries[rob->unk_4C4].unk_6)) & 3) {
    case 0:
        color = 0;
        break;
    case 1:
        color = 1;
        break;
    case 2:
        color = 2;
        break;
    case 3:
        color = 3;
        break;
    default:
        color = 0;
        break;
    }
    if (rob->unk_98 != color) {
        fn_1_8E728(rob, color);
    }
}
#undef FZGX_SC
#if !FZGX_IN(21)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_15_27D4(WinRob *rob) {
    StageInfo *info = lbl_1_data_2A7E0.info;

    switch (rob->unk_4C4) {
    case 0:
        rob->unk_A8 = info->unk_1C;
        break;
    case 1:
        rob->unk_A8 = info->unk_28;
        break;
    case 2:
        rob->unk_A8 = info->unk_34;
        break;
    default:
        rob->unk_A8 = info->unk_34;
        rob->unk_A8.x -= 1.0f;
        rob->unk_A8.y -= 0.5f;
        break;
    }
    if (lbl_15_bss_14 & 0x80) {
        switch (lbl_15_bss_2C->unk_192) {
        case 4:
            switch (rob->unk_4C4) {
            case 0:
                rob->unk_A8.x = 1.0f + info->unk_1C.x;
                rob->unk_A8.y = 0.5f + info->unk_1C.y;
                rob->unk_A8.z = 1.5f + info->unk_1C.z;
                break;
            case 1:
                rob->unk_A8.x = 1.0f + info->unk_28.x;
                rob->unk_A8.y = 0.5f + info->unk_28.y;
                rob->unk_A8.z = 1.5f + info->unk_28.z;
                break;
            case 2:
                rob->unk_A8.x = 1.0f + info->unk_34.x;
                rob->unk_A8.y = 0.5f + info->unk_34.y;
                rob->unk_A8.z = 1.5f + info->unk_34.z;
                break;
            default:
                rob->unk_A8.x = -0.9f + info->unk_34.x;
                rob->unk_A8.y = info->unk_34.y;
                rob->unk_A8.z = 1.5f + info->unk_34.z;
                break;
            }
            break;
        case 3:
            rob->unk_A8.z += 1.5f;
            break;
        case 2:

            switch (rob->unk_4C4) {
            case 0:
                rob->unk_A8.x = 1.0f + info->unk_1C.x;
                rob->unk_A8.y = info->unk_1C.y;
                rob->unk_A8.z = 1.5f + info->unk_1C.z;
                break;
            case 1:
                rob->unk_A8.x = 1.0f + info->unk_34.x;
                rob->unk_A8.y = info->unk_34.y;
                rob->unk_A8.z = 1.5f + info->unk_34.z;
                break;
            }
            info->unk_4C[2]->pos = (Vec3){0.0f, 0.0f, 0.0f};
            break;
        }
        info->unk_4C[rob->unk_4C4]->pos = rob->unk_A8;
    }
    rob->unk_B8 = 1.0f;
    fn_15_2620(rob);
    if (rob->unk_88 == 1) {
        rob->flags |= 0x20000000;
    }
}
#undef FZGX_SC
#if !FZGX_IN(22)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_15_2AE4(void) {
    GameSlotEntry *racers;
    s16 i;
    s16 k;

    lbl_15_bss_58 = 1;
    lbl_15_bss_54 = 1;
    lbl_15_bss_5C = 1;
    lbl_15_bss_4 = 0;
    racers = lbl_15_bss_2C->entries;
    for (i = 0; i < 12; i++) {
        lbl_15_bss_9C[i] = NULL;
    }
    for (i = 0; i < lbl_15_bss_38; i++) {
        s16 c = racers[i].unk_4;

        if (c >= 41) {
            // Wide codes collapse to one representative byte.
#ifdef __MWERKS__
            c = ((WinMachine *)racers[i].unk_0)->unk_81A0;
#else
            c = racers[i].unk_0 != NULL ? ((WinMachine *)racers[i].unk_0)->unk_81A0 : 0;  /* an entrant with a wide code has no record when game.c left it NULL */
#endif
        }
        if (c == 34) {
            lbl_15_bss_4++;
        }
    }
    for (i = 0; i < lbl_15_bss_38; i++) {
        s16 c = racers[i].unk_4;

        if (c >= 41) {
#ifdef __MWERKS__
            c = ((WinMachine *)racers[i].unk_0)->unk_81A0;
#else
            c = racers[i].unk_0 != NULL ? ((WinMachine *)racers[i].unk_0)->unk_81A0 : 0;  /* an entrant with a wide code has no record when game.c left it NULL */
#endif
        }
        switch (fn_1_12CB04(c)) {
        case 2:
            k = lbl_15_bss_38 + i * 2;
            fn_15_2458(c, i, i, 0x30000000);
            fn_15_2458(fn_1_12CCB0(c, 0), k, i, 0x30000000);
            fn_15_2458(fn_1_12CCB0(c, 1), k + 1, i, 0x30000000);
            break;
        case 1:
            k = lbl_15_bss_38 + i * 2;
            fn_15_2458(c, i, i, 0x30000000);
            fn_15_2458(fn_1_12CCB0(c, 0), k, i, 0x30000000);
            break;
        case 0:
            fn_15_2458(c, i, i, 0x60000000);
            break;
        }
    }
}
#undef FZGX_SC
#if !FZGX_IN(23)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_15_2CEC(void) {
}
#undef FZGX_SC
#if !FZGX_IN(24)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_15_2CF0(void) {
    s32 i;

    for (i = 0; i < 12; i++) {
        if (lbl_15_bss_9C[i] != NULL) {
            fn_1_8F494(lbl_15_bss_9C[i]);
            fn_1_46B4(lbl_801A6410, lbl_15_bss_9C[i], "winning.c", 0x8CF);
            lbl_15_bss_9C[i] = NULL;
        }
    }
}
#undef FZGX_SC
#if !FZGX_IN(25)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_15_2D74(void) {
    s16 table[4] = {0, 3, 4, 6};
    Vec3 pos = {0.0f, 1.0f, 0.0f};
    f32 mtx[3][4];
    f32 scale;
    WinRob **robs;
    s16 i;
    u8 *motion;

    scale = fn_1_A71AC();
    robs = lbl_15_bss_9C;
    for (i = 0; i < lbl_15_bss_38; i++) {
        motion = (*robs)->anim.motion->data;
        lbl_8006D7DC(&(*robs)->unk_A8);
        lbl_8006DFC4(motion + 0x214);
        lbl_8006DB74(mtx);
        fn_1_129D9C(mtx, &pos, 0, (void *)FZGX_MMU_ADDR(lbl_1_bss_38458->models[table[lbl_15_bss_2C->unk_194[i]]].model), 0, 0, 1, scale);
        robs++;
    }
}
#undef FZGX_SC
#if !FZGX_IN(26)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_15_2E8C(void) {
    GameSlotEntry *racers;
    s16 c;
    s16 i;
    u8 bonus;
    s16 j;

    lbl_15_bss_CC = lbl_15_bss_CE = 0;
    racers = lbl_15_bss_2C->entries;
    lbl_15_bss_D0 = 0;
    for (i = 0; i < 29; i++) {
        lbl_15_bss_D4[i] = NULL;
    }
    bonus = 0;
    for (i = 0; i < lbl_15_bss_38; i++) {
        switch (racers[i].unk_5) {
        case 19:
            bonus += 3;
            break;
        case 30:
            bonus += 1;
            break;
        case 34:
            if (i == 0) {
                bonus += 6;
            } else {
                bonus += 3;
            }
            break;
        case 40:
            bonus += 1;
            break;
        case 16:
            bonus += 2;
            break;
        }
    }
    lbl_15_bss_14C = 26 - bonus;
    for (j = 0; j < lbl_15_bss_14C; j++) {
        c = racers[j + lbl_15_bss_38].unk_5;
        if (c >= 41) {
#ifdef __MWERKS__
            c = ((WinMachine *)racers[j + lbl_15_bss_38].unk_0)->unk_81A0;
#else
            c = racers[j + lbl_15_bss_38].unk_0 != NULL ? ((WinMachine *)racers[j + lbl_15_bss_38].unk_0)->unk_81A0 : 0;  /* an entrant with a wide code has no record when game.c left it NULL */
#endif
        }
        switch (fn_1_12CB04(c)) {
        case 2:
            lbl_15_bss_D0 = 1;
            fn_1_8E4A4(c, 0x10000000, 0x80000000u);
            fn_1_8E4A4(fn_1_12CCB0(c, 0), 0x10000000, 0x80000000u);
            fn_1_8E4A4(fn_1_12CCB0(c, 1), 0x10000000, 0x80000000u);
            break;
        case 1:
            fn_1_8E4A4(c, 0x10000000, 0x80000000u);
            fn_1_8E4A4(fn_1_12CCB0(c, 0), 0x10000000, 0x80000000u);
            break;
        case 0:
            fn_1_8E4A4(c, 0x10000000, 0x80000000u);
            break;
        }
    }
}
#undef FZGX_SC
#if !FZGX_IN(27)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_15_30E8(void) {
    GameSlotEntry *racers;
    s32 i;
    s16 id;

    racers = lbl_15_bss_2C->entries;
    for (i = 0; i < lbl_15_bss_14C; i++) {
        id = racers[i + lbl_15_bss_38].unk_5;
        if (id >= 41) {
#ifdef __MWERKS__
            id = ((WinMachine *)racers[i + lbl_15_bss_38].unk_0)->unk_81A0;
#else
            id = racers[i + lbl_15_bss_38].unk_0 != NULL ? ((WinMachine *)racers[i + lbl_15_bss_38].unk_0)->unk_81A0 : 0;  /* an entrant with a wide code has no record when game.c left it NULL */
#endif
        }
        fn_15_3368(id);
    }
}
#undef FZGX_SC
#if !FZGX_IN(28)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
void fn_15_3174(WinRob *rob);
__declspec(section ".fzgxpool") static void fzgx_fill_B_fn_15_3174_0(void) {
    volatile f32 s; volatile f64 d; const char *volatile p;  /* fzgx-allow: S2 filler sinks */
    s = -1.5f;
    s = -2.25f;
    s = -2.0f;
    s = 0.2f;
    s = -0.2f;
    s = -2.2f;
    s = 9.0f;
    s = 1.04f;
    s = 1000.0f;
    s = 4.0f;
    s = 5.0f;
    s = -4.0f;
}
#undef FZGX_SC
#if !FZGX_IN(29)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
__declspec(section ".fzgxpool")
static inline void winning_rob_create(s16 id) {
    WinRob *rob;

    lbl_15_bss_D4[lbl_15_bss_CC] = fn_1_4630(lbl_801A6410, sizeof(WinRob), "winning.c", 0x993);
    rob = lbl_15_bss_D4[lbl_15_bss_CC];
    fn_1_8F45C(rob, id, 0x10000000, 0x80000000);
    fn_1_934CC(rob, &rob->anim, "WIN_WAIT");
    rob->flags |= 0xC0000000U;
    rob->unk_4C4 = lbl_15_bss_CE;
    fn_1_435C(lbl_15_bss_74);
    fn_1_3F8C("RobExec", fn_1_8F62C, rob, 10);
    fn_1_3F8C("set_other_rob_pos", fn_15_3174, rob, 11);
    fn_1_435C(lbl_15_bss_78);
    fn_1_3F8C("RobDispClip", fn_1_92530, rob, 10);
}
FZGX_SC
void fn_15_3368(s32 racer) {
    s16 id = racer;

    switch (fn_1_12CB04(id)) {
    case 2:
        winning_rob_create(id);
        lbl_15_bss_CC++;
        winning_rob_create(fn_1_12CCB0(id, 0));
        lbl_15_bss_CC++;
        winning_rob_create(fn_1_12CCB0(id, 1));
        lbl_15_bss_CC++;
        break;
    case 1:
        winning_rob_create(id);
        lbl_15_bss_CC++;
        winning_rob_create(fn_1_12CCB0(id, 0));
        lbl_15_bss_CC++;
        lbl_15_bss_CE++;
        break;
    case 0:
        winning_rob_create(id);
        lbl_15_bss_CC++;
        lbl_15_bss_CE++;
        break;
    }
}
#undef FZGX_SC
#if !FZGX_IN(30)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
#undef WINNING_ROB_CREATE
FZGX_SC
void fn_15_38FC(void) {
    s16 i;

    fn_1_469BC();
    for (i = 0; i < 29; i++) {
        if (lbl_15_bss_D4[i] != NULL) {
            fn_1_8F494(lbl_15_bss_D4[i]);
            fn_1_46B4(lbl_801A6410, lbl_15_bss_D4[i], "winning.c", 0x9DA);
            lbl_15_bss_D4[i] = NULL;
        }
    }
}
#undef FZGX_SC
#if !FZGX_IN(31)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_15_398C(void) {
    WinRob **p;
    WinRob *rob;
    s16 i;

    lbl_15_bss_14 |= 0x04000000;
    p = lbl_15_bss_9C;
    for (i = 0; i < 12; i++) {
        rob = *p;
        if (rob != NULL) {
            rob->flags &= 0x3FFFFFFF;
        }
        p++;
    }
    p = lbl_15_bss_D4;
    for (i = 0; i < 29; i++) {
        rob = *p;
        if (rob != NULL) {
            rob->flags &= 0x3FFFFFFF;
        }
        p++;
    }
}
#undef FZGX_SC
#if !FZGX_IN(32)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_15_3A14(void) {
    fn_1_435C(lbl_15_bss_74);
    fn_1_3F8C("StageCalc", fn_1_789E8, NULL, 21);
    fn_1_3F8C("BackGroundCalc", fn_1_9A5CC, NULL, 23);
    fn_1_435C(lbl_15_bss_78);
    fn_1_3F8C("FogMain", fn_1_7E9C4, NULL, 4);
    fn_1_3F8C("FogOff", fn_1_7EAE8, NULL, 29);
    fn_1_3F8C("StageDisp", fn_1_78EBC, NULL, 7);
    fn_1_3F8C("BackGroundDisp", fn_1_9A7BC, NULL, 10);
    fn_1_7EAE8();
    fn_1_7ACDC(50);
}
#undef FZGX_SC
#if !FZGX_IN(33)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_15_3AFC(void) {
}
#undef FZGX_SC
#if !FZGX_IN(34)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_15_3B00(void) {
    fn_1_79100();
    fn_1_7EAE8();
}
#undef FZGX_SC
#if !FZGX_IN(35)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") void fzgx_pool_prime_suffix(void);
#pragma section code_type ".text"
void fn_15_3B24(void);
#undef FZGX_SC
#if !FZGX_IN(36)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_15_401C(void) {
    if (lbl_15_bss_14 & 0x40000000) {
        fn_1_C6F80(1);
    } else {
        fn_1_C6F80(0);
    }
}
#undef FZGX_SC
#if !FZGX_IN(37)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_15_405C(void) {
}
#undef FZGX_SC
#if !FZGX_IN(38)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_15_4060(void) {
    fn_1_85878();
    fn_1_982C4();
    fn_1_58854();
    fn_1_C47B4();
    fn_1_C6F80(0);
    fn_1_46B4(lbl_801A6410, lbl_15_bss_150, "winning.c", 0xB21);
    fn_1_435C(lbl_15_bss_24);
    fn_1_41A8();
    fn_1_435C(lbl_15_bss_28);
    fn_1_41A8();
    fn_1_46B4(lbl_801A6410, (void *)lbl_15_bss_24, "winning.c", 0xB26);
    fn_1_46B4(lbl_801A6410, (void *)lbl_15_bss_28, "winning.c", 0xB27);
    lbl_15_bss_21 = 0;
}
#undef FZGX_SC
#if !FZGX_IN(39)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
#ifdef VERSION_GFZJ01 /* fn_15_4124: the USA block (no device in it) */
FZGX_SC
void fn_15_4124(void) {
    CameraState *camera;
    s32 dir;
    s32 sel;
    s32 m;
    s32 n;
    s32 last;

    camera = camera_get_state_object();

    if ((lbl_1_bss_D58.unk_10 >> 3) & 1) {
        dir = -1;
    } else if ((lbl_1_bss_D58.unk_10 >> 2) & 1) {
        dir = 1;
    } else {
        dir = 0;
    }

    n = lbl_15_bss_38;
    m = n + 3;
    sel = cursor_move((s32 *)&lbl_15_bss_6C, dir, m);
    if (sel < 0) {
        sel = 0;
    } else {
        last = n - 1;
        if (sel > last) {
            sel = last;
        }
    }
    lbl_15_bss_68 = sel;

    if (((lbl_1_bss_D58.unk_0 >> 11) & 1) == 0) {
        if (lbl_1_bss_D58.unk_10 & 1) {
            dir = -1;
        } else if ((lbl_1_bss_D58.unk_10 >> 1) & 1) {
            dir = 1;
        } else {
            dir = 0;
        }
    } else {
        dir = 0;
    }

    if (dir != 0) {
        switch (lbl_15_bss_6C - lbl_15_bss_38) {
        case 0:
            lbl_15_bss_70 = (lbl_15_bss_70 + dir + 4) % 4;
            break;
        case 1:
            camera->unk_1C += dir;
            if (camera->unk_1C > 55.0f) {
                camera->unk_1C = 55.0f;
            }
            if (camera->unk_1C < 30.0f) {
                camera->unk_1C = 30.0f;
            }
            break;
        case 2:
            lbl_15_bss_98 += dir;
            switch (lbl_15_bss_98 % 3) {
            case 0:
                fn_1_A1588(lbl_1_bss_6EAD0->adxt0, 0x11);
                break;
            case 1:
                fn_1_A1588(lbl_1_bss_6EAD0->adxt0, 0x35);
                break;
            default:
                fn_1_A1588(lbl_1_bss_6EAD0->adxt0, 0x42);
                break;
            }
            break;
        }
    }
}
#else
FZGX_SC
void fn_15_4124(void) {
    CameraState *camera;
    s32 dir;
    s32 sel;
    s32 m;
    s32 n;
    s32 last;

    camera = camera_get_state_object();

    if ((lbl_1_bss_D58.unk_10 >> 3) & 1) {
        dir = -1;
    } else if ((lbl_1_bss_D58.unk_10 >> 2) & 1) {
        dir = 1;
    } else {
        dir = 0;
    }

    n = lbl_15_bss_38;
    m = n + 3;
    sel = cursor_move((s32 *)&lbl_15_bss_6C, dir, m);
    if (sel < 0) {
        sel = 0;
    } else {
        last = n - 1;
        if (sel > last) {
            sel = last;
        }
    }
    lbl_15_bss_68 = sel;

    if (((lbl_1_bss_D58.unk_0 >> 11) & 1) == 0) {
        if (lbl_1_bss_D58.unk_10 & 1) {
            dir = -1;
        } else if ((lbl_1_bss_D58.unk_10 >> 1) & 1) {
            dir = 1;
        } else {
            dir = 0;
        }
    } else {
        dir = 0;
    }

    if (dir != 0) {
        switch (lbl_15_bss_6C - lbl_15_bss_38) {
        case 0:
            lbl_15_bss_70 = (lbl_15_bss_70 + dir + 4) % 4;
            break;
        case 1:
            camera->unk_1C += dir;
            if (camera->unk_1C > 55.0f) {
                camera->unk_1C = 55.0f;
            }
            if (camera->unk_1C < 30.0f) {
                camera->unk_1C = 30.0f;
            }
            break;
        case 2:
            lbl_15_bss_98 += dir;
            switch (lbl_15_bss_98 % 3) {
            case 0:
                fn_1_A1588(lbl_1_bss_6EAD0->adxt0, 0x11);
                break;
            case 1:
                fn_1_A1588(lbl_1_bss_6EAD0->adxt0, 0x35);
                break;
            default:
                fn_1_A1588(lbl_1_bss_6EAD0->adxt0, 0x42);
                break;
            }
            break;
        }
    }
}
#endif
#undef FZGX_SC
#if !FZGX_IN(40)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
static const u32 fzgx_fillt_B_fn_15_435C_0[3] = {0x00FF00FF,0x808080FF,0xFFFFFFFF};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_15_435C_0(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_15_435C_0; }  /* fzgx-allow: S2 filler keep */
__declspec(section ".fzgxpool") static void fzgx_fill_B_fn_15_435C_1(void) {
    volatile f32 s; volatile f64 d; const char *volatile p;  /* fzgx-allow: S2 filler sinks */
    s = 40.0f;
    s = 2.3509886e-38f;
}
static const u32 fzgx_fillt_B_fn_15_435C_2[1] = {0xFFFFFFFF};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_15_435C_2(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_15_435C_2; }  /* fzgx-allow: S2 filler keep */
__declspec(section ".fzgxpool") static void fzgx_fill_B_fn_15_435C_3(void) {
    volatile f32 s; volatile f64 d; const char *volatile p;  /* fzgx-allow: S2 filler sinks */
    s = 540.0f;
    s = 60.0f;
    s = 234.0f;
    s = 11.0f;
    s = 142.0f;
    s = 296.0f;
    s = 324.0f;
    s = 0.8f;
    s = 940.0f;
    s = 103.0f;
    s = 1.44f;
    s = 160.0f;
    s = 211.0f;
    s = 0.84f;
    s = 141.0f;
    s = 180.0f;
    s = 27.0f;
    s = 224.0f;
    s = 117.0f;
    s = 23.0f;
    s = 1.3f;
    d = 320.0;
    s = 250.0f;
    s = 1.56f;
    s = 0.4f;
}
#undef FZGX_SC
#if !FZGX_IN(41)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_15_4568(void) {
    lbl_15_bss_154 = 0;
}
#undef FZGX_SC
#if !FZGX_IN(42)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
__declspec(section ".fzgxpool") static void fzgx_fill_N_lbl_15_data_36C_0(void) {
    volatile f32 s; volatile f64 d; const char *volatile p;  /* fzgx-allow: S2 filler sinks */
    p = "Burner";
    p = "BurnerDisp";
    p = "EnemyTotalControlMain";
    p = "%1d\210\312 : %s(%s) \n";
    p = "\224w\214i \201F %s \n";
    p = "\203p\201[\203X: %5.2f\n";
    p = "BGM: \201\364\225\\\217\262AC";
    p = "BGM: \201\364\225\\\217\262GC \203E\203C\203j\203\223\203O\203\211\203\223";
    p = "BGM: \201\364\203t\203@\203\213\203R\203\223\202\314\203e\201[\203}\201iAC\203G\203\223\203f\203B\203\223\203O\201j";
    p = "DUMMY\n";
}
ResultRow lbl_15_data_36C[6][7] = {
    {
        {0x006400C8, {0.1f, 0.07f, 0.0f, 700.0f, 0.0f, -1, "MUTECITY", ""}},
        {0xFFFFFFFF, {0.09f, 0.08f, 0.0f, 700.0f, 60.0f, -1, "RANK", "1"}},
        {0xFFFFFFFF, {0.08f, 0.09f, 0.0f, 700.0f, 90.0f, -1, "TIME", "01'59\"980"}},
        {0xFFFFFFFF, {0.075f, 0.1f, 0.0f, 700.0f, 120.0f, -1, "BEST LAP", "00'12\"882"}},
        {0xFFFFFFFF, {0.07f, 0.11f, 0.0f, 700.0f, 150.0f, -1, "MAX SPEED", "1024"}},
        {0xFFFFFFFF, {0.065f, 0.13f, 0.0f, 700.0f, 180.0f, -1, "POINTS", "98"}},
        {0xFFFFFFFF, {0.06f, 0.16f, 0.0f, 700.0f, 210.0f, -1, "ATTACK", "NONE"}},
    },
    {
        {0x006400C8, {0.1f, 0.07f, 0.0f, 700.0f, 0.0f, -1, "MUTECITY", ""}},
        {0xFFFFFFFF, {0.09f, 0.08f, 0.0f, 700.0f, 60.0f, -1, "RANK", "1"}},
        {0xFFFFFFFF, {0.08f, 0.09f, 0.0f, 700.0f, 90.0f, -1, "TIME", "01'59\"980"}},
        {0xFFFFFFFF, {0.075f, 0.1f, 0.0f, 700.0f, 120.0f, -1, "BEST LAP", "00'12\"882"}},
        {0xFFFFFFFF, {0.07f, 0.11f, 0.0f, 700.0f, 150.0f, -1, "MAX SPEED", "1024"}},
        {0xFFFFFFFF, {0.065f, 0.13f, 0.0f, 700.0f, 180.0f, -1, "POINTS", "98"}},
        {0xFFFFFFFF, {0.06f, 0.16f, 0.0f, 700.0f, 210.0f, -1, "ATTACK", "NONE"}},
    },
    {
        {0x006400C8, {0.1f, 0.07f, 0.0f, 700.0f, 0.0f, -1, "MUTECITY", ""}},
        {0xFFFFFFFF, {0.09f, 0.08f, 0.0f, 700.0f, 60.0f, -1, "RANK", "1"}},
        {0xFFFFFFFF, {0.08f, 0.09f, 0.0f, 700.0f, 90.0f, -1, "TIME", "01'59\"980"}},
        {0xFFFFFFFF, {0.075f, 0.1f, 0.0f, 700.0f, 120.0f, -1, "BEST LAP", "00'12\"882"}},
        {0xFFFFFFFF, {0.07f, 0.11f, 0.0f, 700.0f, 150.0f, -1, "MAX SPEED", "1024"}},
        {0xFFFFFFFF, {0.065f, 0.13f, 0.0f, 700.0f, 180.0f, -1, "POINTS", "98"}},
        {0xFFFFFFFF, {0.06f, 0.16f, 0.0f, 700.0f, 210.0f, -1, "ATTACK", "NONE"}},
    },
    {
        {0x006400C8, {0.1f, 0.07f, 0.0f, 700.0f, 0.0f, -1, "MUTECITY", ""}},
        {0xFFFFFFFF, {0.09f, 0.08f, 0.0f, 700.0f, 60.0f, -1, "RANK", "1"}},
        {0xFFFFFFFF, {0.08f, 0.09f, 0.0f, 700.0f, 90.0f, -1, "TIME", "01'59\"980"}},
        {0xFFFFFFFF, {0.075f, 0.1f, 0.0f, 700.0f, 120.0f, -1, "BEST LAP", "00'12\"882"}},
        {0xFFFFFFFF, {0.07f, 0.11f, 0.0f, 700.0f, 150.0f, -1, "MAX SPEED", "1024"}},
        {0xFFFFFFFF, {0.065f, 0.13f, 0.0f, 700.0f, 180.0f, -1, "POINTS", "98"}},
        {0xFFFFFFFF, {0.06f, 0.16f, 0.0f, 700.0f, 210.0f, -1, "ATTACK", "NONE"}},
    },
    {
        {0x006400C8, {0.1f, 0.07f, 0.0f, 700.0f, 0.0f, -1, "MUTECITY", ""}},
        {0xFFFFFFFF, {0.09f, 0.08f, 0.0f, 700.0f, 60.0f, -1, "RANK", "1"}},
        {0xFFFFFFFF, {0.08f, 0.09f, 0.0f, 700.0f, 90.0f, -1, "TIME", "01'59\"980"}},
        {0xFFFFFFFF, {0.075f, 0.1f, 0.0f, 700.0f, 120.0f, -1, "BEST LAP", "00'12\"882"}},
        {0xFFFFFFFF, {0.07f, 0.11f, 0.0f, 700.0f, 150.0f, -1, "MAX SPEED", "1024"}},
        {0xFFFFFFFF, {0.065f, 0.13f, 0.0f, 700.0f, 180.0f, -1, "POINTS", "98"}},
        {0xFFFFFFFF, {0.06f, 0.16f, 0.0f, 700.0f, 210.0f, -1, "ATTACK", "NONE"}},
    },
    {
        {0x006400C8, {0.1f, 0.07f, 0.0f, 700.0f, 0.0f, -1, "MUTECITY", ""}},
        {0xFFFFFFFF, {0.09f, 0.08f, 0.0f, 700.0f, 60.0f, -1, "RANK", "1"}},
        {0xFFFFFFFF, {0.08f, 0.09f, 0.0f, 700.0f, 90.0f, -1, "TIME", "01'59\"980"}},
        {0xFFFFFFFF, {0.075f, 0.1f, 0.0f, 700.0f, 120.0f, -1, "BEST LAP", "00'12\"882"}},
        {0xFFFFFFFF, {0.07f, 0.11f, 0.0f, 700.0f, 150.0f, -1, "MAX SPEED", "1024"}},
        {0xFFFFFFFF, {0.065f, 0.13f, 0.0f, 700.0f, 180.0f, -1, "POINTS", "98"}},
        {0xFFFFFFFF, {0.06f, 0.16f, 0.0f, 700.0f, 210.0f, -1, "ATTACK", "NONE"}},
    },
};
ResultRow lbl_15_data_132C[6][4] = {
    {
        {0x006400C8, {0.1f, 0.07f, 0.0f, 700.0f, 0.0f, -1, "RUBY CUP", ""}},
        {0xFFFFFFFF, {0.09f, 0.08f, 0.0f, 700.0f, 60.0f, -1, "TOTAL RANK", "1"}},
        {0xFFFFFFFF, {0.08f, 0.09f, 0.0f, 700.0f, 90.0f, -1, "TOTAL POINTS", "230"}},
        {0xFFFFFFFF, {0.06f, 0.16f, 0.0f, 700.0f, 120.0f, -1, "TOTAL ATTACK", "NONE"}},
    },
    {
        {0x006400C8, {0.1f, 0.07f, 0.0f, 700.0f, 0.0f, -1, "RUBY CUP", ""}},
        {0xFFFFFFFF, {0.09f, 0.08f, 0.0f, 700.0f, 60.0f, -1, "TOTAL RANK", "1"}},
        {0xFFFFFFFF, {0.08f, 0.09f, 0.0f, 700.0f, 90.0f, -1, "TOTAL POINTS", "230"}},
        {0xFFFFFFFF, {0.06f, 0.16f, 0.0f, 700.0f, 120.0f, -1, "TOTAL ATTACK", "NONE"}},
    },
    {
        {0x006400C8, {0.1f, 0.07f, 0.0f, 700.0f, 0.0f, -1, "RUBY CUP", ""}},
        {0xFFFFFFFF, {0.09f, 0.08f, 0.0f, 700.0f, 60.0f, -1, "TOTAL RANK", "1"}},
        {0xFFFFFFFF, {0.08f, 0.09f, 0.0f, 700.0f, 90.0f, -1, "TOTAL POINTS", "230"}},
        {0xFFFFFFFF, {0.06f, 0.16f, 0.0f, 700.0f, 120.0f, -1, "TOTAL ATTACK", "NONE"}},
    },
    {
        {0x006400C8, {0.1f, 0.07f, 0.0f, 700.0f, 0.0f, -1, "RUBY CUP", ""}},
        {0xFFFFFFFF, {0.09f, 0.08f, 0.0f, 700.0f, 60.0f, -1, "TOTAL RANK", "1"}},
        {0xFFFFFFFF, {0.08f, 0.09f, 0.0f, 700.0f, 90.0f, -1, "TOTAL POINTS", "230"}},
        {0xFFFFFFFF, {0.06f, 0.16f, 0.0f, 700.0f, 120.0f, -1, "TOTAL ATTACK", "NONE"}},
    },
    {
        {0x006400C8, {0.1f, 0.07f, 0.0f, 700.0f, 0.0f, -1, "RUBY CUP", ""}},
        {0xFFFFFFFF, {0.09f, 0.08f, 0.0f, 700.0f, 60.0f, -1, "TOTAL RANK", "1"}},
        {0xFFFFFFFF, {0.08f, 0.09f, 0.0f, 700.0f, 90.0f, -1, "TOTAL POINTS", "230"}},
        {0xFFFFFFFF, {0.06f, 0.16f, 0.0f, 700.0f, 120.0f, -1, "TOTAL ATTACK", "NONE"}},
    },
    {
        {0x006400C8, {0.1f, 0.07f, 0.0f, 700.0f, 0.0f, -1, "RUBY CUP", ""}},
        {0xFFFFFFFF, {0.09f, 0.08f, 0.0f, 700.0f, 60.0f, -1, "TOTAL RANK", "1"}},
        {0xFFFFFFFF, {0.08f, 0.09f, 0.0f, 700.0f, 90.0f, -1, "TOTAL POINTS", "230"}},
        {0xFFFFFFFF, {0.06f, 0.16f, 0.0f, 700.0f, 120.0f, -1, "TOTAL ATTACK", "NONE"}},
    },
};
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
extern char *lbl_15_data_1C80[6][6];
extern char *lbl_15_data_1D50[6][4];
extern char *lbl_15_data_1DB4[6];
extern char *lbl_15_data_1DD4[6];
extern s16 lbl_15_data_1DEC[6];
extern char *lbl_15_data_1E6C[6];
extern char *lbl_15_data_1ECC[6];
#else
char *lbl_15_data_1C80[6][6] = {
    {"ALL CUP", "RUBY CUP", "SAPPHIRE CUP", "EMERALD CUP", "DIAMOND CUP", "AX CUP"},
    {"GER", "GER", "GER", "GER", "GER", NULL},
    {"FRA", "FRA", "FRA", "FRA", "FRA", NULL},
    {"SPA", "SPA", "SPA", "SPA", "SPA", NULL},
    {"ITA", "ITA", "ITA", "ITA", "ITA", NULL},
    {"ALL CUP", "RUBY CUP", "SAPPHIRE CUP", "EMERALD CUP", "DIAMOND CUP", "AX CUP"},
};
char *lbl_15_data_1D50[6][4] = {
    {"NOVICE CLASS", "STANDARD CLASS", "EXPERT CLASS", "MASTER CLASS"},
    {"GER", "GER", "GER", "GER"},
    {"FRA", "FRA", "FRA", "FRA"},
    {"SPA", "SPA", "SPA", "SPA"},
    {"ITA", "ITA", "ITA", "ITA"},
    {"NOVICE CLASS", "STANDARD CLASS", "EXPERT CLASS", "MASTER CLASS"},
};
char *lbl_15_data_1DB4[6] = {"PTS", "PTS", "PTS", "PTS", "PTS", "PTS"};
char *lbl_15_data_1DD4[6] = {"KM/H", "KM/H", "KM/H", "KM/H", "KM/H", "KM/H"};
s16 lbl_15_data_1DEC[6] = {700, 1100, 1500, 1900, 2300, 2700};
char *lbl_15_data_1E6C[6] = {"CONGRATULATIONS!!", "CONGRATULATIONS!!(GER)", "CONGRATULATIONS!!(FRA)", "CONGRATULATIONS!!(SPA)", "CONGRATULATIONS!!(ITA)", "CONGRATULATIONS!!"};
char *lbl_15_data_1ECC[6] = {"YOU GOT", "YOU GOT(GER)", "YOU GOT(FRA)", "YOU GOT(SPA)", "YOU GOT(ITA)", "YOU GOT"}; /* Keep phase-local coordinate homes; the scan, easing and clamp inputs are separate locals. */
#endif
__declspec(section ".fzgxpool") static void fzgx_fill_B_fn_15_4578_0(void) {
    volatile f32 s; volatile f64 d; const char *volatile p;  /* fzgx-allow: S2 filler sinks */
    p = "F-ZERO GRAND PRIX\n";
    p = "%s\n";
    p = "%s";
    p = "%d";
    p = "%02d'%02d\"%03d";
    p = " : %s";
    p = " %s";
}
static u32 fzgx_fillt_B_fn_15_4578_1[20] = {0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_15_4578_1(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_15_4578_1; }  /* fzgx-allow: S2 filler keep */
#undef FZGX_SC
#if !FZGX_IN(43)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_15_537C(void) {
    static const GXColor color = {0xFF, 0xFF, 0xFF, 0xFF};

    fn_1_7BCCC(&lbl_15_bss_88);
    fn_80035680(&lbl_15_bss_3F8, lbl_15_bss_88.x, lbl_15_bss_88.y, lbl_15_bss_88.z);
    fn_80035690(&lbl_15_bss_3F8, lbl_15_bss_88.x, lbl_15_bss_88.y, lbl_15_bss_88.z);
    fn_80035420(&lbl_15_bss_3F8, 0.0f, 0);
    fn_800356AC(&lbl_15_bss_3F8, color);
    GXInitLightDistAttn(&lbl_15_bss_3F8, 0.0f, 0.0f, 0);
    fn_1_7BB80(&lbl_15_bss_3F8, 1);
    fn_1_7BD6C(1);
}
#undef FZGX_SC
#if !FZGX_IN(44)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_15_545C(void) {
}
#undef FZGX_SC
#if !FZGX_IN(45)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
const Vec3 lbl_15_rodata_1A0[2] = {
    {0.0f, 1.7f, 0.0f},
    {0.0f, 1.2f, 0.0f},
};
const f32 lbl_15_rodata_1B8 = 6.0f;
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
extern void fn_1_49644(void);
/* PAL .data 0x28F4: what follows the class name, per language */
static char *const winning_pal_class_suffix[6] = {" CLASS!", "-KLASSE\nFREIGESCHALTET!", "!", "!", "!", " CLASS!"};
#endif
FZGX_SC
void fn_15_5460(f32 alpha) {
    FontDrawPacket packet;
    f32 offset;

    if (lbl_15_bss_35) {
        offset = -22.0f;
    } else {
        offset = 0.0f;
    }
    fn_1_520A0();
    fn_1_52070(320);
    packet = lbl_1_rodata_26F8;
    packet.image = 0xA105;
    packet.x = 320.0f;
    packet.y = 238.0f + offset;
    packet.z = 3.0f;
    packet.scale_x = 1.0f;
    packet.scale_y = 1.0f;
    packet.alpha = alpha;
    packet.flags = 10;
    fn_1_4F734(&packet);
    fn_1_141360(4, packet.x, packet.y, 2, 1.0f, alpha);
    fn_1_520CC();
    fn_1_49410();
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
    fn_1_4962C(); /* PAL fn_15_5470 */
#endif
    fn_1_494DC(6);
    fn_1_495B0(0xC0000000U);
    fn_1_495C8(1);
    fn_1_49590(0.5f);
    fn_1_4955C(1.4f, 1.4f);
    fn_1_496FC(320.0f, 146.0f + offset);
    fn_1_495A0(alpha);
    fn_1_4AE0C("%s", lbl_15_data_1E6C[lbl_801A66B4]);
    offset = 303.0f + offset;
    fn_1_496FC(320.0f, offset);
    fn_1_4955C(1.2f, 1.2f);
    fn_1_4AE0C("%s", lbl_15_data_1ECC[lbl_801A66B4]);
    fn_1_496FC(320.0f, offset);
    fn_1_4955C(1.2f, 1.2f);
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
    /* PAL prints the class line first, then the cup; language 3 (Spanish) opens with the inverted marks */
    if (lbl_15_bss_35) {
        fn_1_496FC(320.0f, lbl_801A66B4 == 1 ? 285.0f : 308.0f);
        fn_1_4955C(1.5f, 1.5f);
        fn_1_4AE0C("%s%s", lbl_15_data_1D50[lbl_801A66B4][3], winning_pal_class_suffix[lbl_801A66B4]);
        fn_1_496FC(320.0f, 340.0f);
        fn_1_4955C(1.5f, 1.5f);
        fn_1_4AE0C(lbl_801A66B4 == 3 ? "\241\241%s!!\n" : "%s!!\n", lbl_15_data_1C80[lbl_801A66B4][4]);
    } else {
        fn_1_496FC(320.0f, 330.0f);
        fn_1_4955C(1.5f, 1.5f);
        fn_1_4AE0C(lbl_801A66B4 == 3 ? "\241\241%s!!\n" : "%s!!\n", lbl_15_data_1C80[lbl_801A66B4][4]);
    }
    fn_1_49644();
#else
    if (lbl_15_bss_35) {
        fn_1_496FC(320.0f, 308.0f);
        fn_1_4955C(1.5f, 1.5f);
        fn_1_4AE0C("%s!!\n", lbl_15_data_1C80[lbl_801A66B4][4]);
        fn_1_496FC(320.0f, 340.0f);
        fn_1_4955C(1.5f, 1.5f);
        fn_1_4AE0C("%s!!", lbl_15_data_1D50[lbl_801A66B4][3]);
    } else {
        fn_1_496FC(320.0f, 330.0f);
        fn_1_4955C(1.5f, 1.5f);
        fn_1_4AE0C("%s!!\n", lbl_15_data_1C80[lbl_801A66B4][4]);
    }
#endif
}
#undef FZGX_SC
#if !FZGX_IN(46)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_15_5730(f32 alpha) {
    fn_1_49410();
    fn_1_494DC(6);
    fn_1_495B0(0xC0000000U);
    fn_1_495C8(1);
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
    fn_1_4962C(); /* PAL fn_15_57B0 */
#endif
    fn_1_49590(0.5f);
    fn_1_4955C(1.4f, 1.4f);
    fn_1_496FC(320.0f, 185.0f);
    fn_1_495A0(alpha);
    fn_1_4AE0C("%s", lbl_15_data_1E6C[lbl_801A66B4]);
    fn_1_496FC(320.0f, 242.0f);
    fn_1_4955C(1.2f, 1.2f);
    fn_1_4AE0C("%s", lbl_15_data_1ECC[lbl_801A66B4]);
    fn_1_496FC(320.0f, 270.0f);
    fn_1_4955C(1.5f, 1.5f);
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
    fn_1_4AE0C("%s%s", lbl_15_data_1D50[lbl_801A66B4][3], winning_pal_class_suffix[lbl_801A66B4]);
    fn_1_49644();
#else
    fn_1_4AE0C("%s!!", lbl_15_data_1D50[lbl_801A66B4][3]);
#endif
}
#undef FZGX_SC
#if !FZGX_IN(47)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
s32 fn_15_5864(void) {
    return (lbl_1_bss_960 == 14) ? lbl_15_bss_4 : 0;
}

/* fzgx:begin _prolog */
/* fzgx:end _prolog */

/* fzgx:begin _epilog */
/* fzgx:end _epilog */

/* fzgx:begin fn_15_1F4 */
/* fzgx:end fn_15_1F4 */

/* fzgx:begin fn_15_260 */
/* fzgx:end fn_15_260 */

/* fzgx:begin fn_15_350 */
/* fzgx:end fn_15_350 */

/* fzgx:begin fn_15_3AC */
/* fzgx:end fn_15_3AC */

/* fzgx:begin fn_15_644 */
/* fzgx:end fn_15_644 */

/* fzgx:begin fn_15_B8C */
/* fzgx:end fn_15_B8C */

/* fzgx:begin fn_15_B90 */
/* fzgx:end fn_15_B90 */

/* fzgx:begin fn_15_DD8 */
/* fzgx:end fn_15_DD8 */

/* fzgx:begin fn_15_FCC */
/* fzgx:end fn_15_FCC */

/* fzgx:begin fn_15_11DC */
/* fzgx:end fn_15_11DC */

/* fzgx:begin fn_15_1D7C */
/* fzgx:end fn_15_1D7C */

/* fzgx:begin fn_15_1DF4 */
/* fzgx:end fn_15_1DF4 */

/* fzgx:begin fn_15_1EE0 */
/* fzgx:end fn_15_1EE0 */

/* fzgx:begin fn_15_1F28 */
/* fzgx:end fn_15_1F28 */

/* fzgx:begin fn_15_2228 */
/* fzgx:end fn_15_2228 */

/* fzgx:begin fn_15_2274 */
/* fzgx:end fn_15_2274 */

/* fzgx:begin fn_15_236C */
/* fzgx:end fn_15_236C */

/* fzgx:begin fn_15_2458 */
/* fzgx:end fn_15_2458 */

/* fzgx:begin fn_15_2620 */
/* fzgx:end fn_15_2620 */

/* fzgx:begin fn_15_27D4 */
/* fzgx:end fn_15_27D4 */

/* fzgx:begin fn_15_2AE4 */
/* fzgx:end fn_15_2AE4 */

/* fzgx:begin fn_15_2CEC */
/* fzgx:end fn_15_2CEC */

/* fzgx:begin fn_15_2CF0 */
/* fzgx:end fn_15_2CF0 */

/* fzgx:begin fn_15_2D74 */
/* fzgx:end fn_15_2D74 */

/* fzgx:begin fn_15_2E8C */
/* fzgx:end fn_15_2E8C */

/* fzgx:begin fn_15_30E8 */
/* fzgx:end fn_15_30E8 */

/* fzgx:begin fn_15_3174 */
/* fzgx:end fn_15_3174 */

/* fzgx:begin fn_15_3368 */
/* fzgx:end fn_15_3368 */

/* fzgx:begin fn_15_38FC */
/* fzgx:end fn_15_38FC */

/* fzgx:begin fn_15_398C */
/* fzgx:end fn_15_398C */

/* fzgx:begin fn_15_3A14 */
/* fzgx:end fn_15_3A14 */

/* fzgx:begin fn_15_3AFC */
/* fzgx:end fn_15_3AFC */

/* fzgx:begin fn_15_3B00 */
/* fzgx:end fn_15_3B00 */

/* fzgx:begin fn_15_3B24 */
/* fzgx:end fn_15_3B24 */

/* fzgx:begin fn_15_401C */
/* fzgx:end fn_15_401C */

/* fzgx:begin fn_15_405C */
/* fzgx:end fn_15_405C */

/* fzgx:begin fn_15_4060 */
/* fzgx:end fn_15_4060 */

/* fzgx:begin fn_15_4124 */
/* fzgx:end fn_15_4124 */

/* fzgx:begin fn_15_435C */
/* fzgx:end fn_15_435C */

/* fzgx:begin fn_15_4568 */
/* fzgx:end fn_15_4568 */

/* fzgx:begin fn_15_4578 */
/* fzgx:end fn_15_4578 */

/* fzgx:begin fn_15_537C */
/* fzgx:end fn_15_537C */

/* fzgx:begin fn_15_545C */
/* fzgx:end fn_15_545C */

/* fzgx:begin fn_15_5460 */
/* fzgx:end fn_15_5460 */

/* fzgx:begin fn_15_5730 */
/* fzgx:end fn_15_5730 */

/* fzgx:begin fn_15_5864 */
/* fzgx:end fn_15_5864 */
