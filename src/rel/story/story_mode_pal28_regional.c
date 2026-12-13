/* PAL (GFZP01) code-only regional fragments of rel/story/story_mode.c: the USA blocks of the functions whose PAL retail code is the same; file-scope data
   definitions are extern declarations (the data stays the retail one), symbol names are PAL's. USA does not build this file. */
#include "types.h"
#include "mmu_addr.h"
#include "fzgx_layout.h"
#include "rel/main_rel/task_pool.h"
#include "layout_check.h"
#include "game/main_rel/car_progress.h"
#include "font.h"
#include "rel/main_rel/game_mode.h"
/* one scenario trigger: type 0..3 are conditions, 4 is an action, 5 ends the list */
typedef struct StoryTrigger {
    u16 type;
    u16 opcode;
    sptr unk_4;
    sptr unk_8;
    s32 unk_C;
    sptr unk_10;
    f32 unk_14;
} StoryTrigger; /* one chapter of the story mode (0x84 bytes, .rodata 0) */
typedef struct StoryChapter {
    u8 id;
    s8 course;
    u8 unk_2;
    u8 unk_3;
    char *title[5];
    char *movie[2];
    StoryTrigger *triggers[4];
    char *course_name;
    char *mission[5][3];
    char *story[5];
} StoryChapter; /* the story progress in main_rel (lbl_1_bss_9C) */
typedef struct StoryProgress {
    s8 chapter;
    s8 difficulty;
    s8 port;
    s8 cleared;
    s16 unk_4;
    s8 unk_6;
    u8 unk_7;
    s32 mode;
} StoryProgress; /* scenario state for the trigger functions (.bss 0x48) */
typedef struct StoryContext {
    u32 done[0x80];
    s32 timers[8];
    s32 counters[8];
    u32 flags240;
    u32 flags244;
    s16 unk_248;
    u32 unk_24C;
} StoryContext; /* one entry of the mode table: name, then the init, main and exit functions */
typedef struct StoryModeEntry {
    char name[0x20];
    void (*init)(void);
    void (*main)(void);
    void (*exit)(void);
} StoryModeEntry;
typedef struct Vec {
    f32 x, y, z;
} Vec;
typedef struct ModelEntry {
    u32 model;
    u32 unk_4;
} ModelEntry;
typedef struct ModelSet {
    u8 pad_0[8];
    ModelEntry *entries;
} ModelSet;
typedef struct Struct38460 {
    uptr pad_0[6];
    ModelSet *unk_18;
} Struct38460;
typedef struct GXColor {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} GXColor; /* movie playback parameters in main_rel (lbl_1_bss_58) */
typedef struct MovieParams {
    s8 unk_0;
    u8 unk_1;
    u8 unk_2;
    u8 unk_3;
    u16 unk_4;
    u16 unk_6;
    u16 unk_8;
    u16 unk_A;
    f32 unk_C;
    f32 unk_10;
    u8 unk_14;
    u8 pad_15;
    u8 unk_16;
    s8 unk_17;
    s16 unk_18;
    u8 pad_1A[2];
    u32 unk_1C;
} MovieParams;
typedef struct PadStatus {
    u8 pad_0[8];
    u16 buttons;
    u8 pad_A[6];
    u16 unk_10;
    u16 unk_12;
} PadStatus;
typedef struct StoryTime {
    u8 min;
    u8 sec;
    u16 ms;
} StoryTime;
typedef struct SaveData {
    u8 pad_0[0x64];
    u16 unk_64;
    u8 pad_66[6];
    StoryTime times[8][12];
} SaveData;
typedef struct StoryClock {
    u8 pad_0[LAYOUT_OFFSETOF(CarProgress, unk_1D8.min)]; /* 0x1E0 on retail, past two pointers on LP64 */
    u8 min;
    u8 sec;
    u16 ms;
} StoryClock; /* the course result screen in main_rel (lbl_1_bss_5138) */
typedef struct CourseResult {
    u16 unk_0;
    u8 count2;
    u8 count3;
    u8 list[4];
    u16 arr[4];
    u16 unk_10;
    u16 unk_12;
    u8 pad_14[0xCC];
    u8 unk_E0;
    u8 pad_E1;
    u8 unk_E2;
    u8 pad_E3[2];
    u8 unk_E5;
} CourseResult;
typedef struct GameTask {
    u32 flags;
    u8 pad_4[0x28];
    void *objects[30]; /* Obj3C30::unk_2C: pointers, so the hooks below sit where Obj3C30 puts them */
    u8 pad_A4[4];
    s32 (*unk_A8)(u32 *);
    s32 (*unk_AC)(struct GameTask *);
    s32 (*unk_B0)(void);
    s32 (*unk_B4)(void);
    s32 (*unk_B8)(void);
    s32 (*unk_BC)(struct GameTask *);
    s32 (*unk_C0)(void);
    s32 (*unk_C4)(void);
    s32 (*unk_C8)(struct GameTask *);
    s32 (*unk_CC)(void);
} GameTask;
typedef struct Struct970 {
    u32 unk_0;
    u8 unk_4;
} Struct970;
extern StoryProgress lbl_1_bss_9C;
extern MovieParams lbl_1_bss_58;
extern PadStatus lbl_1_bss_9F8[4];
extern SaveData lbl_1_bss_7F0C0;
extern CourseResult lbl_1_bss_5138;
extern Struct970 lbl_1_bss_970;
extern char lbl_1_bss_198[][0x40];
extern u8 lbl_1_bss_8B3A0[];
extern u8 lbl_1_bss_8B5F0;
extern u8 lbl_1_bss_8B5F1;
extern void **lbl_1_bss_6EAD0;
extern u16 lbl_1_data_414;
extern u32 lbl_1_data_3D544[4];
extern u32 lbl_801A6410;
extern s32 lbl_801A66A0;
extern s32 lbl_801A66B4;
#ifdef __MWERKS__
extern s16 lbl_1_bss_962;
extern s16 lbl_1_bss_964;
extern s16 lbl_1_bss_968;
extern s16 lbl_1_bss_96A;
#endif
extern uptr lbl_1_bss_71688;
extern uptr lbl_1_bss_7168C;
extern void *lbl_1_bss_7167C;
extern void *lbl_1_bss_71680;
extern void *lbl_1_bss_71684;
extern FontDrawPacket lbl_1_rodata_26F8;
extern Struct38460 lbl_1_bss_38460;
#if !FZGX_RETAIL_LAYOUT
/* the owner is uptr lbl_1_bss_38460[7] in game_b.c: one pointer per .gma slot */
_Static_assert(sizeof(Struct38460) == 7 * sizeof(uptr), "view is exactly lbl_1_bss_38460[7]");
#endif
extern void fn_1_134AD4(void);
extern void fn_1_13ABA8(u32);
extern void fn_1_1380F0(const char *);
extern void fn_1_133DBC(s32 arg0);
extern void fn_8006F038(Vec *, Vec *, s16);
extern void lbl_8006DCDC(void);
extern void fn_80074D08(u32);
extern void fn_1_520A0(void);
extern void fn_1_52088(void);
extern void fn_1_520CC(void);
extern u16 fn_1_48690(u32);
extern u16 fn_1_486C4(u32);
extern void fn_1_4E724(FontDrawPacket *);
extern void fn_1_A71CC(void);
extern s8 fn_1_A5DC4(void);
extern void fn_1_A7024(f32, f32, f32, f32);
extern void fn_1_56000(u8, u8, u8);
extern void lbl_8006D7F4(f32, f32, f32);
extern void lbl_8006DB74(void *);
extern void lbl_8006DCA4(void);
extern void lbl_8006E0A4(Vec *);
extern void fn_80072558(void);
extern void fn_1_56018(s32);
extern void fn_1_560F0(s32, void *);
extern void fn_1_55FF0(f32);
extern void fn_1_556B8(void *);
extern void fn_1_A722C(void);
extern void fn_1_49410(void);
extern void fn_1_494DC(s16);
extern void fn_1_4954C(f32);
extern void fn_1_4955C(f32, f32);
extern void fn_1_49590(f32);
extern void fn_1_495A0(f32);
extern void fn_1_495B0(u32);
extern void fn_1_495C8(u8);
extern void fn_1_495FC(void);
extern void fn_1_4965C(u8);
extern void fn_1_4966C(f32, f32);
extern void fn_1_496FC(f32, f32);
extern void fn_1_49738(void *);
extern void fn_1_49748(f32);
extern void fn_1_5233C(void *arg0, void *arg1);
extern void fn_1_4AF64(const char *, ...);
extern void fn_1_4CF3C(const char *, f32, ...);
extern void fn_1_50A90(FontDrawPacket *, u32, u32, u32, u32);
extern void fn_1_51678(FontDrawPacket *, u32, s16, s16, s16, s16);
extern char *strstr(const char *, const char *);
extern int sprintf(char *, const char *, ...);
extern void VIWaitForRetrace(void);
extern u32 fn_80008E84(u32);
extern u32 fn_800090A4(u32);
extern void fn_80006E10(const char *);
extern void strcpy(char *, const char *);
extern void fn_8006CE1C(f32);
extern f32 lbl_8006D188(s32);
extern void fn_1_12F28C(void *, s32 *, s32, u8 *);
extern void fn_1_12F30C(void *, s32 *);
extern void fn_1_12F10C(void *);
extern char *fn_1_12D254(s16, u32);
extern void *fn_1_45D0(int, s32, const char *, int);
extern void fn_1_46B4(int, void *, const char *, int);
extern void fn_1_3CF0(void *, u32);
extern void fn_1_3CC4(void);
extern void fn_1_3C78(void);
extern void fn_1_41A8(void);
extern void fn_1_407C(void);
extern u32 fn_1_426C(u32);
extern uptr fn_1_435C(uptr);
extern u32 fn_1_4404(void);
extern void fn_1_4A00(s32, u8, void *);
extern void fn_1_4CC0(void);
extern s32 fn_1_4C10(void);
extern void fn_1_4E060(void);
extern void fn_1_5370(s32, s32);
extern void fn_1_5948(u32);
extern void fn_1_627C(s32 index);
extern s32 fn_1_3F8C(const char *, void *, void *, s32);
extern void fn_1_3EF8C(s32);
extern void fn_1_3EFF0(void (*)(void *), u8);
extern s32 fn_1_3F038(void);
extern s16 fn_1_3F0C8(void);
extern StoryClock *fn_1_3F0D8(u8, u8 *, f32 *);
extern void fn_1_3FDA8(uptr, uptr);
extern u8 *fn_1_40B14(void);
extern void fn_1_41104(s32);
extern void fn_1_411A4(s32);
extern void fn_1_412A0(s32);
extern void fn_1_451E4(void);
extern void fn_1_465D0(const char *, s32);
extern s32 fn_1_467F4(void);
extern void fn_1_46A60(void);
extern s32 fn_1_46B44(void (*)(void *), void *);
extern s32 fn_1_46BA0(void *, u32);
extern s32 fn_1_46BFC(void);
extern void fn_1_4706C(void);
extern void fn_1_47E54(u32);
extern void fn_1_47F74(u32);
extern void fn_1_48140(u32);
extern s32 fn_1_13018(void);
extern void fn_1_7BA48(u8 *buf);
extern void fn_1_7BAF8(u8 *buf);
extern u32 fn_1_7BA08(s32, s32, s32);
extern void fn_1_7FD7C(void *);
extern s32 fn_1_8623C(void);
extern void fn_1_9A770(void);
extern void fn_1_A0680(void);
extern void fn_1_A0AA4(void);
extern void fn_1_A1588(void *, u32);
extern void fn_1_A2D84(u32);
extern void fn_1_A8F78(void);
extern void fn_1_C2454(void);
extern s32 fn_1_C24A4(void);
extern u32 lbl_1_bss_6EAB4;
extern u8 fn_1_B7C00(void);
extern void fn_1_C6F8C(void);
extern void fn_1_C7224(void);
extern s32 camera_get_state(void);
extern void fn_1_D3214(void);
extern void fn_1_F1B78(s32);
extern s32 fn_1_F7EDC(s16);
extern s32 fn_1_F8334(s16);
extern s32 fn_1_F9CA0(u8, u8);
extern void fn_1_F9CD0(u8, u8);
extern s32 fn_1_F9E80(u8, u8);
extern void fn_1_F9EB0(u8, u8);
extern void fn_1_12B4(void);
extern void fn_1_12FC(void);
extern void fn_1_1300(void);
void fn_7_4108(StoryContext *context, StoryTrigger *triggers, GameTask *task);
void fn_7_41FC(StoryContext *context);
void fn_7_44DC(void);
u32 fn_7_244(void);
void fn_7_25C(void);
void fn_7_388(void);
void fn_7_3E4(void);
void fn_7_50C(void);
void fn_7_51C(void);
void fn_7_520(void);
void fn_7_72C(void);
void fn_7_D20(void);
void fn_7_E50(void);
void fn_7_E84(void);
void fn_7_FB0(void);
void fn_7_FB4(void);
void fn_7_1134(void);
void fn_7_12FC(void);
void fn_7_1398(void);
void fn_7_13CC(void);
void fn_7_13FC(void);
void fn_7_1400(void);
void fn_7_1538(void);
void fn_7_153C(void);
void fn_7_1540(void);
void fn_7_1544(void);
void fn_7_15B8(void);
void fn_7_15BC(void);
void fn_7_16FC(void);
void fn_7_170C(void);
void fn_7_1710(void);
void fn_7_1BA8(void);
void fn_7_1C0C(void);
void fn_7_1C30(void);
void fn_7_1DB4(void);
void fn_7_1DB8(void);
void fn_7_1DBC(void);
void fn_7_20DC(void);
void fn_7_20E0(void);
void fn_7_20E4(void);
void fn_7_20F4(void);
void fn_7_20F8(void);
void fn_7_20FC(void);
void fn_7_2100(void);
void fn_7_2110(void);
void fn_7_2114(GameTask *task);
s32 fn_7_2170(GameTask *task);
s32 fn_7_21C8(GameTask *task);
s32 fn_7_2324(void);
s32 fn_7_232C(u32 *arg0);
s32 fn_7_235C(void);
s32 fn_7_2384(GameTask *task);
s32 fn_7_23A8(void);
s32 fn_7_24D8(void);
s32 fn_7_2514(void);
void fn_7_2538(void);
void fn_7_31F4(u32 image, const char *text, u8 active, f32 x, f32 y);
void fn_7_33F0(void);
void fn_7_3AB0(s32 *timer);
void fn_7_3FCC(void);
void fn_7_4050(void);
void fn_7_4094(uptr *handle);
extern StoryTrigger lbl_7_data_0[28];
extern StoryTrigger lbl_7_data_2A0[3];
extern StoryTrigger lbl_7_data_2E8[4];
extern StoryTrigger lbl_7_data_348[78];
extern StoryTrigger lbl_7_data_A98[21];
extern StoryTrigger lbl_7_data_C90[4];
extern StoryTrigger lbl_7_data_CF0[9];
extern StoryTrigger lbl_7_data_DC8[194];
extern StoryTrigger lbl_7_data_1FF8[30];
extern StoryTrigger lbl_7_data_22C8[14];
extern StoryTrigger lbl_7_data_2418[17];
extern StoryTrigger lbl_7_data_25B0[687];
extern StoryTrigger lbl_7_data_6618[49];
extern StoryTrigger lbl_7_data_6AB0[32];
extern StoryTrigger lbl_7_data_6DB0[6];
extern StoryTrigger lbl_7_data_6E40[830];
extern f32 lbl_7_data_BC10;
extern f32 lbl_7_data_BC14;
extern f32 lbl_7_data_BC18;
extern f32 lbl_7_data_BC1C;
extern StoryTrigger lbl_7_data_BC20[27];
extern StoryTrigger lbl_7_data_BEA8[9];
extern StoryTrigger lbl_7_data_BF80[6];
extern StoryTrigger lbl_7_data_C010[99];
extern StoryTrigger lbl_7_data_C958[55];
extern StoryTrigger lbl_7_data_CE80[62];
extern StoryTrigger lbl_7_data_D450[5];
extern StoryTrigger lbl_7_data_D4C8[468];
extern StoryTrigger lbl_7_data_100A8[53];
extern StoryTrigger lbl_7_data_105A0[32];
extern StoryTrigger lbl_7_data_108A0[12];
extern StoryTrigger lbl_7_data_109C0[114];
extern StoryTrigger lbl_7_data_11470[26];
extern StoryTrigger lbl_7_data_116E0[9];
extern StoryTrigger lbl_7_data_117B8[169];
extern StoryTrigger lbl_7_data_12790[19];
extern StoryTrigger lbl_7_data_12958[3];
extern StoryTrigger lbl_7_data_129A0[4];
extern StoryTrigger lbl_7_data_12A00[47];
extern s32 lbl_7_data_12E68;
extern s32 lbl_7_data_12E6C;
extern u32 lbl_7_data_12E70; /* heap handle: fn_7_4094, queued through fn_1_46B44, frees the heap and writes -1 here */
extern volatile uptr lbl_7_data_12E74;
extern s32 lbl_7_data_12E78; /* story course table: first object of the TU's .rodata */
extern const StoryChapter lbl_7_rodata_0[10];
extern u32 lbl_7_data_13A14[10];
extern uptr lbl_7_bss_0;
extern s32 lbl_7_bss_4;
extern s32 lbl_7_bss_8;
extern s32 lbl_7_bss_C;
extern StoryProgress *lbl_7_bss_10;
extern const StoryChapter *lbl_7_bss_14;
extern uptr lbl_7_bss_18;
extern uptr lbl_7_bss_1C;
extern s32 lbl_7_bss_20;
extern s32 lbl_7_bss_24;
extern s32 lbl_7_bss_28;
extern s32 lbl_7_bss_2C;
extern s32 lbl_7_bss_30;
extern s32 lbl_7_bss_34[2];
extern s32 lbl_7_bss_3C;
extern s32 lbl_7_bss_40;
extern u8 lbl_7_bss_44[4];
extern StoryContext lbl_7_bss_48;
extern s32 lbl_7_bss_298;
extern s32 lbl_7_bss_29C;
extern u32 lbl_7_bss_2A0; /* Unknown retail object: .bss 0x2A4, 0x16BC bytes. No code or data in any REL refers to it. */
extern u32 lbl_7_bss_2A4[0x5AF];

void _prolog(void);
u32 fn_7_244(void);
void fn_7_25C(void);
void _epilog(void);
extern StoryModeEntry lbl_7_data_13A58[19];
void fn_7_388(void);
void fn_7_3E4(void);
void fn_7_50C(void);
void fn_7_51C(void);
void fn_7_520(void);
void fn_7_72C(void);
void fn_7_D20(void);
void fn_7_E50(void);
inline void movie_params_init(void);
void fn_7_E84(void);
void fn_7_FB0(void);
typedef struct CarCommentArg {
    u8 pad_0[2];
    s16 unk_2;
    u32 unk_4;
    u8 unk_8;
    u8 pad_9[0x17];
} CarCommentArg;
void fn_7_FB4(void);
void fn_7_1134(void);
void fn_7_12FC(void);
void fn_7_1398(void);
void fn_7_13CC(void);
void fn_7_13FC(void);
void fn_7_1400(void);
void fn_7_1538(void);
void fn_7_153C(void);
void fn_7_1540(void);
void fn_7_1544(void);
void fn_7_15B8(void);
void fn_7_15BC(void);
void fn_7_16FC(void);
void fn_7_170C(void);
void fn_7_1710(void);
void fn_7_1BA8(void);
void fn_7_1C0C(void);
void fn_7_1C30(void);
void fn_7_1DB4(void);
void fn_7_1DB8(void);
void fn_7_1DBC(void);
void fn_7_20DC(void);
void fn_7_20E0(void);
void fn_7_20E4(void);
void fn_7_20F4(void);
void fn_7_20F8(void);
void fn_7_20FC(void);
void fn_7_2100(void);
void fn_7_2110(void);
void fn_7_2114(GameTask *task);
s32 fn_7_2170(GameTask *task);
s32 fn_7_21C8(GameTask *task);
s32 fn_7_2324(void);
s32 fn_7_232C(u32 *buttons);
s32 fn_7_235C(void);
s32 fn_7_2384(GameTask *task);
s32 fn_7_23A8(void);
s32 fn_7_24D8(void);
s32 fn_7_2514(void);

void fn_7_31F4(u32 image, const char *text, u8 active, f32 x, f32 y);
void fn_7_33F0(void);
void fn_7_3AB0(s32 *timer);
void fn_7_3FCC(void);
void fn_7_4050(void);
void fn_7_4094(uptr *handle); /* Unknown retail object: .data 0x13F74, 0x67 bytes. No code or data in any REL refers to it. */
extern char lbl_7_data_13F74[]; /* Unknown retail object: .rodata 0x778, 8 bytes (2e-7f, 1e-7f). No code or data in any REL refers to it. */
extern const f32 lbl_7_rodata_778[2];

/* fzgx:begin fn_7_244 */
u32 fn_7_244(void) {
    return lbl_7_bss_C++;
}
/* fzgx:end fn_7_244 */

/* fzgx:begin fn_7_388 */
void fn_7_388(void) {
    StoryModeEntry *entry = lbl_7_data_13A58;

    entry += lbl_1_bss_962 - 133;

    lbl_1_bss_71688 = (uptr)entry->main;
    lbl_1_bss_7168C = (uptr)entry->exit;
    entry->init();
}
/* fzgx:end fn_7_388 */

/* fzgx:begin fn_7_3E4 */
void fn_7_3E4(void) {
    fn_7_4050();
    fn_1_4CC0();
    fn_8006CE1C(0.0f);
    lbl_7_bss_10->chapter = 0;
    lbl_7_bss_10->unk_4 = 6;
    lbl_7_bss_10->difficulty = 0;
    lbl_7_bss_10->unk_6 = -1;
    lbl_7_bss_10->unk_7 = 0;
    lbl_7_bss_10->chapter = 0;
    while (lbl_7_bss_10->chapter <= 10 && fn_1_F9E80(0, lbl_7_bss_10->chapter) != 0 &&
           fn_1_F9CA0(0, lbl_7_bss_10->chapter + 1) != 0) {
        lbl_7_bss_10->chapter++;
    }
    if (lbl_7_bss_10->chapter >= 10) {
        lbl_7_bss_10->chapter = 9;
    }
    if (fn_1_F9CA0(0, 0) == 0) {
        fn_1_F9CD0(0, 0);
        lbl_1_bss_9C.cleared = 1;
    }
}
/* fzgx:end fn_7_3E4 */

/* fzgx:begin fn_7_50C */
void fn_7_50C(void) {
    lbl_1_bss_96A = 135;
}
/* fzgx:end fn_7_50C */

/* fzgx:begin fn_7_51C */
void fn_7_51C(void) {
}
/* fzgx:end fn_7_51C */

/* fzgx:begin fn_7_D20 */
void fn_7_D20(void) {
    char buf[40];
    s32 n;
    u32 index;

    fn_1_412A0(6);
    fn_1_412A0(1);
    fn_1_48140(100);
    fn_1_48140(155);
    fn_1_48140(154);
    fn_1_48140(186);
    lbl_7_bss_14 = &lbl_7_rodata_0[lbl_7_bss_10->chapter];
    fn_7_4050();
    sprintf(buf, "stage/selst%02d.tpl.lz", lbl_7_bss_14->course);
    fn_1_465D0(buf, 1);
    sprintf(buf, "stage/selst%02d.gma.lz", lbl_7_bss_14->course);
    fn_1_465D0(buf, 1);
    n = lbl_7_bss_14->course - 0x24;
    index = n < 0 ? 0 : (n > 9 ? 9 : n);
    fn_1_47E54(lbl_7_data_13A14[index]);
    fn_1_A0AA4();
}
/* fzgx:end fn_7_D20 */

/* fzgx:begin fn_7_E50 */
void fn_7_E50(void) {
    fn_1_4A00(1, 30, (void *)lbl_7_bss_1C);
}
/* fzgx:end fn_7_E50 */

/* fzgx:begin fn_7_E84 */
static inline void movie_params_init(void) {
    lbl_1_bss_58.unk_0 = lbl_801A66B4;
    lbl_1_bss_58.unk_14 = 7;
    lbl_1_bss_58.unk_1 = 1;
    lbl_1_bss_58.unk_2 = 0;
    lbl_1_bss_58.unk_3 = 0;
    lbl_1_bss_58.unk_4 = 640;
    lbl_1_bss_58.unk_6 = 336;
    lbl_1_bss_58.unk_8 = 0;
    lbl_1_bss_58.unk_A = 0;
    lbl_1_bss_58.unk_C = 1.0f;
    lbl_1_bss_58.unk_10 = 1.0f;
    lbl_1_bss_58.unk_16 = 0;
    lbl_1_bss_58.unk_17 = -1;
    lbl_1_bss_58.unk_18 = -1;
    lbl_1_bss_58.unk_1C = 0;
}
void fn_7_E84(void) {
    if (lbl_7_bss_14->movie[0] != NULL) {
        strcpy(lbl_1_bss_198[0], lbl_7_bss_14->movie[0]);
        strcpy(lbl_1_bss_198[1], "end");
        movie_params_init();
        lbl_1_bss_58.unk_14 = 6;
        if (lbl_1_data_414 & (0x8000 >> lbl_7_bss_10->chapter)) {
            lbl_1_bss_58.unk_14 |= 1;
        }
        lbl_1_bss_968 = 8;
        lbl_7_bss_10->mode = 137;
    } else {
        lbl_1_bss_96A = 144;
    }
}
/* fzgx:end fn_7_E84 */

/* fzgx:begin fn_7_FB0 */
void fn_7_FB0(void) {
}
/* fzgx:end fn_7_FB0 */

/* fzgx:begin fn_7_1398 */
void fn_7_1398(void) {
    fn_7_4050();
    fn_1_12F10C(0);
    lbl_7_bss_4 = 0;
}
/* fzgx:end fn_7_1398 */

/* fzgx:begin fn_7_13CC */
void fn_7_13CC(void) {
    *(u32 *)(lbl_1_bss_8B3A0 + 0x94) = 0x2000000;
    lbl_7_bss_10->mode = 139;
    lbl_1_bss_968 = 1;
}
/* fzgx:end fn_7_13CC */

/* fzgx:begin fn_7_13FC */
void fn_7_13FC(void) {
}
/* fzgx:end fn_7_13FC */

/* fzgx:begin fn_7_1538 */
void fn_7_1538(void) {
}
/* fzgx:end fn_7_1538 */

/* fzgx:begin fn_7_153C */
void fn_7_153C(void) {
}
/* fzgx:end fn_7_153C */

/* fzgx:begin fn_7_1540 */
void fn_7_1540(void) {
}
/* fzgx:end fn_7_1540 */

/* fzgx:begin fn_7_1544 */
void fn_7_1544(void) {
    if (fn_1_3F038() != 0) {
        switch (fn_1_3F0C8()) {
        case 42:
            lbl_1_bss_96A = 141;
            break;
        case 43:
            lbl_1_bss_96A = 149;
            break;
        default:
            lbl_1_bss_96A = 135;
            break;
        }
    }
}
/* fzgx:end fn_7_1544 */

/* fzgx:begin fn_7_15B8 */
void fn_7_15B8(void) {
}
/* fzgx:end fn_7_15B8 */

/* fzgx:begin fn_7_15BC */
void fn_7_15BC(void) {
    f32 scale;
    u8 name[12];
    StoryClock *clock;
    s8 course;

    clock = fn_1_3F0D8(fn_1_8623C(), name, &scale);
    course = lbl_7_bss_10->chapter;
#define REC lbl_1_bss_7F0C0.times[lbl_7_bss_10->difficulty][course]
    if (REC.min || REC.sec || REC.ms) {
        if (clock->sec * 1000 + clock->min * 60000 + clock->ms >= REC.sec * 1000 + REC.min * 60000 + REC.ms) {
            return;
        }
    }
    REC.min = clock->min;
    REC.sec = clock->sec;
    REC.ms = clock->ms;
#undef REC
    lbl_1_bss_9C.cleared = 1;
}
/* fzgx:end fn_7_15BC */

/* fzgx:begin fn_7_16FC */
void fn_7_16FC(void) {
    lbl_1_bss_96A = 144;
}
/* fzgx:end fn_7_16FC */

/* fzgx:begin fn_7_170C */
void fn_7_170C(void) {
}
/* fzgx:end fn_7_170C */

/* fzgx:begin fn_7_1BA8 */
void fn_7_1BA8(void) {
    s32 bit = (lbl_1_bss_9F8[0].buttons >> 8) & 1;

    if (lbl_1_bss_5138.unk_E2 != 0 && bit != 0 && lbl_1_bss_5138.unk_E0 >= 15 && lbl_1_bss_5138.unk_E0 <= 120) {
        lbl_1_bss_5138.unk_E0 = 120;
    }
    if (lbl_1_bss_5138.unk_E2 == 0) {
        lbl_1_bss_96A = 146;
    }
}
/* fzgx:end fn_7_1BA8 */

/* fzgx:begin fn_7_1C0C */
void fn_7_1C0C(void) {
    fn_1_48140(186);
}
/* fzgx:end fn_7_1C0C */

/* fzgx:begin fn_7_2170 */
s32 fn_7_2170(GameTask *task) {
    if (lbl_7_bss_14->triggers[1] != NULL) {
        fn_7_4108(&lbl_7_bss_48, lbl_7_bss_14->triggers[1], task);
        fn_7_41FC(&lbl_7_bss_48);
    }
    return 0;
}
/* fzgx:end fn_7_2170 */

/* fzgx:begin fn_7_2324 */
s32 fn_7_2324(void) {
    return 0;
}
/* fzgx:end fn_7_2324 */

/* fzgx:begin fn_7_235C */
s32 fn_7_235C(void) {
    if (lbl_7_bss_48.flags244 & 0x80000000) {
        return 1;
    }
    if (lbl_7_bss_48.flags244 & 0x40000000) {
        return -1;
    }
    return 0;
}
/* fzgx:end fn_7_235C */

/* fzgx:begin fn_7_2384 */
s32 fn_7_2384(GameTask *task) {
    if (lbl_7_bss_29C == 0) {
        task->flags |= 0x80000;
    }
    return 0;
}
/* fzgx:end fn_7_2384 */

/* fzgx:begin fn_7_24D8 */
s32 fn_7_24D8(void) {
    if (lbl_7_bss_29C == 0) {
        lbl_7_bss_29C = 1;
        fn_7_3FCC();
    }
    return 2;
}
/* fzgx:end fn_7_24D8 */

/* fzgx:begin fn_7_2514 */
s32 fn_7_2514(void) {
    fn_7_3FCC();
    return 0;
}
/* fzgx:end fn_7_2514 */

/* fzgx:begin fn_7_3FCC */
void fn_7_3FCC(void) {
    fn_1_435C(lbl_7_bss_18);
    if (lbl_7_data_12E68 != -1) {
        fn_1_426C(lbl_7_data_12E68);
        lbl_7_data_12E68 = -1;
    }
    fn_1_435C(lbl_7_bss_1C);
    if (lbl_7_data_12E6C != -1) {
        fn_1_426C(lbl_7_data_12E6C);
        lbl_7_data_12E6C = -1;
    }
}
/* fzgx:end fn_7_3FCC */

/* fzgx:begin fn_7_4050 */
void fn_7_4050(void) {
    while (fn_1_467F4() || fn_1_13018()) {
        fn_1_451E4();
        fn_1_D3214();
        VIWaitForRetrace();
    }
}
/* fzgx:end fn_7_4050 */
