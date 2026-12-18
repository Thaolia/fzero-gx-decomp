/* PAL (GFZP01) code-only regional fragments of rel/main_rel/memcard.c: the USA blocks of the functions whose PAL retail code is the same; file-scope data
   definitions are extern declarations (the data stays the retail one), symbol names are PAL's. USA does not build this file. */
/* the TU defines these objects; header declarations are renamed out of the way */
#define lbl_1_bss_716C0 hdr_bss_716C0
#define lbl_1_bss_716C8 hdr_bss_716C8
#define lbl_1_bss_71810 hdr_bss_71810
#define lbl_1_bss_71808 hdr_bss_71808
#define lbl_1_bss_718B1 hdr_bss_718B1
#define lbl_1_bss_718B4 hdr_bss_718B4
#define lbl_1_bss_718C0 hdr_bss_718C0
#define lbl_1_bss_718E0 hdr_bss_718E0
#define lbl_1_bss_7730A hdr_bss_7730A
#define lbl_1_bss_77380 hdr_bss_77380
#define lbl_1_bss_7A380 hdr_bss_7A380
#define lbl_1_data_35AC8 hdr_data_35AC8
#define lbl_1_data_3B74C hdr_data_3B74C
#define lbl_1_data_3C1E4 hdr_data_3C1E4
#define lbl_1_data_3C7B8 hdr_data_3C7B8
#define lbl_1_data_3C7C4 hdr_data_3C7C4
#define lbl_1_data_3C89C hdr_data_3C89C
#define lbl_1_data_3CF40 hdr_data_3CF40
#define lbl_1_data_3D108 hdr_data_3D108
#define lbl_1_data_3D11C hdr_data_3D11C
#define lbl_1_data_3D124 hdr_data_3D124
#include "types.h"
#include "rel/main_rel/font_info.h"
#include "fzgx_rgba8.h"
#include "rel/main_rel/rob_object.h"
#include "rel/main_rel/card_request.h"
#include "game/pad.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/loadfile.h"
#include "rel/main_rel/memcard_card.h"
#include "rel/main_rel/memcard.h"
#include "runtime/va_list.h"
#include "fzgx_layout.h"
#include "rel/main_rel/driver.h"
#include "rel/main_rel/motasglist.h"
#include "rel/main_rel/driver_model.h"
#include "rel/main_rel/prog.h"
#include "rel/main_rel/car.h"
#include "dolphin/types.h"
#include "dolphin/dvd.h"
#include "font_color.h"
#include "fzgx_endian.h"
#include "rel/main_rel/save_image.h"
#include "dolphin/hw_regs.h"
#include "dolphin/card.h"
#include "dolphin/card/CARDPriv.h"
#include "dolphin/dvd.h"
#include "dolphin/os/OSTime.h"
#include "game/vec3.h"
#include "psvec.h"
#include "font.h"
#include "rel/main_rel/game_mode.h"
#undef lbl_1_bss_716C0
#undef lbl_1_bss_716C8
#undef lbl_1_bss_71810
#undef lbl_1_bss_71808
#undef lbl_1_bss_718B1
#undef lbl_1_bss_718B4
#undef lbl_1_bss_718C0
#undef lbl_1_bss_718E0
#undef lbl_1_bss_7730A
#undef lbl_1_bss_77380
#undef lbl_1_bss_7A380
#undef lbl_1_data_35AC8
#undef lbl_1_data_3B74C
#undef lbl_1_data_3C1E4
#undef lbl_1_data_3C7B8
#undef lbl_1_data_3C7C4
#undef lbl_1_data_3C89C
#undef lbl_1_data_3CF40
#undef lbl_1_data_3D108
#undef lbl_1_data_3D11C
#undef lbl_1_data_3D124
typedef struct CardTask CardTask;
typedef struct CardMgr CardMgr;
typedef struct GhostFileNode GhostFileNode;
typedef u32 (*fn_1_B4AC0_Fn0)(fn_1_AAB98_Entry *);
typedef u32 (*fn_1_B4AC0_Fn1)(fn_1_AAB98_Entry *);
typedef u32 (*fn_1_B4AC0_Fn2)(fn_1_AAB98_Entry *);
typedef void (*CARDCallback)(s32 chan, s32 result); /* fn_1_AA590 */
struct FzgxCopy_88 {
    u32 words[22];
    FONT_PACKET_HOST_TAIL
}; /* fn_1_AA590 */
typedef struct Sig_fn_1_41488_Fn41488Data {
    u32 count;
#if FZGX_RETAIL_LAYOUT
    char *strings;
#else
    u32 strings; /* an offset from the table: fn_1_41488 reads it so on LP64 */
#endif
} Sig_fn_1_41488_Fn41488Data; /* fn_1_AA6D8 */
typedef struct DriverSub {
    s32 unk_0;
    u8 unk_4;
    u8 pad_5[0x3];
    const MemcardKind *unk_8;
    u8 pad_C[0x20];
    u32 unk_2C;
} DriverSub; /* fn_1_AA6D8 */
typedef void (*DriverFunc)(MemcardRequest *, fn_1_AAB98_Entry *); /* fn_1_ABB4C */
typedef struct {
u16 unk_0; /* 22 loads, 0 stores */
u16 unk_2; /* 35 loads, 0 stores */
u8 pad_4[0x4];
u16 unk_8; /* 108 loads, 0 stores */
u16 unk_A; /* 22 loads, 0 stores */
u8 pad_C[0x4];
u16 unk_10; /* 56 loads, 0 stores */
u16 unk_12; /* 53 loads, 0 stores */
u8 pad_14[0x3C];
} Obj_1_bss_9F8_fn_1_ABB4C; /* fn_1_AC188 */
struct fn_1_AC53C_lbl_801A6410 {
    u32 unk_0;
}; /* fn_1_AC188 */
struct fn_1_AC53C_lbl_1_bss_716C0 {
    u8 unk_0;
}; /* fn_1_AC188 */
struct fn_1_AC79C_lbl_801A6410 {
    u32 unk_0;
}; /* fn_1_AC188 */
struct fn_1_AC79C_lbl_1_bss_716C0 {
    u8 unk_0;
}; /* fn_1_ACA00 */
struct fn_1_ACA78_lbl_801A6410 {
    u32 unk_0;
}; /* fn_1_ACA00 */
struct fn_1_ACA78_lbl_1_bss_716C0 {
    u8 unk_0;
}; /* fn_1_AD264 */
typedef struct CardSlotInfo {
    u16 unk_0;
    u16 unk_2;
    u8 pad_4[4];
    u16 unk_8;
    u16 unk_A;
    u8 pad_C[4];
} CardSlotInfo; /* fn_1_AD264 */
struct CardTask {
    u8 unk_00;
    u8 unk_01;
    u8 unk_02;
    u8 unk_03;
    u8 unk_04;
    u8 unk_05;
    u8 unk_06;
    u8 unk_07;
    s16 unk_08;
    s16 unk_0A;
    void *unk_0C;
    u8 pad_10[0x14];
    CardMgr *unk_24;
    s8 unk_28;
    u8 pad_29;
    u8 unk_2A;
    u8 pad_2B[5];
    u32 unk_30;
    f32 unk_34;
    f32 unk_38;
    u8 pad_3C[0xC];
    u64 unk_48;
    s32 unk_50;
    u8 pad_54[0x4C];
}; /* fn_1_AD264 */
struct CardMgr {
    u8 unk_00;
    u8 unk_01;
    u8 pad_02[2];
    s32 unk_04;
    u32 unk_08;
    u32 unk_0C;
    u32 unk_10;
    s32 unk_14;
    u64 unk_18;
    u8 pad_20[0x1E];
    u8 unk_3E;
    u8 pad_3F[0xF];
    u8 unk_4E;
    u8 pad_4F;
    u32 unk_50;
    u16 unk_54;
    u16 unk_56;
    u32 unk_58;
    u8 pad_5C[0x2C];
    u32 unk_88;
    GhostFileNode *unk_8C;
    u8 pad_90[4];
    u8 *unk_94;
    u8 unk_98[0x24];
    u8 unk_BC[0x20];
}; /* fn_1_AD264 */
struct GhostFileNode {
    u8 pad_00[0x20];
    char unk_20[0x1E];
    u8 unk_3E;
}; /* fn_1_AD264 */
typedef struct GhostRegs {
    u16 unk_0;
    u8 pad_2[4];
    u16 unk_6;
    u8 pad_8[0x198];
    u16 unk_1A0;
    u8 pad_1A2[0x537E];
    u16 unk_5520;
    u8 pad_5522[0x4C6];
} GhostRegs; /* fn_1_AECCC */
typedef struct MemcardHeader {
    u8 pad_0[0x20];
    u8 name[0x20];
} MemcardHeader; /* fn_1_AECCC */
typedef struct MemcardCard {
    u8 unk_0;
    u8 unk_1;
    u8 pad_2[2];
    s32 unk_4;
    u32 unk_8;
    u32 unk_C;
    u32 unk_10;
    s32 unk_14;
    u32 unk_18;
    u32 unk_1C;
    u8 pad_20[0x20];
    u32 unk_40;
    u8 pad_44[0xA];
    u8 unk_4E;
    u8 pad_4F;
    u32 unk_50;
    u16 unk_54;
    u16 unk_56;
    u32 unk_58;
    u8 pad_5C[0x30];
    MemcardHeader *unk_8C;
    u8 pad_90[4];
    uptr unk_94;
    u8 pad_98[0x44];
    void *unk_DC;
    u32 unk_E0;
    u32 unk_E4;
} MemcardCard; /* fn_1_AECCC */
typedef struct MemcardObj {
    u8 unk_0;
    s8 unk_1;
    u8 unk_2;
    u8 unk_3;
    u8 unk_4;
    u8 unk_5;
    u8 unk_6;
    u8 unk_7;
    s16 unk_8;
    s16 unk_A;
    uptr unk_C;
    u8 pad_10[0x14];
    MemcardCard *unk_24;
    s8 unk_28;
    u8 pad_29;
    u8 unk_2A;
    u8 pad_2B[5];
    u32 unk_30;
    f32 unk_34;
    f32 unk_38;
} MemcardObj; /* fn_1_AECCC */
typedef struct MemcardDvdState {
    u16 unk_0;
    u16 unk_2;
    u8 pad_4[4];
    u16 unk_8;
    u16 unk_A;
    u8 pad_C[4];
    u16 unk_10;
    u16 unk_12;
    u8 pad_14[0x3C];
} MemcardDvdState; /* fn_1_AECCC */
/* fn_1_AECCC */
typedef struct MemcardPathBuf {
    u32 w[0x13];
} MemcardPathBuf; /* fn_1_AECCC */
typedef struct B03CC_File {
    u8 pad_0[0x3E];
    u8 unk_3E;
    u8 pad_3F[5];
    s32 unk_44;
} B03CC_File; /* fn_1_AECCC */
typedef struct B03CC_Work {
    u8 unk_0;
    u8 unk_1;
    u8 pad_2[2];
    s32 unk_4;
    u32 unk_8;
    s32 unk_C;
    s32 unk_10;
    s32 unk_14;
    u32 unk_18;
    u32 unk_1C;
    u8 pad_20[0x20];
    u32 unk_40;
    s32 unk_44;
    u8 pad_48[0x44];
    B03CC_File *unk_8C;
    uptr unk_90;
    u8 *unk_94;
    u8 pad_98[0x20];
    u32 unk_B8;
    u8 pad_BC[0x20];
    uptr unk_DC;
    u32 unk_E0;
    u32 unk_E4;
} B03CC_Work; /* fn_1_AECCC */
typedef struct B03CC_State {
    u8 unk_0;
    s8 unk_1;
    u8 unk_2;
    u8 unk_3;
    u8 unk_4;
    u8 unk_5;
    u8 unk_6;
    u8 unk_7;
    s16 unk_8;
    s16 unk_a;
    uptr unk_C;
    u8 pad_10[0x14];
    B03CC_Work *unk_24;
    s8 unk_28;
    u8 pad_29[1];
    u8 unk_2A;
    u8 pad_2B[5];
    u32 unk_30;
    f32 unk_34;
    f32 unk_38;
    s32 unk_3C;
    u32 unk_40;
    u8 pad_44[4];
    u32 unk_48;
    u32 unk_4C;
    u32 unk_50;
    u8 unk_54[0x20];
} B03CC_State; /* fn_1_B171C */
typedef struct UnkBuf8_1_B277C {
    u8 m0;
    u8 m1;
    u8 m2;
    u8 m3;
    u8 m4;
    u8 m5;
    u8 m6;
    u8 m7;
} UnkBuf8_1_B277C; /* fn_1_B171C */
typedef struct UnkHdr10_1_B277C {
    u8 m0;
    u8 m1;
    u8 m2;
    u8 m3;
    u16 m4;
    u8 m5;
    u8 m6;
    u8 m7;
    u8 m8;
    u8 pad[2];
} UnkHdr10_1_B277C; /* fn_1_B171C */
typedef struct UnkOut16_1_B277C {
    u8 m0;
    u8 m1;
    u8 m2;
    u8 m3;
    u8 m4;
    u8 m5;
    u8 pad6[3];
    u8 m9;
    u8 pad10[3];
    u8 m13;
    u8 m14;
    u8 m15;
} UnkOut16_1_B277C; /* fn_1_B3900 */
typedef struct B40Entry {
    s32 unk_0;
    u8 pad_4[4];
    const char *unk_8;
    u8 unk_C[32];
    s32 unk_2C;
} B40Entry; /* fn_1_B3900 */
typedef union B40InputBits {
    struct {
#ifdef __MWERKS__
        u16 pad : 7; u16 value : 9;
#else
        /* MWCC allocates bit-fields from the MSB (value = the low bits of the pad word); GCC little-endian from the LSB:
           the host declares them in reverse to keep retail's bits */
        u16 value : 9; u16 pad : 7;
#endif
    } a;
    struct {
#ifdef __MWERKS__
        u16 pad : 4; u16 value : 12;
#else
        u16 value : 12; u16 pad : 4;
#endif
    } b;
    struct {
#ifdef __MWERKS__
        u16 pad : 5; u16 value : 11;
#else
        u16 value : 11; u16 pad : 5;
#endif
    } c;
} B40InputBits; /* fn_1_B5310 */
typedef FontColorRGBA Color; /* fn_1_B5A3C */
typedef struct {
    u8 pad0[0x54];
    f32 value;
} B5F00Source; /* fn_1_B5A3C */
typedef struct {
    f32 value0;
    u8 pad4[8];
    f32 valueC;
} B5F00Dest; /* fn_1_B6B28 */
typedef struct {
    char *pad[0x25 * 6];
    char *slot_a;
    char *pad_a[5];
    char *slot_b;
    char *pad_b[5];
} CardSlotStrings_1_B6B28; /* fn_1_B7CD4 */
typedef struct {
    u8 pad_0[0xc];
    u32 hour;
    u32 min;
    s32 msec;
    u8 pad_18[0x10];
} CalTime_1_B7CE4; /* fn_1_B9DE8 */
typedef struct {
    u8 pad_0[8];
    CardRequestBuf buf;
    u8 pad_14[6];
    s16 unk_1A;
    s16 unk_1C;
    u8 pad_1E[4];
    u8 unk_22;
    u8 pad_23[0x19];
    u8 unk_3C;
    u8 unk_3D;
    u8 pad_3E[0xA];
} MemcardArg_B9DE8; /* fn_1_BA144 */
typedef unsigned long long u64_L; /* fn_1_BA144 */
typedef struct {
u32 unk_0;
u8 unk_4;
u8 pad_5[3];
CardRequestBuf buf;
u8 unk_14;
u8 pad_15[0x33];
} fn_1_EF4F8_Obj_1_bss_7ECB4; /* fn_1_BA144 */
typedef struct BAState {
u32 unk_0;
u8 unk_4;
s8 unk_5;
u8 pad_6[2];
CardRequestBuf buf;
s8 unk_14;
u8 pad_15;
s16 unk_16, unk_18, unk_1A, unk_1C;
u8 unk_1E[2];
u8 unk_20[2];
u8 unk_22;
u8 pad_23[0xD];
s16 unk_30[2];
s32 unk_34;
u8 pad_38[4];
u8 unk_3C, unk_3D, unk_3E;
u8 pad_3F;
s32 unk_40[2];
} BAState; /* fn_1_BB974 */
typedef struct {
    u8 unk_0, unk_1, unk_2, unk_3, unk_4, unk_5, unk_6, unk_7;
} McFileKey; /* fn_1_BC29C */
typedef struct {
    u8 unk_0, unk_1, unk_2, unk_3;
    u16 unk_4;
    u8 unk_6, unk_7, unk_8, unk_9;
} McGhostA; /* fn_1_BC29C */
typedef struct {
    u8 unk_0, unk_1;
    u8 pad_2[2];
    u8 unk_4, unk_5, unk_6, unk_7;
    u8 pad_8[0x1C];
    u8 unk_24, unk_25;
    u16 unk_26;
} McGhostB; /* fn_1_BC29C */
typedef struct {
    u32 flags;                  /* 0x00 */
    s8 options;                 /* 0x04 */
    u8 pad_5[3];
    CardRequestBuf buf;
    s8 option_lit;              /* 0x14 */
    u8 pad_15;
    s16 card;                   /* 0x16 */
    s16 cursor;                 /* 0x18 */
    s16 mark_card;              /* 0x1A */
    s16 mark_index;             /* 0x1C */
    u8 unk_1E[2];               /* 0x1E */
    u8 unk_20[2];               /* 0x20 */
    s8 state;                   /* 0x22 */
    u8 pad_23[9];
    s16 top[2];                 /* 0x2C */
    s16 count[2];               /* 0x30 */
    u8 pad_34[8];
    u8 sort;                    /* 0x3C */
    u8 sort_request;            /* 0x3D */
    u8 hidden;                  /* 0x3E */
    u8 pad_3F;
    s32 result[2];              /* 0x40 */
} McMenu; /* fn_1_BED04 */
typedef struct {
    u8 pad_0[8];
    CardRequestBuf buf;
    s8 type;
    s16 first;
    s16 second;
    s16 third;
    s16 fourth;
} Fn1C0510Obj; /* fn_1_BED04 */
/* the request fn_1_C0510 dispatches (first is at 0x16 on the console) */
typedef Fn1C0510Obj Fn1C132CObject; /* fn_1_BED04 */
typedef struct TimeParts {
    u32 unused;
    u32 field_4;
    u32 field_8;
    u32 field_C;
    u32 field_10;
    u32 field_14;
    u32 spare_18;
    u32 spare_1C;
    u32 spare_20;
    u32 spare_24;  /* OSCalendarTime is 40 bytes */
} TimeParts; /* fn_1_BF198 */
struct BF198_Pkt {
	s32 kind;
	f32 x;
	f32 y;
	f32 z;
	f32 sx;
	f32 sy;
	f32 u0;
	f32 u1;
	f32 v0;
	f32 v1;
	u8 pad_28[0x14];
	s32 flag;
	u8 pad_40[0x8];
	void *pad_48[3];
	u32 pad_54;
}; /* fn_1_BF198 */
struct BF198_Arg4 {
	s32 value;
}; /* fn_1_BF600 */
struct fn_1_BF600_Copy88 { u32 words[18]; void *ptrs[3]; u32 tail; }; /* fn_1_BF9C4 */
typedef struct {
    void *unk[6];
} Fn1BF9C4_Data; /* fn_1_BFE20 */
struct fn_1_BFE20_Copy88 {
    u32 unk_0;
    f32 x;
    f32 y;
    f32 z;
    u32 pad_10[8];
    u32 unk_30;
    u32 pad_34[9];
    FONT_PACKET_HOST_TAIL
}; /* fn_1_C023C */
typedef struct {
    u32 w[16];
} Fn1C023CBuf; /* fn_1_C062C */
typedef struct {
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
} CalTime; /* fn_1_C062C */
typedef struct {
    u8 pad_0[8];
    void *unk_8;
    u32 unk_C;
    s32 unk_10;
    u8 pad_14[2];
    s16 unk_16;
    u8 pad_18[2];
    s16 unk_1A;
    s16 unk_1C;
    u8 pad_1E[0x12];
    s16 unk_30[4];
} SaveReq; /* fn_1_C0B0C */
typedef struct {
    u32 unk_0;
    u32 unk_4;
    uptr unk_8;
    u32 unk_C;
    u8 pad_10[0xA];
    s16 unk_1A;
    s16 unk_1C;
} MemcardRequest_C0B0C; /* fn_1_C1394 */
typedef struct McName {
    u32 unk_0;
    u32 unk_4;
} McName; /* fn_1_C1394 */
typedef struct McState {
    u8 pad_0[5];
    u8 unk_5;
    u8 pad_6[2];
    CardRequestBuf buf;
    s8 unk_14;
    u8 pad_15;
    s16 unk_16;
    s16 unk_18;
    s16 unk_1A;
    s16 unk_1C;
    u8 unk_1E;
    u8 unk_1F;
    u8 pad_20[2];
    u8 unk_22;
    u8 pad_23[0x19];
    u8 unk_3C;
    u8 unk_3D;
} McState; /* fn_1_C24A4 */
typedef struct {
    u8 pad_0[0x19];
    u8 unk_19;  // 1 loads, 0 stores
} Obj_1_bss_8B3A0_AtA4_L; /* fn_1_C24A4 */
typedef struct {
    s16 unk_0;  // 12 loads, 2 stores
    u8 pad_2[0x2];
    s16 unk_4;  // 13 loads, 0 stores
    u8 pad_6[0x2];
    s16 unk_8;  // 7 loads, 2 stores
    u8 pad_A[0x4];
    s16 unk_E;  // 24 loads, 0 stores
    u8 pad_10[0x4];
    u8 unk_14;  // 7 loads, 2 stores
    u8 pad_15[0x19];
    s16 unk_2E;  // 1 loads, 0 stores
    u8 pad_30[0x5C];
    s16 unk_8C;  // 2 loads, 0 stores
    u8 pad_8E[0x2];
    s16 unk_90;  // 15 loads, 0 stores
    s16 unk_92;  // 1 loads, 0 stores
    u32 unk_94;  // 60 loads, 3 stores
    u8 pad_98[0x6];
    u8 unk_9E;  // 7 loads, 0 stores
    u8 unk_9F;  // 8 loads, 3 stores
    u8 pad_A0[0x4];
    Obj_1_bss_8B3A0_AtA4_L *unk_A4;  // 4 loads, 0 stores
    u8 pad_A8[0x8];
    s16 unk_B0;  // 1 loads, 1 stores
    s16 unk_B2;  // 1 loads, 1 stores
    u8 pad_B4[0xC];
    s16 unk_C0;  // 2 loads, 4 stores
    s16 unk_C2;  // 2 loads, 4 stores
    u8 pad_C4[0xC];
    s16 unk_D0;  // 1 loads, 2 stores
    s16 unk_D2;  // 1 loads, 2 stores
    u8 pad_D4[0xC];
    u32 unk_E0;  // 0 loads, 2 stores
    u32 unk_E4;  // 0 loads, 1 stores
    u32 unk_E8;  // 0 loads, 1 stores
    u32 unk_EC;  // 0 loads, 1 stores
    u32 unk_F0;  // 2 loads, 2 stores
    u32 unk_F4;  // 0 loads, 1 stores
    u32 unk_F8;  // 0 loads, 1 stores
    u32 unk_FC;  // 0 loads, 1 stores
    u32 unk_100;  // 2 loads, 2 stores
    u32 unk_104;  // 0 loads, 1 stores
    u32 unk_108;  // 0 loads, 1 stores
    u32 unk_10C;  // 0 loads, 1 stores
    u32 unk_110;  // 2 loads, 2 stores
    u32 unk_114;  // 0 loads, 1 stores
    u32 unk_118;  // 0 loads, 1 stores
    u32 unk_11C;  // 0 loads, 1 stores
    u32 unk_120;  // 0 loads, 2 stores
    u32 unk_124;  // 1 loads, 2 stores
    u8 unk_128;  // 0 loads, 1 stores
    u8 unk_129;  // 1 loads, 2 stores
    u8 pad_12A[0x2];
    s16 unk_12C;  // 4 loads, 0 stores
    s16 unk_12E;  // 1 loads, 0 stores
    s16 unk_130;  // 1 loads, 0 stores
    s16 unk_132;  // 1 loads, 0 stores
    s16 unk_134;  // 1 loads, 0 stores
    s16 unk_136;  // 1 loads, 0 stores
    s16 unk_138;  // 1 loads, 0 stores
    s16 unk_13A;  // 1 loads, 0 stores
    s16 unk_13C;  // 1 loads, 0 stores
    u8 pad_13E[0x2];
    u32 unk_140;  // 3 loads, 0 stores
    u8 pad_144[0x2];
    s16 unk_146;  // 4 loads, 0 stores
    s16 unk_148;  // 2 loads, 0 stores
    u8 pad_14A[0x2];
} Obj_1_bss_8B3A0_L; /* fn_1_C24A4 */
typedef struct {
    u32 unk_0;  // 4 loads, 0 stores
    u8 pad_4[0xA94];
} Obj_1_data_3B74C_L; /* fn_1_C24A4 */
struct fn_1_C24A4_Copy88 { u32 a[18]; void *ptrs[3]; u32 tail; }; /* fn_1_C24A4 */
/* fn_1_C3378 */
typedef struct {
    u8 pad_0[0x10];
    s16 unk_10;
    u8 pad_12[0x4];
    u8 unk_16;
    u8 pad_17[0x9];
} Obj_1_bss_718C0_Entry; /* fn_1_C3378 */
typedef struct CARDFileInfo_L_C3378 {
    s32 chan;
    s32 fileNo;
    s32 offset;
    s32 length;
    u16 iBlock;
    u16 padding;
} CARDFileInfo_L_C3378;
extern void fn_1_50164(FontDrawPacket *packet, f32 width, f32 height, f32 a, f32 b);
extern void fn_1_46B4(int heap, void *ptr, const char *file, int line);
extern void *fn_1_4630(int heap, s32 size, const char *file, int line);
extern void *fn_1_45D0(int heap, s32 size, const char *file, int line);
extern s32 DVDClose(DVDFileInfo *);
extern BOOL DVDOpen(const char *, DVDFileInfo *);
extern void OSPanic(const char *, int, const char *, ...);
extern void OSReport(const char *, ...);
extern void OSTicksToCalendarTime(OSTime, OSCalendarTime *);
extern s64 __div2i(s64, s64);
extern void fn_1_1358BC(s16, s16, int, s16, f32, f32, s16, s16, s16, s16, f32);
extern void fn_1_135D7C(s16, s16, u32, s16, f32, f32, s16, s16, int, f32);
extern void *fn_1_154E34(u32 *);
extern u16 fn_1_1563E8(u8 *, s32);
extern void fn_1_1596DC(u32);
extern void fn_1_3B34(void);
extern s32 fn_1_465D0(char *, s32);
extern void fn_1_484CC(u32);
extern s32 fn_1_485A8(s32);
extern u16 fn_1_48690(u32);
extern u16 fn_1_486C4(u32);
extern void fn_1_49410(void);
extern void fn_1_494DC(s16);
extern void fn_1_49528(Color);
extern void fn_1_4953C(s16);
extern void fn_1_4954C(f32);
extern void fn_1_4955C(f32, f32);
extern void fn_1_49590(f32);
extern void fn_1_495A0(f32);
extern void fn_1_495B0(u32);
extern void fn_1_495C8(u8);
extern void fn_1_495FC(void);
extern void fn_1_49614(void);
extern void fn_1_4966C(f32, f32);
extern void fn_1_496FC(f32, f32);
extern void fn_1_49738(void *);
extern void fn_1_49748(f32);
extern void fn_1_4AEB4(f32);
extern u32 fn_1_4AEC0(u32);
extern f32 fn_1_4B068(const char *);
extern void fn_1_4B16C(char *text);
extern void fn_1_4CE48(f32 limit, const char *text);
extern void fn_1_4CF3C(const char *, f32, ...);
extern void fn_1_4D0A0(void);
extern void fn_1_4D274(Color color, f32 arg1);
extern void fn_1_4D494(void);
extern void fn_1_4D4C8(Color, f32, f32);
extern s32 fn_1_4FC50(const FontDrawPacket *obj, u32 format, u16 width, u16 height, void *pixels);
extern void fn_1_4FD64(void);
extern void fn_1_50190(void *, f32, f32, f32, f32, f32, f32);
extern void fn_1_52070(u32);
extern void fn_1_520A0(void);
extern void fn_1_520CC(void);
extern void fn_1_52270(void *, void *);
extern void fn_1_5233C(void *arg0, void *arg1);
extern void fn_1_53BD8(Color *, f32, f32, f32, f32, f32);
extern void fn_1_54278(s32 arg0, s32 arg1);
extern void fn_1_5428C(f32 arg0);
extern void *fn_1_7F49C(s16, s16, void *);
extern void fn_1_A2DC4(u32);
extern void fn_1_A6840(u8 value);
extern u32 fn_1_A6F1C(void);
extern u32 fn_1_F4810(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5, void *a6, void *a7, void *a8);
extern void fn_1_F755C(u8 value);
extern s32 fn_1_F7904(void);
extern s32 fn_1_F7954(void);
extern void fn_1_F79C8(void);
extern s32 fn_80006354(DVDFileInfo *, void *, u32, u32);
extern Color fn_800081C8(Color, Color, f32);
extern void fn_80008BA8(void *, void *, u32);
extern void fn_80008BEC(void *dst, s32 value, s32 size);
extern const char *fn_80019C48(void);
extern int fn_8002A744(void);
extern void fn_8002A74C(u16 value);
extern s32 fn_8002C0A0(s32);
extern s32 fn_8002DFE0(s32, void *, CARDCallback);
extern s32 fn_8002FC14(s32 chan, void *fileName);
extern s32 fn_80030338(s32 chan, void *oldName, void *newName);
extern s32 fn_80030754(s32 chan, s32 fileNo, u8 attr, CARDCallback callback); /* CARDSetAttributesAsync */
extern void *lbl_1_data_2AA24[];
extern u8 lbl_1_data_2B0D4[];
extern const FontDrawPacket lbl_1_rodata_26F8;
extern f32 lbl_8006D188(s16);
extern u32 lbl_801A6410; /* heap handle (src/dol/data/lbl_801A63C0.c) */
extern u32 lbl_801A66A0;
extern s32 lbl_801A66B4;
extern u32 lbl_801A66C8;
extern void *memcpy(void *dst, const void *src, size_t n);
extern void *memset(void *, int, size_t);
extern int sprintf(char *, const char *, ...);
extern void strcat(void *dst, void *src);
extern s32 strcmp(void *, void *);
extern void strcpy(void *dst, void *src);
extern size_t strlen(const char *);
extern char *strncat(char *, const char *, unsigned long);
extern s32 strncmp(const char *, const char *, size_t);
extern char *strncpy(char *, const char *, size_t);
extern void *strstr(void *, void *);
void fn_1_AA590(void);
void fn_1_AA6D8(u8 kind, u8 slot, MemcardRequest *param);
void fn_1_AAB98(void);
void fn_1_AAEB0(fn_1_AAB98_Entry *arg0);
void fn_1_AAF18(void);
void fn_1_AAF1C(fn_1_AAB98_Entry *obj);
void fn_1_AB434(void);
void fn_1_AB438(fn_1_AAB98_Entry *data);
void fn_1_AB458(void);
void fn_1_AB45C(int index);
void fn_1_AB478(fn_1_AAB98_Entry *obj);
void fn_1_AB4F4(fn_1_AAB98_Entry *arg);
void fn_1_AB598(fn_1_AAB98_Entry *arg);
void fn_1_AB5CC(fn_1_AAB98_Entry *arg);
void fn_1_AB61C(fn_1_AAB98_Entry *arg);
void fn_1_AB64C(fn_1_AAB98_Entry *arg);
void fn_1_AB75C(fn_1_AAB98_Entry *arg);
void fn_1_AB7C4(fn_1_AAB98_Entry *arg);
void fn_1_AB870(fn_1_AAB98_Entry *arg);
void fn_1_AB880(fn_1_AAB98_Entry *arg);
void fn_1_AB8D8(fn_1_AAB98_Entry *arg);
void fn_1_AB93C(fn_1_AAB98_Entry *arg);
void fn_1_AB98C(fn_1_AAB98_Entry *arg);
void fn_1_AB99C(fn_1_AAB98_Entry *arg);
void fn_1_ABA14(fn_1_AAB98_Entry *arg);
void fn_1_ABA24(fn_1_AAB98_Entry *arg);
void fn_1_ABA9C(fn_1_AAB98_Entry *arg);
void fn_1_ABAAC(fn_1_AAB98_Entry *arg);
void fn_1_ABB24(fn_1_AAB98_Entry *arg);
void fn_1_ABB4C(fn_1_AAB98_Entry *arg);
void fn_1_ABC5C(fn_1_AAB98_Entry *arg);
void fn_1_ABC98(fn_1_AAB98_Entry *arg);
void fn_1_ABCE8(fn_1_AAB98_Entry *arg);
void fn_1_ABD58(fn_1_AAB98_Entry *arg);
void fn_1_ABDA8(fn_1_AAB98_Entry *arg);
void fn_1_ABDB8(fn_1_AAB98_Entry *arg);
void fn_1_ABE14(fn_1_AAB98_Entry *arg);
void fn_1_ABE88(fn_1_AAB98_Entry *arg);
void fn_1_ABF44(fn_1_AAB98_Entry *arg);
void fn_1_AC000(fn_1_AAB98_Entry *arg);
void fn_1_AC12C(fn_1_AAB98_Entry *arg);
void fn_1_AC188(fn_1_AAB98_Entry *arg);
void fn_1_AC294(fn_1_AAB98_Entry *arg);
void fn_1_AC2D8(fn_1_AAB98_Entry *arg);
void fn_1_AC328(fn_1_AAB98_Entry *arg);
void fn_1_AC38C(fn_1_AAB98_Entry *arg);
void fn_1_AC3DC(fn_1_AAB98_Entry *arg);
void fn_1_AC464(fn_1_AAB98_Entry *arg);
void fn_1_AC4B4(fn_1_AAB98_Entry *arg);
void fn_1_AC4C4(fn_1_AAB98_Entry *arg);
void fn_1_AC53C(fn_1_AAB98_Entry *arg);
void fn_1_AC6A4(void);
void fn_1_AC6A8(fn_1_AAB98_Entry *arg);
void fn_1_AC6C8(void);
void fn_1_AC6CC(fn_1_AAB98_Entry *arg);
void fn_1_AC6DC(void);
void fn_1_AC6E0(fn_1_AAB98_Entry *arg);
void fn_1_AC700(void);
void fn_1_AC704(fn_1_AAB98_Entry *arg);
void fn_1_AC74C(fn_1_AAB98_Entry *arg);
void fn_1_AC79C(fn_1_AAB98_Entry *arg);
void fn_1_AC904(void);
void fn_1_AC908(fn_1_AAB98_Entry *arg);
void fn_1_AC928(void);
uptr fn_1_AC92C(fn_1_AAB98_Entry *arg0);
void fn_1_AC960(fn_1_AAB98_Entry *arg);
void fn_1_ACA00(fn_1_AAB98_Entry *arg);
void fn_1_ACA1C(fn_1_AAB98_Entry *arg);
void fn_1_ACA78(fn_1_AAB98_Entry *arg);
void fn_1_ACD00(void);
void fn_1_ACD04(fn_1_AAB98_Entry *arg);
void fn_1_ACE7C(void);
void fn_1_ACE80(fn_1_AAB98_Entry *arg);
void fn_1_ACEBC(fn_1_AAB98_Entry *arg);
void fn_1_ACF0C(fn_1_AAB98_Entry *arg);
void fn_1_ACF2C(void);
void fn_1_ACF30(fn_1_AAB98_Entry *arg);
void fn_1_AD098(void);
void fn_1_AD09C(void);
void fn_1_AD0A0(fn_1_AAB98_Entry *arg);
void fn_1_AD140(const u8 *status_byte);
void fn_1_AD164(void);
void fn_1_AD168(fn_1_AAB98_Entry *arg);
void fn_1_AD1AC(fn_1_AAB98_Entry *arg);
void fn_1_AD1E4(MemcardRequest *state, fn_1_AAB98_Entry *object);
void fn_1_AD264(CardTask *a);
void fn_1_AEC34(MemcardRequest *request, fn_1_AAB98_Entry *operation);
void fn_1_AECCC(MemcardObj *arg0, u32 unused);
void fn_1_B03A8(MemcardRequest *arg0, fn_1_AAB98_Entry *arg1);
void fn_1_B03CC(B03CC_State *arg0);
void fn_1_B1710(MemcardRequest *unused, fn_1_AAB98_Entry *ptr);
void fn_1_B171C(void *arg0);
void fn_1_B22AC(fn_1_AAB98_Entry *ctx, s32 kind);
void fn_1_B2770(MemcardRequest *unused, fn_1_AAB98_Entry *ptr);
void fn_1_B277C(fn_1_AAB98_Entry *arg);
void fn_1_B38F4(MemcardRequest *unused, fn_1_AAB98_Entry *ptr);
void fn_1_B40B4(MemcardRequest *unused, fn_1_AAB98_Entry *ptr);
void fn_1_B40C0(fn_1_AAB98_Entry *arg0);
void fn_1_B4AC0(void);
void fn_1_B5258(char *destination, void *unused, const char *source, const char *suffix);
void fn_1_B5310(void);
void fn_1_B5654(void);
void fn_1_B5A3C(void);
void fn_1_B5F00(B5F00Source *source, B5F00Dest *dest);
void fn_1_B5F20(void);
void fn_1_B6B28(void);
u8 fn_1_B7C00(void);
u32 fn_1_B7C5C(void);
s32 fn_1_B7C6C(u32 arg0);
u8 fn_1_B7CD4(void);
void fn_1_B7CE4(s32 arg0, char *arg1);
void fn_1_B7E14(void *memory_card_state);
int fn_1_B7E48(void);
int fn_1_B7E98(int index);
int fn_1_B7EC4(int index);
s32 fn_1_B7EF8(void);
u32 fn_1_B7F08(void);
void fn_1_B7F24(void);
int fn_1_B7F58(s64 *time);
u32 fn_1_B7FC8(void);
void fn_1_B7FDC(u8 unused);
int fn_1_B800C(s32 index);
void fn_1_B80F0(s32 index);
u32 fn_1_B8170(s32 card);
s32 fn_1_B8338(s32 chan);
int fn_1_B88C4(void);
void fn_1_B8E84(s32 card, u8 *out_flags, u32 *out_a, u32 *out_b);
s32 fn_1_B8EDC(s32 index);
void fn_1_B9904(s32 idx, u8 state, s32 type, u32 arg3);
void fn_1_B9BE0(void);
void fn_1_B9C0C(void);
void fn_1_B9C38(s32 index);
void fn_1_B9CCC(s32 index, u32 flags);
void fn_1_B9DE8(MemcardArg_B9DE8 *arg0);
s32 fn_1_BA144(fn_1_EF4F8_Obj_1_bss_7ECB4 *arg0);
void fn_1_BB974(void *unused);
void fn_1_BC29C(void);
void fn_1_BC310(McMenu *menu);
void fn_1_BE978(s32 x, s32 y, s32 width, s32 height, u32 *color);
void fn_1_BED04(s32 x, s32 y, s32 width, s32 height, u32 *color, s32 flip);
void fn_1_BF198(s32 a0, s32 a1, s32 a2, s32 a3, struct BF198_Arg4 *a4);
void fn_1_BF520(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u32 *arg4);
void fn_1_BF600(s32 a, s32 b, s32 c, s32 d, u32 *source, f32 initial);
void fn_1_BF700(s32 index, s32 cell, s32 mode, s32 x, s32 y, f32 scale_x, f32 scale_y, f32 z);
void fn_1_BF9C4(s32 arg0, s32 arg1, s32 arg2, f32 arg3, f32 arg4);
void fn_1_BFBF4(s32 arg0, s32 arg3, s32 arg4, f32 arg1, f32 arg2);
void fn_1_BFCF8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, f32 arg5, f32 arg6);
void fn_1_BFE20(s32 arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6);
void fn_1_C00EC(u8 a, u8 b, s32 x, s32 y, f32 scale);
void fn_1_C023C(s32 a, s32 b, f32 value, s32 c, s32 d, s32 e, s32 f, s32 g, f32 unused);
void fn_1_C0374(s32 arg0, s32 arg1, f32 value, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, f32 unused);
void fn_1_C0510(Fn1C0510Obj *obj);
void fn_1_C062C(SaveReq *req, McFile *first, McFile *second);
void fn_1_C0B0C(MemcardRequest_C0B0C *req, void *unused1, void *unused2);
void fn_1_C0E00(SaveReq *req, McFile *first, McFile *second);
void fn_1_C132C(Fn1C132CObject *object, u8 *data, void *unused2);
void fn_1_C1394(McState *state);
void fn_1_C17CC(void *unused0, void *unused1, void *unused2);
void fn_1_C17D0(void *arg0, McFile *file, McFile *prev);
void fn_1_C1ACC(uptr arg0, McFile *arg1, void *unused2);
void *fn_1_C1CFC(void *src, u32 w, u32 h, f32 scale);
void fn_1_C23CC(void *base0, u32 stride0, u32 arg2, void *base1, u32 stride1, u32 count_add, u32 offset, u32 count);
void fn_1_C2454(void);
s32 fn_1_C24A4(void);
void fn_1_C3378(void);
void fn_1_C34F0(void);
u32 fn_1_C3688(void);
void fn_1_C36EC(void);
void fn_1_C37A0(void); /* TU M data objects (mkdefs.py) */
/* The PAL/JP fragments of memcard_regional.c reach these objects by name: outside MWCC they are
 * external, under MWCC they stay file-local (same text, same objects). */
#ifdef __MWERKS__
#define MEMCARD_SHARED static
#else
#define MEMCARD_SHARED
#endif
extern const MemcardKind lbl_1_rodata_4AE0[6]; /* card buffer swap flag: tested and cleared throughout the TU, never set here */
extern u8 lbl_1_bss_716C0; /* Unknown retail object: 4 unread bytes */
extern u32 lbl_1_bss_716C4;
extern fn_1_AAB98_Entry lbl_1_bss_716C8[2];
extern u32 lbl_1_bss_71808;
extern s32 lbl_1_bss_7180C;
extern fn_1_AAB98_Entry lbl_1_bss_71810;
extern u8 lbl_1_bss_718B0;
extern u8 lbl_1_bss_718B1;
extern u16 lbl_1_bss_718B2;
extern s32 lbl_1_bss_718B4;
extern u8 lbl_1_bss_718B8;
extern u8 lbl_1_bss_718B9;
extern s32 lbl_1_bss_718BC;
extern u8 lbl_1_bss_718C0[sizeof(Obj_1_bss_718C0)]; /* 0x20 on retail; the view holds a host pointer */
#ifdef __MWERKS__
extern u8 lbl_1_bss_718E0[23008];
extern s32 lbl_1_bss_772C0[2];
#else
/* retail lays lbl_1_bss_772C0 right behind lbl_1_bss_718E0 and the 0x59E8-byte option save image
 * (views of 718E0 below) covers both: one object here, 772C0 its last 8 bytes */
extern u8 lbl_1_bss_718E0[23008 + 8]; /* the card holds the first SAVE_OPTION_SIZE bytes (lbl_1_rodata_4AE0[1].unk_40, SaveOptionImage) */
typedef char fzgx_chk_718E0_size[(sizeof(lbl_1_bss_718E0) == SAVE_OPTION_SIZE + 8) ? 1 : -1];
#define lbl_1_bss_772C0 ((s32 *)((u8 *)&lbl_1_bss_718E0 + 23008))
#endif
extern char lbl_1_bss_772C8[0x40];
extern u8 lbl_1_bss_77308;
extern u8 lbl_1_bss_77309;
extern s8 lbl_1_bss_7730A;
#ifndef __MWERKS__
/* USA keeps these four as statics of memcard.c, so the PAL host link has no definition of them. Tentative definitions: with -fcommon the
 * linker merges the copy every fragment unit of this TU carries into one zero-initialised object (PAL only, no version guard needed) */
u8 lbl_1_bss_716C0;
s32 lbl_1_bss_718B4;
u8 lbl_1_bss_718B8;
s8 lbl_1_bss_7730A;
#endif
extern uptr lbl_1_bss_7730C;
extern s32 lbl_1_bss_77310;
extern u32 lbl_1_bss_77314;
extern s32 lbl_1_bss_77318;
extern s32 lbl_1_bss_7731C;
extern s32 lbl_1_bss_77320;
extern s32 lbl_1_bss_77324;
extern u8 lbl_1_bss_77328[12];
extern s32 lbl_1_bss_77334;
extern u8 lbl_1_bss_77338;
extern u8 lbl_1_bss_77339;
extern u32 lbl_1_bss_7733C[2];
extern s32 lbl_1_bss_77344[2][6]; /* 32-byte aligned (retail leaves 12 bytes after lbl_1_bss_77344): CARD transfers need 32-byte aligned buffers */
extern McFile lbl_1_bss_77380[2][128];
extern void * lbl_1_bss_7A380[2];
extern u64 lbl_1_bss_7A388[2];
extern u8 lbl_1_bss_7A398;
extern u8 lbl_1_bss_7A39C[2032];
extern u8 lbl_1_bss_7AB8C;
extern u32 lbl_1_bss_7AB90;
extern char lbl_1_bss_7AB94[0x20];
extern u32 lbl_1_bss_7ABB4;
extern u32 lbl_1_bss_7ABB8; /* accepted shortcut: only byte 0 is read or written; the next object starts 8 bytes on (Unknown retail object) */
extern u8 lbl_1_bss_7ABBC[8];
extern u8 lbl_1_bss_7ABC4;
extern u32 lbl_1_bss_7ABC8; /* accepted shortcut: only byte 0 is read or written; the rest of the extent to the TU end is unread (Unknown retail object) */
extern u8 lbl_1_bss_7ABCC[84];
extern u32 lbl_1_data_35AC8;
extern char lbl_1_data_35ACC[12];
extern char lbl_1_data_35AD8[8];
extern char lbl_1_data_35AE0[12];
extern char lbl_1_data_35AEC[8];
extern char lbl_1_data_35AF4[12];
extern char lbl_1_data_35B00[8];
extern char lbl_1_data_35B08[8];
extern char lbl_1_data_35B10[4];
extern char *lbl_1_data_35B14[8];
extern char lbl_1_data_35B34[20];
extern char lbl_1_data_35B48[20];
extern char *lbl_1_data_35B5C[6];
extern char lbl_1_data_35B74[20];
extern char lbl_1_data_35B88[20];
extern char *lbl_1_data_35B9C[6];
extern char lbl_1_data_35BB4[20];
extern char lbl_1_data_35BC8[20];
extern char *lbl_1_data_35BDC[6];
extern char lbl_1_data_35BF4[80];
extern char lbl_1_data_35C44[12];
extern char lbl_1_data_35C50[12];
extern char lbl_1_data_35C5C[12];
extern char lbl_1_data_35C68[12];
extern char lbl_1_data_35C74[108];
extern char lbl_1_data_35CE0[68];
extern char lbl_1_data_35D24[16];
extern char lbl_1_data_35D34[16];
extern char lbl_1_data_35D44[16];
extern char lbl_1_data_35D54[16];
extern char lbl_1_data_35D64[96];
extern char lbl_1_data_35DC4[112];
extern char lbl_1_data_35E34[12];
extern char lbl_1_data_35E40[12];
extern char lbl_1_data_35E4C[12];
extern char lbl_1_data_35E58[12];
extern char lbl_1_data_35E64[232];
extern char lbl_1_data_35F4C[88];
extern char lbl_1_data_35FA4[12];
extern char lbl_1_data_35FB0[12];
extern char lbl_1_data_35FBC[12];
extern char lbl_1_data_35FC8[12];
extern char lbl_1_data_35FD4[104];
extern char lbl_1_data_3603C[52];
extern char lbl_1_data_36070[24];
extern char lbl_1_data_36088[24];
extern char lbl_1_data_360A0[24];
extern char lbl_1_data_360B8[24];
extern char lbl_1_data_360D0[40];
extern char lbl_1_data_360F8[48];
extern char lbl_1_data_36128[24];
extern char lbl_1_data_36140[24];
extern char lbl_1_data_36158[24];
extern char lbl_1_data_36170[24];
extern char lbl_1_data_36188[40];
extern char lbl_1_data_361B0[48];
extern char lbl_1_data_361E0[24];
extern char lbl_1_data_361F8[24];
extern char lbl_1_data_36210[24];
extern char lbl_1_data_36228[24];
extern char lbl_1_data_36240[48];
extern char lbl_1_data_36270[48];
extern char lbl_1_data_362A0[28];
extern char lbl_1_data_362BC[28];
extern char lbl_1_data_362D8[28];
extern char lbl_1_data_362F4[28];
extern char lbl_1_data_36310[40];
extern char lbl_1_data_36338[52];
extern char lbl_1_data_3636C[28];
extern char lbl_1_data_36388[28];
extern char lbl_1_data_363A4[28];
extern char lbl_1_data_363C0[28];
extern char lbl_1_data_363DC[44];
extern char lbl_1_data_36408[68];
extern char lbl_1_data_3644C[32];
extern char lbl_1_data_3646C[32];
extern char lbl_1_data_3648C[32];
extern char lbl_1_data_364AC[32];
extern char lbl_1_data_364CC[68];
extern char lbl_1_data_36510[68];
extern char lbl_1_data_36554[32];
extern char lbl_1_data_36574[32];
extern char lbl_1_data_36594[32];
extern char lbl_1_data_365B4[32];
extern char lbl_1_data_365D4[68];
extern char lbl_1_data_36618[48];
extern char lbl_1_data_36648[32];
extern char lbl_1_data_36668[32];
extern char lbl_1_data_36688[32];
extern char lbl_1_data_366A8[32];
extern char lbl_1_data_366C8[48];
extern char lbl_1_data_366F8[68];
extern char lbl_1_data_3673C[32];
extern char lbl_1_data_3675C[32];
extern char lbl_1_data_3677C[32];
extern char lbl_1_data_3679C[32];
extern char lbl_1_data_367BC[68];
extern char lbl_1_data_36800[68];
extern char lbl_1_data_36844[32];
extern char lbl_1_data_36864[32];
extern char lbl_1_data_36884[32];
extern char lbl_1_data_368A4[32];
extern char lbl_1_data_368C4[68];
extern char lbl_1_data_36908[32];
extern char lbl_1_data_36928[16];
extern char lbl_1_data_36938[16];
extern char lbl_1_data_36948[16];
extern char lbl_1_data_36958[16];
extern char lbl_1_data_36968[28];
extern char lbl_1_data_36984[20];
extern char lbl_1_data_36998[16];
extern char lbl_1_data_369A8[16];
extern char lbl_1_data_369B8[16];
extern char lbl_1_data_369C8[16];
extern char lbl_1_data_369D8[16];
extern char lbl_1_data_369E8[52];
extern char lbl_1_data_36A1C[24];
extern char lbl_1_data_36A34[24];
extern char lbl_1_data_36A4C[24];
extern char lbl_1_data_36A64[24];
extern char lbl_1_data_36A7C[52];
extern char lbl_1_data_36AB0[52];
extern char lbl_1_data_36AE4[24];
extern char lbl_1_data_36AFC[24];
extern char lbl_1_data_36B14[24];
extern char lbl_1_data_36B2C[24];
extern char lbl_1_data_36B44[52];
extern char lbl_1_data_36B78[32];
extern char lbl_1_data_36B98[24];
extern char lbl_1_data_36BB0[24];
extern char lbl_1_data_36BC8[24];
extern char lbl_1_data_36BE0[24];
extern char lbl_1_data_36BF8[36];
extern char lbl_1_data_36C1C[52];
extern char lbl_1_data_36C50[28];
extern char lbl_1_data_36C6C[28];
extern char lbl_1_data_36C88[28];
extern char lbl_1_data_36CA4[28];
extern char lbl_1_data_36CC0[48];
extern char lbl_1_data_36CF0[56];
extern char lbl_1_data_36D28[28];
extern char lbl_1_data_36D44[28];
extern char lbl_1_data_36D60[28];
extern char lbl_1_data_36D7C[28];
extern char lbl_1_data_36D98[56];
extern char lbl_1_data_36DD0[64];
extern char lbl_1_data_36E10[32];
extern char lbl_1_data_36E30[32];
extern char lbl_1_data_36E50[32];
extern char lbl_1_data_36E70[32];
extern char lbl_1_data_36E90[64];
extern char lbl_1_data_36ED0[60];
extern char lbl_1_data_36F0C[32];
extern char lbl_1_data_36F2C[32];
extern char lbl_1_data_36F4C[32];
extern char lbl_1_data_36F6C[32];
extern char lbl_1_data_36F8C[64];
extern char lbl_1_data_36FCC[60];
extern char lbl_1_data_37008[32];
extern char lbl_1_data_37028[32];
extern char lbl_1_data_37048[32];
extern char lbl_1_data_37068[32];
extern char lbl_1_data_37088[68];
extern char lbl_1_data_370CC[64];
extern char lbl_1_data_3710C[32];
extern char lbl_1_data_3712C[32];
extern char lbl_1_data_3714C[32];
extern char lbl_1_data_3716C[32];
extern char lbl_1_data_3718C[60];
extern char lbl_1_data_371C8[64];
extern char lbl_1_data_37208[32];
extern char lbl_1_data_37228[32];
extern char lbl_1_data_37248[32];
extern char lbl_1_data_37268[32];
extern char lbl_1_data_37288[64];
extern char lbl_1_data_372C8[44];
extern char lbl_1_data_372F4[24];
extern char lbl_1_data_3730C[24];
extern char lbl_1_data_37324[24];
extern char lbl_1_data_3733C[24];
extern char lbl_1_data_37354[44];
extern char lbl_1_data_37380[92];
extern char lbl_1_data_373DC[24];
extern char lbl_1_data_373F4[24];
extern char lbl_1_data_3740C[24];
extern char lbl_1_data_37424[24];
extern char lbl_1_data_3743C[108];
extern char lbl_1_data_374A8[48];
extern char lbl_1_data_374D8[16];
extern char lbl_1_data_374E8[16];
extern char lbl_1_data_374F8[16];
extern char lbl_1_data_37508[16];
extern char lbl_1_data_37518[56];
extern char lbl_1_data_37550[84];
extern char lbl_1_data_375A4[20];
extern char lbl_1_data_375B8[20];
extern char lbl_1_data_375CC[20];
extern char lbl_1_data_375E0[20];
extern char lbl_1_data_375F4[72];
extern char lbl_1_data_3763C[68];
extern char lbl_1_data_37680[16];
extern char lbl_1_data_37690[16];
extern char lbl_1_data_376A0[16];
extern char lbl_1_data_376B0[16];
extern char lbl_1_data_376C0[68];
extern char lbl_1_data_37704[56];
extern char lbl_1_data_3773C[20];
extern char lbl_1_data_37750[20];
extern char lbl_1_data_37764[20];
extern char lbl_1_data_37778[20];
extern char lbl_1_data_3778C[68];
extern char lbl_1_data_377D0[56];
extern char lbl_1_data_37808[16];
extern char lbl_1_data_37818[16];
extern char lbl_1_data_37828[16];
extern char lbl_1_data_37838[16];
extern char lbl_1_data_37848[68];
extern char lbl_1_data_3788C[96];
extern char lbl_1_data_378EC[16];
extern char lbl_1_data_378FC[16];
extern char lbl_1_data_3790C[16];
extern char lbl_1_data_3791C[16];
extern char lbl_1_data_3792C[88];
extern char lbl_1_data_37984[60];
extern char lbl_1_data_379C0[16];
extern char lbl_1_data_379D0[16];
extern char lbl_1_data_379E0[16];
extern char lbl_1_data_379F0[16];
extern char lbl_1_data_37A00[88];
extern char lbl_1_data_37A58[96];
extern char lbl_1_data_37AB8[20];
extern char lbl_1_data_37ACC[20];
extern char lbl_1_data_37AE0[20];
extern char lbl_1_data_37AF4[20];
extern char lbl_1_data_37B08[108];
extern char lbl_1_data_37B74[40];
extern char lbl_1_data_37B9C[20];
extern char lbl_1_data_37BB0[20];
extern char lbl_1_data_37BC4[20];
extern char lbl_1_data_37BD8[20];
extern char lbl_1_data_37BEC[60];
extern char lbl_1_data_37C28[8];
extern char lbl_1_data_37C30[12];
extern char lbl_1_data_37C3C[12];
extern char lbl_1_data_37C48[12];
extern char lbl_1_data_37C54[12];
extern char lbl_1_data_37C60[12];
extern char lbl_1_data_37C6C[8];
extern char lbl_1_data_37C74[12];
extern char lbl_1_data_37C80[12];
extern char lbl_1_data_37C8C[12];
extern char lbl_1_data_37C98[12];
extern char lbl_1_data_37CA4[12];
extern char lbl_1_data_37CB0[4];
extern char lbl_1_data_37CB4[8];
extern char lbl_1_data_37CBC[8];
extern char lbl_1_data_37CC4[8];
extern char lbl_1_data_37CCC[8];
extern char lbl_1_data_37CD4[8];
extern char lbl_1_data_37CDC[4];
extern char lbl_1_data_37CE0[8];
extern char lbl_1_data_37CE8[8];
extern char lbl_1_data_37CF0[8];
extern char lbl_1_data_37CF8[8];
extern char lbl_1_data_37D00[8];
extern char lbl_1_data_37D08[60];
extern char lbl_1_data_37D44[20];
extern char lbl_1_data_37D58[20];
extern char lbl_1_data_37D6C[20];
extern char lbl_1_data_37D80[20];
extern char lbl_1_data_37D94[64];
extern char lbl_1_data_37DD4[400];
extern char lbl_1_data_37F64[12];
extern char lbl_1_data_37F70[12];
extern char lbl_1_data_37F7C[12];
extern char lbl_1_data_37F88[12];
extern char lbl_1_data_37F94[592];
extern char lbl_1_data_381E4[228];
extern char lbl_1_data_382C8[12];
extern char lbl_1_data_382D4[12];
extern char lbl_1_data_382E0[12];
extern char lbl_1_data_382EC[12];
extern char lbl_1_data_382F8[348];
extern char lbl_1_data_38454[400];
extern char lbl_1_data_385E4[16];
extern char lbl_1_data_385F4[16];
extern char lbl_1_data_38604[16];
extern char lbl_1_data_38614[16];
extern char lbl_1_data_38624[592];
extern char lbl_1_data_38874[228];
extern char lbl_1_data_38958[20];
extern char lbl_1_data_3896C[20];
extern char lbl_1_data_38980[20];
extern char lbl_1_data_38994[20];
extern char lbl_1_data_389A8[348];
extern char lbl_1_data_38B04[84];
extern char lbl_1_data_38B58[20];
extern char lbl_1_data_38B6C[20];
extern char lbl_1_data_38B80[20];
extern char lbl_1_data_38B94[20];
extern char lbl_1_data_38BA8[96];
extern char lbl_1_data_38C08[40];
extern char lbl_1_data_38C30[24];
extern char lbl_1_data_38C48[24];
extern char lbl_1_data_38C60[24];
extern char lbl_1_data_38C78[24];
extern char lbl_1_data_38C90[60];
extern char lbl_1_data_38CCC[52];
extern char lbl_1_data_38D00[16];
extern char lbl_1_data_38D10[16];
extern char lbl_1_data_38D20[16];
extern char lbl_1_data_38D30[16];
extern char lbl_1_data_38D40[64];
extern char lbl_1_data_38D80[24];
extern char lbl_1_data_38D98[20];
extern char lbl_1_data_38DAC[20];
extern char lbl_1_data_38DC0[20];
extern char lbl_1_data_38DD4[20];
extern char lbl_1_data_38DE8[28];
extern char lbl_1_data_38E04[8];
extern char lbl_1_data_38E0C[12];
extern char lbl_1_data_38E18[12];
extern char lbl_1_data_38E24[12];
extern char lbl_1_data_38E30[12];
extern char lbl_1_data_38E3C[12];
extern char lbl_1_data_38E48[56];
extern char lbl_1_data_38E80[16];
extern char lbl_1_data_38E90[16];
extern char lbl_1_data_38EA0[16];
extern char lbl_1_data_38EB0[16];
extern char lbl_1_data_38EC0[68];
extern char lbl_1_data_38F04[44];
extern char lbl_1_data_38F30[16];
extern char lbl_1_data_38F40[16];
extern char lbl_1_data_38F50[16];
extern char lbl_1_data_38F60[16];
extern char lbl_1_data_38F70[56];
extern char lbl_1_data_38FA8[64];
extern char lbl_1_data_38FE8[16];
extern char lbl_1_data_38FF8[16];
extern char lbl_1_data_39008[16];
extern char lbl_1_data_39018[16];
extern char lbl_1_data_39028[68];
extern char lbl_1_data_3906C[88];
extern char lbl_1_data_390C4[16];
extern char lbl_1_data_390D4[16];
extern char lbl_1_data_390E4[16];
extern char lbl_1_data_390F4[16];
extern char lbl_1_data_39104[68];
extern char lbl_1_data_39148[72];
extern char lbl_1_data_39190[12];
extern char lbl_1_data_3919C[12];
extern char lbl_1_data_391A8[12];
extern char lbl_1_data_391B4[12];
extern char lbl_1_data_391C0[84];
extern char lbl_1_data_39214[52];
extern char lbl_1_data_39248[12];
extern char lbl_1_data_39254[12];
extern char lbl_1_data_39260[12];
extern char lbl_1_data_3926C[12];
extern char lbl_1_data_39278[52];
extern char lbl_1_data_392AC[56];
extern char lbl_1_data_392E4[12];
extern char lbl_1_data_392F0[12];
extern char lbl_1_data_392FC[12];
extern char lbl_1_data_39308[12];
extern char lbl_1_data_39314[52];
extern char lbl_1_data_39348[52];
extern char lbl_1_data_3937C[12];
extern char lbl_1_data_39388[12];
extern char lbl_1_data_39394[12];
extern char lbl_1_data_393A0[12];
extern char lbl_1_data_393AC[52];
extern char lbl_1_data_393E0[56];
extern char lbl_1_data_39418[12];
extern char lbl_1_data_39424[12];
extern char lbl_1_data_39430[12];
extern char lbl_1_data_3943C[12];
extern char lbl_1_data_39448[52];
extern char lbl_1_data_3947C[60];
extern char lbl_1_data_394B8[16];
extern char lbl_1_data_394C8[16];
extern char lbl_1_data_394D8[16];
extern char lbl_1_data_394E8[16];
extern char lbl_1_data_394F8[40];
extern char lbl_1_data_39520[48];
extern char lbl_1_data_39550[20];
extern char lbl_1_data_39564[20];
extern char lbl_1_data_39578[20];
extern char lbl_1_data_3958C[20];
extern char lbl_1_data_395A0[60];
extern char lbl_1_data_395DC[60];
extern char lbl_1_data_39618[16];
extern char lbl_1_data_39628[16];
extern char lbl_1_data_39638[16];
extern char lbl_1_data_39648[16];
extern char lbl_1_data_39658[60];
extern char lbl_1_data_39694[40];
extern char lbl_1_data_396BC[16];
extern char lbl_1_data_396CC[16];
extern char lbl_1_data_396DC[16];
extern char lbl_1_data_396EC[16];
extern char lbl_1_data_396FC[68];
extern char lbl_1_data_39740[64];
extern char lbl_1_data_39780[16];
extern char lbl_1_data_39790[16];
extern char lbl_1_data_397A0[16];
extern char lbl_1_data_397B0[16];
extern char lbl_1_data_397C0[64];
extern char lbl_1_data_39800[56];
extern char lbl_1_data_39838[16];
extern char lbl_1_data_39848[16];
extern char lbl_1_data_39858[16];
extern char lbl_1_data_39868[16];
extern char lbl_1_data_39878[40];
extern char lbl_1_data_398A0[16];
extern char lbl_1_data_398B0[16];
extern char lbl_1_data_398C0[16];
extern char lbl_1_data_398D0[16];
extern char lbl_1_data_398E0[16];
extern char lbl_1_data_398F0[16];
extern char lbl_1_data_39900[12];
extern char lbl_1_data_3990C[16];
extern char lbl_1_data_3991C[16];
extern char lbl_1_data_3992C[16];
extern char lbl_1_data_3993C[16];
extern char lbl_1_data_3994C[12];
extern char lbl_1_data_39958[16];
extern char lbl_1_data_39968[16];
extern char lbl_1_data_39978[16];
extern char lbl_1_data_39988[16];
extern char lbl_1_data_39998[16];
extern char lbl_1_data_399A8[16];
extern char lbl_1_data_399B8[16];
extern char lbl_1_data_399C8[16];
extern char lbl_1_data_399D8[16];
extern char lbl_1_data_399E8[16];
extern char lbl_1_data_399F8[16];
extern char lbl_1_data_39A08[16];
extern char lbl_1_data_39A18[84];
extern char lbl_1_data_39A6C[12];
extern char lbl_1_data_39A78[12];
extern char lbl_1_data_39A84[12];
extern char lbl_1_data_39A90[12];
extern char lbl_1_data_39A9C[104];
extern char lbl_1_data_39B04[84];
extern char lbl_1_data_39B58[12];
extern char lbl_1_data_39B64[12];
extern char lbl_1_data_39B70[12];
extern char lbl_1_data_39B7C[12];
extern char lbl_1_data_39B88[104];
extern char lbl_1_data_39BF0[44];
extern char lbl_1_data_39C1C[16];
extern char lbl_1_data_39C2C[16];
extern char lbl_1_data_39C3C[16];
extern char lbl_1_data_39C4C[16];
extern char lbl_1_data_39C5C[44];
extern char lbl_1_data_39C88[48];
extern char lbl_1_data_39CB8[16];
extern char lbl_1_data_39CC8[16];
extern char lbl_1_data_39CD8[16];
extern char lbl_1_data_39CE8[16];
extern char lbl_1_data_39CF8[52];
extern char lbl_1_data_39D2C[152];
extern char lbl_1_data_39DC4[24];
extern char lbl_1_data_39DDC[24];
extern char lbl_1_data_39DF4[24];
extern char lbl_1_data_39E0C[24];
extern char lbl_1_data_39E24[140];
extern char lbl_1_data_39EB0[68];
extern char lbl_1_data_39EF4[24];
extern char lbl_1_data_39F0C[24];
extern char lbl_1_data_39F24[24];
extern char lbl_1_data_39F3C[24];
extern char lbl_1_data_39F54[80];
extern char lbl_1_data_39FA4[116];
extern char lbl_1_data_3A018[4];
extern char lbl_1_data_3A01C[4];
extern char lbl_1_data_3A020[4];
extern char lbl_1_data_3A024[4];
extern char lbl_1_data_3A028[188];
extern char lbl_1_data_3A0E4[120];
extern char lbl_1_data_3A15C[4];
extern char lbl_1_data_3A160[4];
extern char lbl_1_data_3A164[4];
extern char lbl_1_data_3A168[4];
extern char lbl_1_data_3A16C[92];
extern char lbl_1_data_3A1C8[8];
extern char lbl_1_data_3A1D0[12];
extern char lbl_1_data_3A1DC[12];
extern char lbl_1_data_3A1E8[12];
extern char lbl_1_data_3A1F4[12];
extern char lbl_1_data_3A200[8];
extern char lbl_1_data_3A208[8];
extern char lbl_1_data_3A210[12];
extern char lbl_1_data_3A21C[12];
extern char lbl_1_data_3A228[12];
extern char lbl_1_data_3A234[12];
extern char lbl_1_data_3A240[8];
extern char lbl_1_data_3A248[8];
extern char lbl_1_data_3A250[12];
extern char lbl_1_data_3A25C[12];
extern char lbl_1_data_3A268[12];
extern char lbl_1_data_3A274[12];
extern char lbl_1_data_3A280[12];
extern char lbl_1_data_3A28C[8];
extern char lbl_1_data_3A294[12];
extern char lbl_1_data_3A2A0[12];
extern char lbl_1_data_3A2AC[12];
extern char lbl_1_data_3A2B8[12];
extern char lbl_1_data_3A2C4[12];
extern char lbl_1_data_3A2D0[8];
extern char lbl_1_data_3A2D8[12];
extern char lbl_1_data_3A2E4[12];
extern char lbl_1_data_3A2F0[12];
extern char lbl_1_data_3A2FC[12];
extern char lbl_1_data_3A308[12];
extern char lbl_1_data_3A314[8];
extern char lbl_1_data_3A31C[12];
extern char lbl_1_data_3A328[12];
extern char lbl_1_data_3A334[12];
extern char lbl_1_data_3A340[12];
extern char lbl_1_data_3A34C[12];
extern char lbl_1_data_3A358[8];
extern char lbl_1_data_3A360[12];
extern char lbl_1_data_3A36C[12];
extern char lbl_1_data_3A378[12];
extern char lbl_1_data_3A384[12];
extern char lbl_1_data_3A390[12];
extern char lbl_1_data_3A39C[8];
extern char lbl_1_data_3A3A4[12];
extern char lbl_1_data_3A3B0[12];
extern char lbl_1_data_3A3BC[12];
extern char lbl_1_data_3A3C8[12];
extern char lbl_1_data_3A3D4[8];
extern char lbl_1_data_3A3DC[324];
extern char lbl_1_data_3A520[4];
extern char lbl_1_data_3A524[4];
extern char lbl_1_data_3A528[4];
extern char lbl_1_data_3A52C[4];
extern char lbl_1_data_3A530[368];
extern char lbl_1_data_3A6A0[68];
extern char lbl_1_data_3A6E4[4];
extern char lbl_1_data_3A6E8[4];
extern char lbl_1_data_3A6EC[4];
extern char lbl_1_data_3A6F0[4];
extern char lbl_1_data_3A6F4[68];
extern char lbl_1_data_3A738[68];
extern char lbl_1_data_3A77C[4];
extern char lbl_1_data_3A780[4];
extern char lbl_1_data_3A784[4];
extern char lbl_1_data_3A788[4];
extern char lbl_1_data_3A78C[72];
extern char lbl_1_data_3A7D4[56];
extern char lbl_1_data_3A80C[4];
extern char lbl_1_data_3A810[4];
extern char lbl_1_data_3A814[4];
extern char lbl_1_data_3A818[4];
extern char lbl_1_data_3A81C[88];
extern char lbl_1_data_3A874[8];
extern char lbl_1_data_3A87C[4];
extern char lbl_1_data_3A880[4];
extern char lbl_1_data_3A884[4];
extern char lbl_1_data_3A888[4];
extern char lbl_1_data_3A88C[8];
extern char lbl_1_data_3A894[8];
extern char lbl_1_data_3A89C[4];
extern char lbl_1_data_3A8A0[4];
extern char lbl_1_data_3A8A4[4];
extern char lbl_1_data_3A8A8[4];
extern char lbl_1_data_3A8AC[8];
extern char lbl_1_data_3A8B4[8];
extern char lbl_1_data_3A8BC[4];
extern char lbl_1_data_3A8C0[4];
extern char lbl_1_data_3A8C4[4];
extern char lbl_1_data_3A8C8[4];
extern char lbl_1_data_3A8CC[8];
extern char lbl_1_data_3A8D4[8];
extern char lbl_1_data_3A8DC[4];
extern char lbl_1_data_3A8E0[4];
extern char lbl_1_data_3A8E4[4];
extern char lbl_1_data_3A8E8[4];
extern char lbl_1_data_3A8EC[8];
extern char lbl_1_data_3A8F4[52];
extern char lbl_1_data_3A928[4];
extern char lbl_1_data_3A92C[4];
extern char lbl_1_data_3A930[4];
extern char lbl_1_data_3A934[4];
extern char lbl_1_data_3A938[84];
extern char lbl_1_data_3A98C[84];
extern char lbl_1_data_3A9E0[4];
extern char lbl_1_data_3A9E4[4];
extern char lbl_1_data_3A9E8[4];
extern char lbl_1_data_3A9EC[4];
extern char lbl_1_data_3A9F0[76];
extern char lbl_1_data_3AA3C[8];
extern char lbl_1_data_3AA44[4];
extern char lbl_1_data_3AA48[4];
extern char lbl_1_data_3AA4C[4];
extern char lbl_1_data_3AA50[4];
extern char lbl_1_data_3AA54[12];
extern char lbl_1_data_3AA60[64];
extern char lbl_1_data_3AAA0[20];
extern char lbl_1_data_3AAB4[20];
extern char lbl_1_data_3AAC8[20];
extern char lbl_1_data_3AADC[20];
extern char lbl_1_data_3AAF0[220];
extern char lbl_1_data_3ABCC[124];
extern char lbl_1_data_3AC48[16];
extern char lbl_1_data_3AC58[16];
extern char lbl_1_data_3AC68[16];
extern char lbl_1_data_3AC78[16];
extern char lbl_1_data_3AC88[224];
extern char lbl_1_data_3AD68[112];
extern char lbl_1_data_3ADD8[20];
extern char lbl_1_data_3ADEC[20];
extern char lbl_1_data_3AE00[20];
extern char lbl_1_data_3AE14[20];
extern u8 lbl_1_data_3AE28[4];
extern char lbl_1_data_3AE2C[168];
extern char lbl_1_data_3AED4[16];
extern char lbl_1_data_3AEE4[16];
extern char lbl_1_data_3AEF4[16];
extern char lbl_1_data_3AF04[16];
extern u8 lbl_1_data_3AF14[4];
extern char lbl_1_data_3AF18[168];
extern char lbl_1_data_3AFC0[16];
extern char lbl_1_data_3AFD0[16];
extern char lbl_1_data_3AFE0[16];
extern char lbl_1_data_3AFF0[16];
extern char lbl_1_data_3B000[184];
extern char lbl_1_data_3B0B8[40];
extern char lbl_1_data_3B0E0[16];
extern char lbl_1_data_3B0F0[16];
extern char lbl_1_data_3B100[16];
extern char lbl_1_data_3B110[16];
extern char lbl_1_data_3B120[48];
extern char lbl_1_data_3B150[72];
extern char lbl_1_data_3B198[16];
extern char lbl_1_data_3B1A8[16];
extern char lbl_1_data_3B1B8[16];
extern char lbl_1_data_3B1C8[16];
extern char lbl_1_data_3B1D8[104];
extern char lbl_1_data_3B240[56];
extern char lbl_1_data_3B278[16];
extern char lbl_1_data_3B288[16];
extern char lbl_1_data_3B298[16];
extern char lbl_1_data_3B2A8[16];
extern char lbl_1_data_3B2B8[72];
extern char lbl_1_data_3B300[44];
extern char lbl_1_data_3B32C[20];
extern char lbl_1_data_3B340[20];
extern char lbl_1_data_3B354[20];
extern char lbl_1_data_3B368[20];
extern char lbl_1_data_3B37C[48];
extern char lbl_1_data_3B3AC[20];
extern char lbl_1_data_3B3C0[16];
extern char lbl_1_data_3B3D0[16];
extern char lbl_1_data_3B3E0[16];
extern char lbl_1_data_3B3F0[16];
extern char lbl_1_data_3B400[12];
extern char lbl_1_data_3B40C[20];
extern char lbl_1_data_3B420[20];
extern char lbl_1_data_3B434[20];
extern char lbl_1_data_3B448[20];
extern char lbl_1_data_3B45C[20];
extern char lbl_1_data_3B470[32];
extern char lbl_1_data_3B490[28];
extern char lbl_1_data_3B4AC[20];
extern char lbl_1_data_3B4C0[20];
extern char lbl_1_data_3B4D4[20];
extern char lbl_1_data_3B4E8[20];
extern char lbl_1_data_3B4FC[36];
extern char lbl_1_data_3B520[32];
extern char lbl_1_data_3B540[16];
extern char lbl_1_data_3B550[16];
extern char lbl_1_data_3B560[16];
extern char lbl_1_data_3B570[16];
extern char lbl_1_data_3B580[20];
extern char lbl_1_data_3B594[52];
extern char lbl_1_data_3B5C8[20];
extern char lbl_1_data_3B5DC[20];
extern char lbl_1_data_3B5F0[20];
extern char lbl_1_data_3B604[20];
extern char lbl_1_data_3B618[36];
extern char lbl_1_data_3B63C[16];
extern char lbl_1_data_3B64C[16];
extern char lbl_1_data_3B65C[16];
extern char lbl_1_data_3B66C[16];
extern char lbl_1_data_3B67C[16];
extern char lbl_1_data_3B68C[16];
extern char lbl_1_data_3B69C[44];
extern char lbl_1_data_3B6C8[20];
extern char lbl_1_data_3B6DC[20];
extern char lbl_1_data_3B6F0[20];
extern char lbl_1_data_3B704[20];
extern char lbl_1_data_3B718[52];
extern char *lbl_1_data_3B74C[113][6];
extern s32 lbl_1_data_3C1E4;
extern char lbl_1_data_3C1E8[16];
extern char lbl_1_data_3C1F8[20];
extern char lbl_1_data_3C20C[16];
extern char lbl_1_data_3C21C[16];
extern char lbl_1_data_3C22C[24];
extern char lbl_1_data_3C244[16];
extern char lbl_1_data_3C254[16];
extern char *lbl_1_data_3C264[8];
extern char lbl_1_data_3C284[12];
extern char lbl_1_data_3C290[16];
extern char lbl_1_data_3C2A0[20];
extern char lbl_1_data_3C2B4[16];
extern char lbl_1_data_3C2C4[16];
extern char lbl_1_data_3C2D4[20];
extern char lbl_1_data_3C2E8[16];
extern char lbl_1_data_3C2F8[20];
extern char lbl_1_data_3C30C[20];
extern char lbl_1_data_3C320[20];
extern char lbl_1_data_3C334[20];
extern char lbl_1_data_3C348[24];
extern char lbl_1_data_3C360[20];
extern char lbl_1_data_3C374[20];
extern char lbl_1_data_3C388[16];
extern char lbl_1_data_3C398[16];
extern char lbl_1_data_3C3A8[16];
extern char lbl_1_data_3C3B8[20];
extern char lbl_1_data_3C3CC[16];
extern char lbl_1_data_3C3DC[24];
extern char lbl_1_data_3C3F4[16];
extern char lbl_1_data_3C404[20];
extern char lbl_1_data_3C418[20];
extern char lbl_1_data_3C42C[20];
extern char lbl_1_data_3C440[16];
extern char lbl_1_data_3C450[16];
extern char lbl_1_data_3C460[16];
extern char lbl_1_data_3C470[20];
extern char lbl_1_data_3C484[20];
extern char lbl_1_data_3C498[20];
extern char lbl_1_data_3C4AC[20];
extern char lbl_1_data_3C4C0[24];
extern char lbl_1_data_3C4D8[28];
extern char lbl_1_data_3C4F4[24];
extern char lbl_1_data_3C50C[20];
extern char lbl_1_data_3C520[24];
extern char lbl_1_data_3C538[24];
extern char lbl_1_data_3C550[24];
extern char lbl_1_data_3C568[16];
extern char lbl_1_data_3C578[20];
extern char *lbl_1_data_3C58C[41];
extern void *lbl_1_data_3C630[8];
extern void *lbl_1_data_3C670[41];
extern void *lbl_1_data_3C714[41]; /* lbl_1_data_3C8E0..3CB50: jump table (compiler-generated) */
/* lbl_1_data_3CB68..3CC04: jump table (compiler-generated) */
/* lbl_1_data_3CC0C..3CDE0: jump table (compiler-generated) */
/* lbl_1_data_3CEF4..3CF18: jump table (compiler-generated) */

#define lbl_1_bss_71808 (*(s32 *)&lbl_1_bss_71808)
#define lbl_1_bss_718B2 (*(u8 *)&lbl_1_bss_718B2)
#define lbl_1_bss_718C0 (*(void * *)&lbl_1_bss_718C0)
#define lbl_1_bss_718E0 (*(u8 *)&lbl_1_bss_718E0)
void fn_1_AA590(void);
#undef lbl_1_bss_71808
#undef lbl_1_bss_718B2
#undef lbl_1_bss_718C0
#undef lbl_1_bss_718E0
#undef lbl_1_data_3C1E4
#define lbl_1_bss_716C0 (*(u8 *)&lbl_1_bss_716C0)
#define lbl_1_bss_718B2 (*(u8 *)&lbl_1_bss_718B2)
#define lbl_1_bss_772C8 (*(char (*)[0x20])&lbl_1_bss_772C8)
#define lbl_1_data_3C630 (*(u32 (*)[1])&lbl_1_data_3C630)
void fn_1_AA6D8(u8 kind, u8 slot, MemcardRequest *param);
#undef lbl_1_bss_716C0
#undef lbl_1_bss_718B2
#undef lbl_1_bss_772C8
#undef lbl_1_data_3C630
#define lbl_1_bss_718B2 (*(u8 *)&lbl_1_bss_718B2)
inline int fn_1_AAB98_confirm(void);
inline void fn_1_AAB98_setTone(fn_1_AAB98_Entry *e);
inline int fn_1_AAB98_tick(fn_1_AAB98_Entry *e);
inline void fn_1_AAB98_clear(fn_1_AAB98_Entry *e);
inline void fn_1_AAB98_commit(void);
void fn_1_AAB98(void);
extern char lbl_1_data_3C7CC[12];
extern char lbl_1_data_3C7D8[12];
extern char lbl_1_data_3C7E4[8];
extern char lbl_1_data_3C7EC[12];
extern char lbl_1_data_3C7F8[24];
extern char lbl_1_data_3C810[24];
void fn_1_AAEB0(fn_1_AAB98_Entry *arg0);
void fn_1_AAF18(void);
void fn_1_AAF1C(fn_1_AAB98_Entry *obj);
void fn_1_AB434(void);
void fn_1_AB438(fn_1_AAB98_Entry *data);
void fn_1_AB458(void);
void fn_1_AB45C(int index);
#undef lbl_1_bss_718B2
void fn_1_AB478(fn_1_AAB98_Entry *obj);
void fn_1_AB4F4(fn_1_AAB98_Entry *arg);
void fn_1_AB598(fn_1_AAB98_Entry *arg);
void fn_1_AB5CC(fn_1_AAB98_Entry *arg);
void fn_1_AB61C(fn_1_AAB98_Entry *arg);
#define DATA_A9011300 0xA9011300
#define DATA_A9011100 0xA9011100
void fn_1_AB64C(fn_1_AAB98_Entry *arg);
void fn_1_AB75C(fn_1_AAB98_Entry *arg);
void fn_1_AB7C4(fn_1_AAB98_Entry *arg);
void fn_1_AB870(fn_1_AAB98_Entry *arg);
void fn_1_AB880(fn_1_AAB98_Entry *arg);
void fn_1_AB8D8(fn_1_AAB98_Entry *arg);
void fn_1_AB93C(fn_1_AAB98_Entry *arg);
void fn_1_AB98C(fn_1_AAB98_Entry *arg);
void fn_1_AB99C(fn_1_AAB98_Entry *arg);
void fn_1_ABA14(fn_1_AAB98_Entry *arg);
void fn_1_ABA24(fn_1_AAB98_Entry *arg);
void fn_1_ABA9C(fn_1_AAB98_Entry *arg);
void fn_1_ABAAC(fn_1_AAB98_Entry *arg);
void fn_1_ABB24(fn_1_AAB98_Entry *arg);
#undef DATA_A9011300
#undef DATA_A9011100
void fn_1_ABB4C(fn_1_AAB98_Entry *arg);
void fn_1_ABC5C(fn_1_AAB98_Entry *arg);
void fn_1_ABC98(fn_1_AAB98_Entry *arg);
void fn_1_ABCE8(fn_1_AAB98_Entry *arg);
void fn_1_ABD58(fn_1_AAB98_Entry *arg);
void fn_1_ABDA8(fn_1_AAB98_Entry *arg);
void fn_1_ABDB8(fn_1_AAB98_Entry *arg);
void fn_1_ABE14(fn_1_AAB98_Entry *arg);
void fn_1_ABE88(fn_1_AAB98_Entry *arg0);
void fn_1_ABF44(fn_1_AAB98_Entry *arg);
void fn_1_AC000(fn_1_AAB98_Entry *target);
void fn_1_AC12C(fn_1_AAB98_Entry *request);
#define lbl_1_bss_716C0 (*(u8 *)&lbl_1_bss_716C0)
void fn_1_AC188(fn_1_AAB98_Entry *target);
void fn_1_AC294(fn_1_AAB98_Entry *target);
void fn_1_AC2D8(fn_1_AAB98_Entry *target);
void fn_1_AC328(fn_1_AAB98_Entry *target);
void fn_1_AC38C(fn_1_AAB98_Entry *target);
void fn_1_AC3DC(fn_1_AAB98_Entry *target);
void fn_1_AC464(fn_1_AAB98_Entry *target);
void fn_1_AC4B4(fn_1_AAB98_Entry *target);
void fn_1_AC4C4(fn_1_AAB98_Entry *target);
void fn_1_AC53C(fn_1_AAB98_Entry *arg0);
void fn_1_AC6A4(void);
void fn_1_AC6A8(fn_1_AAB98_Entry *data);
void fn_1_AC6C8(void);
void fn_1_AC6CC(fn_1_AAB98_Entry *self);
void fn_1_AC6DC(void);
void fn_1_AC6E0(fn_1_AAB98_Entry *r3);
void fn_1_AC700(void);
void fn_1_AC704(fn_1_AAB98_Entry *r3);
void fn_1_AC74C(fn_1_AAB98_Entry *r3);
void fn_1_AC79C(fn_1_AAB98_Entry *arg0);
void fn_1_AC904(void);
void fn_1_AC908(fn_1_AAB98_Entry *state);
void fn_1_AC928(void);
uptr fn_1_AC92C(fn_1_AAB98_Entry *arg0);
void fn_1_AC960(fn_1_AAB98_Entry *obj);
#undef lbl_1_bss_716C0
#define lbl_1_bss_716C0 (*(u8 *)&lbl_1_bss_716C0)
void fn_1_ACA00(fn_1_AAB98_Entry *self);
void fn_1_ACA1C(fn_1_AAB98_Entry *state);
void fn_1_ACA78(fn_1_AAB98_Entry *arg0);
void fn_1_ACD00(void);
#undef lbl_1_bss_716C0
#define lbl_1_bss_716C0 (*(u8 *)&lbl_1_bss_716C0)
void fn_1_ACD04(fn_1_AAB98_Entry *obj);
void fn_1_ACE7C(void);
void fn_1_ACE80(fn_1_AAB98_Entry *obj);
void fn_1_ACEBC(fn_1_AAB98_Entry *obj);
void fn_1_ACF0C(fn_1_AAB98_Entry *obj);
void fn_1_ACF2C(void);
void fn_1_ACF30(fn_1_AAB98_Entry *obj);
void fn_1_AD098(void);
void fn_1_AD09C(void);
#undef lbl_1_bss_716C0
void fn_1_AD0A0(fn_1_AAB98_Entry *arg0);
void fn_1_AD140(const u8 *status_byte);
void fn_1_AD164(void);
void fn_1_AD168(fn_1_AAB98_Entry *obj);
void fn_1_AD1AC(fn_1_AAB98_Entry *object);
void fn_1_AD1E4(MemcardRequest *state, fn_1_AAB98_Entry *object);
#define lbl_1_bss_718B4 (*(u32 *)&lbl_1_bss_718B4)
#define lbl_1_bss_718E0 (*(GhostRegs *)&lbl_1_bss_718E0)
#define lbl_1_bss_772C8 (*(u8 *)&lbl_1_bss_772C8)
#define lbl_1_bss_7730A (*(u8 *)&lbl_1_bss_7730A)
#ifdef __MWERKS__
#define lbl_1_bss_960 (*(s16 *)&lbl_1_bss_960)
#endif
#define lbl_1_bss_9F8 (*(CardSlotInfo *)&lbl_1_bss_9F8)
void fn_1_AD264(CardTask *a);
#ifdef __MWERKS__
#undef lbl_1_bss_960
#endif
#undef lbl_1_bss_9F8
#undef lbl_1_bss_718B4
#undef lbl_1_bss_718E0
#undef lbl_1_bss_772C8
#undef lbl_1_bss_7730A
void memcard_restore_backup(MemcardCard *card);
void fn_1_AEC34(MemcardRequest *request, fn_1_AAB98_Entry *operation);
#define lbl_1_bss_9F8 (*(MemcardDvdState *)&lbl_1_bss_9F8)
void fn_1_AECCC(MemcardObj *arg0, u32 unused);
void fn_1_B03A8(MemcardRequest *arg0, fn_1_AAB98_Entry *arg1);
#ifdef __MWERKS__
#define B03CC_WORK(state) ((B03CC_Work *)*(void **)((u8 *)(state) + 0x24))
#else
#define B03CC_WORK(state) ((state)->unk_24)
#endif
void fn_1_B03CC(B03CC_State *arg0);
#undef B03CC_WORK
#undef lbl_1_bss_9F8
void fn_1_B1710(MemcardRequest *unused, fn_1_AAB98_Entry *ptr);
#define lbl_1_rodata_4AE0 (*(const MemcardKind (*)[6])&lbl_1_rodata_4AE0)
inline void reset_context(fn_1_AAB98_Entry *p);
extern char lbl_1_data_3CB50[4];
void fn_1_B171C(void *arg0);
inline u32 parseHex(u8 *s, int n);
void fn_1_B22AC(fn_1_AAB98_Entry *ctx, s32 kind);
void fn_1_B2770(MemcardRequest *unused, fn_1_AAB98_Entry *ptr);
void fn_1_B277C(fn_1_AAB98_Entry *ctx);
#undef lbl_1_rodata_4AE0
void fn_1_B38F4(MemcardRequest *unused, fn_1_AAB98_Entry *ptr);
#ifdef __MWERKS__
#else
#endif
void fn_1_B40B4(MemcardRequest *unused, fn_1_AAB98_Entry *ptr);
void fn_1_B40C0(fn_1_AAB98_Entry *arg0);
#define lbl_1_bss_716C0 (*(u8 *)&lbl_1_bss_716C0)
#define lbl_1_bss_718B2 (*(u8 *)&lbl_1_bss_718B2)
#define lbl_1_bss_772C8 (*(u8 *)&lbl_1_bss_772C8)
#define lbl_1_bss_D58 ((u8 *)&lbl_1_bss_D58)
inline s32 fn_1_B4AC0_cardReady(s32 chan);
void fn_1_B4AC0(void);
#undef lbl_1_bss_D58
#undef lbl_1_bss_716C0
#undef lbl_1_bss_718B2
#undef lbl_1_bss_772C8
void fn_1_B5258(char *destination, void *unused, const char *source, const char *suffix);
#define lbl_1_bss_718B2 (*(u8 *)&lbl_1_bss_718B2)
typedef const char *MsgRow[6]; /* fzgx-allow: S2 pool primer sink */
#undef lbl_1_bss_718B2
typedef const char *MsgRow[6]; /* fzgx-allow: S2 pool primer sink */
typedef const char *MsgRow[6]; /* fzgx-allow: S2 pool primer sink */
void fn_1_B5F00(B5F00Source *source, B5F00Dest *dest);
#define lbl_1_bss_77314 (*(u8 *)&lbl_1_bss_77314)
#define lbl_1_rodata_26F8 (*(FontDrawPacket *)&lbl_1_rodata_26F8)
typedef const char *MsgRow[6]; /* fzgx-allow: S2 pool primer sink */
#define CLAMP(x, lo, hi) ((x) < (lo) ? (lo) : ((x) > (hi) ? (hi) : (x)))
#undef lbl_1_rodata_26F8
#undef CLAMP
#undef lbl_1_bss_77314
#define lbl_1_bss_718B2 (*(u8 *)&lbl_1_bss_718B2)
#define lbl_1_bss_718B4 (*(u32 *)&lbl_1_bss_718B4)
#define lbl_1_bss_77328 (*(s32 *)&lbl_1_bss_77328)
typedef char *StrRow_1_B6B28[6]; /* fzgx-allow: A1 absolute retail data address */
inline Color tint_color(u32 rgb);
#define draw_tint(rgb, scale) do { Color tint; *(u32 *)&tint = (rgb); tint.a = 0xff; fn_1_4D274(tint, (scale)); } while (0)
#define SLOT_TEXT_A (((CardSlotStrings_1_B6B28 *)((char **)lbl_1_data_3B74C + lbl_801A66B4))->slot_a)
#define SLOT_TEXT_B (((CardSlotStrings_1_B6B28 *)((char **)lbl_1_data_3B74C + lbl_801A66B4))->slot_b)
inline Color card_tint_4(u32 rgb);
#define draw_tint_4(rgb, scale) fn_1_4D274(card_tint_4(rgb), scale)
inline Color card_tint_3(u32 rgb);
#define draw_tint_3(rgb, scale) fn_1_4D274(card_tint_3(rgb), scale)
inline Color card_tint_2(u32 rgb);
#define draw_tint_2(rgb, scale) fn_1_4D274(card_tint_2(rgb), scale)
inline Color card_tint_1(u32 rgb);
#define draw_tint_1(rgb, scale) fn_1_4D274(card_tint_1(rgb), scale)
inline const char *card_slot_a(void);
inline const char *card_slot_b(void);
#undef SLOT_TEXT_A
#undef SLOT_TEXT_B
#define SLOT_TEXT_A card_slot_a()
#define SLOT_TEXT_B card_slot_b()
#undef draw_tint
#define draw_tint(rgb, scale) fn_1_4D274(tint_color(rgb), scale)
inline Color tint_level4(Color c);
inline Color tint_level3(Color rgb);
inline Color tint_level2(Color rgb);
inline Color tint_level1(Color rgb);
#undef draw_tint_1
#undef draw_tint_2
#undef draw_tint_3
#undef draw_tint_4
#define draw_tint_1(rgb, scale) fn_1_4D274(tint_level1(rgb), scale)
#define draw_tint_2(rgb, scale) fn_1_4D274(tint_level2(rgb), scale)
#define draw_tint_3(rgb, scale) fn_1_4D274(tint_level3(rgb), scale)
#define draw_tint_4(rgb, scale) fn_1_4D274(tint_level4(rgb), scale)
u8 fn_1_B7C00(void);
u32 fn_1_B7C5C(void);
#undef lbl_1_bss_718B2
#undef lbl_1_bss_718B4
#undef lbl_1_bss_77328
s32 fn_1_B7C6C(u32 arg0);
#define lbl_1_bss_7730A (*(u8 *)&lbl_1_bss_7730A)
u8 fn_1_B7CD4(void);
void fn_1_B7CE4(s32 arg0, char *arg1);
extern u8 lbl_1_data_3CE68[4];
void fn_1_B7E14(void *memory_card_state);
int fn_1_B7E48(void);
int fn_1_B7E98(int index);
int fn_1_B7EC4(int index);
#undef lbl_1_bss_7730A
#define lbl_1_bss_718B9 (*(u8 (*)[1])&lbl_1_bss_718B9)
s32 fn_1_B7EF8(void);
#undef lbl_1_bss_718B9
#define lbl_1_bss_718B4 (*(u32 *)&lbl_1_bss_718B4)
#define lbl_1_bss_718C0 (*(Obj_1_bss_718C0 *)&lbl_1_bss_718C0)
#define lbl_1_bss_7730A (*(u8 *)&lbl_1_bss_7730A)
u32 fn_1_B7F08(void);
void fn_1_B7F24(void);
int fn_1_B7F58(s64 *time);
u32 fn_1_B7FC8(void);
void fn_1_B7FDC(u8 unused);
int fn_1_B800C(s32 index);
void fn_1_B80F0(s32 index);
#undef lbl_1_bss_718B4
#undef lbl_1_bss_718C0
#undef lbl_1_bss_7730A
inline s32 wait_card(s32 card, void *work, CARDFileInfo *info);
inline s32 wait_write(CARDFileInfo *info);
u32 fn_1_B8170(s32 card);
inline s32 fileBlocks(fn_1_AAB98_Entry *c, s32 i);
s32 fn_1_B8338(s32 chan);
#define REL_MAIN_REL_MEMCARD_H
#define REL_MAIN_REL_GLOBALS_H
inline int valid(fn_1_AAB98_Entry *slots, s32 chan);
inline void cleanup(fn_1_AAB98_Entry *p,int line);
inline s32 need(int off,fn_1_AAB98_Entry *p);
inline s32 need_large(int off,fn_1_AAB98_Entry *p);
int fn_1_B88C4(void);
#undef REL_MAIN_REL_MEMCARD_H
#undef REL_MAIN_REL_GLOBALS_H
#define lbl_1_bss_7733C (*(u32 (*)[2])&lbl_1_bss_7733C)
void fn_1_B8E84(s32 card, u8 *out_flags, u32 *out_a, u32 *out_b);
#undef lbl_1_bss_7733C
#define lbl_1_bss_77334 (*(u8 *)&lbl_1_bss_77334)
#define lbl_1_bss_7733C (*(u8 *)&lbl_1_bss_7733C)
#define lbl_1_bss_77344 (*(u8 *)&lbl_1_bss_77344)
#undef lbl_1_bss_77334
#undef lbl_1_bss_7733C
#undef lbl_1_bss_77344
void fn_1_B9904(s32 idx, u8 state, s32 type, u32 arg3);
void fn_1_B9BE0(void);
void fn_1_B9C0C(void);
void fn_1_B9C38(s32 index);
void fn_1_B9CCC(s32 index, u32 flags);
#define lbl_1_bss_7A380 (*(void **)&lbl_1_bss_7A380)
#define lbl_1_bss_7A388 (*(u32 (*)[5])&lbl_1_bss_7A388)
#define lbl_1_data_35AC8 (*(u8 (*)[0x4])&lbl_1_data_35AC8)
#define lbl_1_data_35B5C (*(u8 (*)[0x40])&lbl_1_data_35B5C)
#define lbl_1_data_35B9C (*(u8 (*)[0x40])&lbl_1_data_35B9C)
#define lbl_1_data_35BDC (*(u8 (*)[0x18])&lbl_1_data_35BDC)
#define lbl_801A66B4 (*(u32 *)&lbl_801A66B4)
#define FILE_STR ((const char *)"memcard.c")
inline s32 fn_1_B9DE8_mount(uptr data, s32 chan);
inline void fn_1_B9DE8_unmount(uptr data, s32 chan); /* expanded in place: both slots share the caller's serial pointer */
#define fn_1_B9DE8_slot(data, chan) do { \
    if (fn_1_B9DE8_mount(data, chan) == 0) { \
        serial = &lbl_1_bss_716C8[chan].unk_98; \
        if (CARDGetSerialNo(chan, (u64 *)serial) != 0) { \
            *serial = 0; \
        } \
        ((u64 *)lbl_1_bss_7A388)[chan] = *serial; \
    } else { \
        ((u64 *)lbl_1_bss_7A388)[chan] = 0; \
    } \
    fn_1_B9DE8_unmount(data, chan); \
} while (0)
void fn_1_B9DE8(MemcardArg_B9DE8 *arg0);
#undef lbl_801A66B4
#undef FILE_STR
#undef fn_1_B9DE8_slot
#undef lbl_1_bss_7A380
#undef lbl_1_bss_7A388
#undef lbl_1_data_35AC8
#undef lbl_1_data_35B5C
#undef lbl_1_data_35B9C
#undef lbl_1_data_35BDC
#ifdef __MWERKS__
#define lbl_1_bss_960 (*(s16 *)&lbl_1_bss_960)
#endif
#define lbl_1_bss_9F8 (*(Obj_1_bss_9F8_fn_1_ABB4C *)&lbl_1_bss_9F8)
#define gMeta (*(u8 (*)[2][127][8])&lbl_1_bss_7A39C)
inline u8 BA_pending(void);
inline s8 BA_status(s32 chan);
inline s32 BA_busy(void);
inline s32 BA_available(s32 chan);
inline void BA_clear(s32 chan);
inline s32 BA_start_mount(s32 chan);
inline void BA_finish_mount(s32 chan);
inline void BA_mount_into(u64_L **serialp, s32 chan);
inline void BA_request_flags(s32 chan, u32 *flagsp);
inline s32 BA_enabled_state(s32 chan, s32 flags);
s32 fn_1_BA144(fn_1_EF4F8_Obj_1_bss_7ECB4 *arg0);
#ifdef __MWERKS__
#undef lbl_1_bss_960
#endif
#undef lbl_1_bss_9F8
#undef gMeta
#define lbl_1_bss_7A39C (*(McFileKey (*)[2][127])&lbl_1_bss_7A39C)
void fn_1_BB974(void *unused);
#undef lbl_1_bss_7A39C
#define lbl_1_bss_7A380 (*(void *(*)[2])&lbl_1_bss_7A380)
#define lbl_1_bss_7A39C (*(McFileKey (*)[2][127])&lbl_1_bss_7A39C)
#define lbl_1_rodata_26F8 (*(const FontDrawPacket *)&lbl_1_rodata_26F8)
void fn_1_BC29C(void);
typedef const char *MsgRow[6];
#define MSG(row) (lbl_1_data_3B74C[row][lbl_801A66B4])
#define WAVE(shift) __fabs(lbl_8006D188(lbl_1_bss_718BC << (shift)))
#define ROW_Y(i) ((i) * 19 + 120)
void draw_question(const char *question); /* the Yes / No prompt drawn over the file list; the highlighted answer pulses */
inline void sort_listings(void); /* pulse a colour's red and green with the frame timer */
inline Color pulse_red_green(Color c);
#undef lbl_1_rodata_26F8
#undef MSG
#undef WAVE
#undef ROW_Y
#undef lbl_1_bss_7A380
#undef lbl_1_bss_7A39C
#define lbl_1_rodata_26F8 (*(FontDrawPacket *)&lbl_1_rodata_26F8)
void fn_1_BE978(s32 x, s32 y, s32 width, s32 height, u32 *color);
#undef lbl_1_rodata_26F8
#define GAME_MAIN_REL_MEMCARD_TYPES_H
void fn_1_BED04(s32 x, s32 y, s32 width, s32 height, u32 *color, s32 flip);
#undef GAME_MAIN_REL_MEMCARD_TYPES_H
#define lbl_1_rodata_26F8 (*(f32 (*)[22])&lbl_1_rodata_26F8)
void fn_1_BF198(s32 a0, s32 a1, s32 a2, s32 a3, struct BF198_Arg4 *a4);
#undef lbl_1_rodata_26F8
void fn_1_BF520(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u32 *arg4);
void fn_1_BF600(s32 a, s32 b, s32 c, s32 d, u32 *source, f32 initial);
#define lbl_1_rodata_26F8 (*(f32 (*)[22])&lbl_1_rodata_26F8)
void fn_1_BF700(s32 index, s32 cell, s32 mode, s32 x, s32 y, f32 scale_x, f32 scale_y, f32 z);
#undef lbl_1_rodata_26F8
extern const f32 C_1C8;
extern const f32 C_1E0;
extern const f32 C_23C;
extern const f32 C_540;
extern const f32 C_5D4;
extern const f32 C_5D8;
extern const f32 C_5DC;
extern const f32 C_5E0;
void fn_1_BF9C4(s32 arg0, s32 arg1, s32 arg2, f32 arg3, f32 arg4);
#define lbl_801A66B4 (*(u32 *)&lbl_801A66B4)
#undef lbl_801A66B4
void fn_1_BFCF8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, f32 arg5, f32 arg6);
#define lbl_1_rodata_26F8 (*(struct fn_1_BFE20_Copy88 *)&lbl_1_rodata_26F8)
#define lbl_801A66B4 (*(u32 *)&lbl_801A66B4)
#define CLAMP01(v) ((v) < 0.0f ? 0.0f : ((v) > 1.0f ? 1.0f : (v)))
#define X (4.0f + (f32)(v30 * CLAMP01(arg5)))
void fn_1_BFE20(s32 arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6);
#undef lbl_1_rodata_26F8
#undef lbl_801A66B4
#undef CLAMP01
#undef X

#define lbl_1_bss_7AB90 (*(u32 (*)[1])&lbl_1_bss_7AB90)
void fn_1_C0510(Fn1C0510Obj *obj);
#undef lbl_1_bss_7AB90
#define lbl_1_data_35B5C (*(u8 (*)[0x40])&lbl_1_data_35B5C)
#define lbl_1_data_35B9C (*(u8 (*)[0x40])&lbl_1_data_35B9C)
#define lbl_1_data_35BDC (*(u8 (*)[0x6BDC])&lbl_1_data_35BDC)
void fn_1_C062C(SaveReq *req, McFile *first, McFile *second);
#undef lbl_1_data_35B5C
#undef lbl_1_data_35B9C
#undef lbl_1_data_35BDC
inline u32 parse_hex(u8 *text, s32 len);
void fn_1_C0B0C(MemcardRequest_C0B0C *req, void *unused1, void *unused2);
#define lbl_1_data_35B5C (*(u8 (*)[0x40])&lbl_1_data_35B5C)
#define lbl_1_data_35B9C (*(u8 (*)[0x40])&lbl_1_data_35B9C)
#define lbl_1_data_35BDC (*(u8 (*)[0x6BDC])&lbl_1_data_35BDC)
void fn_1_C0E00(SaveReq *req, McFile *first, McFile *second);
#undef lbl_1_data_35B5C
#undef lbl_1_data_35B9C
#undef lbl_1_data_35BDC
void fn_1_C132C(Fn1C132CObject *object, u8 *data, void *unused2);
#define lbl_1_bss_7A380 (*(void * *)&lbl_1_bss_7A380)
#define lbl_1_bss_7A39C (*(McName (*)[2][127])&lbl_1_bss_7A39C)
inline void SortEntries(McFile *entries, McName *names);
void fn_1_C1394(McState *state);
#undef lbl_1_bss_7A380
#undef lbl_1_bss_7A39C
#define lbl_1_bss_716C0 (*(u8 *)&lbl_1_bss_716C0)
void fn_1_C17CC(void *unused0, void *unused1, void *unused2);
inline u32 fn_1_hexnum(u8 *s, u32 len);
inline u32 fn_1_hexnum2(u8 *s, u32 len);
void fn_1_C17D0(void *arg0, McFile *file, McFile *prev);
#undef lbl_1_bss_716C0
void fn_1_C1ACC(uptr arg0, McFile *arg1, void *unused2);
inline u32 GetA3(s16 texel); /* Rescales an RGB5A3 tiled texture of w x h texels by scale (box filter). */
void *fn_1_C1CFC(void *src, u32 w, u32 h, f32 scale);
#define lbl_1_bss_716C0 (*(u8 *)&lbl_1_bss_716C0)
void fn_1_C23CC(void *base0, u32 stride0, u32 arg2, void *base1,
                u32 stride1, u32 count_add, u32 offset, u32 count);
void fn_1_C2454(void);
#undef lbl_1_bss_716C0
#define lbl_1_bss_718C0 (*(uptr *)&lbl_1_bss_718C0)
#define lbl_1_bss_718E0 (*(u8 (*)[0x59E8])&lbl_1_bss_718E0)
#define lbl_1_bss_7ABBC (*(u8 *)&lbl_1_bss_7ABBC)
#define lbl_1_bss_7ABCC (*(u8 *)&lbl_1_bss_7ABCC)
#define lbl_1_data_3B74C (*(Obj_1_data_3B74C_L *)&lbl_1_data_3B74C)
#define lbl_1_bss_8B3A0 (*(Obj_1_bss_8B3A0_L *)&lbl_1_bss_8B3A0)
#ifdef __MWERKS__
#define lbl_1_bss_960 (*(s16 *)&lbl_1_bss_960)
#endif
#define lbl_1_bss_9F8 (*(Obj_1_bss_9F8_fn_1_ABB4C *)&lbl_1_bss_9F8)
#define lbl_1_rodata_26F8 (*(struct fn_1_C24A4_Copy88 *)&lbl_1_rodata_26F8)
#define lbl_801A66B4 (*(u32 *)&lbl_801A66B4)
#define REL_MAIN_REL_DRIVER_H
#define REL_MAIN_REL_GLOBALS_H
#define PCB (*(void (**)(void *, void *))((u8 *)&packet + LAYOUT_OFFSETOF(FontDrawPacket, vertex_callback)))
#define PF(off) (*(f32 *)((u8 *)&packet + (off)))
#define PW(off) (*(u32 *)((u8 *)&packet + (off)))
#define PH(off) (*(s16 *)((u8 *)&packet + (off)))
inline const char *fn_1_C24A4_string(u32 off);
#define STR(off) fn_1_C24A4_string(off)
inline s32 card_writable(void);
#undef lbl_1_bss_8B3A0
#ifdef __MWERKS__
#undef lbl_1_bss_960
#endif
#undef lbl_1_bss_9F8
#undef lbl_1_rodata_26F8
#undef lbl_801A66B4
#undef REL_MAIN_REL_DRIVER_H
#undef REL_MAIN_REL_GLOBALS_H
#undef PCB
#undef PF
#undef PW
#undef PH
#undef STR
#undef lbl_1_bss_718C0
#undef lbl_1_bss_718E0
#undef lbl_1_bss_7ABBC
#undef lbl_1_bss_7ABCC
#undef lbl_1_data_3B74C
#define lbl_1_bss_718C0 (*(Obj_1_bss_718C0 *)&lbl_1_bss_718C0)
#define lbl_1_bss_718E0 (*(Obj_1_bss_718E0 *)&lbl_1_bss_718E0)
#define lbl_1_bss_772C8 (*(u8 (*)[0x40])&lbl_1_bss_772C8)
void fn_1_C3378(void);
void fn_1_C34F0(void);
u32 fn_1_C3688(void);
void fn_1_C36EC(void);
void fn_1_C37A0(void);
#undef lbl_1_bss_718C0
#undef lbl_1_bss_718E0
#undef lbl_1_bss_772C8

/* fzgx:begin fn_1_AB45C */
void fn_1_AB45C(int index) {
    lbl_1_bss_716C8[index].unk_7 = 1;
}
#undef lbl_1_bss_718B2
/* fzgx:end fn_1_AB45C */

/* fzgx:begin fn_1_AB598 */
void fn_1_AB598(fn_1_AAB98_Entry *arg) {
    arg->unk_24->unk_2 = 300;
    CARDCheckAsync(arg->unk_0, 0);
}
/* fzgx:end fn_1_AB598 */

/* fzgx:begin fn_1_AB5CC */
void fn_1_AB5CC(fn_1_AAB98_Entry *arg) {
    u8 byte_val = arg->unk_0;
    int result = CARDGetResultCode(byte_val);

    fn_1_AAB98_Obj *s = arg->unk_24;
    s->unk_4 = result;

    s = arg->unk_24;
    if (s->unk_4 != -1) {
        s->unk_2 = 0;
    }
}
/* fzgx:end fn_1_AB5CC */

/* fzgx:begin fn_1_AB61C */
void fn_1_AB61C(fn_1_AAB98_Entry *arg) {
    fn_1_AAB98_Obj *state = arg->unk_24;
    state->unk_1 = 1;
    arg->unk_8 = -1;
    arg->unk_A = -1;
    arg->unk_2A = arg->unk_2A & 0xFE;
    arg->unk_2A = 0;
}
/* fzgx:end fn_1_AB61C */

/* fzgx:begin fn_1_AB64C */
#define DATA_A9011300 0xA9011300
#define DATA_A9011100 0xA9011100
void fn_1_AB64C(fn_1_AAB98_Entry *arg) {
    fn_1_AAB98_Obj *state;
    s32 value;

    if ((arg->unk_2A & 1) == 0) {
        state = arg->unk_24;
        if ((PAD_BIT(lbl_1_bss_9F8[0].unk_10, 0) != 0 ||
             PAD_BIT(lbl_1_bss_9F8[0].unk_12, 0) != 0) &&
            state->unk_1 == 1) {
            fn_1_A2DC4(DATA_A9011300);
            state->unk_1 = 0;
        /* Volatile prevents the compiler from reusing the first status read. */
        } else if ((PAD_BIT(lbl_1_bss_9F8[0].unk_10, 1) != 0 ||
                    PAD_BIT(lbl_1_bss_9F8[0].unk_12, 1) != 0) &&
                   state->unk_1 == 0) {
            fn_1_A2DC4(DATA_A9011300);
            state->unk_1 = 1;
        }

        if (PAD_BIT(lbl_1_bss_9F8[0].unk_8, 8) != 0) {
            fn_1_A2DC4(DATA_A9011100);
            value = 1;
        } else {
            value = 0;
        }
        state = arg->unk_24;
        state->unk_4 = value;
        state = arg->unk_24;
        if (state->unk_4 == 2) {
            state->unk_1 = 1;
        }
    }
}
/* fzgx:end fn_1_AB64C */

/* fzgx:begin fn_1_AB75C */
void fn_1_AB75C(fn_1_AAB98_Entry *arg) {
    arg->unk_24->unk_2 = 0x12c;
    arg->unk_30 = fn_8002C0A0(arg->unk_0);
    arg->unk_38 = 0.0f;
    arg->unk_2A |= 2;
    CARDFormatAsync(arg->unk_0, 0);
}
/* fzgx:end fn_1_AB75C */

/* fzgx:begin fn_1_AB7C4 */
void fn_1_AB7C4(fn_1_AAB98_Entry *arg) {
    arg->unk_24->unk_4 = CARDGetResultCode(arg->unk_0);
    arg->unk_38 = (fn_8002C0A0(arg->unk_0) - arg->unk_30) / 40960.0f;
    if (arg->unk_24->unk_4 != -1) {
        arg->unk_2A &= ~2;
        arg->unk_24->unk_2 = 0;
        arg->unk_2A &= ~16;
    }
}
/* fzgx:end fn_1_AB7C4 */

/* fzgx:begin fn_1_AB870 */
void fn_1_AB870(fn_1_AAB98_Entry *arg) {
    arg->unk_24->unk_2 = 0x12c;
}
/* fzgx:end fn_1_AB870 */

/* fzgx:begin fn_1_AB880 */
void fn_1_AB880(fn_1_AAB98_Entry *arg) {
    fn_1_AAB98_Obj *s = arg->unk_24;
    int result = CARDGetSerialNo(arg->unk_0, (u64 *)&s->unk_18);

    s = arg->unk_24;
    s->unk_4 = result;

    s = arg->unk_24;
    if (s->unk_4 != -1) {
        s->unk_2 = 0;
    }
}
/* fzgx:end fn_1_AB880 */

/* fzgx:begin fn_1_AB8D8 */
void fn_1_AB8D8(fn_1_AAB98_Entry *arg) {
    u8 data[0x40];

    strcpy(data, arg->unk_24->unk_98);
    strcat(data, ".000");
    arg->unk_24->unk_2 = 0x12c;
    CARDDeleteAsync(arg->unk_0, (const char *)data, 0);
}
/* fzgx:end fn_1_AB8D8 */

/* fzgx:begin fn_1_AB93C */
void fn_1_AB93C(fn_1_AAB98_Entry *arg) {
    u8 byte_val = arg->unk_0;
    int result = CARDGetResultCode(byte_val);

    fn_1_AAB98_Obj *s = arg->unk_24;
    s->unk_4 = result;

    s = arg->unk_24;
    if (s->unk_4 != -1) {
        s->unk_2 = 0;
    }
}
/* fzgx:end fn_1_AB93C */

/* fzgx:begin fn_1_AB98C */
void fn_1_AB98C(fn_1_AAB98_Entry *arg) {
    arg->unk_24->unk_2 = 300;
}
/* fzgx:end fn_1_AB98C */

/* fzgx:begin fn_1_AB99C */
void fn_1_AB99C(fn_1_AAB98_Entry *arg) {
    s32 result = CARDFreeBlocks(arg->unk_0, &arg->unk_24->unk_10,
        &arg->unk_24->unk_14);
    arg->unk_24->unk_4 = result;
    if (arg->unk_24->unk_4 == 0) {
        arg->unk_24->unk_8 |= 0x80;
    }
    if (arg->unk_24->unk_4 != -1) {
        arg->unk_24->unk_2 = 0;
    }
}
/* fzgx:end fn_1_AB99C */

/* fzgx:begin fn_1_ABA14 */
void fn_1_ABA14(fn_1_AAB98_Entry *arg) {
    arg->unk_24->unk_2 = 0x12c;
}
/* fzgx:end fn_1_ABA14 */

/* fzgx:begin fn_1_ABA24 */
void fn_1_ABA24(fn_1_AAB98_Entry *arg) {
    s32 result = CARDFreeBlocks(arg->unk_0, &arg->unk_24->unk_10,
        &arg->unk_24->unk_14);
    arg->unk_24->unk_4 = result;
    if (arg->unk_24->unk_4 == 0) {
        arg->unk_24->unk_8 |= 0x80;
    }
    if (arg->unk_24->unk_4 != -1) {
        arg->unk_24->unk_2 = 0;
    }
}
/* fzgx:end fn_1_ABA24 */

/* fzgx:begin fn_1_ABA9C */
void fn_1_ABA9C(fn_1_AAB98_Entry *arg) {
    arg->unk_24->unk_2 = 0x12c;
}
/* fzgx:end fn_1_ABA9C */

/* fzgx:begin fn_1_ABAAC */
void fn_1_ABAAC(fn_1_AAB98_Entry *arg) {
    u8 local[0x40];

    strcpy(local, arg->unk_24->unk_98);
    strcat(local, ".dat");
    arg->unk_24->unk_4 =
        CARDOpen(arg->unk_0, (const char *)local, &arg->unk_10);
    if (arg->unk_24->unk_4 != -1) {
        arg->unk_24->unk_2 = 0;
    }
}
/* fzgx:end fn_1_ABAAC */

/* fzgx:begin fn_1_ABB24 */
void fn_1_ABB24(fn_1_AAB98_Entry *arg) {
    arg->unk_24->unk_1 = 1;
    arg->unk_8 = -1;
    arg->unk_A = -1;
    arg->unk_2A &= 0xfe;
}
#undef DATA_A9011300
#undef DATA_A9011100
/* fzgx:end fn_1_ABB24 */

/* fzgx:begin fn_1_AC188 */
#define lbl_1_bss_716C0 (*(u8 *)&lbl_1_bss_716C0)
void fn_1_AC188(fn_1_AAB98_Entry *target) {
    f32 fraction;
    int rounded;

    rounded = (target->unk_24->unk_8C->unk_48 + 0x1fff) & ~0x1fff;
    fraction = (u32)rounded;
    fraction = fraction / (u32)(rounded + 0x4000);
    target->unk_24->unk_4 = CARDGetResultCode(target->unk_0);
    target->unk_38 = fraction + (1.0f - fraction) *
        (s32)(fn_8002C0A0(target->unk_0) - target->unk_30) / 24576.0f;
    if (target->unk_24->unk_4 != -1) {
        target->unk_2A = target->unk_2A & ~2;
        target->unk_24->unk_2 = 0;
    }
}
/* fzgx:end fn_1_AC188 */

/* fzgx:begin fn_1_AC294 */
void fn_1_AC294(fn_1_AAB98_Entry *target) {
    target->unk_24->unk_2 = 300;
    CARDSetStatusAsync(target->unk_0, target->unk_10.fileNo, &target->unk_24->unk_20, 0);
}
/* fzgx:end fn_1_AC294 */

/* fzgx:begin fn_1_AC2D8 */
void fn_1_AC2D8(fn_1_AAB98_Entry *target) {
    target->unk_24->unk_4 = CARDGetResultCode(target->unk_0);
    if (target->unk_24->unk_4 != -1) {
        target->unk_24->unk_2 = 0;
    }
}
/* fzgx:end fn_1_AC2D8 */

/* fzgx:begin fn_1_AC328 */
void fn_1_AC328(fn_1_AAB98_Entry *target) {
    u8 data[0x40];

    strcpy(data, target->unk_24->unk_98);
    strcat(data, ".dat");
    target->unk_24->unk_2 = 300;
    CARDDeleteAsync(target->unk_0, (const char *)data, 0);
}
/* fzgx:end fn_1_AC328 */

/* fzgx:begin fn_1_AC38C */
void fn_1_AC38C(fn_1_AAB98_Entry *target) {
    target->unk_24->unk_4 = CARDGetResultCode(target->unk_0);
    if (target->unk_24->unk_4 != -1) {
        target->unk_24->unk_2 = 0;
    }
}
/* fzgx:end fn_1_AC38C */

/* fzgx:begin fn_1_AC3DC */
void fn_1_AC3DC(fn_1_AAB98_Entry *target) {
    u8 data1[0x40];
    u8 data2[0x40];

    strcpy(data1, target->unk_24->unk_98);
    strcpy(data2, target->unk_24->unk_98);
    strcat(data1, ".000");
    strcat(data2, ".dat");
    target->unk_24->unk_2 = 300;
    CARDRenameAsync(target->unk_0, (const char *)data1, (const char *)data2, 0);
}
/* fzgx:end fn_1_AC3DC */

/* fzgx:begin fn_1_AC464 */
void fn_1_AC464(fn_1_AAB98_Entry *target) {
    target->unk_24->unk_4 = CARDGetResultCode(target->unk_0);
    if (target->unk_24->unk_4 != -1) {
        target->unk_24->unk_2 = 0;
    }
}
/* fzgx:end fn_1_AC464 */

/* fzgx:begin fn_1_AC4B4 */
void fn_1_AC4B4(fn_1_AAB98_Entry *target) {
    target->unk_24->unk_2 = 300;
}
/* fzgx:end fn_1_AC4B4 */

/* fzgx:begin fn_1_AC4C4 */
void fn_1_AC4C4(fn_1_AAB98_Entry *target) {
    target->unk_24->unk_4 =
        CARDFreeBlocks(target->unk_0, &target->unk_24->unk_10, &target->unk_24->unk_14);
    if (target->unk_24->unk_4 == 0) {
        target->unk_24->unk_8 |= 0x80;
    }
    if (target->unk_24->unk_4 != -1) {
        target->unk_24->unk_2 = 0;
    }
}
/* fzgx:end fn_1_AC4C4 */

/* fzgx:begin fn_1_AC6A4 */
void fn_1_AC6A4(void) {
}
/* fzgx:end fn_1_AC6A4 */

/* fzgx:begin fn_1_AC6A8 */
void fn_1_AC6A8(fn_1_AAB98_Entry *data) {
    data->unk_8 = 0x33;
    data->unk_A = 0xe;
    data->unk_2A |= 4;
}
/* fzgx:end fn_1_AC6A8 */

/* fzgx:begin fn_1_AC6C8 */
void fn_1_AC6C8(void) {
}
/* fzgx:end fn_1_AC6C8 */

/* fzgx:begin fn_1_AC6CC */
void fn_1_AC6CC(fn_1_AAB98_Entry *self) {
    self->unk_2A |= 4;
}
/* fzgx:end fn_1_AC6CC */

/* fzgx:begin fn_1_AC6DC */
void fn_1_AC6DC(void) {
}
/* fzgx:end fn_1_AC6DC */

/* fzgx:begin fn_1_AC6E0 */
void fn_1_AC6E0(fn_1_AAB98_Entry *r3) {
    r3->unk_8 = 0x34;
    r3->unk_A = 0xe;
    r3->unk_2A |= 0x4;
}
/* fzgx:end fn_1_AC6E0 */

/* fzgx:begin fn_1_AC700 */
void fn_1_AC700(void) {
}
/* fzgx:end fn_1_AC700 */

/* fzgx:begin fn_1_AC904 */
void fn_1_AC904(void) {
}
/* fzgx:end fn_1_AC904 */

/* fzgx:begin fn_1_AC908 */
void fn_1_AC908(fn_1_AAB98_Entry *state) {
    state->unk_8 = 0x3c;
    state->unk_A = 0xe;
    state->unk_2A |= 4;
}
/* fzgx:end fn_1_AC908 */

/* fzgx:begin fn_1_AC928 */
void fn_1_AC928(void) {
}
/* fzgx:end fn_1_AC928 */

/* fzgx:begin fn_1_AC92C */
uptr fn_1_AC92C(fn_1_AAB98_Entry *arg0) {
    uptr v0;
    arg0->unk_2C = 0;
    arg0->unk_2D = 0;
    arg0->unk_38 = 0.0f;
    arg0->unk_2A = (arg0->unk_2A | 2);
    v0 = (uptr)arg0->unk_24;
    ((fn_1_AAB98_Obj *)v0)->unk_2 = 300;
    return v0;
}
/* fzgx:end fn_1_AC92C */

/* fzgx:begin fn_1_AC960 */
void fn_1_AC960(fn_1_AAB98_Entry *obj) {
    s32 result;

    result = CARDGetStatus(obj->unk_0, obj->unk_2C, &obj->unk_24->unk_20);
    obj->unk_24->unk_4 = result;
    obj->unk_38 = (obj->unk_2C / 126.0);
    if (obj->unk_2C == 0x7e) {
        obj->unk_2A = obj->unk_2A & 0xfffffffd;
        obj->unk_24->unk_2 = 0;
    }
}
#undef lbl_1_bss_716C0
/* fzgx:end fn_1_AC960 */

/* fzgx:begin fn_1_ACA00 */
#define lbl_1_bss_716C0 (*(u8 *)&lbl_1_bss_716C0)
void fn_1_ACA00(fn_1_AAB98_Entry *self) {
    self->unk_2C = 0;
    self->unk_2D = 0;
    self->unk_24->unk_2 = 300;
}
/* fzgx:end fn_1_ACA00 */

/* fzgx:begin fn_1_ACA1C */
void fn_1_ACA1C(fn_1_AAB98_Entry *state) {
    state->unk_24->unk_4 = CARDGetStatus(state->unk_0, state->unk_2C, &state->unk_24->unk_20);
    if (state->unk_2C == 0x7e) {
        state->unk_24->unk_2 = 0;
    }
}
/* fzgx:end fn_1_ACA1C */

/* fzgx:begin fn_1_ACD00 */
void fn_1_ACD00(void) {
}
#undef lbl_1_bss_716C0
/* fzgx:end fn_1_ACD00 */

/* fzgx:begin fn_1_ACD04 */
#define lbl_1_bss_716C0 (*(u8 *)&lbl_1_bss_716C0)
void fn_1_ACD04(fn_1_AAB98_Entry *obj) {
    int result;

    if (obj->unk_C != 0) {
        do {
            result = CARDUnmount(obj->unk_0);
        } while (result == -1);

        fn_1_46B4((int)lbl_801A6410, obj->unk_C, "memcard.c", 0x3c8);
        obj->unk_7 = 0;
        obj->unk_C = 0;

        {
            fn_1_AAB98_Obj *card_state = obj->unk_24;

            card_state->unk_1C = 0;
            card_state->unk_18 = 0;
        }
    }

    if ((obj->unk_24->unk_8 & 0x80) != 0) {
        obj->unk_3C = obj->unk_24->unk_10 / 8192;
        obj->unk_40 = obj->unk_24->unk_14;
    }

    if ((obj->unk_24->unk_8 & 0x20) == 0) {
        fn_1_46B4((int)lbl_801A6410, obj->unk_24->unk_94,
                  "memcard.c", 0x3d4);
    }

    if (obj->unk_2 == 4) {
        if (lbl_1_bss_716C0 != 0) {
            void *previous_buffer;
            fn_1_AAB98_Obj *card_state;

            card_state = obj->unk_24;
            previous_buffer = card_state->unk_94;
            card_state->unk_94 = card_state->unk_DC;
            card_state->unk_DC = previous_buffer;
            lbl_1_bss_716C0 = 0;
        }

        if (obj->unk_24->unk_DC != 0) {
            fn_1_46B4((int)lbl_801A6410, obj->unk_24->unk_DC,
                      "memcard.c", 0x3de);
            obj->unk_24->unk_DC = 0;
        }
    }

    obj->unk_8 = 0x3f;
    obj->unk_A = 0xe;
    obj->unk_2A |= 4;
    obj->unk_24->unk_8 |= 4;
}
/* fzgx:end fn_1_ACD04 */

/* fzgx:begin fn_1_ACE7C */
void fn_1_ACE7C(void) {
}
/* fzgx:end fn_1_ACE7C */

/* fzgx:begin fn_1_ACE80 */
void fn_1_ACE80(fn_1_AAB98_Entry *obj) {
    obj->unk_24->unk_2 = 0x12c;
    CARDDeleteAsync(obj->unk_0, obj->unk_24->unk_98, 0);
}
/* fzgx:end fn_1_ACE80 */

/* fzgx:begin fn_1_ACEBC */
void fn_1_ACEBC(fn_1_AAB98_Entry *obj) {
    s32 value;
    value = CARDGetResultCode(obj->unk_0);
    obj->unk_24->unk_4 = value;
    if (obj->unk_24->unk_4 != -1) {
        obj->unk_24->unk_2 = 0;
    }
}
/* fzgx:end fn_1_ACEBC */

/* fzgx:begin fn_1_ACF0C */
void fn_1_ACF0C(fn_1_AAB98_Entry *obj) {
    obj->unk_8 = 0x40;
    obj->unk_A = 0xE;
    obj->unk_2A |= 0x4;
}
/* fzgx:end fn_1_ACF0C */

/* fzgx:begin fn_1_ACF2C */
void fn_1_ACF2C(void) {
}
/* fzgx:end fn_1_ACF2C */

/* fzgx:begin fn_1_ACF30 */
void fn_1_ACF30(fn_1_AAB98_Entry *obj) {
    if (obj->unk_C != 0) {
        do {
            if (CARDUnmount(obj->unk_0) != -1) {
                fn_1_46B4((int)lbl_801A6410, obj->unk_C, "memcard.c", 0x3C8);
                obj->unk_7 = 0;
                obj->unk_C = 0;
                {
                    fn_1_AAB98_Obj *state = obj->unk_24;
                    state->unk_1C = 0;
                    state->unk_18 = 0;
                }
                break;
            }
        } while (1);
    }

    if ((obj->unk_24->unk_8 & 0x80) != 0) {
        obj->unk_3C = obj->unk_24->unk_10 / 0x2000;
        obj->unk_40 = obj->unk_24->unk_14;
    }
    if ((obj->unk_24->unk_8 & 0x20) == 0) {
        fn_1_46B4((int)lbl_801A6410, obj->unk_24->unk_94, "memcard.c", 0x3D4);
    }
    if (obj->unk_2 == 4) {
        if (lbl_1_bss_716C0 != 0) {
            void* temp;
            fn_1_AAB98_Obj *state;
            state = obj->unk_24;
            temp = state->unk_94;
            state->unk_94 = state->unk_DC;
            state->unk_DC = temp;
            lbl_1_bss_716C0 = 0;
        }
        if (obj->unk_24->unk_DC != 0) {
            fn_1_46B4((int)lbl_801A6410, obj->unk_24->unk_DC, "memcard.c", 0x3DE);
            obj->unk_24->unk_DC = 0;
        }
    }
    obj->unk_8 = 0x41;
    obj->unk_A = 0xE;
    obj->unk_2A |= 0x4;
}
/* fzgx:end fn_1_ACF30 */

/* fzgx:begin fn_1_AD098 */
void fn_1_AD098(void) {
}
/* fzgx:end fn_1_AD098 */

/* fzgx:begin fn_1_AD09C */
void fn_1_AD09C(void) {
}
#undef lbl_1_bss_716C0
/* fzgx:end fn_1_AD09C */

/* fzgx:begin fn_1_AD140 */
void fn_1_AD140(const u8 *status_byte) {
    fn_1_B7FDC(*status_byte);
}
/* fzgx:end fn_1_AD140 */

/* fzgx:begin fn_1_AD164 */
void fn_1_AD164(void) {
}
/* fzgx:end fn_1_AD164 */

/* fzgx:begin fn_1_AD168 */
void fn_1_AD168(fn_1_AAB98_Entry *obj) {
    if (obj->unk_24->unk_0 == 1) {
        fn_80030754(obj->unk_0, obj->unk_10.fileNo, 0x1c, 0);
    }
}
/* fzgx:end fn_1_AD168 */

/* fzgx:begin fn_1_AD1AC */
void fn_1_AD1AC(fn_1_AAB98_Entry *object) {
    object->unk_24->unk_4 = CARDGetResultCode(object->unk_0);
}
/* fzgx:end fn_1_AD1AC */

/* fzgx:begin fn_1_AD1E4 */
void fn_1_AD1E4(MemcardRequest *state, fn_1_AAB98_Entry *object) {
    if ((object->unk_24->unk_8 & 0x20) == 0) {
        if (state->unk_8 != 0) {
            strncpy((char *)object->unk_24->unk_94 + 0x24,
                        (const char *)state->unk_8, 0x20);
        }
        fn_80008BA8((u8 *)object->unk_24->unk_94 + 0x2060,
                    state->unk_C, object->unk_24->unk_B8);
#ifndef __MWERKS__
        /* the card image holds the payload as the console writes it: big-endian */
        fzgx_save_pack_payload(object->unk_24->unk_0, (u8 *)object->unk_24->unk_94 + 0x2060, object->unk_24->unk_B8);
#endif
    }
    object->unk_3 = 3;
}
/* fzgx:end fn_1_AD1E4 */

/* fzgx:begin fn_1_B7C5C */
u32 fn_1_B7C5C(void) {
    return lbl_1_bss_718B4;
}
#undef lbl_1_bss_718B2
#undef lbl_1_bss_718B4
#undef lbl_1_bss_77328
/* fzgx:end fn_1_B7C5C */

/* fzgx:begin fn_1_B7CD4 */
#define lbl_1_bss_7730A (*(u8 *)&lbl_1_bss_7730A)
u8 fn_1_B7CD4(void) {
    return lbl_1_bss_718B8;
}
/* fzgx:end fn_1_B7CD4 */

/* fzgx:begin fn_1_B7E14 */
void fn_1_B7E14(void *memory_card_state) {
    strncpy(lbl_1_bss_716C8[0].unk_54, memory_card_state, 0x20);
}
/* fzgx:end fn_1_B7E14 */

/* fzgx:begin fn_1_B7E48 */
int fn_1_B7E48(void) {
    int result = 0;
    fn_1_AAB98_Obj *object = lbl_1_bss_716C8[0].unk_24;

    if (object != 0 && (object->unk_8 & 0x200) != 0) {
        result = 1;
    }

    object = lbl_1_bss_716C8[1].unk_24;
    if (object != 0 && (object->unk_8 & 0x200) != 0) {
        result = 1;
    }

    return result;
}
/* fzgx:end fn_1_B7E48 */

/* fzgx:begin fn_1_B7E98 */
int fn_1_B7E98(int index) {
    return lbl_1_bss_716C8[index].unk_1 != -3;
}
/* fzgx:end fn_1_B7E98 */

/* fzgx:begin fn_1_B7EC4 */
int fn_1_B7EC4(int index) {
    int result = 0;
    s8 value = lbl_1_bss_716C8[index].unk_1;

    if (value != -1 && value != -3) {
        result = 1;
    }
    return result;
}
#undef lbl_1_bss_7730A
/* fzgx:end fn_1_B7EC4 */

/* fzgx:begin fn_1_B7EF8 */
#define lbl_1_bss_718B9 (*(u8 (*)[1])&lbl_1_bss_718B9)
s32 fn_1_B7EF8(void) {
    return lbl_1_bss_718B9[0];
}
#undef lbl_1_bss_718B9
/* fzgx:end fn_1_B7EF8 */

/* fzgx:begin fn_1_B7F08 */
#define lbl_1_bss_718B4 (*(u32 *)&lbl_1_bss_718B4)
#define lbl_1_bss_718C0 (*(Obj_1_bss_718C0 *)&lbl_1_bss_718C0)
#define lbl_1_bss_7730A (*(u8 *)&lbl_1_bss_7730A)
u32 fn_1_B7F08(void) {
    return lbl_1_bss_718B4 != 0;
}
/* fzgx:end fn_1_B7F08 */

/* fzgx:begin fn_1_B7F24 */
void fn_1_B7F24(void) {
    lbl_1_bss_716C8[0].unk_50 = 0;
    lbl_1_bss_716C8[1].unk_50 = 0;
    lbl_1_bss_716C8[0].unk_48 = 0;
    lbl_1_bss_716C8[1].unk_48 = 0;
    *(s8 *)&lbl_1_bss_7730A = -1;
}
/* fzgx:end fn_1_B7F24 */

/* fzgx:begin fn_1_B7F58 */
int fn_1_B7F58(s64 *time) {
    s8 index = lbl_1_bss_7730A;
    fn_1_AAB98_Entry *entry;

    if (index == -1) {
        *time = 0;
        return 0;
    }
    entry = &lbl_1_bss_716C8[index];
    if (entry->unk_50 == 0) {
        *time = 0;
        return 0;
    }
    *time = entry->unk_48;
    return 1;
}
/* fzgx:end fn_1_B7F58 */

/* fzgx:begin fn_1_B7FC8 */
u32 fn_1_B7FC8(void) {
    return lbl_1_bss_718C0.unk_0->unk_0;
}
/* fzgx:end fn_1_B7FC8 */

/* fzgx:begin fn_1_B7FDC */
void fn_1_B7FDC(u8 unused) {
    u16 value = fn_8002A744();
    value = (value ^ 1);
    fn_8002A74C(value);
}
/* fzgx:end fn_1_B7FDC */

/* fzgx:begin fn_1_B9BE0 */
void fn_1_B9BE0(void) {
    fn_1_B9C38(0);
    fn_1_B9C38(1);
}
/* fzgx:end fn_1_B9BE0 */

/* fzgx:begin fn_1_B9C0C */
void fn_1_B9C0C(void) {
    fn_1_B9C38(0);
    fn_1_B9C38(1);
}
/* fzgx:end fn_1_B9C0C */

/* fzgx:begin fn_1_B9CCC */
void fn_1_B9CCC(s32 index, u32 flags) {
    u8 *table;
    MemcardRequest request;
    s32 valid;
    s32 bit_27;
    s32 bit_29;
    s32 bit_26;
    s32 count;
    u32 offset;
    fn_1_AAB98_Entry *entry;

    valid = 0;
    offset = index * sizeof(fn_1_AAB98_Entry);
    entry = (fn_1_AAB98_Entry *)&lbl_1_bss_716C8;
    entry = (fn_1_AAB98_Entry *)((u8 *)entry + offset);
    if (entry->unk_1 != -1 && entry->unk_1 != -3) {
        valid = 1;
    }
    if (valid) {
        count = 0;
        bit_27 = flags & 0x10;
        if (bit_27) {
            count = 1;
        }
        bit_26 = flags & 0x20;
        if (bit_26) {
            count += 1;
        }
        bit_29 = flags & 0x04;
        if (bit_29) {
            count += 1;
        }
        fn_80008BEC(&request, 0, sizeof(request));
        table = (u8 *)lbl_1_bss_77380[index];
        fn_80008BEC(table, 0, sizeof(McFile));
        request.unk_C = table;
        request.unk_20 = flags;
        if (count == 1) {
            if (bit_27) {
                request.unk_0 = 4;
            } else if (bit_29) {
                request.unk_0 = 2;
            } else if (bit_26) {
                request.unk_0 = 5;
            }
        }
        fn_1_AA6D8(4, (u8)index, (void *)&request);
    }
}
/* fzgx:end fn_1_B9CCC */

/* fzgx:begin fn_1_C3378 */
#define lbl_1_bss_718C0 (*(Obj_1_bss_718C0 *)&lbl_1_bss_718C0)
#define lbl_1_bss_718E0 (*(Obj_1_bss_718E0 *)&lbl_1_bss_718E0)
#define lbl_1_bss_772C8 (*(u8 (*)[0x40])&lbl_1_bss_772C8)
void fn_1_C3378(void) {
    static s16 lbl_1_data_3D11C[4] = {6, 2, 5, 4};
    Obj_1_bss_718C0_Entry *entry;
    u8 *bytes;
    s16 *src;
    s32 i;

    fn_80008BEC(&lbl_1_bss_718E0, 0, 0x59E0);
    lbl_1_bss_718C0.unk_0 = (Obj_1_bss_718C0_At0 *)((u8 *)&lbl_1_bss_718E0 + 0x55C2);
    /* retail stores halfwords at 0x0, 0x6, 0x1A0 and 0x5520 (sth), though symbols.txt types lbl_1_bss_718E0 as
     * byte data */
    lbl_1_bss_718E0.unk_1A0 = 0;
    lbl_1_bss_718E0.unk_5520 = 0;
    lbl_1_bss_718E0.unk_0 = 0;
    lbl_1_bss_718E0.unk_6 = 0;
    lbl_1_bss_718E0.unk_2 = 0xF;
    fn_80008BA8((void *)((u8 *)&lbl_1_bss_718E0 + 0x8), (void *)lbl_1_data_2AC0, 0x40);
    fn_80008BA8((void *)((u8 *)&lbl_1_bss_718E0 + 0x48), (void *)lbl_1_data_2B40, 0x8);
    fn_80008BA8((void *)((u8 *)&lbl_1_bss_718E0 + 0x5542), (void *)&lbl_1_data_2B50, 0x8);
    fn_80008BA8((void *)((u8 *)&lbl_1_bss_718E0 + 0x554A), (void *)&lbl_1_data_2B58, 0x8);
    lbl_1_bss_718E0.unk_3 = fn_1_A6F1C();
    fn_1_3B34();
    fn_80008BA8((void *)((u8 *)&lbl_1_bss_718E0 + 0x50), (void *)lbl_1_bss_AA0, 0x150);
    fn_80008BA8((void *)((u8 *)&lbl_1_bss_718E0 + 0x5556), (void *)&lbl_1_data_2B60, 0x4);

    bytes = &lbl_1_bss_718C0.unk_0->unk_4;
    for (i = 0; i < 4; i++) {
        bytes[i] = 50;
    }
    entry = (Obj_1_bss_718C0_Entry *)lbl_1_bss_718C0.unk_0;
    src = lbl_1_data_3D11C;
    for (i = 0; i < 4; i++, src++) {
        entry[i].unk_10 = *src;
        entry[i].unk_16 = 1;
    }
}
/* fzgx:end fn_1_C3378 */

/* fzgx:begin fn_1_C3688 */
u32 fn_1_C3688(void) {
    TimeParts parts;
    u64 time;
    u32 result;

    time = OSGetTime();
    OSTicksToCalendarTime(time, (OSCalendarTime *)&parts);
    result = (parts.field_4 & 0x3F) + ((parts.field_8 & 0x1F) << 6);
    result += (parts.field_C & 0x1F) << 11;
    result += (parts.field_10 & 0x0F) << 16;
    result += ((parts.field_14 - 0x7D3) & 0x3F) << 20;
    return result;
}
/* fzgx:end fn_1_C3688 */
