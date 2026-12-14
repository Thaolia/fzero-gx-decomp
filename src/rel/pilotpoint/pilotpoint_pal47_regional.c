/* PAL (GFZP01) code-only regional fragments of rel/pilotpoint/pilotpoint.c: the USA blocks of the functions whose PAL retail code is the same; file-scope data
   definitions are extern declarations (the data stays the retail one), symbol names are PAL's. USA does not build this file. */
#include "types.h"
#include "rel/main_rel/task_pool.h"
#include "rel/main_rel/game_task.h"
#include "mmu_addr.h"
#include "rel/main_rel/memcard_card.h"
#include "font.h"
#include "rel/main_rel/static_disp_record.h"
#include "rel/main_rel/car_panel.h"
#include "fzgx_layout.h"
#include "rel/main_rel/rob_offsets.h"
#include "rel/main_rel/rob_size.h"
/* pilotpoint.c: the pilot point screen after a race (fze.pilotpoint.rel, one translation unit) */
/* one scene of the pilot point screen: name and its init, main and exit functions */
typedef struct PPScene {
    char *name;
    void (*init)(void);
    void (*main)(void);
    void (*exit)(void);
} PPScene;
typedef struct Obj_1_bss_8B3A0 {
    s16 unk_0;
    u8 pad_2[0x8E];
    s16 unk_90;
    u8 pad_92[0x2];
    u32 unk_94;
    u8 pad_98[0x4];
    s16 unk_9C;
    u8 unk_9E;
#if FZGX_RETAIL_LAYOUT
    u8 pad_9F[0x85];
#else
    u8 pad_9F[0x85 + 8]; /* the owner's pointer at 0xA4 widens by 8 (globals.h), so unk_124 sits at 0x12C */
#endif
    u32 unk_124;
} Obj_1_bss_8B3A0;
#if !FZGX_RETAIL_LAYOUT
_Static_assert(__builtin_offsetof(Obj_1_bss_8B3A0, unk_124) == 0x12C, "unk_124 follows the owner's host layout");
#endif
extern struct {
    u32 unk_0;
} lbl_801A6410;
extern s32 lbl_801A66B4;
extern u32 lbl_801A66A0; /* one pad's button words: held, trigger and repeat */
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
extern PadInput lbl_1_bss_9F8[4];
#include "game/pad.h"
#include "rel/main_rel/game_mode.h"
extern f64 __fabs(f64);
extern void lbl_8006DAEC(void);
extern void lbl_8006DBE4(void);
extern void lbl_8006DC20(void);
extern f32 lbl_8006D188(s16);
extern s16 fn_1_12C710(u32);
extern void fn_1_9250C(void *); /* sprite tint, copied as one word into a packet's color */
typedef struct PPColor {
    u8 r, g, b, a;
} PPColor;
typedef struct PPVec {
    f32 x;
    f32 y;
    f32 z;
} PPVec; /* the light state the camera setup copies and scales */
typedef struct PPLight {
    u32 unk_0[3];
    f32 unk_C;
    f32 unk_10;
    f32 unk_14;
    u32 unk_18[7];
} PPLight;
extern PPLight lbl_1_data_1E5C0; /* camera eye and target */
typedef struct PPCamera {
    u32 unk_0;
    PPVec unk_4;
    PPVec unk_10;
    u8 pad_1C[8];
} PPCamera;
extern void fn_8006F038(PPVec *, PPVec *, s16);
extern void lbl_8006DCDC(void);
extern void lbl_8006DCA4(void);
extern void fn_1_F7870(PPLight *);
extern void fn_1_151BDC(void *);
extern void mathutil_mtxA_rotate_x(s16);
extern void mathutil_mtxA_rotate_y(s16);
extern void fn_1_14DE80(void *parts, void **out1, void **out2, s16 index, f32 alpha);
extern void fn_1_14E054(void *parts, void *part, s16 index, f32 alpha);
extern void fn_1_14E198(void *parts, void *part, s16 index, f32 alpha);
extern void fn_1_A514C(s32);
extern Obj_1_bss_8B3A0 lbl_1_bss_8B3A0;
#ifdef __MWERKS__
extern s16 lbl_1_bss_962;
extern s16 lbl_1_bss_96A;
#endif
extern void *lbl_1_bss_7167C[];
extern void *lbl_1_bss_71680;
extern void *lbl_1_bss_71684[];
extern void *lbl_1_bss_71688;
extern void *lbl_1_bss_7168C;
extern struct Sig_ADXT_Stop_ADXTHandle **lbl_1_bss_6EAD0;
extern const FontDrawPacket lbl_1_rodata_26F8;
extern u32 fn_1_7BA08(u32, u32, u32);
extern void *fn_1_45D0(int, s32, const char *, int);
extern void fn_1_46B4(int, void *, const char *, int);
extern void fn_1_7BA48(u8 *buf);
extern void fn_1_3CF0(void *, u32);
extern uptr fn_1_435C(uptr);
extern void fn_1_407C(void);
extern void fn_1_3CC4(void);
extern void fn_1_41A8(void);
extern s32 fn_1_3F8C(const char *, void (*)(void *), void *, u32);
extern void fn_1_7BAF8(void *);
extern void fn_1_411A4(u32);
extern void fn_1_412A0(u32);
extern void fn_1_48418(int);
extern void fn_1_484CC(int);
extern void fn_1_479F0(s16);
extern void fn_1_47A60(s16);
extern void fn_1_159440(int, int);
extern void fn_1_1596DC(int);
extern void fn_8006CE1C(f32);
extern void fn_1_A8F78(void);
extern u32 fn_1_A0680(void);
extern void fn_1_A0AA4(void);
extern void fn_1_A1588(void *, u8);
extern u32 fn_1_12F1E8(u32);
extern u32 fn_1_A2D84(u32);
extern void fn_1_133DBC(s32 arg0);
extern u32 fn_1_134AD4(void);
extern u32 fn_1_13DC54(void);
extern u32 fn_1_13B328(u32, u32);
extern void fn_1_138120(void *);
extern void fn_1_50164(FontDrawPacket *, f32, f32, f32, f32);
typedef struct fn_14_1090_Color { u8 r, g, b, a; } fn_14_1090_Color;
typedef struct fn_14_1090_Pad { u16 unk_0; u16 unk_2; u8 pad_4[4]; u16 unk_8; } fn_14_1090_Pad;
typedef struct fn_14_1090_Result {
    u32 unk_0;
    u32 unk_4;
} fn_14_1090_Result;
extern fn_14_1090_Pad lbl_1_bss_D58;
extern u32 lbl_1_bss_6EAB4;
extern s32 lbl_1_bss_7180C;
extern void fn_1_49410(void);
extern void fn_1_4955C(f32, f32);
extern void fn_1_49590(f32);
extern void fn_1_495A0(f32);
extern void fn_1_495B0(u32);
extern void fn_1_495C8(u8);
extern void fn_1_4965C(u8);
extern void fn_1_496FC(f32, f32);
extern void fn_1_4CF3C(const char *, f32, ...);
extern void fn_1_51564(u16, u16, u16, u16, u16, u16);
extern void fn_1_5158C(FontDrawPacket *, u32, s16, s16);
extern void fn_1_4FD64(void);
extern s32 fn_1_B7F58(fn_14_1090_Result *);
extern s32 fn_1_155F8C(void);
extern s32 fn_1_F1B94(void);
extern s32 fn_1_F1B84(void);
extern int sprintf(char *, const char *, ...);
extern u8 fn_14_DC2C(void);
extern void fn_14_DC28(void); /* one reward entry of .data 0x2AB4: a part id and its flags */
typedef struct fn_14_2590_Entry {
    s16 unk_0;
    u32 unk_4;
} fn_14_2590_Entry; /* the rewards of this visit (.bss 0x110) */
typedef struct fn_14_2590_Obj110 {
    u32 unk_0;
    s16 unk_4;
    s16 unk_6;
    fn_14_2590_Entry unk_8[8];
    u32 unk_48;
    u32 unk_4C;
} fn_14_2590_Obj110;
typedef struct fn_14_2590_Part {
    u8 unk_0;
    u32 unk_4[1];
} fn_14_2590_Part; /* a garage record (0x81C0 bytes) */
typedef struct fn_14_2590_Record {
    u32 unk_0;
    u8 pad_4[0x81A0];
    fn_14_2590_Part unk_81A4[3];
    u8 pad_81BC[0x4];
} fn_14_2590_Record;
typedef struct fn_14_2C80_Data {
    u8 pad_0[0x24];
    void *unk_24;
} fn_14_2C80_Data; /* a Rob object (Fn8E7D0Car, rob_car.h): the pads take the host offsets from rob_offsets.h */
typedef struct fn_14_2C80_Elem {
    u8 pad_0[ROB_VIEW_OFF(0x88, unk_88)];
    u32 unk_88;
    u8 pad_8C[0x1C];
    f32 unk_A8;
    f32 unk_AC;
    f32 unk_B0;
    u8 pad_B4[ROB_VIEW_OFF(0x148, unk_148) - ROB_VIEW_OFF(0x88, unk_88) - 0x2C];
    u8 unk_148[ROB_VIEW_OFF(0x8, part_unk_8)];
    fn_14_2C80_Data *unk_150;
    u8 pad_154[FZGX_ROB_SIZE - ROB_VIEW_OFF(0x148, unk_148) - ROB_VIEW_OFF(0x8, part_unk_8) - sizeof(void *)];
} fn_14_2C80_Elem;
typedef struct fn_14_2C80_Rec {
    fn_14_2C80_Elem unk_0[3];
} fn_14_2C80_Rec; /* the 0x10-byte records fn_1_14D8DC reads */
typedef struct fn_14_2C80_Slot {
    s16 unk_0[3];
    u32 unk_8;
    u8 pad_C[0x4];
} fn_14_2C80_Slot; /* Lap-rank sprite of one score category: name table, position and scale. */
typedef struct fn_14_1090_Sprite {
    char **names;
    s32 x;
    s32 y;
    f32 scale_x;
    f32 scale_y;
} fn_14_1090_Sprite; /* One score category: current points, previous points and per-step increment. */
/* One score category: points counted so far, points still to count and the per-frame step,
 * plus where its number is printed. */
typedef struct fn_14_1090_Score {
    s32 cur;
    s32 prev;
    s32 step;
    s32 x;
    s32 y;
    f32 scale_x;
    f32 scale_y;
} fn_14_1090_Score; /* Display order of the score categories and how many frames each phase of a row takes. */
typedef struct fn_14_1090_Row {
    s32 index;
    s32 always;
    u8 mask;
    u8 pad_9[3];
    s32 unk_C;
    s32 sprite_frames;
    s32 count_frames;
    s32 wait_frames;
} fn_14_1090_Row;
extern u8 fn_14_DF70(void);
extern u32 lbl_801A63C0;
extern s16 fn_1_128B00(s16);
extern s16 fn_1_12C930(s16);
extern s16 fn_1_12CB04(s16);
extern s16 fn_1_12CCB0(s16, s16);
extern s16 fn_1_14F270(s16, s16, u32);
extern u16 fn_1_A5D88(void);
extern u32 fn_1_41488(void *, const char *);
extern u8 *fn_1_36AD0(void);
extern void *fn_1_4630(u32, u32, const char *, int);
extern void fn_1_12BF7C(void *, s16, u32, u32);
extern void fn_1_14D8DC(void *, void *, s16);
extern void fn_1_8F198(fn_14_2C80_Elem *, s32, u32, u32);
extern void fn_1_8F62C(void *);
extern void fn_1_933D8(fn_14_2C80_Elem *, void *, u16);
extern void fn_80008BA8(void *, void *, u32);
extern void fn_80008BEC(void *, int, u32);
extern void fn_1_128B60(u8 *, u8 *, u8 *, u8 *, u8 *, u8 *, u8 *, u8 *, u8 *, u8 *);
extern s16 fn_1_14F19C(s16, s16, u32);
extern s16 fn_1_14D5CC(s16, u32, u32);
extern s16 fn_1_14D670(void);
extern u32 fn_1_14D6D8(s16);
extern u32 fn_1_151BE8(s16, s16);
extern void fn_1_12B4EC(s16, s16); /* a machine's catalogue entry, filled by fn_1_14E9E4 */
typedef struct PPMachineInfo {
    s16 unk_0;
    s16 kind;
    f32 weight;
    s16 unk_8;
    u8 pad_A[0x6];
} PPMachineInfo; /* a scissor rectangle for a sprite's vertex callback */
typedef struct PPRect {
    s16 x, y, w, h;
} PPRect;
extern void fn_1_14E9E4(int, PPMachineInfo *);
extern char *fn_1_14EA74(s16, char *, s16);
extern s16 fn_1_14F344(s16);
extern void fn_1_4962C(void);
extern u32 fn_1_8D3F8(void *, void *, void *, void *);
extern u16 fn_1_A5DB0(void);
extern u32 fn_80074188(u32, u32, u32, u32);
extern char *lbl_1_data_21078[];
extern char *lbl_1_data_212A8[];
typedef struct PPDisp {
    u8 pad_0[0xB4];
} PPDisp;
extern void fn_1_13EF64(s16, s16, s16, void *, s32, fn_14_1090_Color *, void *, f32);
extern char *fn_1_13F72C(f32, s16, char *);
extern char *fn_1_14EE00(s16, char *, s16);
extern void *fn_1_14F6F8(s16, s16, s16, PPDisp *);
extern char *fn_1_14FEAC(s16, s16, s16, char *, s16);
extern void fn_1_494DC(s32);
extern void fn_1_49644(void);
extern void fn_1_4954C(f32);
extern void fn_1_1380F0(void *);
extern void fn_1_13D02C(void);
extern u32 lbl_801A66C0;
extern s32 fn_1_4C10(void);
extern s32 fn_1_12F228(void);
extern s32 lbl_1_bss_7180C;
extern u32 lbl_1_bss_6EAB4;
extern void fn_1_8F494(fn_14_2C80_Elem *);
extern s16 fn_1_12CB04(s16);
extern void fn_1_426C(s32);
extern void fn_1_14DC68(void *, s16);
extern void fn_1_12C000(void *, s16); /* one ticket reward: kind -1 ends the list; 0 machine part, 1 character, 2-4 parts, 5 BGM, 6 tickets */
typedef struct PPReward {
    s16 kind;
    u8 id;
    u8 pad;
    u16 image;
} PPReward;
struct fn_14_8600_Obj {
    u8 pad_0[0x8];
    struct fn_14_8600_Inner *unk_8;
};
struct fn_14_8600_Inner {
    u8 pad_0[0x50];
    u32 unk_50;
};
struct fn_14_8600_Mgr {
    uptr pad_0[4];
    struct fn_14_8600_Obj *unk_10;
    struct fn_14_8600_Obj *unk_14;
};
extern struct fn_14_8600_Mgr lbl_1_bss_38460;
#if !FZGX_RETAIL_LAYOUT
/* the owner is uptr lbl_1_bss_38460[7] in game_b.c: one pointer per .gma slot, so the view must stay inside it */
_Static_assert(__builtin_offsetof(struct fn_14_8600_Mgr, unk_14) == 5 * sizeof(uptr), "unk_14 is slot 5");
_Static_assert(sizeof(struct fn_14_8600_Mgr) <= 7 * sizeof(uptr), "view fits lbl_1_bss_38460[7]");
#endif
extern void fn_1_47F74(s32);
extern s32 fn_1_F8334(s16);
extern void fn_1_F83F0(s16);
extern void fn_1_F8B50(void);
extern u32 OSGetTick(void);
void fn_14_220(void);
u32 fn_14_268(void);
void fn_14_2A0(void);
void fn_14_2FC(void);
void fn_14_380(void);
void fn_14_900(void);
void fn_14_904(void);
void fn_14_1090(void);
void fn_14_258C(void);
void fn_14_7E04(void);
void fn_14_7EAC(void);
void fn_14_80B4(void);
void fn_14_B398(void);
void fn_14_B400(void);
void fn_14_B480(void);
void fn_14_8600(void);
void fn_14_8A54(void);
void fn_14_A1F4(void);
void fn_14_A244(void);
void fn_14_A2A4(void);
void fn_14_A398(void);
void fn_14_BCDC(void);
void fn_14_BCF8(void);
void fn_14_C4F4(void);
void fn_14_C4F8(void);
void fn_14_C518(void);
void fn_14_C698(void);
void fn_14_C69C(fn_14_1090_Sprite *, f32);
void fn_14_C850(fn_14_1090_Score *, f32);
void fn_14_CC70(s32);
void fn_14_D2EC(s32);
void fn_14_D600(s32);
void fn_14_D914(s32);
void fn_14_315C(u32);
void fn_14_316C(s16 *, s16 *, s16 *);
void fn_14_3230(s16 *arg0, s16 *arg1, s16 *arg2);
s16 fn_14_32DC(s16 *out);
s16 fn_14_3334(s16 *out);
s16 fn_14_3384(s16 *out);
s16 fn_14_33DC(s16 *out);
fn_14_2C80_Elem *fn_14_342C(void);
fn_14_2C80_Elem *fn_14_34A8(void);
char *fn_14_DC6C(s16, s16); /* names of the link states, for the debug display */
extern char *lbl_14_data_200[45]; /* the scenes of the pilot point screen: name, init, main, exit */
extern PPScene lbl_14_data_308[8];
extern char *lbl_14_data_6C8[13][6];
extern char *lbl_14_data_808[6];
extern char *lbl_14_data_828[6];
extern char *lbl_14_data_84C[6];
extern char *lbl_14_data_86C[6];
extern char *lbl_14_data_894[6];
extern char *lbl_14_data_8B4[6];
extern char *lbl_14_data_8D8[6];
extern char *lbl_14_data_8FC[6];
extern char *lbl_14_data_920[6];
extern char *lbl_14_data_944[6];
extern char *lbl_14_data_964[6];
extern char *lbl_14_data_984[6];
extern char *lbl_14_data_9B4[6];
extern char *lbl_14_data_A28[6];
extern char *lbl_14_data_A7C[6];
extern char *lbl_14_data_A9C[6];
extern char *lbl_14_data_AC0[6];
extern char *lbl_14_data_AE0[6];
extern char *lbl_14_data_B4C[6];
extern char *lbl_14_data_B74[6];
extern char *lbl_14_data_BD4[6];
extern char *lbl_14_data_BF8[6];
extern char *lbl_14_data_C54[6];
extern char *lbl_14_data_C9C[6];
extern char *lbl_14_data_D50[6]; /* memory card messages: English, German, French, Spanish, Italian, Japanese */
extern char *lbl_14_data_27FC[29][6];
extern fn_14_2590_Entry lbl_14_data_2AB4[8];
extern fn_14_1090_Sprite lbl_14_data_2AF4;
extern fn_14_1090_Sprite lbl_14_data_2B08[14];
extern fn_14_1090_Score lbl_14_data_2C20[14];
extern fn_14_1090_Row lbl_14_data_2DA8[14];
extern u32 lbl_14_data_2F30;
extern s16 lbl_14_data_2F34;
extern s16 lbl_14_data_2F36;
extern u32 lbl_14_data_2F38;
extern u32 lbl_14_data_2F3C;
extern u32 lbl_14_data_2F40;
extern u32 lbl_14_data_2F44;
extern s32 lbl_14_data_2F48;
extern s32 lbl_14_data_2F4C[6];
extern u32 lbl_14_data_2F64[6];
extern u32 lbl_14_data_2F7C[3];
extern u32 lbl_14_data_2F88[10];
extern s32 lbl_14_bss_0;
extern s32 lbl_14_bss_4;
extern s32 lbl_14_bss_8;
extern s32 lbl_14_bss_C;
extern s32 lbl_14_bss_10;
extern uptr lbl_14_bss_14;
extern uptr lbl_14_bss_18;
extern uptr lbl_14_bss_1C;
extern uptr lbl_14_bss_20;
extern s32 lbl_14_bss_24;
extern s32 lbl_14_bss_28;
extern s32 lbl_14_bss_2C;
extern s32 lbl_14_bss_30;
extern s32 lbl_14_bss_34;
extern s32 lbl_14_bss_38;
extern s32 lbl_14_bss_3C;
extern s32 lbl_14_bss_40;
extern s32 lbl_14_bss_44;
extern s32 lbl_14_bss_48;
extern s32 lbl_14_bss_4C;
extern s32 lbl_14_bss_50;
extern s32 lbl_14_bss_54;
extern char lbl_14_bss_58[0x14];
extern char lbl_14_bss_6C[0x40];
extern char lbl_14_bss_AC[0x40];
extern s32 lbl_14_bss_EC;
extern s32 lbl_14_bss_F0;
extern s32 lbl_14_bss_F4;
extern s32 lbl_14_bss_F8;
extern s32 lbl_14_bss_FC;
extern s32 lbl_14_bss_100;
extern s32 lbl_14_bss_104;
extern s32 lbl_14_bss_108;
extern fn_14_2590_Obj110 lbl_14_bss_110;
extern s16 lbl_14_bss_160;
extern s16 lbl_14_bss_162;
extern s16 lbl_14_bss_164;
extern s16 lbl_14_bss_166;
fn_14_2590_Record lbl_14_bss_180 __attribute__((aligned(32)));
extern StaticDispSet *lbl_14_bss_8340;
extern StaticDispSet *lbl_14_bss_8344;
extern void *lbl_14_bss_8348;
extern void *lbl_14_bss_834C;
extern fn_14_2C80_Rec *lbl_14_bss_8350;
extern fn_14_2C80_Elem lbl_14_bss_8354[3];
#if FZGX_RETAIL_LAYOUT
extern u8 lbl_14_bss_91F4[0x64];
extern u8 lbl_14_bss_9258[0x64];
#else
extern CarPanel lbl_14_bss_91F4[1];
extern CarPanel lbl_14_bss_9258[1];
#endif
extern s32 lbl_14_bss_92BC;
extern s32 lbl_14_bss_92C0;
extern PPCamera lbl_14_bss_92C4;
extern PPRect lbl_14_bss_92E8;
extern PPRect lbl_14_bss_92F0;
extern s32 lbl_14_bss_92F8;
extern PPReward lbl_14_bss_92FC[54];

void _prolog(void);
void _epilog(void);
void fn_14_220(void);
u32 fn_14_268(void);
void fn_14_2A0(void);
void fn_14_2FC(void);
void fn_14_380(void);
void fn_14_900(void);
void fn_14_904(void);
#define PP_FADE(t) PP_CLAMP((f32)((t) - 18.0) / 18.0)
#define PP_CLAMP(v) ((v) < 0.0 ? 0.0 : ((v) > 1.0 ? 1.0 : (v)))
extern s32 lbl_14_bss_10C;
void fn_14_258C(void);
void fn_14_2590(void);
void fn_14_2AFC(void);
void fn_14_2C80(void);
void fn_14_315C(u32 arg0);
void fn_14_316C(s16 *arg0, s16 *arg1, s16 *arg2);
void fn_14_3230(s16 *arg0, s16 *arg1, s16 *arg2);
s16 fn_14_32DC(s16 *out);
s16 fn_14_3334(s16 *out);
s16 fn_14_3384(s16 *out);
s16 fn_14_33DC(s16 *out);
fn_14_2C80_Elem *fn_14_342C(void);
fn_14_2C80_Elem *fn_14_34A8(void);
static inline s32 wrap34(s32 i, s32 min, s32 max);
static inline s32 available34(u32 flags);
u32 fn_14_34FC(void);
s32 fn_14_3AE8(s16 *arg0);
s32 fn_14_3DF0(s16 *arg0);
s32 fn_14_4008(void);
static inline fn_14_2C80_Elem *fn_14_4460_find(void);
s32 fn_14_4460(void);
void fn_14_46D4(s16 x, s16 y, s16 z, s32 mode);
extern void fn_1_495FC(void);
static inline s16 fn_14_58C4_cost(u32 flags);
void fn_14_600C(void);
static inline s32 fn_14_6044_visible(u32 flags);
void fn_14_6044(s16 arg0, s16 arg1);
void fn_14_645C(void);
static inline s16 fn_14_6494_find(void);
static inline s32 fn_14_6494_expired(void);
void fn_14_6494(void);
static inline void fn_14_6758_GetSelected(s16 *pa, s16 *pb, s16 *pc);
static inline void fn_14_6758_GetActive(s16 *pa, s16 *pb, s16 *pc);
static inline void fn_14_6758_GetSelectedLate(s16 *pa, s16 *pb, s16 *pc);
static void draw_card(void);
#define FN_14_7584_CLAMP01(v) ((v) < 0.0f ? 0.0f : ((v) > 1.0f ? 1.0f : (v)))
static inline void fn_14_7584_setup(s32 *edge, f32 *scale, f32 *barAlpha, f32 *textAlpha, f32 edgeScale);
#define FN_14_7584_MIN_SIZE(v) (8.001f > (v) ? 8.001f : (v))
void fn_14_7584(void);
void fn_14_7E04(void);
void fn_14_7EAC(void);
static inline void elems_free(void);
void fn_14_80B4(void);

static inline u8 fn_14_8600_AddGroup(s16 index, u16 type, s32 kind);
void fn_14_8600(void);
extern s32 fn_1_B7E98(s32);
extern void fn_1_50A90(FontDrawPacket *, s32, s32, s32, s32);
extern void fn_1_5233C(void *arg0, void *arg1);
extern void fn_1_49738(void *);
extern void fn_1_49748(f32);
extern void fn_1_A71CC(void);
extern f32 fn_1_A6FE8(void);
extern void fn_1_A7024(f32, f32, f32, f32);
extern void fn_1_56000(u8, u8, u8);
extern void lbl_8006D758(void);
extern void lbl_8006E0A4(PPVec *);
extern void lbl_8006E14C(f32);
extern void fn_80072558(void);
extern void fn_1_556B8(void *);
extern void fn_1_A722C(void);
extern s32 fn_1_F8D10(void);
extern void fn_1_F8D38(s32);
extern void fn_1_56298(f32, f32, f32, f32);
extern void fn_1_55FF0(f32);
extern char *fn_1_7F49C(s16, s16, char *);
extern char *lbl_1_data_2BD54[][6];
extern f32 pp_fade;
extern s16 pp_timer;
extern f32 pp_title_fade; /* Unknown retail object: .data 0x3070, 4 bytes (0.1f). No code or data in any REL refers to it. */
extern f32 lbl_14_data_3070;
extern s32 pp_first; /* Unknown retail object: .bss 0x9440, 4 bytes. No code or data in any REL refers to it. */
extern u32 lbl_14_bss_9440;
extern u8 pp_closed;
extern u8 pp_skip;
extern s16 pp_reward; /* Unknown retail object: .bss 0x9448, 8 bytes. No code or data in any REL refers to it. */
extern s64 lbl_14_bss_9448;
extern u8 pp_frame;
extern s16 lbl_14_bss_9452;
extern s32 lbl_14_bss_9454;
#define MSG(i) lbl_14_data_27FC[i][lbl_801A66B4]
#define KIND lbl_14_bss_92FC[pp_reward].kind
static void draw_bar(f32 scale);
static void draw_frame(f32 alpha, f32 y);
static void draw_box(s16 n); /* Unknown retail object: .rodata 0x314, 4 bytes (colour 00 80 80 FF). No code or data in any REL refers to it. */
extern const fn_14_1090_Color lbl_14_rodata_314;
#define FN_14_8A54_DRAW_MODEL(v, scale) \
    fn_1_A71CC(); \
    fn_1_A7024(45.0f, fn_1_A6FE8(), 0.001f, 100.0f); \
    fn_1_56000(1, 7, 1); \
    lbl_8006D758(); \
    lbl_8006E0A4(v); \
    lbl_8006E14C(scale); \
    fn_80072558(); \
    fn_1_556B8((void *)lbl_14_bss_18); \
    fn_1_56000(1, 3, 1); \
    fn_1_A722C()
void fn_14_8A54(void);
extern void fn_1_48140(s32);
extern u8 fn_1_B7C00(void);
extern s32 fn_1_B7C6C(u32);
extern void fn_1_F7954(void);
extern void fn_1_B7CE4(u32, void *);
extern void fn_1_AA6D8(u32, u32, void *);
extern s32 fn_1_B7CD4(void);
extern u8 lbl_1_bss_718E0;
void fn_14_A3DC(void);
void fn_14_A1F4(void);
void fn_14_A244(void);
void fn_14_A2A4(void);
void fn_14_A398(void);
extern s32 CARDProbeEx(s32, s32 *, s32 *);
extern s32 fn_1_B7EC4(s32);
extern s32 fn_1_B7C5C(void);
extern f32 pp_card_text_fade;
extern f32 pp_card_fade;
extern s16 pp_card_timer;
extern s16 pp_card_delay;
extern s16 pp_card_timeout; /* Unknown retail object: .bss 0x9458, 1 byte. No code or data in any REL refers to it. */
extern u8 lbl_14_bss_9458;
extern u8 lbl_14_bss_9459;
extern u8 lbl_14_bss_945A;
extern u8 lbl_14_bss_945B;
extern u8 lbl_14_bss_945C; /* Unknown retail object: .rodata 0x384, 4 bytes (colour FF FF FF FF). No code or data in any REL refers to it. */
extern const fn_14_1090_Color lbl_14_rodata_384;
#define MSG2(i) lbl_14_data_27FC[i][lbl_801A66B4]
void fn_14_A3DC(void);
typedef struct PPRecord {
    u8 unk_0;
    u8 unk_1;
    u16 unk_2;
    u8 unk_4;
    u8 pad_5[0x3];
    u8 unk_8;
    u8 pad_9[0x15];
} PPRecord;
extern u8 fn_1_128DD8(u8);
extern void fn_1_128E8C(u8, PPRecord *);
extern void fn_1_159AE0(void);
void fn_14_DC90(f32);
extern u16 fn_1_48690(u32);
extern void fn_1_53B14(u8 *, f32, f32, f32, f32, f32);
extern u8 *fn_1_15AC00(void); /* font.c defines it as void (s32); retail compares its f1 result with 500.0f */
extern f32 fn_1_4B040(const char *);
extern u8 fn_1_15B3E8(void);
extern u8 fn_1_15B3F8(void);
extern u8 fn_1_15B408(void);
extern s16 fn_1_14F090(s16, s16); /* sel_static_disp.c defines the 5th to 8th parameters as int and void *; retail passes them sign-extended */
extern void fn_1_1358BC(s16, s16, int, s16, f32, f32, s16, s16, s16, s16, f32);
extern struct { s32 unk_0; } lbl_14_bss_9460;
extern PPRecord lbl_14_bss_9464;
void fn_14_B484(void);
void fn_14_B398(void);
void fn_14_B400(void);
void fn_14_B480(void);

extern f32 lbl_8006D0B4(f32);
void fn_14_BCDC(void);
static inline s32 pp_rand(void);
extern size_t strlen(const char *);
extern char *strncpy(char *, const char *, size_t);
#ifdef __MWERKS__
extern s16 lbl_1_bss_968;
#endif
void fn_14_C4F4(void);
void fn_14_C4F8(void);

void fn_14_C698(void);
void fn_14_C69C(fn_14_1090_Sprite *sprite, f32 t);
extern f32 fn_1_4B068(const char *);
void fn_14_C850(fn_14_1090_Score *score, f32 t);

void fn_14_D2EC(s32 frame);
void fn_14_D600(s32 frame);
void fn_14_D914(s32 frame);
extern char *lbl_14_data_3290[6];
extern char *lbl_14_data_32FC[6];
extern char *lbl_14_data_3370[6];
extern char *lbl_14_data_33F0[6];
extern char *lbl_14_data_3448[6];
extern char *lbl_14_data_34AC[6];
extern char *lbl_14_data_351C[6];
void fn_14_DC28(void);
u8 fn_14_DC2C(void);
char *fn_14_DC6C(s16 group, s16 lang);
extern void fn_1_4D0A0(void);
extern void fn_1_4D10C(fn_14_1090_Color *, f32, f32); /* Unknown retail objects: .rodata 0x4F4..0x514, nine colours. No code or data in any REL refers to them. */
extern const fn_14_1090_Color lbl_14_rodata_4F4[9];
u8 fn_14_DF70(void);
#undef PP_FADE
#undef PP_CLAMP
#undef FN_14_7584_CLAMP01
#undef FN_14_7584_MIN_SIZE
#undef MSG
#undef KIND
#undef FN_14_8A54_DRAW_MODEL
#undef MSG2

/* fzgx:begin fn_14_220 */
void fn_14_220(void) {
    fn_1_435C(lbl_14_bss_1C);
    fn_1_407C();
    fn_1_3CC4();
    fn_1_435C(lbl_14_bss_20);
    fn_1_407C();
}
/* fzgx:end fn_14_220 */

/* fzgx:begin fn_14_268 */
u32 fn_14_268(void) {
    u32 v0;

    lbl_14_bss_0--;
    v0 = lbl_1_bss_8B3A0.unk_124;
    if (v0 + 0x10000 != 0xffff) {
        lbl_1_bss_8B3A0.unk_124 = v0 - 1;
    }
    return v0;
}
/* fzgx:end fn_14_268 */

/* fzgx:begin fn_14_2A0 */
void fn_14_2A0(void) {
    PPScene *scene;
    s32 index;

    scene = lbl_14_data_308;
    index = lbl_1_bss_962;
    scene += index - 173;
    lbl_1_bss_71688 = scene->main;
    lbl_1_bss_7168C = scene->exit;
    scene->init();
}
/* fzgx:end fn_14_2A0 */

/* fzgx:begin fn_14_2AFC */
void fn_14_2AFC(void) {
    StaticDispSet *v0;
    s32 v5;
    s16 loc_10[6];
    s16 loc_C[2];
    s16 loc_A;
    s16 loc_8;
    u8 * t9;
    fn_14_316C(loc_C, &loc_A, &loc_8);
    v0 = lbl_14_bss_8340;
    loc_C[0] = v0[loc_C[0]].records[0].index;
    loc_A = v0[loc_A].records[1].index;
    loc_8 = v0[loc_8].records[2].index;
    fn_14_342C();
    fn_14_3230(loc_C, &loc_A, &loc_8);
    if (loc_C[0] != 15) {
        loc_C[0] = lbl_14_bss_8340[loc_C[0]].records[0].index;
    }
    if (loc_A != 15) {
        loc_A = lbl_14_bss_8340[loc_A].records[1].index;
    }
    if (loc_8 != 15) {
        loc_8 = lbl_14_bss_8340[loc_8].records[2].index;
    }
    fn_14_34A8();
    loc_10[0] = 75;
    loc_10[1] = 75;
    loc_10[2] = 75;
    fn_14_32DC(loc_10);
    loc_10[0] = 75;
    loc_10[1] = 75;
    loc_10[2] = 75;
    loc_10[3] = 75;
    loc_10[4] = 75;
    loc_10[5] = 75;
    fn_14_3334(loc_10);
    loc_10[0] = 41;
    fn_14_3384(loc_10);
    loc_10[0] = 41;
    fn_14_33DC(loc_10);
    v5 = (fn_14_DC2C() & 0xFF) * (0x10000 - 32320);
    t9 = (fn_1_36AD0());
    *(u32 *)((u8 *)t9 + v5) = (*(u32 *)((u8 *)t9 + v5) | 0xC0000000); /* fzgx-allow: A1 bit-set mask, not an address */
}
/* fzgx:end fn_14_2AFC */

/* fzgx:begin fn_14_315C */
void fn_14_315C(u32 arg0) {
    lbl_14_bss_110.unk_4C = arg0;
}
/* fzgx:end fn_14_315C */

/* fzgx:begin fn_14_3230 */
void fn_14_3230(s16 *arg0, s16 *arg1, s16 *arg2) {
    s16 count;
    s16 index;

    index = 0;
    count = 0;

    *arg2 = 15;
    *arg1 = 15;
    *arg0 = 15;

    while (count < sizeof(lbl_14_bss_110.unk_8) / sizeof(lbl_14_bss_110.unk_8[0])) {
        if ((lbl_14_bss_110.unk_8[count].unk_4 & 0x8) && (lbl_14_bss_110.unk_8[count].unk_4 & 0x40)) {
            s16 quotient = index / lbl_14_bss_160;
            switch (quotient) {
            case 0:
                *arg0 = 0;
                break;
            case 1:
                *arg1 = 0;
                break;
            case 2:
                *arg2 = 0;
                break;
            }
        }
        index++, count++;
    }
}
/* fzgx:end fn_14_3230 */

/* fzgx:begin fn_14_32DC */
s16 fn_14_32DC(s16 *out) {
    s16 i;
    s16 count;

    count = 0;
    i = 0;
    while (i < sizeof(lbl_14_bss_110.unk_8) / sizeof(lbl_14_bss_110.unk_8[0])) {
        if ((lbl_14_bss_110.unk_8[i].unk_4 & 0x8) && (lbl_14_bss_110.unk_8[i].unk_4 & 0x40)) {
            out[count++] = lbl_14_bss_110.unk_8[i].unk_0;
        }
        i++;
    }
    return count;
}
/* fzgx:end fn_14_32DC */

/* fzgx:begin fn_14_3334 */
s16 fn_14_3334(s16 *out) {
    s16 i;
    s16 count;

    count = 0;
    i = 0;
    while (i < sizeof(lbl_14_bss_110.unk_8) / sizeof(lbl_14_bss_110.unk_8[0])) {
        if (lbl_14_bss_110.unk_8[i].unk_4 & 0x8) {
            out[count++] = lbl_14_bss_110.unk_8[i].unk_0;
        }
        i++;
    }
    return count;
}
/* fzgx:end fn_14_3334 */

/* fzgx:begin fn_14_3384 */
s16 fn_14_3384(s16 *out) {
    s16 i;
    s16 count;
    u32 flags;

    count = 0;
    i = 0;
    while (i < sizeof(lbl_14_bss_110.unk_8) / sizeof(lbl_14_bss_110.unk_8[0])) {
        flags = lbl_14_bss_110.unk_8[i].unk_4;
        if ((flags & 0x10) && (flags & 0x40)) {
            out[count++] = lbl_14_bss_110.unk_8[i].unk_0;
        }
        i++;
    }
    return count;
}
/* fzgx:end fn_14_3384 */

/* fzgx:begin fn_14_33DC */
s16 fn_14_33DC(s16 *out) {
    s16 i;
    s16 count;

    count = 0;
    i = 0;
    while (i < sizeof(lbl_14_bss_110.unk_8) / sizeof(lbl_14_bss_110.unk_8[0])) {
        if (lbl_14_bss_110.unk_8[i].unk_4 & 0x10) {
            out[count++] = lbl_14_bss_110.unk_8[i].unk_0;
        }
        i++;
    }
    return count;
}
/* fzgx:end fn_14_33DC */

/* fzgx:begin fn_14_342C */
fn_14_2C80_Elem *fn_14_342C(void) {
    fn_14_2C80_Elem *result;
    u32 flags;
    s16 i;
    s16 count;
    s16 target;

    target = lbl_14_bss_110.unk_4;
    result = lbl_14_bss_8354;
    count = 0;

    for (i = 0; i < sizeof(lbl_14_bss_110.unk_8) / sizeof(lbl_14_bss_110.unk_8[0]); i++) {
        flags = lbl_14_bss_110.unk_8[i].unk_4;
        if (flags & 0x10) {
            if ((flags & 0x40) || i == target) {
                result = &lbl_14_bss_8350->unk_0[count];
                break;
            }
            count++;
        }
    }
    return result;
}
/* fzgx:end fn_14_342C */

/* fzgx:begin fn_14_34A8 */
fn_14_2C80_Elem *fn_14_34A8(void) {
    fn_14_2C80_Elem *result;
    u32 flags;
    s16 i;

    result = lbl_14_bss_8350->unk_0;
    i = 0;
    while (i < sizeof(lbl_14_bss_110.unk_8) / sizeof(lbl_14_bss_110.unk_8[0])) {
        flags = lbl_14_bss_110.unk_8[i].unk_4;
        if ((flags & 0x10) && (flags & 0x40)) {
            result = lbl_14_bss_8354;
            break;
        }
        i++;
    }
    return result;
}
/* fzgx:end fn_14_34A8 */

/* fzgx:begin fn_14_600C */
void fn_14_600C(void) {
    fn_80074188(lbl_14_bss_92E8.x, lbl_14_bss_92E8.y, lbl_14_bss_92E8.w, lbl_14_bss_92E8.h);
}
/* fzgx:end fn_14_600C */

/* fzgx:begin fn_14_645C */
void fn_14_645C(void) {
    fn_80074188(lbl_14_bss_92F0.x, lbl_14_bss_92F0.y, lbl_14_bss_92F0.w, lbl_14_bss_92F0.h);
}
/* fzgx:end fn_14_645C */

/* fzgx:begin fn_14_7EAC */
void fn_14_7EAC(void) {
    s32 result;
    s32 t;
    s16 i;
    fn_14_1090_Result local;

    lbl_14_bss_92BC++;
    if (lbl_801A66C0 < 30) {
        result = 1;
    } else if (fn_1_4C10() != 0) {
        if (lbl_14_bss_10C == 0) {
            u16 flags = lbl_1_bss_9F8[lbl_1_bss_8B3A0.unk_9E].unk_8;

            if ((flags >> 8) & 1) {
                lbl_14_bss_10C = 1;
            }
        }
        result = 1;
    } else {
        fn_14_2590_Obj110 *p = &lbl_14_bss_110;

        if (p->unk_48 == -1) {
            t = 1;
        } else if (lbl_801A66A0 - p->unk_48 > p->unk_4C) {
            p->unk_48 = -1;
            t = 1;
        } else {
            t = 0;
        }
        if (t == 0) {
            result = 0;
        } else {
            result = 0;
        }
    }
    if (result == 0) {
        if (lbl_14_bss_92F8 != -1) {
            lbl_1_bss_96A = lbl_14_bss_92F8;
            lbl_14_bss_92F8 = -1;
        } else if ((s16)fn_14_34FC() != 0 || fn_1_12F228() != 0) {
            local.unk_4 = 0;
            local.unk_0 = 0;
            for (i = 0; i < 8u; i++) {
                if (lbl_14_bss_110.unk_8[i].unk_4 & 4) {
                    lbl_14_bss_110.unk_4 = i;
                    break;
                }
            }
            if (lbl_1_bss_7180C != 0 && fn_1_B7F58(&local) != 0) {
                lbl_14_bss_92F8 = 0xB1;
                lbl_1_bss_6EAB4 |= 0x2C;
            } else if ((fn_14_DF70() & 0xFF) == 0) {
                lbl_1_bss_96A = 0xB3;
            } else {
                lbl_1_bss_96A = 0xB0;
            }
            fn_1_12F1E8(0);
        }
    }
}
/* fzgx:end fn_14_7EAC */

/* fzgx:begin fn_14_A1F4 */
void fn_14_A1F4(void) {
    fn_1_48140(151);
    fn_1_48140(141);
    if (lbl_801A66B4 == 5) {
        fn_1_412A0(4);
    } else {
        fn_1_412A0(5);
    }
}
/* fzgx:end fn_14_A1F4 */

/* fzgx:begin fn_14_A244 */
void fn_14_A244(void) {
    fn_1_47F74(151);
    fn_1_12F1E8(4800);
    fn_1_435C(lbl_14_bss_20);
    lbl_14_bss_9452 = fn_1_3F8C("pilotpoint_memcard_disp", (void (*)(void *))fn_14_A3DC, 0, 8);
}
/* fzgx:end fn_14_A244 */

/* fzgx:begin fn_14_A2A4 */
void fn_14_A2A4(void) {
    MemcardRequest cfg;
    u8 state[64];

    fn_1_133DBC(0);
    if (fn_1_B7C00()) {
        return;
    }
    if (fn_1_12F228()) {
        lbl_1_bss_96A = fn_14_DF70() ? 0xB0 : 0xB3;
        return;
    }
    if (fn_1_B7E98(1)) {
        if (fn_1_B7C6C(1) == 0 && lbl_14_bss_9454 == 0) {
            fn_1_F7954();
            fn_1_B7CE4(1, state);
            cfg.unk_0 = 1;
            cfg.unk_8 = state;
            cfg.unk_C = &lbl_1_bss_718E0;
            cfg.unk_4 = 0xA004;
            fn_1_AA6D8(0, 1, &cfg);
            lbl_14_bss_9454 = 1;
            return;
        }
    } else {
        lbl_14_bss_9454 = 0;
    }
    fn_1_B7CD4();
}
/* fzgx:end fn_14_A2A4 */

/* fzgx:begin fn_14_A398 */
void fn_14_A398(void) {
    fn_1_48140(151);
    fn_1_435C(lbl_14_bss_20);
    fn_1_426C(lbl_14_bss_9452);
}
/* fzgx:end fn_14_A398 */

/* fzgx:begin fn_14_B398 */
void fn_14_B398(void) {
    lbl_14_bss_9460.unk_0 = 0;
    lbl_14_bss_0 = 480;
    fn_1_128E8C(fn_1_128DD8(lbl_1_bss_8B3A0.unk_90), &lbl_14_bss_9464);
    fn_1_159AE0();
    fn_1_A2D84(0xA9122800);
}
/* fzgx:end fn_14_B398 */

/* fzgx:begin fn_14_B400 */
void fn_14_B400(void) {
    fn_1_133DBC(0);
    fn_1_13DC54();
    fn_14_B484();
    fn_14_DC90(1.0f);
    if (lbl_14_bss_0 < 420 && ((lbl_1_bss_D58.unk_8 >> 8 & 1) != 0 || lbl_14_bss_0 < 0)) {
        lbl_1_bss_96A = 179;
        lbl_1_bss_6EAB4 |= 44;
    }
}
/* fzgx:end fn_14_B400 */

/* fzgx:begin fn_14_BCDC */
void fn_14_BCDC(void) {
    lbl_14_bss_9460.unk_0 = 0;
    lbl_14_bss_0 = 366;
}
/* fzgx:end fn_14_BCDC */

/* fzgx:begin fn_14_C4F4 */
#ifdef __MWERKS__
#endif
void fn_14_C4F4(void) {
}
/* fzgx:end fn_14_C4F4 */

/* fzgx:begin fn_14_C4F8 */
void fn_14_C4F8(void) {
    lbl_14_bss_0 = 60;
    lbl_1_bss_6EAB4 |= 44;
}
/* fzgx:end fn_14_C4F8 */

/* fzgx:begin fn_14_C698 */
void fn_14_C698(void) {
}
/* fzgx:end fn_14_C698 */

/* fzgx:begin fn_14_C69C */
void fn_14_C69C(fn_14_1090_Sprite *sprite, f32 t) {
    char buf[256];

    if (sprite->y != 0 || 1.0f == t) {
        sprintf(buf, "%s", sprite->names[lbl_801A66B4]);
        fn_1_4AE0C(buf);
        return;
    }
    if (t < 0.6f) {
        f32 len = strlen(sprite->names[lbl_801A66B4]);
        u32 n = len * t;
        strncpy(buf, sprite->names[lbl_801A66B4], n);
        if ((lbl_801A66A0 & 3) < 2) {
            buf[n] = '_';
            buf[n + 1] = 0;
        } else {
            buf[n] = 0;
        }
    } else if ((lbl_801A66A0 & 3) < 2) {
        sprintf(buf, "%s_", sprite->names[lbl_801A66B4]);
    } else {
        sprintf(buf, "%s", sprite->names[lbl_801A66B4]);
    }
    fn_1_4AE0C(buf);
}
/* fzgx:end fn_14_C69C */

/* fzgx:begin fn_14_C850 */
#ifndef FZGX_H_pp_rand
#define FZGX_H_pp_rand
static inline s32 pp_rand(void) {
    lbl_801A63C0 = lbl_801A63C0 * 0x676A4B6B + 0x33CB;
    return (lbl_801A63C0 >> 16) & 0x7FFF;
}
#endif
void fn_14_C850(fn_14_1090_Score *score, f32 t) {
    char buf[2];
    u32 total;
    f32 t2;
    u32 i;
    u32 len;
    u8 c;
    s32 value;
    s32 offset;
    s32 y;
    s32 k;

    if (score != NULL && 0.0f != t) {
        if (1.0f == t || score->cur == 0) {
            fn_1_4955C(score->scale_x, score->scale_y);
            fn_1_4AE0C("%d", score->cur);
            return;
        }
        if (score->y == 0) {
            y = lbl_14_bss_C;
        } else {
            y = score->y;
        }
        t2 = t * t;
        for (k = 0, len = 10; k < 10; k++) {
            if (__fabs((f32)score->cur) < len) {
                len = k + 1;
                break;
            }
            len *= 10;
        }
        if (score->cur < 0) {
            len++;
        }
        total = len;
        total += 1;
        offset = 0;
        i = 0;
        value = __fabs((f32)score->cur);
        while (i < len) {
            if (score->cur < 0 && i == len - 1) {
                c = '-';
            } else {
                c = '0' + value % 10;
                value = value / 10;
            }
            if ((i + 2) / (f32)total < t2) {
                fn_1_496FC(score->x - offset, y);
                fn_1_4955C(score->scale_x, score->scale_y);
                fn_1_4AE0C("%c", c);
                buf[0] = c;
                buf[1] = 0;
                offset = offset + fn_1_4B068(buf);
            } else if ((f32)i / total < t2) {
                fn_1_496FC(score->x - offset, y);
                fn_1_4955C(score->scale_x, score->scale_y);
                c = '0' + pp_rand() % 10;
                fn_1_4AE0C("%c", c);
                buf[0] = c;
                buf[1] = 0;
                offset = offset + fn_1_4B068(buf);
            }
            i++;
        }
    }
}
/* fzgx:end fn_14_C850 */

/* fzgx:begin fn_14_DF70 */
u8 fn_14_DF70(void) {
    PPRecord rec;

    if (lbl_1_bss_8B3A0.unk_0 == 9) {
        return 0;
    }
    fn_1_128E8C(fn_1_128DD8(lbl_1_bss_8B3A0.unk_90), &rec);
    if (rec.unk_0 == 8 && rec.unk_1 == 44 && rec.unk_2 == 287) {
        return 0;
    }
    return 1;
}
#undef PP_FADE
#undef PP_CLAMP
#undef FN_14_7584_CLAMP01
#undef FN_14_7584_MIN_SIZE
#undef MSG
#undef KIND
#undef FN_14_8A54_DRAW_MODEL
#undef MSG2
/* fzgx:end fn_14_DF70 */
