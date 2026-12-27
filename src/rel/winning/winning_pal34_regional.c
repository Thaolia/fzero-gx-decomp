/* PAL (GFZP01) code-only regional fragments of rel/winning/winning.c: the USA blocks of the functions whose PAL retail code is the same; file-scope data
   definitions are extern declarations (the data stays the retail one), symbol names are PAL's. USA does not build this file. */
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

extern char *lbl_15_data_20[4];
extern char *lbl_15_data_50[4];
extern WinningScene lbl_15_data_70[2];
extern WinningTimeline lbl_15_data_90;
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
void _prolog(void);
void _epilog(void);
extern const GXColor lbl_15_rodata_4[3];
void fn_15_1F4(void);
void fn_15_260(void);
void fn_15_350(void);
void fn_15_3AC(void);
static inline s32 cursor_move(s32 *cursor, s32 dir, s32 count) {
    *cursor = (*cursor + dir + count) % count;
    return *cursor;
}
void fn_15_644(void);
void fn_15_B8C(void);
void fn_15_B90(void);
void fn_15_DD8(void);
void fn_15_FCC(void);
static inline f32 winning_clamp(f32 value, f32 low, f32 high) {
    if (value < low) {
        return low;
    } else if (value > high) {
        return high;
    } else {
        return value;
    }
}
void fn_15_11DC(void);
void fn_15_1D7C(void);
void fn_15_1DF4(void);
void fn_15_1EE0(void);
void fn_15_1F28(uptr arg0, uptr arg1);
void fn_15_2228(void);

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
void fn_15_3368(s32 racer);
#undef WINNING_ROB_CREATE
void fn_15_38FC(void);
void fn_15_398C(void);
void fn_15_3A14(void);
void fn_15_3AFC(void);
void fn_15_3B00(void);
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") void fzgx_pool_prime_suffix(void);
#pragma section code_type ".text"
void fn_15_3B24(void);
void fn_15_401C(void);
void fn_15_405C(void);
void fn_15_4060(void);
void fn_15_4124(void);

void fn_15_4568(void);
extern ResultRow lbl_15_data_36C[6][7];
extern ResultRow lbl_15_data_132C[6][4];
extern char *lbl_15_data_1C80[6][6];
extern char *lbl_15_data_1D50[6][4];
extern char *lbl_15_data_1DB4[6];
extern char *lbl_15_data_1DD4[6];
extern s16 lbl_15_data_1DEC[6];
extern char *lbl_15_data_1E6C[6];
extern char *lbl_15_data_1ECC[6]; /* Keep phase-local coordinate homes; the scan, easing and clamp inputs are separate locals. */
void fn_15_537C(void);
void fn_15_545C(void);
extern const Vec3 lbl_15_rodata_1A0[2];
extern const f32 lbl_15_rodata_1B8;
void fn_15_5460(f32 alpha);
void fn_15_5730(f32 alpha);
s32 fn_15_5864(void);

/* fzgx:begin _epilog */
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
/* fzgx:end _epilog */

/* fzgx:begin fn_15_1F4 */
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
/* fzgx:end fn_15_1F4 */

/* fzgx:begin fn_15_B8C */
void fn_15_B8C(void) {
}
/* fzgx:end fn_15_B8C */

/* fzgx:begin fn_15_2228 */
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
/* fzgx:end fn_15_2228 */

/* fzgx:begin fn_15_2CEC */
void fn_15_2CEC(void) {
}
/* fzgx:end fn_15_2CEC */

/* fzgx:begin fn_15_2CF0 */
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
/* fzgx:end fn_15_2CF0 */

/* fzgx:begin fn_15_38FC */
#undef WINNING_ROB_CREATE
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
/* fzgx:end fn_15_38FC */

/* fzgx:begin fn_15_3AFC */
void fn_15_3AFC(void) {
}
/* fzgx:end fn_15_3AFC */

/* fzgx:begin fn_15_3B00 */
void fn_15_3B00(void) {
    fn_1_79100();
    fn_1_7EAE8();
}
/* fzgx:end fn_15_3B00 */

/* fzgx:begin fn_15_401C */
void fn_15_401C(void) {
    if (lbl_15_bss_14 & 0x40000000) {
        fn_1_C6F80(1);
    } else {
        fn_1_C6F80(0);
    }
}
/* fzgx:end fn_15_401C */

/* fzgx:begin fn_15_405C */
void fn_15_405C(void) {
}
/* fzgx:end fn_15_405C */

/* fzgx:begin fn_15_4568 */
void fn_15_4568(void) {
    lbl_15_bss_154 = 0;
}
/* fzgx:end fn_15_4568 */

/* fzgx:begin fn_15_537C */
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
/* fzgx:end fn_15_537C */

/* fzgx:begin fn_15_545C */
void fn_15_545C(void) {
}
/* fzgx:end fn_15_545C */

/* fzgx:begin fn_15_5864 */
s32 fn_15_5864(void) {
    return (lbl_1_bss_960 == 14) ? lbl_15_bss_4 : 0;
}
/* fzgx:end fn_15_5864 */
