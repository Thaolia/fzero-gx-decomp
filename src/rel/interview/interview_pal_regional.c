/* PAL (GFZP01) regional fragments of rel/interview/interview.c: the USA blocks with the values the PAL retail object carries (data layout offsets,
   source line numbers of assert calls, symbol names of PAL's own data). USA does not build this file. */
#include "types.h"
/* a noprologue block is compiled alone and keeps its own declarations; the whole file takes globals.h's */
#define INTERVIEW_C_PROLOGUE
#include "gcmf_be.h"
#include "rel/main_rel/task_pool.h"
#include "fzgx_interior.h"
#include "layout_check.h"
#include "rel/interview/globals.h"
#include "rel/interview/interview_state.h"
#include "rel/interview/interview_rodata.h"
#include "fzgx_f64_words.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/loadfile.h"
#include "rel/main_rel/game_task.h"
#include "rel/main_rel/stage_object.h"
#include "rel/main_rel/game_slot.h"
#include "rel/main_rel/rob_car.h"
#include "game/main_rel/car_types.h"
#include "fzgx_endian.h"
#include "rel/customize/customize_slot.h"
#include "fzgx_layout.h"
/* The views of the Rob object below sit at its retail offsets; Fn8E7D0Car holds pointers before +0x148,
 * so on the host the same member lies further on: the pads take it from the real type. */
#ifdef __MWERKS__
#define IV_ROB_OFF(ppc, m) (ppc)
#define IV_ROB_SIZE 0x4E0
#else
#define IV_ROB_OFF(ppc, m) ROB_OFFSET(Fn8E7D0Car, m)
#define IV_ROB_SIZE sizeof(Fn8E7D0Car)
#endif
#ifndef __MWERKS__
#define FZGX_TYPEDEF_Obj_17_bss_D8_At0
typedef struct {
    u8 pad_0[IV_ROB_OFF(0x18, unk_18)];
    u32 unk_18;
    u8 pad_1C[IV_ROB_OFF(0x88, unk_88) - IV_ROB_OFF(0x18, unk_18) - 4];
    u32 unk_88;
    u8 pad_8C[IV_ROB_OFF(0xA8, unk_A8) - IV_ROB_OFF(0x88, unk_88) - 4];
    f32 unk_A8;
    f32 unk_AC;
    f32 unk_B0;
} Obj_17_bss_D8_At0;
#define FZGX_TYPEDEF_Obj_17_bss_D8_At8
typedef struct {
    u8 pad_0[IV_ROB_OFF(0xA8, unk_A8)];
    f32 unk_A8;
    f32 unk_AC;
    f32 unk_B0;
} Obj_17_bss_D8_At8;
#define FZGX_TYPEDEF_Obj_17_bss_D8_AtC
typedef struct {
    u8 pad_0[IV_ROB_OFF(0xA8, unk_A8)];
    f32 unk_A8;
    f32 unk_AC;
    f32 unk_B0;
} Obj_17_bss_D8_AtC;
#endif
#include "rel/interview/interview.h"
#include "font.h"
#include "rel/interview/camera_track.h"
/* Retail's data import stores text and halfword tables as big-endian u32 words; a little-endian host
 * swaps each word so the bytes (INTERVIEW_TEXT_WORD) or the halfwords (INTERVIEW_HALF_WORDS) read in order. */
#ifdef __MWERKS__
#define INTERVIEW_TEXT_WORD(w) (w)
#define INTERVIEW_HALF_WORDS(w) (w)
#else
#define INTERVIEW_TEXT_WORD(w) ((((w) & 0xFFU) << 24) | (((w) & 0xFF00U) << 8) | (((w) >> 8) & 0xFF00U) | ((w) >> 24))
#define INTERVIEW_HALF_WORDS(w) ((((w) & 0xFFFFU) << 16) | ((w) >> 16))
#endif
#ifndef __MWERKS__
/* The rows of lbl_17_data_5FB90 .. 61E54 are 0x138 bytes in retail with a 4-byte text pointer last. Here the pointer is
 * eight bytes at the offset the replay text reader (RepMemcardSource) expects, so a row is 0x140 bytes. */
typedef struct fn_17_1798_TextRow { u8 pad_0[0x134]; char *text; } fn_17_1798_TextRow;
#endif
/* stride of the rows fn_17_72C0 loads (0x138 in the file; a real text pointer widens them on the host) */
#if FZGX_RETAIL_LAYOUT
#define IV_TEXT_ROW_SIZE 0x138
#else
#define IV_TEXT_ROW_SIZE sizeof(fn_17_1798_TextRow)
#endif
#include "rel/interview/data/lbl_17_data_5EED4.h"
#include "rel/interview/data/lbl_17_data_5EF68.h"
#include "rel/interview/data/lbl_17_data_5F2A4.h"
#include "rel/interview/data/lbl_17_data_5F61C.h"
#include "rel/interview/data/lbl_17_data_5F968.h"
#include "rel/interview/data/lbl_17_data_5FB0C.h"
#include "rel/interview/data/lbl_17_data_603A4.h"
#include "rel/interview/data/lbl_17_data_60C54.h"
#include "rel/interview/data/lbl_17_data_61518.h"
#include "rel/interview/data/lbl_17_data_61DC0.h"
#include "rel/interview/data/lbl_17_data_62768.h"
#include "rel/interview/data/lbl_17_data_6282C.h"
#include "rel/interview/data/lbl_17_data_6288C.h"
#include "rel/interview/data/lbl_4_data_628E8.h"
#include "rel/interview/data/lbl_4_data_629B8.h"
#include "rel/interview/data/lbl_17_data_62D10.h"
#include "rel/interview/data/lbl_4_data_630C0.h"
#include "rel/interview/data/lbl_4_data_63150.h"
#include "rel/interview/data/lbl_17_data_63E30.h"
#include "sofdec/sj.h"


typedef struct {
    u32 word04;
    f32 float08;
    f32 float0c;
    f32 float10;
    u32 word14[7];
    f32 float30;
    u32 word34;
    u32 word38[5];
    void *ptrs48[3]; /* FontDrawPacket pixels/secondary/vertex_callback */
    u32 word54;
} InterviewParams;

typedef struct {
    u32 unk_0;
    u32 unk_4;
    u32 unk_8;
    u32 unk_C;
    u32 unk_10;
    u32 unk_14;
    f32 unk_18;
    f32 unk_1C;
} PrologRodata;

struct fn_17_8D28_lbl_17_rodata_0 {
    u8 pad_0[0x20];
    f32 unk_20;
    u8 pad_24[0x84];
    f32 unk_A8;
    u8 pad_AC[0x104];
    f32 unk_1B0;
    u8 pad_1B4[0x124];
    f32 unk_2D8;
    f32 unk_2DC;
    f32 unk_2E0;
};

typedef GameSlotTable PrologState; /* the race slot table (game_slot.h): its entries sit at host offsets */

/* lbl_17_bss_10 points at the first entry of that table, whose record pointer widens on LP64: the views of its
 * scalar members take their offsets from the table (retail's 4/5/6 and 0xE under MWCC). */
#define IV_ENTRY0(m) LAYOUT_OFFSETOF(GameSlotTable, entries[0].m)
#define IV_ENTRY1(m) LAYOUT_OFFSETOF(GameSlotTable, entries[1].m)

typedef struct CameraState {
    u8 pad[0x1c];
    f32 value;
} CameraState;

typedef struct CamState {
    u32 unk_0;
    Vec3f eye;
    Vec3f target;
    f32 unk_1C;
    s16 unk_20;
    u8 pad_22[2];
} CamState;

typedef struct IvCamera {
    u8 pad_0[0x1C];
    f32 unk_1C;
} IvCamera;

typedef struct {
    f32 x, y, z;
} fn_17_7A74_Vec;

typedef struct {
    u32 unk_0;
    fn_17_7A74_Vec unk_4;
    fn_17_7A74_Vec unk_10;
    f32 unk_1C;
    s16 unk_20;
} fn_17_7A74_Camera;

typedef struct {
    f32 x, y, z;
} fn_17_7F94_Vec;

typedef struct {
    u32 unk_0;
    fn_17_7F94_Vec unk_4;
    fn_17_7F94_Vec unk_10;
    f32 unk_1C;
    s16 unk_20;
} fn_17_7F94_Camera;

typedef struct {
    u8 unk_0, unk_1, unk_2, unk_3;
    s16 unk_4, unk_6, unk_8, unk_A;
    f32 unk_C, unk_10;
    u8 unk_14, pad_15, unk_16;
    s8 unk_17;
    s16 unk_18;
    u16 pad_1A;
    u32 unk_1C;
} InterviewCfg;

typedef struct IvSound {
    uptr first;
    uptr second;
} IvSound;

/* the block *lbl_1_bss_6EAD0 points to: main_rel's two ADX stream players and their work areas */
typedef struct IvStreams {
    struct ADXTHandle *first;
    struct ADXTHandle *second;
    u32 unk_8;
    u32 unk_C;
    u8 work0[0x4A248];
    u8 work1[0x4A248];
    u8 work2[0x3000];
} IvStreams;

typedef struct IvBss5138 {
    u8 pad[0xE2];
    u8 unk_E2;
} IvBss5138;

typedef struct InterviewTimer {
    u8 pad0[0xE0];
    u8 unk_E0;
    u8 unk_E1;
    u8 unk_E2;
} InterviewTimer;

struct fn_17_9F8_sys {
    u8 pad_0[0xE2];
    u8 unk_E2;
};

typedef struct fn_17_71C0_InterviewState {
    u8 pad[4];
    u32 flags;
} fn_17_71C0_InterviewState;

#include "adx/adxt.h"
#include "rel/main_rel/game_mode.h"

typedef struct {
    u16 unk_0;
    u8 pad_2[0xE];
    u16 unk_10;
    u8 pad_12[0x2];
} fn_17_50F0_Buttons;

typedef signed short fn_17_58E0_s16;

typedef struct fn_17_750C_Child {
    u8 pad_0[0x22];
    s16 unk_22;
    u8 pad_24[0x1C];
    s16 unk_40;
    s16 unk_42;
    s16 unk_44;
} fn_17_750C_Child;

typedef struct fn_17_750C_Interview {
    u32 unk_0;
    u8 pad_4[0xC];
    void *unk_10;
    void *unk_14;
    fn_17_750C_Child child;
} fn_17_750C_Interview;

typedef struct Interview {
    u8 pad_00[0x0c];
    s16 value_0c;
    u8 pad_0e[0x2];
    void *unk_10;
    void *unk_14;
    u8 child[0x40];
    s16 value_58;
} Interview;

typedef struct {u8 pad[IV_ROB_OFF(0x88, unk_88)];s32 index;} Model;

typedef struct fn_17_7098_Interview {
    u32 unk_0;
    u32 unk_4;
    u8 pad_8[4];
    s16 unk_C;
    u8 pad_E[2];
    uptr unk_10;
    uptr unk_14;
} fn_17_7098_Interview;

typedef float fn_17_58E0_f32;

typedef unsigned char fn_17_58E0_u8;

typedef struct IvColor {
fn_17_58E0_u8 r, g, b, a;
} IvColor;

typedef struct {
    u8 r, g, b, a;
} fn_17_2414_Color;

struct VecWords {
    u32 x, y, z;
};

typedef struct InterviewPart {
    u32 flags;
    u8 pad_4[0xC];
    u32 unk_10;
    u8 pad_14[0xC];
} InterviewPart;

typedef struct InterviewModel {
    u8 pad_0[0x18];
    u16 part_count;
    u8 pad_1A[0x26];
    InterviewPart parts[1];
} InterviewModel;

struct fn_17_4214_Arg0 {
    u8 pad_0[IV_ROB_OFF(0x88, unk_88)];
    u32 unk_88;
    u8 pad_8C[IV_ROB_OFF(0xA0, unk_A0) - IV_ROB_OFF(0x88, unk_88) - 4];
    u16 unk_A0;
};

typedef struct {
    f32 x, y, z;
} fn_17_456C_Vec3;

typedef struct {
    s16 unk_0;
    s16 unk_2;
    u32 unk_4;
    u8 unk_8;
    u8 pad_9[0x3];
    u32 unk_C;
    struct {
        s16 unk_0;
        s16 unk_2;
        s16 unk_4;
        u8 pad_6[0x2];
        u32 unk_8;
        u32 unk_C;
    } unk_10;
} fn_17_49DC_Entry;

/* car.c's Car (fn_1_80294 and fn_1_81164 take it): its members move on LP64, so the view is the real type */
typedef Car fn_17_49DC_Model;

typedef struct {
    u32 unk_0;
    u8 pad_4;
    u8 unk_5;
    u8 pad_6;
    u8 unk_7;
    u8 pad_8[0x81A0 - 0x8];
    u8 unk_81A0;
    u8 pad_81A1[0x3];
    u8 unk_81A4;
    u8 pad_81A5[0x7];
    u8 unk_81AC;
    u8 pad_81AD[0x7];
    u8 unk_81B4;
} fn_17_49DC_Machine;

typedef struct {
    fn_17_49DC_Model *unk_0;
    u8 unk_4;
    u8 pad_5[0x3];
    f32 unk_8;
    u32 unk_C;
    u8 pad_10[0x10420 - 0x10];
    void *unk_10420;
    void *unk_10424;
    void *unk_10428;
    void *unk_1042C;
} fn_17_49DC_Projector;

typedef struct IvVec {
    u8 pad_0[0x4C];
    f32 unk_4C;
    f32 unk_50;
} IvVec;

typedef struct IvTextList {
    u32 count;
#if FZGX_RETAIL_LAYOUT
    char *strings;
#else
    u32 strings;
#endif
} IvTextList;

typedef struct IvSlot {
    u16 unk_0;
    u8 pad_2[0x6];
#if !FZGX_RETAIL_LAYOUT
    void *unk_4; /* Fn8E7D0Part's pointer at +4 is inside pad_2 on PowerPC */
#endif
    IvVec *unk_8;
    IvTextList *unk_C;
} IvSlot;

typedef struct fn_17_50F0_IvEntry {
    u8 pad_0[IV_ROB_OFF(0x88, unk_88)];
    u32 unk_88;
    u8 pad_8C[IV_ROB_OFF(0x148, unk_148) - IV_ROB_OFF(0x88, unk_88) - 4];
    IvSlot unk_148;
} fn_17_50F0_IvEntry;

typedef unsigned long fn_17_58E0_u32;

typedef struct fn_17_6C30_InterviewEntry {
    u8 pad[0xC];
    s16 index;
} fn_17_6C30_InterviewEntry;

typedef struct {u8 pad[0xc];s16 index;} Event;

typedef struct InterviewText {
    u8 pad0[0x86];
    u8 text[1];
} InterviewText;

typedef struct fn_17_6F30_InterviewObject {
    u8 pad0[0x14];
    InterviewText *text;
} fn_17_6F30_InterviewObject;

typedef struct fn_17_7020_InterviewText {
    u8 pad0[0x9A];
    u8 text[1];
} fn_17_7020_InterviewText;

typedef struct fn_17_7020_InterviewObject {
    u8 pad0[0x14];
    struct fn_17_7020_InterviewText *text;
} fn_17_7020_InterviewObject;

typedef struct fn_17_613C_InterviewColor {
    u8 r, g, b, a;
} fn_17_613C_InterviewColor;

typedef struct fn_17_613C_InterviewTextParams {
    s32 font;
    f32 x;
    f32 y;
    f32 unk_0C;
    f32 scale_x;
    f32 scale_y;
    u8 pad_18[0x14];
    f32 unk_2C;
    s32 unk_30;
    u8 pad_34[4];
    fn_17_613C_InterviewColor color;
    u8 pad_3C[0xC];
    void *pad_48[3]; /* FontDrawPacket pixels/secondary/vertex_callback */
    u8 pad_54[4];
} fn_17_613C_InterviewTextParams;

struct fn_17_7728_Arg0 {
 f32 unk_0; u8 pad_4[0x1C]; s16 unk_20; s16 unk_22; s16 unk_24; u8 pad_26[2];
 u32 unk_28,unk_2C,unk_30,unk_34,unk_38,unk_3C;
 s16 unk_40,unk_42,unk_44; u8 pad_46[2]; u32 unk_48,unk_4C,unk_50; f32 unk_54,unk_58;
};

typedef struct {
    f32 unk_0;
    u8 pad_4[0x4];
    fn_17_7A74_Vec unk_8;
    fn_17_7A74_Vec unk_14;
    s16 unk_20;
    s16 unk_22;
    s16 unk_24;
    u8 pad_26[0x2];
    fn_17_7A74_Vec unk_28;
    fn_17_7A74_Vec unk_34;
    s16 unk_40;
    s16 unk_42;
    s16 unk_44;
    u8 pad_46[0xE];
    f32 unk_54;
    f32 unk_58;
} fn_17_7A74_State;

typedef struct {
    u32 words[18];
    void *ptrs[3];
    u32 tail;
} Sig_fn_1_51914_fn_1_51914_state;

typedef s64 OSTime;

typedef struct OSCalendarTime {
    s32 sec;
    s32 min;
    s32 hour;
    s32 mday;
    s32 mon;
    s32 year;
    s32 wday;
    s32 yday;
    s32 msec;
    s32 usec;
} OSCalendarTime;
#ifdef __MWERKS__
extern f32 lbl_17_rodata_0[];
#endif
extern u32 lbl_801A6410;
extern s32 lbl_801A66B4;
#ifdef __MWERKS__
extern s16 lbl_1_bss_964;
extern s16 lbl_1_bss_96A;
#endif
extern uptr lbl_1_bss_7167C;
extern uptr lbl_1_bss_71680;
extern uptr lbl_1_bss_71684;
extern void fn_17_23C(void);
extern void fn_17_2B4(void);
extern void fn_17_394(void);
extern void *fn_1_45D0(int, s32, const char *, int);
extern void fn_1_3CF0(void *buf, u32 count);
extern void fn_1_47F74(s32 index);
extern void fn_80008BEC(void *dest, int value, u32 size);
extern void *memset(void *, int, size_t);
extern void fn_1_4A00(s32 enabled, u8 mode, void *value);
extern void fn_1_B724(void *pos, void *at, s16 roll, f32 fov);
extern const f32 lbl_17_rodata_20;
extern void fn_8006CE1C(f32 alpha);
extern void fn_1_48140(int index);
extern uptr fn_1_435C(uptr value);
extern void fn_1_41A8(void);
extern s32 lbl_17_bss_24[4];
extern void fn_17_6C8(void);
extern CameraState* camera_get_state_object(void);
extern uptr lbl_17_bss_10;
extern int sprintf(char *s, const char *format, ...);
extern InterviewCfg lbl_1_bss_58;
extern uptr lbl_1_bss_6EAD0;
extern u8 lbl_1_bss_5138[0xEC];
#ifdef __MWERKS__
extern s16 lbl_1_bss_968;
#endif
extern void fn_17_71C0(fn_17_71C0_InterviewState *self);
extern void fn_17_3F0(void);
extern void fn_1_9724C(void *rob);
extern void fn_8004BF0C(ADXTHandle *arg0, s32 arg1);
extern s32 fn_1_C24A4(void);
extern u8 fn_1_B7C00(void);
extern int fn_1_4C10(void);
extern void fn_1_A2A70(u32 arg0, s32 arg1);
extern void ADXT_Stop(ADXTHandle *handle);
extern void fn_1_3FDA8(uptr arg0, uptr arg1);
extern u8 fn_1_3FC9C(void);
extern u32 fn_1_FA088(void);
extern uptr fn_1_FA0A0(void);
extern u32 fn_1_FA004(void);
extern uptr fn_1_FA01C(void);
extern void fzgx_touch(const void *);
extern u8 lbl_1_bss_25E98;
extern u8 lbl_1_bss_D58[0x18];
extern char *lbl_1_data_20B14[];
extern void fn_17_9F8(void);
extern void fn_1_A8EB0(int arg0, int arg1);
extern void fn_1_A8E78(const char *);
extern void fn_1_A8F40(u8 arg0);
extern void fn_1_A8DD4(const char *format, ...);
extern s16 fn_1_12C930(s16 arg0);
extern s16 fn_1_12C710(int arg);
extern void *fn_1_7F49C(s16 arg0, s16 arg1, void *arg2);
extern void fn_17_750C(fn_17_750C_Interview *interview);
extern void fn_17_1DA4(void);
extern void fn_17_2414(void);
extern void fn_17_74C0(Interview *interview);
extern void fn_1_154F1C(void);
extern void fn_1_154F74(u32 x, u32 y);
extern void fn_1_154F88(f32 value);
extern void fn_1_154F98(u32 value);
extern void fn_1_154FD8(void);
extern void fn_1_154ED0(void *src);
extern void fn_1_97204(void *arg0, void *arg1);
extern void fn_1_49410(void);
extern void fn_1_495B0(u32 value);
extern void fn_1_49590(f32 value);
extern void fn_1_A1588(void *h, u8 track);
extern void fn_1_A2E24(u32 arg0, u32 arg1, s32 arg2);
extern void fn_1_A2D84(u32 arg0);
extern void fn_1_15B654(void);
extern void fn_17_7098(fn_17_7098_Interview *interview);
extern uptr fn_1_FA5E0(s16 arg0, u8 arg1);
extern void fn_1_FA5A8(s16 index, u8 bit);
extern void fn_1_495FC(void);
extern void fn_1_4954C(f32 value);
extern void fn_1_495C8(u8 value);
extern void fn_1_495A0(f32 value);
extern void fn_1_4955C(f32 value1, f32 value2);
extern void fn_1_496FC(f32 value1, f32 value2);
extern f32 fn_1_4B068(const char *text);
extern void fn_1_49738(void *value);
extern void fn_1_5233C(void *arg0, void *arg1);
extern void fn_1_49748(f32 value);
extern void fn_1_4AF10(const char *text);
extern u32 fn_1_4AEC0(u32 value);
extern void fn_1_50A90(void *arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4);
extern void fn_1_49614(void);
extern void fn_17_2D5C(uptr, uptr);
extern void fn_1_46B4(int heap, void *ptr, const char *file, int line);
extern uptr fn_17_72C0(u32);
extern void fn_1_154FC0(void);
extern void fn_1_154FA8(void);
extern void camera_disable_flags(void);
extern void fn_17_1798(void);
extern void fn_1_FA650(void);
extern void fn_17_3270(uptr, uptr);
extern struct VecWords lbl_17_rodata_D4;
extern f32 lbl_17_rodata_E0[54];
extern void fn_1_A0680(void);
extern void fn_1_41048(void);
extern void fn_17_3C5C(void);
extern void fn_17_424C(void);
extern u32 fn_1_7BA08(u16 maxLights, u16 maxSpecs, u16 maxSets);
extern s32 fn_1_3F8C(char *name, void *func, void *arg, u32 priority);
extern void fn_1_7BA48(u8 *buf);
extern void fn_1_7BAF8(u8 *buf);
extern void fn_17_3090(void);
extern void fn_17_71DC(void);
extern void fn_17_3160(void);
extern void fn_17_72BC(void);
extern void fn_17_38C4(void);
extern void fn_17_334C(void);
extern void fn_17_49DC(void);
extern void lbl_8006D758(void);
extern void mathutil_mtxA_rotate_y(s16 angle);
extern void mathutil_mtxA_rotate_x(s16 angle);
extern void lbl_8006E1B0(void *,void *);
extern void fn_80074CF4(f32 arg0, f32 arg1, f32 arg2);
extern void camera_set_state_flag(u8 value);
extern void fn_17_7F94(void);
extern ADXTHandle *fn_8004CD70(s32 arg0, void *arg1, s32 arg2);
extern void fn_80051E64(void *adxt, void *work, u32 size);
extern void fn_1_154E4C(void);
extern void fn_1_C2454(void);
extern void fn_17_50F0(void);
extern void fn_17_3E08(void);
extern void fn_17_4540(void);
extern void fn_17_49B8(void);
extern void fn_17_3410(void);
extern void fn_17_4E50(void);
extern void fn_17_5C24(void);
extern const f32 lbl_17_rodata_3C;
extern const f32 lbl_17_rodata_24;
extern void fn_17_58E0(void);
extern void fn_17_456C(void);
extern void fn_17_5FA8(void);
extern void fn_17_802C(void);
extern void fn_80051E30(void *adxt);
extern void fn_1_A0AA4(void);
extern void fn_17_416C(void);
extern void fn_17_4858(void);
extern void fn_17_49BC(void);
extern uptr lbl_17_bss_C;
extern void fn_1_410A0(void);
extern void fn_17_602C(void);
extern f32 lbl_8006D21C(u32);
extern void fzgx_sink(void *);
extern void fzgx_sink_f(f32);
extern f32 lbl_8006D188(s16 angle);
extern s8 fn_1_A5DC4(void);
extern u32 lbl_801A66A0;
extern void fn_80072558(void);
extern void fn_1_556B8(void *value);
extern void *fn_1_4630(u32, u32, void *, u32);
extern void fn_1_8F198(u8 *, s32, u32, u32);
extern void fn_1_934CC(u8 *, u8 *, void *);
extern void fn_1_12A2B8(u32 value);
extern s16 fn_1_97F1C(u8 *, s16);
extern void fn_1_8E728(u8 *, u8);
extern void fn_1_92530(void *arg0);
#ifdef __MWERKS__
extern u8 fn_17_1794__fzgx_offset_0[];
extern u8 fn_17_2938__fzgx_offset_0[];
extern u8 fn_17_2B9C__fzgx_offset_0[];
extern u8 fn_17_2D24__fzgx_offset_0[];
extern u8 fn_17_C9C__fzgx_offset_0[];
extern u8 fn_17_DB4__fzgx_offset_0[];
extern u8 lbl_17_data_10098__fzgx_offset_0[];
extern u8 lbl_17_data_1014__fzgx_offset_0[];
extern u8 lbl_17_data_102E4__fzgx_offset_0[];
extern u8 lbl_17_data_105D8__fzgx_offset_0[];
extern u8 lbl_17_data_10824__fzgx_offset_0[];
extern u8 lbl_17_data_10A1C__fzgx_offset_0[];
extern u8 lbl_17_data_10D10__fzgx_offset_0[];
extern u8 lbl_17_data_10F5C__fzgx_offset_0[];
extern u8 lbl_17_data_11250__fzgx_offset_0[];
extern u8 lbl_17_data_115EC__fzgx_offset_0[];
extern u8 lbl_17_data_11838__fzgx_offset_0[];
extern u8 lbl_17_data_11A84__fzgx_offset_0[];
extern u8 lbl_17_data_11D24__fzgx_offset_0[];
extern u8 lbl_17_data_11F1C__fzgx_offset_0[];
extern u8 lbl_17_data_12264__fzgx_offset_0[];
extern u8 lbl_17_data_1245C__fzgx_offset_0[];
extern u8 lbl_17_data_1260__fzgx_offset_0[];
extern u8 lbl_17_data_127A4__fzgx_offset_0[];
extern u8 lbl_17_data_12A44__fzgx_offset_0[];
extern u8 lbl_17_data_12CE4__fzgx_offset_0[];
extern u8 lbl_17_data_12EDC__fzgx_offset_0[];
extern u8 lbl_17_data_13080__fzgx_offset_0[];
extern u8 lbl_17_data_13278__fzgx_offset_0[];
extern u8 lbl_17_data_134C4__fzgx_offset_0[];
extern u8 lbl_17_data_13710__fzgx_offset_0[];
extern u8 lbl_17_data_139B0__fzgx_offset_0[];
extern u8 lbl_17_data_13CF8__fzgx_offset_0[];
extern u8 lbl_17_data_13F44__fzgx_offset_0[];
extern u8 lbl_17_data_14190__fzgx_offset_0[];
extern u8 lbl_17_data_143DC__fzgx_offset_0[];
extern u8 lbl_17_data_14820__fzgx_offset_0[];
extern u8 lbl_17_data_14A6C__fzgx_offset_0[];
extern u8 lbl_17_data_14AC__fzgx_offset_0[];
extern u8 lbl_17_data_14CB8__fzgx_offset_0[];
extern u8 lbl_17_data_14F58__fzgx_offset_0[];
extern u8 lbl_17_data_1524C__fzgx_offset_0[];
extern u8 lbl_17_data_15540__fzgx_offset_0[];
extern u8 lbl_17_data_156E4__fzgx_offset_0[];
extern u8 lbl_17_data_15834__fzgx_offset_0[];
extern u8 lbl_17_data_159D8__fzgx_offset_0[];
extern u8 lbl_17_data_15B28__fzgx_offset_0[];
extern u8 lbl_17_data_15C78__fzgx_offset_0[];
extern u8 lbl_17_data_15EC4__fzgx_offset_0[];
extern u8 lbl_17_data_16068__fzgx_offset_0[];
extern u8 lbl_17_data_16260__fzgx_offset_0[];
extern u8 lbl_17_data_16404__fzgx_offset_0[];
extern u8 lbl_17_data_165A8__fzgx_offset_0[];
extern u8 lbl_17_data_167F4__fzgx_offset_0[];
extern u8 lbl_17_data_16A94__fzgx_offset_0[];
extern u8 lbl_17_data_16D34__fzgx_offset_0[];
extern u8 lbl_17_data_16ED8__fzgx_offset_0[];
extern u8 lbl_17_data_170D0__fzgx_offset_0[];
extern u8 lbl_17_data_1731C__fzgx_offset_0[];
extern u8 lbl_17_data_174C__fzgx_offset_0[];
extern u8 lbl_17_data_175BC__fzgx_offset_0[];
extern u8 lbl_17_data_17760__fzgx_offset_0[];
extern u8 lbl_17_data_17904__fzgx_offset_0[];
extern u8 lbl_17_data_17A54__fzgx_offset_0[];
extern u8 lbl_17_data_17BF8__fzgx_offset_0[];
extern u8 lbl_17_data_17E44__fzgx_offset_0[];
extern u8 lbl_17_data_180E4__fzgx_offset_0[];
extern u8 lbl_17_data_182DC__fzgx_offset_0[];
extern u8 lbl_17_data_18528__fzgx_offset_0[];
extern u8 lbl_17_data_18870__fzgx_offset_0[];
extern u8 lbl_17_data_18C0C__fzgx_offset_0[];
extern u8 lbl_17_data_18EAC__fzgx_offset_0[];
extern u8 lbl_17_data_1929C__fzgx_offset_0[];
extern u8 lbl_17_data_196E0__fzgx_offset_0[];
extern u8 lbl_17_data_19B24__fzgx_offset_0[];
extern u8 lbl_17_data_19DC4__fzgx_offset_0[];
extern u8 lbl_17_data_19F14__fzgx_offset_0[];
extern u8 lbl_17_data_1A064__fzgx_offset_0[];
extern u8 lbl_17_data_1A208__fzgx_offset_0[];
extern u8 lbl_17_data_1A358__fzgx_offset_0[];
extern u8 lbl_17_data_1A40__fzgx_offset_0[];
extern u8 lbl_17_data_1A4A8__fzgx_offset_0[];
extern u8 lbl_17_data_1A4__fzgx_offset_0[];
extern u8 lbl_17_data_1A6F4__fzgx_offset_0[];
extern u8 lbl_17_data_1A898__fzgx_offset_0[];
extern u8 lbl_17_data_1AA90__fzgx_offset_0[];
extern u8 lbl_17_data_1AC34__fzgx_offset_0[];
extern u8 lbl_17_data_1AED4__fzgx_offset_0[];
extern u8 lbl_17_data_1B1C8__fzgx_offset_0[];
extern u8 lbl_17_data_1B4BC__fzgx_offset_0[];
extern u8 lbl_17_data_1B7B0__fzgx_offset_0[];
extern u8 lbl_17_data_1B9FC__fzgx_offset_0[];
extern u8 lbl_17_data_1BC9C__fzgx_offset_0[];
extern u8 lbl_17_data_1BEE8__fzgx_offset_0[];
extern u8 lbl_17_data_1C0E0__fzgx_offset_0[];
extern u8 lbl_17_data_1C2D8__fzgx_offset_0[];
extern u8 lbl_17_data_1C524__fzgx_offset_0[];
extern u8 lbl_17_data_1C71C__fzgx_offset_0[];
extern u8 lbl_17_data_1C968__fzgx_offset_0[];
extern u8 lbl_17_data_1CB0C__fzgx_offset_0[];
extern u8 lbl_17_data_1CD04__fzgx_offset_0[];
extern u8 lbl_17_data_1CEA8__fzgx_offset_0[];
extern u8 lbl_17_data_1D0A0__fzgx_offset_0[];
extern u8 lbl_17_data_1D244__fzgx_offset_0[];
extern u8 lbl_17_data_1D490__fzgx_offset_0[];
extern u8 lbl_17_data_1D730__fzgx_offset_0[];
extern u8 lbl_17_data_1DA78__fzgx_offset_0[];
extern u8 lbl_17_data_1DEBC__fzgx_offset_0[];
extern u8 lbl_17_data_1E108__fzgx_offset_0[];
extern u8 lbl_17_data_1E30__fzgx_offset_0[];
extern u8 lbl_17_data_1E3FC__fzgx_offset_0[];
extern u8 lbl_17_data_1E5A0__fzgx_offset_0[];
extern u8 lbl_17_data_1E744__fzgx_offset_0[];
extern u8 lbl_17_data_1E93C__fzgx_offset_0[];
extern u8 lbl_17_data_1EAE0__fzgx_offset_0[];
extern u8 lbl_17_data_1ECD8__fzgx_offset_0[];
extern u8 lbl_17_data_1EED0__fzgx_offset_0[];
extern u8 lbl_17_data_1F11C__fzgx_offset_0[];
extern u8 lbl_17_data_1F368__fzgx_offset_0[];
extern u8 lbl_17_data_1F5B4__fzgx_offset_0[];
extern u8 lbl_17_data_1F854__fzgx_offset_0[];
extern u8 lbl_17_data_1FAA0__fzgx_offset_0[];
extern u8 lbl_17_data_1FD94__fzgx_offset_0[];
extern u8 lbl_17_data_1FFE0__fzgx_offset_0[];
extern u8 lbl_17_data_20280__fzgx_offset_0[];
extern u8 lbl_17_data_204CC__fzgx_offset_0[];
extern u8 lbl_17_data_20868__fzgx_offset_0[];
extern u8 lbl_17_data_209B8__fzgx_offset_0[];
extern u8 lbl_17_data_20B5C__fzgx_offset_0[];
extern u8 lbl_17_data_20D00__fzgx_offset_0[];
extern u8 lbl_17_data_20EA4__fzgx_offset_0[];
extern u8 lbl_17_data_21048__fzgx_offset_0[];
extern u8 lbl_17_data_211EC__fzgx_offset_0[];
extern u8 lbl_17_data_2124__fzgx_offset_0[];
extern u8 lbl_17_data_21390__fzgx_offset_0[];
extern u8 lbl_17_data_215DC__fzgx_offset_0[];
extern u8 lbl_17_data_2187C__fzgx_offset_0[];
extern u8 lbl_17_data_21B1C__fzgx_offset_0[];
extern u8 lbl_17_data_21E10__fzgx_offset_0[];
extern u8 lbl_17_data_22104__fzgx_offset_0[];
extern u8 lbl_17_data_222FC__fzgx_offset_0[];
extern u8 lbl_17_data_22548__fzgx_offset_0[];
extern u8 lbl_17_data_2283C__fzgx_offset_0[];
extern u8 lbl_17_data_22ADC__fzgx_offset_0[];
extern u8 lbl_17_data_22C2C__fzgx_offset_0[];
extern u8 lbl_17_data_22D7C__fzgx_offset_0[];
extern u8 lbl_17_data_23070__fzgx_offset_0[];
extern u8 lbl_17_data_23268__fzgx_offset_0[];
extern u8 lbl_17_data_23460__fzgx_offset_0[];
extern u8 lbl_17_data_235B0__fzgx_offset_0[];
extern u8 lbl_17_data_237FC__fzgx_offset_0[];
extern u8 lbl_17_data_239A0__fzgx_offset_0[];
extern u8 lbl_17_data_23C40__fzgx_offset_0[];
extern u8 lbl_17_data_23E38__fzgx_offset_0[];
extern u8 lbl_17_data_24030__fzgx_offset_0[];
extern u8 lbl_17_data_242D0__fzgx_offset_0[];
extern u8 lbl_17_data_24618__fzgx_offset_0[];
extern u8 lbl_17_data_246C__fzgx_offset_0[];
extern u8 lbl_17_data_24810__fzgx_offset_0[];
extern u8 lbl_17_data_24A08__fzgx_offset_0[];
extern u8 lbl_17_data_24C00__fzgx_offset_0[];
extern u8 lbl_17_data_24DA4__fzgx_offset_0[];
extern u8 lbl_17_data_24EF4__fzgx_offset_0[];
extern u8 lbl_17_data_25098__fzgx_offset_0[];
extern u8 lbl_17_data_2523C__fzgx_offset_0[];
extern u8 lbl_17_data_25488__fzgx_offset_0[];
extern u8 lbl_17_data_25680__fzgx_offset_0[];
extern u8 lbl_17_data_25920__fzgx_offset_0[];
extern u8 lbl_17_data_25B18__fzgx_offset_0[];
extern u8 lbl_17_data_25CBC__fzgx_offset_0[];
extern u8 lbl_17_data_25F08__fzgx_offset_0[];
extern u8 lbl_17_data_26154__fzgx_offset_0[];
extern u8 lbl_17_data_263A0__fzgx_offset_0[];
extern u8 lbl_17_data_26598__fzgx_offset_0[];
extern u8 lbl_17_data_26934__fzgx_offset_0[];
extern u8 lbl_17_data_26BD4__fzgx_offset_0[];
extern u8 lbl_17_data_26E20__fzgx_offset_0[];
extern u8 lbl_17_data_26F70__fzgx_offset_0[];
extern u8 lbl_17_data_270C0__fzgx_offset_0[];
extern u8 lbl_17_data_27264__fzgx_offset_0[];
extern u8 lbl_17_data_2745C__fzgx_offset_0[];
extern u8 lbl_17_data_27600__fzgx_offset_0[];
extern u8 lbl_17_data_2760__fzgx_offset_0[];
extern u8 lbl_17_data_277F8__fzgx_offset_0[];
extern u8 lbl_17_data_27A44__fzgx_offset_0[];
extern u8 lbl_17_data_27C90__fzgx_offset_0[];
extern u8 lbl_17_data_27EDC__fzgx_offset_0[];
extern u8 lbl_17_data_28224__fzgx_offset_0[];
extern u8 lbl_17_data_2841C__fzgx_offset_0[];
extern u8 lbl_17_data_286BC__fzgx_offset_0[];
extern u8 lbl_17_data_288B4__fzgx_offset_0[];
extern u8 lbl_17_data_28B54__fzgx_offset_0[];
extern u8 lbl_17_data_28D4C__fzgx_offset_0[];
extern u8 lbl_17_data_28EF0__fzgx_offset_0[];
extern u8 lbl_17_data_29190__fzgx_offset_0[];
extern u8 lbl_17_data_29334__fzgx_offset_0[];
extern u8 lbl_17_data_2952C__fzgx_offset_0[];
extern u8 lbl_17_data_296D0__fzgx_offset_0[];
extern u8 lbl_17_data_29970__fzgx_offset_0[];
extern u8 lbl_17_data_29B68__fzgx_offset_0[];
extern u8 lbl_17_data_29FAC__fzgx_offset_0[];
extern u8 lbl_17_data_2A1F8__fzgx_offset_0[];
extern u8 lbl_17_data_2A444__fzgx_offset_0[];
extern u8 lbl_17_data_2A54__fzgx_offset_0[];
extern u8 lbl_17_data_2A738__fzgx_offset_0[];
extern u8 lbl_17_data_2A9D8__fzgx_offset_0[];
extern u8 lbl_17_data_2AC78__fzgx_offset_0[];
extern u8 lbl_17_data_2AE70__fzgx_offset_0[];
extern u8 lbl_17_data_2B0BC__fzgx_offset_0[];
extern u8 lbl_17_data_2B308__fzgx_offset_0[];
extern u8 lbl_17_data_2B554__fzgx_offset_0[];
extern u8 lbl_17_data_2B89C__fzgx_offset_0[];
extern u8 lbl_17_data_2BA40__fzgx_offset_0[];
extern u8 lbl_17_data_2BC38__fzgx_offset_0[];
extern u8 lbl_17_data_2BDDC__fzgx_offset_0[];
extern u8 lbl_17_data_2C124__fzgx_offset_0[];
extern u8 lbl_17_data_2C3C4__fzgx_offset_0[];
extern u8 lbl_17_data_2C760__fzgx_offset_0[];
extern u8 lbl_17_data_2CA00__fzgx_offset_0[];
extern u8 lbl_17_data_2CA0__fzgx_offset_0[];
extern u8 lbl_17_data_2CCA0__fzgx_offset_0[];
extern u8 lbl_17_data_2CE98__fzgx_offset_0[];
extern u8 lbl_17_data_2D138__fzgx_offset_0[];
extern u8 lbl_17_data_2D330__fzgx_offset_0[];
extern u8 lbl_17_data_2D4D4__fzgx_offset_0[];
extern u8 lbl_17_data_2D81C__fzgx_offset_0[];
extern u8 lbl_17_data_2DB10__fzgx_offset_0[];
extern u8 lbl_17_data_2DD5C__fzgx_offset_0[];
extern u8 lbl_17_data_2E0F8__fzgx_offset_0[];
extern u8 lbl_17_data_2E2F0__fzgx_offset_0[];
extern u8 lbl_17_data_2E4E8__fzgx_offset_0[];
extern u8 lbl_17_data_2E6E0__fzgx_offset_0[];
extern u8 lbl_17_data_2E8D8__fzgx_offset_0[];
extern u8 lbl_17_data_2E98__fzgx_offset_0[];
extern u8 lbl_17_data_2EA7C__fzgx_offset_0[];
extern u8 lbl_17_data_2EC74__fzgx_offset_0[];
extern u8 lbl_17_data_2EE6C__fzgx_offset_0[];
extern u8 lbl_17_data_2F0B8__fzgx_offset_0[];
extern u8 lbl_17_data_2F3AC__fzgx_offset_0[];
extern u8 lbl_17_data_2F4__fzgx_offset_0[];
extern u8 lbl_17_data_2F6A0__fzgx_offset_0[];
extern u8 lbl_17_data_2F940__fzgx_offset_0[];
extern u8 lbl_17_data_2FC34__fzgx_offset_0[];
extern u8 lbl_17_data_2FF28__fzgx_offset_0[];
extern u8 lbl_17_data_3021C__fzgx_offset_0[];
extern u8 lbl_17_data_30468__fzgx_offset_0[];
extern u8 lbl_17_data_305B8__fzgx_offset_0[];
extern u8 lbl_17_data_307B0__fzgx_offset_0[];
extern u8 lbl_17_data_309A8__fzgx_offset_0[];
extern u8 lbl_17_data_30AF8__fzgx_offset_0[];
extern u8 lbl_17_data_30D44__fzgx_offset_0[];
extern u8 lbl_17_data_30E4__fzgx_offset_0[];
extern u8 lbl_17_data_30EE8__fzgx_offset_0[];
extern u8 lbl_17_data_311DC__fzgx_offset_0[];
extern u8 lbl_17_data_31380__fzgx_offset_0[];
extern u8 lbl_17_data_315CC__fzgx_offset_0[];
extern u8 lbl_17_data_31818__fzgx_offset_0[];
extern u8 lbl_17_data_31A64__fzgx_offset_0[];
extern u8 lbl_17_data_31D04__fzgx_offset_0[];
extern u8 lbl_17_data_31EFC__fzgx_offset_0[];
extern u8 lbl_17_data_32148__fzgx_offset_0[];
extern u8 lbl_17_data_32394__fzgx_offset_0[];
extern u8 lbl_17_data_32688__fzgx_offset_0[];
extern u8 lbl_17_data_32880__fzgx_offset_0[];
extern u8 lbl_17_data_32A24__fzgx_offset_0[];
extern u8 lbl_17_data_32BC8__fzgx_offset_0[];
extern u8 lbl_17_data_32E68__fzgx_offset_0[];
extern u8 lbl_17_data_33060__fzgx_offset_0[];
extern u8 lbl_17_data_33204__fzgx_offset_0[];
extern u8 lbl_17_data_3330__fzgx_offset_0[];
extern u8 lbl_17_data_33450__fzgx_offset_0[];
extern u8 lbl_17_data_33648__fzgx_offset_0[];
extern u8 lbl_17_data_337EC__fzgx_offset_0[];
extern u8 lbl_17_data_33A38__fzgx_offset_0[];
extern u8 lbl_17_data_33C84__fzgx_offset_0[];
extern u8 lbl_17_data_33ED0__fzgx_offset_0[];
extern u8 lbl_17_data_3411C__fzgx_offset_0[];
extern u8 lbl_17_data_342C0__fzgx_offset_0[];
extern u8 lbl_17_data_3465C__fzgx_offset_0[];
extern u8 lbl_17_data_348FC__fzgx_offset_0[];
extern u8 lbl_17_data_34A4C__fzgx_offset_0[];
extern u8 lbl_17_data_34B9C__fzgx_offset_0[];
extern u8 lbl_17_data_34D40__fzgx_offset_0[];
extern u8 lbl_17_data_34F38__fzgx_offset_0[];
extern u8 lbl_17_data_35184__fzgx_offset_0[];
extern u8 lbl_17_data_3528__fzgx_offset_0[];
extern u8 lbl_17_data_35328__fzgx_offset_0[];
extern u8 lbl_17_data_35574__fzgx_offset_0[];
extern u8 lbl_17_data_35868__fzgx_offset_0[];
extern u8 lbl_17_data_35B08__fzgx_offset_0[];
extern u8 lbl_17_data_35D00__fzgx_offset_0[];
extern u8 lbl_17_data_35FA0__fzgx_offset_0[];
extern u8 lbl_17_data_361EC__fzgx_offset_0[];
extern u8 lbl_17_data_364E0__fzgx_offset_0[];
extern u8 lbl_17_data_367D4__fzgx_offset_0[];
extern u8 lbl_17_data_36A20__fzgx_offset_0[];
extern u8 lbl_17_data_36D14__fzgx_offset_0[];
extern u8 lbl_17_data_36F60__fzgx_offset_0[];
extern u8 lbl_17_data_37104__fzgx_offset_0[];
extern u8 lbl_17_data_373A4__fzgx_offset_0[];
extern u8 lbl_17_data_37644__fzgx_offset_0[];
extern u8 lbl_17_data_3774__fzgx_offset_0[];
extern u8 lbl_17_data_3783C__fzgx_offset_0[];
extern u8 lbl_17_data_37A34__fzgx_offset_0[];
extern u8 lbl_17_data_37C80__fzgx_offset_0[];
extern u8 lbl_17_data_37E24__fzgx_offset_0[];
extern u8 lbl_17_data_3816C__fzgx_offset_0[];
extern u8 lbl_17_data_383B8__fzgx_offset_0[];
extern u8 lbl_17_data_38604__fzgx_offset_0[];
extern u8 lbl_17_data_388F8__fzgx_offset_0[];
extern u8 lbl_17_data_38B44__fzgx_offset_0[];
extern u8 lbl_17_data_38DE4__fzgx_offset_0[];
extern u8 lbl_17_data_39084__fzgx_offset_0[];
extern u8 lbl_17_data_39324__fzgx_offset_0[];
extern u8 lbl_17_data_394C8__fzgx_offset_0[];
extern u8 lbl_17_data_3966C__fzgx_offset_0[];
extern u8 lbl_17_data_398B8__fzgx_offset_0[];
extern u8 lbl_17_data_39A5C__fzgx_offset_0[];
extern u8 lbl_17_data_39DA4__fzgx_offset_0[];
extern u8 lbl_17_data_39F9C__fzgx_offset_0[];
extern u8 lbl_17_data_3A38C__fzgx_offset_0[];
extern u8 lbl_17_data_3A584__fzgx_offset_0[];
extern u8 lbl_17_data_3A68__fzgx_offset_0[];
extern u8 lbl_17_data_3A77C__fzgx_offset_0[];
extern u8 lbl_17_data_3A9C8__fzgx_offset_0[];
extern u8 lbl_17_data_3ACBC__fzgx_offset_0[];
extern u8 lbl_17_data_3AF08__fzgx_offset_0[];
extern u8 lbl_17_data_3B154__fzgx_offset_0[];
extern u8 lbl_17_data_3B34C__fzgx_offset_0[];
extern u8 lbl_17_data_3B598__fzgx_offset_0[];
extern u8 lbl_17_data_3B790__fzgx_offset_0[];
extern u8 lbl_17_data_3B988__fzgx_offset_0[];
extern u8 lbl_17_data_3BB80__fzgx_offset_0[];
extern u8 lbl_17_data_3BD78__fzgx_offset_0[];
extern u8 lbl_17_data_3C06C__fzgx_offset_0[];
extern u8 lbl_17_data_3C2B8__fzgx_offset_0[];
extern u8 lbl_17_data_3C504__fzgx_offset_0[];
extern u8 lbl_17_data_3C750__fzgx_offset_0[];
extern u8 lbl_17_data_3C9F0__fzgx_offset_0[];
extern u8 lbl_17_data_3CB4__fzgx_offset_0[];
extern u8 lbl_17_data_3CC3C__fzgx_offset_0[];
extern u8 lbl_17_data_3CE88__fzgx_offset_0[];
extern u8 lbl_17_data_3D128__fzgx_offset_0[];
extern u8 lbl_17_data_3D470__fzgx_offset_0[];
extern u8 lbl_17_data_3D710__fzgx_offset_0[];
extern u8 lbl_17_data_3DA04__fzgx_offset_0[];
extern u8 lbl_17_data_3DBFC__fzgx_offset_0[];
extern u8 lbl_17_data_3DEF0__fzgx_offset_0[];
extern u8 lbl_17_data_3E094__fzgx_offset_0[];
extern u8 lbl_17_data_3E238__fzgx_offset_0[];
extern u8 lbl_17_data_3E4D8__fzgx_offset_0[];
extern u8 lbl_17_data_3E724__fzgx_offset_0[];
extern u8 lbl_17_data_3EA6C__fzgx_offset_0[];
extern u8 lbl_17_data_3EDB4__fzgx_offset_0[];
extern u8 lbl_17_data_3F000__fzgx_offset_0[];
extern u8 lbl_17_data_3F00__fzgx_offset_0[];
extern u8 lbl_17_data_3F24C__fzgx_offset_0[];
extern u8 lbl_17_data_3F498__fzgx_offset_0[];
extern u8 lbl_17_data_3F834__fzgx_offset_0[];
extern u8 lbl_17_data_3FA80__fzgx_offset_0[];
extern u8 lbl_17_data_3FDC8__fzgx_offset_0[];
extern u8 lbl_17_data_400BC__fzgx_offset_0[];
extern u8 lbl_17_data_40308__fzgx_offset_0[];
extern u8 lbl_17_data_40554__fzgx_offset_0[];
extern u8 lbl_17_data_406F8__fzgx_offset_0[];
extern u8 lbl_17_data_4089C__fzgx_offset_0[];
extern u8 lbl_17_data_409EC__fzgx_offset_0[];
extern u8 lbl_17_data_40BE4__fzgx_offset_0[];
extern u8 lbl_17_data_40DDC__fzgx_offset_0[];
extern u8 lbl_17_data_40F8__fzgx_offset_0[];
extern u8 lbl_17_data_40FD4__fzgx_offset_0[];
extern u8 lbl_17_data_41178__fzgx_offset_0[];
extern u8 lbl_17_data_41370__fzgx_offset_0[];
extern u8 lbl_17_data_415BC__fzgx_offset_0[];
extern u8 lbl_17_data_41808__fzgx_offset_0[];
extern u8 lbl_17_data_41AA8__fzgx_offset_0[];
extern u8 lbl_17_data_41DF0__fzgx_offset_0[];
extern u8 lbl_17_data_4203C__fzgx_offset_0[];
extern u8 lbl_17_data_422DC__fzgx_offset_0[];
extern u8 lbl_17_data_4257C__fzgx_offset_0[];
extern u8 lbl_17_data_4281C__fzgx_offset_0[];
extern u8 lbl_17_data_42B10__fzgx_offset_0[];
extern u8 lbl_17_data_42CB4__fzgx_offset_0[];
extern u8 lbl_17_data_42E58__fzgx_offset_0[];
extern u8 lbl_17_data_430A4__fzgx_offset_0[];
extern u8 lbl_17_data_43248__fzgx_offset_0[];
extern u8 lbl_17_data_43440__fzgx_offset_0[];
extern u8 lbl_17_data_4344__fzgx_offset_0[];
extern u8 lbl_17_data_435E4__fzgx_offset_0[];
extern u8 lbl_17_data_43788__fzgx_offset_0[];
extern u8 lbl_17_data_439D4__fzgx_offset_0[];
extern u8 lbl_17_data_43B78__fzgx_offset_0[];
extern u8 lbl_17_data_43D70__fzgx_offset_0[];
extern u8 lbl_17_data_43F14__fzgx_offset_0[];
extern u8 lbl_17_data_441B4__fzgx_offset_0[];
extern u8 lbl_17_data_44454__fzgx_offset_0[];
extern u8 lbl_17_data_446A0__fzgx_offset_0[];
extern u8 lbl_17_data_448EC__fzgx_offset_0[];
extern u8 lbl_17_data_44B8C__fzgx_offset_0[];
extern u8 lbl_17_data_44D84__fzgx_offset_0[];
extern u8 lbl_17_data_44F7C__fzgx_offset_0[];
extern u8 lbl_17_data_45174__fzgx_offset_0[];
extern u8 lbl_17_data_4536C__fzgx_offset_0[];
extern u8 lbl_17_data_45708__fzgx_offset_0[];
extern u8 lbl_17_data_45900__fzgx_offset_0[];
extern u8 lbl_17_data_45C48__fzgx_offset_0[];
extern u8 lbl_17_data_45E40__fzgx_offset_0[];
extern u8 lbl_17_data_45E4__fzgx_offset_0[];
extern u8 lbl_17_data_45FE4__fzgx_offset_0[];
extern u8 lbl_17_data_46230__fzgx_offset_0[];
extern u8 lbl_17_data_46524__fzgx_offset_0[];
extern u8 lbl_17_data_4671C__fzgx_offset_0[];
extern u8 lbl_17_data_46A64__fzgx_offset_0[];
extern u8 lbl_17_data_46C5C__fzgx_offset_0[];
extern u8 lbl_17_data_46E54__fzgx_offset_0[];
extern u8 lbl_17_data_470F4__fzgx_offset_0[];
extern u8 lbl_17_data_47244__fzgx_offset_0[];
extern u8 lbl_17_data_47394__fzgx_offset_0[];
extern u8 lbl_17_data_47688__fzgx_offset_0[];
extern u8 lbl_17_data_4782C__fzgx_offset_0[];
extern u8 lbl_17_data_47A24__fzgx_offset_0[];
extern u8 lbl_17_data_47D18__fzgx_offset_0[];
extern u8 lbl_17_data_47FB8__fzgx_offset_0[];
extern u8 lbl_17_data_481B0__fzgx_offset_0[];
extern u8 lbl_17_data_483FC__fzgx_offset_0[];
extern u8 lbl_17_data_4869C__fzgx_offset_0[];
extern u8 lbl_17_data_4884__fzgx_offset_0[];
extern u8 lbl_17_data_48894__fzgx_offset_0[];
extern u8 lbl_17_data_48C30__fzgx_offset_0[];
extern u8 lbl_17_data_48F78__fzgx_offset_0[];
extern u8 lbl_17_data_492C0__fzgx_offset_0[];
extern u8 lbl_17_data_494B8__fzgx_offset_0[];
extern u8 lbl_17_data_49704__fzgx_offset_0[];
extern u8 lbl_17_data_498FC__fzgx_offset_0[];
extern u8 lbl_17_data_49AF4__fzgx_offset_0[];
extern u8 lbl_17_data_49D40__fzgx_offset_0[];
extern u8 lbl_17_data_49EE4__fzgx_offset_0[];
extern u8 lbl_17_data_4A0DC__fzgx_offset_0[];
extern u8 lbl_17_data_4A328__fzgx_offset_0[];
extern u8 lbl_17_data_4A5C8__fzgx_offset_0[];
extern u8 lbl_17_data_4A868__fzgx_offset_0[];
extern u8 lbl_17_data_4AAB4__fzgx_offset_0[];
extern u8 lbl_17_data_4ACAC__fzgx_offset_0[];
extern u8 lbl_17_data_4AF4C__fzgx_offset_0[];
extern u8 lbl_17_data_4B294__fzgx_offset_0[];
extern u8 lbl_17_data_4B534__fzgx_offset_0[];
extern u8 lbl_17_data_4B78__fzgx_offset_0[];
extern u8 lbl_17_data_4B7D4__fzgx_offset_0[];
extern u8 lbl_17_data_4BA74__fzgx_offset_0[];
extern u8 lbl_17_data_4BD14__fzgx_offset_0[];
extern u8 lbl_17_data_4C008__fzgx_offset_0[];
extern u8 lbl_17_data_4C200__fzgx_offset_0[];
extern u8 lbl_17_data_4C3A4__fzgx_offset_0[];
extern u8 lbl_17_data_4C644__fzgx_offset_0[];
extern u8 lbl_17_data_4C9E0__fzgx_offset_0[];
extern u8 lbl_17_data_4CD28__fzgx_offset_0[];
extern u8 lbl_17_data_4D118__fzgx_offset_0[];
extern u8 lbl_17_data_4D310__fzgx_offset_0[];
extern u8 lbl_17_data_4D508__fzgx_offset_0[];
extern u8 lbl_17_data_4D70__fzgx_offset_0[];
extern u8 lbl_17_data_4D850__fzgx_offset_0[];
extern u8 lbl_17_data_4DC40__fzgx_offset_0[];
extern u8 lbl_17_data_4DDE4__fzgx_offset_0[];
extern u8 lbl_17_data_4E1D4__fzgx_offset_0[];
extern u8 lbl_17_data_4E5C4__fzgx_offset_0[];
extern u8 lbl_17_data_4E960__fzgx_offset_0[];
extern u8 lbl_17_data_4EC00__fzgx_offset_0[];
extern u8 lbl_17_data_4EDA4__fzgx_offset_0[];
extern u8 lbl_17_data_4EF9C__fzgx_offset_0[];
extern u8 lbl_17_data_4F1E8__fzgx_offset_0[];
extern u8 lbl_17_data_4F434__fzgx_offset_0[];
extern u8 lbl_17_data_4F62C__fzgx_offset_0[];
extern u8 lbl_17_data_4F824__fzgx_offset_0[];
extern u8 lbl_17_data_4FA70__fzgx_offset_0[];
extern u8 lbl_17_data_4FBC__fzgx_offset_0[];
extern u8 lbl_17_data_4FDB8__fzgx_offset_0[];
extern u8 lbl_17_data_50004__fzgx_offset_0[];
extern u8 lbl_17_data_502A4__fzgx_offset_0[];
extern u8 lbl_17_data_50544__fzgx_offset_0[];
extern u8 lbl_17_data_50790__fzgx_offset_0[];
extern u8 lbl_17_data_509DC__fzgx_offset_0[];
extern u8 lbl_17_data_50DCC__fzgx_offset_0[];
extern u8 lbl_17_data_51018__fzgx_offset_0[];
extern u8 lbl_17_data_510C__fzgx_offset_0[];
extern u8 lbl_17_data_512B8__fzgx_offset_0[];
extern u8 lbl_17_data_5145C__fzgx_offset_0[];
extern u8 lbl_17_data_516FC__fzgx_offset_0[];
extern u8 lbl_17_data_518F4__fzgx_offset_0[];
extern u8 lbl_17_data_51B40__fzgx_offset_0[];
extern u8 lbl_17_data_51DE0__fzgx_offset_0[];
extern u8 lbl_17_data_52080__fzgx_offset_0[];
extern u8 lbl_17_data_52278__fzgx_offset_0[];
extern u8 lbl_17_data_5256C__fzgx_offset_0[];
extern u8 lbl_17_data_525C__fzgx_offset_0[];
extern u8 lbl_17_data_52764__fzgx_offset_0[];
extern u8 lbl_17_data_52AAC__fzgx_offset_0[];
extern u8 lbl_17_data_52CF8__fzgx_offset_0[];
extern u8 lbl_17_data_52EF0__fzgx_offset_0[];
extern u8 lbl_17_data_53238__fzgx_offset_0[];
extern u8 lbl_17_data_53430__fzgx_offset_0[];
extern u8 lbl_17_data_53724__fzgx_offset_0[];
extern u8 lbl_17_data_539C4__fzgx_offset_0[];
extern u8 lbl_17_data_53C10__fzgx_offset_0[];
extern u8 lbl_17_data_53DB4__fzgx_offset_0[];
extern u8 lbl_17_data_54000__fzgx_offset_0[];
extern u8 lbl_17_data_5400__fzgx_offset_0[];
extern u8 lbl_17_data_540__fzgx_offset_0[];
extern u8 lbl_17_data_541A4__fzgx_offset_0[];
extern u8 lbl_17_data_5439C__fzgx_offset_0[];
extern u8 lbl_17_data_54594__fzgx_offset_0[];
extern u8 lbl_17_data_54834__fzgx_offset_0[];
extern u8 lbl_17_data_54A80__fzgx_offset_0[];
extern u8 lbl_17_data_54D20__fzgx_offset_0[];
extern u8 lbl_17_data_54FC0__fzgx_offset_0[];
extern u8 lbl_17_data_55260__fzgx_offset_0[];
extern u8 lbl_17_data_5550__fzgx_offset_0[];
extern u8 lbl_17_data_555A8__fzgx_offset_0[];
extern u8 lbl_17_data_558F0__fzgx_offset_0[];
extern u8 lbl_17_data_55BE4__fzgx_offset_0[];
extern u8 lbl_17_data_55F2C__fzgx_offset_0[];
extern u8 lbl_17_data_56220__fzgx_offset_0[];
extern u8 lbl_17_data_56370__fzgx_offset_0[];
extern u8 lbl_17_data_56514__fzgx_offset_0[];
extern u8 lbl_17_data_566B8__fzgx_offset_0[];
extern u8 lbl_17_data_5685C__fzgx_offset_0[];
extern u8 lbl_17_data_56A54__fzgx_offset_0[];
extern u8 lbl_17_data_56BA4__fzgx_offset_0[];
extern u8 lbl_17_data_56D9C__fzgx_offset_0[];
extern u8 lbl_17_data_56F40__fzgx_offset_0[];
extern u8 lbl_17_data_56F4__fzgx_offset_0[];
extern u8 lbl_17_data_57138__fzgx_offset_0[];
extern u8 lbl_17_data_57330__fzgx_offset_0[];
extern u8 lbl_17_data_574D4__fzgx_offset_0[];
extern u8 lbl_17_data_57678__fzgx_offset_0[];
extern u8 lbl_17_data_57870__fzgx_offset_0[];
extern u8 lbl_17_data_57ABC__fzgx_offset_0[];
extern u8 lbl_17_data_57D08__fzgx_offset_0[];
extern u8 lbl_17_data_57F54__fzgx_offset_0[];
extern u8 lbl_17_data_580A4__fzgx_offset_0[];
extern u8 lbl_17_data_581F4__fzgx_offset_0[];
extern u8 lbl_17_data_583EC__fzgx_offset_0[];
extern u8 lbl_17_data_5853C__fzgx_offset_0[];
extern u8 lbl_17_data_58788__fzgx_offset_0[];
extern u8 lbl_17_data_5898__fzgx_offset_0[];
extern u8 lbl_17_data_589D4__fzgx_offset_0[];
extern u8 lbl_17_data_58BCC__fzgx_offset_0[];
extern u8 lbl_17_data_58D70__fzgx_offset_0[];
extern u8 lbl_17_data_58F68__fzgx_offset_0[];
extern u8 lbl_17_data_59160__fzgx_offset_0[];
extern u8 lbl_17_data_59400__fzgx_offset_0[];
extern u8 lbl_17_data_5964C__fzgx_offset_0[];
extern u8 lbl_17_data_59844__fzgx_offset_0[];
extern u8 lbl_17_data_59A90__fzgx_offset_0[];
extern u8 lbl_17_data_59CDC__fzgx_offset_0[];
extern u8 lbl_17_data_59F7C__fzgx_offset_0[];
extern u8 lbl_17_data_5A120__fzgx_offset_0[];
extern u8 lbl_17_data_5A2C4__fzgx_offset_0[];
extern u8 lbl_17_data_5A4BC__fzgx_offset_0[];
extern u8 lbl_17_data_5A660__fzgx_offset_0[];
extern u8 lbl_17_data_5A804__fzgx_offset_0[];
extern u8 lbl_17_data_5A90__fzgx_offset_0[];
extern u8 lbl_17_data_5A9FC__fzgx_offset_0[];
extern u8 lbl_17_data_5AC9C__fzgx_offset_0[];
extern u8 lbl_17_data_5AFE4__fzgx_offset_0[];
extern u8 lbl_17_data_5B230__fzgx_offset_0[];
extern u8 lbl_17_data_5B4D0__fzgx_offset_0[];
extern u8 lbl_17_data_5B770__fzgx_offset_0[];
extern u8 lbl_17_data_5BA10__fzgx_offset_0[];
extern u8 lbl_17_data_5BCB0__fzgx_offset_0[];
extern u8 lbl_17_data_5BF50__fzgx_offset_0[];
extern u8 lbl_17_data_5C298__fzgx_offset_0[];
extern u8 lbl_17_data_5C34__fzgx_offset_0[];
extern u8 lbl_17_data_5C490__fzgx_offset_0[];
extern u8 lbl_17_data_5C634__fzgx_offset_0[];
extern u8 lbl_17_data_5C82C__fzgx_offset_0[];
extern u8 lbl_17_data_5CA24__fzgx_offset_0[];
extern u8 lbl_17_data_5CC70__fzgx_offset_0[];
extern u8 lbl_17_data_5CE68__fzgx_offset_0[];
extern u8 lbl_17_data_5D108__fzgx_offset_0[];
extern u8 lbl_17_data_5D3A8__fzgx_offset_0[];
extern u8 lbl_17_data_5D69C__fzgx_offset_0[];
extern u8 lbl_17_data_5D93C__fzgx_offset_0[];
extern u8 lbl_17_data_5DC30__fzgx_offset_0[];
extern u8 lbl_17_data_5DD8__fzgx_offset_0[];
extern u8 lbl_17_data_5E074__fzgx_offset_0[];
extern u8 lbl_17_data_5E368__fzgx_offset_0[];
extern u8 lbl_17_data_5E608__fzgx_offset_0[];
extern u8 lbl_17_data_5E8A8__fzgx_offset_0[];
extern u8 lbl_17_data_5EAF4__fzgx_offset_0[];
extern u8 lbl_17_data_5EE90__fzgx_offset_0[];
extern u8 lbl_17_data_5EEA4__fzgx_offset_0[];
extern u8 lbl_17_data_5EEB0__fzgx_offset_0[];
extern u8 lbl_17_data_5EEBC__fzgx_offset_0[];
extern u8 lbl_17_data_5EEC8__fzgx_offset_0[];
extern u8 lbl_17_data_5EED4__fzgx_offset_0[];
extern u8 lbl_17_data_5EF04__fzgx_offset_0[];
extern u8 lbl_17_data_5EF28__fzgx_offset_0[];
extern u8 lbl_17_data_5EF38__fzgx_offset_0[];
extern u8 lbl_17_data_5EF48__fzgx_offset_0[];
extern u8 lbl_17_data_5EF58__fzgx_offset_0[];
extern u8 lbl_17_data_5EF68__fzgx_offset_0[];
extern u8 lbl_17_data_5EFA0__fzgx_offset_0[];
extern u8 lbl_17_data_5EFDC__fzgx_offset_0[];
extern u8 lbl_17_data_5F034__fzgx_offset_0[];
extern u8 lbl_17_data_5F080__fzgx_offset_0[];
extern u8 lbl_17_data_5F0D4__fzgx_offset_0[];
extern u8 lbl_17_data_5F134__fzgx_offset_0[];
extern u8 lbl_17_data_5F180__fzgx_offset_0[];
extern u8 lbl_17_data_5F184__fzgx_offset_0[];
extern u8 lbl_17_data_5F188__fzgx_offset_0[];
extern u8 lbl_17_data_5F18C__fzgx_offset_0[];
extern u8 lbl_17_data_5F190__fzgx_offset_0[];
extern u8 lbl_17_data_5F1C0__fzgx_offset_0[];
extern u8 lbl_17_data_5F1FC__fzgx_offset_0[];
extern u8 lbl_17_data_5F22C__fzgx_offset_0[];
extern u8 lbl_17_data_5F25C__fzgx_offset_0[];
extern u8 lbl_17_data_5F2A4__fzgx_offset_0[];
extern u8 lbl_17_data_5F368__fzgx_offset_0[];
extern u8 lbl_17_data_5F3B4__fzgx_offset_0[];
extern u8 lbl_17_data_5F410__fzgx_offset_0[];
extern u8 lbl_17_data_5F468__fzgx_offset_0[];
extern u8 lbl_17_data_5F4AC__fzgx_offset_0[];
extern u8 lbl_17_data_5F508__fzgx_offset_0[];
extern u8 lbl_17_data_5F54C__fzgx_offset_0[];
extern u8 lbl_17_data_5F588__fzgx_offset_0[];
extern u8 lbl_17_data_5F5D8__fzgx_offset_0[];
extern u8 lbl_17_data_5F61C__fzgx_offset_0[];
extern u8 lbl_17_data_5F6DC__fzgx_offset_0[];
extern u8 lbl_17_data_5F734__fzgx_offset_0[];
extern u8 lbl_17_data_5F774__fzgx_offset_0[];
extern u8 lbl_17_data_5F7B8__fzgx_offset_0[];
extern u8 lbl_17_data_5F7C__fzgx_offset_0[];
extern u8 lbl_17_data_5F828__fzgx_offset_0[];
extern u8 lbl_17_data_5F870__fzgx_offset_0[];
extern u8 lbl_17_data_5F8B8__fzgx_offset_0[];
extern u8 lbl_17_data_5F8EC__fzgx_offset_0[];
extern u8 lbl_17_data_5F924__fzgx_offset_0[];
extern u8 lbl_17_data_5F968__fzgx_offset_0[];
extern u8 lbl_17_data_5FA14__fzgx_offset_0[];
extern u8 lbl_17_data_5FA9C__fzgx_offset_0[];
extern u8 lbl_17_data_5FAB8__fzgx_offset_0[];
extern u8 lbl_17_data_5FAD4__fzgx_offset_0[];
extern u8 lbl_17_data_5FAF0__fzgx_offset_0[];
extern u8 lbl_17_data_5FB0C__fzgx_offset_0[];
extern u8 lbl_17_data_602E0__fzgx_offset_0[];
extern u8 lbl_17_data_603A4__fzgx_offset_0[];
extern u8 lbl_17_data_60BA4__fzgx_offset_0[];
extern u8 lbl_17_data_60C54__fzgx_offset_0[];
extern u8 lbl_17_data_61468__fzgx_offset_0[];
extern u8 lbl_17_data_61518__fzgx_offset_0[];
extern u8 lbl_17_data_61D2C__fzgx_offset_0[];
extern u8 lbl_17_data_61DC0__fzgx_offset_0[];
extern u8 lbl_17_data_625A4__fzgx_offset_0[];
extern u8 lbl_17_data_625C4__fzgx_offset_0[];
extern u8 lbl_17_data_625EC__fzgx_offset_0[];
extern u8 lbl_17_data_6260C__fzgx_offset_0[];
extern u8 lbl_17_data_62638__fzgx_offset_0[];
extern u8 lbl_17_data_62654__fzgx_offset_0[];
extern u8 lbl_17_data_6267C__fzgx_offset_0[];
extern u8 lbl_17_data_626B0__fzgx_offset_0[];
extern u8 lbl_17_data_626D4__fzgx_offset_0[];
extern u8 lbl_17_data_62700__fzgx_offset_0[];
extern u8 lbl_17_data_6270__fzgx_offset_0[];
extern u8 lbl_17_data_62718__fzgx_offset_0[];
extern u8 lbl_17_data_62728__fzgx_offset_0[];
extern u8 lbl_17_data_62738__fzgx_offset_0[];
extern u8 lbl_17_data_62748__fzgx_offset_0[];
extern u8 lbl_17_data_62758__fzgx_offset_0[];
extern u8 lbl_17_data_62768__fzgx_offset_0[];
extern u8 lbl_17_data_627B8__fzgx_offset_0[];
extern u8 lbl_17_data_627CC__fzgx_offset_0[];
extern u8 lbl_17_data_627E4__fzgx_offset_0[];
extern u8 lbl_17_data_627FC__fzgx_offset_0[];
extern u8 lbl_17_data_62814__fzgx_offset_0[];
extern u8 lbl_17_data_62844__fzgx_offset_0[];
extern u8 lbl_17_data_6284C__fzgx_offset_0[];
extern u8 lbl_17_data_6285C__fzgx_offset_0[];
extern u8 lbl_17_data_6286C__fzgx_offset_0[];
extern u8 lbl_17_data_6287C__fzgx_offset_0[];
extern u8 lbl_17_data_628A4__fzgx_offset_0[];
extern u8 lbl_17_data_628AC__fzgx_offset_0[];
extern u8 lbl_17_data_628B8__fzgx_offset_0[];
extern u8 lbl_17_data_628C8__fzgx_offset_0[];
extern u8 lbl_17_data_628D4__fzgx_offset_0[];
extern u8 lbl_17_data_628E0__fzgx_offset_0[];
extern u8 lbl_17_data_62978__fzgx_offset_0[];
extern u8 lbl_17_data_62988__fzgx_offset_0[];
extern u8 lbl_17_data_62998__fzgx_offset_0[];
extern u8 lbl_17_data_629A8__fzgx_offset_0[];
extern u8 lbl_17_data_62A18__fzgx_offset_0[];
extern u8 lbl_17_data_62A20__fzgx_offset_0[];
extern u8 lbl_17_data_62A28__fzgx_offset_0[];
extern u8 lbl_17_data_62A30__fzgx_offset_0[];
extern u8 lbl_17_data_62CDC__fzgx_offset_0[];
extern u8 lbl_17_data_62CE4__fzgx_offset_0[];
extern u8 lbl_17_data_62CEC__fzgx_offset_0[];
extern u8 lbl_17_data_62CF4__fzgx_offset_0[];
extern u8 lbl_17_data_62CFC__fzgx_offset_0[];
extern u8 lbl_17_data_62D04__fzgx_offset_0[];
extern u8 lbl_17_data_62D10__fzgx_offset_0[];
extern u8 lbl_17_data_6309C__fzgx_offset_0[];
extern u8 lbl_17_data_630A8__fzgx_offset_0[];
extern u8 lbl_17_data_630B0__fzgx_offset_0[];
extern u8 lbl_17_data_630B8__fzgx_offset_0[];
extern u8 lbl_17_data_630D0__fzgx_offset_0[];
extern u8 lbl_17_data_630D8__fzgx_offset_0[];
extern u8 lbl_17_data_630E0__fzgx_offset_0[];
extern u8 lbl_17_data_630E8__fzgx_offset_0[];
extern u8 lbl_17_data_630F0__fzgx_offset_0[];
extern u8 lbl_17_data_630F8__fzgx_offset_0[];
extern u8 lbl_17_data_63100__fzgx_offset_0[];
extern u8 lbl_17_data_63108__fzgx_offset_0[];
extern u8 lbl_17_data_63110__fzgx_offset_0[];
extern u8 lbl_17_data_63118__fzgx_offset_0[];
extern u8 lbl_17_data_63120__fzgx_offset_0[];
extern u8 lbl_17_data_63128__fzgx_offset_0[];
extern u8 lbl_17_data_63130__fzgx_offset_0[];
extern u8 lbl_17_data_63138__fzgx_offset_0[];
extern u8 lbl_17_data_63140__fzgx_offset_0[];
extern u8 lbl_17_data_63148__fzgx_offset_0[];
extern u8 lbl_17_data_63E1C__fzgx_offset_0[];
extern u8 lbl_17_data_63E24__fzgx_offset_0[];
extern u8 lbl_17_data_6468__fzgx_offset_0[];
extern u8 lbl_17_data_6708__fzgx_offset_0[];
extern u8 lbl_17_data_6900__fzgx_offset_0[];
extern u8 lbl_17_data_6AF8__fzgx_offset_0[];
extern u8 lbl_17_data_6D44__fzgx_offset_0[];
extern u8 lbl_17_data_6E4__fzgx_offset_0[];
extern u8 lbl_17_data_6F90__fzgx_offset_0[];
extern u8 lbl_17_data_71DC__fzgx_offset_0[];
extern u8 lbl_17_data_747C__fzgx_offset_0[];
extern u8 lbl_17_data_76C8__fzgx_offset_0[];
extern u8 lbl_17_data_7A64__fzgx_offset_0[];
extern u8 lbl_17_data_7CB0__fzgx_offset_0[];
extern u8 lbl_17_data_7EA8__fzgx_offset_0[];
extern u8 lbl_17_data_8148__fzgx_offset_0[];
extern u8 lbl_17_data_83E8__fzgx_offset_0[];
extern u8 lbl_17_data_8634__fzgx_offset_0[];
extern u8 lbl_17_data_8928__fzgx_offset_0[];
extern u8 lbl_17_data_8C70__fzgx_offset_0[];
extern u8 lbl_17_data_8DC__fzgx_offset_0[];
extern u8 lbl_17_data_8F64__fzgx_offset_0[];
extern u8 lbl_17_data_9258__fzgx_offset_0[];
extern u8 lbl_17_data_95A0__fzgx_offset_0[];
extern u8 lbl_17_data_98E8__fzgx_offset_0[];
extern u8 lbl_17_data_9B34__fzgx_offset_0[];
extern u8 lbl_17_data_9CD8__fzgx_offset_0[];
extern u8 lbl_17_data_9ED0__fzgx_offset_0[];
extern u8 lbl_17_data_A0C8__fzgx_offset_0[];
extern u8 lbl_17_data_A314__fzgx_offset_0[];
extern u8 lbl_17_data_A5B4__fzgx_offset_0[];
extern u8 lbl_17_data_A854__fzgx_offset_0[];
extern u8 lbl_17_data_ABF0__fzgx_offset_0[];
extern u8 lbl_17_data_AE3C__fzgx_offset_0[];
extern u8 lbl_17_data_B184__fzgx_offset_0[];
extern u8 lbl_17_data_B424__fzgx_offset_0[];
extern u8 lbl_17_data_B61C__fzgx_offset_0[];
extern u8 lbl_17_data_B7C__fzgx_offset_0[];
extern u8 lbl_17_data_B910__fzgx_offset_0[];
extern u8 lbl_17_data_BC04__fzgx_offset_0[];
extern u8 lbl_17_data_BEA4__fzgx_offset_0[];
extern u8 lbl_17_data_C1EC__fzgx_offset_0[];
extern u8 lbl_17_data_C3E4__fzgx_offset_0[];
extern u8 lbl_17_data_C5DC__fzgx_offset_0[];
extern u8 lbl_17_data_C87C__fzgx_offset_0[];
extern u8 lbl_17_data_CA20__fzgx_offset_0[];
extern u8 lbl_17_data_CC6C__fzgx_offset_0[];
extern u8 lbl_17_data_CE64__fzgx_offset_0[];
extern u8 lbl_17_data_D05C__fzgx_offset_0[];
extern u8 lbl_17_data_D254__fzgx_offset_0[];
extern u8 lbl_17_data_D44C__fzgx_offset_0[];
extern u8 lbl_17_data_D644__fzgx_offset_0[];
extern u8 lbl_17_data_D74__fzgx_offset_0[];
extern u8 lbl_17_data_D7E8__fzgx_offset_0[];
extern u8 lbl_17_data_DA34__fzgx_offset_0[];
extern u8 lbl_17_data_DC2C__fzgx_offset_0[];
extern u8 lbl_17_data_DE24__fzgx_offset_0[];
extern u8 lbl_17_data_E0C4__fzgx_offset_0[];
extern u8 lbl_17_data_E364__fzgx_offset_0[];
extern u8 lbl_17_data_E5B0__fzgx_offset_0[];
extern u8 lbl_17_data_E7FC__fzgx_offset_0[];
extern u8 lbl_17_data_E9A0__fzgx_offset_0[];
extern u8 lbl_17_data_EB98__fzgx_offset_0[];
extern u8 lbl_17_data_EDE4__fzgx_offset_0[];
extern u8 lbl_17_data_EF34__fzgx_offset_0[];
extern u8 lbl_17_data_F180__fzgx_offset_0[];
extern u8 lbl_17_data_F378__fzgx_offset_0[];
extern u8 lbl_17_data_F51C__fzgx_offset_0[];
extern u8 lbl_17_data_F6C0__fzgx_offset_0[];
extern u8 lbl_17_data_F90C__fzgx_offset_0[];
extern u8 lbl_17_data_FB04__fzgx_offset_0[];
extern u8 lbl_17_data_FCA8__fzgx_offset_0[];
extern u8 lbl_17_data_FEF4__fzgx_offset_0[];
#else
extern u8 fn_17_1794__fzgx_offset_0[] __asm__("fn_17_1794");
extern u8 fn_17_2938__fzgx_offset_0[] __asm__("fn_17_2938");
extern u8 fn_17_2B9C__fzgx_offset_0[] __asm__("fn_17_2B9C");
extern u8 fn_17_2D24__fzgx_offset_0[] __asm__("fn_17_2D24");
extern u8 fn_17_C9C__fzgx_offset_0[] __asm__("fn_17_C9C");
extern u8 fn_17_DB4__fzgx_offset_0[] __asm__("fn_17_DB4");
extern u8 lbl_17_data_10098__fzgx_offset_0[] __asm__("lbl_17_data_10098");
extern u8 lbl_17_data_1014__fzgx_offset_0[] __asm__("lbl_17_data_1014");
extern u8 lbl_17_data_102E4__fzgx_offset_0[] __asm__("lbl_17_data_102E4");
extern u8 lbl_17_data_105D8__fzgx_offset_0[] __asm__("lbl_17_data_105D8");
extern u8 lbl_17_data_10824__fzgx_offset_0[] __asm__("lbl_17_data_10824");
extern u8 lbl_17_data_10A1C__fzgx_offset_0[] __asm__("lbl_17_data_10A1C");
extern u8 lbl_17_data_10D10__fzgx_offset_0[] __asm__("lbl_17_data_10D10");
extern u8 lbl_17_data_10F5C__fzgx_offset_0[] __asm__("lbl_17_data_10F5C");
extern u8 lbl_17_data_11250__fzgx_offset_0[] __asm__("lbl_17_data_11250");
extern u8 lbl_17_data_115EC__fzgx_offset_0[] __asm__("lbl_17_data_115EC");
extern u8 lbl_17_data_11838__fzgx_offset_0[] __asm__("lbl_17_data_11838");
extern u8 lbl_17_data_11A84__fzgx_offset_0[] __asm__("lbl_17_data_11A84");
extern u8 lbl_17_data_11D24__fzgx_offset_0[] __asm__("lbl_17_data_11D24");
extern u8 lbl_17_data_11F1C__fzgx_offset_0[] __asm__("lbl_17_data_11F1C");
extern u8 lbl_17_data_12264__fzgx_offset_0[] __asm__("lbl_17_data_12264");
extern u8 lbl_17_data_1245C__fzgx_offset_0[] __asm__("lbl_17_data_1245C");
extern u8 lbl_17_data_1260__fzgx_offset_0[] __asm__("lbl_17_data_1260");
extern u8 lbl_17_data_127A4__fzgx_offset_0[] __asm__("lbl_17_data_127A4");
extern u8 lbl_17_data_12A44__fzgx_offset_0[] __asm__("lbl_17_data_12A44");
extern u8 lbl_17_data_12CE4__fzgx_offset_0[] __asm__("lbl_17_data_12CE4");
extern u8 lbl_17_data_12EDC__fzgx_offset_0[] __asm__("lbl_17_data_12EDC");
extern u8 lbl_17_data_13080__fzgx_offset_0[] __asm__("lbl_17_data_13080");
extern u8 lbl_17_data_13278__fzgx_offset_0[] __asm__("lbl_17_data_13278");
extern u8 lbl_17_data_134C4__fzgx_offset_0[] __asm__("lbl_17_data_134C4");
extern u8 lbl_17_data_13710__fzgx_offset_0[] __asm__("lbl_17_data_13710");
extern u8 lbl_17_data_139B0__fzgx_offset_0[] __asm__("lbl_17_data_139B0");
extern u8 lbl_17_data_13CF8__fzgx_offset_0[] __asm__("lbl_17_data_13CF8");
extern u8 lbl_17_data_13F44__fzgx_offset_0[] __asm__("lbl_17_data_13F44");
extern u8 lbl_17_data_14190__fzgx_offset_0[] __asm__("lbl_17_data_14190");
extern u8 lbl_17_data_143DC__fzgx_offset_0[] __asm__("lbl_17_data_143DC");
extern u8 lbl_17_data_14820__fzgx_offset_0[] __asm__("lbl_17_data_14820");
extern u8 lbl_17_data_14A6C__fzgx_offset_0[] __asm__("lbl_17_data_14A6C");
extern u8 lbl_17_data_14AC__fzgx_offset_0[] __asm__("lbl_17_data_14AC");
extern u8 lbl_17_data_14CB8__fzgx_offset_0[] __asm__("lbl_17_data_14CB8");
extern u8 lbl_17_data_14F58__fzgx_offset_0[] __asm__("lbl_17_data_14F58");
extern u8 lbl_17_data_1524C__fzgx_offset_0[] __asm__("lbl_17_data_1524C");
extern u8 lbl_17_data_15540__fzgx_offset_0[] __asm__("lbl_17_data_15540");
extern u8 lbl_17_data_156E4__fzgx_offset_0[] __asm__("lbl_17_data_156E4");
extern u8 lbl_17_data_15834__fzgx_offset_0[] __asm__("lbl_17_data_15834");
extern u8 lbl_17_data_159D8__fzgx_offset_0[] __asm__("lbl_17_data_159D8");
extern u8 lbl_17_data_15B28__fzgx_offset_0[] __asm__("lbl_17_data_15B28");
extern u8 lbl_17_data_15C78__fzgx_offset_0[] __asm__("lbl_17_data_15C78");
extern u8 lbl_17_data_15EC4__fzgx_offset_0[] __asm__("lbl_17_data_15EC4");
extern u8 lbl_17_data_16068__fzgx_offset_0[] __asm__("lbl_17_data_16068");
extern u8 lbl_17_data_16260__fzgx_offset_0[] __asm__("lbl_17_data_16260");
extern u8 lbl_17_data_16404__fzgx_offset_0[] __asm__("lbl_17_data_16404");
extern u8 lbl_17_data_165A8__fzgx_offset_0[] __asm__("lbl_17_data_165A8");
extern u8 lbl_17_data_167F4__fzgx_offset_0[] __asm__("lbl_17_data_167F4");
extern u8 lbl_17_data_16A94__fzgx_offset_0[] __asm__("lbl_17_data_16A94");
extern u8 lbl_17_data_16D34__fzgx_offset_0[] __asm__("lbl_17_data_16D34");
extern u8 lbl_17_data_16ED8__fzgx_offset_0[] __asm__("lbl_17_data_16ED8");
extern u8 lbl_17_data_170D0__fzgx_offset_0[] __asm__("lbl_17_data_170D0");
extern u8 lbl_17_data_1731C__fzgx_offset_0[] __asm__("lbl_17_data_1731C");
extern u8 lbl_17_data_174C__fzgx_offset_0[] __asm__("lbl_17_data_174C");
extern u8 lbl_17_data_175BC__fzgx_offset_0[] __asm__("lbl_17_data_175BC");
extern u8 lbl_17_data_17760__fzgx_offset_0[] __asm__("lbl_17_data_17760");
extern u8 lbl_17_data_17904__fzgx_offset_0[] __asm__("lbl_17_data_17904");
extern u8 lbl_17_data_17A54__fzgx_offset_0[] __asm__("lbl_17_data_17A54");
extern u8 lbl_17_data_17BF8__fzgx_offset_0[] __asm__("lbl_17_data_17BF8");
extern u8 lbl_17_data_17E44__fzgx_offset_0[] __asm__("lbl_17_data_17E44");
extern u8 lbl_17_data_180E4__fzgx_offset_0[] __asm__("lbl_17_data_180E4");
extern u8 lbl_17_data_182DC__fzgx_offset_0[] __asm__("lbl_17_data_182DC");
extern u8 lbl_17_data_18528__fzgx_offset_0[] __asm__("lbl_17_data_18528");
extern u8 lbl_17_data_18870__fzgx_offset_0[] __asm__("lbl_17_data_18870");
extern u8 lbl_17_data_18C0C__fzgx_offset_0[] __asm__("lbl_17_data_18C0C");
extern u8 lbl_17_data_18EAC__fzgx_offset_0[] __asm__("lbl_17_data_18EAC");
extern u8 lbl_17_data_1929C__fzgx_offset_0[] __asm__("lbl_17_data_1929C");
extern u8 lbl_17_data_196E0__fzgx_offset_0[] __asm__("lbl_17_data_196E0");
extern u8 lbl_17_data_19B24__fzgx_offset_0[] __asm__("lbl_17_data_19B24");
extern u8 lbl_17_data_19DC4__fzgx_offset_0[] __asm__("lbl_17_data_19DC4");
extern u8 lbl_17_data_19F14__fzgx_offset_0[] __asm__("lbl_17_data_19F14");
extern u8 lbl_17_data_1A064__fzgx_offset_0[] __asm__("lbl_17_data_1A064");
extern u8 lbl_17_data_1A208__fzgx_offset_0[] __asm__("lbl_17_data_1A208");
extern u8 lbl_17_data_1A358__fzgx_offset_0[] __asm__("lbl_17_data_1A358");
extern u8 lbl_17_data_1A40__fzgx_offset_0[] __asm__("lbl_17_data_1A40");
extern u8 lbl_17_data_1A4A8__fzgx_offset_0[] __asm__("lbl_17_data_1A4A8");
extern u8 lbl_17_data_1A4__fzgx_offset_0[] __asm__("lbl_17_data_1A4");
extern u8 lbl_17_data_1A6F4__fzgx_offset_0[] __asm__("lbl_17_data_1A6F4");
extern u8 lbl_17_data_1A898__fzgx_offset_0[] __asm__("lbl_17_data_1A898");
extern u8 lbl_17_data_1AA90__fzgx_offset_0[] __asm__("lbl_17_data_1AA90");
extern u8 lbl_17_data_1AC34__fzgx_offset_0[] __asm__("lbl_17_data_1AC34");
extern u8 lbl_17_data_1AED4__fzgx_offset_0[] __asm__("lbl_17_data_1AED4");
extern u8 lbl_17_data_1B1C8__fzgx_offset_0[] __asm__("lbl_17_data_1B1C8");
extern u8 lbl_17_data_1B4BC__fzgx_offset_0[] __asm__("lbl_17_data_1B4BC");
extern u8 lbl_17_data_1B7B0__fzgx_offset_0[] __asm__("lbl_17_data_1B7B0");
extern u8 lbl_17_data_1B9FC__fzgx_offset_0[] __asm__("lbl_17_data_1B9FC");
extern u8 lbl_17_data_1BC9C__fzgx_offset_0[] __asm__("lbl_17_data_1BC9C");
extern u8 lbl_17_data_1BEE8__fzgx_offset_0[] __asm__("lbl_17_data_1BEE8");
extern u8 lbl_17_data_1C0E0__fzgx_offset_0[] __asm__("lbl_17_data_1C0E0");
extern u8 lbl_17_data_1C2D8__fzgx_offset_0[] __asm__("lbl_17_data_1C2D8");
extern u8 lbl_17_data_1C524__fzgx_offset_0[] __asm__("lbl_17_data_1C524");
extern u8 lbl_17_data_1C71C__fzgx_offset_0[] __asm__("lbl_17_data_1C71C");
extern u8 lbl_17_data_1C968__fzgx_offset_0[] __asm__("lbl_17_data_1C968");
extern u8 lbl_17_data_1CB0C__fzgx_offset_0[] __asm__("lbl_17_data_1CB0C");
extern u8 lbl_17_data_1CD04__fzgx_offset_0[] __asm__("lbl_17_data_1CD04");
extern u8 lbl_17_data_1CEA8__fzgx_offset_0[] __asm__("lbl_17_data_1CEA8");
extern u8 lbl_17_data_1D0A0__fzgx_offset_0[] __asm__("lbl_17_data_1D0A0");
extern u8 lbl_17_data_1D244__fzgx_offset_0[] __asm__("lbl_17_data_1D244");
extern u8 lbl_17_data_1D490__fzgx_offset_0[] __asm__("lbl_17_data_1D490");
extern u8 lbl_17_data_1D730__fzgx_offset_0[] __asm__("lbl_17_data_1D730");
extern u8 lbl_17_data_1DA78__fzgx_offset_0[] __asm__("lbl_17_data_1DA78");
extern u8 lbl_17_data_1DEBC__fzgx_offset_0[] __asm__("lbl_17_data_1DEBC");
extern u8 lbl_17_data_1E108__fzgx_offset_0[] __asm__("lbl_17_data_1E108");
extern u8 lbl_17_data_1E30__fzgx_offset_0[] __asm__("lbl_17_data_1E30");
extern u8 lbl_17_data_1E3FC__fzgx_offset_0[] __asm__("lbl_17_data_1E3FC");
extern u8 lbl_17_data_1E5A0__fzgx_offset_0[] __asm__("lbl_17_data_1E5A0");
extern u8 lbl_17_data_1E744__fzgx_offset_0[] __asm__("lbl_17_data_1E744");
extern u8 lbl_17_data_1E93C__fzgx_offset_0[] __asm__("lbl_17_data_1E93C");
extern u8 lbl_17_data_1EAE0__fzgx_offset_0[] __asm__("lbl_17_data_1EAE0");
extern u8 lbl_17_data_1ECD8__fzgx_offset_0[] __asm__("lbl_17_data_1ECD8");
extern u8 lbl_17_data_1EED0__fzgx_offset_0[] __asm__("lbl_17_data_1EED0");
extern u8 lbl_17_data_1F11C__fzgx_offset_0[] __asm__("lbl_17_data_1F11C");
extern u8 lbl_17_data_1F368__fzgx_offset_0[] __asm__("lbl_17_data_1F368");
extern u8 lbl_17_data_1F5B4__fzgx_offset_0[] __asm__("lbl_17_data_1F5B4");
extern u8 lbl_17_data_1F854__fzgx_offset_0[] __asm__("lbl_17_data_1F854");
extern u8 lbl_17_data_1FAA0__fzgx_offset_0[] __asm__("lbl_17_data_1FAA0");
extern u8 lbl_17_data_1FD94__fzgx_offset_0[] __asm__("lbl_17_data_1FD94");
extern u8 lbl_17_data_1FFE0__fzgx_offset_0[] __asm__("lbl_17_data_1FFE0");
extern u8 lbl_17_data_20280__fzgx_offset_0[] __asm__("lbl_17_data_20280");
extern u8 lbl_17_data_204CC__fzgx_offset_0[] __asm__("lbl_17_data_204CC");
extern u8 lbl_17_data_20868__fzgx_offset_0[] __asm__("lbl_17_data_20868");
extern u8 lbl_17_data_209B8__fzgx_offset_0[] __asm__("lbl_17_data_209B8");
extern u8 lbl_17_data_20B5C__fzgx_offset_0[] __asm__("lbl_17_data_20B5C");
extern u8 lbl_17_data_20D00__fzgx_offset_0[] __asm__("lbl_17_data_20D00");
extern u8 lbl_17_data_20EA4__fzgx_offset_0[] __asm__("lbl_17_data_20EA4");
extern u8 lbl_17_data_21048__fzgx_offset_0[] __asm__("lbl_17_data_21048");
extern u8 lbl_17_data_211EC__fzgx_offset_0[] __asm__("lbl_17_data_211EC");
extern u8 lbl_17_data_2124__fzgx_offset_0[] __asm__("lbl_17_data_2124");
extern u8 lbl_17_data_21390__fzgx_offset_0[] __asm__("lbl_17_data_21390");
extern u8 lbl_17_data_215DC__fzgx_offset_0[] __asm__("lbl_17_data_215DC");
extern u8 lbl_17_data_2187C__fzgx_offset_0[] __asm__("lbl_17_data_2187C");
extern u8 lbl_17_data_21B1C__fzgx_offset_0[] __asm__("lbl_17_data_21B1C");
extern u8 lbl_17_data_21E10__fzgx_offset_0[] __asm__("lbl_17_data_21E10");
extern u8 lbl_17_data_22104__fzgx_offset_0[] __asm__("lbl_17_data_22104");
extern u8 lbl_17_data_222FC__fzgx_offset_0[] __asm__("lbl_17_data_222FC");
extern u8 lbl_17_data_22548__fzgx_offset_0[] __asm__("lbl_17_data_22548");
extern u8 lbl_17_data_2283C__fzgx_offset_0[] __asm__("lbl_17_data_2283C");
extern u8 lbl_17_data_22ADC__fzgx_offset_0[] __asm__("lbl_17_data_22ADC");
extern u8 lbl_17_data_22C2C__fzgx_offset_0[] __asm__("lbl_17_data_22C2C");
extern u8 lbl_17_data_22D7C__fzgx_offset_0[] __asm__("lbl_17_data_22D7C");
extern u8 lbl_17_data_23070__fzgx_offset_0[] __asm__("lbl_17_data_23070");
extern u8 lbl_17_data_23268__fzgx_offset_0[] __asm__("lbl_17_data_23268");
extern u8 lbl_17_data_23460__fzgx_offset_0[] __asm__("lbl_17_data_23460");
extern u8 lbl_17_data_235B0__fzgx_offset_0[] __asm__("lbl_17_data_235B0");
extern u8 lbl_17_data_237FC__fzgx_offset_0[] __asm__("lbl_17_data_237FC");
extern u8 lbl_17_data_239A0__fzgx_offset_0[] __asm__("lbl_17_data_239A0");
extern u8 lbl_17_data_23C40__fzgx_offset_0[] __asm__("lbl_17_data_23C40");
extern u8 lbl_17_data_23E38__fzgx_offset_0[] __asm__("lbl_17_data_23E38");
extern u8 lbl_17_data_24030__fzgx_offset_0[] __asm__("lbl_17_data_24030");
extern u8 lbl_17_data_242D0__fzgx_offset_0[] __asm__("lbl_17_data_242D0");
extern u8 lbl_17_data_24618__fzgx_offset_0[] __asm__("lbl_17_data_24618");
extern u8 lbl_17_data_246C__fzgx_offset_0[] __asm__("lbl_17_data_246C");
extern u8 lbl_17_data_24810__fzgx_offset_0[] __asm__("lbl_17_data_24810");
extern u8 lbl_17_data_24A08__fzgx_offset_0[] __asm__("lbl_17_data_24A08");
extern u8 lbl_17_data_24C00__fzgx_offset_0[] __asm__("lbl_17_data_24C00");
extern u8 lbl_17_data_24DA4__fzgx_offset_0[] __asm__("lbl_17_data_24DA4");
extern u8 lbl_17_data_24EF4__fzgx_offset_0[] __asm__("lbl_17_data_24EF4");
extern u8 lbl_17_data_25098__fzgx_offset_0[] __asm__("lbl_17_data_25098");
extern u8 lbl_17_data_2523C__fzgx_offset_0[] __asm__("lbl_17_data_2523C");
extern u8 lbl_17_data_25488__fzgx_offset_0[] __asm__("lbl_17_data_25488");
extern u8 lbl_17_data_25680__fzgx_offset_0[] __asm__("lbl_17_data_25680");
extern u8 lbl_17_data_25920__fzgx_offset_0[] __asm__("lbl_17_data_25920");
extern u8 lbl_17_data_25B18__fzgx_offset_0[] __asm__("lbl_17_data_25B18");
extern u8 lbl_17_data_25CBC__fzgx_offset_0[] __asm__("lbl_17_data_25CBC");
extern u8 lbl_17_data_25F08__fzgx_offset_0[] __asm__("lbl_17_data_25F08");
extern u8 lbl_17_data_26154__fzgx_offset_0[] __asm__("lbl_17_data_26154");
extern u8 lbl_17_data_263A0__fzgx_offset_0[] __asm__("lbl_17_data_263A0");
extern u8 lbl_17_data_26598__fzgx_offset_0[] __asm__("lbl_17_data_26598");
extern u8 lbl_17_data_26934__fzgx_offset_0[] __asm__("lbl_17_data_26934");
extern u8 lbl_17_data_26BD4__fzgx_offset_0[] __asm__("lbl_17_data_26BD4");
extern u8 lbl_17_data_26E20__fzgx_offset_0[] __asm__("lbl_17_data_26E20");
extern u8 lbl_17_data_26F70__fzgx_offset_0[] __asm__("lbl_17_data_26F70");
extern u8 lbl_17_data_270C0__fzgx_offset_0[] __asm__("lbl_17_data_270C0");
extern u8 lbl_17_data_27264__fzgx_offset_0[] __asm__("lbl_17_data_27264");
extern u8 lbl_17_data_2745C__fzgx_offset_0[] __asm__("lbl_17_data_2745C");
extern u8 lbl_17_data_27600__fzgx_offset_0[] __asm__("lbl_17_data_27600");
extern u8 lbl_17_data_2760__fzgx_offset_0[] __asm__("lbl_17_data_2760");
extern u8 lbl_17_data_277F8__fzgx_offset_0[] __asm__("lbl_17_data_277F8");
extern u8 lbl_17_data_27A44__fzgx_offset_0[] __asm__("lbl_17_data_27A44");
extern u8 lbl_17_data_27C90__fzgx_offset_0[] __asm__("lbl_17_data_27C90");
extern u8 lbl_17_data_27EDC__fzgx_offset_0[] __asm__("lbl_17_data_27EDC");
extern u8 lbl_17_data_28224__fzgx_offset_0[] __asm__("lbl_17_data_28224");
extern u8 lbl_17_data_2841C__fzgx_offset_0[] __asm__("lbl_17_data_2841C");
extern u8 lbl_17_data_286BC__fzgx_offset_0[] __asm__("lbl_17_data_286BC");
extern u8 lbl_17_data_288B4__fzgx_offset_0[] __asm__("lbl_17_data_288B4");
extern u8 lbl_17_data_28B54__fzgx_offset_0[] __asm__("lbl_17_data_28B54");
extern u8 lbl_17_data_28D4C__fzgx_offset_0[] __asm__("lbl_17_data_28D4C");
extern u8 lbl_17_data_28EF0__fzgx_offset_0[] __asm__("lbl_17_data_28EF0");
extern u8 lbl_17_data_29190__fzgx_offset_0[] __asm__("lbl_17_data_29190");
extern u8 lbl_17_data_29334__fzgx_offset_0[] __asm__("lbl_17_data_29334");
extern u8 lbl_17_data_2952C__fzgx_offset_0[] __asm__("lbl_17_data_2952C");
extern u8 lbl_17_data_296D0__fzgx_offset_0[] __asm__("lbl_17_data_296D0");
extern u8 lbl_17_data_29970__fzgx_offset_0[] __asm__("lbl_17_data_29970");
extern u8 lbl_17_data_29B68__fzgx_offset_0[] __asm__("lbl_17_data_29B68");
extern u8 lbl_17_data_29FAC__fzgx_offset_0[] __asm__("lbl_17_data_29FAC");
extern u8 lbl_17_data_2A1F8__fzgx_offset_0[] __asm__("lbl_17_data_2A1F8");
extern u8 lbl_17_data_2A444__fzgx_offset_0[] __asm__("lbl_17_data_2A444");
extern u8 lbl_17_data_2A54__fzgx_offset_0[] __asm__("lbl_17_data_2A54");
extern u8 lbl_17_data_2A738__fzgx_offset_0[] __asm__("lbl_17_data_2A738");
extern u8 lbl_17_data_2A9D8__fzgx_offset_0[] __asm__("lbl_17_data_2A9D8");
extern u8 lbl_17_data_2AC78__fzgx_offset_0[] __asm__("lbl_17_data_2AC78");
extern u8 lbl_17_data_2AE70__fzgx_offset_0[] __asm__("lbl_17_data_2AE70");
extern u8 lbl_17_data_2B0BC__fzgx_offset_0[] __asm__("lbl_17_data_2B0BC");
extern u8 lbl_17_data_2B308__fzgx_offset_0[] __asm__("lbl_17_data_2B308");
extern u8 lbl_17_data_2B554__fzgx_offset_0[] __asm__("lbl_17_data_2B554");
extern u8 lbl_17_data_2B89C__fzgx_offset_0[] __asm__("lbl_17_data_2B89C");
extern u8 lbl_17_data_2BA40__fzgx_offset_0[] __asm__("lbl_17_data_2BA40");
extern u8 lbl_17_data_2BC38__fzgx_offset_0[] __asm__("lbl_17_data_2BC38");
extern u8 lbl_17_data_2BDDC__fzgx_offset_0[] __asm__("lbl_17_data_2BDDC");
extern u8 lbl_17_data_2C124__fzgx_offset_0[] __asm__("lbl_17_data_2C124");
extern u8 lbl_17_data_2C3C4__fzgx_offset_0[] __asm__("lbl_17_data_2C3C4");
extern u8 lbl_17_data_2C760__fzgx_offset_0[] __asm__("lbl_17_data_2C760");
extern u8 lbl_17_data_2CA00__fzgx_offset_0[] __asm__("lbl_17_data_2CA00");
extern u8 lbl_17_data_2CA0__fzgx_offset_0[] __asm__("lbl_17_data_2CA0");
extern u8 lbl_17_data_2CCA0__fzgx_offset_0[] __asm__("lbl_17_data_2CCA0");
extern u8 lbl_17_data_2CE98__fzgx_offset_0[] __asm__("lbl_17_data_2CE98");
extern u8 lbl_17_data_2D138__fzgx_offset_0[] __asm__("lbl_17_data_2D138");
extern u8 lbl_17_data_2D330__fzgx_offset_0[] __asm__("lbl_17_data_2D330");
extern u8 lbl_17_data_2D4D4__fzgx_offset_0[] __asm__("lbl_17_data_2D4D4");
extern u8 lbl_17_data_2D81C__fzgx_offset_0[] __asm__("lbl_17_data_2D81C");
extern u8 lbl_17_data_2DB10__fzgx_offset_0[] __asm__("lbl_17_data_2DB10");
extern u8 lbl_17_data_2DD5C__fzgx_offset_0[] __asm__("lbl_17_data_2DD5C");
extern u8 lbl_17_data_2E0F8__fzgx_offset_0[] __asm__("lbl_17_data_2E0F8");
extern u8 lbl_17_data_2E2F0__fzgx_offset_0[] __asm__("lbl_17_data_2E2F0");
extern u8 lbl_17_data_2E4E8__fzgx_offset_0[] __asm__("lbl_17_data_2E4E8");
extern u8 lbl_17_data_2E6E0__fzgx_offset_0[] __asm__("lbl_17_data_2E6E0");
extern u8 lbl_17_data_2E8D8__fzgx_offset_0[] __asm__("lbl_17_data_2E8D8");
extern u8 lbl_17_data_2E98__fzgx_offset_0[] __asm__("lbl_17_data_2E98");
extern u8 lbl_17_data_2EA7C__fzgx_offset_0[] __asm__("lbl_17_data_2EA7C");
extern u8 lbl_17_data_2EC74__fzgx_offset_0[] __asm__("lbl_17_data_2EC74");
extern u8 lbl_17_data_2EE6C__fzgx_offset_0[] __asm__("lbl_17_data_2EE6C");
extern u8 lbl_17_data_2F0B8__fzgx_offset_0[] __asm__("lbl_17_data_2F0B8");
extern u8 lbl_17_data_2F3AC__fzgx_offset_0[] __asm__("lbl_17_data_2F3AC");
extern u8 lbl_17_data_2F4__fzgx_offset_0[] __asm__("lbl_17_data_2F4");
extern u8 lbl_17_data_2F6A0__fzgx_offset_0[] __asm__("lbl_17_data_2F6A0");
extern u8 lbl_17_data_2F940__fzgx_offset_0[] __asm__("lbl_17_data_2F940");
extern u8 lbl_17_data_2FC34__fzgx_offset_0[] __asm__("lbl_17_data_2FC34");
extern u8 lbl_17_data_2FF28__fzgx_offset_0[] __asm__("lbl_17_data_2FF28");
extern u8 lbl_17_data_3021C__fzgx_offset_0[] __asm__("lbl_17_data_3021C");
extern u8 lbl_17_data_30468__fzgx_offset_0[] __asm__("lbl_17_data_30468");
extern u8 lbl_17_data_305B8__fzgx_offset_0[] __asm__("lbl_17_data_305B8");
extern u8 lbl_17_data_307B0__fzgx_offset_0[] __asm__("lbl_17_data_307B0");
extern u8 lbl_17_data_309A8__fzgx_offset_0[] __asm__("lbl_17_data_309A8");
extern u8 lbl_17_data_30AF8__fzgx_offset_0[] __asm__("lbl_17_data_30AF8");
extern u8 lbl_17_data_30D44__fzgx_offset_0[] __asm__("lbl_17_data_30D44");
extern u8 lbl_17_data_30E4__fzgx_offset_0[] __asm__("lbl_17_data_30E4");
extern u8 lbl_17_data_30EE8__fzgx_offset_0[] __asm__("lbl_17_data_30EE8");
extern u8 lbl_17_data_311DC__fzgx_offset_0[] __asm__("lbl_17_data_311DC");
extern u8 lbl_17_data_31380__fzgx_offset_0[] __asm__("lbl_17_data_31380");
extern u8 lbl_17_data_315CC__fzgx_offset_0[] __asm__("lbl_17_data_315CC");
extern u8 lbl_17_data_31818__fzgx_offset_0[] __asm__("lbl_17_data_31818");
extern u8 lbl_17_data_31A64__fzgx_offset_0[] __asm__("lbl_17_data_31A64");
extern u8 lbl_17_data_31D04__fzgx_offset_0[] __asm__("lbl_17_data_31D04");
extern u8 lbl_17_data_31EFC__fzgx_offset_0[] __asm__("lbl_17_data_31EFC");
extern u8 lbl_17_data_32148__fzgx_offset_0[] __asm__("lbl_17_data_32148");
extern u8 lbl_17_data_32394__fzgx_offset_0[] __asm__("lbl_17_data_32394");
extern u8 lbl_17_data_32688__fzgx_offset_0[] __asm__("lbl_17_data_32688");
extern u8 lbl_17_data_32880__fzgx_offset_0[] __asm__("lbl_17_data_32880");
extern u8 lbl_17_data_32A24__fzgx_offset_0[] __asm__("lbl_17_data_32A24");
extern u8 lbl_17_data_32BC8__fzgx_offset_0[] __asm__("lbl_17_data_32BC8");
extern u8 lbl_17_data_32E68__fzgx_offset_0[] __asm__("lbl_17_data_32E68");
extern u8 lbl_17_data_33060__fzgx_offset_0[] __asm__("lbl_17_data_33060");
extern u8 lbl_17_data_33204__fzgx_offset_0[] __asm__("lbl_17_data_33204");
extern u8 lbl_17_data_3330__fzgx_offset_0[] __asm__("lbl_17_data_3330");
extern u8 lbl_17_data_33450__fzgx_offset_0[] __asm__("lbl_17_data_33450");
extern u8 lbl_17_data_33648__fzgx_offset_0[] __asm__("lbl_17_data_33648");
extern u8 lbl_17_data_337EC__fzgx_offset_0[] __asm__("lbl_17_data_337EC");
extern u8 lbl_17_data_33A38__fzgx_offset_0[] __asm__("lbl_17_data_33A38");
extern u8 lbl_17_data_33C84__fzgx_offset_0[] __asm__("lbl_17_data_33C84");
extern u8 lbl_17_data_33ED0__fzgx_offset_0[] __asm__("lbl_17_data_33ED0");
extern u8 lbl_17_data_3411C__fzgx_offset_0[] __asm__("lbl_17_data_3411C");
extern u8 lbl_17_data_342C0__fzgx_offset_0[] __asm__("lbl_17_data_342C0");
extern u8 lbl_17_data_3465C__fzgx_offset_0[] __asm__("lbl_17_data_3465C");
extern u8 lbl_17_data_348FC__fzgx_offset_0[] __asm__("lbl_17_data_348FC");
extern u8 lbl_17_data_34A4C__fzgx_offset_0[] __asm__("lbl_17_data_34A4C");
extern u8 lbl_17_data_34B9C__fzgx_offset_0[] __asm__("lbl_17_data_34B9C");
extern u8 lbl_17_data_34D40__fzgx_offset_0[] __asm__("lbl_17_data_34D40");
extern u8 lbl_17_data_34F38__fzgx_offset_0[] __asm__("lbl_17_data_34F38");
extern u8 lbl_17_data_35184__fzgx_offset_0[] __asm__("lbl_17_data_35184");
extern u8 lbl_17_data_3528__fzgx_offset_0[] __asm__("lbl_17_data_3528");
extern u8 lbl_17_data_35328__fzgx_offset_0[] __asm__("lbl_17_data_35328");
extern u8 lbl_17_data_35574__fzgx_offset_0[] __asm__("lbl_17_data_35574");
extern u8 lbl_17_data_35868__fzgx_offset_0[] __asm__("lbl_17_data_35868");
extern u8 lbl_17_data_35B08__fzgx_offset_0[] __asm__("lbl_17_data_35B08");
extern u8 lbl_17_data_35D00__fzgx_offset_0[] __asm__("lbl_17_data_35D00");
extern u8 lbl_17_data_35FA0__fzgx_offset_0[] __asm__("lbl_17_data_35FA0");
extern u8 lbl_17_data_361EC__fzgx_offset_0[] __asm__("lbl_17_data_361EC");
extern u8 lbl_17_data_364E0__fzgx_offset_0[] __asm__("lbl_17_data_364E0");
extern u8 lbl_17_data_367D4__fzgx_offset_0[] __asm__("lbl_17_data_367D4");
extern u8 lbl_17_data_36A20__fzgx_offset_0[] __asm__("lbl_17_data_36A20");
extern u8 lbl_17_data_36D14__fzgx_offset_0[] __asm__("lbl_17_data_36D14");
extern u8 lbl_17_data_36F60__fzgx_offset_0[] __asm__("lbl_17_data_36F60");
extern u8 lbl_17_data_37104__fzgx_offset_0[] __asm__("lbl_17_data_37104");
extern u8 lbl_17_data_373A4__fzgx_offset_0[] __asm__("lbl_17_data_373A4");
extern u8 lbl_17_data_37644__fzgx_offset_0[] __asm__("lbl_17_data_37644");
extern u8 lbl_17_data_3774__fzgx_offset_0[] __asm__("lbl_17_data_3774");
extern u8 lbl_17_data_3783C__fzgx_offset_0[] __asm__("lbl_17_data_3783C");
extern u8 lbl_17_data_37A34__fzgx_offset_0[] __asm__("lbl_17_data_37A34");
extern u8 lbl_17_data_37C80__fzgx_offset_0[] __asm__("lbl_17_data_37C80");
extern u8 lbl_17_data_37E24__fzgx_offset_0[] __asm__("lbl_17_data_37E24");
extern u8 lbl_17_data_3816C__fzgx_offset_0[] __asm__("lbl_17_data_3816C");
extern u8 lbl_17_data_383B8__fzgx_offset_0[] __asm__("lbl_17_data_383B8");
extern u8 lbl_17_data_38604__fzgx_offset_0[] __asm__("lbl_17_data_38604");
extern u8 lbl_17_data_388F8__fzgx_offset_0[] __asm__("lbl_17_data_388F8");
extern u8 lbl_17_data_38B44__fzgx_offset_0[] __asm__("lbl_17_data_38B44");
extern u8 lbl_17_data_38DE4__fzgx_offset_0[] __asm__("lbl_17_data_38DE4");
extern u8 lbl_17_data_39084__fzgx_offset_0[] __asm__("lbl_17_data_39084");
extern u8 lbl_17_data_39324__fzgx_offset_0[] __asm__("lbl_17_data_39324");
extern u8 lbl_17_data_394C8__fzgx_offset_0[] __asm__("lbl_17_data_394C8");
extern u8 lbl_17_data_3966C__fzgx_offset_0[] __asm__("lbl_17_data_3966C");
extern u8 lbl_17_data_398B8__fzgx_offset_0[] __asm__("lbl_17_data_398B8");
extern u8 lbl_17_data_39A5C__fzgx_offset_0[] __asm__("lbl_17_data_39A5C");
extern u8 lbl_17_data_39DA4__fzgx_offset_0[] __asm__("lbl_17_data_39DA4");
extern u8 lbl_17_data_39F9C__fzgx_offset_0[] __asm__("lbl_17_data_39F9C");
extern u8 lbl_17_data_3A38C__fzgx_offset_0[] __asm__("lbl_17_data_3A38C");
extern u8 lbl_17_data_3A584__fzgx_offset_0[] __asm__("lbl_17_data_3A584");
extern u8 lbl_17_data_3A68__fzgx_offset_0[] __asm__("lbl_17_data_3A68");
extern u8 lbl_17_data_3A77C__fzgx_offset_0[] __asm__("lbl_17_data_3A77C");
extern u8 lbl_17_data_3A9C8__fzgx_offset_0[] __asm__("lbl_17_data_3A9C8");
extern u8 lbl_17_data_3ACBC__fzgx_offset_0[] __asm__("lbl_17_data_3ACBC");
extern u8 lbl_17_data_3AF08__fzgx_offset_0[] __asm__("lbl_17_data_3AF08");
extern u8 lbl_17_data_3B154__fzgx_offset_0[] __asm__("lbl_17_data_3B154");
extern u8 lbl_17_data_3B34C__fzgx_offset_0[] __asm__("lbl_17_data_3B34C");
extern u8 lbl_17_data_3B598__fzgx_offset_0[] __asm__("lbl_17_data_3B598");
extern u8 lbl_17_data_3B790__fzgx_offset_0[] __asm__("lbl_17_data_3B790");
extern u8 lbl_17_data_3B988__fzgx_offset_0[] __asm__("lbl_17_data_3B988");
extern u8 lbl_17_data_3BB80__fzgx_offset_0[] __asm__("lbl_17_data_3BB80");
extern u8 lbl_17_data_3BD78__fzgx_offset_0[] __asm__("lbl_17_data_3BD78");
extern u8 lbl_17_data_3C06C__fzgx_offset_0[] __asm__("lbl_17_data_3C06C");
extern u8 lbl_17_data_3C2B8__fzgx_offset_0[] __asm__("lbl_17_data_3C2B8");
extern u8 lbl_17_data_3C504__fzgx_offset_0[] __asm__("lbl_17_data_3C504");
extern u8 lbl_17_data_3C750__fzgx_offset_0[] __asm__("lbl_17_data_3C750");
extern u8 lbl_17_data_3C9F0__fzgx_offset_0[] __asm__("lbl_17_data_3C9F0");
extern u8 lbl_17_data_3CB4__fzgx_offset_0[] __asm__("lbl_17_data_3CB4");
extern u8 lbl_17_data_3CC3C__fzgx_offset_0[] __asm__("lbl_17_data_3CC3C");
extern u8 lbl_17_data_3CE88__fzgx_offset_0[] __asm__("lbl_17_data_3CE88");
extern u8 lbl_17_data_3D128__fzgx_offset_0[] __asm__("lbl_17_data_3D128");
extern u8 lbl_17_data_3D470__fzgx_offset_0[] __asm__("lbl_17_data_3D470");
extern u8 lbl_17_data_3D710__fzgx_offset_0[] __asm__("lbl_17_data_3D710");
extern u8 lbl_17_data_3DA04__fzgx_offset_0[] __asm__("lbl_17_data_3DA04");
extern u8 lbl_17_data_3DBFC__fzgx_offset_0[] __asm__("lbl_17_data_3DBFC");
extern u8 lbl_17_data_3DEF0__fzgx_offset_0[] __asm__("lbl_17_data_3DEF0");
extern u8 lbl_17_data_3E094__fzgx_offset_0[] __asm__("lbl_17_data_3E094");
extern u8 lbl_17_data_3E238__fzgx_offset_0[] __asm__("lbl_17_data_3E238");
extern u8 lbl_17_data_3E4D8__fzgx_offset_0[] __asm__("lbl_17_data_3E4D8");
extern u8 lbl_17_data_3E724__fzgx_offset_0[] __asm__("lbl_17_data_3E724");
extern u8 lbl_17_data_3EA6C__fzgx_offset_0[] __asm__("lbl_17_data_3EA6C");
extern u8 lbl_17_data_3EDB4__fzgx_offset_0[] __asm__("lbl_17_data_3EDB4");
extern u8 lbl_17_data_3F000__fzgx_offset_0[] __asm__("lbl_17_data_3F000");
extern u8 lbl_17_data_3F00__fzgx_offset_0[] __asm__("lbl_17_data_3F00");
extern u8 lbl_17_data_3F24C__fzgx_offset_0[] __asm__("lbl_17_data_3F24C");
extern u8 lbl_17_data_3F498__fzgx_offset_0[] __asm__("lbl_17_data_3F498");
extern u8 lbl_17_data_3F834__fzgx_offset_0[] __asm__("lbl_17_data_3F834");
extern u8 lbl_17_data_3FA80__fzgx_offset_0[] __asm__("lbl_17_data_3FA80");
extern u8 lbl_17_data_3FDC8__fzgx_offset_0[] __asm__("lbl_17_data_3FDC8");
extern u8 lbl_17_data_400BC__fzgx_offset_0[] __asm__("lbl_17_data_400BC");
extern u8 lbl_17_data_40308__fzgx_offset_0[] __asm__("lbl_17_data_40308");
extern u8 lbl_17_data_40554__fzgx_offset_0[] __asm__("lbl_17_data_40554");
extern u8 lbl_17_data_406F8__fzgx_offset_0[] __asm__("lbl_17_data_406F8");
extern u8 lbl_17_data_4089C__fzgx_offset_0[] __asm__("lbl_17_data_4089C");
extern u8 lbl_17_data_409EC__fzgx_offset_0[] __asm__("lbl_17_data_409EC");
extern u8 lbl_17_data_40BE4__fzgx_offset_0[] __asm__("lbl_17_data_40BE4");
extern u8 lbl_17_data_40DDC__fzgx_offset_0[] __asm__("lbl_17_data_40DDC");
extern u8 lbl_17_data_40F8__fzgx_offset_0[] __asm__("lbl_17_data_40F8");
extern u8 lbl_17_data_40FD4__fzgx_offset_0[] __asm__("lbl_17_data_40FD4");
extern u8 lbl_17_data_41178__fzgx_offset_0[] __asm__("lbl_17_data_41178");
extern u8 lbl_17_data_41370__fzgx_offset_0[] __asm__("lbl_17_data_41370");
extern u8 lbl_17_data_415BC__fzgx_offset_0[] __asm__("lbl_17_data_415BC");
extern u8 lbl_17_data_41808__fzgx_offset_0[] __asm__("lbl_17_data_41808");
extern u8 lbl_17_data_41AA8__fzgx_offset_0[] __asm__("lbl_17_data_41AA8");
extern u8 lbl_17_data_41DF0__fzgx_offset_0[] __asm__("lbl_17_data_41DF0");
extern u8 lbl_17_data_4203C__fzgx_offset_0[] __asm__("lbl_17_data_4203C");
extern u8 lbl_17_data_422DC__fzgx_offset_0[] __asm__("lbl_17_data_422DC");
extern u8 lbl_17_data_4257C__fzgx_offset_0[] __asm__("lbl_17_data_4257C");
extern u8 lbl_17_data_4281C__fzgx_offset_0[] __asm__("lbl_17_data_4281C");
extern u8 lbl_17_data_42B10__fzgx_offset_0[] __asm__("lbl_17_data_42B10");
extern u8 lbl_17_data_42CB4__fzgx_offset_0[] __asm__("lbl_17_data_42CB4");
extern u8 lbl_17_data_42E58__fzgx_offset_0[] __asm__("lbl_17_data_42E58");
extern u8 lbl_17_data_430A4__fzgx_offset_0[] __asm__("lbl_17_data_430A4");
extern u8 lbl_17_data_43248__fzgx_offset_0[] __asm__("lbl_17_data_43248");
extern u8 lbl_17_data_43440__fzgx_offset_0[] __asm__("lbl_17_data_43440");
extern u8 lbl_17_data_4344__fzgx_offset_0[] __asm__("lbl_17_data_4344");
extern u8 lbl_17_data_435E4__fzgx_offset_0[] __asm__("lbl_17_data_435E4");
extern u8 lbl_17_data_43788__fzgx_offset_0[] __asm__("lbl_17_data_43788");
extern u8 lbl_17_data_439D4__fzgx_offset_0[] __asm__("lbl_17_data_439D4");
extern u8 lbl_17_data_43B78__fzgx_offset_0[] __asm__("lbl_17_data_43B78");
extern u8 lbl_17_data_43D70__fzgx_offset_0[] __asm__("lbl_17_data_43D70");
extern u8 lbl_17_data_43F14__fzgx_offset_0[] __asm__("lbl_17_data_43F14");
extern u8 lbl_17_data_441B4__fzgx_offset_0[] __asm__("lbl_17_data_441B4");
extern u8 lbl_17_data_44454__fzgx_offset_0[] __asm__("lbl_17_data_44454");
extern u8 lbl_17_data_446A0__fzgx_offset_0[] __asm__("lbl_17_data_446A0");
extern u8 lbl_17_data_448EC__fzgx_offset_0[] __asm__("lbl_17_data_448EC");
extern u8 lbl_17_data_44B8C__fzgx_offset_0[] __asm__("lbl_17_data_44B8C");
extern u8 lbl_17_data_44D84__fzgx_offset_0[] __asm__("lbl_17_data_44D84");
extern u8 lbl_17_data_44F7C__fzgx_offset_0[] __asm__("lbl_17_data_44F7C");
extern u8 lbl_17_data_45174__fzgx_offset_0[] __asm__("lbl_17_data_45174");
extern u8 lbl_17_data_4536C__fzgx_offset_0[] __asm__("lbl_17_data_4536C");
extern u8 lbl_17_data_45708__fzgx_offset_0[] __asm__("lbl_17_data_45708");
extern u8 lbl_17_data_45900__fzgx_offset_0[] __asm__("lbl_17_data_45900");
extern u8 lbl_17_data_45C48__fzgx_offset_0[] __asm__("lbl_17_data_45C48");
extern u8 lbl_17_data_45E40__fzgx_offset_0[] __asm__("lbl_17_data_45E40");
extern u8 lbl_17_data_45E4__fzgx_offset_0[] __asm__("lbl_17_data_45E4");
extern u8 lbl_17_data_45FE4__fzgx_offset_0[] __asm__("lbl_17_data_45FE4");
extern u8 lbl_17_data_46230__fzgx_offset_0[] __asm__("lbl_17_data_46230");
extern u8 lbl_17_data_46524__fzgx_offset_0[] __asm__("lbl_17_data_46524");
extern u8 lbl_17_data_4671C__fzgx_offset_0[] __asm__("lbl_17_data_4671C");
extern u8 lbl_17_data_46A64__fzgx_offset_0[] __asm__("lbl_17_data_46A64");
extern u8 lbl_17_data_46C5C__fzgx_offset_0[] __asm__("lbl_17_data_46C5C");
extern u8 lbl_17_data_46E54__fzgx_offset_0[] __asm__("lbl_17_data_46E54");
extern u8 lbl_17_data_470F4__fzgx_offset_0[] __asm__("lbl_17_data_470F4");
extern u8 lbl_17_data_47244__fzgx_offset_0[] __asm__("lbl_17_data_47244");
extern u8 lbl_17_data_47394__fzgx_offset_0[] __asm__("lbl_17_data_47394");
extern u8 lbl_17_data_47688__fzgx_offset_0[] __asm__("lbl_17_data_47688");
extern u8 lbl_17_data_4782C__fzgx_offset_0[] __asm__("lbl_17_data_4782C");
extern u8 lbl_17_data_47A24__fzgx_offset_0[] __asm__("lbl_17_data_47A24");
extern u8 lbl_17_data_47D18__fzgx_offset_0[] __asm__("lbl_17_data_47D18");
extern u8 lbl_17_data_47FB8__fzgx_offset_0[] __asm__("lbl_17_data_47FB8");
extern u8 lbl_17_data_481B0__fzgx_offset_0[] __asm__("lbl_17_data_481B0");
extern u8 lbl_17_data_483FC__fzgx_offset_0[] __asm__("lbl_17_data_483FC");
extern u8 lbl_17_data_4869C__fzgx_offset_0[] __asm__("lbl_17_data_4869C");
extern u8 lbl_17_data_4884__fzgx_offset_0[] __asm__("lbl_17_data_4884");
extern u8 lbl_17_data_48894__fzgx_offset_0[] __asm__("lbl_17_data_48894");
extern u8 lbl_17_data_48C30__fzgx_offset_0[] __asm__("lbl_17_data_48C30");
extern u8 lbl_17_data_48F78__fzgx_offset_0[] __asm__("lbl_17_data_48F78");
extern u8 lbl_17_data_492C0__fzgx_offset_0[] __asm__("lbl_17_data_492C0");
extern u8 lbl_17_data_494B8__fzgx_offset_0[] __asm__("lbl_17_data_494B8");
extern u8 lbl_17_data_49704__fzgx_offset_0[] __asm__("lbl_17_data_49704");
extern u8 lbl_17_data_498FC__fzgx_offset_0[] __asm__("lbl_17_data_498FC");
extern u8 lbl_17_data_49AF4__fzgx_offset_0[] __asm__("lbl_17_data_49AF4");
extern u8 lbl_17_data_49D40__fzgx_offset_0[] __asm__("lbl_17_data_49D40");
extern u8 lbl_17_data_49EE4__fzgx_offset_0[] __asm__("lbl_17_data_49EE4");
extern u8 lbl_17_data_4A0DC__fzgx_offset_0[] __asm__("lbl_17_data_4A0DC");
extern u8 lbl_17_data_4A328__fzgx_offset_0[] __asm__("lbl_17_data_4A328");
extern u8 lbl_17_data_4A5C8__fzgx_offset_0[] __asm__("lbl_17_data_4A5C8");
extern u8 lbl_17_data_4A868__fzgx_offset_0[] __asm__("lbl_17_data_4A868");
extern u8 lbl_17_data_4AAB4__fzgx_offset_0[] __asm__("lbl_17_data_4AAB4");
extern u8 lbl_17_data_4ACAC__fzgx_offset_0[] __asm__("lbl_17_data_4ACAC");
extern u8 lbl_17_data_4AF4C__fzgx_offset_0[] __asm__("lbl_17_data_4AF4C");
extern u8 lbl_17_data_4B294__fzgx_offset_0[] __asm__("lbl_17_data_4B294");
extern u8 lbl_17_data_4B534__fzgx_offset_0[] __asm__("lbl_17_data_4B534");
extern u8 lbl_17_data_4B78__fzgx_offset_0[] __asm__("lbl_17_data_4B78");
extern u8 lbl_17_data_4B7D4__fzgx_offset_0[] __asm__("lbl_17_data_4B7D4");
extern u8 lbl_17_data_4BA74__fzgx_offset_0[] __asm__("lbl_17_data_4BA74");
extern u8 lbl_17_data_4BD14__fzgx_offset_0[] __asm__("lbl_17_data_4BD14");
extern u8 lbl_17_data_4C008__fzgx_offset_0[] __asm__("lbl_17_data_4C008");
extern u8 lbl_17_data_4C200__fzgx_offset_0[] __asm__("lbl_17_data_4C200");
extern u8 lbl_17_data_4C3A4__fzgx_offset_0[] __asm__("lbl_17_data_4C3A4");
extern u8 lbl_17_data_4C644__fzgx_offset_0[] __asm__("lbl_17_data_4C644");
extern u8 lbl_17_data_4C9E0__fzgx_offset_0[] __asm__("lbl_17_data_4C9E0");
extern u8 lbl_17_data_4CD28__fzgx_offset_0[] __asm__("lbl_17_data_4CD28");
extern u8 lbl_17_data_4D118__fzgx_offset_0[] __asm__("lbl_17_data_4D118");
extern u8 lbl_17_data_4D310__fzgx_offset_0[] __asm__("lbl_17_data_4D310");
extern u8 lbl_17_data_4D508__fzgx_offset_0[] __asm__("lbl_17_data_4D508");
extern u8 lbl_17_data_4D70__fzgx_offset_0[] __asm__("lbl_17_data_4D70");
extern u8 lbl_17_data_4D850__fzgx_offset_0[] __asm__("lbl_17_data_4D850");
extern u8 lbl_17_data_4DC40__fzgx_offset_0[] __asm__("lbl_17_data_4DC40");
extern u8 lbl_17_data_4DDE4__fzgx_offset_0[] __asm__("lbl_17_data_4DDE4");
extern u8 lbl_17_data_4E1D4__fzgx_offset_0[] __asm__("lbl_17_data_4E1D4");
extern u8 lbl_17_data_4E5C4__fzgx_offset_0[] __asm__("lbl_17_data_4E5C4");
extern u8 lbl_17_data_4E960__fzgx_offset_0[] __asm__("lbl_17_data_4E960");
extern u8 lbl_17_data_4EC00__fzgx_offset_0[] __asm__("lbl_17_data_4EC00");
extern u8 lbl_17_data_4EDA4__fzgx_offset_0[] __asm__("lbl_17_data_4EDA4");
extern u8 lbl_17_data_4EF9C__fzgx_offset_0[] __asm__("lbl_17_data_4EF9C");
extern u8 lbl_17_data_4F1E8__fzgx_offset_0[] __asm__("lbl_17_data_4F1E8");
extern u8 lbl_17_data_4F434__fzgx_offset_0[] __asm__("lbl_17_data_4F434");
extern u8 lbl_17_data_4F62C__fzgx_offset_0[] __asm__("lbl_17_data_4F62C");
extern u8 lbl_17_data_4F824__fzgx_offset_0[] __asm__("lbl_17_data_4F824");
extern u8 lbl_17_data_4FA70__fzgx_offset_0[] __asm__("lbl_17_data_4FA70");
extern u8 lbl_17_data_4FBC__fzgx_offset_0[] __asm__("lbl_17_data_4FBC");
extern u8 lbl_17_data_4FDB8__fzgx_offset_0[] __asm__("lbl_17_data_4FDB8");
extern u8 lbl_17_data_50004__fzgx_offset_0[] __asm__("lbl_17_data_50004");
extern u8 lbl_17_data_502A4__fzgx_offset_0[] __asm__("lbl_17_data_502A4");
extern u8 lbl_17_data_50544__fzgx_offset_0[] __asm__("lbl_17_data_50544");
extern u8 lbl_17_data_50790__fzgx_offset_0[] __asm__("lbl_17_data_50790");
extern u8 lbl_17_data_509DC__fzgx_offset_0[] __asm__("lbl_17_data_509DC");
extern u8 lbl_17_data_50DCC__fzgx_offset_0[] __asm__("lbl_17_data_50DCC");
extern u8 lbl_17_data_51018__fzgx_offset_0[] __asm__("lbl_17_data_51018");
extern u8 lbl_17_data_510C__fzgx_offset_0[] __asm__("lbl_17_data_510C");
extern u8 lbl_17_data_512B8__fzgx_offset_0[] __asm__("lbl_17_data_512B8");
extern u8 lbl_17_data_5145C__fzgx_offset_0[] __asm__("lbl_17_data_5145C");
extern u8 lbl_17_data_516FC__fzgx_offset_0[] __asm__("lbl_17_data_516FC");
extern u8 lbl_17_data_518F4__fzgx_offset_0[] __asm__("lbl_17_data_518F4");
extern u8 lbl_17_data_51B40__fzgx_offset_0[] __asm__("lbl_17_data_51B40");
extern u8 lbl_17_data_51DE0__fzgx_offset_0[] __asm__("lbl_17_data_51DE0");
extern u8 lbl_17_data_52080__fzgx_offset_0[] __asm__("lbl_17_data_52080");
extern u8 lbl_17_data_52278__fzgx_offset_0[] __asm__("lbl_17_data_52278");
extern u8 lbl_17_data_5256C__fzgx_offset_0[] __asm__("lbl_17_data_5256C");
extern u8 lbl_17_data_525C__fzgx_offset_0[] __asm__("lbl_17_data_525C");
extern u8 lbl_17_data_52764__fzgx_offset_0[] __asm__("lbl_17_data_52764");
extern u8 lbl_17_data_52AAC__fzgx_offset_0[] __asm__("lbl_17_data_52AAC");
extern u8 lbl_17_data_52CF8__fzgx_offset_0[] __asm__("lbl_17_data_52CF8");
extern u8 lbl_17_data_52EF0__fzgx_offset_0[] __asm__("lbl_17_data_52EF0");
extern u8 lbl_17_data_53238__fzgx_offset_0[] __asm__("lbl_17_data_53238");
extern u8 lbl_17_data_53430__fzgx_offset_0[] __asm__("lbl_17_data_53430");
extern u8 lbl_17_data_53724__fzgx_offset_0[] __asm__("lbl_17_data_53724");
extern u8 lbl_17_data_539C4__fzgx_offset_0[] __asm__("lbl_17_data_539C4");
extern u8 lbl_17_data_53C10__fzgx_offset_0[] __asm__("lbl_17_data_53C10");
extern u8 lbl_17_data_53DB4__fzgx_offset_0[] __asm__("lbl_17_data_53DB4");
extern u8 lbl_17_data_54000__fzgx_offset_0[] __asm__("lbl_17_data_54000");
extern u8 lbl_17_data_5400__fzgx_offset_0[] __asm__("lbl_17_data_5400");
extern u8 lbl_17_data_540__fzgx_offset_0[] __asm__("lbl_17_data_540");
extern u8 lbl_17_data_541A4__fzgx_offset_0[] __asm__("lbl_17_data_541A4");
extern u8 lbl_17_data_5439C__fzgx_offset_0[] __asm__("lbl_17_data_5439C");
extern u8 lbl_17_data_54594__fzgx_offset_0[] __asm__("lbl_17_data_54594");
extern u8 lbl_17_data_54834__fzgx_offset_0[] __asm__("lbl_17_data_54834");
extern u8 lbl_17_data_54A80__fzgx_offset_0[] __asm__("lbl_17_data_54A80");
extern u8 lbl_17_data_54D20__fzgx_offset_0[] __asm__("lbl_17_data_54D20");
extern u8 lbl_17_data_54FC0__fzgx_offset_0[] __asm__("lbl_17_data_54FC0");
extern u8 lbl_17_data_55260__fzgx_offset_0[] __asm__("lbl_17_data_55260");
extern u8 lbl_17_data_5550__fzgx_offset_0[] __asm__("lbl_17_data_5550");
extern u8 lbl_17_data_555A8__fzgx_offset_0[] __asm__("lbl_17_data_555A8");
extern u8 lbl_17_data_558F0__fzgx_offset_0[] __asm__("lbl_17_data_558F0");
extern u8 lbl_17_data_55BE4__fzgx_offset_0[] __asm__("lbl_17_data_55BE4");
extern u8 lbl_17_data_55F2C__fzgx_offset_0[] __asm__("lbl_17_data_55F2C");
extern u8 lbl_17_data_56220__fzgx_offset_0[] __asm__("lbl_17_data_56220");
extern u8 lbl_17_data_56370__fzgx_offset_0[] __asm__("lbl_17_data_56370");
extern u8 lbl_17_data_56514__fzgx_offset_0[] __asm__("lbl_17_data_56514");
extern u8 lbl_17_data_566B8__fzgx_offset_0[] __asm__("lbl_17_data_566B8");
extern u8 lbl_17_data_5685C__fzgx_offset_0[] __asm__("lbl_17_data_5685C");
extern u8 lbl_17_data_56A54__fzgx_offset_0[] __asm__("lbl_17_data_56A54");
extern u8 lbl_17_data_56BA4__fzgx_offset_0[] __asm__("lbl_17_data_56BA4");
extern u8 lbl_17_data_56D9C__fzgx_offset_0[] __asm__("lbl_17_data_56D9C");
extern u8 lbl_17_data_56F40__fzgx_offset_0[] __asm__("lbl_17_data_56F40");
extern u8 lbl_17_data_56F4__fzgx_offset_0[] __asm__("lbl_17_data_56F4");
extern u8 lbl_17_data_57138__fzgx_offset_0[] __asm__("lbl_17_data_57138");
extern u8 lbl_17_data_57330__fzgx_offset_0[] __asm__("lbl_17_data_57330");
extern u8 lbl_17_data_574D4__fzgx_offset_0[] __asm__("lbl_17_data_574D4");
extern u8 lbl_17_data_57678__fzgx_offset_0[] __asm__("lbl_17_data_57678");
extern u8 lbl_17_data_57870__fzgx_offset_0[] __asm__("lbl_17_data_57870");
extern u8 lbl_17_data_57ABC__fzgx_offset_0[] __asm__("lbl_17_data_57ABC");
extern u8 lbl_17_data_57D08__fzgx_offset_0[] __asm__("lbl_17_data_57D08");
extern u8 lbl_17_data_57F54__fzgx_offset_0[] __asm__("lbl_17_data_57F54");
extern u8 lbl_17_data_580A4__fzgx_offset_0[] __asm__("lbl_17_data_580A4");
extern u8 lbl_17_data_581F4__fzgx_offset_0[] __asm__("lbl_17_data_581F4");
extern u8 lbl_17_data_583EC__fzgx_offset_0[] __asm__("lbl_17_data_583EC");
extern u8 lbl_17_data_5853C__fzgx_offset_0[] __asm__("lbl_17_data_5853C");
extern u8 lbl_17_data_58788__fzgx_offset_0[] __asm__("lbl_17_data_58788");
extern u8 lbl_17_data_5898__fzgx_offset_0[] __asm__("lbl_17_data_5898");
extern u8 lbl_17_data_589D4__fzgx_offset_0[] __asm__("lbl_17_data_589D4");
extern u8 lbl_17_data_58BCC__fzgx_offset_0[] __asm__("lbl_17_data_58BCC");
extern u8 lbl_17_data_58D70__fzgx_offset_0[] __asm__("lbl_17_data_58D70");
extern u8 lbl_17_data_58F68__fzgx_offset_0[] __asm__("lbl_17_data_58F68");
extern u8 lbl_17_data_59160__fzgx_offset_0[] __asm__("lbl_17_data_59160");
extern u8 lbl_17_data_59400__fzgx_offset_0[] __asm__("lbl_17_data_59400");
extern u8 lbl_17_data_5964C__fzgx_offset_0[] __asm__("lbl_17_data_5964C");
extern u8 lbl_17_data_59844__fzgx_offset_0[] __asm__("lbl_17_data_59844");
extern u8 lbl_17_data_59A90__fzgx_offset_0[] __asm__("lbl_17_data_59A90");
extern u8 lbl_17_data_59CDC__fzgx_offset_0[] __asm__("lbl_17_data_59CDC");
extern u8 lbl_17_data_59F7C__fzgx_offset_0[] __asm__("lbl_17_data_59F7C");
extern u8 lbl_17_data_5A120__fzgx_offset_0[] __asm__("lbl_17_data_5A120");
extern u8 lbl_17_data_5A2C4__fzgx_offset_0[] __asm__("lbl_17_data_5A2C4");
extern u8 lbl_17_data_5A4BC__fzgx_offset_0[] __asm__("lbl_17_data_5A4BC");
extern u8 lbl_17_data_5A660__fzgx_offset_0[] __asm__("lbl_17_data_5A660");
extern u8 lbl_17_data_5A804__fzgx_offset_0[] __asm__("lbl_17_data_5A804");
extern u8 lbl_17_data_5A90__fzgx_offset_0[] __asm__("lbl_17_data_5A90");
extern u8 lbl_17_data_5A9FC__fzgx_offset_0[] __asm__("lbl_17_data_5A9FC");
extern u8 lbl_17_data_5AC9C__fzgx_offset_0[] __asm__("lbl_17_data_5AC9C");
extern u8 lbl_17_data_5AFE4__fzgx_offset_0[] __asm__("lbl_17_data_5AFE4");
extern u8 lbl_17_data_5B230__fzgx_offset_0[] __asm__("lbl_17_data_5B230");
extern u8 lbl_17_data_5B4D0__fzgx_offset_0[] __asm__("lbl_17_data_5B4D0");
extern u8 lbl_17_data_5B770__fzgx_offset_0[] __asm__("lbl_17_data_5B770");
extern u8 lbl_17_data_5BA10__fzgx_offset_0[] __asm__("lbl_17_data_5BA10");
extern u8 lbl_17_data_5BCB0__fzgx_offset_0[] __asm__("lbl_17_data_5BCB0");
extern u8 lbl_17_data_5BF50__fzgx_offset_0[] __asm__("lbl_17_data_5BF50");
extern u8 lbl_17_data_5C298__fzgx_offset_0[] __asm__("lbl_17_data_5C298");
extern u8 lbl_17_data_5C34__fzgx_offset_0[] __asm__("lbl_17_data_5C34");
extern u8 lbl_17_data_5C490__fzgx_offset_0[] __asm__("lbl_17_data_5C490");
extern u8 lbl_17_data_5C634__fzgx_offset_0[] __asm__("lbl_17_data_5C634");
extern u8 lbl_17_data_5C82C__fzgx_offset_0[] __asm__("lbl_17_data_5C82C");
extern u8 lbl_17_data_5CA24__fzgx_offset_0[] __asm__("lbl_17_data_5CA24");
extern u8 lbl_17_data_5CC70__fzgx_offset_0[] __asm__("lbl_17_data_5CC70");
extern u8 lbl_17_data_5CE68__fzgx_offset_0[] __asm__("lbl_17_data_5CE68");
extern u8 lbl_17_data_5D108__fzgx_offset_0[] __asm__("lbl_17_data_5D108");
extern u8 lbl_17_data_5D3A8__fzgx_offset_0[] __asm__("lbl_17_data_5D3A8");
extern u8 lbl_17_data_5D69C__fzgx_offset_0[] __asm__("lbl_17_data_5D69C");
extern u8 lbl_17_data_5D93C__fzgx_offset_0[] __asm__("lbl_17_data_5D93C");
extern u8 lbl_17_data_5DC30__fzgx_offset_0[] __asm__("lbl_17_data_5DC30");
extern u8 lbl_17_data_5DD8__fzgx_offset_0[] __asm__("lbl_17_data_5DD8");
extern u8 lbl_17_data_5E074__fzgx_offset_0[] __asm__("lbl_17_data_5E074");
extern u8 lbl_17_data_5E368__fzgx_offset_0[] __asm__("lbl_17_data_5E368");
extern u8 lbl_17_data_5E608__fzgx_offset_0[] __asm__("lbl_17_data_5E608");
extern u8 lbl_17_data_5E8A8__fzgx_offset_0[] __asm__("lbl_17_data_5E8A8");
extern u8 lbl_17_data_5EAF4__fzgx_offset_0[] __asm__("lbl_17_data_5EAF4");
extern u8 lbl_17_data_5EE90__fzgx_offset_0[] __asm__("lbl_17_data_5EE90");
extern u8 lbl_17_data_5EEA4__fzgx_offset_0[] __asm__("lbl_17_data_5EEA4");
extern u8 lbl_17_data_5EEB0__fzgx_offset_0[] __asm__("lbl_17_data_5EEB0");
extern u8 lbl_17_data_5EEBC__fzgx_offset_0[] __asm__("lbl_17_data_5EEBC");
extern u8 lbl_17_data_5EEC8__fzgx_offset_0[] __asm__("lbl_17_data_5EEC8");
extern u8 lbl_17_data_5EED4__fzgx_offset_0[] __asm__("lbl_17_data_5EED4");
extern u8 lbl_17_data_5EF04__fzgx_offset_0[] __asm__("lbl_17_data_5EF04");
extern u8 lbl_17_data_5EF28__fzgx_offset_0[] __asm__("lbl_17_data_5EF28");
extern u8 lbl_17_data_5EF38__fzgx_offset_0[] __asm__("lbl_17_data_5EF38");
extern u8 lbl_17_data_5EF48__fzgx_offset_0[] __asm__("lbl_17_data_5EF48");
extern u8 lbl_17_data_5EF58__fzgx_offset_0[] __asm__("lbl_17_data_5EF58");
extern u8 lbl_17_data_5EF68__fzgx_offset_0[] __asm__("lbl_17_data_5EF68");
extern u8 lbl_17_data_5EFA0__fzgx_offset_0[] __asm__("lbl_17_data_5EFA0");
extern u8 lbl_17_data_5EFDC__fzgx_offset_0[] __asm__("lbl_17_data_5EFDC");
extern u8 lbl_17_data_5F034__fzgx_offset_0[] __asm__("lbl_17_data_5F034");
extern u8 lbl_17_data_5F080__fzgx_offset_0[] __asm__("lbl_17_data_5F080");
extern u8 lbl_17_data_5F0D4__fzgx_offset_0[] __asm__("lbl_17_data_5F0D4");
extern u8 lbl_17_data_5F134__fzgx_offset_0[] __asm__("lbl_17_data_5F134");
extern u8 lbl_17_data_5F180__fzgx_offset_0[] __asm__("lbl_17_data_5F180");
extern u8 lbl_17_data_5F184__fzgx_offset_0[] __asm__("lbl_17_data_5F184");
extern u8 lbl_17_data_5F188__fzgx_offset_0[] __asm__("lbl_17_data_5F188");
extern u8 lbl_17_data_5F18C__fzgx_offset_0[] __asm__("lbl_17_data_5F18C");
extern u8 lbl_17_data_5F190__fzgx_offset_0[] __asm__("lbl_17_data_5F190");
extern u8 lbl_17_data_5F1C0__fzgx_offset_0[] __asm__("lbl_17_data_5F1C0");
extern u8 lbl_17_data_5F1FC__fzgx_offset_0[] __asm__("lbl_17_data_5F1FC");
extern u8 lbl_17_data_5F22C__fzgx_offset_0[] __asm__("lbl_17_data_5F22C");
extern u8 lbl_17_data_5F25C__fzgx_offset_0[] __asm__("lbl_17_data_5F25C");
extern u8 lbl_17_data_5F2A4__fzgx_offset_0[] __asm__("lbl_17_data_5F2A4");
extern u8 lbl_17_data_5F368__fzgx_offset_0[] __asm__("lbl_17_data_5F368");
extern u8 lbl_17_data_5F3B4__fzgx_offset_0[] __asm__("lbl_17_data_5F3B4");
extern u8 lbl_17_data_5F410__fzgx_offset_0[] __asm__("lbl_17_data_5F410");
extern u8 lbl_17_data_5F468__fzgx_offset_0[] __asm__("lbl_17_data_5F468");
extern u8 lbl_17_data_5F4AC__fzgx_offset_0[] __asm__("lbl_17_data_5F4AC");
extern u8 lbl_17_data_5F508__fzgx_offset_0[] __asm__("lbl_17_data_5F508");
extern u8 lbl_17_data_5F54C__fzgx_offset_0[] __asm__("lbl_17_data_5F54C");
extern u8 lbl_17_data_5F588__fzgx_offset_0[] __asm__("lbl_17_data_5F588");
extern u8 lbl_17_data_5F5D8__fzgx_offset_0[] __asm__("lbl_17_data_5F5D8");
extern u8 lbl_17_data_5F61C__fzgx_offset_0[] __asm__("lbl_17_data_5F61C");
extern u8 lbl_17_data_5F6DC__fzgx_offset_0[] __asm__("lbl_17_data_5F6DC");
extern u8 lbl_17_data_5F734__fzgx_offset_0[] __asm__("lbl_17_data_5F734");
extern u8 lbl_17_data_5F774__fzgx_offset_0[] __asm__("lbl_17_data_5F774");
extern u8 lbl_17_data_5F7B8__fzgx_offset_0[] __asm__("lbl_17_data_5F7B8");
extern u8 lbl_17_data_5F7C__fzgx_offset_0[] __asm__("lbl_17_data_5F7C");
extern u8 lbl_17_data_5F828__fzgx_offset_0[] __asm__("lbl_17_data_5F828");
extern u8 lbl_17_data_5F870__fzgx_offset_0[] __asm__("lbl_17_data_5F870");
extern u8 lbl_17_data_5F8B8__fzgx_offset_0[] __asm__("lbl_17_data_5F8B8");
extern u8 lbl_17_data_5F8EC__fzgx_offset_0[] __asm__("lbl_17_data_5F8EC");
extern u8 lbl_17_data_5F924__fzgx_offset_0[] __asm__("lbl_17_data_5F924");
extern u8 lbl_17_data_5F968__fzgx_offset_0[] __asm__("lbl_17_data_5F968");
extern u8 lbl_17_data_5FA14__fzgx_offset_0[] __asm__("lbl_17_data_5FA14");
extern u8 lbl_17_data_5FA9C__fzgx_offset_0[] __asm__("lbl_17_data_5FA9C");
extern u8 lbl_17_data_5FAB8__fzgx_offset_0[] __asm__("lbl_17_data_5FAB8");
extern u8 lbl_17_data_5FAD4__fzgx_offset_0[] __asm__("lbl_17_data_5FAD4");
extern u8 lbl_17_data_5FAF0__fzgx_offset_0[] __asm__("lbl_17_data_5FAF0");
extern u8 lbl_17_data_5FB0C__fzgx_offset_0[] __asm__("lbl_17_data_5FB0C");
extern u8 lbl_17_data_602E0__fzgx_offset_0[] __asm__("lbl_17_data_602E0");
extern u8 lbl_17_data_603A4__fzgx_offset_0[] __asm__("lbl_17_data_603A4");
extern u8 lbl_17_data_60BA4__fzgx_offset_0[] __asm__("lbl_17_data_60BA4");
extern u8 lbl_17_data_60C54__fzgx_offset_0[] __asm__("lbl_17_data_60C54");
extern u8 lbl_17_data_61468__fzgx_offset_0[] __asm__("lbl_17_data_61468");
extern u8 lbl_17_data_61518__fzgx_offset_0[] __asm__("lbl_17_data_61518");
extern u8 lbl_17_data_61D2C__fzgx_offset_0[] __asm__("lbl_17_data_61D2C");
extern u8 lbl_17_data_61DC0__fzgx_offset_0[] __asm__("lbl_17_data_61DC0");
extern u8 lbl_17_data_625A4__fzgx_offset_0[] __asm__("lbl_17_data_625A4");
extern u8 lbl_17_data_625C4__fzgx_offset_0[] __asm__("lbl_17_data_625C4");
extern u8 lbl_17_data_625EC__fzgx_offset_0[] __asm__("lbl_17_data_625EC");
extern u8 lbl_17_data_6260C__fzgx_offset_0[] __asm__("lbl_17_data_6260C");
extern u8 lbl_17_data_62638__fzgx_offset_0[] __asm__("lbl_17_data_62638");
extern u8 lbl_17_data_62654__fzgx_offset_0[] __asm__("lbl_17_data_62654");
extern u8 lbl_17_data_6267C__fzgx_offset_0[] __asm__("lbl_17_data_6267C");
extern u8 lbl_17_data_626B0__fzgx_offset_0[] __asm__("lbl_17_data_626B0");
extern u8 lbl_17_data_626D4__fzgx_offset_0[] __asm__("lbl_17_data_626D4");
extern u8 lbl_17_data_62700__fzgx_offset_0[] __asm__("lbl_17_data_62700");
extern u8 lbl_17_data_6270__fzgx_offset_0[] __asm__("lbl_17_data_6270");
extern u8 lbl_17_data_62718__fzgx_offset_0[] __asm__("lbl_17_data_62718");
extern u8 lbl_17_data_62728__fzgx_offset_0[] __asm__("lbl_17_data_62728");
extern u8 lbl_17_data_62738__fzgx_offset_0[] __asm__("lbl_17_data_62738");
extern u8 lbl_17_data_62748__fzgx_offset_0[] __asm__("lbl_17_data_62748");
extern u8 lbl_17_data_62758__fzgx_offset_0[] __asm__("lbl_17_data_62758");
extern u8 lbl_17_data_62768__fzgx_offset_0[] __asm__("lbl_17_data_62768");
extern u8 lbl_17_data_627B8__fzgx_offset_0[] __asm__("lbl_17_data_627B8");
extern u8 lbl_17_data_627CC__fzgx_offset_0[] __asm__("lbl_17_data_627CC");
extern u8 lbl_17_data_627E4__fzgx_offset_0[] __asm__("lbl_17_data_627E4");
extern u8 lbl_17_data_627FC__fzgx_offset_0[] __asm__("lbl_17_data_627FC");
extern u8 lbl_17_data_62814__fzgx_offset_0[] __asm__("lbl_17_data_62814");
extern u8 lbl_17_data_62844__fzgx_offset_0[] __asm__("lbl_17_data_62844");
extern u8 lbl_17_data_6284C__fzgx_offset_0[] __asm__("lbl_17_data_6284C");
extern u8 lbl_17_data_6285C__fzgx_offset_0[] __asm__("lbl_17_data_6285C");
extern u8 lbl_17_data_6286C__fzgx_offset_0[] __asm__("lbl_17_data_6286C");
extern u8 lbl_17_data_6287C__fzgx_offset_0[] __asm__("lbl_17_data_6287C");
extern u8 lbl_17_data_628A4__fzgx_offset_0[] __asm__("lbl_17_data_628A4");
extern u8 lbl_17_data_628AC__fzgx_offset_0[] __asm__("lbl_17_data_628AC");
extern u8 lbl_17_data_628B8__fzgx_offset_0[] __asm__("lbl_17_data_628B8");
extern u8 lbl_17_data_628C8__fzgx_offset_0[] __asm__("lbl_17_data_628C8");
extern u8 lbl_17_data_628D4__fzgx_offset_0[] __asm__("lbl_17_data_628D4");
extern u8 lbl_17_data_628E0__fzgx_offset_0[] __asm__("lbl_17_data_628E0");
extern u8 lbl_17_data_62978__fzgx_offset_0[] __asm__("lbl_17_data_62978");
extern u8 lbl_17_data_62988__fzgx_offset_0[] __asm__("lbl_17_data_62988");
extern u8 lbl_17_data_62998__fzgx_offset_0[] __asm__("lbl_17_data_62998");
extern u8 lbl_17_data_629A8__fzgx_offset_0[] __asm__("lbl_17_data_629A8");
extern u8 lbl_17_data_62A18__fzgx_offset_0[] __asm__("lbl_17_data_62A18");
extern u8 lbl_17_data_62A20__fzgx_offset_0[] __asm__("lbl_17_data_62A20");
extern u8 lbl_17_data_62A28__fzgx_offset_0[] __asm__("lbl_17_data_62A28");
extern u8 lbl_17_data_62A30__fzgx_offset_0[] __asm__("lbl_17_data_62A30");
extern u8 lbl_17_data_62CDC__fzgx_offset_0[] __asm__("lbl_17_data_62CDC");
extern u8 lbl_17_data_62CE4__fzgx_offset_0[] __asm__("lbl_17_data_62CE4");
extern u8 lbl_17_data_62CEC__fzgx_offset_0[] __asm__("lbl_17_data_62CEC");
extern u8 lbl_17_data_62CF4__fzgx_offset_0[] __asm__("lbl_17_data_62CF4");
extern u8 lbl_17_data_62CFC__fzgx_offset_0[] __asm__("lbl_17_data_62CFC");
extern u8 lbl_17_data_62D04__fzgx_offset_0[] __asm__("lbl_17_data_62D04");
extern u8 lbl_17_data_62D10__fzgx_offset_0[] __asm__("lbl_17_data_62D10");
extern u8 lbl_17_data_6309C__fzgx_offset_0[] __asm__("lbl_17_data_6309C");
extern u8 lbl_17_data_630A8__fzgx_offset_0[] __asm__("lbl_17_data_630A8");
extern u8 lbl_17_data_630B0__fzgx_offset_0[] __asm__("lbl_17_data_630B0");
extern u8 lbl_17_data_630B8__fzgx_offset_0[] __asm__("lbl_17_data_630B8");
extern u8 lbl_17_data_630D0__fzgx_offset_0[] __asm__("lbl_17_data_630D0");
extern u8 lbl_17_data_630D8__fzgx_offset_0[] __asm__("lbl_17_data_630D8");
extern u8 lbl_17_data_630E0__fzgx_offset_0[] __asm__("lbl_17_data_630E0");
extern u8 lbl_17_data_630E8__fzgx_offset_0[] __asm__("lbl_17_data_630E8");
extern u8 lbl_17_data_630F0__fzgx_offset_0[] __asm__("lbl_17_data_630F0");
extern u8 lbl_17_data_630F8__fzgx_offset_0[] __asm__("lbl_17_data_630F8");
extern u8 lbl_17_data_63100__fzgx_offset_0[] __asm__("lbl_17_data_63100");
extern u8 lbl_17_data_63108__fzgx_offset_0[] __asm__("lbl_17_data_63108");
extern u8 lbl_17_data_63110__fzgx_offset_0[] __asm__("lbl_17_data_63110");
extern u8 lbl_17_data_63118__fzgx_offset_0[] __asm__("lbl_17_data_63118");
extern u8 lbl_17_data_63120__fzgx_offset_0[] __asm__("lbl_17_data_63120");
extern u8 lbl_17_data_63128__fzgx_offset_0[] __asm__("lbl_17_data_63128");
extern u8 lbl_17_data_63130__fzgx_offset_0[] __asm__("lbl_17_data_63130");
extern u8 lbl_17_data_63138__fzgx_offset_0[] __asm__("lbl_17_data_63138");
extern u8 lbl_17_data_63140__fzgx_offset_0[] __asm__("lbl_17_data_63140");
extern u8 lbl_17_data_63148__fzgx_offset_0[] __asm__("lbl_17_data_63148");
extern u8 lbl_17_data_63E1C__fzgx_offset_0[] __asm__("lbl_17_data_63E1C");
extern u8 lbl_17_data_63E24__fzgx_offset_0[] __asm__("lbl_17_data_63E24");
extern u8 lbl_17_data_6468__fzgx_offset_0[] __asm__("lbl_17_data_6468");
extern u8 lbl_17_data_6708__fzgx_offset_0[] __asm__("lbl_17_data_6708");
extern u8 lbl_17_data_6900__fzgx_offset_0[] __asm__("lbl_17_data_6900");
extern u8 lbl_17_data_6AF8__fzgx_offset_0[] __asm__("lbl_17_data_6AF8");
extern u8 lbl_17_data_6D44__fzgx_offset_0[] __asm__("lbl_17_data_6D44");
extern u8 lbl_17_data_6E4__fzgx_offset_0[] __asm__("lbl_17_data_6E4");
extern u8 lbl_17_data_6F90__fzgx_offset_0[] __asm__("lbl_17_data_6F90");
extern u8 lbl_17_data_71DC__fzgx_offset_0[] __asm__("lbl_17_data_71DC");
extern u8 lbl_17_data_747C__fzgx_offset_0[] __asm__("lbl_17_data_747C");
extern u8 lbl_17_data_76C8__fzgx_offset_0[] __asm__("lbl_17_data_76C8");
extern u8 lbl_17_data_7A64__fzgx_offset_0[] __asm__("lbl_17_data_7A64");
extern u8 lbl_17_data_7CB0__fzgx_offset_0[] __asm__("lbl_17_data_7CB0");
extern u8 lbl_17_data_7EA8__fzgx_offset_0[] __asm__("lbl_17_data_7EA8");
extern u8 lbl_17_data_8148__fzgx_offset_0[] __asm__("lbl_17_data_8148");
extern u8 lbl_17_data_83E8__fzgx_offset_0[] __asm__("lbl_17_data_83E8");
extern u8 lbl_17_data_8634__fzgx_offset_0[] __asm__("lbl_17_data_8634");
extern u8 lbl_17_data_8928__fzgx_offset_0[] __asm__("lbl_17_data_8928");
extern u8 lbl_17_data_8C70__fzgx_offset_0[] __asm__("lbl_17_data_8C70");
extern u8 lbl_17_data_8DC__fzgx_offset_0[] __asm__("lbl_17_data_8DC");
extern u8 lbl_17_data_8F64__fzgx_offset_0[] __asm__("lbl_17_data_8F64");
extern u8 lbl_17_data_9258__fzgx_offset_0[] __asm__("lbl_17_data_9258");
extern u8 lbl_17_data_95A0__fzgx_offset_0[] __asm__("lbl_17_data_95A0");
extern u8 lbl_17_data_98E8__fzgx_offset_0[] __asm__("lbl_17_data_98E8");
extern u8 lbl_17_data_9B34__fzgx_offset_0[] __asm__("lbl_17_data_9B34");
extern u8 lbl_17_data_9CD8__fzgx_offset_0[] __asm__("lbl_17_data_9CD8");
extern u8 lbl_17_data_9ED0__fzgx_offset_0[] __asm__("lbl_17_data_9ED0");
extern u8 lbl_17_data_A0C8__fzgx_offset_0[] __asm__("lbl_17_data_A0C8");
extern u8 lbl_17_data_A314__fzgx_offset_0[] __asm__("lbl_17_data_A314");
extern u8 lbl_17_data_A5B4__fzgx_offset_0[] __asm__("lbl_17_data_A5B4");
extern u8 lbl_17_data_A854__fzgx_offset_0[] __asm__("lbl_17_data_A854");
extern u8 lbl_17_data_ABF0__fzgx_offset_0[] __asm__("lbl_17_data_ABF0");
extern u8 lbl_17_data_AE3C__fzgx_offset_0[] __asm__("lbl_17_data_AE3C");
extern u8 lbl_17_data_B184__fzgx_offset_0[] __asm__("lbl_17_data_B184");
extern u8 lbl_17_data_B424__fzgx_offset_0[] __asm__("lbl_17_data_B424");
extern u8 lbl_17_data_B61C__fzgx_offset_0[] __asm__("lbl_17_data_B61C");
extern u8 lbl_17_data_B7C__fzgx_offset_0[] __asm__("lbl_17_data_B7C");
extern u8 lbl_17_data_B910__fzgx_offset_0[] __asm__("lbl_17_data_B910");
extern u8 lbl_17_data_BC04__fzgx_offset_0[] __asm__("lbl_17_data_BC04");
extern u8 lbl_17_data_BEA4__fzgx_offset_0[] __asm__("lbl_17_data_BEA4");
extern u8 lbl_17_data_C1EC__fzgx_offset_0[] __asm__("lbl_17_data_C1EC");
extern u8 lbl_17_data_C3E4__fzgx_offset_0[] __asm__("lbl_17_data_C3E4");
extern u8 lbl_17_data_C5DC__fzgx_offset_0[] __asm__("lbl_17_data_C5DC");
extern u8 lbl_17_data_C87C__fzgx_offset_0[] __asm__("lbl_17_data_C87C");
extern u8 lbl_17_data_CA20__fzgx_offset_0[] __asm__("lbl_17_data_CA20");
extern u8 lbl_17_data_CC6C__fzgx_offset_0[] __asm__("lbl_17_data_CC6C");
extern u8 lbl_17_data_CE64__fzgx_offset_0[] __asm__("lbl_17_data_CE64");
extern u8 lbl_17_data_D05C__fzgx_offset_0[] __asm__("lbl_17_data_D05C");
extern u8 lbl_17_data_D254__fzgx_offset_0[] __asm__("lbl_17_data_D254");
extern u8 lbl_17_data_D44C__fzgx_offset_0[] __asm__("lbl_17_data_D44C");
extern u8 lbl_17_data_D644__fzgx_offset_0[] __asm__("lbl_17_data_D644");
extern u8 lbl_17_data_D74__fzgx_offset_0[] __asm__("lbl_17_data_D74");
extern u8 lbl_17_data_D7E8__fzgx_offset_0[] __asm__("lbl_17_data_D7E8");
extern u8 lbl_17_data_DA34__fzgx_offset_0[] __asm__("lbl_17_data_DA34");
extern u8 lbl_17_data_DC2C__fzgx_offset_0[] __asm__("lbl_17_data_DC2C");
extern u8 lbl_17_data_DE24__fzgx_offset_0[] __asm__("lbl_17_data_DE24");
extern u8 lbl_17_data_E0C4__fzgx_offset_0[] __asm__("lbl_17_data_E0C4");
extern u8 lbl_17_data_E364__fzgx_offset_0[] __asm__("lbl_17_data_E364");
extern u8 lbl_17_data_E5B0__fzgx_offset_0[] __asm__("lbl_17_data_E5B0");
extern u8 lbl_17_data_E7FC__fzgx_offset_0[] __asm__("lbl_17_data_E7FC");
extern u8 lbl_17_data_E9A0__fzgx_offset_0[] __asm__("lbl_17_data_E9A0");
extern u8 lbl_17_data_EB98__fzgx_offset_0[] __asm__("lbl_17_data_EB98");
extern u8 lbl_17_data_EDE4__fzgx_offset_0[] __asm__("lbl_17_data_EDE4");
extern u8 lbl_17_data_EF34__fzgx_offset_0[] __asm__("lbl_17_data_EF34");
extern u8 lbl_17_data_F180__fzgx_offset_0[] __asm__("lbl_17_data_F180");
extern u8 lbl_17_data_F378__fzgx_offset_0[] __asm__("lbl_17_data_F378");
extern u8 lbl_17_data_F51C__fzgx_offset_0[] __asm__("lbl_17_data_F51C");
extern u8 lbl_17_data_F6C0__fzgx_offset_0[] __asm__("lbl_17_data_F6C0");
extern u8 lbl_17_data_F90C__fzgx_offset_0[] __asm__("lbl_17_data_F90C");
extern u8 lbl_17_data_FB04__fzgx_offset_0[] __asm__("lbl_17_data_FB04");
extern u8 lbl_17_data_FCA8__fzgx_offset_0[] __asm__("lbl_17_data_FCA8");
extern u8 lbl_17_data_FEF4__fzgx_offset_0[] __asm__("lbl_17_data_FEF4");
#endif
extern s16 fn_1_12CCB0(s16 arg0, s16 arg1);
extern s32 fn_1_12CB04(s16 arg);
extern void fn_17_3A28(s16 a, s16 b, s16 c);
extern u32 lbl_17_bss_34[8];
extern u32 lbl_801A63C0;
extern void fn_17_4214(struct fn_17_4214_Arg0 *arg0);
extern void *fn_80071268(void *arg0, char *arg1);
extern void lbl_8006D9D8(fn_17_456C_Vec3 *);
extern void *fn_1_5448C(void *);
extern s32 fn_1_548EC(void *arg0);
extern InterviewBss198 lbl_17_bss_198;
extern InterviewBss4 lbl_17_bss_4;
extern uptr lbl_17_bss_14C;
extern InterviewBss150 lbl_17_bss_150;
extern void fn_1_80058(s8 arg0, u8 *arg1);
extern void fn_1_80294(fn_17_49DC_Entry *, fn_17_49DC_Model *, s32);
extern void fn_1_81164(fn_17_49DC_Model *, s16, s16);
extern void *fn_1_7F254(void *arg0, s16 arg1);
extern int fn_1_FD844(fn_17_49DC_Machine *, fn_17_49DC_Projector *);
extern char lbl_17_data_5EE90[18];
extern char lbl_17_data_5EEA4[12];
extern char lbl_17_data_5EEB0[12];
extern char lbl_17_data_5EEBC[12];
extern char lbl_17_data_5EEC8[12];
extern char lbl_17_data_5EF04[35];
extern char lbl_17_data_5EF28[14];
extern char lbl_17_data_5EF38[14];
extern char lbl_17_data_5EF48[14];
extern char lbl_17_data_5EF58[14];
extern char lbl_17_data_5EFA0[60];
extern char lbl_17_data_5EFDC[88];
extern char lbl_17_data_5F034[76];
extern char lbl_17_data_5F080[84];
extern char lbl_17_data_5F0D4[96];
extern char lbl_17_data_5F134[76];
extern char lbl_17_data_5F180[];
extern char lbl_17_data_5F184[];
extern char lbl_17_data_5F188[];
extern char lbl_17_data_5F18C[];
extern char lbl_17_data_5F190[48];
extern char lbl_17_data_5F1C0[60];
extern char lbl_17_data_5F1FC[48];
extern char lbl_17_data_5F22C[48];
extern char lbl_17_data_5F25C[72];
extern char lbl_17_data_5F368[76];
extern char lbl_17_data_5F3B4[92];
extern char lbl_17_data_5F410[88];
extern char lbl_17_data_5F468[68];
extern char lbl_17_data_5F4AC[92];
extern char lbl_17_data_5F508[68];
extern char lbl_17_data_5F54C[60];
extern char lbl_17_data_5F588[80];
extern char lbl_17_data_5F5D8[68];
extern char lbl_17_data_5F6DC[88];
extern char lbl_17_data_5F734[64];
extern char lbl_17_data_5F774[68];
extern char lbl_17_data_5F7B8[112];
extern char lbl_17_data_5F828[72];
extern char lbl_17_data_5F870[72];
extern char lbl_17_data_5F8B8[52];
extern char lbl_17_data_5F8EC[56];
extern char lbl_17_data_5F924[68];
extern char lbl_17_data_5FA14[133];
extern char lbl_17_data_5FA9C[26];
extern char lbl_17_data_5FAB8[26];
extern char lbl_17_data_5FAD4[27];
extern char lbl_17_data_5FAF0[27];
extern char lbl_17_data_602E0[194];
extern char lbl_17_data_60BA4[173];
extern char lbl_17_data_61468[173];
extern char lbl_17_data_61D2C[146];
extern char lbl_17_data_625A4[32];
extern char lbl_17_data_625C4[40];
extern char lbl_17_data_625EC[32];
extern char lbl_17_data_6260C[44];
extern char lbl_17_data_62638[28];
extern char lbl_17_data_62654[40];
extern char lbl_17_data_6267C[52];
extern char lbl_17_data_626B0[36];
extern char lbl_17_data_626D4[44];
extern char lbl_17_data_62700[24];
extern char lbl_17_data_62718[16];
extern char lbl_17_data_62728[16];
extern char lbl_17_data_62738[16];
extern char lbl_17_data_62748[16];
extern char lbl_17_data_62758[16];
extern char lbl_17_data_627B8[18];
extern char lbl_17_data_627CC[23];
extern char lbl_17_data_627E4[23];
extern char lbl_17_data_627FC[23];
extern char lbl_17_data_62814[23];
extern char lbl_17_data_62844[8];
extern char lbl_17_data_6284C[13];
extern char lbl_17_data_6285C[13];
extern char lbl_17_data_6286C[13];
extern char lbl_17_data_6287C[13];
extern char lbl_17_data_628A4[];
extern char lbl_17_data_628AC[];
extern char lbl_17_data_628B8[];
extern char lbl_17_data_628C8[];
extern char lbl_17_data_628D4[];
extern char lbl_17_data_628E0[];
extern char lbl_17_data_62978[];
extern char lbl_17_data_62988[];
extern char lbl_17_data_62998[];
extern char lbl_17_data_629A8[];
extern char lbl_17_data_62A18[6];
extern char lbl_17_data_62A20[5];
extern char lbl_17_data_62A28[5];
extern char lbl_17_data_62A30[7];
extern u8 lbl_17_data_62A48[660];

/* Retail reaches these .data objects as lbl_17_data_0 + 0x60000 + offset (adjacent in its link); the port
   links each alone, so outside MWCC the offset names the object it reaches. */
extern char lbl_17_data_62CDC[8];
extern char lbl_17_data_62CE4[7];
extern char lbl_17_data_62CEC[7];
extern char lbl_17_data_62CF4[8];
extern char lbl_17_data_62CFC[8];
extern char lbl_17_data_62D04[9];
extern char lbl_17_data_6309C[];
extern char lbl_17_data_630A8[];
extern char lbl_17_data_630B0[];
extern char lbl_17_data_630B8[];
extern char lbl_17_data_630D0[];
extern char lbl_17_data_630D8[];
extern char lbl_17_data_630E0[];
extern char lbl_17_data_630E8[];
extern char lbl_17_data_630F0[];
extern char lbl_17_data_630F8[];
extern char lbl_17_data_63100[];
extern char lbl_17_data_63108[];
extern char lbl_17_data_63110[];
extern char lbl_17_data_63118[];
extern char lbl_17_data_63120[];
extern char lbl_17_data_63128[];
extern char lbl_17_data_63130[];
extern char lbl_17_data_63138[];
extern char lbl_17_data_63140[];
extern char lbl_17_data_63148[];
extern char lbl_17_data_63E1C[];
extern char lbl_17_data_63E24[];
extern void fn_17_1794(void);
extern void fn_17_2938(void);
extern void fn_17_2B9C(void);
extern void fn_17_2D24(void);
extern void fn_17_C9C(void);
extern void fn_17_DB4(void);
extern char * lbl_1_data_20D1C[];
extern void camera_enable_flags(void);
extern void fn_1_933D8(fn_17_50F0_IvEntry *, IvSlot *, u16);
extern int camera_get_state_flag(void);
extern char *fn_1_41418(IvTextList *, fn_17_58E0_u32);
extern const f32 lbl_17_rodata_1C;
#ifdef __MWERKS__
extern u8 fn_17_50F0__fzgx_offset_150[];
extern u8 fn_17_50F0__fzgx_offset_178[];
extern u8 fn_17_50F0__fzgx_offset_1D8[];
extern u8 fn_17_50F0__fzgx_offset_200[];
extern u8 fn_17_50F0__fzgx_offset_228[];
extern u8 fn_17_50F0__fzgx_offset_3E0[];
extern u8 fn_17_50F0__fzgx_offset_3FC[];
extern u8 fn_17_50F0__fzgx_offset_44C[];
extern u8 fn_17_50F0__fzgx_offset_49C[];
extern u8 fn_17_50F0__fzgx_offset_4E4[];
extern u8 fn_17_58E0__fzgx_offset_178[];
extern u8 fn_17_58E0__fzgx_offset_198[];
extern u8 fn_17_58E0__fzgx_offset_1AC[];
extern u8 fn_17_58E0__fzgx_offset_1E0[];
extern u8 fn_17_58E0__fzgx_offset_214[];
extern u8 fn_17_58E0__fzgx_offset_264[];
extern u8 fn_17_58E0__fzgx_offset_27C[];
extern u8 fn_17_58E0__fzgx_offset_290[];
extern u8 fn_17_58E0__fzgx_offset_2A4[];
extern u8 fn_17_58E0__fzgx_offset_2F8[];
#else
FZGX_OWNER(fn_17_50F0);
#define fn_17_50F0__fzgx_offset_150 ((u8 *)(fn_17_50F0__fzgx_owner + 0x150))
FZGX_OWNER(fn_17_50F0);
#define fn_17_50F0__fzgx_offset_178 ((u8 *)(fn_17_50F0__fzgx_owner + 0x178))
FZGX_OWNER(fn_17_50F0);
#define fn_17_50F0__fzgx_offset_1D8 ((u8 *)(fn_17_50F0__fzgx_owner + 0x1D8))
FZGX_OWNER(fn_17_50F0);
#define fn_17_50F0__fzgx_offset_200 ((u8 *)(fn_17_50F0__fzgx_owner + 0x200))
FZGX_OWNER(fn_17_50F0);
#define fn_17_50F0__fzgx_offset_228 ((u8 *)(fn_17_50F0__fzgx_owner + 0x228))
FZGX_OWNER(fn_17_50F0);
#define fn_17_50F0__fzgx_offset_3E0 ((u8 *)(fn_17_50F0__fzgx_owner + 0x3E0))
FZGX_OWNER(fn_17_50F0);
#define fn_17_50F0__fzgx_offset_3FC ((u8 *)(fn_17_50F0__fzgx_owner + 0x3FC))
FZGX_OWNER(fn_17_50F0);
#define fn_17_50F0__fzgx_offset_44C ((u8 *)(fn_17_50F0__fzgx_owner + 0x44C))
FZGX_OWNER(fn_17_50F0);
#define fn_17_50F0__fzgx_offset_49C ((u8 *)(fn_17_50F0__fzgx_owner + 0x49C))
FZGX_OWNER(fn_17_50F0);
#define fn_17_50F0__fzgx_offset_4E4 ((u8 *)(fn_17_50F0__fzgx_owner + 0x4E4))
FZGX_OWNER(fn_17_58E0);
#define fn_17_58E0__fzgx_offset_178 ((u8 *)(fn_17_58E0__fzgx_owner + 0x178))
FZGX_OWNER(fn_17_58E0);
#define fn_17_58E0__fzgx_offset_198 ((u8 *)(fn_17_58E0__fzgx_owner + 0x198))
FZGX_OWNER(fn_17_58E0);
#define fn_17_58E0__fzgx_offset_1AC ((u8 *)(fn_17_58E0__fzgx_owner + 0x1AC))
FZGX_OWNER(fn_17_58E0);
#define fn_17_58E0__fzgx_offset_1E0 ((u8 *)(fn_17_58E0__fzgx_owner + 0x1E0))
FZGX_OWNER(fn_17_58E0);
#define fn_17_58E0__fzgx_offset_214 ((u8 *)(fn_17_58E0__fzgx_owner + 0x214))
FZGX_OWNER(fn_17_58E0);
#define fn_17_58E0__fzgx_offset_264 ((u8 *)(fn_17_58E0__fzgx_owner + 0x264))
FZGX_OWNER(fn_17_58E0);
#define fn_17_58E0__fzgx_offset_27C ((u8 *)(fn_17_58E0__fzgx_owner + 0x27C))
FZGX_OWNER(fn_17_58E0);
#define fn_17_58E0__fzgx_offset_290 ((u8 *)(fn_17_58E0__fzgx_owner + 0x290))
FZGX_OWNER(fn_17_58E0);
#define fn_17_58E0__fzgx_offset_2A4 ((u8 *)(fn_17_58E0__fzgx_owner + 0x2A4))
FZGX_OWNER(fn_17_58E0);
#define fn_17_58E0__fzgx_offset_2F8 ((u8 *)(fn_17_58E0__fzgx_owner + 0x2F8))
#endif
extern void fn_17_66C0(void *obj);
extern void fn_17_6848(void *arg0, u8 arg1, f32 arg2);
extern void fn_17_6B2C(void *obj);
extern void fn_17_6C30(fn_17_6C30_InterviewEntry *entry);
extern void fn_17_6D60(Event *event);
extern void fn_17_6F30(fn_17_6F30_InterviewObject *object);
extern void fn_17_7020(fn_17_7020_InterviewObject *object);
extern void fn_17_69EC(void *, f32);
extern void fn_17_67C4(void *);
extern void fn_17_6078(void);
extern void fn_1_40E08(u32 arg0);
extern void fn_1_935E4(void *, void *, void *, f32);
extern void fn_17_60B4(void);
extern void fn_17_8C7C(s16 arg0);
extern s32 fn_1_4E724(fn_17_613C_InterviewTextParams *);
extern int strcmp(const char *s1, const char *s2);
extern void *fn_80077A20(InterviewModel *, void **);
extern u8 lbl_17_bss_2;
extern u8 lbl_17_bss_3;
extern f32 lbl_17_bss_160[4];
struct fn_17_7728_Arg0;
extern void fn_17_7728(struct fn_17_7728_Arg0 *arg0);
extern void fn_17_7A74(fn_17_7A74_State *state);
extern void lbl_8006D5A4(fn_17_7A74_Vec *a, fn_17_7A74_Vec *b, fn_17_7A74_Vec *out, f32 t);
extern void fn_17_849C(f32 value);
extern void fn_17_8870(f32 alpha);
extern void fn_17_8B44(f32 arg0);
extern void fn_17_8F84(void);
extern void fn_17_86C4(f32, f32, f32, f32);
extern void fn_17_87C0(f32);
extern void fn_17_8D28(void);
extern s32 lbl_17_bss_20;
extern const FontDrawPacket lbl_1_rodata_26F8;
extern int fn_1_FA638(void);
extern void fn_1_50190(void *arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5);
#ifdef __MWERKS__
extern u8 lbl_17_bss_D8__fzgx_offset_22;
#else
FZGX_OWNER(lbl_17_bss_D8);
#define lbl_17_bss_D8__fzgx_offset_22 (*(u8 *)(&lbl_17_bss_D8.unk_22))
#endif
extern void fn_17_8E68(s16 arg0, s16 arg1);
extern void fn_1_51914(const FontDrawPacket *src);
extern void fn_1_51990(void *obj);
extern OSTime OSGetTime(void);
extern void OSTicksToCalendarTime(OSTime ticks, OSCalendarTime *td);
extern uptr lbl_1_bss_6D82C;
extern void *lbl_801A6D00;
extern void *lbl_801A66CC;
extern void fn_1_407C(void);
extern void fn_1_3CC4(void);
extern void lbl_8006DD14(void *arg0, void *arg1);
extern void fn_1_B870(void);
extern void camera_update_state(void *);
extern void lbl_8006DCA4(void);
extern void fn_8006F4E0(s16 *arg0);
extern f32 fn_1_A6FE8(void);
extern void fn_1_549F4(void *arg0, void *arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5);
extern void fn_1_A7024(f32 fovy, f32 aspect, f32 near, f32 far);
#ifdef __MWERKS__
extern s16 lbl_1_bss_962;
#endif
extern uptr lbl_1_bss_71688;
extern uptr lbl_1_bss_7168C;
extern const f32 lbl_17_rodata_18;
extern char *strcpy(char *dst, const char *src);
extern char lbl_1_bss_198[];
extern const char *lbl_1_data_370[];
extern void fn_17_48D0(void);
#ifndef __MWERKS__
extern void fn_17_4FE0(void);
#endif
extern void fn_17_4E54(void);
typedef struct _GXColor {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} GXColor;
extern void fn_80007AB4(GXColor color);
extern void fn_1_56000(u8 compareEnable, u8 compareFunc, u8 updateEnable);
extern void fn_1_A71CC(void);
extern void lbl_8006E0A4(void *);
extern void lbl_8006E14C(f32);
extern void fn_1_55FC4(f32 scale);
extern void mathutil_mtxA_rotate_z(s16);
extern void fn_1_55FF0(f32 scale);
extern void fn_1_A722C(void);
extern void fn_1_8F62C(void *);
extern s32 fn_1_9818C(u32 arg0);
extern void fn_1_8F494(void *arg0);
extern u32 lbl_17_rodata_1B8[23];
extern void fn_1_8F45C(void *, s32, u32, u32);
extern void fn_1_789E8(void);
extern void fn_1_9A5CC(void);
extern void fn_1_7E9C4(void);
extern void fn_1_7EAE8(void);
extern void fn_1_78EBC(void);
extern void fn_1_9A7BC(void);
extern void fn_1_7ACDC(u32 course);
extern void fn_1_79100(void);
extern void fn_80006E10(const char *path);
extern void fn_1_14D728(void *, void *);
extern void DCFlushRange(void *, u32);
extern void* fn_1_7F518(s16 car_type, void* car, s32 initialize);
extern u32 fn_1_12A350(char *name, u32 arg1);
extern void fn_1_12AB38(void *arg0);
extern void *fn_1_12AC00(void *arg0);
extern void fn_1_12A2D0(s32 value);
extern void fn_1_12A734(s32 idx);
extern void fn_1_FE004(void);
extern void fn_1_FDEC8(void *arg0, void *scene);
extern void fn_1_FDC00(void *arg0, void *arg1, f32 arg2);
extern void lbl_8006E0B4(f32, f32, f32);
extern void lbl_8006DB74(void *);
extern void fn_1_14E5E4(void *arg0, s16 arg1, f32 arg2);
extern void OSPanic(const char *file, int line, const char *msg, ...);
extern void lbl_8006DAEC(void);
extern void fn_1_87610(void *, void *);
extern void fn_1_875B4(void *self, void *arg1, s8 arg2, f32 value);
extern void lbl_8006DC20(void);
extern void lbl_8006DBAC(void *);
extern void fn_1_FCFA4(void *arg0);
extern void fn_1_14DBCC(void *);
extern void fn_1_7F934(void *arg0);
extern void fn_1_FDFF4(void);
extern void fn_80071718(void *);
extern void fn_17_65F4(void);
extern void fn_17_613C(void);
extern u16 fn_1_48690(u32 unused);
extern u16 fn_1_486C4(u32 value);
extern u32 fn_1_56018(s32 enable);
extern void fn_1_5616C(s32 index, f32 x, f32 y);
extern u8 lbl_17_bss_314[64];
extern u32 lbl_17_rodata_25C[50];
extern void fn_1_7BCCC(f32 *value);
extern void fn_80035680(u8 *value, f32 a, f32 b, f32 c);
extern void fn_80035690(u8 *value, f32 a, f32 b, f32 c);
extern void fn_80035420(u8 *lt_obj, f32 cutoff, int spot_func);
extern void GXInitLightDistAttn(u8 *lt_obj, f32 ref_dist, f32 ref_br, int dist_func);
extern void fn_1_7BB80(u8 *obj, u32 mask);
extern u32 fn_1_7BD6C(s32 mask);
extern void lbl_8006D7F4(f32, f32, f32);
extern void camera_save_parameters(f32 first_parameter, f32 second_parameter);
extern f32 lbl_17_bss_354[7];
extern void fn_1_520A0(void);
extern void fn_1_52070(u32 value);
extern void fn_1_520CC(void);
extern void fn_1_141360(u32 arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4, f32 arg5);
extern void fn_1_494DC(s16 index);
extern void fn_17_9314(const char *text);
extern char *lbl_1_data_21078[];
extern char *lbl_1_data_212A8[];
extern void fn_1_49778(s16 value1, s16 value2, s16 value3, s16 value4);
extern void fn_1_49768(u8 value);

/* _prolog, fn_17_9F8, fn_17_C9C, fn_17_2B9C, fn_17_4E54, fn_17_4FE0, fn_17_67C4 and fn_17_802C read
   the module's .bss through views based at lbl_17_bss_0; the objects are defined separately
   (rel/interview/interview_state.h), so outside MWCC each member names its own object. */
#ifdef __MWERKS__
#define IV_BSS(view, member, object) ((view)->member)
#else
#define IV_BSS(view, member, object) (object)
#endif
#define IV_BSS24(type, offset) (*(type *)((u8 *)lbl_17_bss_24 + (offset)))
#define IV_BSS58_PHASE (*(u16 *)((u8 *)&lbl_17_bss_58 + 4))

/* fzgx:begin _prolog */
typedef struct {
    u8 pad_0[0x10];
    uptr unk_10;
    uptr unk_14;
    uptr unk_18;
    u32 unk_1C;
    u32 unk_20;
    u32 unk_24;
    u8 unk_28;
    u8 pad_29[0x3];
    f32 unk_2C;
    u8 unk_30;
    u8 pad_31[0x3];
    u8 pad_34[0x20];
    u32 unk_54;
} PrologBss;

typedef struct {
    u32 x;
    u32 y;
    u32 z;
} PrologVec3;



#pragma opt_common_subs off
#pragma opt_propagation off
void _prolog(void) {
    const PrologRodata *ro;
    PrologBss *bss;
    PrologState *state;
    const u32 *gp;
    PrologVec3 sB;
    PrologVec3 sA;

    ro = (const PrologRodata *)lbl_17_rodata_0;
    bss = (PrologBss *)&lbl_17_bss_0;
    state = &lbl_1_bss_525C;
    IV_BSS(bss, unk_10, lbl_17_bss_10) = (uptr)state;
    IV_BSS(bss, unk_14, lbl_17_bss_14) = (uptr)fn_1_45D0(lbl_801A6410, TASK_POOL_SIZE(0x80), (const char *)lbl_17_data_63E50, 0x254);
    gp = &lbl_801A6410;
    IV_BSS(bss, unk_18, lbl_17_bss_18.unk_0) = (uptr)fn_1_45D0(*gp, TASK_POOL_SIZE(0x80), (const char *)lbl_17_data_63E50, 0x255);
    fn_1_3CF0((void *)IV_BSS(bss, unk_14, lbl_17_bss_14), 0x80);
    fn_1_3CF0((void *)IV_BSS(bss, unk_18, lbl_17_bss_18.unk_0), 0x80);
    fn_1_47F74(0x8C);
    fn_1_47F74(0xA1);
    IV_BSS(bss, unk_1C, lbl_17_bss_18.unk_4) = 0;
    IV_BSS(bss, unk_20, lbl_17_bss_20) = -1;
    IV_BSS(bss, unk_24, lbl_17_bss_24[0]) = 0x1E;
    IV_BSS(bss, unk_28, IV_BSS24(u8, 0x4)) = 1;
    IV_BSS(bss, unk_2C, IV_BSS24(f32, 0x8)) = ro->unk_18;
    IV_BSS(bss, unk_30, IV_BSS24(u8, 0xC)) = 0;
    fn_80008BEC(&IV_BSS(bss, pad_34, lbl_17_bss_34), 0xFF, 0x20);
    lbl_1_bss_96A = 0xC6;
    IV_BSS(bss, unk_54, lbl_17_bss_54) = lbl_801A66B4;
    if (lbl_1_bss_964 == 10) {
        memset((void *)IV_BSS(bss, unk_10, lbl_17_bss_10), 0, sizeof(GameSlotTable));
        state->entries[0].unk_4 = 6;
        state->entries[0].unk_5 = 6;
        state->entries[0].unk_6 = 1;
    }
    fn_1_4A00(1, 0x1E, (void *)IV_BSS(bss, unk_18, lbl_17_bss_18.unk_0));
    lbl_1_bss_7167C = (uptr)fn_17_23C;
    lbl_1_bss_71680 = (uptr)fn_17_2B4;
    lbl_1_bss_71684 = (uptr)fn_17_394;
    sA.x = ro->unk_C;
    sA.y = ro->unk_10;
    sA.z = ro->unk_14;
    sB.x = ro->unk_0;
    sB.y = ro->unk_4;
    sB.z = ro->unk_8;
    fn_1_B724(&sB, &sA, 0, ro->unk_1C);
}
#pragma opt_propagation reset
#pragma opt_common_subs reset
/* fzgx:end _prolog */

/* fzgx:begin fn_17_3160 */
typedef struct fn_17_3160_Rig {
    u8 pad_0[4];
    u32 unk_4;
    u8 pad_8[0x6C];
} fn_17_3160_Rig;

/* .rodata objects of the retail TU through 0xF8, in retail order */
const u32 fn_17_3160__fzgx_pool_lbl_17_rodata_0[6] = {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 3240099840U};
const u32 fn_17_3160__fzgx_pool_lbl_17_rodata_18[1] = {0x3F800000};
const u32 fn_17_3160__fzgx_pool_lbl_17_rodata_1C[1] = {0x41F00000};
const u32 fn_17_3160__fzgx_pool_lbl_17_rodata_20[1] = {0x00000000};
const u32 fn_17_3160__fzgx_pool_lbl_17_rodata_24[5] = {0x3DCCCCCD, 0x47AFC800, 0x00FF00FF, 2155905279U, 4294967295U};
const u32 fn_17_3160__fzgx_pool_lbl_17_rodata_38[1] = {2155905024U};
const u32 fn_17_3160__fzgx_pool_lbl_17_rodata_3C[1] = {0x3F000000};
const u32 fn_17_3160__fzgx_pool_lbl_17_rodata_40[10] = {0x3E4CCCCD, 2197749760U, 4286054400U, 0x00000000, 0x3F947AE1, 0x47AE147B, 0x3FB99999, 0x9999999A, 0x43300000, 0x00000000};
const u32 fn_17_3160__fzgx_pool_lbl_17_rodata_68[27] = {0x43300000, 2147483648U, 4294967040U, 0x00000000, 0x00000000, 0x00000000, 0x3FF00000, 0x00000000, 0x40240000, 0x00000000, 0x3FECCCCC, 3435973837U, 0x3A1D4952, 0x40000000, 0x43A00000, 0x434D0000, 0x40A00000, 0x00000000, 0x3FE99999, 0x9999999A, 0x437A0000, 0x43340000, 0x41200000, 0x43480000, 0x42400000, 0x42480000, 0x42960000};
const u32 fn_17_3160__fzgx_pool_lbl_17_rodata_D4[3] = {0x00000000, 0x00000000, 0x43480000};
const u32 fn_17_3160__fzgx_pool_lbl_17_rodata_E0[1] = {0x3F19999A};
const u32 fn_17_3160__fzgx_pool_lbl_17_rodata_E0_4[1] = {INTERVIEW_TEXT_WORD(0x000000FF)};
const u32 fn_17_3160__fzgx_pool_lbl_17_rodata_E0_8[1] = {INTERVIEW_TEXT_WORD(0x404040FF)};
const u32 fn_17_3160__fzgx_pool_lbl_17_rodata_E0_C[1] = {INTERVIEW_TEXT_WORD(0x404088FF)};
const u32 fn_17_3160__fzgx_pool_lbl_17_rodata_E0_10[1] = {INTERVIEW_TEXT_WORD(0xAAAAAAFF)};
const u32 fn_17_3160__fzgx_pool_lbl_17_rodata_E0_14[1] = {INTERVIEW_TEXT_WORD(4278190335U)};

/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
#ifdef __MWERKS__
u8 fn_17_3160__fzgx_obj_lbl_17_bss_0;
u8 fn_17_3160__fzgx_obj_lbl_17_bss_1;
u8 fn_17_3160__fzgx_obj_lbl_17_bss_2;
u8 fn_17_3160__fzgx_obj_lbl_17_bss_3;
u8 fn_17_3160__lbl_17_bss_3__fzgx_offset_1;
u8 fn_17_3160__lbl_17_bss_3__fzgx_offset_2;
u8 fn_17_3160__lbl_17_bss_3__fzgx_offset_3;
u8 fn_17_3160__lbl_17_bss_3__fzgx_offset_4;
u8 fn_17_3160__lbl_17_bss_3__fzgx_offset_5;
u8 fn_17_3160__lbl_17_bss_3__fzgx_offset_6;
u8 fn_17_3160__lbl_17_bss_3__fzgx_offset_7;
u8 fn_17_3160__lbl_17_bss_3__fzgx_offset_8;
u32 fn_17_3160__fzgx_obj_lbl_17_bss_C;
#else
FZGX_OWNER(lbl_17_bss_0);
#define fn_17_3160__fzgx_obj_lbl_17_bss_0 (*(u8 *)(lbl_17_bss_0__fzgx_owner + 0x0))
FZGX_OWNER(lbl_17_bss_1);
#define fn_17_3160__fzgx_obj_lbl_17_bss_1 (*(u8 *)(lbl_17_bss_1__fzgx_owner + 0x0))
FZGX_OWNER(lbl_17_bss_2);
#define fn_17_3160__fzgx_obj_lbl_17_bss_2 (*(u8 *)(lbl_17_bss_2__fzgx_owner + 0x0))
FZGX_OWNER(lbl_17_bss_3);
#define fn_17_3160__fzgx_obj_lbl_17_bss_3 (*(u8 *)(lbl_17_bss_3__fzgx_owner + 0x0))
FZGX_OWNER(lbl_17_bss_4);
#define fn_17_3160__lbl_17_bss_3__fzgx_offset_1 (*(u8 *)(&lbl_17_bss_4.unk_0))
#define fn_17_3160__lbl_17_bss_3__fzgx_offset_2 (*(u8 *)((u8 *)&lbl_17_bss_4.unk_0 + 0x1))
#define fn_17_3160__lbl_17_bss_3__fzgx_offset_3 (*(u8 *)((u8 *)&lbl_17_bss_4.unk_0 + 0x2))
#define fn_17_3160__lbl_17_bss_3__fzgx_offset_4 (*(u8 *)((u8 *)&lbl_17_bss_4.unk_0 + 0x3))
#define fn_17_3160__lbl_17_bss_3__fzgx_offset_5 (*(u8 *)(&lbl_17_bss_4.unk_4))
#define fn_17_3160__lbl_17_bss_3__fzgx_offset_6 (*(u8 *)(lbl_17_bss_4__fzgx_owner + 0x5))
#define fn_17_3160__lbl_17_bss_3__fzgx_offset_7 (*(u8 *)(lbl_17_bss_4__fzgx_owner + 0x6))
#define fn_17_3160__lbl_17_bss_3__fzgx_offset_8 (*(u8 *)(lbl_17_bss_4__fzgx_owner + 0x7))
FZGX_OWNER(lbl_17_bss_C);
#define fn_17_3160__fzgx_obj_lbl_17_bss_C (*(u32 *)(lbl_17_bss_C__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
u8 *fn_17_3160__fzgx_obj_lbl_17_bss_10;
#else
#define fn_17_3160__fzgx_obj_lbl_17_bss_10 (*(u8 * *)&lbl_17_bss_10)
#endif
#ifdef __MWERKS__
u32 fn_17_3160__fzgx_obj_lbl_17_bss_14;
u32 fn_17_3160__fzgx_obj_lbl_17_bss_18;
u32 fn_17_3160__lbl_17_bss_18__fzgx_offset_4;
u32 fn_17_3160__fzgx_obj_lbl_17_bss_20;
u32 fn_17_3160__fzgx_obj_lbl_17_bss_24[4];
u32 fn_17_3160__fzgx_obj_lbl_17_bss_34[8];
u32 fn_17_3160__fzgx_obj_lbl_17_bss_54;
u32 fn_17_3160__fzgx_obj_lbl_17_bss_58;
u16 fn_17_3160__lbl_17_bss_58__fzgx_offset_4;
u16 fn_17_3160__lbl_17_bss_58__fzgx_offset_6;
fn_17_3160_Rig fn_17_3160__fzgx_obj_lbl_17_bss_60;
s16 fn_17_3160__lbl_17_bss_60__fzgx_offset_74;
s16 fn_17_3160__fzgx_obj_lbl_17_bss_D6;
#else
FZGX_OWNER(lbl_17_bss_14);
#define fn_17_3160__fzgx_obj_lbl_17_bss_14 (*(uptr *)(lbl_17_bss_14__fzgx_owner + 0x0))
FZGX_OWNER(lbl_17_bss_18);
#define fn_17_3160__fzgx_obj_lbl_17_bss_18 (*(u32 *)(&lbl_17_bss_18.unk_0))
#define fn_17_3160__lbl_17_bss_18__fzgx_offset_4 (*(u32 *)(&lbl_17_bss_18.unk_4))
FZGX_OWNER(lbl_17_bss_20);
#define fn_17_3160__fzgx_obj_lbl_17_bss_20 (*(u32 *)(lbl_17_bss_20__fzgx_owner + 0x0))
FZGX_OWNER(lbl_17_bss_24);
#define fn_17_3160__fzgx_obj_lbl_17_bss_24 (*(u32 (*)[4])(lbl_17_bss_24__fzgx_owner + 0x0))
FZGX_OWNER(lbl_17_bss_34);
#define fn_17_3160__fzgx_obj_lbl_17_bss_34 (*(u32 (*)[8])(lbl_17_bss_34__fzgx_owner + 0x0))
FZGX_OWNER(lbl_17_bss_54);
#define fn_17_3160__fzgx_obj_lbl_17_bss_54 (*(u32 *)(lbl_17_bss_54__fzgx_owner + 0x0))
FZGX_OWNER(lbl_17_bss_58);
#define fn_17_3160__fzgx_obj_lbl_17_bss_58 (*(u32 *)(lbl_17_bss_58__fzgx_owner + 0x0))
#define fn_17_3160__lbl_17_bss_58__fzgx_offset_4 (*(u16 *)(lbl_17_bss_58__fzgx_owner + 0x4))
#define fn_17_3160__lbl_17_bss_58__fzgx_offset_6 (*(u16 *)(lbl_17_bss_58__fzgx_owner + 0x6))
FZGX_OWNER(lbl_17_bss_60);
#define fn_17_3160__fzgx_obj_lbl_17_bss_60 (*(fn_17_3160_Rig *)(&lbl_17_bss_60.unk_0))
#define fn_17_3160__lbl_17_bss_60__fzgx_offset_74 (*(s16 *)(&lbl_17_bss_60.unk_74))
FZGX_OWNER(lbl_17_bss_D6);
#define fn_17_3160__fzgx_obj_lbl_17_bss_D6 (*(s16 *)(lbl_17_bss_D6__fzgx_owner + 0x0))
#endif
#ifdef __MWERKS__
void *fn_17_3160__fzgx_obj_lbl_17_bss_D8[2];
#else
#define fn_17_3160__fzgx_obj_lbl_17_bss_D8 (*(void * (*)[2])&lbl_17_bss_D8)
#endif
#ifdef __MWERKS__
u32 fn_17_3160__lbl_17_bss_D8__fzgx_offset_8[6];
u8 fn_17_3160__lbl_17_bss_D8__fzgx_offset_20;
u8 fn_17_3160__lbl_17_bss_D8__fzgx_offset_21;
u8 fn_17_3160__fzgx_obj_lbl_17_bss_FA;
u8 fn_17_3160__lbl_17_bss_FA__fzgx_offset_1;
s16 fn_17_3160__lbl_17_bss_FA__fzgx_offset_2;
s16 fn_17_3160__lbl_17_bss_FA__fzgx_offset_4;
u8 fn_17_3160__lbl_17_bss_FA__fzgx_offset_6;
u8 fn_17_3160__lbl_17_bss_FA__fzgx_offset_7;
u8 fn_17_3160__lbl_17_bss_FA__fzgx_offset_8;
u8 fn_17_3160__lbl_17_bss_FA__fzgx_offset_9;
u32 fn_17_3160__lbl_17_bss_FA__fzgx_offset_A[10];
u32 fn_17_3160__lbl_17_bss_FA__fzgx_offset_32;
u32 fn_17_3160__lbl_17_bss_FA__fzgx_offset_36;
u32 fn_17_3160__lbl_17_bss_FA__fzgx_offset_3A;
u32 fn_17_3160__lbl_17_bss_FA__fzgx_offset_3E;
#else
FZGX_OWNER(lbl_17_bss_D8);
#define fn_17_3160__lbl_17_bss_D8__fzgx_offset_8 (*(u32 (*)[6])(lbl_17_bss_D8__fzgx_owner + 0x8))
#define fn_17_3160__lbl_17_bss_D8__fzgx_offset_20 (*(u8 *)(&lbl_17_bss_D8.unk_20))
#define fn_17_3160__lbl_17_bss_D8__fzgx_offset_21 (*(u8 *)(&lbl_17_bss_D8.unk_21))
#define fn_17_3160__fzgx_obj_lbl_17_bss_FA (*(u8 *)(&lbl_17_bss_D8.unk_22))
#define fn_17_3160__lbl_17_bss_FA__fzgx_offset_1 (*(u8 *)(&lbl_17_bss_D8.unk_23))
#define fn_17_3160__lbl_17_bss_FA__fzgx_offset_2 (*(s16 *)(&lbl_17_bss_D8.unk_24))
#define fn_17_3160__lbl_17_bss_FA__fzgx_offset_4 (*(s16 *)(&lbl_17_bss_D8.unk_26))
#define fn_17_3160__lbl_17_bss_FA__fzgx_offset_6 (*(u8 *)(&lbl_17_bss_D8.unk_28))
#define fn_17_3160__lbl_17_bss_FA__fzgx_offset_7 (*(u8 *)(&lbl_17_bss_D8.unk_29))
#define fn_17_3160__lbl_17_bss_FA__fzgx_offset_8 (*(u8 *)(&lbl_17_bss_D8.unk_2A))
#define fn_17_3160__lbl_17_bss_FA__fzgx_offset_9 (*(u8 *)(&lbl_17_bss_D8.unk_2B))
#define fn_17_3160__lbl_17_bss_FA__fzgx_offset_A (*(u32 (*)[10])(&lbl_17_bss_D8.unk_2C))
#define fn_17_3160__lbl_17_bss_FA__fzgx_offset_32 (*(u32 *)(&lbl_17_bss_D8.unk_54))
#define fn_17_3160__lbl_17_bss_FA__fzgx_offset_36 (*(u32 *)(&lbl_17_bss_D8.unk_58))
#define fn_17_3160__lbl_17_bss_FA__fzgx_offset_3A (*(u32 *)(&lbl_17_bss_D8.unk_5C))
#define fn_17_3160__lbl_17_bss_FA__fzgx_offset_3E (*(u32 *)(&lbl_17_bss_D8.unk_60))
#endif

#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_17_3160_fzgx_bss_prime(void) {
    volatile u32 s;  /* fzgx-allow: S2 primer sink */
    s = fn_17_3160__fzgx_obj_lbl_17_bss_0;
    s = fn_17_3160__fzgx_obj_lbl_17_bss_1;
    s = fn_17_3160__fzgx_obj_lbl_17_bss_2;
    s = fn_17_3160__fzgx_obj_lbl_17_bss_3;
    s = fn_17_3160__lbl_17_bss_3__fzgx_offset_1;
    s = fn_17_3160__lbl_17_bss_3__fzgx_offset_2;
    s = fn_17_3160__lbl_17_bss_3__fzgx_offset_3;
    s = fn_17_3160__lbl_17_bss_3__fzgx_offset_4;
    s = fn_17_3160__lbl_17_bss_3__fzgx_offset_5;
    s = fn_17_3160__lbl_17_bss_3__fzgx_offset_6;
    s = fn_17_3160__lbl_17_bss_3__fzgx_offset_7;
    s = fn_17_3160__lbl_17_bss_3__fzgx_offset_8;
    s = fn_17_3160__fzgx_obj_lbl_17_bss_C;
    s = *(u32 *)&fn_17_3160__fzgx_obj_lbl_17_bss_10;
    s = fn_17_3160__fzgx_obj_lbl_17_bss_14;
    s = fn_17_3160__fzgx_obj_lbl_17_bss_18;
    s = fn_17_3160__lbl_17_bss_18__fzgx_offset_4;
    s = fn_17_3160__fzgx_obj_lbl_17_bss_20;
    s = fn_17_3160__fzgx_obj_lbl_17_bss_24[0];
    s = fn_17_3160__fzgx_obj_lbl_17_bss_34[0];
    s = fn_17_3160__fzgx_obj_lbl_17_bss_54;
    s = fn_17_3160__fzgx_obj_lbl_17_bss_58;
    s = fn_17_3160__lbl_17_bss_58__fzgx_offset_4;
    s = fn_17_3160__lbl_17_bss_58__fzgx_offset_6;
    s = *(u32 *)&fn_17_3160__fzgx_obj_lbl_17_bss_60;
    s = fn_17_3160__lbl_17_bss_60__fzgx_offset_74;
    s = fn_17_3160__fzgx_obj_lbl_17_bss_D6;
    s = *(u32 *)&fn_17_3160__fzgx_obj_lbl_17_bss_D8;
    s = fn_17_3160__lbl_17_bss_D8__fzgx_offset_8[0];
    s = fn_17_3160__lbl_17_bss_D8__fzgx_offset_20;
    s = fn_17_3160__lbl_17_bss_D8__fzgx_offset_21;
    s = fn_17_3160__fzgx_obj_lbl_17_bss_FA;
    s = fn_17_3160__lbl_17_bss_FA__fzgx_offset_1;
    s = fn_17_3160__lbl_17_bss_FA__fzgx_offset_2;
    s = fn_17_3160__lbl_17_bss_FA__fzgx_offset_4;
    s = fn_17_3160__lbl_17_bss_FA__fzgx_offset_6;
    s = fn_17_3160__lbl_17_bss_FA__fzgx_offset_7;
    s = fn_17_3160__lbl_17_bss_FA__fzgx_offset_8;
    s = fn_17_3160__lbl_17_bss_FA__fzgx_offset_9;
    s = fn_17_3160__lbl_17_bss_FA__fzgx_offset_A[0];
    s = fn_17_3160__lbl_17_bss_FA__fzgx_offset_32;
    s = fn_17_3160__lbl_17_bss_FA__fzgx_offset_36;
    s = fn_17_3160__lbl_17_bss_FA__fzgx_offset_3A;
    s = fn_17_3160__lbl_17_bss_FA__fzgx_offset_3E;
}
__declspec(section ".fzgxpool") static void fzgx_rodata_prime(void) {
    volatile u32 s;  /* fzgx-allow: S2 primer sink */
    s = fn_17_3160__fzgx_pool_lbl_17_rodata_0[0];
    s = fn_17_3160__fzgx_pool_lbl_17_rodata_18[0];
    s = fn_17_3160__fzgx_pool_lbl_17_rodata_1C[0];
    s = fn_17_3160__fzgx_pool_lbl_17_rodata_20[0];
    s = fn_17_3160__fzgx_pool_lbl_17_rodata_24[0];
    s = fn_17_3160__fzgx_pool_lbl_17_rodata_38[0];
    s = fn_17_3160__fzgx_pool_lbl_17_rodata_3C[0];
    s = fn_17_3160__fzgx_pool_lbl_17_rodata_40[0];
    s = fn_17_3160__fzgx_pool_lbl_17_rodata_68[0];
    s = fn_17_3160__fzgx_pool_lbl_17_rodata_D4[0];
    s = fn_17_3160__fzgx_pool_lbl_17_rodata_E0[0];
    s = fn_17_3160__fzgx_pool_lbl_17_rodata_E0_4[0];
    s = fn_17_3160__fzgx_pool_lbl_17_rodata_E0_8[0];
    s = fn_17_3160__fzgx_pool_lbl_17_rodata_E0_C[0];
    s = fn_17_3160__fzgx_pool_lbl_17_rodata_E0_10[0];
    s = fn_17_3160__fzgx_pool_lbl_17_rodata_E0_14[0];
}
#pragma section code_type ".text"

typedef struct {
    u16 unk_0;
    u16 unk_2;
} fn_17_3160_Pad;


void fn_17_3160(void) {
    fn_17_3160_Rig *sub;
    camera_get_state_object();
    if (!(((*(fn_17_3160_Pad *)&lbl_1_bss_D58).unk_2 >> 9) & 1) && (fn_17_3160__fzgx_obj_lbl_17_bss_58 & 2147483648U) != 0) {
        fn_17_58E0();
    }
    switch (fn_17_3160__lbl_17_bss_FA__fzgx_offset_3E) {
    case 0: {
        fn_80007AB4(*(GXColor *)fn_17_3160__fzgx_pool_lbl_17_rodata_E0_4);
        break;
    }
    case 1: {
        fn_80007AB4(*(GXColor *)fn_17_3160__fzgx_pool_lbl_17_rodata_E0_8);
        break;
    }
    case 2: {
        fn_80007AB4(*(GXColor *)fn_17_3160__fzgx_pool_lbl_17_rodata_E0_C);
        break;
    }
    case 3: {
        fn_80007AB4(*(GXColor *)fn_17_3160__fzgx_pool_lbl_17_rodata_E0_10);
        break;
    }
    default: {
        fn_80007AB4(*(GXColor *)fn_17_3160__fzgx_pool_lbl_17_rodata_E0_14);
        break;
    }
    }
    fn_17_4E54();
    fn_17_456C();
    sub = &fn_17_3160__fzgx_obj_lbl_17_bss_60;
    if ((sub->unk_4 & 2) != 0) {
        fn_17_5FA8();
    }
    fn_17_802C();
}
/* fzgx:end fn_17_3160 */

/* fzgx:begin fn_17_3270 */
typedef struct fn_17_3270_InterviewState {
    uptr first;
    uptr second;
} fn_17_3270_InterviewState;








void fn_17_3270(uptr arg0, uptr arg1) {
    ADXT_Stop( (ADXTHandle *)(uptr)((*(fn_17_3270_InterviewState * *)&lbl_1_bss_6EAD0)->first));
    ADXT_Stop( (ADXTHandle *)(uptr)((*(fn_17_3270_InterviewState * *)&lbl_1_bss_6EAD0)->second));
    fn_80051E30((void *)(*(fn_17_3270_InterviewState * *)&lbl_1_bss_6EAD0)->second);
    fn_1_A0AA4();
    fn_17_416C();
    fn_17_4858();
    fn_17_49BC();
    fn_17_4FE0();

    if (lbl_17_bss_C != 0) {
        fn_1_46B4(lbl_801A6410, (void *)(uptr)lbl_17_bss_C, (const char *)(void *)((*(u8 (*)[592])&lbl_17_data_63E50)), 0x831);
        lbl_17_bss_C = 0;
    }

    fn_1_435C( (uptr)(arg0));
    fn_1_41A8();
    fn_1_435C( (uptr)(arg1));
    fn_1_41A8();
    fn_1_410A0();
    fn_17_602C();
}
/* fzgx:end fn_17_3270 */

/* fzgx:begin fn_17_3E08 */
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} fn_17_3E08_InterviewVec;


#define SLOTS ((Obj_17_bss_D8_At0 **)&lbl_17_bss_D8)

/* fzgx: the address is an argument of an inlined function, so MWCC re-materialises
   it per call instead of CSE-ing it off the TU base (retail 0x3F58 lis/addi r3). */
static inline Obj_17_bss_D8_AtC *slot_ptr(void *db, u32 offset) {
    db = db;
    offset = offset;
    return *(Obj_17_bss_D8_AtC **)((u8 *)db + offset);
}
#define ROWS ((fn_17_3E08_InterviewVec *)lbl_17_data_62A48)
#define SEAT_NODE(expr, Type) \
    do { \
        Type *node = expr; \
        f32 row_z; \
        f32 row_x; \
        f32 flat; \
        fn_1_8F62C(node); \
        flag = i; \
        row_x = ROWS[lbl_17_bss_D8.unk_0->unk_88].x; \
        row_z = ROWS[lbl_17_bss_D8.unk_0->unk_88].z; \
        switch (flag) { \
        case 0: \
            flat = rod[8]; \
            node->unk_A8 = flat; \
            node->unk_AC = flat; \
            node->unk_B0 = flat; \
            break; \
        default: { \
            f64 seat_x = FZGX_F64_PAIR(rod, 0x20) - row_x; \
            f32 seat_ac = (*((8) + rod)); \
            f32 seat_z = rod[0x3E] - row_z; \
            node->unk_A8 = seat_x; \
            node->unk_AC = seat_ac; \
            node->unk_B0 = seat_z; \
        } break; \
        } \
    } while (0)

void fn_17_3E08(void) {
    Obj_17_bss_D8_At0 *o;
    s16 i;
    f32 *rod = (*(f32 (*)[])((f32 *)&lbl_17_rodata_0));
    s32 flag;
    for (i = 0; i < 2; i++) {
        o = SLOTS[i];
        switch ((s16)fn_1_12CB04(fn_1_12C710(o->unk_88))) {
        case 2:
            SEAT_NODE(o, Obj_17_bss_D8_At0);
            SEAT_NODE((Obj_17_bss_D8_At8 *)SLOTS[2], Obj_17_bss_D8_At8);
            SEAT_NODE(slot_ptr(&lbl_17_bss_D8, 3 * sizeof(void *)), Obj_17_bss_D8_AtC);
            break;
        case 1:
            SEAT_NODE(o, Obj_17_bss_D8_At0);
            SEAT_NODE(lbl_17_bss_D8.unk_8, Obj_17_bss_D8_At8);
            break;
        case 0:
            SEAT_NODE(o, Obj_17_bss_D8_At0);
            break;
        }
    }
}
/* fzgx:end fn_17_3E08 */

/* fzgx:begin fn_17_416C */
void fn_17_416C(void) {
    s32 i;

    for (i = 0; i < 8; i++) {
        fn_1_9818C((s16)lbl_17_bss_34[i]);
        lbl_17_bss_34[i] = (u32)-1;
        if ((*(uptr (*)[8])&lbl_17_bss_D8)[i] != 0) {
            fn_1_8F494((void *)(*(uptr (*)[8])&lbl_17_bss_D8)[i]);
            fn_1_46B4(lbl_801A6410, (void *)(uptr)((*(uptr (*)[8])&lbl_17_bss_D8)[i]), (const char *)(u8 *)((*(u8 (*)[592])&lbl_17_data_63E50)), 0x9fc);
            (*(uptr (*)[8])&lbl_17_bss_D8)[i] = 0;
        }
    }
}
/* fzgx:end fn_17_416C */

/* fzgx:begin fn_17_4214 */
struct fn_17_4214_Copy12 { u32 a[3]; };

void fn_17_4214(struct fn_17_4214_Arg0 *arg0) {
    if ((s32)arg0->unk_88 != 4) { return; }
    *(struct fn_17_4214_Copy12 *)((u8 *)(uptr)arg0 + IV_ROB_OFF(0xA8, unk_A8)) = *(struct fn_17_4214_Copy12 *)&lbl_17_rodata_1B8;
    arg0->unk_A0 = 12288;
}
#undef SLOTS
#undef ROWS
#undef SEAT_NODE
/* fzgx:end fn_17_4214 */

/* fzgx:begin fn_17_602C */
void fn_17_602C(void) {
    uptr value;

    value = *(uptr *)((*(u8 (*)[118])&lbl_17_bss_60) + 0x10);
    if (value != 0) {
        fn_1_46B4(lbl_801A6410, (void *)(uptr)value, (const char *)(void *)((*(u8 (*)[592])&lbl_17_data_63E50)), 0xeeb);
    }
}
/* fzgx:end fn_17_602C */

/* fzgx:begin fn_17_6078 */
typedef struct {
    u8 pad[IV_ROB_OFF(0x88, unk_88)];
    int state;
} fn_17_6078_InterviewState;

void fn_17_6078(void) {
    fn_17_6078_InterviewState *state = *(fn_17_6078_InterviewState **)(*(u8 (*)[34])&lbl_17_bss_D8);

    switch (state->state) {
    case 0x1c:
        fn_17_65F4();
        break;
    default:
        break;
    }
}
/* fzgx:end fn_17_6078 */

/* fzgx:begin fn_17_60B4 */
typedef struct fn_17_60B4_InterviewState {
    s32 value;
    u8 unk04[8];
    s16 status;
    u8 unk0E[6];
    void *data;
} fn_17_60B4_InterviewState;

typedef struct fn_17_60B4_InterviewData {
    u8 unk00[0x84];
    s16 lower_bound;
    u8 unk86[0x12];
    s16 upper_bound;
} fn_17_60B4_InterviewData;

typedef struct InterviewManager {
    u8 unk00[0x18];
    u32 flags;
} InterviewManager;

void fn_17_60B4(void) {
    fn_17_60B4_InterviewState *state = &(*(fn_17_60B4_InterviewState *)&lbl_17_bss_60);
    fn_17_60B4_InterviewData *data = state->data;

    if (state->status == 9 &&
        state->value >= data->lower_bound &&
        state->value < data->upper_bound) {
        (*(InterviewManager * *)&lbl_17_bss_D8)->flags |= 0x08000000;
        fn_17_613C();
    } else {
        (*(InterviewManager * *)&lbl_17_bss_D8)->flags &= ~0x08000000;
    }
}
/* fzgx:end fn_17_60B4 */

/* fzgx:begin fn_17_613C */
#pragma section code_type ".fzgxpool"
static const unsigned long fn_17_613C_fzgx_pool_table1[5] = {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_17_613C_fzgx_pool_keep1(void) { const unsigned long *volatile cp; cp = fn_17_613C_fzgx_pool_table1; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_17_613C_fzgx_pool_prime2(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = -10.0f;
    s = 1.0f;
    s = 30.0f;
    s = 0.0f;
    s = 0.10000000149011612f;
    s = 90000.0f;
}
static const unsigned long fn_17_613C_fzgx_pool_table3[4] = {0x00FF00FF, 0x808080FF, 0xFFFFFFFF, 0x80808000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_17_613C_fzgx_pool_keep3(void) { const unsigned long *volatile cp; cp = fn_17_613C_fzgx_pool_table3; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_17_613C_fzgx_pool_prime4(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.5f;
    s = 0.20000000298023224f;
}
static const unsigned long fn_17_613C_fzgx_pool_table5[3] = {0x82FF0000, 0xFF780000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_17_613C_fzgx_pool_keep5(void) { const unsigned long *volatile cp; cp = fn_17_613C_fzgx_pool_table5; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_17_613C_fzgx_pool_prime6(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    d = 0.02;
    d = 0.1;
    d = 4503599627370496.0;
    d = 4503601774854144.0;
}
static const unsigned long fn_17_613C_fzgx_pool_table7[2] = {0xFFFFFF00, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_17_613C_fzgx_pool_keep7(void) { const unsigned long *volatile cp; cp = fn_17_613C_fzgx_pool_table7; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_17_613C_fzgx_pool_prime8(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    d = 0.0;
    d = 1.0;
    d = 10.0;
    d = 0.9;
    s = 0.0006000000284984708f;
    s = 2.0f;
    s = 320.0f;
    s = 205.0f;
    s = 5.0f;
}
static const unsigned long fn_17_613C_fzgx_pool_table9[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_17_613C_fzgx_pool_keep9(void) { const unsigned long *volatile cp; cp = fn_17_613C_fzgx_pool_table9; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_17_613C_fzgx_pool_prime10(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    d = 0.8;
    s = 250.0f;
    s = 180.0f;
    s = 10.0f;
    s = 200.0f;
    s = 48.0f;
    s = 50.0f;
    s = 75.0f;
}
static const unsigned long fn_17_613C_fzgx_pool_table11[3] = {0x00000000, 0x00000000, 0x43480000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_17_613C_fzgx_pool_keep11(void) { const unsigned long *volatile cp; cp = fn_17_613C_fzgx_pool_table11; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_17_613C_fzgx_pool_prime12(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.6000000238418579f;
}
static const unsigned long fn_17_613C_fzgx_pool_table13[5] = {0x000000FF, 0x404040FF, 0x404088FF, 0xAAAAAAFF, 0xFF0000FF};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_17_613C_fzgx_pool_keep13(void) { const unsigned long *volatile cp; cp = fn_17_613C_fzgx_pool_table13; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_17_613C_fzgx_pool_prime14(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = -0.5f;
}
static const unsigned long fn_17_613C_fzgx_pool_table15[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_17_613C_fzgx_pool_keep15(void) { const unsigned long *volatile cp; cp = fn_17_613C_fzgx_pool_table15; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_17_613C_fzgx_pool_prime16(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    d = -0.56;
}
static const unsigned long fn_17_613C_fzgx_pool_table17[3] = {0x00000000, 0x00000000, 0xBC23D70A};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_17_613C_fzgx_pool_keep17(void) { const unsigned long *volatile cp; cp = fn_17_613C_fzgx_pool_table17; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_17_613C_fzgx_pool_prime18(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.009999999776482582f;
    s = 240.0f;
    s = 650.0f;
    s = -200.0f;
    s = 0.0002099999983329326f;
}
static const unsigned long fn_17_613C_fzgx_pool_table19[6] = {0x00000000, 0x00000000, 0xBC23D70A, 0x00000000, 0x00000000, 0xBC23D70A};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_17_613C_fzgx_pool_keep19(void) { const unsigned long *volatile cp; cp = fn_17_613C_fzgx_pool_table19; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_17_613C_fzgx_pool_prime20(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    d = 0.012;
    d = 0.015;
    s = -0.009999999776482582f;
}
static const unsigned long fn_17_613C_fzgx_pool_table21[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_17_613C_fzgx_pool_keep21(void) { const unsigned long *volatile cp; cp = fn_17_613C_fzgx_pool_table21; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_17_613C_fzgx_pool_prime22(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    d = 0.013;
    d = 6.450000286102295e-05;
    s = 32768.0f;
    s = 65536.0f;
    s = 1620.0f;
    s = 4096.0f;
    s = 900.0f;
    s = 600.0f;
    s = 174.0f;
    s = 90.0f;
    s = 125.0f;
    s = 1.2000000424450263e-05f;
    s = 0.0010000000474974513f;
    s = 100.0f;
}
static const unsigned long fn_17_613C_fzgx_pool_table23[6] = {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_17_613C_fzgx_pool_keep23(void) { const unsigned long *volatile cp; cp = fn_17_613C_fzgx_pool_table23; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_17_613C_fzgx_pool_prime24(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 3.0f;
    s = 32767.0f;
    s = 0.8999999761581421f;
}
static const unsigned long fn_17_613C_fzgx_pool_table25[11] = {0x00000000, 0x00000000, 0x00000000, 0x3E23D70A, 0x00000000, 0x00000000, 0xBFE66666, 0x00000000, 0x00000000, 0xBEA3D70A, 0xC1C00000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_17_613C_fzgx_pool_keep25(void) { const unsigned long *volatile cp; cp = fn_17_613C_fzgx_pool_table25; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_17_613C_fzgx_pool_prime26(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 1.5f;
    s = 0.30000001192092896f;
    s = -0.15000000596046448f;
    s = 7.200000286102295f;
    s = 0.800000011920929f;
    s = -21.0f;
    s = 9.0f;
    s = 0.03999999910593033f;
    s = 1.0399999618530273f;
    s = -1.7000000476837158f;
    s = -24.0f;
    s = 55.0f;
}
static const unsigned long fn_17_613C_fzgx_pool_table27[3] = {0x00FF00FF, 0x808080FF, 0xFFFFFFFF};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_17_613C_fzgx_pool_keep27(void) { const unsigned long *volatile cp; cp = fn_17_613C_fzgx_pool_table27; }  /* fzgx-allow: S2 pool primer sink */
#pragma section code_type ".text"


typedef struct fn_17_613C_InterviewVec {
    f32 x, y, z;
} fn_17_613C_InterviewVec;

/* Text parameters passed to fn_1_4E724 (0x58 bytes). */

typedef struct fn_17_613C_InterviewEntry {
    u32 unk_0;
    char *name;
    u8 pad_8[0x1C];
} fn_17_613C_InterviewEntry;



typedef struct InterviewWork {
    u8 pad_0[IV_ROB_OFF(0x88, unk_88)];
    s32 state;
    s32 index;
    u8 pad_90[IV_ROB_OFF(0xBC, unk_BC) - IV_ROB_OFF(0x88, unk_88) - 8];
    fn_17_613C_InterviewEntry *entries[5];
    s32 entry_counts[5];
    void *models[5];
    u8 pad_F8[IV_ROB_OFF(0x4BC, unk_4BC) - IV_ROB_OFF(0xE4, unk_E4) - 5 * sizeof(void *)];
    s32 unk_4BC[4];
} InterviewWork;



static inline s32 interview_rand(void) {
    lbl_801A63C0 = lbl_801A63C0 * 0x676A4B6B + 0x33CB;
    return (lbl_801A63C0 >> 16) & 0x7FFF;
}

void fn_17_613C(void) {
    InterviewWork *work;
    void *base;
    s16 i;
    InterviewModel *model;
    InterviewPart *first;
    fn_17_613C_InterviewEntry *entry;
    u32 j;
    u32 k;

    switch ((*(InterviewWork * *)&lbl_17_bss_D8)->state) {
    case 30:
    case 31:
        return;
    }

    {
    fn_17_613C_InterviewTextParams params;
    static const fn_17_613C_InterviewColor fzgx_pool_color = {0, 0, 0, 0xFF};

    params = (*(fn_17_613C_InterviewTextParams *)&lbl_1_rodata_26F8);
    params.font = 18;
    if (fn_1_A5DC4()) {
        params.x = 106.0f;
        params.y = 175.0f;
        params.unk_0C = 100.0f;
        params.unk_30 = 5;
        params.scale_x *= (124 / fn_1_48690(params.font));
        params.scale_y *= (137 / fn_1_486C4(params.font));
        params.unk_2C = 0.7f;
    } else {
        params.x = 37.0f;
        params.y = 175.0f;
        params.unk_0C = 100.0f;
        params.unk_30 = 5;
        params.scale_x *= (158 / fn_1_48690(params.font));
        params.scale_y *= (137 / fn_1_486C4(params.font));
        params.unk_2C = 0.7f;
    }
    params.color = fzgx_pool_color;
    fn_1_4E724(&params);
    }

    work = (*(InterviewWork * *)&lbl_17_bss_D8);
    base = work->models[work->index];
    for (i = 0; i < work->entry_counts[work->index]; i++) {
        entry = &work->entries[work->index][i];
        model = ((InterviewModel *)fn_80071268(base, (char *)(entry->name)));
        if (strcmp(entry->name, (*(char (*)[])&lbl_17_data_6437C)) == 0) {
        f32 rate = lbl_8006D21C(0x71C);
        fn_17_613C_InterviewVec pos;
        fn_17_613C_InterviewVec ofs = {0.0f, 0.0f, -0.01f};

        rate = 240.0f / rate;
        rate = 0.01f / rate;
        ofs.x = -100.0f * rate;
        pos = ofs;
        fn_1_56000(1, 7, 1);
        fn_1_A71CC();
        fn_1_A7024(10.0f, fn_1_A6FE8(), 0.001f, 100.0f);
        lbl_8006D758();
        lbl_8006E0A4(&pos);
        lbl_8006E14C(0.003f);
        mathutil_mtxA_rotate_z(0x4000);
        fn_1_55FC4(0.003f);
        fn_80077A20(model, NULL);
        fn_80072558();
        first = model->parts;
        lbl_17_data_64378 = lbl_17_data_64378 * 0x676A4B6B + 0x33CB;
        fn_1_56018(0);
        for (j = 0; j < FZGX_BE16_FIELD(model->part_count); j++) {
            if (j == 0) {
                FZGX_BE32_STORE(&first->flags, FZGX_BE32_FIELD(first->flags) | 0x20000);
                FZGX_BE32_STORE(&first->unk_10, FZGX_BE32_FIELD(first->unk_10) | 0x100);
            }
            if (FZGX_BE32_FIELD(first[j].flags) & 0x20000) {
                if (j == 2) {
                    FZGX_BE32_STORE(&first[j].unk_10, FZGX_BE32_FIELD(first[j].unk_10) | 0x100);
                }
                k = FZGX_BE32_FIELD(first[j].unk_10) >> 8;
                if (j == 1) {
                    work->unk_4BC[k & 3] += interview_rand() % 2 + 18;
                } else {
                    work->unk_4BC[k & 3] += interview_rand() % 2 + 30;
                }
                fn_1_5616C(k & 3, 0.0f, 0.5f);
            }
        }
        fn_1_56018(1);
        fn_1_56018(1);
        fn_1_556B8( (void *)(InterviewModel *)(model));
        fn_1_56018(0);
        FZGX_BE32_STORE(&first->flags, FZGX_BE32_FIELD(first->flags) & ~0x20000);
        FZGX_BE32_STORE(&first->unk_10, FZGX_BE32_FIELD(first->unk_10) & ~0x100);
        fn_1_A722C();
        fn_1_56000(1, 3, 1);
        }
    }
}
/* fzgx:end fn_17_613C */
