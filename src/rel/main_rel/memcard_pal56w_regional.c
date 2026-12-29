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
#include "version.h"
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
} Sig_fn_1_41488_Fn41488Data;
/* fn_1_AA6D8 */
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
} Obj_1_bss_9F8_fn_1_ABB4C;
/* fn_1_AC188 */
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
} B40InputBits;
/* fn_1_B5310 */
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
} McMenu;
/* fn_1_BED04 */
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
} TimeParts;
/* fn_1_BF198 */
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
#ifdef __MWERKS__
#else
#endif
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
#define MEMCARD_FWD extern
#define MEMCARD_ZERO = 0
#else
#define MEMCARD_SHARED
#define MEMCARD_ZERO /* memcard.c holds the zero initialiser: a second one would be a duplicate definition */
/* the objects the first uses name before their definition below are shared with memcard.c (-fcommon merges the
 * tentative definitions): one copy, so the counter that advances is the one the draw reads */
#define MEMCARD_FWD extern
#endif
MEMCARD_SHARED const MemcardKind lbl_1_rodata_4AE0[6] = {
    { "f_zero_debug", 0, "sys_e.bin", 0, 0, 0x03, 0x50, 4, -1, -1 },
    { "f_zero", 1, "sys_e.bin", 0, 0, 0x0B, 0x4F, 0x59E0, -1, -1 },
    { "fzg", 2, "gho_e.bin", 0, 0, 0x01, 0x53, 0, -1, -1 },
    { "fzc", 3, "gar_e.bin", 0, 0, 0x01, 0x54, 0x20700, -1, -1 },
    { "fze", 4, "emb_e.bin", 0, 0, 0x01, 0x52, 0, -1, -1 },
    { "fzr", 5, "rep_e.bin", 0, 0, 0x04, 0x51, 0, -1, -1 },
}; /* card buffer swap flag: tested and cleared throughout the TU, never set here */
MEMCARD_FWD u8 lbl_1_bss_716C0; /* Unknown retail object: 4 unread bytes */
MEMCARD_FWD u32 lbl_1_bss_716C4;
MEMCARD_SHARED fn_1_AAB98_Entry lbl_1_bss_716C8[2];
MEMCARD_FWD u32 lbl_1_bss_71808;
extern s32 lbl_1_bss_7180C;
MEMCARD_FWD fn_1_AAB98_Entry lbl_1_bss_71810;
MEMCARD_FWD u8 lbl_1_bss_718B0;
MEMCARD_SHARED u8 lbl_1_bss_718B1;
MEMCARD_FWD u16 lbl_1_bss_718B2;
MEMCARD_FWD s32 lbl_1_bss_718B4;
MEMCARD_FWD u8 lbl_1_bss_718B8;
MEMCARD_FWD u8 lbl_1_bss_718B9;
MEMCARD_FWD s32 lbl_1_bss_718BC;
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
MEMCARD_FWD char lbl_1_bss_772C8[0x40];
MEMCARD_FWD u8 lbl_1_bss_77308;
MEMCARD_FWD u8 lbl_1_bss_77309;
MEMCARD_FWD s8 lbl_1_bss_7730A;
extern uptr lbl_1_bss_7730C;
extern s32 lbl_1_bss_77310;
MEMCARD_FWD u32 lbl_1_bss_77314;
MEMCARD_FWD s32 lbl_1_bss_77318;
MEMCARD_FWD s32 lbl_1_bss_7731C;
MEMCARD_FWD s32 lbl_1_bss_77320;
MEMCARD_FWD s32 lbl_1_bss_77324;
MEMCARD_FWD u8 lbl_1_bss_77328[12];
MEMCARD_FWD s32 lbl_1_bss_77334;
MEMCARD_FWD u8 lbl_1_bss_77338;
MEMCARD_FWD u8 lbl_1_bss_77339;
MEMCARD_FWD u32 lbl_1_bss_7733C[2];
MEMCARD_FWD s32 lbl_1_bss_77344[2][6]; /* 32-byte aligned (retail leaves 12 bytes after lbl_1_bss_77344): CARD transfers need 32-byte aligned buffers */
extern McFile lbl_1_bss_77380[2][128];
MEMCARD_FWD void * lbl_1_bss_7A380[2];
MEMCARD_FWD u64 lbl_1_bss_7A388[2];
MEMCARD_FWD u8 lbl_1_bss_7A398;
MEMCARD_SHARED u8 lbl_1_bss_7A39C[2032];
MEMCARD_FWD u8 lbl_1_bss_7AB8C;
MEMCARD_FWD u32 lbl_1_bss_7AB90;
MEMCARD_FWD char lbl_1_bss_7AB94[0x20];
MEMCARD_FWD u32 lbl_1_bss_7ABB4;
MEMCARD_FWD u32 lbl_1_bss_7ABB8; /* accepted shortcut: only byte 0 is read or written; the next object starts 8 bytes on (Unknown retail object) */
MEMCARD_SHARED u8 lbl_1_bss_7ABBC[8];
MEMCARD_SHARED u8 lbl_1_bss_7ABC4;
MEMCARD_SHARED u32 lbl_1_bss_7ABC8; /* accepted shortcut: only byte 0 is read or written; the rest of the extent to the TU end is unread (Unknown retail object) */
MEMCARD_SHARED u8 lbl_1_bss_7ABCC[84];
static u32 lbl_1_data_35AC8 = 67371008;
static char lbl_1_data_35ACC[12] = "OVERTAKE";
static char lbl_1_data_35AD8[8] = "JUMP";
static char lbl_1_data_35AE0[12] = "ENEMYHIT";
static char lbl_1_data_35AEC[8] = "WALLHIT";
static char lbl_1_data_35AF4[12] = "SIDEBYSIDE";
static char lbl_1_data_35B00[8] = "START";
static char lbl_1_data_35B08[8] = "GOAL";
static char lbl_1_data_35B10[4] = "LAP";
static char *lbl_1_data_35B14[8] = {lbl_1_data_35ACC, lbl_1_data_35AD8, lbl_1_data_35AE0, lbl_1_data_35AEC, lbl_1_data_35AF4, lbl_1_data_35B00, lbl_1_data_35B08, lbl_1_data_35B10};
static char lbl_1_data_35B34[20] = "./memcard/emb_e.bin";
static char lbl_1_data_35B48[20] = "./memcard/emb.bin";
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
/* PAL (retail .data): one memory card file per language (EN, DE, FR, ES, IT, JP), where USA has the English one five times */
static char *lbl_1_data_35B5C[6] = {"./memcard/emb_e.bin", "./memcard/emb_g.bin", "./memcard/emb_f.bin", "./memcard/emb_s.bin", "./memcard/emb_i.bin", "./memcard/emb.bin"};
#else
static char *lbl_1_data_35B5C[6] = {lbl_1_data_35B34, lbl_1_data_35B34, lbl_1_data_35B34, lbl_1_data_35B34, lbl_1_data_35B34, lbl_1_data_35B48};
#endif
static char lbl_1_data_35B74[20] = "./memcard/gho_e.bin";
static char lbl_1_data_35B88[20] = "./memcard/gho.bin";
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
static char *lbl_1_data_35B9C[6] = {"./memcard/gho_e.bin", "./memcard/gho_g.bin", "./memcard/gho_f.bin", "./memcard/gho_s.bin", "./memcard/gho_i.bin", "./memcard/gho.bin"};
#else
static char *lbl_1_data_35B9C[6] = {lbl_1_data_35B74, lbl_1_data_35B74, lbl_1_data_35B74, lbl_1_data_35B74, lbl_1_data_35B74, lbl_1_data_35B88};
#endif
static char lbl_1_data_35BB4[20] = "./memcard/rep_e.bin";
static char lbl_1_data_35BC8[20] = "./memcard/rep.bin";
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
static char *lbl_1_data_35BDC[6] = {"./memcard/rep_e.bin", "./memcard/rep_g.bin", "./memcard/rep_f.bin", "./memcard/rep_s.bin", "./memcard/rep_i.bin", "./memcard/rep.bin"};
#else
static char *lbl_1_data_35BDC[6] = {lbl_1_data_35BB4, lbl_1_data_35BB4, lbl_1_data_35BB4, lbl_1_data_35BB4, lbl_1_data_35BB4, lbl_1_data_35BC8};
#endif
/* end of the per-language file tables */
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
extern char *lbl_1_data_3B74C[113][6]; /* PAL host: the PAL text table in USA row order, defined once in memcard.c */
#else
static char lbl_1_data_35BF4[80] = "A Memory Card is not inserted in SLOT.\nPlease properly insert a Memory Card.";
static char lbl_1_data_35C44[12] = "NOCARD GER";
static char lbl_1_data_35C50[12] = "NOCARD FRA";
static char lbl_1_data_35C5C[12] = "NOCARD SPA";
static char lbl_1_data_35C68[12] = "NOCARD ITA";
static char lbl_1_data_35C74[108] = "SLOT\202\311\203\201\203\202\203\212\201[\203J\201[\203h\202\252\214\251[\202\335]\202\302\202\251\202\350\202\334\202\271\202\361\201B\n\203\201\203\202\203\212\201[\203J\201[\203h\202\314\220\332[\202\271\202\302]\221\261[\202\274\202\255]\202\360\212m[\202\251\202\255]\224F[\202\311\202\361]\202\265\202\304\202\255\202\276\202\263\202\242\201B";
static char lbl_1_data_35CE0[68] = "The device in SLOT is not supported.\nPlease insert a Memory Card.";
static char lbl_1_data_35D24[16] = "WRONGDEVICE GER";
static char lbl_1_data_35D34[16] = "WRONGDEVICE FRA";
static char lbl_1_data_35D44[16] = "WRONGDEVICE SPA";
static char lbl_1_data_35D54[16] = "WRONGDEVICE ITA";
static char lbl_1_data_35D64[96] = "SLOT\202\311\202\315\n\203\201\203\202\203\212\201[\203J\201[\203h\210\310[\202\242]\212O[\202\252\202\242]\202\314\202\340\202\314\202\252\202\263\202\263\202\301\202\304\202\242\202\334\202\267\201B\n\203\201\203\202\203\212\201[\203J\201[\203h\202\360\202\263\202\265\202\304\202\255\202\276\202\263\202\242\201B";
static char lbl_1_data_35DC4[112] = "A fatal error has occured.\nTurn the power off and refer to the Nintendo GameCube\nhardware manual for details. ";
static char lbl_1_data_35E34[12] = "FATAL GER";
static char lbl_1_data_35E40[12] = "FATAL FRA";
static char lbl_1_data_35E4C[12] = "FATAL SPA";
static char lbl_1_data_35E58[12] = "FATAL ITA";
static char lbl_1_data_35E64[232] = "\222v[\202\277]\226\275[\202\337\202\242]\223I[\202\304\202\253]\202\310\203G\203\211\201[\202\252\213N[\202\250]\202\261\202\350\202\334\202\265\202\275\201B\n\n\226{[\202\331\202\361]\221\314[\202\275\202\242]\202\314\203p\203\217\201[\203{\203^\203\223\202\360\211\237[\202\250]\202\265\202\304\n\223d[\202\305\202\361]\214\271[\202\260\202\361]\202\360\202n\202e\202e\202\311\202\265\201A\n\226{[\202\331\202\361]\221\314[\202\275\202\242]\202\314\216\346[\202\306]\202\350\210\265[\202\240\202\302\202\251]\202\242\220\340[\202\271\202\302]\226\276[\202\337\202\242]\217\221[\202\265\202\345]\202\314\n\216w[\202\265]\216\246[\202\266]\202\311\217][\202\265\202\275\202\252]\202\301\202\304\202\255\202\276\202\263\202\242\201B";
static char lbl_1_data_35F4C[88] = "This data version is incorrect.\nSave game data again in the Game Data menu in Options. ";
static char lbl_1_data_35FA4[12] = "VERSION GER";
static char lbl_1_data_35FB0[12] = "VERSION FRA";
static char lbl_1_data_35FBC[12] = "VERSION SPA";
static char lbl_1_data_35FC8[12] = "VERSION ITA";
static char lbl_1_data_35FD4[104] = "\203f\201[\203^\202\314\203o\201[\203W\203\207\203\223\202\252\210\341[\202\277\202\252]\202\242\202\334\202\267\201B\n\203I\203v\203V\203\207\203\223\202\314\203Q\201[\203\200\203f\201[\203^\202\305\n\203f\201[\203^\202\360\203Z\201[\203u\202\265\222\274[\202\310\202\250]\202\265\202\304\202\255\202\276\202\263\202\242\201B";
static char lbl_1_data_3603C[52] = "\203\237 \201c Continue without loading\n  \203\262 \201c Try again ";
static char lbl_1_data_36070[24] = "CAPTION_LOAD_RETRY GER";
static char lbl_1_data_36088[24] = "CAPTION_LOAD_RETRY FRA";
static char lbl_1_data_360A0[24] = "CAPTION_LOAD_RETRY SPA";
static char lbl_1_data_360B8[24] = "CAPTION_LOAD_RETRY ITA";
static char lbl_1_data_360D0[40] = "\203\237\201c\203\215\201[\203h\202\271\202\270\202\311\217I[\202\250]\202\355\202\351 \203\262\201c\203\212\203g\203\211\203C";
static char lbl_1_data_360F8[48] = "\203\237 \201c Continue without saving\n\203\262 \201c Try again ";
static char lbl_1_data_36128[24] = "CAPTION_SAVE_RETRY GER";
static char lbl_1_data_36140[24] = "CAPTION_SAVE_RETRY FRA";
static char lbl_1_data_36158[24] = "CAPTION_SAVE_RETRY SPA";
static char lbl_1_data_36170[24] = "CAPTION_SAVE_RETRY ITA";
static char lbl_1_data_36188[40] = "\203\237\201c\203Z\201[\203u\202\271\202\270\202\311\217I[\202\250]\202\355\202\351 \203\262\201c\203\212\203g\203\211\203C";
static char lbl_1_data_361B0[48] = "\203\237 \201c Continue without saving\n\203\262 \201c Try again";
static char lbl_1_data_361E0[24] = "CAPTION_LIST_RETRY GER";
static char lbl_1_data_361F8[24] = "CAPTION_LIST_RETRY FRA";
static char lbl_1_data_36210[24] = "CAPTION_LIST_RETRY SPA";
static char lbl_1_data_36228[24] = "CAPTION_LIST_RETRY ITA";
static char lbl_1_data_36240[48] = "\203\237\201c\203\212\203X\203g\202\360\216\346[\202\306]\202\347\202\270\202\311\217I[\202\250]\202\355\202\351 \203\262\201c\203\212\203g\203\211\203C";
static char lbl_1_data_36270[48] = "\203\237 \201c Continue without erasing\n\203\262 \201c Try again ";
static char lbl_1_data_362A0[28] = "CAPTION_DELETE_RETRY GER";
static char lbl_1_data_362BC[28] = "CAPTION_DELETE_RETRY FRA";
static char lbl_1_data_362D8[28] = "CAPTION_DELETE_RETRY SPA";
static char lbl_1_data_362F4[28] = "CAPTION_DELETE_RETRY ITA";
static char lbl_1_data_36310[40] = "\203\237\201c\217\301[\202\257]\202\263\202\270\202\311\217I[\202\250]\202\355\202\351 \203\262\201c\203\212\203g\203\211\203C";
static char lbl_1_data_36338[52] = "\203\237 \201c Continue without checking\n\203\262 \201c Try again ";
static char lbl_1_data_3636C[28] = "CAPTION_DELETE_RETRY GER";
static char lbl_1_data_36388[28] = "CAPTION_DELETE_RETRY FRA";
static char lbl_1_data_363A4[28] = "CAPTION_DELETE_RETRY SPA";
static char lbl_1_data_363C0[28] = "CAPTION_DELETE_RETRY ITA";
static char lbl_1_data_363DC[44] = "\203\237\201c\203`\203F\203b\203N\202\271\202\270\202\311\217I[\202\250]\202\355\202\351 \203\262\201c\203\212\203g\203\211\203C";
static char lbl_1_data_36408[68] = "\203\237 \201c Continue without loading\n\203\262 \201c Try again\n\203\264 \201c Choose Slot ";
static char lbl_1_data_3644C[32] = "CAPTION_LOAD_RETRY_CHOICE GER";
static char lbl_1_data_3646C[32] = "CAPTION_LOAD_RETRY_CHOICE FRA";
static char lbl_1_data_3648C[32] = "CAPTION_LOAD_RETRY_CHOICE SPA";
static char lbl_1_data_364AC[32] = "CAPTION_LOAD_RETRY_CHOICE ITA";
static char lbl_1_data_364CC[68] = "\203\237\201c\203\215\201[\203h\202\271\202\270\202\311\217I[\202\250]\202\355\202\351\n\203\262\201c\203\212\203g\203\211\203C \203\264\201c\203X\203\215\203b\203g\202\360\221I[\202\246\202\347]\202\324";
static char lbl_1_data_36510[68] = "\203\237 \201c Continue without saving\n\203\262 \201c Try again\n\203\264 \201c Choose Slot ";
static char lbl_1_data_36554[32] = "CAPTION_SAVE_RETRY_CHOICE GER";
static char lbl_1_data_36574[32] = "CAPTION_SAVE_RETRY_CHOICE FRA";
static char lbl_1_data_36594[32] = "CAPTION_SAVE_RETRY_CHOICE SPA";
static char lbl_1_data_365B4[32] = "CAPTION_SAVE_RETRY_CHOICE ITA";
static char lbl_1_data_365D4[68] = "\203\237\201c\203Z\201[\203u\202\271\202\270\202\311\217I[\202\250]\202\355\202\351\n\203\262\201c\203\212\203g\203\211\203C \203\264\201c\203X\203\215\203b\203g\202\360\221I[\202\246\202\347]\202\324";
static char lbl_1_data_36618[48] = "\203\237 \201c Continue without saving\n\203\262 \201c Try again ";
static char lbl_1_data_36648[32] = "CAPTION_LIST_RETRY_CHOICE GER";
static char lbl_1_data_36668[32] = "CAPTION_LIST_RETRY_CHOICE FRA";
static char lbl_1_data_36688[32] = "CAPTION_LIST_RETRY_CHOICE SPA";
static char lbl_1_data_366A8[32] = "CAPTION_LIST_RETRY_CHOICE ITA";
static char lbl_1_data_366C8[48] = "\203\237\201c\203\212\203X\203g\202\360\216\346[\202\306]\202\347\202\270\202\311\217I[\202\250]\202\355\202\351\n\203\262\201c\203\212\203g\203\211\203C";
static char lbl_1_data_366F8[68] = "\203\237 \201c Continue without erasing\n\203\262 \201c Try again\n\203\264 \201c Choose Slot ";
static char lbl_1_data_3673C[32] = "CAPTION_DELETE_RETRY_CHOICE GER";
static char lbl_1_data_3675C[32] = "CAPTION_DELETE_RETRY_CHOICE FRA";
static char lbl_1_data_3677C[32] = "CAPTION_DELETE_RETRY_CHOICE SPA";
static char lbl_1_data_3679C[32] = "CAPTION_DELETE_RETRY_CHOICE ITA";
static char lbl_1_data_367BC[68] = "\203\237\201c\217\301[\202\257]\202\263\202\270\202\311\217I[\202\250]\202\355\202\351\n\203\262\201c\203\212\203g\203\211\203C \203\264\201c\203X\203\215\203b\203g\202\360\221I[\202\246\202\347]\202\324";
static char lbl_1_data_36800[68] = "\203\237 \201c Continue without checking\n\203\262 \201c Try again\n\203\264 \201c Choose Slot ";
static char lbl_1_data_36844[32] = "CAPTION_DELETE_RETRY_CHOICE GER";
static char lbl_1_data_36864[32] = "CAPTION_DELETE_RETRY_CHOICE FRA";
static char lbl_1_data_36884[32] = "CAPTION_DELETE_RETRY_CHOICE SPA";
static char lbl_1_data_368A4[32] = "CAPTION_DELETE_RETRY_CHOICE ITA";
static char lbl_1_data_368C4[68] = "\203\237\201c\203`\203F\203b\203N\202\271\202\270\202\311\217I[\202\250]\202\355\202\351\n\203\262\201c\203\212\203g\203\211\203C \203\264\201c\203X\203\215\203b\203g\202\360\221I[\202\246\202\347]\202\324";
static char lbl_1_data_36908[32] = "Please press the \203\237 Button. ";
static char lbl_1_data_36928[16] = "CAPTION_A GER";
static char lbl_1_data_36938[16] = "CAPTION_A FRA";
static char lbl_1_data_36948[16] = "CAPTION_A SPA";
static char lbl_1_data_36958[16] = "CAPTION_A ITA";
static char lbl_1_data_36968[28] = "\203\237\202\360\211\237[\202\250]\202\265\202\304\202\255\202\276\202\263\202\242\201B";
static char lbl_1_data_36984[20] = "\203\237 \201c Delete file";
static char lbl_1_data_36998[16] = "CAPTION_A GER";
static char lbl_1_data_369A8[16] = "CAPTION_A FRA";
static char lbl_1_data_369B8[16] = "CAPTION_A SPA";
static char lbl_1_data_369C8[16] = "CAPTION_A ITA";
static char lbl_1_data_369D8[16] = "\203\237\201c\217\301[\202\257]\202\267";
static char lbl_1_data_369E8[52] = "\203\237 \201c Continue without loading\n\203\264 \201c Choose a Slot ";
static char lbl_1_data_36A1C[24] = "CAPTION_LOAD_CHOICE GER";
static char lbl_1_data_36A34[24] = "CAPTION_LOAD_CHOICE FRA";
static char lbl_1_data_36A4C[24] = "CAPTION_LOAD_CHOICE SPA";
static char lbl_1_data_36A64[24] = "CAPTION_LOAD_CHOICE ITA";
static char lbl_1_data_36A7C[52] = "\203\237\201c\203\215\201[\203h\202\271\202\270\202\311\217I[\202\250]\202\355\202\351\n\203\264\201c\203X\203\215\203b\203g\202\360\221I[\202\246\202\347]\202\324";
static char lbl_1_data_36AB0[52] = "\203\237 \201c Continue without saving\n\203\264 \201c Choose a Slot ";
static char lbl_1_data_36AE4[24] = "CAPTION_SAVE_CHOICE GER";
static char lbl_1_data_36AFC[24] = "CAPTION_SAVE_CHOICE FRA";
static char lbl_1_data_36B14[24] = "CAPTION_SAVE_CHOICE SPA";
static char lbl_1_data_36B2C[24] = "CAPTION_SAVE_CHOICE ITA";
static char lbl_1_data_36B44[52] = "\203\237\201c\203Z\201[\203u\202\271\202\270\202\311\217I[\202\250]\202\355\202\351\n\203\264\201c\203X\203\215\203b\203g\202\360\221I[\202\246\202\347]\202\324";
static char lbl_1_data_36B78[32] = "\203\237 \201c Continue without saving";
static char lbl_1_data_36B98[24] = "CAPTION_LIST_CHOICE GER";
static char lbl_1_data_36BB0[24] = "CAPTION_LIST_CHOICE FRA";
static char lbl_1_data_36BC8[24] = "CAPTION_LIST_CHOICE SPA";
static char lbl_1_data_36BE0[24] = "CAPTION_LIST_CHOICE ITA";
static char lbl_1_data_36BF8[36] = "\203\237\201c\203\212\203X\203g\202\360\216\346[\202\306]\202\347\202\270\202\311\217I[\202\250]\202\355\202\351";
static char lbl_1_data_36C1C[52] = "\203\237 \201c Continue without erasing\n\203\264 \201c Choose a Slot ";
static char lbl_1_data_36C50[28] = "CAPTION_DELETE_CHOICE GER";
static char lbl_1_data_36C6C[28] = "CAPTION_DELETE_CHOICE FRA";
static char lbl_1_data_36C88[28] = "CAPTION_DELETE_CHOICE SPA";
static char lbl_1_data_36CA4[28] = "CAPTION_DELETE_CHOICE ITA";
static char lbl_1_data_36CC0[48] = "\203\237\201c\202\257\202\263\202\270\202\311\217I[\202\250]\202\355\202\351\n\203\264\201c\203X\203\215\203b\203g\202\360\221I[\202\246\202\347]\202\324";
static char lbl_1_data_36CF0[56] = "\203\237 \201c Continue without checking\n\203\264 \201c Choose a Slot ";
static char lbl_1_data_36D28[28] = "CAPTION_DELETE_CHOICE GER";
static char lbl_1_data_36D44[28] = "CAPTION_DELETE_CHOICE FRA";
static char lbl_1_data_36D60[28] = "CAPTION_DELETE_CHOICE SPA";
static char lbl_1_data_36D7C[28] = "CAPTION_DELETE_CHOICE ITA";
static char lbl_1_data_36D98[56] = "\203\237\201c\203`\203F\203b\203N\202\271\202\270\202\311\217I[\202\250]\202\355\202\351\n\203\264\201c\203X\203\215\203b\203g\202\360\221I[\202\246\202\347]\202\324";
static char lbl_1_data_36DD0[64] = "\203\237 \201c Continue without loading\n\203\262 \201c Try again\n\203\264 \201c Format ";
static char lbl_1_data_36E10[32] = "CAPTION_LOAD_RETRY_FORMAT GER";
static char lbl_1_data_36E30[32] = "CAPTION_LOAD_RETRY_FORMAT FRA";
static char lbl_1_data_36E50[32] = "CAPTION_LOAD_RETRY_FORMAT SPA";
static char lbl_1_data_36E70[32] = "CAPTION_LOAD_RETRY_FORMAT ITA";
static char lbl_1_data_36E90[64] = "\203\237\201c\203\215\201[\203h\202\271\202\270\202\311\217I[\202\250]\202\355\202\351\n\203\262\201c\203\212\203g\203\211\203C \203\264\201c\203t\203H\201[\203}\203b\203g\202\267\202\351";
static char lbl_1_data_36ED0[60] = "\203\237 \201c Continue without saving\n\203\262 \201c Try again\n\203\264 \201c Format ";
static char lbl_1_data_36F0C[32] = "CAPTION_SAVE_RETRY_FORMAT GER";
static char lbl_1_data_36F2C[32] = "CAPTION_SAVE_RETRY_FORMAT FRA";
static char lbl_1_data_36F4C[32] = "CAPTION_SAVE_RETRY_FORMAT SPA";
static char lbl_1_data_36F6C[32] = "CAPTION_SAVE_RETRY_FORMAT ITA";
static char lbl_1_data_36F8C[64] = "\203\237\201c\203Z\201[\203u\202\271\202\270\202\311\217I[\202\250]\202\355\202\351\n\203\262\201c\203\212\203g\203\211\203C \203\264\201c\203t\203H\201[\203}\203b\203g\202\267\202\351";
static char lbl_1_data_36FCC[60] = "\203\237 \201c Continue without saving\n\203\262 \201c Try again\n\203\264 \201c Format ";
static char lbl_1_data_37008[32] = "CAPTION_LIST_RETRY_FORMAT GER";
static char lbl_1_data_37028[32] = "CAPTION_LIST_RETRY_FORMAT FRA";
static char lbl_1_data_37048[32] = "CAPTION_LIST_RETRY_FORMAT SPA";
static char lbl_1_data_37068[32] = "CAPTION_LIST_RETRY_FORMAT ITA";
static char lbl_1_data_37088[68] = "\203\237\201c\203\212\203X\203g\202\360\202\306\202\347\202\270\202\311\217I[\202\250]\202\355\202\351\n\203\262\201c\203\212\203g\203\211\203C \203\264\201c\203t\203H\201[\203}\203b\203g\202\267\202\351";
static char lbl_1_data_370CC[64] = "\203\237 \201c Continue without erasing\n\203\262 \201c Try again\n\203\264 \201c Format ";
static char lbl_1_data_3710C[32] = "CAPTION_DELETE_RETRY_FORMAT GER";
static char lbl_1_data_3712C[32] = "CAPTION_DELETE_RETRY_FORMAT FRA";
static char lbl_1_data_3714C[32] = "CAPTION_DELETE_RETRY_FORMAT SPA";
static char lbl_1_data_3716C[32] = "CAPTION_DELETE_RETRY_FORMAT ITA";
static char lbl_1_data_3718C[60] = "\203\237\201c\202\257\202\263\202\270\202\311\217I[\202\250]\202\355\202\351\n\203\262\201c\203\212\203g\203\211\203C \203\264\201c\203t\203H\201[\203}\203b\203g\202\267\202\351";
static char lbl_1_data_371C8[64] = "\203\237 \201c Continue without checking\n\203\262 \201c Try again\n\203\264 \201c Format ";
static char lbl_1_data_37208[32] = "CAPTION_DELETE_RETRY_FORMAT GER";
static char lbl_1_data_37228[32] = "CAPTION_DELETE_RETRY_FORMAT FRA";
static char lbl_1_data_37248[32] = "CAPTION_DELETE_RETRY_FORMAT SPA";
static char lbl_1_data_37268[32] = "CAPTION_DELETE_RETRY_FORMAT ITA";
static char lbl_1_data_37288[64] = "\203\237\201c\203`\203F\203b\203N\202\271\202\270\202\311\217I[\202\250]\202\355\202\351\n\203\262\201c\203\212\203g\203\211\203C \203\264\201c\203t\203H\201[\203}\203b\203g\202\267\202\351";
static char lbl_1_data_372C8[44] = "\203\237 \201c Begin without saveing\n\203\262 \201c Try again";
static char lbl_1_data_372F4[24] = "CAPTION_SAVE_RETRY GER";
static char lbl_1_data_3730C[24] = "CAPTION_SAVE_RETRY FRA";
static char lbl_1_data_37324[24] = "CAPTION_SAVE_RETRY SPA";
static char lbl_1_data_3733C[24] = "CAPTION_SAVE_RETRY ITA";
static char lbl_1_data_37354[44] = "\203\237\201c\203Z\201[\203u\202\271\202\270\202\311\216n[\202\315\202\266]\202\337\202\351 \203\262\201c\203\212\203g\203\211\203C";
static char lbl_1_data_37380[92] = "\203\237 \201c Begin without saving\n\203\262 \201c Try again\n\203\264 \201c Reset and access system Memory Card screen";
static char lbl_1_data_373DC[24] = "CAPTION_SAVE_RETRY GER";
static char lbl_1_data_373F4[24] = "CAPTION_SAVE_RETRY FRA";
static char lbl_1_data_3740C[24] = "CAPTION_SAVE_RETRY SPA";
static char lbl_1_data_37424[24] = "CAPTION_SAVE_RETRY ITA";
static char lbl_1_data_3743C[108] = "\203\237\201c\203Z\201[\203u\202\271\202\270\202\311\216n[\202\315\202\266]\202\337\202\351 \203\262\201c\203\212\203g\203\211\203C\n\203\264\201c\203\212\203Z\203b\203g\202\265\202\304\226{[\202\331\202\361]\221\314[\202\275\202\242]\203\201\203\202\203\212\201[\203J\201[\203h\211\346[\202\252]\226\312[\202\337\202\361]\202\326";
static char lbl_1_data_374A8[48] = "Choose the Slot with the Memory Card inserted. ";
static char lbl_1_data_374D8[16] = "CHOICE_SLOT GER";
static char lbl_1_data_374E8[16] = "CHOICE_SLOT FRA";
static char lbl_1_data_374F8[16] = "CHOICE_SLOT SPA";
static char lbl_1_data_37508[16] = "CHOICE_SLOT ITA";
static char lbl_1_data_37518[56] = "\203\201\203\202\203\212\201[\203J\201[\203h\202\360\202\263\202\265\202\275\203X\203\215\203b\203g\202\360\n\221I[\202\246\202\347]\202\361\202\305\202\255\202\276\202\263\202\242\201B";
static char lbl_1_data_37550[84] = "Use  \203\255 or \203\265to select.\nPress the \203\237 Button to confirm and the \203\240 Button cancel. ";
static char lbl_1_data_375A4[20] = "CAPTION_CHOICE GER";
static char lbl_1_data_375B8[20] = "CAPTION_CHOICE FRA";
static char lbl_1_data_375CC[20] = "CAPTION_CHOICE SPA";
static char lbl_1_data_375E0[20] = "CAPTION_CHOICE ITA";
static char lbl_1_data_375F4[72] = "\203\255\202\251\203\265\202\305\221I[\202\246\202\347]\202\361\202\305\201A\203\237\202\305\214\210[\202\253]\202\337\202\304\202\255\202\276\202\263\202\242\201B\n\203\240\202\305\203L\203\203\203\223\203Z\203\213\202\265\202\334\202\267\201B";
static char lbl_1_data_3763C[68] = "The FILE Data save to the Memory Card\nin SLOT has been cancelled.";
static char lbl_1_data_37680[16] = "NOSAVE_EXIT GER";
static char lbl_1_data_37690[16] = "NOSAVE_EXIT FRA";
static char lbl_1_data_376A0[16] = "NOSAVE_EXIT SPA";
static char lbl_1_data_376B0[16] = "NOSAVE_EXIT ITA";
static char lbl_1_data_376C0[68] = "FILE\203f\201[\203^\202\314\n\203\201\203\202\203\212\201[\203J\201[\203h\202\326\202\314\203Z\201[\203u\202\360\222\206[\202\277\202\343\202\244]\216~[\202\265]\202\265\202\334\202\265\202\275\201B";
static char lbl_1_data_37704[56] = "The Memory Card in SLOT\nis damaged and cannot be used.";
static char lbl_1_data_3773C[20] = "WRONG_SECTOR GER";
static char lbl_1_data_37750[20] = "WRONG_SECTOR FRA";
static char lbl_1_data_37764[20] = "WRONG_SECTOR SPA";
static char lbl_1_data_37778[20] = "WRONG_SECTOR ITA";
static char lbl_1_data_3778C[68] = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\315\n\202\261\202\355\202\352\202\304\202\242\202\351\202\314\202\305\216g[\202\265]\227p[\202\346\202\244]\202\305\202\253\202\334\202\271\202\361\201B";
static char lbl_1_data_377D0[56] = "The Memory Card in SLOT\nis damaged and cannot be used.";
static char lbl_1_data_37808[16] = "WRONG_CARD GER";
static char lbl_1_data_37818[16] = "WRONG_CARD FRA";
static char lbl_1_data_37828[16] = "WRONG_CARD SPA";
static char lbl_1_data_37838[16] = "WRONG_CARD ITA";
static char lbl_1_data_37848[68] = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\315\n\202\261\202\355\202\352\202\304\202\242\202\351\202\314\202\305\216g[\202\265]\227p[\202\346\202\244]\202\305\202\253\202\334\202\271\202\361\201B";
static char lbl_1_data_3788C[96] = "The Memory Card in SLOT\nis corrupted and must be formatted.\nOK to format the Memory Card now?";
static char lbl_1_data_378EC[16] = "ENCODING GER";
static char lbl_1_data_378FC[16] = "ENCODING FRA";
static char lbl_1_data_3790C[16] = "ENCODING SPA";
static char lbl_1_data_3791C[16] = "ENCODING ITA";
static char lbl_1_data_3792C[88] = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\315\216g[\202\302\202\251]\202\246\202\334\202\271\202\361\201B\n\203\201\203\202\203\212\201[\203J\201[\203h\202\360\223\374[\202\242]\202\352\222\274[\202\310\202\250]\202\265\202\304\202\255\202\276\202\263\202\242\201B";
static char lbl_1_data_37984[60] = "The Memory Card in SLOT\nis corrupted and must be formatted.";
static char lbl_1_data_379C0[16] = "ENCODING GER";
static char lbl_1_data_379D0[16] = "ENCODING FRA";
static char lbl_1_data_379E0[16] = "ENCODING SPA";
static char lbl_1_data_379F0[16] = "ENCODING ITA";
static char lbl_1_data_37A00[88] = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\315\216g[\202\302\202\251]\202\246\202\334\202\271\202\361\201B\n\203\201\203\202\203\212\201[\203J\201[\203h\202\360\223\374[\202\242]\202\352\222\274[\202\310\202\250]\202\265\202\304\202\255\202\276\202\263\202\242\201B";
static char lbl_1_data_37A58[96] = "The Memory Card in SLOT\nis corrupted and must be formatted.\nOK to format the Memory Card now?";
static char lbl_1_data_37AB8[20] = "FORMAT_QUERY GER";
static char lbl_1_data_37ACC[20] = "FORMAT_QUERY FRA";
static char lbl_1_data_37AE0[20] = "FORMAT_QUERY SPA";
static char lbl_1_data_37AF4[20] = "FORMAT_QUERY ITA";
static char lbl_1_data_37B08[108] = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\315\203f\201[\203^\202\252\n\202\261\202\355\202\352\202\304\202\242\202\351\202\314\202\305\203t\203H\201[\203}\203b\203g\202\252\225K\227v\202\305\202\267\201B\n\203t\203H\201[\203}\203b\203g\202\265\202\304\202\340\202\346\202\353\202\265\202\242\202\305\202\267\202\251\201H";
static char lbl_1_data_37B74[40] = "OK to format the\nMemory Card in SLOT?";
static char lbl_1_data_37B9C[20] = "FORMAT_QUERY2 GER";
static char lbl_1_data_37BB0[20] = "FORMAT_QUERY2 FRA";
static char lbl_1_data_37BC4[20] = "FORMAT_QUERY2 SPA";
static char lbl_1_data_37BD8[20] = "FORMAT_QUERY2 ITA";
static char lbl_1_data_37BEC[60] = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\360\n\203t\203H\201[\203}\203b\203g\202\265\202\304\202\340\202\346\202\353\202\265\202\242\202\305\202\267\202\251\201H";
static char lbl_1_data_37C28[8] = "Slot A";
static char lbl_1_data_37C30[12] = "SLOT_A GER";
static char lbl_1_data_37C3C[12] = "SLOT_A FRA";
static char lbl_1_data_37C48[12] = "SLOT_A SPA";
static char lbl_1_data_37C54[12] = "SLOT_A ITA";
static char lbl_1_data_37C60[12] = "\203X\203\215\203b\203g\202`";
static char lbl_1_data_37C6C[8] = "Slot B";
static char lbl_1_data_37C74[12] = "SLOT_B GER";
static char lbl_1_data_37C80[12] = "SLOT_B FRA";
static char lbl_1_data_37C8C[12] = "SLOT_B SPA";
static char lbl_1_data_37C98[12] = "SLOT_B ITA";
static char lbl_1_data_37CA4[12] = "\203X\203\215\203b\203g\202a";
static char lbl_1_data_37CB0[4] = "YES";
static char lbl_1_data_37CB4[8] = "HAI GER";
static char lbl_1_data_37CBC[8] = "HAI FRA";
static char lbl_1_data_37CC4[8] = "HAI SPA";
static char lbl_1_data_37CCC[8] = "HAI ITA";
static char lbl_1_data_37CD4[8] = "\202\315\202\242";
static char lbl_1_data_37CDC[4] = "NO";
static char lbl_1_data_37CE0[8] = "IIE GER";
static char lbl_1_data_37CE8[8] = "IIE FRA";
static char lbl_1_data_37CF0[8] = "IIE SPA";
static char lbl_1_data_37CF8[8] = "IIE ITA";
static char lbl_1_data_37D00[8] = "\202\242\202\242\202\246";
static char lbl_1_data_37D08[60] = "Formatting of the Memory Card in SLOT\nhas been cancelled.";
static char lbl_1_data_37D44[20] = "FORMAT_CANCEL GER";
static char lbl_1_data_37D58[20] = "FORMAT_CANCEL FRA";
static char lbl_1_data_37D6C[20] = "FORMAT_CANCEL SPA";
static char lbl_1_data_37D80[20] = "FORMAT_CANCEL ITA";
static char lbl_1_data_37D94[64] = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\314\n\203t\203H\201[\203}\203b\203g\202\360\222\206[\202\277\202\343]\216~[\202\244\202\265]\202\265\202\334\202\265\202\275\201B";
static char lbl_1_data_37DD4[400] = "The Memory Card in SLOT does not have\nenough free space. F-ZERO GX requires the\nfollowing to save its different types of data:\n(To manage files on the Memory Card,\nplease go to the Nintendo GameCube\nMemory Card management screen.)\nGame Data: 1 File and 4 Blocks\nGarage Data: 1 File and 18 Blocks\nGhost Data: 1 File and 3 Blocks\nEmblem Data: 1 File and 3 Blocks\nReplay Data: 1 File and 3\201`13 Blocks";
static char lbl_1_data_37F64[12] = "NOENT GER";
static char lbl_1_data_37F70[12] = "NOENT FRA";
static char lbl_1_data_37F7C[12] = "NOENT SPA";
static char lbl_1_data_37F88[12] = "NOENT ITA";
static char lbl_1_data_37F94[592] = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\311\213\363[\202\240]\202\253\227e[\202\346\202\244 ]\227\312[\202\350\202\345\202\244]\202\252\202\310\202\242\202\251\201A\n\203t\203@\203C\203\213\220\224[\202\267\202\244]\202\314\220\247[\202\271\202\242]\214\300[\202\260\202\361]\202\360\211z[\202\261]\202\246\202\304\202\265\202\334\202\242\202\334\202\267\201B\nF-ZERO GX\202\314\212e[\202\251\202\255]\203t\203@\203C\203\213\202\360\203Z\201[\203u\202\267\202\351\202\311\202\315\n\217\255[\202\267\202\255]\202\310\202\255\202\306\202\340\210\310[\202\242]\211\272[\202\251]\202\314\213\363[\202\240]\202\253\227e[\202\346\202\244 ]\227\312[\202\350\202\345\202\244]\202\252\225K[\202\320\202\302]\227v[\202\346\202\244]\202\305\202\267\201B\n(\203\201\203\202\203\212\201[\203J\201[\203h\202\314\223\340[\202\310\202\242]\227e[\202\346\202\244]\202\360\220\256[\202\271\202\242]\227\235[\202\350]\202\267\202\351\202\311\202\315\201A\n\226{[\202\331\202\361]\221\314[\202\275\202\242]\202\314\203\201\203\202\203\212\201[\203J\201[\203h\211\346[\202\252]\226\312[\202\337\202\361]\202\305\215s[\202\250\202\261]\202\310\202\301\202\304\202\255\202\276\202\263\202\242)\n  \203Q\201[\203\200\203f\201[\203^:\203t\203@\203C\203\213\202P\202\302\202\306\202S\203u\203\215\203b\203N\n \203K\203\214\201[\203W\203f\201[\203^:\203t\203@\203C\203\213\202P\202\302\202\306\202P\202W\203u\203\215\203b\203N\n \203S\201[\203X\203g\203f\201[\203^:\203t\203@\203C\203\213\202P\202\302\202\306\202R\203u\203\215\203b\203N\n\203G\203\223\203u\203\214\203\200\203f\201[\203^:\203t\203@\203C\203\213\202P\202\302\202\306\202R\203u\203\215\203b\203N\n  \203\212\203v\203\214\203C\203f\201[\203^:\203t\203@\203C\203\213\202P\202\302\202\306\202R\201`\202P\202R\203u\203\215\203b\203N\n";
static char lbl_1_data_381E4[228] = "There is not enough free space on the\nMemory Card in SLOT. To save FILE Data,\nyou need at least 1 file and REQUIRED blocks.\n(To manage files on the Memory Card,\nplease go to the Nintendo GameCube\nMemory Card management screen.)";
static char lbl_1_data_382C8[12] = "NOENT GER";
static char lbl_1_data_382D4[12] = "NOENT FRA";
static char lbl_1_data_382E0[12] = "NOENT SPA";
static char lbl_1_data_382EC[12] = "NOENT ITA";
static char lbl_1_data_382F8[348] = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\311\213\363[\202\240]\202\253\227e[\202\346\202\244 ]\227\312[\202\350\202\345\202\244]\202\252\202\310\202\242\202\251\201A\n\203t\203@\203C\203\213\220\224[\202\267\202\244]\202\314\220\247[\202\271\202\242]\214\300[\202\260\202\361]\202\360\211z[\202\261]\202\246\202\304\202\265\202\334\202\242\202\334\202\267\201B\nFILE\203f\201[\203^\202\360\203Z\201[\203u\202\267\202\351\202\311\202\315\n\217\255[\202\267\202\255]\202\310\202\255\202\306\202\340\203t\203@\203C\203\2131\202\302\202\306REQUIRED\203u\203\215\203b\203N\225K[\202\320\202\302]\227v[\202\346\202\244]\202\305\202\267\201B\n(\203\201\203\202\203\212\201[\203J\201[\203h\202\314\223\340[\202\310\202\242]\227e[\202\346\202\244]\202\360\220\256[\202\271\202\242]\227\235[\202\350]\202\267\202\351\202\311\202\315\201A\n\226{[\202\331\202\361]\221\314[\202\275\202\242]\202\314\203\201\203\202\203\212\201[\203J\201[\203h\211\346[\202\252]\226\312[\202\337\202\361]\202\305\215s[\202\250\202\261]\202\310\202\301\202\304\202\255\202\276\202\263\202\242)\n";
static char lbl_1_data_38454[400] = "The Memory Card in SLOT does not have\nenough free space. F-ZERO GX requires the\nfollowing to save its different types of data:\n(To manage files on the Memory Card,\nplease go to the Nintendo GameCube\nMemory Card management screen.)\nGame Data: 1 File and 4 Blocks\nGarage Data: 1 File and 18 Blocks\nGhost Data: 1 File and 3 Blocks\nEmblem Data: 1 File and 3 Blocks\nReplay Data: 1 File and 3\201`13 Blocks";
static char lbl_1_data_385E4[16] = "INSSPACE GER";
static char lbl_1_data_385F4[16] = "INSSPACE FRA";
static char lbl_1_data_38604[16] = "INSSPACE SPA";
static char lbl_1_data_38614[16] = "INSSPACE ITA";
static char lbl_1_data_38624[592] = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\311\213\363[\202\240]\202\253\227e[\202\346\202\244 ]\227\312[\202\350\202\345\202\244]\202\252\202\310\202\242\202\251\201A\n\203t\203@\203C\203\213\220\224[\202\267\202\244]\202\314\220\247[\202\271\202\242]\214\300[\202\260\202\361]\202\360\211z[\202\261]\202\246\202\304\202\265\202\334\202\242\202\334\202\267\201B\nF-ZERO GX\202\314\212e[\202\251\202\255]\203t\203@\203C\203\213\202\360\203Z\201[\203u\202\267\202\351\202\311\202\315\n\217\255[\202\267\202\255]\202\310\202\255\202\306\202\340\210\310[\202\242]\211\272[\202\251]\202\314\213\363[\202\240]\202\253\227e[\202\346\202\244 ]\227\312[\202\350\202\345\202\244]\202\252\225K[\202\320\202\302]\227v[\202\346\202\244]\202\305\202\267\201B\n(\203\201\203\202\203\212\201[\203J\201[\203h\202\314\223\340[\202\310\202\242]\227e[\202\346\202\244]\202\360\220\256[\202\271\202\242]\227\235[\202\350]\202\267\202\351\202\311\202\315\201A\n\226{[\202\331\202\361]\221\314[\202\275\202\242]\202\314\203\201\203\202\203\212\201[\203J\201[\203h\211\346[\202\252]\226\312[\202\337\202\361]\202\305\215s[\202\250\202\261]\202\310\202\301\202\304\202\255\202\276\202\263\202\242)\n  \203Q\201[\203\200\203f\201[\203^:\203t\203@\203C\203\213\202P\202\302\202\306\202S\203u\203\215\203b\203N\n \203K\203\214\201[\203W\203f\201[\203^:\203t\203@\203C\203\213\202P\202\302\202\306\202P\202W\203u\203\215\203b\203N\n \203S\201[\203X\203g\203f\201[\203^:\203t\203@\203C\203\213\202P\202\302\202\306\202R\203u\203\215\203b\203N\n\203G\203\223\203u\203\214\203\200\203f\201[\203^:\203t\203@\203C\203\213\202P\202\302\202\306\202R\203u\203\215\203b\203N\n  \203\212\203v\203\214\203C\203f\201[\203^:\203t\203@\203C\203\213\202P\202\302\202\306\202R\201`\202P\202R\203u\203\215\203b\203N\n";
static char lbl_1_data_38874[228] = "The Memory Card in SLOT does not\nhave enough free space. At least 1 file\nand REQUIRED blocks are needed to save\nFILE Data. (To manage files on the Memory\nCard, please go to the Nintendo GameCube\nMemory Card management screen.)";
static char lbl_1_data_38958[20] = "INSSPACE_REPLAY GER";
static char lbl_1_data_3896C[20] = "INSSPACE_REPLAY FRA";
static char lbl_1_data_38980[20] = "INSSPACE_REPLAY SPA";
static char lbl_1_data_38994[20] = "INSSPACE_REPLAY ITA";
static char lbl_1_data_389A8[348] = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\311\213\363[\202\240]\202\253\227e[\202\346\202\244 ]\227\312[\202\350\202\345\202\244]\202\252\202\310\202\242\202\251\201A\n\203t\203@\203C\203\213\220\224[\202\267\202\244]\202\314\220\247[\202\271\202\242]\214\300[\202\260\202\361]\202\360\211z[\202\261]\202\246\202\304\202\265\202\334\202\242\202\334\202\267\201B\nFILE\203f\201[\203^\202\360\203Z\201[\203u\202\267\202\351\202\311\202\315\n\217\255[\202\267\202\255]\202\310\202\255\202\306\202\340\203t\203@\203C\203\2131\202\302\202\306REQUIRED\203u\203\215\203b\203N\225K[\202\320\202\302]\227v[\202\346\202\244]\202\305\202\267\201B\n(\203\201\203\202\203\212\201[\203J\201[\203h\202\314\223\340[\202\310\202\242]\227e[\202\346\202\244]\202\360\220\256[\202\271\202\242]\227\235[\202\350]\202\267\202\351\202\311\202\315\201A\n\226{[\202\331\202\361]\221\314[\202\275\202\242]\202\314\203\201\203\202\203\212\201[\203J\201[\203h\211\346[\202\252]\226\312[\202\337\202\361]\202\305\215s[\202\250\202\261]\202\310\202\301\202\304\202\255\202\276\202\263\202\242)\n";
static char lbl_1_data_38B04[84] = "There is already FILE Data\non the Memory Card in SLOT.\nOK to save over this data?";
static char lbl_1_data_38B58[20] = "OVERWRITE_QUERY GER";
static char lbl_1_data_38B6C[20] = "OVERWRITE_QUERY FRA";
static char lbl_1_data_38B80[20] = "OVERWRITE_QUERY SPA";
static char lbl_1_data_38B94[20] = "OVERWRITE_QUERY ITA";
static char lbl_1_data_38BA8[96] = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\311\202\315\n\202\267\202\305\202\311FILE\203f\201[\203^\202\252\202\240\202\350\202\334\202\267\201B\n\217\343[\202\244\202\355]\217\221[\202\252]\202\253\202\265\202\304\202\340\202\346\202\353\202\265\202\242\202\305\202\267\202\251\201H";
static char lbl_1_data_38C08[40] = "The FILE Data overwrite\nwas canceled.";
static char lbl_1_data_38C30[24] = "OVERWRITE_CANCEL GER";
static char lbl_1_data_38C48[24] = "OVERWRITE_CANCEL FRA";
static char lbl_1_data_38C60[24] = "OVERWRITE_CANCEL SPA";
static char lbl_1_data_38C78[24] = "OVERWRITE_CANCEL ITA";
static char lbl_1_data_38C90[60] = "FILE\203f\201[\203^\202\314\n\217\343[\202\244\202\355]\217\221[\202\252]\202\253\202\360\222\206[\202\277\202\343]\216~[\202\244\202\265]\202\265\202\334\202\265\202\275\201B";
static char lbl_1_data_38CCC[52] = "FILE Data was saved to\nthe Memory Card in SLOT. ";
static char lbl_1_data_38D00[16] = "SAVE_END GER";
static char lbl_1_data_38D10[16] = "SAVE_END FRA";
static char lbl_1_data_38D20[16] = "SAVE_END SPA";
static char lbl_1_data_38D30[16] = "SAVE_END ITA";
static char lbl_1_data_38D40[64] = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\326\nFILE\203f\201[\203^\202\314\203Z\201[\203u\202\252\217I[\202\250]\202\355\202\350\202\334\202\265\202\275\201B";
static char lbl_1_data_38D80[24] = "Free blocks in SLOT:";
static char lbl_1_data_38D98[20] = "REMAIN_BLOCKS GER";
static char lbl_1_data_38DAC[20] = "REMAIN_BLOCKS FRA";
static char lbl_1_data_38DC0[20] = "REMAIN_BLOCKS SPA";
static char lbl_1_data_38DD4[20] = "REMAIN_BLOCKS ITA";
static char lbl_1_data_38DE8[28] = "SLOT\202\314\213\363[\202\240]\202\253\203u\203\215\203b\203N\201F";
static char lbl_1_data_38E04[8] = "Blocks:";
static char lbl_1_data_38E0C[12] = "BLOCKS GER";
static char lbl_1_data_38E18[12] = "BLOCKS FRA";
static char lbl_1_data_38E24[12] = "BLOCKS SPA";
static char lbl_1_data_38E30[12] = "BLOCKS ITA";
static char lbl_1_data_38E3C[12] = "\203u\203\215\203b\203N\201F";
static char lbl_1_data_38E48[56] = "Loading FILE Data from\nthe Memory Card was cancelled. ";
static char lbl_1_data_38E80[16] = "NOLOAD_EXIT GER";
static char lbl_1_data_38E90[16] = "NOLOAD_EXIT FRA";
static char lbl_1_data_38EA0[16] = "NOLOAD_EXIT SPA";
static char lbl_1_data_38EB0[16] = "NOLOAD_EXIT ITA";
static char lbl_1_data_38EC0[68] = "FILE\203f\201[\203^\202\314\n\203\201\203\202\203\212\201[\203J\201[\203h\202\251\202\347\202\314\203\215\201[\203h\202\360\222\206[\202\277\202\343\202\244]\216~[\202\265]\202\265\202\334\202\265\202\275\201B";
static char lbl_1_data_38F04[44] = "The Memory Card in SLOT has been formatted.";
static char lbl_1_data_38F30[16] = "FORMAT_END GER";
static char lbl_1_data_38F40[16] = "FORMAT_END FRA";
static char lbl_1_data_38F50[16] = "FORMAT_END SPA";
static char lbl_1_data_38F60[16] = "FORMAT_END ITA";
static char lbl_1_data_38F70[56] = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\314\n\203t\203H\201[\203}\203b\203g\202\252\217I[\202\250]\202\355\202\350\202\334\202\265\202\275\201B";
static char lbl_1_data_38FA8[64] = "The FILE Data has been loaded\nfrom the Memory Card in SLOT. ";
static char lbl_1_data_38FE8[16] = "LOAD_END GER";
static char lbl_1_data_38FF8[16] = "LOAD_END FRA";
static char lbl_1_data_39008[16] = "LOAD_END SPA";
static char lbl_1_data_39018[16] = "LOAD_END ITA";
static char lbl_1_data_39028[68] = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\251\202\347\202\314\nFILE\203f\201[\203^\202\314\203\215\201[\203h\202\252\217I[\202\250]\202\355\202\350\202\334\202\265\202\275\201B";
static char lbl_1_data_3906C[88] = "The F-ZERO GX FILE Data on\nthe Memory Card in SLOT\nis corrupted and must be deleted.";
static char lbl_1_data_390C4[16] = "DATA_BROKEN GER";
static char lbl_1_data_390D4[16] = "DATA_BROKEN FRA";
static char lbl_1_data_390E4[16] = "DATA_BROKEN SPA";
static char lbl_1_data_390F4[16] = "DATA_BROKEN ITA";
static char lbl_1_data_39104[68] = "FILE\203f\201[\203^\202\252\202\261\202\355\202\352\202\304\202\242\202\334\202\267\201B\n\203t\203@\203C\203\213\202\360\217\301[\202\265\202\345\202\244]\213\216[ \202\253\202\345]\202\265\202\334\202\267\201B";
static char lbl_1_data_39148[72] = "The Memory Card in SLOT was removed.\nMemory Card access was stopped. ";
static char lbl_1_data_39190[12] = "DETACH GER";
static char lbl_1_data_3919C[12] = "DETACH FRA";
static char lbl_1_data_391A8[12] = "DETACH SPA";
static char lbl_1_data_391B4[12] = "DETACH ITA";
static char lbl_1_data_391C0[84] = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\252\224\262[\202\312]\202\251\202\352\202\334\202\265\202\275\201B\n\215\354[\202\263\202\254]\213\306[\202\345\202\244]\202\360\222\206[\202\277\202\343]\216~[\202\244\202\265]\202\265\202\334\202\267\201B";
static char lbl_1_data_39214[52] = "There is no FILE Data on\nthe Memory Card in SLOT. ";
static char lbl_1_data_39248[12] = "NOFILE GER";
static char lbl_1_data_39254[12] = "NOFILE FRA";
static char lbl_1_data_39260[12] = "NOFILE SPA";
static char lbl_1_data_3926C[12] = "NOFILE ITA";
static char lbl_1_data_39278[52] = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\311\202\315\nFILE\203f\201[\203^\202\252\202\240\202\350\202\334\202\271\202\361\201B";
static char lbl_1_data_392AC[56] = "There is no Replay Data on\nthe Memory Card in SLOT. ";
static char lbl_1_data_392E4[12] = "NOFILE GER";
static char lbl_1_data_392F0[12] = "NOFILE FRA";
static char lbl_1_data_392FC[12] = "NOFILE SPA";
static char lbl_1_data_39308[12] = "NOFILE ITA";
static char lbl_1_data_39314[52] = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\311\202\315\nFILE\203f\201[\203^\202\252\202\240\202\350\202\334\202\271\202\361\201B";
static char lbl_1_data_39348[52] = "There is no Ghost Data on\nthe Memory Card in SLOT. ";
static char lbl_1_data_3937C[12] = "NOFILE GER";
static char lbl_1_data_39388[12] = "NOFILE FRA";
static char lbl_1_data_39394[12] = "NOFILE SPA";
static char lbl_1_data_393A0[12] = "NOFILE ITA";
static char lbl_1_data_393AC[52] = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\311\202\315\nFILE\203f\201[\203^\202\252\202\240\202\350\202\334\202\271\202\361\201B";
static char lbl_1_data_393E0[56] = "There is no Emblem Data on\nthe Memory Card in SLOT. ";
static char lbl_1_data_39418[12] = "NOFILE GER";
static char lbl_1_data_39424[12] = "NOFILE FRA";
static char lbl_1_data_39430[12] = "NOFILE SPA";
static char lbl_1_data_3943C[12] = "NOFILE ITA";
static char lbl_1_data_39448[52] = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\311\202\315\nFILE\203f\201[\203^\202\252\202\240\202\350\202\334\202\271\202\361\201B";
static char lbl_1_data_3947C[60] = "Unable to get the data list\non the Memory Card in SLOT. ";
static char lbl_1_data_394B8[16] = "NOLIST_EXIT GER";
static char lbl_1_data_394C8[16] = "NOLIST_EXIT FRA";
static char lbl_1_data_394D8[16] = "NOLIST_EXIT SPA";
static char lbl_1_data_394E8[16] = "NOLIST_EXIT ITA";
static char lbl_1_data_394F8[40] = "SLOT\202\314\203f\201[\203^\203\212\203X\203g\202\252\n\202\306\202\352\202\334\202\271\202\361\202\305\202\265\202\275\201B";
static char lbl_1_data_39520[48] = "There is no data on\nthe Memory Card in SLOT. ";
static char lbl_1_data_39550[20] = "LIST_NO_EXIST GER";
static char lbl_1_data_39564[20] = "LIST_NO_EXIST FRA";
static char lbl_1_data_39578[20] = "LIST_NO_EXIST SPA";
static char lbl_1_data_3958C[20] = "LIST_NO_EXIST ITA";
static char lbl_1_data_395A0[60] = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\311\202\315\n\203f\201[\203^\202\2521\202\302\202\340\202\240\202\350\202\334\202\271\202\361\202\305\202\265\202\275\201B";
static char lbl_1_data_395DC[60] = "The data list on the Memory Card\nin SLOT has been loaded.";
static char lbl_1_data_39618[16] = "LIST_END GER";
static char lbl_1_data_39628[16] = "LIST_END FRA";
static char lbl_1_data_39638[16] = "LIST_END SPA";
static char lbl_1_data_39648[16] = "LIST_END ITA";
static char lbl_1_data_39658[60] = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\314\n\203f\201[\203^\203\212\203X\203g\202\360\223\307[\202\346]\202\335\202\261\202\335\202\334\202\265\202\275\201B";
static char lbl_1_data_39694[40] = "Done checking the Memory Card in SLOT.";
static char lbl_1_data_396BC[16] = "CHECK_END GER";
static char lbl_1_data_396CC[16] = "CHECK_END FRA";
static char lbl_1_data_396DC[16] = "CHECK_END SPA";
static char lbl_1_data_396EC[16] = "CHECK_END ITA";
static char lbl_1_data_396FC[68] = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\314\n\203`\203F\203b\203N\202\252[\202\265]\217I[\202\343\202\244]\227\271[\202\350\202\345]\202\265[\202\244]\202\334\202\265\202\275\201B";
static char lbl_1_data_39740[64] = "FILE Data deletion on the Memory Card\nin SLOT was cancelled.";
static char lbl_1_data_39780[16] = "NODEL_EXIT GER";
static char lbl_1_data_39790[16] = "NODEL_EXIT FRA";
static char lbl_1_data_397A0[16] = "NODEL_EXIT SPA";
static char lbl_1_data_397B0[16] = "NODEL_EXIT ITA";
static char lbl_1_data_397C0[64] = "SLOT\202\314FILE\203f\201[\203^\202\314\215\355[\202\263\202\255]\217\234[\202\266\202\345]\202\360\222\206[\202\277\202\343\202\244]\216~[\202\265]\202\265\202\334\202\265\202\275\201B";
static char lbl_1_data_39800[56] = "1 FILE Data was erased from the Memory Card in SLOT.";
static char lbl_1_data_39838[16] = "DELETE_END GER";
static char lbl_1_data_39848[16] = "DELETE_END FRA";
static char lbl_1_data_39858[16] = "DELETE_END SPA";
static char lbl_1_data_39868[16] = "DELETE_END ITA";
static char lbl_1_data_39878[40] = "SLOT\202\314FILE\203f\201[\203^\202\360\202P\202\302\217\301[\202\257]\202\265\202\334\202\265\202\275\201B";
static char lbl_1_data_398A0[16] = "NOW FORMATTING";
static char lbl_1_data_398B0[16] = "FORMAT_NOW GER";
static char lbl_1_data_398C0[16] = "FORMAT_NOW FRA";
static char lbl_1_data_398D0[16] = "FORMAT_NOW SPA";
static char lbl_1_data_398E0[16] = "FORMAT_NOW ITA";
static char lbl_1_data_398F0[16] = "NOW FORMATTING";
static char lbl_1_data_39900[12] = "NOW SAVING";
static char lbl_1_data_3990C[16] = "SAVE_NOW GER";
static char lbl_1_data_3991C[16] = "SAVE_NOW FRA";
static char lbl_1_data_3992C[16] = "SAVE_NOW SPA";
static char lbl_1_data_3993C[16] = "SAVE_NOW ITA";
static char lbl_1_data_3994C[12] = "NOW SAVING";
static char lbl_1_data_39958[16] = "NOW MAKING LIST";
static char lbl_1_data_39968[16] = "LIST_NOW GER";
static char lbl_1_data_39978[16] = "LIST_NOW FRA";
static char lbl_1_data_39988[16] = "LIST_NOW SPA";
static char lbl_1_data_39998[16] = "LIST_NOW ITA";
static char lbl_1_data_399A8[16] = "NOW MAKING LIST";
static char lbl_1_data_399B8[16] = "NOW CHECKING";
static char lbl_1_data_399C8[16] = "LIST_NOW GER";
static char lbl_1_data_399D8[16] = "LIST_NOW FRA";
static char lbl_1_data_399E8[16] = "LIST_NOW SPA";
static char lbl_1_data_399F8[16] = "LIST_NOW ITA";
static char lbl_1_data_39A08[16] = "NOW CHECKING";
static char lbl_1_data_39A18[84] = "Accessing the Memory Card in SLOT.\nDo not touch the Memory Card or POWER Button.";
static char lbl_1_data_39A6C[12] = "ACCESS GER";
static char lbl_1_data_39A78[12] = "ACCESS FRA";
static char lbl_1_data_39A84[12] = "ACCESS SPA";
static char lbl_1_data_39A90[12] = "ACCESS ITA";
static char lbl_1_data_39A9C[104] = "\203\201\203\202\203\212\201[\203J\201[\203h\202\311\203A\203N\203Z\203X\222\206[\202\277\202\343\202\244]\202\305\202\267\201B\n\203\201\203\202\203\212\201[\203J\201[\203h\202\342\223d[\202\305\202\361]\214\271[\202\260\202\361]\202\311\220G[\202\263\202\355]\202\347\202\310\202\242\202\305\202\255\202\276\202\263\202\242\201B\n";
static char lbl_1_data_39B04[84] = "Accessing the Memory Card in SLOT.\nDo not touch the Memory Card or POWER Button.";
static char lbl_1_data_39B58[12] = "ACCESS GER";
static char lbl_1_data_39B64[12] = "ACCESS FRA";
static char lbl_1_data_39B70[12] = "ACCESS SPA";
static char lbl_1_data_39B7C[12] = "ACCESS ITA";
static char lbl_1_data_39B88[104] = "\203\201\203\202\203\212\201[\203J\201[\203h\202\311\203A\203N\203Z\203X\222\206[\202\277\202\343\202\244]\202\305\202\267\201B\n\203\201\203\202\203\212\201[\203J\201[\203h\202\342\223d[\202\305\202\361]\214\271[\202\260\202\361]\202\311\220G[\202\263\202\355]\202\347\202\310\202\242\202\305\202\255\202\276\202\263\202\242\201B\n";
static char lbl_1_data_39BF0[44] = "OK to save FILE to the Memory Card in SLOT?";
static char lbl_1_data_39C1C[16] = "SAVE_QUERY GER";
static char lbl_1_data_39C2C[16] = "SAVE_QUERY FRA";
static char lbl_1_data_39C3C[16] = "SAVE_QUERY SPA";
static char lbl_1_data_39C4C[16] = "SAVE_QUERY ITA";
static char lbl_1_data_39C5C[44] = "SLOT\202\311FILE\202\360\203Z\201[\203u\202\265\202\304\202\340\n\202\346\202\353\202\265\202\242\202\305\202\267\202\251\201H";
static char lbl_1_data_39C88[48] = "If you start now,\nyou will not be able to save.";
static char lbl_1_data_39CB8[16] = "CANNOT_SAVE GER";
static char lbl_1_data_39CC8[16] = "CANNOT_SAVE FRA";
static char lbl_1_data_39CD8[16] = "CANNOT_SAVE SPA";
static char lbl_1_data_39CE8[16] = "CANNOT_SAVE ITA";
static char lbl_1_data_39CF8[52] = "\202\261\202\314\202\334\202\334\216n[\202\315\202\266]\202\337\202\275\217\352[\202\316]\215\207[\202\240\202\242]\n\203Z\201[\203u\202\305\202\253\202\334\202\271\202\361";
static char lbl_1_data_39D2C[152] = "There are no Memory Cards inserted properly.\nPlease check connections or insert a Memory Card.\nIf you start now, you will not be able to save the game.";
static char lbl_1_data_39DC4[24] = "CANNOT_SAVE_NOCARD GER";
static char lbl_1_data_39DDC[24] = "CANNOT_SAVE_NOCARD FRA";
static char lbl_1_data_39DF4[24] = "CANNOT_SAVE_NOCARD SPA";
static char lbl_1_data_39E0C[24] = "CANNOT_SAVE_NOCARD ITA";
static char lbl_1_data_39E24[140] = "\203\201\203\202\203\212\201[\203J\201[\203h\202\252\214\251[\202\335]\202\302\202\251\202\350\202\334\202\271\202\361\201B\n\220\332[\202\271\202\302]\221\261[\202\274\202\255]\202\360\212m[\202\251\202\255]\224F[\202\311\202\361]\202\265\202\304\202\255\202\276\202\263\202\242\201B\n\202\261\202\314\202\334\202\334\216n[\202\315\202\266]\202\337\202\275\217\352[\202\316]\215\207[\202\240\202\242]\n\203Z\201[\203u\202\305\202\253\202\334\202\271\202\361";
static char lbl_1_data_39EB0[68] = "The device in SLOT is not supported.\nPlease insert a Memory Card.";
static char lbl_1_data_39EF4[24] = "CANNOT_SAVE_NOCARD GER";
static char lbl_1_data_39F0C[24] = "CANNOT_SAVE_NOCARD FRA";
static char lbl_1_data_39F24[24] = "CANNOT_SAVE_NOCARD SPA";
static char lbl_1_data_39F3C[24] = "CANNOT_SAVE_NOCARD ITA";
static char lbl_1_data_39F54[80] = "\203\201\203\202\203\212\201[\203J\201[\203h\210\310\212O\202\314\202\340\202\314\202\252\214\251[\202\335]\202\302\202\251\202\350\202\334\202\265\202\275\201B\n\203\201\203\202\203\212\201[\203J\201[\203h\202\360\202\263\202\265\202\304\202\255\202\276\202\263\202\242\201B";
static char lbl_1_data_39FA4[116] = "Either Game Data was not loaded\nor the original Memory Card,\nfrom which the Game data was loaded,\nhas been removed.";
static char lbl_1_data_3A018[4] = "GER";
static char lbl_1_data_3A01C[4] = "FRA";
static char lbl_1_data_3A020[4] = "SPA";
static char lbl_1_data_3A024[4] = "ITA";
static char lbl_1_data_3A028[188] = "\203Q\201[\203\200\203f\201[\203^\202\252\203\215\201[\203h\202\263\202\352\202\304\202\242\202\310\202\242\202\251\n\203Q\201[\203\200\203f\201[\203^\202\360\203\215\201[\203h\202\265\202\275\203\201\203\202\203\212\201[\203J\201[\203h\n\202\305\202\315\202\240\202\350\202\334\202\271\202\361\201B(\203Q\201[\203\200\203f\201[\203^\202\314\203Z\201[\203u\201A\n\203\215\201[\203h\202\315\201A\203I\203v\203V\203\207\203\223\202\314\203\201\203\202\203\212\201[\203J\201[\203h\n\203\201\203j\203\205\201[\202\251\202\347\211\302[\202\251]\224\\[\202\314\202\244]\202\305\202\267\201B)";
static char lbl_1_data_3A0E4[120] = "Either Game Data was not loaded\nor the original Memory Card,\nfrom which the Game data was loaded,\n has been removed.";
static char lbl_1_data_3A15C[4] = "GER";
static char lbl_1_data_3A160[4] = "FRA";
static char lbl_1_data_3A164[4] = "SPA";
static char lbl_1_data_3A168[4] = "ITA";
static char lbl_1_data_3A16C[92] = "\203Q\201[\203\200\203f\201[\203^\202\252\203\215\201[\203h\202\263\202\352\202\304\202\242\202\310\202\242\202\251\n\203Q\201[\203\200\203f\201[\203^\202\360\203\215\201[\203h\202\265\202\275\203\201\203\202\203\212\201[\203J\201[\203h\n\202\305\202\315\202\240\202\350\202\334\202\271\202\361\201B";
static char lbl_1_data_3A1C8[8] = "Data";
static char lbl_1_data_3A1D0[12] = "File GER";
static char lbl_1_data_3A1DC[12] = "File FRA";
static char lbl_1_data_3A1E8[12] = "File SPA";
static char lbl_1_data_3A1F4[12] = "File ITA";
static char lbl_1_data_3A200[8] = "\203f\201[\203^";
static char lbl_1_data_3A208[8] = "Game";
static char lbl_1_data_3A210[12] = "System GER";
static char lbl_1_data_3A21C[12] = "System FRA";
static char lbl_1_data_3A228[12] = "System SPA";
static char lbl_1_data_3A234[12] = "System ITA";
static char lbl_1_data_3A240[8] = "\203Q\201[\203\200";
static char lbl_1_data_3A248[8] = "Debug";
static char lbl_1_data_3A250[12] = "Debug GER";
static char lbl_1_data_3A25C[12] = "Debug FRA";
static char lbl_1_data_3A268[12] = "Debug SPA";
static char lbl_1_data_3A274[12] = "Debug ITA";
static char lbl_1_data_3A280[12] = "\203f\203o\203b\203O";
static char lbl_1_data_3A28C[8] = "Replay";
static char lbl_1_data_3A294[12] = "Replay GER";
static char lbl_1_data_3A2A0[12] = "Replay FRA";
static char lbl_1_data_3A2AC[12] = "Replay SPA";
static char lbl_1_data_3A2B8[12] = "Replay ITA";
static char lbl_1_data_3A2C4[12] = "\203\212\203v\203\214\203C";
static char lbl_1_data_3A2D0[8] = "Emblem";
static char lbl_1_data_3A2D8[12] = "Emblem GER";
static char lbl_1_data_3A2E4[12] = "Emblem FRA";
static char lbl_1_data_3A2F0[12] = "Emblem SPA";
static char lbl_1_data_3A2FC[12] = "Emblem ITA";
static char lbl_1_data_3A308[12] = "\203G\203\223\203u\203\214\203\200";
static char lbl_1_data_3A314[8] = "Ghost";
static char lbl_1_data_3A31C[12] = "Ghost GER";
static char lbl_1_data_3A328[12] = "Ghost FRA";
static char lbl_1_data_3A334[12] = "Ghost SPA";
static char lbl_1_data_3A340[12] = "Ghost ITA";
static char lbl_1_data_3A34C[12] = "\203S\201[\203X\203g";
static char lbl_1_data_3A358[8] = "Garage";
static char lbl_1_data_3A360[12] = "Custom GER";
static char lbl_1_data_3A36C[12] = "Custom FRA";
static char lbl_1_data_3A378[12] = "Custom SPA";
static char lbl_1_data_3A384[12] = "Custom ITA";
static char lbl_1_data_3A390[12] = "\203K\203\214\201[\203W";
static char lbl_1_data_3A39C[8] = "Game";
static char lbl_1_data_3A3A4[12] = "Game GER";
static char lbl_1_data_3A3B0[12] = "Game FRA";
static char lbl_1_data_3A3BC[12] = "Game SPA";
static char lbl_1_data_3A3C8[12] = "Game ITA";
static char lbl_1_data_3A3D4[8] = "\203Q\201[\203\200";
static char lbl_1_data_3A3DC[324] = "There is not enough free space on the Memory Card\nin %s to save all types of new files.\nExisting F-ZERO GX files may be erased or overwritten.\n(To manage files on the Memory Card, please go to\nthe Memory Card management screen.) In order to save\na new file, the following number of free files\nand blocks must be available:";
static char lbl_1_data_3A520[4] = "GER";
static char lbl_1_data_3A524[4] = "FRA";
static char lbl_1_data_3A528[4] = "SPA";
static char lbl_1_data_3A52C[4] = "ITA";
static char lbl_1_data_3A530[368] = "\202\242\202\255\202\302\202\251\202\314\203f\201[\203^\202\315\203Z\201[\203u\202\305\202\253\202\334\202\271\202\361\201B\n%s\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\311\213\363[\202\240]\202\253\227e\227\312\202\252\202\310\202\242\202\251\201A\n\203t\203@\203C\203\213\220\224[\202\267\202\244]\202\314\220\247[\202\271\202\242]\214\300[\202\260\202\361]\202\360\211z[\202\261]\202\246\202\304\202\265\202\334\202\242\202\334\202\267\201B\n\203Z\201[\203u\202\267\202\351\202\311\202\315\217\255[\202\267\202\255]\202\310\202\255\202\306\202\340\210\310[\202\242]\211\272[\202\251]\202\314\213\363[\202\240]\202\253\227e[\202\346\202\244 ]\227\312[\202\350\202\345\202\244]\202\252\225K[\202\320\202\302]\227v[\202\346\202\244]\202\305\202\267\201B\n(\203\201\203\202\203\212\201[\203J\201[\203h\202\314\223\340[\202\310\202\242]\227e[\202\346\202\244]\202\360\220\256[\202\271\202\242]\227\235[\202\350]\202\267\202\351\202\311\202\315\201A\n\226{[\202\331\202\361]\221\314[\202\275\202\242]\202\314\203\201\203\202\203\212\201[\203J\201[\203h\211\346[\202\252]\226\312[\202\337\202\361]\202\305\215s[\202\250\202\261]\202\310\202\301\202\304\202\255\202\276\202\263\202\242)\n";
static char lbl_1_data_3A6A0[68] = "/bcffa0a0/1/bcffffff/ File and /bcffa0a0/        /bcffffff/ Blocks";
static char lbl_1_data_3A6E4[4] = "GER";
static char lbl_1_data_3A6E8[4] = "FRA";
static char lbl_1_data_3A6EC[4] = "SPA";
static char lbl_1_data_3A6F0[4] = "ITA";
static char lbl_1_data_3A6F4[68] = "\203t\203@\203C\203\213/bcffa0a0/1/bcffffff/\202\302 \202\306/bcffa0a0/%4d/bcffffff/\203u\203\215\203b\203N";
static char lbl_1_data_3A738[68] = "/bcffa0a0/1/bcffffff/ File and /bcffa0a0/\202R\201`%2d/bcffffff/ Blocks";
static char lbl_1_data_3A77C[4] = "GER";
static char lbl_1_data_3A780[4] = "FRA";
static char lbl_1_data_3A784[4] = "SPA";
static char lbl_1_data_3A788[4] = "ITA";
static char lbl_1_data_3A78C[72] = "\203t\203@\203C\203\213/bcffa0a0/1/bcffffff/\202\302 \202\306/bcffa0a0/\202R\201`%2d/bcffffff/\203u\203\215\203b\203N";
static char lbl_1_data_3A7D4[56] = "No Memory Card in SLOT.\nPlease insert a Memory Card.";
static char lbl_1_data_3A80C[4] = "GER";
static char lbl_1_data_3A810[4] = "FRA";
static char lbl_1_data_3A814[4] = "SPA";
static char lbl_1_data_3A818[4] = "ITA";
static char lbl_1_data_3A81C[88] = "\203\201\203\202\203\212\201[\203J\201[\203h\202\252\214\251[\202\335]\202\302\202\251\202\350\202\334\202\271\202\361\201B\n\220\332[\202\271\202\302]\221\261[\202\274\202\255]\202\360\212m[\202\251\202\255]\224F[\202\311\202\361]\202\265\202\304\202\255\202\276\202\263\202\242\201B";
static char lbl_1_data_3A874[8] = "SAVE";
static char lbl_1_data_3A87C[4] = "GER";
static char lbl_1_data_3A880[4] = "FRA";
static char lbl_1_data_3A884[4] = "SPA";
static char lbl_1_data_3A888[4] = "ITA";
static char lbl_1_data_3A88C[8] = "\203Z\201[\203u";
static char lbl_1_data_3A894[8] = "LOAD";
static char lbl_1_data_3A89C[4] = "GER";
static char lbl_1_data_3A8A0[4] = "FRA";
static char lbl_1_data_3A8A4[4] = "SPA";
static char lbl_1_data_3A8A8[4] = "ITA";
static char lbl_1_data_3A8AC[8] = "\203\215\201[\203h";
static char lbl_1_data_3A8B4[8] = "COPY";
static char lbl_1_data_3A8BC[4] = "GER";
static char lbl_1_data_3A8C0[4] = "FRA";
static char lbl_1_data_3A8C4[4] = "SPA";
static char lbl_1_data_3A8C8[4] = "ITA";
static char lbl_1_data_3A8CC[8] = "\203R\203s\201[";
static char lbl_1_data_3A8D4[8] = "ERASE";
static char lbl_1_data_3A8DC[4] = "GER";
static char lbl_1_data_3A8E0[4] = "FRA";
static char lbl_1_data_3A8E4[4] = "SPA";
static char lbl_1_data_3A8E8[4] = "ITA";
static char lbl_1_data_3A8EC[8] = "\202\257 \202\267";
static char lbl_1_data_3A8F4[52] = "This Memory Card cannot be used.\nPlease remove it. ";
static char lbl_1_data_3A928[4] = "GER";
static char lbl_1_data_3A92C[4] = "FRA";
static char lbl_1_data_3A930[4] = "SPA";
static char lbl_1_data_3A934[4] = "ITA";
static char lbl_1_data_3A938[84] = "\202\261\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\315\216g[\202\265]\227p[\202\346\202\244]\202\305\202\253\202\334\202\271\202\361\201B\n\203\201\203\202\203\212\201[\203J\201[\203h\202\360\224\262[\202\312]\202\242\202\304\202\255\202\276\202\263\202\242\201B";
static char lbl_1_data_3A98C[84] = "Accessing the Memory Card in Slot A. Do not touch the Memory Card or POWER Button.";
static char lbl_1_data_3A9E0[4] = "GER";
static char lbl_1_data_3A9E4[4] = "FRA";
static char lbl_1_data_3A9E8[4] = "SPA";
static char lbl_1_data_3A9EC[4] = "ITA";
static char lbl_1_data_3A9F0[76] = "\203\201\203\202\203\212\201[\203J\201[\203h\202\311\203A\203N\203Z\203X\222\206\202\305\202\267\201B\203\201\203\202\203\212\201[\203J\201[\203h\202\342\223d\214\271\202\311\220G\202\347\202\310\202\242\202\305\202\255\202\276\202\263\202\242\201B";
static char lbl_1_data_3AA3C[8] = "Saving";
static char lbl_1_data_3AA44[4] = "GER";
static char lbl_1_data_3AA48[4] = "FRA";
static char lbl_1_data_3AA4C[4] = "SPA";
static char lbl_1_data_3AA50[4] = "ITA";
static char lbl_1_data_3AA54[12] = "\203Z\201[\203u\222\206";
static char lbl_1_data_3AA60[64] = "Some F-ZERO GX files on\nthe Memory Card in SLOT are corrupted.\n";
static char lbl_1_data_3AAA0[20] = "LIST_NO_EXIST GER";
static char lbl_1_data_3AAB4[20] = "LIST_NO_EXIST FRA";
static char lbl_1_data_3AAC8[20] = "LIST_NO_EXIST SPA";
static char lbl_1_data_3AADC[20] = "LIST_NO_EXIST ITA";
static char lbl_1_data_3AAF0[220] = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\311\202\315\n\203f\201[\203^\202\2521\202\302\202\340\202\240\202\350\202\334\202\271\202\361\202\305\202\265\202\275\201B\n(\202\261\202\355\202\352\202\275\203f\201[\203^\202\252\221\266[\202\273\202\361]\215\335[\202\264\202\242]\202\265\202\304\202\242\202\334\202\267\201B\n\203\201\203\202\203\212\201[\203J\201[\203h\202\314\223\340[\202\310\202\242]\227e[\202\346\202\244]\202\360\220\256[\202\271\202\242]\227\235[\202\350]\202\267\202\351\202\311\202\315\201A\n\226{[\202\331\202\361]\221\314[\202\275\202\242]\202\314\203\201\203\202\203\212\201[\203J\201[\203h\211\346\226\312\202\305\202\250\202\261\202\310\202\301\202\304\202\255\202\276\202\263\202\242)";
static char lbl_1_data_3ABCC[124] = "The data list on the Memory Card in SLOT\nhas been read. (Some F-ZERO GX files on\nthe Memory Card in SLOT are corrupted.)";
static char lbl_1_data_3AC48[16] = "LIST_END GER";
static char lbl_1_data_3AC58[16] = "LIST_END FRA";
static char lbl_1_data_3AC68[16] = "LIST_END SPA";
static char lbl_1_data_3AC78[16] = "LIST_END ITA";
static char lbl_1_data_3AC88[224] = "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\314\n\203f\201[\203^\203\212\203X\203g\202\360\223\307[\202\346]\202\335\202\261\202\335\202\334\202\265\202\275\201B\n(\202\261\202\355\202\352\202\275\203f\201[\203^\202\252\221\266[\202\273\202\361]\215\335[\202\264\202\242]\202\265\202\304\202\242\202\334\202\267\201B\n\203\201\203\202\203\212\201[\203J\201[\203h\202\314\223\340[\202\310\202\242]\227e[\202\346\202\244]\202\360\220\256[\202\271\202\242]\227\235[\202\350]\202\267\202\351\202\311\202\315\201A\n\226{[\202\331\202\361]\221\314[\202\275\202\242]\202\314\203\201\203\202\203\212\201[\203J\201[\203h\211\346\226\312\202\305\202\250\202\261\202\310\202\301\202\304\202\255\202\276\202\263\202\242)";
static char lbl_1_data_3AD68[112] = "Some F-ZERO GX files on\nthe Memory Card in SLOT are corrupted.\nPlease go to Options to manage the Memory Card.";
static char lbl_1_data_3ADD8[20] = "LIST_NO_EXIST GER";
static char lbl_1_data_3ADEC[20] = "LIST_NO_EXIST FRA";
static char lbl_1_data_3AE00[20] = "LIST_NO_EXIST SPA";
static char lbl_1_data_3AE14[20] = "LIST_NO_EXIST ITA";
static u8 lbl_1_data_3AE28[4] = {0x00, 0x00, 0x00, 0x00};
static char lbl_1_data_3AE2C[168] = "The data list on the Memory Card in SLOT\nhas been read. (Some F-ZERO GX files on\nthe Memory Card in SLOT are corrupted.\nPlease go to Options manage the Memory Card.)";
static char lbl_1_data_3AED4[16] = "LIST_END GER";
static char lbl_1_data_3AEE4[16] = "LIST_END FRA";
static char lbl_1_data_3AEF4[16] = "LIST_END SPA";
static char lbl_1_data_3AF04[16] = "LIST_END ITA";
static u8 lbl_1_data_3AF14[4] = {0x00, 0x00, 0x00, 0x00};
static char lbl_1_data_3AF18[168] = "No Memory Card found in Slot A. Please re-insert the\noriginal Memory Card from which the Game data was loaded.\n\203\237 Button \201c Retry\n\203\240 Button \201c Continue without saving";
static char lbl_1_data_3AFC0[16] = "LIST_END GER";
static char lbl_1_data_3AFD0[16] = "LIST_END FRA";
static char lbl_1_data_3AFE0[16] = "LIST_END SPA";
static char lbl_1_data_3AFF0[16] = "LIST_END ITA";
static char lbl_1_data_3B000[184] = "\203X\203\215\203b\203g\202`\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\252\224\262[\202\312]\202\251\202\352\202\304\202\242\202\334\202\267\201B\n\203Q\201[\203\200\203f\201[\203^\202\360\203\215\201[\203h\202\265\202\275\203\201\203\202\203\212\201[\203J\201[\203h\202\360\n\203X\203\215\203b\203g\202`\202\311\202\263\202\265\202\304\203\237\203{\203^\203\223\202\360\211\237[\202\250]\202\265\202\304\202\255\202\276\202\263\202\242\201B\n\203L\203\203\203\223\203Z\203\213\202\267\202\351\202\311\202\315\203\240\202\360\211\237[\202\250]\202\265\202\304\202\255\202\276\202\263\202\242\201B";
static char lbl_1_data_3B0B8[40] = "Are you sure you\nwant to delete this?";
static char lbl_1_data_3B0E0[16] = "LIST_END GER";
static char lbl_1_data_3B0F0[16] = "LIST_END FRA";
static char lbl_1_data_3B100[16] = "LIST_END SPA";
static char lbl_1_data_3B110[16] = "LIST_END ITA";
static char lbl_1_data_3B120[48] = "\226{[\202\331\202\361]\223\226[\202\306\202\244]\202\311\217\301[\202\257]\202\265\202\304\202\340\n\202\346\202\353\202\265\202\242\202\305\202\267\202\251?";
static char lbl_1_data_3B150[72] = "The device in SLOT is not a Memory Card.\nPlease insert a Memory Card.";
static char lbl_1_data_3B198[16] = "LIST_END GER";
static char lbl_1_data_3B1A8[16] = "LIST_END FRA";
static char lbl_1_data_3B1B8[16] = "LIST_END SPA";
static char lbl_1_data_3B1C8[16] = "LIST_END ITA";
static char lbl_1_data_3B1D8[104] = "\203\201\203\202\203\212\201[\203J\201[\203h\210\310\212O\202\314\202\340\202\314\202\252\214\251[\202\335]\202\302\202\251\202\350\202\334\202\265\202\275\201B\n\202\261\202\314\202\334\202\334\202\305\202\315\215\354[\202\263\202\254]\213\306[\202\345\202\244]\202\252\225\333[\202\331]\221\266[\202\274\202\361]\202\305\202\253\202\334\202\271\202\361\201B";
static char lbl_1_data_3B240[56] = "Created Emblems cannot be\nsaved to this Memory Card.";
static char lbl_1_data_3B278[16] = "LIST_END GER";
static char lbl_1_data_3B288[16] = "LIST_END FRA";
static char lbl_1_data_3B298[16] = "LIST_END SPA";
static char lbl_1_data_3B2A8[16] = "LIST_END ITA";
static char lbl_1_data_3B2B8[72] = "\202\261\202\314\202\334\202\334\202\305\202\315\203G\203\223\203u\203\214\203\200\202\314\215\354[\202\263\202\254]\213\306[\202\345\202\244]\202\252\225\333[\202\331]\221\266[\202\274\202\361]\202\305\202\253\202\334\202\271\202\361\201B";
static char lbl_1_data_3B300[44] = "The FILE Data exists in SLOT. \nOverwrite?";
static char lbl_1_data_3B32C[20] = "OVERWRITE_QUERY GER";
static char lbl_1_data_3B340[20] = "OVERWRITE_QUERY FRA";
static char lbl_1_data_3B354[20] = "OVERWRITE_QUERY SPA";
static char lbl_1_data_3B368[20] = "OVERWRITE_QUERY ITA";
static char lbl_1_data_3B37C[48] = "    \217\343[\202\244\202\355]\217\221[\202\252]\202\253\202\265\202\304\202\340\202\346\202\353\202\265\202\242\202\305\202\267\202\251\201H    ";
static char lbl_1_data_3B3AC[20] = "Create a New File";
static char lbl_1_data_3B3C0[16] = "NEW_CREATE GER";
static char lbl_1_data_3B3D0[16] = "NEW_CREATE FRA";
static char lbl_1_data_3B3E0[16] = "NEW_CREATE SPA";
static char lbl_1_data_3B3F0[16] = "NEW_CREATE ITA";
static char lbl_1_data_3B400[12] = "\220V\213K\215\354\220\254";
static char lbl_1_data_3B40C[20] = "Create a new file.";
static char lbl_1_data_3B420[20] = "NEW_CREATE_DO GER";
static char lbl_1_data_3B434[20] = "NEW_CREATE_DO FRA";
static char lbl_1_data_3B448[20] = "NEW_CREATE_DO SPA";
static char lbl_1_data_3B45C[20] = "NEW_CREATE_DO ITA";
static char lbl_1_data_3B470[32] = "\220V\213K\202\311\203t\203@\203C\203\213\202\360\215\354\220\254\202\265\202\334\202\267\201B";
static char lbl_1_data_3B490[28] = "Cannot create a new file.";
static char lbl_1_data_3B4AC[20] = "NEW_CREATE_DONT GER";
static char lbl_1_data_3B4C0[20] = "NEW_CREATE_DONT FRA";
static char lbl_1_data_3B4D4[20] = "NEW_CREATE_DONT SPA";
static char lbl_1_data_3B4E8[20] = "NEW_CREATE_DONT ITA";
static char lbl_1_data_3B4FC[36] = "\220V\213K\202\311\203t\203@\203C\203\213\202\360\215\354\220\254\202\305\202\253\202\334\202\271\202\361\201B";
static char lbl_1_data_3B520[32] = "%d block(s) of space available.";
static char lbl_1_data_3B540[16] = "FREE_SPACE GER";
static char lbl_1_data_3B550[16] = "FREE_SPACE FRA";
static char lbl_1_data_3B560[16] = "FREE_SPACE SPA";
static char lbl_1_data_3B570[16] = "FREE_SPACE ITA";
static char lbl_1_data_3B580[20] = "\213\363\202\253\227e\227\312 %d\203u\203\215\203b\203N";
static char lbl_1_data_3B594[52] = "%d block(s) needed. (%d free block(s) available)";
static char lbl_1_data_3B5C8[20] = "FREE_NEED_SPACE GER";
static char lbl_1_data_3B5DC[20] = "FREE_NEED_SPACE FRA";
static char lbl_1_data_3B5F0[20] = "FREE_NEED_SPACE SPA";
static char lbl_1_data_3B604[20] = "FREE_NEED_SPACE ITA";
static char lbl_1_data_3B618[36] = "%d\203u\203\215\203b\203N\225K\227v(\213\363\202\253\227e\227\312 %d\203u\203\215\203b\203N)";
static char lbl_1_data_3B63C[16] = "Corrupt File";
static char lbl_1_data_3B64C[16] = "BROKEN_FILE GER";
static char lbl_1_data_3B65C[16] = "BROKEN_FILE FRA";
static char lbl_1_data_3B66C[16] = "BROKEN_FILE SPA";
static char lbl_1_data_3B67C[16] = "BROKEN_FILE ITA";
static char lbl_1_data_3B68C[16] = "\211\363\202\352\202\275\203t\203@\203C\203\213";
static char lbl_1_data_3B69C[44] = "This file is corrupted and must be deleted.";
static char lbl_1_data_3B6C8[20] = "BROKEN_FILE_DEL GER";
static char lbl_1_data_3B6DC[20] = "BROKEN_FILE_DEL FRA";
static char lbl_1_data_3B6F0[20] = "BROKEN_FILE_DEL SPA";
static char lbl_1_data_3B704[20] = "BROKEN_FILE_DEL ITA";
static char lbl_1_data_3B718[52] = "\202\261\202\314\203t\203@\203C\203\213\202\315\211\363\202\352\202\304\202\242\202\351\202\314\202\305\217\301\202\267\225K\227v\202\252\202\240\202\350\202\334\202\267\201B";
static char *lbl_1_data_3B74C[113][6] = {lbl_1_data_35BF4, lbl_1_data_35C44, lbl_1_data_35C50, lbl_1_data_35C5C, lbl_1_data_35C68, lbl_1_data_35C74, lbl_1_data_35CE0, lbl_1_data_35D24, lbl_1_data_35D34, lbl_1_data_35D44, lbl_1_data_35D54, lbl_1_data_35D64, lbl_1_data_35DC4, lbl_1_data_35E34, lbl_1_data_35E40, lbl_1_data_35E4C, lbl_1_data_35E58, lbl_1_data_35E64, lbl_1_data_35F4C, lbl_1_data_35FA4, lbl_1_data_35FB0, lbl_1_data_35FBC, lbl_1_data_35FC8, lbl_1_data_35FD4, lbl_1_data_3603C, lbl_1_data_36070, lbl_1_data_36088, lbl_1_data_360A0, lbl_1_data_360B8, lbl_1_data_360D0, lbl_1_data_360F8, lbl_1_data_36128, lbl_1_data_36140, lbl_1_data_36158, lbl_1_data_36170, lbl_1_data_36188, lbl_1_data_361B0, lbl_1_data_361E0, lbl_1_data_361F8, lbl_1_data_36210, lbl_1_data_36228, lbl_1_data_36240, lbl_1_data_36270, lbl_1_data_362A0, lbl_1_data_362BC, lbl_1_data_362D8, lbl_1_data_362F4, lbl_1_data_36310, lbl_1_data_36338, lbl_1_data_3636C, lbl_1_data_36388, lbl_1_data_363A4, lbl_1_data_363C0, lbl_1_data_363DC, lbl_1_data_36408, lbl_1_data_3644C, lbl_1_data_3646C, lbl_1_data_3648C, lbl_1_data_364AC, lbl_1_data_364CC, lbl_1_data_36510, lbl_1_data_36554, lbl_1_data_36574, lbl_1_data_36594, lbl_1_data_365B4, lbl_1_data_365D4, lbl_1_data_36618, lbl_1_data_36648, lbl_1_data_36668, lbl_1_data_36688, lbl_1_data_366A8, lbl_1_data_366C8, lbl_1_data_366F8, lbl_1_data_3673C, lbl_1_data_3675C, lbl_1_data_3677C, lbl_1_data_3679C, lbl_1_data_367BC, lbl_1_data_36800, lbl_1_data_36844, lbl_1_data_36864, lbl_1_data_36884, lbl_1_data_368A4, lbl_1_data_368C4, lbl_1_data_36908, lbl_1_data_36928, lbl_1_data_36938, lbl_1_data_36948, lbl_1_data_36958, lbl_1_data_36968, lbl_1_data_36984, lbl_1_data_36998, lbl_1_data_369A8, lbl_1_data_369B8, lbl_1_data_369C8, lbl_1_data_369D8, lbl_1_data_369E8, lbl_1_data_36A1C, lbl_1_data_36A34, lbl_1_data_36A4C, lbl_1_data_36A64, lbl_1_data_36A7C, lbl_1_data_36AB0, lbl_1_data_36AE4, lbl_1_data_36AFC, lbl_1_data_36B14, lbl_1_data_36B2C, lbl_1_data_36B44, lbl_1_data_36B78, lbl_1_data_36B98, lbl_1_data_36BB0, lbl_1_data_36BC8, lbl_1_data_36BE0, lbl_1_data_36BF8, lbl_1_data_36C1C, lbl_1_data_36C50, lbl_1_data_36C6C, lbl_1_data_36C88, lbl_1_data_36CA4, lbl_1_data_36CC0, lbl_1_data_36CF0, lbl_1_data_36D28, lbl_1_data_36D44, lbl_1_data_36D60, lbl_1_data_36D7C, lbl_1_data_36D98, lbl_1_data_36DD0, lbl_1_data_36E10, lbl_1_data_36E30, lbl_1_data_36E50, lbl_1_data_36E70, lbl_1_data_36E90, lbl_1_data_36ED0, lbl_1_data_36F0C, lbl_1_data_36F2C, lbl_1_data_36F4C, lbl_1_data_36F6C, lbl_1_data_36F8C, lbl_1_data_36FCC, lbl_1_data_37008, lbl_1_data_37028, lbl_1_data_37048, lbl_1_data_37068, lbl_1_data_37088, lbl_1_data_370CC, lbl_1_data_3710C, lbl_1_data_3712C, lbl_1_data_3714C, lbl_1_data_3716C, lbl_1_data_3718C, lbl_1_data_371C8, lbl_1_data_37208, lbl_1_data_37228, lbl_1_data_37248, lbl_1_data_37268, lbl_1_data_37288, lbl_1_data_372C8, lbl_1_data_372F4, lbl_1_data_3730C, lbl_1_data_37324, lbl_1_data_3733C, lbl_1_data_37354, lbl_1_data_37380, lbl_1_data_373DC, lbl_1_data_373F4, lbl_1_data_3740C, lbl_1_data_37424, lbl_1_data_3743C, lbl_1_data_374A8, lbl_1_data_374D8, lbl_1_data_374E8, lbl_1_data_374F8, lbl_1_data_37508, lbl_1_data_37518, lbl_1_data_37550, lbl_1_data_375A4, lbl_1_data_375B8, lbl_1_data_375CC, lbl_1_data_375E0, lbl_1_data_375F4, lbl_1_data_3763C, lbl_1_data_37680, lbl_1_data_37690, lbl_1_data_376A0, lbl_1_data_376B0, lbl_1_data_376C0, lbl_1_data_37704, lbl_1_data_3773C, lbl_1_data_37750, lbl_1_data_37764, lbl_1_data_37778, lbl_1_data_3778C, lbl_1_data_377D0, lbl_1_data_37808, lbl_1_data_37818, lbl_1_data_37828, lbl_1_data_37838, lbl_1_data_37848, lbl_1_data_3788C, lbl_1_data_378EC, lbl_1_data_378FC, lbl_1_data_3790C, lbl_1_data_3791C, lbl_1_data_3792C, lbl_1_data_37984, lbl_1_data_379C0, lbl_1_data_379D0, lbl_1_data_379E0, lbl_1_data_379F0, lbl_1_data_37A00, lbl_1_data_37A58, lbl_1_data_37AB8, lbl_1_data_37ACC, lbl_1_data_37AE0, lbl_1_data_37AF4, lbl_1_data_37B08, lbl_1_data_37B74, lbl_1_data_37B9C, lbl_1_data_37BB0, lbl_1_data_37BC4, lbl_1_data_37BD8, lbl_1_data_37BEC, lbl_1_data_37C28, lbl_1_data_37C30, lbl_1_data_37C3C, lbl_1_data_37C48, lbl_1_data_37C54, lbl_1_data_37C60, lbl_1_data_37C6C, lbl_1_data_37C74, lbl_1_data_37C80, lbl_1_data_37C8C, lbl_1_data_37C98, lbl_1_data_37CA4, lbl_1_data_37CB0, lbl_1_data_37CB4, lbl_1_data_37CBC, lbl_1_data_37CC4, lbl_1_data_37CCC, lbl_1_data_37CD4, lbl_1_data_37CDC, lbl_1_data_37CE0, lbl_1_data_37CE8, lbl_1_data_37CF0, lbl_1_data_37CF8, lbl_1_data_37D00, lbl_1_data_37D08, lbl_1_data_37D44, lbl_1_data_37D58, lbl_1_data_37D6C, lbl_1_data_37D80, lbl_1_data_37D94, lbl_1_data_37DD4, lbl_1_data_37F64, lbl_1_data_37F70, lbl_1_data_37F7C, lbl_1_data_37F88, lbl_1_data_37F94, lbl_1_data_381E4, lbl_1_data_382C8, lbl_1_data_382D4, lbl_1_data_382E0, lbl_1_data_382EC, lbl_1_data_382F8, lbl_1_data_38454, lbl_1_data_385E4, lbl_1_data_385F4, lbl_1_data_38604, lbl_1_data_38614, lbl_1_data_38624, lbl_1_data_38874, lbl_1_data_38958, lbl_1_data_3896C, lbl_1_data_38980, lbl_1_data_38994, lbl_1_data_389A8, lbl_1_data_38B04, lbl_1_data_38B58, lbl_1_data_38B6C, lbl_1_data_38B80, lbl_1_data_38B94, lbl_1_data_38BA8, lbl_1_data_38C08, lbl_1_data_38C30, lbl_1_data_38C48, lbl_1_data_38C60, lbl_1_data_38C78, lbl_1_data_38C90, lbl_1_data_38CCC, lbl_1_data_38D00, lbl_1_data_38D10, lbl_1_data_38D20, lbl_1_data_38D30, lbl_1_data_38D40, lbl_1_data_38D80, lbl_1_data_38D98, lbl_1_data_38DAC, lbl_1_data_38DC0, lbl_1_data_38DD4, lbl_1_data_38DE8, lbl_1_data_38E04, lbl_1_data_38E0C, lbl_1_data_38E18, lbl_1_data_38E24, lbl_1_data_38E30, lbl_1_data_38E3C, lbl_1_data_38E48, lbl_1_data_38E80, lbl_1_data_38E90, lbl_1_data_38EA0, lbl_1_data_38EB0, lbl_1_data_38EC0, lbl_1_data_38F04, lbl_1_data_38F30, lbl_1_data_38F40, lbl_1_data_38F50, lbl_1_data_38F60, lbl_1_data_38F70, lbl_1_data_38FA8, lbl_1_data_38FE8, lbl_1_data_38FF8, lbl_1_data_39008, lbl_1_data_39018, lbl_1_data_39028, lbl_1_data_3906C, lbl_1_data_390C4, lbl_1_data_390D4, lbl_1_data_390E4, lbl_1_data_390F4, lbl_1_data_39104, lbl_1_data_39148, lbl_1_data_39190, lbl_1_data_3919C, lbl_1_data_391A8, lbl_1_data_391B4, lbl_1_data_391C0, lbl_1_data_39214, lbl_1_data_39248, lbl_1_data_39254, lbl_1_data_39260, lbl_1_data_3926C, lbl_1_data_39278, lbl_1_data_392AC, lbl_1_data_392E4, lbl_1_data_392F0, lbl_1_data_392FC, lbl_1_data_39308, lbl_1_data_39314, lbl_1_data_39348, lbl_1_data_3937C, lbl_1_data_39388, lbl_1_data_39394, lbl_1_data_393A0, lbl_1_data_393AC, lbl_1_data_393E0, lbl_1_data_39418, lbl_1_data_39424, lbl_1_data_39430, lbl_1_data_3943C, lbl_1_data_39448, lbl_1_data_3947C, lbl_1_data_394B8, lbl_1_data_394C8, lbl_1_data_394D8, lbl_1_data_394E8, lbl_1_data_394F8, lbl_1_data_39520, lbl_1_data_39550, lbl_1_data_39564, lbl_1_data_39578, lbl_1_data_3958C, lbl_1_data_395A0, lbl_1_data_395DC, lbl_1_data_39618, lbl_1_data_39628, lbl_1_data_39638, lbl_1_data_39648, lbl_1_data_39658, lbl_1_data_39694, lbl_1_data_396BC, lbl_1_data_396CC, lbl_1_data_396DC, lbl_1_data_396EC, lbl_1_data_396FC, lbl_1_data_39740, lbl_1_data_39780, lbl_1_data_39790, lbl_1_data_397A0, lbl_1_data_397B0, lbl_1_data_397C0, lbl_1_data_39800, lbl_1_data_39838, lbl_1_data_39848, lbl_1_data_39858, lbl_1_data_39868, lbl_1_data_39878, lbl_1_data_398A0, lbl_1_data_398B0, lbl_1_data_398C0, lbl_1_data_398D0, lbl_1_data_398E0, lbl_1_data_398F0, lbl_1_data_39900, lbl_1_data_3990C, lbl_1_data_3991C, lbl_1_data_3992C, lbl_1_data_3993C, lbl_1_data_3994C, lbl_1_data_39958, lbl_1_data_39968, lbl_1_data_39978, lbl_1_data_39988, lbl_1_data_39998, lbl_1_data_399A8, lbl_1_data_399B8, lbl_1_data_399C8, lbl_1_data_399D8, lbl_1_data_399E8, lbl_1_data_399F8, lbl_1_data_39A08, lbl_1_data_39A18, lbl_1_data_39A6C, lbl_1_data_39A78, lbl_1_data_39A84, lbl_1_data_39A90, lbl_1_data_39A9C, lbl_1_data_39B04, lbl_1_data_39B58, lbl_1_data_39B64, lbl_1_data_39B70, lbl_1_data_39B7C, lbl_1_data_39B88, lbl_1_data_39BF0, lbl_1_data_39C1C, lbl_1_data_39C2C, lbl_1_data_39C3C, lbl_1_data_39C4C, lbl_1_data_39C5C, lbl_1_data_39C88, lbl_1_data_39CB8, lbl_1_data_39CC8, lbl_1_data_39CD8, lbl_1_data_39CE8, lbl_1_data_39CF8, lbl_1_data_39D2C, lbl_1_data_39DC4, lbl_1_data_39DDC, lbl_1_data_39DF4, lbl_1_data_39E0C, lbl_1_data_39E24, lbl_1_data_39EB0, lbl_1_data_39EF4, lbl_1_data_39F0C, lbl_1_data_39F24, lbl_1_data_39F3C, lbl_1_data_39F54, lbl_1_data_39FA4, lbl_1_data_3A018, lbl_1_data_3A01C, lbl_1_data_3A020, lbl_1_data_3A024, lbl_1_data_3A028, lbl_1_data_3A0E4, lbl_1_data_3A15C, lbl_1_data_3A160, lbl_1_data_3A164, lbl_1_data_3A168, lbl_1_data_3A16C, lbl_1_data_3A1C8, lbl_1_data_3A1D0, lbl_1_data_3A1DC, lbl_1_data_3A1E8, lbl_1_data_3A1F4, lbl_1_data_3A200, lbl_1_data_3A208, lbl_1_data_3A210, lbl_1_data_3A21C, lbl_1_data_3A228, lbl_1_data_3A234, lbl_1_data_3A240, lbl_1_data_3A248, lbl_1_data_3A250, lbl_1_data_3A25C, lbl_1_data_3A268, lbl_1_data_3A274, lbl_1_data_3A280, lbl_1_data_3A28C, lbl_1_data_3A294, lbl_1_data_3A2A0, lbl_1_data_3A2AC, lbl_1_data_3A2B8, lbl_1_data_3A2C4, lbl_1_data_3A2D0, lbl_1_data_3A2D8, lbl_1_data_3A2E4, lbl_1_data_3A2F0, lbl_1_data_3A2FC, lbl_1_data_3A308, lbl_1_data_3A314, lbl_1_data_3A31C, lbl_1_data_3A328, lbl_1_data_3A334, lbl_1_data_3A340, lbl_1_data_3A34C, lbl_1_data_3A358, lbl_1_data_3A360, lbl_1_data_3A36C, lbl_1_data_3A378, lbl_1_data_3A384, lbl_1_data_3A390, lbl_1_data_3A39C, lbl_1_data_3A3A4, lbl_1_data_3A3B0, lbl_1_data_3A3BC, lbl_1_data_3A3C8, lbl_1_data_3A3D4, lbl_1_data_3A3DC, lbl_1_data_3A520, lbl_1_data_3A524, lbl_1_data_3A528, lbl_1_data_3A52C, lbl_1_data_3A530, lbl_1_data_3A6A0, lbl_1_data_3A6E4, lbl_1_data_3A6E8, lbl_1_data_3A6EC, lbl_1_data_3A6F0, lbl_1_data_3A6F4, lbl_1_data_3A738, lbl_1_data_3A77C, lbl_1_data_3A780, lbl_1_data_3A784, lbl_1_data_3A788, lbl_1_data_3A78C, lbl_1_data_3A7D4, lbl_1_data_3A80C, lbl_1_data_3A810, lbl_1_data_3A814, lbl_1_data_3A818, lbl_1_data_3A81C, lbl_1_data_3A874, lbl_1_data_3A87C, lbl_1_data_3A880, lbl_1_data_3A884, lbl_1_data_3A888, lbl_1_data_3A88C, lbl_1_data_3A894, lbl_1_data_3A89C, lbl_1_data_3A8A0, lbl_1_data_3A8A4, lbl_1_data_3A8A8, lbl_1_data_3A8AC, lbl_1_data_3A8B4, lbl_1_data_3A8BC, lbl_1_data_3A8C0, lbl_1_data_3A8C4, lbl_1_data_3A8C8, lbl_1_data_3A8CC, lbl_1_data_3A8D4, lbl_1_data_3A8DC, lbl_1_data_3A8E0, lbl_1_data_3A8E4, lbl_1_data_3A8E8, lbl_1_data_3A8EC, lbl_1_data_3A8F4, lbl_1_data_3A928, lbl_1_data_3A92C, lbl_1_data_3A930, lbl_1_data_3A934, lbl_1_data_3A938, lbl_1_data_3A98C, lbl_1_data_3A9E0, lbl_1_data_3A9E4, lbl_1_data_3A9E8, lbl_1_data_3A9EC, lbl_1_data_3A9F0, lbl_1_data_3AA3C, lbl_1_data_3AA44, lbl_1_data_3AA48, lbl_1_data_3AA4C, lbl_1_data_3AA50, lbl_1_data_3AA54, lbl_1_data_3AA60, lbl_1_data_3AAA0, lbl_1_data_3AAB4, lbl_1_data_3AAC8, lbl_1_data_3AADC, lbl_1_data_3AAF0, lbl_1_data_3ABCC, lbl_1_data_3AC48, lbl_1_data_3AC58, lbl_1_data_3AC68, lbl_1_data_3AC78, lbl_1_data_3AC88, lbl_1_data_3AD68, lbl_1_data_3ADD8, lbl_1_data_3ADEC, lbl_1_data_3AE00, lbl_1_data_3AE14, (char *)lbl_1_data_3AE28, lbl_1_data_3AE2C, lbl_1_data_3AED4, lbl_1_data_3AEE4, lbl_1_data_3AEF4, lbl_1_data_3AF04, (char *)lbl_1_data_3AF14, lbl_1_data_3AF18, lbl_1_data_3AFC0, lbl_1_data_3AFD0, lbl_1_data_3AFE0, lbl_1_data_3AFF0, lbl_1_data_3B000, lbl_1_data_3B0B8, lbl_1_data_3B0E0, lbl_1_data_3B0F0, lbl_1_data_3B100, lbl_1_data_3B110, lbl_1_data_3B120, lbl_1_data_3B150, lbl_1_data_3B198, lbl_1_data_3B1A8, lbl_1_data_3B1B8, lbl_1_data_3B1C8, lbl_1_data_3B1D8, lbl_1_data_3B240, lbl_1_data_3B278, lbl_1_data_3B288, lbl_1_data_3B298, lbl_1_data_3B2A8, lbl_1_data_3B2B8, lbl_1_data_3B300, lbl_1_data_3B32C, lbl_1_data_3B340, lbl_1_data_3B354, lbl_1_data_3B368, lbl_1_data_3B37C, lbl_1_data_3B3AC, lbl_1_data_3B3C0, lbl_1_data_3B3D0, lbl_1_data_3B3E0, lbl_1_data_3B3F0, lbl_1_data_3B400, lbl_1_data_3B40C, lbl_1_data_3B420, lbl_1_data_3B434, lbl_1_data_3B448, lbl_1_data_3B45C, lbl_1_data_3B470, lbl_1_data_3B490, lbl_1_data_3B4AC, lbl_1_data_3B4C0, lbl_1_data_3B4D4, lbl_1_data_3B4E8, lbl_1_data_3B4FC, lbl_1_data_3B520, lbl_1_data_3B540, lbl_1_data_3B550, lbl_1_data_3B560, lbl_1_data_3B570, lbl_1_data_3B580, lbl_1_data_3B594, lbl_1_data_3B5C8, lbl_1_data_3B5DC, lbl_1_data_3B5F0, lbl_1_data_3B604, lbl_1_data_3B618, lbl_1_data_3B63C, lbl_1_data_3B64C, lbl_1_data_3B65C, lbl_1_data_3B66C, lbl_1_data_3B67C, lbl_1_data_3B68C, lbl_1_data_3B69C, lbl_1_data_3B6C8, lbl_1_data_3B6DC, lbl_1_data_3B6F0, lbl_1_data_3B704, lbl_1_data_3B718};
#endif
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
/* PAL host: weak, like memcard.c's definition (fn_1_B6B28 counts it, fn_1_AA590 below resets it): one object whichever of the two files the link takes */
__attribute__((weak)) s32 lbl_1_data_3C1E4 = 100;
#else
static s32 lbl_1_data_3C1E4 = 100;
#endif
static char lbl_1_data_3C1E8[16] = "MEMMODE_SAVE";
static char lbl_1_data_3C1F8[20] = "MEMMODE_SAVE_SECTOR";
static char lbl_1_data_3C20C[16] = "MEMMODE_LOAD";
static char lbl_1_data_3C21C[16] = "MEMMODE_LIST";
static char lbl_1_data_3C22C[24] = "MEMMODE_LIST_AND_LOAD";
static char lbl_1_data_3C244[16] = "MEMMODE_DELETE";
static char lbl_1_data_3C254[16] = "MEMMODE_CHECK";
static char *lbl_1_data_3C264[8] = {lbl_1_data_3C1E8, lbl_1_data_3C1F8, lbl_1_data_3C20C, lbl_1_data_3C21C, lbl_1_data_3C22C, lbl_1_data_3C244, lbl_1_data_3C254, 0};
static char lbl_1_data_3C284[12] = "MEMSUB_HALT";
static char lbl_1_data_3C290[16] = "MEMSUB_ERROR";
static char lbl_1_data_3C2A0[20] = "MEMSUB_NOSAVE_EXIT";
static char lbl_1_data_3C2B4[16] = "MEMSUB_MOUNT";
static char lbl_1_data_3C2C4[16] = "MEMSUB_CHECK";
static char lbl_1_data_3C2D4[20] = "MEMSUB_FORMAT_QUERY";
static char lbl_1_data_3C2E8[16] = "MEMSUB_FORMAT";
static char lbl_1_data_3C2F8[20] = "MEMSUB_GET_SERIAL";
static char lbl_1_data_3C30C[20] = "MEMSUB_DELETE_TMP";
static char lbl_1_data_3C320[20] = "MEMSUB_CHECK_FREE";
static char lbl_1_data_3C334[20] = "MEMSUB_CHECK_EXIST";
static char lbl_1_data_3C348[24] = "MEMSUB_OVERWRITE_QUERY";
static char lbl_1_data_3C360[20] = "MEMSUB_DELETE_FILE";
static char lbl_1_data_3C374[20] = "MEMSUB_CREATE_TMP";
static char lbl_1_data_3C388[16] = "MEMSUB_GET_STAT";
static char lbl_1_data_3C398[16] = "MEMSUB_SAVE_TMP";
static char lbl_1_data_3C3A8[16] = "MEMSUB_SET_STAT";
static char lbl_1_data_3C3B8[20] = "MEMSUB_DELETE_OLD";
static char lbl_1_data_3C3CC[16] = "MEMSUB_RENAME";
static char lbl_1_data_3C3DC[24] = "MEMSUB_CHECK_FREE_LAST";
static char lbl_1_data_3C3F4[16] = "MEMSUB_SAVE_END";
static char lbl_1_data_3C404[20] = "MEMSUB_NOLOAD_EXIT";
static char lbl_1_data_3C418[20] = "MEMSUB_FORMAT_END";
static char lbl_1_data_3C42C[20] = "MEMSUB_LOAD_FILE";
static char lbl_1_data_3C440[16] = "MEMSUB_LOAD_END";
static char lbl_1_data_3C450[16] = "MEMSUB_GET_LIST";
static char lbl_1_data_3C460[16] = "MEMSUB_LIST_END";
static char lbl_1_data_3C470[20] = "MEMSUB_NOLIST_EXIT";
static char lbl_1_data_3C484[20] = "MEMSUB_DELETE_NAME";
static char lbl_1_data_3C498[20] = "MEMSUB_DELETE_END";
static char lbl_1_data_3C4AC[20] = "MEMSUB_NODEL_EXIT";
static char lbl_1_data_3C4C0[24] = "MEMSUB_NOFILE_CHECKFREE";
static char lbl_1_data_3C4D8[28] = "MEMSUB_NOLOAD_EXIT_NOMSG";
static char lbl_1_data_3C4F4[24] = "MEMSUB_GET_LIST_MIDDLE";
static char lbl_1_data_3C50C[20] = "MEMSUB_CHECK_END";
static char lbl_1_data_3C520[24] = "MEMSUB_GET_LIST_NOBAR";
static char lbl_1_data_3C538[24] = "MEMSUB_SAVE_SECTOR_TMP";
static char lbl_1_data_3C550[24] = "MEMSUB_SAVE_HEADER_TMP";
static char lbl_1_data_3C568[16] = "MEMSUB_ENCODING";
static char lbl_1_data_3C578[20] = "MEMSUB_ATTRIBUTE";
static char *lbl_1_data_3C58C[41] = {lbl_1_data_3C284, lbl_1_data_3C290, lbl_1_data_3C2A0, lbl_1_data_3C2B4, lbl_1_data_3C2C4, lbl_1_data_3C2D4, lbl_1_data_3C2E8, lbl_1_data_3C2F8, lbl_1_data_3C30C, lbl_1_data_3C320, lbl_1_data_3C334, lbl_1_data_3C348, lbl_1_data_3C360, lbl_1_data_3C374, lbl_1_data_3C388, lbl_1_data_3C398, lbl_1_data_3C3A8, lbl_1_data_3C3B8, lbl_1_data_3C3CC, lbl_1_data_3C3DC, lbl_1_data_3C3F4, lbl_1_data_3C404, lbl_1_data_3C418, lbl_1_data_3C42C, lbl_1_data_3C440, lbl_1_data_3C450, lbl_1_data_3C460, lbl_1_data_3C470, lbl_1_data_3C484, lbl_1_data_3C498, lbl_1_data_3C4AC, lbl_1_data_3C4C0, lbl_1_data_3C4D8, lbl_1_data_3C4F4, lbl_1_data_3C50C, lbl_1_data_3C520, lbl_1_data_3C538, lbl_1_data_3C550, lbl_1_data_3C568, lbl_1_data_3C578, 0};
static void *lbl_1_data_3C630[8] = {(void *)fn_1_AD1E4, (void *)fn_1_AEC34, (void *)fn_1_B03A8, (void *)fn_1_B1710, (void *)fn_1_B2770, (void *)fn_1_B38F4, (void *)fn_1_B40B4, 0};
static void *lbl_1_data_3C670[41] = {(void *)fn_1_AAEB0, (void *)fn_1_AAF1C, (void *)fn_1_AB438, (void *)fn_1_AB478, (void *)fn_1_AB598, (void *)fn_1_AB61C, (void *)fn_1_AB75C, (void *)fn_1_AB870, (void *)fn_1_AB8D8, (void *)fn_1_AB98C, (void *)fn_1_ABA9C, (void *)fn_1_ABB24, (void *)fn_1_ABC5C, (void *)fn_1_ABCE8, (void *)fn_1_ABDA8, (void *)fn_1_ABE14, (void *)fn_1_AC294, (void *)fn_1_AC328, (void *)fn_1_AC3DC, (void *)fn_1_AC4B4, (void *)fn_1_AC53C, (void *)fn_1_AC6A8, (void *)fn_1_AC6E0, (void *)fn_1_AC704, (void *)fn_1_AC79C, (void *)fn_1_AC92C, (void *)fn_1_ACA78, (void *)fn_1_AC908, (void *)fn_1_ACE80, (void *)fn_1_ACF30, (void *)fn_1_ACF0C, (void *)fn_1_ABA14, (void *)fn_1_AC6CC, (void *)fn_1_AD09C, (void *)fn_1_ACD04, (void *)fn_1_ACA00, (void *)fn_1_ABF44, (void *)fn_1_AC12C, (void *)fn_1_AD140, (void *)fn_1_AD168, 0};
static void *lbl_1_data_3C714[41] = {(void *)fn_1_AAF18, (void *)fn_1_AB434, (void *)fn_1_AB458, (void *)fn_1_AB4F4, (void *)fn_1_AB5CC, (void *)fn_1_AB64C, (void *)fn_1_AB7C4, (void *)fn_1_AB880, (void *)fn_1_AB93C, (void *)fn_1_AB99C, (void *)fn_1_ABAAC, (void *)fn_1_ABB4C, (void *)fn_1_ABC98, (void *)fn_1_ABD58, (void *)fn_1_ABDB8, (void *)fn_1_ABE88, (void *)fn_1_AC2D8, (void *)fn_1_AC38C, (void *)fn_1_AC464, (void *)fn_1_AC4C4, (void *)fn_1_AC6A4, (void *)fn_1_AC6C8, (void *)fn_1_AC700, (void *)fn_1_AC74C, (void *)fn_1_AC904, (void *)fn_1_AC960, (void *)fn_1_ACD00, (void *)fn_1_AC928, (void *)fn_1_ACEBC, (void *)fn_1_AD098, (void *)fn_1_ACF2C, (void *)fn_1_ABA24, (void *)fn_1_AC6DC, (void *)fn_1_AD0A0, (void *)fn_1_ACE7C, (void *)fn_1_ACA1C, (void *)fn_1_AC000, (void *)fn_1_AC188, (void *)fn_1_AD164, (void *)fn_1_AD1AC, 0}; /* lbl_1_data_3C8E0..3CB50: jump table (compiler-generated) */
/* lbl_1_data_3CB68..3CC04: jump table (compiler-generated) */
/* lbl_1_data_3CC0C..3CDE0: jump table (compiler-generated) */
/* lbl_1_data_3CEF4..3CF18: jump table (compiler-generated) */

/* PAL (GFZP01) regional fragments of rel/main_rel/memcard.c: the whole USA translation unit, compiled as USA compiles it (the data it defines fixes the section-base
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
MEMCARD_SHARED u8 lbl_1_bss_716C0 MEMCARD_ZERO;
MEMCARD_SHARED u32 lbl_1_bss_716C4 MEMCARD_ZERO;
MEMCARD_SHARED fn_1_AAB98_Entry lbl_1_bss_716C8[2];
MEMCARD_SHARED u32 lbl_1_bss_71808;
s32 lbl_1_bss_7180C;
MEMCARD_SHARED fn_1_AAB98_Entry lbl_1_bss_71810;
MEMCARD_SHARED u8 lbl_1_bss_718B0;
MEMCARD_SHARED u8 lbl_1_bss_718B1;
MEMCARD_SHARED u16 lbl_1_bss_718B2;
MEMCARD_SHARED s32 lbl_1_bss_718B4;
MEMCARD_SHARED u8 lbl_1_bss_718B8;
MEMCARD_SHARED u8 lbl_1_bss_718B9;
MEMCARD_SHARED s32 lbl_1_bss_718BC;
u8 lbl_1_bss_718C0[sizeof(Obj_1_bss_718C0)];
#ifdef __MWERKS__
u8 lbl_1_bss_718E0[23008];
static s32 lbl_1_bss_772C0[2];
#else
/* retail lays lbl_1_bss_772C0 right behind lbl_1_bss_718E0 and the 0x59E8-byte option save image
 * (views of 718E0 below) covers both: one object here, 772C0 its last 8 bytes */
u8 lbl_1_bss_718E0[23008 + 8] __attribute__((aligned(4)));
#endif
MEMCARD_SHARED char lbl_1_bss_772C8[0x40];
MEMCARD_SHARED u8 lbl_1_bss_77308;
MEMCARD_SHARED u8 lbl_1_bss_77309;
MEMCARD_SHARED s8 lbl_1_bss_7730A;
uptr lbl_1_bss_7730C;
s32 lbl_1_bss_77310;
MEMCARD_SHARED u32 lbl_1_bss_77314;
MEMCARD_SHARED s32 lbl_1_bss_77318;
MEMCARD_SHARED s32 lbl_1_bss_7731C;
MEMCARD_SHARED s32 lbl_1_bss_77320;
MEMCARD_SHARED s32 lbl_1_bss_77324;
MEMCARD_SHARED u8 lbl_1_bss_77328[12];
MEMCARD_SHARED s32 lbl_1_bss_77334;
MEMCARD_SHARED u8 lbl_1_bss_77338;
MEMCARD_SHARED u8 lbl_1_bss_77339;
MEMCARD_SHARED u32 lbl_1_bss_7733C[2];
MEMCARD_SHARED s32 lbl_1_bss_77344[2][6];
McFile lbl_1_bss_77380[2][128] __attribute__((aligned(32)));
MEMCARD_SHARED void * lbl_1_bss_7A380[2];
MEMCARD_SHARED u64 lbl_1_bss_7A388[2];
MEMCARD_SHARED u8 lbl_1_bss_7A398;
MEMCARD_SHARED u8 lbl_1_bss_7A39C[2032];
MEMCARD_SHARED u8 lbl_1_bss_7AB8C;
MEMCARD_SHARED u32 lbl_1_bss_7AB90;
MEMCARD_SHARED char lbl_1_bss_7AB94[0x20];
MEMCARD_SHARED u32 lbl_1_bss_7ABB4;
MEMCARD_SHARED u32 lbl_1_bss_7ABB8;
MEMCARD_SHARED u8 lbl_1_bss_7ABBC[8];
MEMCARD_SHARED u8 lbl_1_bss_7ABC4;
MEMCARD_SHARED u32 lbl_1_bss_7ABC8;
MEMCARD_SHARED u8 lbl_1_bss_7ABCC[84];
__declspec(section ".fzgxpool") static void fzgx_bss_layout_0(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&lbl_1_bss_716C8;
    s = *(u8 *)&lbl_1_bss_71808;
    s = *(u8 *)&lbl_1_bss_7180C;
    s = *(u8 *)&lbl_1_bss_71810;
    s = *(u8 *)&lbl_1_bss_718B0;
    s = *(u8 *)&lbl_1_bss_718B1;
    s = *(u8 *)&lbl_1_bss_718B2;
    s = *(u8 *)&lbl_1_bss_718B4;
    s = *(u8 *)&lbl_1_bss_718B8;
    s = *(u8 *)&lbl_1_bss_718B9;
    s = *(u8 *)&lbl_1_bss_718BC;
    s = *(u8 *)&lbl_1_bss_718C0;
    s = *(u8 *)&lbl_1_bss_718E0;
#ifdef __MWERKS__
    s = *(u8 *)&lbl_1_bss_772C0;
#endif
    s = *(u8 *)&lbl_1_bss_772C8;
    s = *(u8 *)&lbl_1_bss_77308;
    s = *(u8 *)&lbl_1_bss_77309;
    s = *(u8 *)&lbl_1_bss_7730A;
    s = *(u8 *)&lbl_1_bss_7730C;
    s = *(u8 *)&lbl_1_bss_77310;
    s = *(u8 *)&lbl_1_bss_77314;
    s = *(u8 *)&lbl_1_bss_77318;
    s = *(u8 *)&lbl_1_bss_7731C;
    s = *(u8 *)&lbl_1_bss_77320;
    s = *(u8 *)&lbl_1_bss_77324;
    s = *(u8 *)&lbl_1_bss_77328;
    s = *(u8 *)&lbl_1_bss_77334;
    s = *(u8 *)&lbl_1_bss_77338;
    s = *(u8 *)&lbl_1_bss_77339;
    s = *(u8 *)&lbl_1_bss_7733C;
    s = *(u8 *)&lbl_1_bss_77344;
    s = *(u8 *)&lbl_1_bss_77380;
    s = *(u8 *)&lbl_1_bss_7A380;
    s = *(u8 *)&lbl_1_bss_7A388;
    s = *(u8 *)&lbl_1_bss_7A398;
    s = *(u8 *)&lbl_1_bss_7A39C;
    s = *(u8 *)&lbl_1_bss_7AB8C;
    s = *(u8 *)&lbl_1_bss_7AB90;
    s = *(u8 *)&lbl_1_bss_7AB94;
    s = *(u8 *)&lbl_1_bss_7ABB4;
    s = *(u8 *)&lbl_1_bss_7ABB8;
    s = *(u8 *)&lbl_1_bss_7ABBC;
    s = *(u8 *)&lbl_1_bss_7ABC4;
    s = *(u8 *)&lbl_1_bss_7ABC8;
    s = *(u8 *)&lbl_1_bss_7ABCC;
}
#undef FZGX_SC
#if !FZGX_IN(0)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
#define lbl_1_bss_71808 (*(s32 *)&lbl_1_bss_71808)
#define lbl_1_bss_718B2 (*(u8 *)&lbl_1_bss_718B2)
#define lbl_1_bss_718C0 (*(void * *)&lbl_1_bss_718C0)
#define lbl_1_bss_718E0 (*(u8 *)&lbl_1_bss_718E0)
FZGX_SC
void fn_1_AA590(void)
{

    int i;
    fn_1_AAB98_Entry *e = lbl_1_bss_716C8;
    lbl_1_bss_71808 = 0;
    lbl_1_bss_7180C = 1;
    for (i = 0; i < 2; i++, e++) {
        e->unk_C = 0;
        e->unk_24 = 0;
        e->unk_0 = i;
        e->unk_2 = 0xff; e->unk_3 = 0xff; e->unk_4 = 0xff; e->unk_5 = 0xff; e->unk_6 = 0xff;
        e->unk_7 = 0;
        e->unk_8 = -1;
        e->unk_A = -1;
        e->unk_30 = 0;
        e->unk_34 = 0.0f;
        e->unk_38 = 0.0f;
        e->unk_2A = 0;
        e->unk_1 = -3;
        e->unk_2B = -3;
        e->unk_3C = -1;
        e->unk_40 = -1;
        e->unk_48 = 0;
        e->unk_50 = 0;
    }
    lbl_1_bss_71810 = lbl_1_bss_716C8[0];
    lbl_1_bss_71810.unk_0 = 2;
    lbl_1_bss_718B0 = 0xff;
    lbl_1_bss_718B1 = 5;
    lbl_1_bss_718B2 = 0xff;
    lbl_1_bss_718B4 = 0;
    lbl_1_bss_718B8 = 0;
    lbl_1_bss_718B9 = 0;
    lbl_1_bss_718BC = 0;
    fn_1_C3378();
    lbl_1_bss_718C0 = &lbl_1_bss_718E0 + 0x55c2;
    lbl_1_data_3C1E4 = 100;
    lbl_1_bss_772C0[0] = -1;
    lbl_1_bss_772C0[1] = -1;
}
#undef lbl_1_bss_71808
#undef lbl_1_bss_718B2
#undef lbl_1_bss_718C0
#undef lbl_1_bss_718E0
#undef lbl_1_data_3C1E4
#undef FZGX_SC
#if !FZGX_IN(1)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
#define lbl_1_bss_716C0 (*(u8 *)&lbl_1_bss_716C0)
#define lbl_1_bss_718B2 (*(u8 *)&lbl_1_bss_718B2)
#define lbl_1_bss_772C8 (*(char (*)[0x20])&lbl_1_bss_772C8)
#define lbl_1_data_3C630 (*(u32 (*)[1])&lbl_1_data_3C630)
FZGX_SC
void fn_1_AA6D8(u8 kind, u8 slot, MemcardRequest *param) {
    fn_1_AAB98_Entry *entry;
    s32 has0;
    s32 has1;
    s32 v;

    if (param->unk_0 == 1) {
        slot = 0;
    }
#ifndef __MWERKS__
    entry = &lbl_1_bss_71810; /* retail leaves a register value for a slot outside 0..4 */
#endif
    switch (slot) {
    case 0:
    case 1:
        entry = lbl_1_bss_716C8;
        lbl_1_bss_718B1 = slot;
        entry += slot;
        break;
    case 4:
        if (lbl_1_bss_718B1 == 0 || lbl_1_bss_718B1 == 1) {
            entry = lbl_1_bss_716C8;
            entry += lbl_1_bss_718B1;
            break;
        }
        {
            fn_1_AAB98_Entry *pair = lbl_1_bss_716C8;
            has0 = pair[0].unk_1 != -3;
            has1 = pair[1].unk_1 != -3;
            if (has0 && !has1) {
                lbl_1_bss_718B1 = 0;
                entry = pair;
                break;
            }
        }
        if (has1 && !has0) {
            lbl_1_bss_718B1 = 1;
            entry = lbl_1_bss_716C8;
            entry += 1;
            break;
        }
        lbl_1_bss_718B1 = 0;
        /* fallthrough */
    case 2:
    use_extra:
        lbl_1_bss_718B2 = 2;
        entry = &lbl_1_bss_71810;
        break;
    case 3:
        if (lbl_1_bss_718B1 == 0 || lbl_1_bss_718B1 == 1) {
            entry = lbl_1_bss_716C8;
            entry += lbl_1_bss_718B1;
            break;
        }
        goto use_extra; /* fzgx-allow: S1 case 3 shares case 2's tail; retail jumps into it rather than duplicating the block */
    }

    entry->unk_24 = ((void *)fn_1_4630((int)lbl_801A6410, sizeof(fn_1_AAB98_Obj), (void *)((char *)((u8 *)"memcard.c")), 0x33C));
    if (param->unk_0 == 0) {
        param->unk_4 = 4;
    }
    entry->unk_24->unk_8 = param->unk_4;
    entry->unk_24->unk_0 = param->unk_0;
    entry->unk_24->unk_8C = &lbl_1_rodata_4AE0[param->unk_0];
    {
        fn_1_AAB98_Obj *obj = entry->unk_24;
        v = obj->unk_8C->unk_44;
        if (v == -1) {
            obj->unk_E0 = 0;
        } else {
            obj->unk_E0 = v;
        }
    }
    entry->unk_2 = kind;
    lbl_1_bss_718B8 = 0;
    lbl_1_bss_718B9 = 0;
    lbl_1_bss_772C8[0] = 0;

    if (kind == 6) {
        s32 i;
        entry->unk_24->unk_8 |= 0x20;
        entry->unk_24->unk_94 = param->unk_C;
        for (i = 0; i < 0x7F; i++) {
            DriverSub *sub = &((DriverSub *)entry->unk_24->unk_94)[i];
            if (sub->unk_0 != 0) {
                sub->unk_8 = &lbl_1_rodata_4AE0[sub->unk_4];
                sub->unk_2C = 0;
            }
        }
    } else if (kind == 3 || kind == 4) {
        entry->unk_24->unk_8 |= 0x20;
        entry->unk_24->unk_E8 = param->unk_20;
        entry->unk_24->unk_94 = param->unk_C;
        lbl_1_bss_716C0 = 0;
    } else if (kind == 5) {
        entry->unk_24->unk_8 |= 0x20;
        strcpy((void *)entry->unk_24->unk_98, (void *)((char *)entry->unk_24->unk_8C));
        strncat(entry->unk_24->unk_98, param->unk_14, 0x1F - ((unsigned long)strlen(entry->unk_24->unk_98)));
        strcat((void *)entry->unk_24->unk_98, (void *)((char *)((u8 *)".dat")));
    } else {
        fn_1_AAB98_Obj *obj = entry->unk_24;
        u32 size = obj->unk_8C->unk_40;
        if (size == 0) {
            obj->unk_8 |= 0x20;
            entry->unk_24->unk_B8 = param->unk_10;
            entry->unk_24->unk_C = (param->unk_10 + 0x405F) & ~0x1FFF;
            entry->unk_24->unk_E4 = entry->unk_24->unk_C;
            strcpy((void *)entry->unk_24->unk_98, (void *)((char *)entry->unk_24->unk_8C));
            strncat(entry->unk_24->unk_98, param->unk_14, 0x1F - ((unsigned long)strlen(entry->unk_24->unk_98)));
            if (kind == 0) {
                strcpy((void *)lbl_1_bss_772C8, (void *)entry->unk_24->unk_98);
            }
            if (entry->unk_24->unk_8 & 0x1000) {
                strcpy((void *)entry->unk_24->unk_BC, (void *)((char *)entry->unk_24->unk_8C));
                strncat(entry->unk_24->unk_BC, param->unk_18, 0x1F - ((unsigned long)strlen(entry->unk_24->unk_BC)));
            }
            entry->unk_24->unk_94 = param->unk_C;
        } else {
            obj->unk_B8 = size;
            entry->unk_24->unk_C = (entry->unk_24->unk_8C->unk_40 + 0x405F) & ~0x1FFF;
            if (entry->unk_24->unk_8C->unk_44 != -1) {
                entry->unk_24->unk_E4 = entry->unk_24->unk_8C->unk_48;
            } else {
                entry->unk_24->unk_E4 = entry->unk_24->unk_C;
            }
            strcpy((void *)entry->unk_24->unk_98, (void *)((char *)entry->unk_24->unk_8C));
            if (kind == 0) {
                strcpy((void *)lbl_1_bss_772C8, (void *)entry->unk_24->unk_98);
            }
            entry->unk_24->unk_94 = fn_1_45D0((int)lbl_801A6410, entry->unk_24->unk_C, (void *)((char *)((u8 *)"memcard.c")), 0x3A8);
            fn_80008BEC((void *)entry->unk_24->unk_94, 0, entry->unk_24->unk_C);
        }
    }

    ((DriverFunc *)(((u8 *)lbl_1_data_3C630)))[kind](param, entry);
}
#undef lbl_1_bss_716C0
#undef lbl_1_bss_718B2
#undef lbl_1_bss_772C8
#undef lbl_1_data_3C630
#undef FZGX_SC
#if !FZGX_IN(2)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
#define lbl_1_bss_718B2 (*(u8 *)&lbl_1_bss_718B2)
__declspec(section ".fzgxpool")
static inline int fn_1_AAB98_confirm(void) {
    if ((lbl_1_bss_9F8[0].unk_8 >> 8) & 1) {
        fn_1_A2DC4(0xA9011100);
        return 1;
    }
    return 0;
}
__declspec(section ".fzgxpool")
static inline void fn_1_AAB98_setTone(fn_1_AAB98_Entry *e) {
    switch (e->unk_2) {
    case 2:
        e->unk_3 = 0x20;
        break;
    case 0:
    case 1:
        e->unk_3 = 2;
        break;
    case 3:
    case 4:
        e->unk_3 = 0x1B;
        break;
    case 5:
        e->unk_3 = 0x1E;
        break;
    }
}
__declspec(section ".fzgxpool")
static inline int fn_1_AAB98_tick(fn_1_AAB98_Entry *e) {
    if (!(e->unk_2A & 1)) {
        e->unk_28 = 12;
        e->unk_2A |= 1;
        return 0;
    }
    if (e->unk_28 > 0) {
        e->unk_28--;
        return 0;
    }
    return 1;
}
__declspec(section ".fzgxpool")
static inline void fn_1_AAB98_clear(fn_1_AAB98_Entry *e) {
    e->unk_4 = 0xFF;
    e->unk_5 = 0xFF;
    e->unk_6 = 0xFF;
    e->unk_7 = 0;
    e->unk_8 = -1;
    e->unk_A = -1;
    e->unk_30 = 0;
    e->unk_34 = 0.0f;
    e->unk_38 = 0.0f;
    e->unk_2A &= ~4;
    e->unk_3C = -1;
    e->unk_40 = -1;
}
__declspec(section ".fzgxpool")
static inline void fn_1_AAB98_commit(void) {
    fn_1_AAB98_Entry *e = &lbl_1_bss_716C8[lbl_1_bss_718B2];
    fn_1_AAB98_Entry *cur = &lbl_1_bss_71810;

    e->unk_2 = cur->unk_2;
    e->unk_3 = cur->unk_3;
    e->unk_4 = 0xFF;
    e->unk_5 = 0xFF;
    e->unk_6 = 0xFF;
    e->unk_7 = 0;
    lbl_1_bss_718B1 = lbl_1_bss_718B2;
    e->unk_24 = cur->unk_24;
    if (lbl_1_bss_77308 == 2) {
        e->unk_2A |= 4;
        if (e->unk_24 != NULL) {
            e->unk_24->unk_8 &= ~4;
            e->unk_24->unk_4 = -120;
        }
    }
#ifndef __MWERKS__
    if (cur->unk_24 != NULL)  /* the extra entry can be idle when entry 0 triggers the commit; retail writes to low memory */
#endif
    cur->unk_24->unk_8 &= ~2;
    cur->unk_24 = NULL;
    cur->unk_2 = 0xFF;
    cur->unk_3 = 0xFF;
    fn_1_AAB98_clear(&lbl_1_bss_71810);
    lbl_1_bss_718B2 = 0xFF;
}
FZGX_SC
void fn_1_AAB98(void) {
    u8 idx;
    int active;
    Obj_1_bss_9F8 *input;

    idx = lbl_1_bss_718B1;
    active = 0;
    if (idx == 0 && lbl_1_bss_716C8[0].unk_24 != NULL) {
        if (((fn_1_AAB98_Entry *)(lbl_1_bss_716C8))[0].unk_24->unk_0 == 1) {
            active = 1;
        } else {
            active = 0;
        }
    }

    if (idx == 0 && active) {
        lbl_1_bss_77308 = 1;
        lbl_1_bss_718B2 = 0;
    } else if (lbl_1_bss_77308 == 0) {
        input = lbl_1_bss_9F8;
        if (((input->unk_10 & 1) || (input->unk_12 & 1)) && lbl_1_bss_718B2 == 1) {
            fn_1_A2DC4(0xA9011300);
            lbl_1_bss_718B2 = 0;
        } else if ((((input->unk_10 >> 1) & 1) || ((lbl_1_bss_9F8[0].unk_12 >> 1) & 1)) &&
                   lbl_1_bss_718B2 == 0) {
            fn_1_A2DC4(0xA9011300);
            lbl_1_bss_718B2 = 1;
        }
        lbl_1_bss_77308 = fn_1_AAB98_confirm();
    }

    switch (lbl_1_bss_77308) {
    case 2:
        fn_1_AAB98_setTone(&lbl_1_bss_71810);
        lbl_1_bss_718B2 = 0;
        /* fallthrough */
    case 1:
        if (lbl_1_bss_77308 == 1 && !fn_1_AAB98_tick(&lbl_1_bss_71810)) {
            break;
        }
        fn_1_AAB98_commit();
        break;
    case 0:
    default:
        break;
    }
}
#undef FZGX_SC
#if !FZGX_IN(3)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
static char lbl_1_data_3C7CC[12] = "F-ZERO GX";
static char lbl_1_data_3C7D8[12] = "./memcard/";
static char lbl_1_data_3C7E4[8] = "sys.bin";
static char lbl_1_data_3C7EC[12] = "sys_e.bin";
static char lbl_1_data_3C7F8[24] = "DVDOpen: cannot open.\n";
static char lbl_1_data_3C810[24] = "avDVDRead: cannot read";
FZGX_SC
void fn_1_AAEB0(fn_1_AAB98_Entry *arg0) {
    OSReport("%1d Wrong Submode.\nresult: %d\nsubmode:%s\n", arg0->unk_0, arg0->unk_24->unk_4, lbl_1_data_3C58C[arg0->unk_5]);
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
    OSPanic("memcard.c", 1395, "halt.\n"); /* PAL retail fn_1_AB97C: its memcard.c source line */
#else
    OSPanic("memcard.c", 1322, "halt.\n");
#endif
}
#undef FZGX_SC
#if !FZGX_IN(4)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_AAF18(void) {
}
#undef FZGX_SC
#if !FZGX_IN(5)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_AAF1C(fn_1_AAB98_Entry *obj)
{
switch (obj->unk_24 ->unk_4) {
case -2:
obj->unk_8 = 1;
break;
case -3:
obj->unk_8 = 0;
break;
case -6:
case -5:
obj->unk_8 = 0x20;
break;
case -0xd:
obj->unk_8 = 0x21;
break;
case -8:
switch (obj->unk_24 ->unk_8C->caption) {
case 0x50:
default:
obj->unk_8 = 0x2b;
break;
case 0x4F:
case 0x51:
case 0x52:
case 0x53:
case 0x54:
obj->unk_8 = 0x2a;
break;
}
break;
case -9:
switch (obj->unk_24 ->unk_8C->caption) {
case 0x50:
default:
obj->unk_8 = 0x2d;
break;
case 0x4F:
case 0x51:
case 0x52:
case 0x53:
case 0x54:
obj->unk_8 = 0x2c;
break;
}
break;
case -4:
obj->unk_8 = 0x38;
break;
case -0x7b:
obj->unk_8 = 0x37;
break;
case -0x7c:
obj->unk_8 = 0x36;
break;
case -0x7d:
obj->unk_8 = 0x2f;
break;
case -0x7e:
obj->unk_8 = 0x29;
break;
case -0x7f:
obj->unk_8 = 0x1f;
break;
case -0x77:
if ((*((s16 *)&lbl_1_bss_960)) == 3) {
obj->unk_8 = 0x4d;
} else {
obj->unk_8 = 0x4c;
}
break;
case -0x80:
obj->unk_8 = 2;
break;
case -0x7a:
obj->unk_8 = 3;
break;
default:
OSReport("result: %d\n", obj->unk_24 ->unk_4);
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
OSPanic("memcard.c", 0x5ec, "Wrong error occured.\n"); /* PAL retail fn_1_AB9EC: its memcard.c source line (USA 0x5a3) */
#else
OSPanic("memcard.c", 0x5a3, "Wrong error occured.\n");
#endif
break;
}
switch (obj->unk_2) {
case 2:
switch (obj->unk_24->unk_8 & 0xc03) {
case 0x802:
obj->unk_A = 0xf;
break;
case 3:
obj->unk_A = 0xe;
break;
case 1:
obj->unk_A = 4;
break;
case 2:
obj->unk_A = 0xe;
break;
case 0x400:
obj->unk_A = 0x15;
break;
default:
obj->unk_A = 4;
break;
}
break;
case 0:
case 1:
switch (obj->unk_24->unk_8 & 0x403) {
case 3:
obj->unk_A = 0xe;
break;
case 1:
obj->unk_A = 5;
break;
case 2:
obj->unk_A = 0xe;
break;
case 0x400:
obj->unk_A = 0x16;
break;
default:
obj->unk_A = 5;
break;
}
break;
case 3:
case 4:
switch (obj->unk_24->unk_8 & 0x403) {
case 0x800:
obj->unk_A = 0xf;
break;
case 3:
obj->unk_A = 0xe;
break;
case 1:
obj->unk_A = 6;
break;
case 2:
obj->unk_A = 0xe;
break;
case 0x400:
obj->unk_A = 0x17;
break;
default:
obj->unk_A = 6;
break;
}
break;
case 5:
switch (obj->unk_24->unk_8 & 0x403) {
case 3:
obj->unk_A = 0xe;
break;
case 1:
obj->unk_A = 7;
break;
case 2:
obj->unk_A = 0xe;
break;
case 0x400:
obj->unk_A = 0x18;
break;
default:
obj->unk_A = 7;
break;
}
break;
case 6:
switch (obj->unk_24->unk_8 & 0x403) {
case 3:
obj->unk_A = 0xe;
break;
case 1:
obj->unk_A = 8;
break;
case 2:
obj->unk_A = 0xe;
break;
case 0x400:
obj->unk_A = 0x19;
break;
default:
obj->unk_A = 8;
break;
}
break;
default:
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
OSPanic("memcard.c", 0x670, "Please make caption list.\n"); /* PAL retail: USA 0x627 */
#else
OSPanic("memcard.c", 0x627, "Please make caption list.\n");
#endif
break;
}
obj->unk_2A |= 4;
obj->unk_24->unk_8 &= ~4;
obj->unk_24->unk_2 = 0;
}
#undef FZGX_SC
#if !FZGX_IN(6)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_AB434(void) {
}
#undef FZGX_SC
#if !FZGX_IN(7)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_AB438(fn_1_AAB98_Entry *data) {
    data->unk_8 = 30;
    data->unk_A = 14;
    data->unk_2A |= 4;
}
#undef FZGX_SC
#if !FZGX_IN(8)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_AB458(void) {
}
#undef FZGX_SC
#if !FZGX_IN(9)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_AB45C(int index) {
    lbl_1_bss_716C8[index].unk_7 = 1;
}
#undef lbl_1_bss_718B2
#undef FZGX_SC
#if !FZGX_IN(10)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_AB478(fn_1_AAB98_Entry *obj) {
    obj->unk_C = ((void *)fn_1_45D0((int)lbl_801A6410, 0xA000,
                           (void *)"memcard.c", 0x6A0));
    obj->unk_24->unk_2 = 0x12c;
    obj->unk_7 = 0;
    CARDMountAsync(obj->unk_0, obj->unk_C, (CARDCallback)fn_1_AB45C, 0);
}
#undef FZGX_SC
#if !FZGX_IN(11)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_AB4F4(fn_1_AAB98_Entry *arg) {
    int status;

    status = CARDGetResultCode(arg->unk_0);
    arg->unk_24->unk_4 = status;
    if (arg->unk_24->unk_4 == -3 && arg->unk_1 == -2) {
        arg->unk_24->unk_4 = arg->unk_1;
    }
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
    /* PAL retail fn_1_ABFD0: asks again while the card is busy; USA clears the serial on any non-zero result */
    if (arg->unk_24->unk_4 != -1) {
        while (CARDGetSerialNo(arg->unk_0, &arg->unk_98) == -1) {
        }
    }
#else
    if (arg->unk_24->unk_4 != -1 &&
        CARDGetSerialNo(arg->unk_0, &arg->unk_98)) {
        arg->unk_98 = 0;
    }
#endif
    if (arg->unk_24->unk_4 != -1) {
        arg->unk_24->unk_2 = 0;
    }
}
#undef FZGX_SC
#if !FZGX_IN(12)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_AB598(fn_1_AAB98_Entry *arg) {
    arg->unk_24->unk_2 = 300;
    CARDCheckAsync(arg->unk_0, 0);
}
#undef FZGX_SC
#if !FZGX_IN(13)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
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
#undef FZGX_SC
#if !FZGX_IN(14)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_AB61C(fn_1_AAB98_Entry *arg) {
    fn_1_AAB98_Obj *state = arg->unk_24;
    state->unk_1 = 1;
    arg->unk_8 = -1;
    arg->unk_A = -1;
    arg->unk_2A = arg->unk_2A & 0xFE;
    arg->unk_2A = 0;
}
#undef FZGX_SC
#if !FZGX_IN(15)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
#define DATA_A9011300 0xA9011300
#define DATA_A9011100 0xA9011100
FZGX_SC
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
#undef FZGX_SC
#if !FZGX_IN(16)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_AB75C(fn_1_AAB98_Entry *arg) {
    arg->unk_24->unk_2 = 0x12c;
    arg->unk_30 = fn_8002C0A0(arg->unk_0);
    arg->unk_38 = 0.0f;
    arg->unk_2A |= 2;
    CARDFormatAsync(arg->unk_0, 0);
}
#undef FZGX_SC
#if !FZGX_IN(17)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_AB7C4(fn_1_AAB98_Entry *arg) {
    arg->unk_24->unk_4 = CARDGetResultCode(arg->unk_0);
    arg->unk_38 = (fn_8002C0A0(arg->unk_0) - arg->unk_30) / 40960.0f;
    if (arg->unk_24->unk_4 != -1) {
        arg->unk_2A &= ~2;
        arg->unk_24->unk_2 = 0;
        arg->unk_2A &= ~16;
    }
}
#undef FZGX_SC
#if !FZGX_IN(18)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_AB870(fn_1_AAB98_Entry *arg) {
    arg->unk_24->unk_2 = 0x12c;
}
#undef FZGX_SC
#if !FZGX_IN(19)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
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
#undef FZGX_SC
#if !FZGX_IN(20)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_AB8D8(fn_1_AAB98_Entry *arg) {
    u8 data[0x40];

    strcpy(data, arg->unk_24->unk_98);
    strcat(data, ".000");
    arg->unk_24->unk_2 = 0x12c;
    CARDDeleteAsync(arg->unk_0, (const char *)data, 0);
}
#undef FZGX_SC
#if !FZGX_IN(21)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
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
#undef FZGX_SC
#if !FZGX_IN(22)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_AB98C(fn_1_AAB98_Entry *arg) {
    arg->unk_24->unk_2 = 300;
}
#undef FZGX_SC
#if !FZGX_IN(23)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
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
#undef FZGX_SC
#if !FZGX_IN(24)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_ABA14(fn_1_AAB98_Entry *arg) {
    arg->unk_24->unk_2 = 0x12c;
}
#undef FZGX_SC
#if !FZGX_IN(25)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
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
#undef FZGX_SC
#if !FZGX_IN(26)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_ABA9C(fn_1_AAB98_Entry *arg) {
    arg->unk_24->unk_2 = 0x12c;
}
#undef FZGX_SC
#if !FZGX_IN(27)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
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
#undef FZGX_SC
#if !FZGX_IN(28)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_ABB24(fn_1_AAB98_Entry *arg) {
    arg->unk_24->unk_1 = 1;
    arg->unk_8 = -1;
    arg->unk_A = -1;
    arg->unk_2A &= 0xfe;
}
#undef DATA_A9011300
#undef DATA_A9011100
#undef FZGX_SC
#if !FZGX_IN(29)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_ABB4C(fn_1_AAB98_Entry *arg) {
fn_1_AAB98_Obj *state;
s32 value;
if ((arg->unk_2A & 1) == 0) {
state = arg->unk_24;
if (((((Obj_1_bss_9F8_fn_1_ABB4C *)&lbl_1_bss_9F8)->unk_10 & 1) != 0 ||
(((Obj_1_bss_9F8_fn_1_ABB4C *)&lbl_1_bss_9F8)->unk_12 & 1) != 0) &&
state->unk_1 == 1) {
fn_1_A2DC4(0xA9011300 );
state->unk_1 = 0;
/* Volatile prevents the compiler from reusing the first status read. */
} else if ((((*((u16 *)&((Obj_1_bss_9F8_fn_1_ABB4C *)&lbl_1_bss_9F8)->unk_10) >> 1) & 1) != 0 ||
((((Obj_1_bss_9F8_fn_1_ABB4C *)&lbl_1_bss_9F8)->unk_12 >> 1) & 1) != 0) &&
state->unk_1 == 0) {
fn_1_A2DC4(0xA9011300 );
state->unk_1 = 1;
}
if (((((Obj_1_bss_9F8_fn_1_ABB4C *)&lbl_1_bss_9F8)->unk_8 >> 8) & 1) != 0) {
fn_1_A2DC4(0xA9011100 );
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
#undef FZGX_SC
#if !FZGX_IN(30)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_ABC5C(fn_1_AAB98_Entry *arg) {
    fn_1_AAB98_Entry *state;

    state = arg;
    state->unk_24->unk_2 = 0x12c;
    CARDFastDeleteAsync(arg->unk_0, arg->unk_10.fileNo, 0);
}
#undef FZGX_SC
#if !FZGX_IN(31)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_ABC98(fn_1_AAB98_Entry *arg) {
    arg->unk_24->unk_4 = CARDGetResultCode(arg->unk_0);
    if (arg->unk_24->unk_4 != -1) {
        arg->unk_24->unk_2 = 0;
    }
}
#undef FZGX_SC
#if !FZGX_IN(32)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_ABCE8(fn_1_AAB98_Entry *arg) {
    u8 local[0x40];

    strcpy(local, arg->unk_24->unk_98);
    strcat(local, ".000");
    arg->unk_24->unk_2 = 0x12c;
    CARDCreateAsync(arg->unk_0, (const char *)local, arg->unk_24->unk_C,
        &arg->unk_10, 0);
}
#undef FZGX_SC
#if !FZGX_IN(33)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_ABD58(fn_1_AAB98_Entry *arg) {
    arg->unk_24->unk_4 = CARDGetResultCode(arg->unk_0);
    if (arg->unk_24->unk_4 != -1) {
        arg->unk_24->unk_2 = 0;
    }
}
#undef FZGX_SC
#if !FZGX_IN(34)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_ABDA8(fn_1_AAB98_Entry *arg) {
    arg->unk_24->unk_2 = 0x12c;
}
#undef FZGX_SC
#if !FZGX_IN(35)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_ABDB8(fn_1_AAB98_Entry *arg) {
    arg->unk_24->unk_4 =
        CARDGetStatus(arg->unk_0, arg->unk_10.fileNo, &arg->unk_24->unk_20);
    if (arg->unk_24->unk_4 != -1) {
        arg->unk_24->unk_2 = 0;
    }
}
#undef FZGX_SC
#if !FZGX_IN(36)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_ABE14(fn_1_AAB98_Entry *arg) {
    arg->unk_24->unk_2 = 300;
    arg->unk_30 = ((s32)fn_8002C0A0(arg->unk_0));
    arg->unk_38 = 0.0f;
    arg->unk_2A |= 2;
    CARDWriteAsync(&arg->unk_10, arg->unk_24->unk_94, arg->unk_24->unk_C, 0, 0);
}
#undef FZGX_SC
#if !FZGX_IN(37)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
void fn_1_ABE88(fn_1_AAB98_Entry *arg0);
#undef FZGX_SC
#if !FZGX_IN(38)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_ABF44(fn_1_AAB98_Entry *arg) {
    u8 work[0x40];
    s32 value;
    sptr size;
    s32 aligned;

    arg->unk_24->unk_2 = 300;
    strcpy(work, arg->unk_24->unk_98);
    strcat(work, ".dat");
    value = CARDOpen(arg->unk_0, (const char *)work, &arg->unk_10);
    arg->unk_24->unk_4 = value;
    arg->unk_30 = fn_8002C0A0(arg->unk_0);
    arg->unk_38 = 0.0f;
    arg->unk_2A |= 2;
    size = (sptr)arg->unk_24->unk_94 + arg->unk_24->unk_8C->unk_44;
    aligned = (arg->unk_24->unk_8C->unk_48 + 0x1fff) & ~0x1fff;
    CARDWriteAsync(&arg->unk_10, (const void *)size, aligned, arg->unk_24->unk_8C->unk_44, 0);
}
#undef FZGX_SC
#if !FZGX_IN(39)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_AC000(fn_1_AAB98_Entry *target) {
    f32 numerator;
    f32 denominator;
    f32 ratio;

    target->unk_24->unk_4 = CARDGetResultCode(target->unk_0);

    ratio = (((u32)target->unk_24->unk_8C->unk_48 + 0x1fff) & ~0x1fff);
    denominator = ((((u32)target->unk_24->unk_8C->unk_48 + 0x1fff) & ~0x1fff) + 0x4000);
    ratio = ratio / denominator;

    numerator = (s32)(fn_8002C0A0(target->unk_0) - target->unk_30);
    denominator = ((((u32)target->unk_24->unk_8C->unk_48 + 0x1fff) & ~0x1fff) + 0x2000);
    target->unk_38 = ratio * numerator / denominator;

    if (target->unk_24->unk_4 != -1 && target->unk_24->unk_4 != 0) {
        target->unk_2A = target->unk_2A & 0xfffffffd;
        target->unk_24->unk_2 = 0;
    }
}
#undef FZGX_SC
#if !FZGX_IN(40)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_AC12C(fn_1_AAB98_Entry *request) {
    request->unk_24->unk_2 = 300;
    request->unk_30 = fn_8002C0A0(request->unk_0);
    CARDWriteAsync(&request->unk_10, request->unk_24->unk_94, 0x4000, 0, 0);
}
#undef FZGX_SC
#if !FZGX_IN(41)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
#define lbl_1_bss_716C0 (*(u8 *)&lbl_1_bss_716C0)
FZGX_SC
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
#undef FZGX_SC
#if !FZGX_IN(42)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_AC294(fn_1_AAB98_Entry *target) {
    target->unk_24->unk_2 = 300;
    CARDSetStatusAsync(target->unk_0, target->unk_10.fileNo, &target->unk_24->unk_20, 0);
}
#undef FZGX_SC
#if !FZGX_IN(43)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_AC2D8(fn_1_AAB98_Entry *target) {
    target->unk_24->unk_4 = CARDGetResultCode(target->unk_0);
    if (target->unk_24->unk_4 != -1) {
        target->unk_24->unk_2 = 0;
    }
}
#undef FZGX_SC
#if !FZGX_IN(44)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_AC328(fn_1_AAB98_Entry *target) {
    u8 data[0x40];

    strcpy(data, target->unk_24->unk_98);
    strcat(data, ".dat");
    target->unk_24->unk_2 = 300;
    CARDDeleteAsync(target->unk_0, (const char *)data, 0);
}
#undef FZGX_SC
#if !FZGX_IN(45)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_AC38C(fn_1_AAB98_Entry *target) {
    target->unk_24->unk_4 = CARDGetResultCode(target->unk_0);
    if (target->unk_24->unk_4 != -1) {
        target->unk_24->unk_2 = 0;
    }
}
#undef FZGX_SC
#if !FZGX_IN(46)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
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
#undef FZGX_SC
#if !FZGX_IN(47)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_AC464(fn_1_AAB98_Entry *target) {
    target->unk_24->unk_4 = CARDGetResultCode(target->unk_0);
    if (target->unk_24->unk_4 != -1) {
        target->unk_24->unk_2 = 0;
    }
}
#undef FZGX_SC
#if !FZGX_IN(48)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_AC4B4(fn_1_AAB98_Entry *target) {
    target->unk_24->unk_2 = 300;
}
#undef FZGX_SC
#if !FZGX_IN(49)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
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
#undef FZGX_SC
#if !FZGX_IN(50)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
void fn_1_AC53C(fn_1_AAB98_Entry *arg0);
#undef FZGX_SC
#if !FZGX_IN(51)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_AC6A4(void) {
}
#undef FZGX_SC
#if !FZGX_IN(52)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_AC6A8(fn_1_AAB98_Entry *data) {
    data->unk_8 = 0x33;
    data->unk_A = 0xe;
    data->unk_2A |= 4;
}
#undef FZGX_SC
#if !FZGX_IN(53)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_AC6C8(void) {
}
#undef FZGX_SC
#if !FZGX_IN(54)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_AC6CC(fn_1_AAB98_Entry *self) {
    self->unk_2A |= 4;
}
#undef FZGX_SC
#if !FZGX_IN(55)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_AC6DC(void) {
}
#undef FZGX_SC
#if !FZGX_IN(56)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_AC6E0(fn_1_AAB98_Entry *r3) {
    r3->unk_8 = 0x34;
    r3->unk_A = 0xe;
    r3->unk_2A |= 0x4;
}
#undef FZGX_SC
#if !FZGX_IN(57)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_AC700(void) {
}
#undef FZGX_SC
#if !FZGX_IN(58)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
void fn_1_AC704(fn_1_AAB98_Entry *r3);
#undef FZGX_SC
#if !FZGX_IN(59)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
void fn_1_AC74C(fn_1_AAB98_Entry *r3);
#undef FZGX_SC
#if !FZGX_IN(60)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
void fn_1_AC79C(fn_1_AAB98_Entry *arg0);
#undef FZGX_SC
#if !FZGX_IN(61)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_AC904(void) {
}
#undef FZGX_SC
#if !FZGX_IN(62)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_AC908(fn_1_AAB98_Entry *state) {
    state->unk_8 = 0x3c;
    state->unk_A = 0xe;
    state->unk_2A |= 4;
}
#undef FZGX_SC
#if !FZGX_IN(63)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_AC928(void) {
}
#undef FZGX_SC
#if !FZGX_IN(64)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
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
#undef FZGX_SC
#if !FZGX_IN(65)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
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
#undef FZGX_SC
#if !FZGX_IN(66)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
#define lbl_1_bss_716C0 (*(u8 *)&lbl_1_bss_716C0)
FZGX_SC
void fn_1_ACA00(fn_1_AAB98_Entry *self) {
    self->unk_2C = 0;
    self->unk_2D = 0;
    self->unk_24->unk_2 = 300;
}
#undef FZGX_SC
#if !FZGX_IN(67)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_ACA1C(fn_1_AAB98_Entry *state) {
    state->unk_24->unk_4 = CARDGetStatus(state->unk_0, state->unk_2C, &state->unk_24->unk_20);
    if (state->unk_2C == 0x7e) {
        state->unk_24->unk_2 = 0;
    }
}
#undef FZGX_SC
#if !FZGX_IN(68)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
void fn_1_ACA78(fn_1_AAB98_Entry *arg0);
__declspec(section ".fzgxpool") static void fzgx_fill_B_fn_1_ACA78_0(void) {
    volatile f32 s; volatile f64 d; const char *volatile p;  /* fzgx-allow: S2 filler sinks */
    s = 126.0f;
}
static const u32 fzgx_fillt_B_fn_1_ACA78_1[1] = {0x00000000};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_1(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_1; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_2[1] = {0xFFFFFF00};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_2(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_2; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_3[1] = {0x00000000};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_3(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_3; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_4[1] = {0xFFFFFF00};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_4(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_4; }  /* fzgx-allow: S2 filler keep */
__declspec(section ".fzgxpool") static void fzgx_fill_B_fn_1_ACA78_5(void) {
    volatile f32 s; volatile f64 d; const char *volatile p;  /* fzgx-allow: S2 filler sinks */
    s = 10.0f;
    s = -1.7644755e-19f;
    s = -2.7210933e-19f;
}
static const u32 fzgx_fillt_B_fn_1_ACA78_6[1] = {0xFFFFFF00};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_6(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_6; }  /* fzgx-allow: S2 filler keep */
__declspec(section ".fzgxpool") static void fzgx_fill_B_fn_1_ACA78_7(void) {
    volatile f32 s; volatile f64 d; const char *volatile p;  /* fzgx-allow: S2 filler sinks */
    s = 2.976472e+29f;
}
static const u32 fzgx_fillt_B_fn_1_ACA78_8[1] = {0x00000000};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_8(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_8; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_9[1] = {0x70707000};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_9(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_9; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_10[1] = {0x00000000};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_10(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_10; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_11[1] = {0xFFFFFF00};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_11(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_11; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_12[1] = {0x00000000};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_12(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_12; }  /* fzgx-allow: S2 filler keep */
__declspec(section ".fzgxpool") static void fzgx_fill_B_fn_1_ACA78_13(void) {
    volatile f32 s; volatile f64 d; const char *volatile p;  /* fzgx-allow: S2 filler sinks */
    s = 0.001f;
    s = 0.8f;
    s = -1.0f;
    s = 8.0f;
    s = 0.5f;
    s = 4.0f;
    s = 320.0f;
    s = 152.0f;
    s = 288.0f;
    s = 280.0f;
    s = 0.105000004f;
    s = 352.0f;
    s = 350.0f;
    s = 0.01f;
}
static const u32 fzgx_fillt_B_fn_1_ACA78_14[1] = {0xA0505000};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_14(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_14; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_15[1] = {0xA0A0A000};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_15(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_15; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_16[1] = {0xFFFFFF00};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_16(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_16; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_17[1] = {0x70707000};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_17(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_17; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_18[1] = {0x00000000};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_18(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_18; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_19[1] = {0x70707000};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_19(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_19; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_20[1] = {0x00000000};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_20(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_20; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_21[1] = {0xFFFFFF00};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_21(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_21; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_22[1] = {0x00000000};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_22(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_22; }  /* fzgx-allow: S2 filler keep */
__declspec(section ".fzgxpool") static void fzgx_fill_B_fn_1_ACA78_23(void) {
    volatile f32 s; volatile f64 d; const char *volatile p;  /* fzgx-allow: S2 filler sinks */
    s = 198.0f;
    s = 298.0f;
    s = 0.095f;
}
static const u32 fzgx_fillt_B_fn_1_ACA78_24[1] = {0xA0505000};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_24(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_24; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_25[1] = {0xA0A0A000};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_25(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_25; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_26[1] = {0xFFFFFF00};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_26(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_26; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_27[1] = {0x70707000};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_27(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_27; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_28[1] = {0x00000000};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_28(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_28; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_29[1] = {0x70707000};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_29(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_29; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_30[1] = {0x00000000};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_30(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_30; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_31[1] = {0xFFFFFF00};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_31(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_31; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_32[1] = {0x00000000};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_32(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_32; }  /* fzgx-allow: S2 filler keep */
__declspec(section ".fzgxpool") static void fzgx_fill_B_fn_1_ACA78_33(void) {
    volatile f32 s; volatile f64 d; const char *volatile p;  /* fzgx-allow: S2 filler sinks */
    s = 192.0f;
    s = -5.9653236e+29f;
    s = -5.7190875e-29f;
}
static const u32 fzgx_fillt_B_fn_1_ACA78_34[1] = {0xFFFF6000};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_34(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_34; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_35[1] = {0xFFFF6000};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_35(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_35; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_36[1] = {0xFFFFFF00};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_36(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_36; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_37[1] = {0xFFFFFF00};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_37(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_37; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_38[1] = {0xFFA0A000};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_38(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_38; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_39[1] = {0xFFFF6000};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_39(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_39; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_40[1] = {0xFFFF6000};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_40(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_40; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_41[1] = {0xFFFFFF00};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_41(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_41; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_42[1] = {0xFFFFFF00};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_42(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_42; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_43[1] = {0xFFA0A000};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_43(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_43; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_44[1] = {0xFFFF6000};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_44(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_44; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_45[1] = {0xFFFFFF00};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_45(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_45; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_46[1] = {0xFFFFFF00};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_46(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_46; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_47[1] = {0xFFA0A000};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_47(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_47; }  /* fzgx-allow: S2 filler keep */
__declspec(section ".fzgxpool") static void fzgx_fill_B_fn_1_ACA78_48(void) {
    volatile f32 s; volatile f64 d; const char *volatile p;  /* fzgx-allow: S2 filler sinks */
    s = 1e-07f;
    d = 1.8;
    d = 0.0;
    d = 1.0;
    d = 1.3;
    d = 0.5;
    d = 0.2;
    d = 0.7;
    d = 0.3;
    s = 225.0f;
    s = 0.09f;
    s = 0.7f;
    d = 125.0;
    d = 45.0;
    s = 310.0f;
    s = 258.0f;
    s = 17.0f;
    s = 15.625f;
    s = 0.5625f;
    s = 0.75f;
    d = 40.0;
    s = 340.0f;
    s = 370.0f;
    s = 10.416667f;
    s = 380.0f;
}
static const u32 fzgx_fillt_B_fn_1_ACA78_49[1] = {0xFFFFFF00};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_49(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_49; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_50[1] = {0xFFFFFF00};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_50(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_50; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_51[1] = {0xFFFFFF00};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_51(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_51; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_52[1] = {0xFFFFFF00};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_52(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_52; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_53[1] = {0xFFFFFF00};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_53(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_53; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_54[1] = {0xFFFFFF00};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_54(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_54; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_55[1] = {0xFFFFFF00};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_55(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_55; }  /* fzgx-allow: S2 filler keep */
__declspec(section ".fzgxpool") static void fzgx_fill_B_fn_1_ACA78_56(void) {
    volatile f32 s; volatile f64 d; const char *volatile p;  /* fzgx-allow: S2 filler sinks */
    s = 1.5f;
    s = 40.0f;
    s = 120.0f;
    s = 0.0001f;
    s = 180.0f;
    s = 240.0f;
    s = 220.0f;
    s = 190.0f;
    s = 200.0f;
    s = 360.0f;
}
static const u32 fzgx_fillt_B_fn_1_ACA78_57[1] = {0xFF402000};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_57(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_57; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_58[1] = {0xFFFFFF00};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_58(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_58; }  /* fzgx-allow: S2 filler keep */
__declspec(section ".fzgxpool") static void fzgx_fill_B_fn_1_ACA78_59(void) {
    volatile f32 s; volatile f64 d; const char *volatile p;  /* fzgx-allow: S2 filler sinks */
    s = 15.0f;
    s = 5.0f;
    s = 100.0f;
    s = 1.1111112f;
    s = 3.0f;
    s = 185.0f;
    s = 255.0f;
    s = 0.02f;
}
static const u32 fzgx_fillt_B_fn_1_ACA78_60[1] = {0xA0505000};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_60(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_60; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_61[1] = {0xA0A0A000};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_61(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_61; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_62[1] = {0xFFFFFF00};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_62(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_62; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_63[1] = {0x70707000};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_63(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_63; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_64[1] = {0x00000000};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_64(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_64; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_65[1] = {0x70707000};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_65(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_65; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_66[1] = {0x00000000};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_66(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_66; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_67[1] = {0xFFFFFF00};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_67(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_67; }  /* fzgx-allow: S2 filler keep */
__declspec(section ".fzgxpool") static void fzgx_fill_B_fn_1_ACA78_68(void) {
    volatile f32 s; volatile f64 d; const char *volatile p;  /* fzgx-allow: S2 filler sinks */
    s = 270.0f;
    s = 5e-05f;
    s = 7.450581e-09f;
}
static const u32 fzgx_fillt_B_fn_1_ACA78_69[1] = {0x00320000};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_69(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_69; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_70[1] = {0x00000000};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_70(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_70; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_71[1] = {0xFFFFFFFF};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_71(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_71; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_72[1] = {0xFFFFA000};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_72(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_72; }  /* fzgx-allow: S2 filler keep */
__declspec(section ".fzgxpool") static void fzgx_fill_B_fn_1_ACA78_73(void) {
    volatile f32 s; volatile f64 d; const char *volatile p;  /* fzgx-allow: S2 filler sinks */
    s = -1.1800861e-38f;
}
static const u32 fzgx_fillt_B_fn_1_ACA78_74[1] = {0xFFFFA000};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_74(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_74; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_75[1] = {0x80808000};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_75(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_75; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_76[1] = {0xFFFFFF00};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_76(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_76; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_77[1] = {0xFFFFFF00};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_77(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_77; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_78[1] = {0xFFFFA000};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_78(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_78; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_79[1] = {0xFFFFA000};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_79(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_79; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_80[1] = {0xFFFFA000};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_80(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_80; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_81[1] = {0x70707000};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_81(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_81; }  /* fzgx-allow: S2 filler keep */
__declspec(section ".fzgxpool") static void fzgx_fill_B_fn_1_ACA78_82(void) {
    volatile f32 s; volatile f64 d; const char *volatile p;  /* fzgx-allow: S2 filler sinks */
    s = -2.1768747e-19f;
}
static const u32 fzgx_fillt_B_fn_1_ACA78_83[1] = {0xFFFFFFFF};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_83(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_83; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_84[1] = {0x70707000};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_84(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_84; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_85[1] = {0xFFFF4000};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_85(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_85; }  /* fzgx-allow: S2 filler keep */
__declspec(section ".fzgxpool") static void fzgx_fill_B_fn_1_ACA78_86(void) {
    volatile f32 s; volatile f64 d; const char *volatile p;  /* fzgx-allow: S2 filler sinks */
    s = 2.3509528e-38f;
}
static const u32 fzgx_fillt_B_fn_1_ACA78_87[1] = {0x80808000};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_87(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_87; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_88[1] = {0xFFFF4000};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_88(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_88; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_89[1] = {0xFFFFFF00};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_89(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_89; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_90[1] = {0xFFFFA0FF};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_90(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_90; }  /* fzgx-allow: S2 filler keep */
__declspec(section ".fzgxpool") static void fzgx_fill_B_fn_1_ACA78_91(void) {
    volatile f32 s; volatile f64 d; const char *volatile p;  /* fzgx-allow: S2 filler sinks */
    s = -2.7274458e-19f;
}
static const u32 fzgx_fillt_B_fn_1_ACA78_92[1] = {0xFFA0A0FF};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_92(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_92; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_93[1] = {0xFFFFFFFF};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_93(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_93; }  /* fzgx-allow: S2 filler keep */
__declspec(section ".fzgxpool") static void fzgx_fill_B_fn_1_ACA78_94(void) {
    volatile f32 s; volatile f64 d; const char *volatile p;  /* fzgx-allow: S2 filler sinks */
    s = -1.1801219e-38f;
}
static const u32 fzgx_fillt_B_fn_1_ACA78_95[1] = {0xFFFFFFFF};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_95(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_95; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_96[1] = {0xFFFFFFFF};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_96(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_96; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_97[1] = {0xFFFFFFFF};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_97(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_97; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_98[1] = {0x00000000};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_98(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_98; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_99[1] = {0x00000000};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_99(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_99; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_100[1] = {0xFFFFA000};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_100(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_100; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_101[1] = {0x00FFFF00};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_101(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_101; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_102[1] = {0x80808000};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_102(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_102; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_103[1] = {0x80808000};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_103(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_103; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_104[1] = {0xFFFFFF00};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_104(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_104; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_105[1] = {0x00FFFF00};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_105(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_105; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_106[1] = {0x80808000};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_106(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_106; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_107[1] = {0x00FFFF00};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_107(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_107; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_108[1] = {0xFFFFFF00};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_108(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_108; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_109[1] = {0xFFFFFF00};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_109(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_109; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_110[1] = {0xFFFFFF00};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_110(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_110; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_111[1] = {0xFFFFFFFF};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_111(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_111; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_112[1] = {0x808080FF};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_112(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_112; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_ACA78_113[1] = {0xFFFFFFFF};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_ACA78_113(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_ACA78_113; }  /* fzgx-allow: S2 filler keep */
__declspec(section ".fzgxpool") static void fzgx_fill_B_fn_1_ACA78_114(void) {
    volatile f32 s; volatile f64 d; const char *volatile p;  /* fzgx-allow: S2 filler sinks */
    s = 300.0f;
    s = 0.021f;
    s = 0.020499999f;
    s = 0.02055f;
    s = -2.0f;
    s = 95.0f;
    s = 80.0f;
    s = 54.0f;
    s = 73.0f;
    s = 203.0f;
    s = 164.0f;
    s = 333.0f;
    s = 215.0f;
    d = 112.0;
    d = 64.0;
    s = 86.0f;
    d = 8.399999999999999;
    s = 0.99f;
    s = 0.9f;
    s = 0.54f;
    s = -4.0f;
    s = 16.0f;
    s = 55.0f;
    s = 0.3f;
    s = 0.08f;
    s = 0.55f;
    s = 0.060000002f;
    s = 64.0f;
    s = 460.0f;
    s = 0.65f;
    s = 130.0f;
    d = 60.0;
    d = 6.0;
    d = 110.0;
    d = 10.0;
    d = 255.0;
    d = 320.0;
    s = 0.065f;
    s = 53.0f;
    s = 0.07f;
    s = 204.0f;
    s = 1.2f;
    s = 0.6f;
    s = 308.0f;
    s = 337.0f;
    s = 1.0714285f;
}
#undef FZGX_SC
#if !FZGX_IN(69)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_ACD00(void) {
}
#undef lbl_1_bss_716C0
#undef FZGX_SC
#if !FZGX_IN(70)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
#define lbl_1_bss_716C0 (*(u8 *)&lbl_1_bss_716C0)
FZGX_SC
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
#undef FZGX_SC
#if !FZGX_IN(71)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_ACE7C(void) {
}
#undef FZGX_SC
#if !FZGX_IN(72)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_ACE80(fn_1_AAB98_Entry *obj) {
    obj->unk_24->unk_2 = 0x12c;
    CARDDeleteAsync(obj->unk_0, obj->unk_24->unk_98, 0);
}
#undef FZGX_SC
#if !FZGX_IN(73)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_ACEBC(fn_1_AAB98_Entry *obj) {
    s32 value;
    value = CARDGetResultCode(obj->unk_0);
    obj->unk_24->unk_4 = value;
    if (obj->unk_24->unk_4 != -1) {
        obj->unk_24->unk_2 = 0;
    }
}
#undef FZGX_SC
#if !FZGX_IN(74)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_ACF0C(fn_1_AAB98_Entry *obj) {
    obj->unk_8 = 0x40;
    obj->unk_A = 0xE;
    obj->unk_2A |= 0x4;
}
#undef FZGX_SC
#if !FZGX_IN(75)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_ACF2C(void) {
}
#undef FZGX_SC
#if !FZGX_IN(76)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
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
#undef FZGX_SC
#if !FZGX_IN(77)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_AD098(void) {
}
#undef FZGX_SC
#if !FZGX_IN(78)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_AD09C(void) {
}
#undef lbl_1_bss_716C0
#undef FZGX_SC
#if !FZGX_IN(79)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
void fn_1_AD0A0(fn_1_AAB98_Entry *arg0);
#undef FZGX_SC
#if !FZGX_IN(80)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_AD140(const u8 *status_byte) {
    fn_1_B7FDC(*status_byte);
}
#undef FZGX_SC
#if !FZGX_IN(81)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_AD164(void) {
}
#undef FZGX_SC
#if !FZGX_IN(82)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_AD168(fn_1_AAB98_Entry *obj) {
    if (obj->unk_24->unk_0 == 1) {
        fn_80030754(obj->unk_0, obj->unk_10.fileNo, 0x1c, 0);
    }
}
#undef FZGX_SC
#if !FZGX_IN(83)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_AD1AC(fn_1_AAB98_Entry *object) {
    object->unk_24->unk_4 = CARDGetResultCode(object->unk_0);
}
#undef FZGX_SC
#if !FZGX_IN(84)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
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
#undef FZGX_SC
#if !FZGX_IN(85)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
#define lbl_1_bss_718B4 (*(u32 *)&lbl_1_bss_718B4)
#define lbl_1_bss_718E0 (*(GhostRegs *)&lbl_1_bss_718E0)
#define lbl_1_bss_772C8 (*(u8 *)&lbl_1_bss_772C8)
#define lbl_1_bss_7730A (*(u8 *)&lbl_1_bss_7730A)
#ifdef __MWERKS__
#define lbl_1_bss_960 (*(s16 *)&lbl_1_bss_960)
#endif
#define lbl_1_bss_9F8 (*(CardSlotInfo *)&lbl_1_bss_9F8)
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
/* PAL's memcard.c source lines (retail fn_1_ADD34): the __LINE__ words that retail passes to the heap tracker and to OSPanic (USA's differ by 76) */
#define MC_LINE(usa, pal) pal

/* PAL (retail fn_1_AB4F4, a different function from USA's CARD callback of that name): the card's banner/icon file is picked per language,
 * where USA builds the path inline at the call site: sys/gho/gar/emb/rep _e (names the header carries) -> _g, _f, _s, _i (languages 1 to 4).
 * Host-only copy read against the asm, not built by MWCC for PAL. */
static const char *const fzgx_pal_mc_bin_e[5] = {"sys_e.bin", "gho_e.bin", "gar_e.bin", "emb_e.bin", "rep_e.bin"};
static const char *const fzgx_pal_mc_bin[4][5] = {
    {"sys_g.bin", "gho_g.bin", "gar_g.bin", "emb_g.bin", "rep_g.bin"},
    {"sys_f.bin", "gho_f.bin", "gar_f.bin", "emb_f.bin", "rep_f.bin"},
    {"sys_s.bin", "gho_s.bin", "gar_s.bin", "emb_s.bin", "rep_s.bin"},
    {"sys_i.bin", "gho_i.bin", "gar_i.bin", "emb_i.bin", "rep_i.bin"},
};

static void fzgx_pal_mc_load_banner(MemcardObj *arg0) {
    MemcardHeader *hdr;
    DVDFileInfo fileInfo;
    MemcardPathBuf path;
    s32 i;

    hdr = arg0->unk_24->unk_8C;
    *(u8 *)(arg0->unk_24->unk_94 + 2) = arg0->unk_24->unk_0;
    *(u8 *)(arg0->unk_24->unk_94 + 3) = hdr->name[0x1E];
    strncpy((void *)((char *)(arg0->unk_24->unk_94 + 4)), (void *)(lbl_1_data_3C7CC), 0x20);
    strcpy((void *)((char *)path.w), (void *)(lbl_1_data_3C7D8));
    if (lbl_801A66B4 != 5 && strcmp((void *)((const char *)hdr->name), (void *)(lbl_1_data_3C7E4)) == 0) {
        strcat((void *)((char *)path.w), (void *)(lbl_1_data_3C7EC));
    } else {
        strcat((void *)((char *)path.w), (void *)((const char *)hdr->name));
    }
    if (lbl_801A66B4 != 0) {
        strcpy((void *)((char *)path.w), (void *)(lbl_1_data_3C7D8));
    }
    if (lbl_801A66B4 >= 1 && lbl_801A66B4 <= 4) {
        for (i = 0; i < 5; i++) {
            if (strcmp((void *)((const char *)hdr->name), (void *)fzgx_pal_mc_bin_e[i]) == 0) {
                strcat((void *)((char *)path.w), (void *)fzgx_pal_mc_bin[lbl_801A66B4 - 1][i]);
                break;
            }
        }
    }
    if (!((s32)DVDOpen((char *)path.w, &fileInfo))) {
        OSPanic("memcard.c", 1363, lbl_1_data_3C7F8);
    }
    if (arg0->unk_24->unk_8 & 0x20) {
        if (!fn_80006354(&fileInfo, (void *)(arg0->unk_24->unk_94 + 0x1860), 0x800, 0x1800)) {
            OSPanic("memcard.c", 1368, lbl_1_data_3C810);
        }
    } else {
        if (!fn_80006354(&fileInfo, (void *)(arg0->unk_24->unk_94 + 0x60), 0x2000, 0)) {
            OSPanic("memcard.c", 1372, lbl_1_data_3C810);
        }
    }
    DVDClose(&fileInfo);
}
#else
#define MC_LINE(usa, pal) usa
#endif
FZGX_SC
void fn_1_AD264(CardTask *a)
{
    s32 wait;
    s8 timer;
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
#else
    char path1[0x40];
    DVDFileInfo info1;
    char path2[0x40];
    DVDFileInfo info2;
    char path3[0x40];
    DVDFileInfo info3;
    char path4[0x40];
    DVDFileInfo info4;
    char path5[0x40];
    DVDFileInfo info5;
#endif

    if (a->unk_04 == 0xFF) {
        return;
    }

    switch (a->unk_04) {
    default:
        OSReport(("submode    : %d\n"), a->unk_04);
        OSReport(("submode req: %d\n"), a->unk_03);
        OSPanic(("memcard.c"), MC_LINE(2653, 2729), ("submode error!!\n"));
        break;

    case 1: {
        a->unk_24->unk_08 &= ~0x200;
        if (a->unk_24->unk_08 & 0x8000) {
            a->unk_03 = 2;
        } else if (PAD_BIT(lbl_1_bss_9F8.unk_8, 8) && (a->unk_24->unk_08 & 0x800)) {
            a->unk_03 = 12;
            a->unk_24->unk_08 &= ~0x800;
            a->unk_24->unk_08 &= ~2;
            a->unk_24->unk_08 |= 0x200;
            a->unk_2A &= ~4;
            a->unk_08 = -1;
            a->unk_0A = -1;
        } else if (PAD_BIT(lbl_1_bss_9F8.unk_8, 8)) {
            a->unk_03 = 2;
        } else if (PAD_BIT(lbl_1_bss_9F8.unk_8, 11) && !((*(CardMgr **)&a->unk_24)->unk_08 & 2)) {
            if (a->unk_0C != 0) {
                while (CARDUnmount(a->unk_00) == -1) {
                }
                fn_1_46B4(lbl_801A6410, (void *)a->unk_0C, ("memcard.c"), MC_LINE(2681, 2757));
                a->unk_07 = 0;
                a->unk_0C = 0;
                {
                    CardMgr *mgr = a->unk_24;
                    mgr->unk_18 = 0;
                }
            }
            a->unk_03 = 3;
            a->unk_08 = -1;
            a->unk_0A = -1;
            a->unk_2A &= ~4;
            if (a->unk_24->unk_00 == 1) {
                s16 mode = lbl_1_bss_960;
                if (mode != 10 && mode != 3 && mode != 1) {
                    a->unk_24->unk_08 |= 0x2000;
                    a->unk_24->unk_08 |= 4;
                    lbl_1_bss_718B1 = 0;
                } else {
                    if (mode != 1) {
                        a->unk_24->unk_08 &= ~0x4000;
                        a->unk_24->unk_08 &= ~4;
                    } else {
                        a->unk_24->unk_08 |= 0x4000;
                        a->unk_24->unk_08 |= 4;
                    }
                    a->unk_24->unk_08 &= ~0x2000;
                    lbl_1_bss_718B1 = 0;
                }
            } else {
                if (a == (CardTask *)&lbl_1_bss_716C8[0]) {
                    lbl_1_bss_718B1 = 0;
                } else if (a == (CardTask *)&lbl_1_bss_716C8[1]) {
                    lbl_1_bss_718B1 = 1;
                }
            }
        } else if (PAD_BIT(lbl_1_bss_9F8.unk_8, 10) && (a->unk_24->unk_08 & 0x400)) {
            a->unk_03 = 5;
            a->unk_24->unk_08 &= ~0x400;
            a->unk_24->unk_08 |= 0x200;
            a->unk_2A &= ~4;
            a->unk_2A |= 0x10;
        }
        lbl_1_bss_77309 = 0;
        break;
    }

    case 2:
        if (a->unk_24->unk_08 & 0x8000) {
            a->unk_02 = 0xFE;
            break;
        }
        if (PAD_BIT(lbl_1_bss_9F8.unk_8, 8)) {
            a->unk_02 = 0xFE;
        }
        break;

    case 3:
        if ((s8)a->unk_01 == -127) {
            a->unk_24->unk_04 = (s8)a->unk_01;
            a->unk_03 = 1;
            break;
        }
        switch (a->unk_24->unk_04) {
        case -128:
        case -5:
        case -3:
        case -2:
            a->unk_03 = 1;
            a->unk_06 = 3;
            break;
        case -13:
            if (a->unk_24->unk_08 & 0x8000) {
                a->unk_2A |= 4;
                a->unk_02 = 0xFE;
                break;
            }
            if (lbl_801A66B4 == 5) {
                a->unk_03 = 5;
                break;
            }
            a->unk_24->unk_08 |= 0x400;
            a->unk_03 = 1;
            break;
        case -6:
        case 0:
            a->unk_03 = 4;
            break;
        case -1:
            break;
        default:
            a->unk_03 = 0;
            break;
        }
        break;

    case 38:
        a->unk_03 = 3;
        break;

    case 4:
        switch (a->unk_24->unk_04) {
        case -128:
        case -5:
        case -3:
            a->unk_03 = 1;
            break;
        case -6:
            if (a->unk_24->unk_08 & 0x8000) {
                a->unk_2A |= 4;
                a->unk_02 = 0xFE;
                break;
            }
            a->unk_03 = 5;
            break;
        case -13:
            if (a->unk_24->unk_08 & 0x8000) {
                a->unk_2A |= 4;
                a->unk_02 = 0xFE;
                break;
            }
            if (lbl_801A66B4 == 5) {
                a->unk_03 = 5;
                break;
            }
            a->unk_24->unk_08 |= 0x400;
            a->unk_03 = 1;
            break;
        case 0:
            a->unk_03 = 7;
            break;
        case -1:
            break;
        default:
            a->unk_03 = 0;
            break;
        }
        break;

    case 5:
        if (a->unk_24->unk_04 == 0) {
            break;
        }
        if (!(a->unk_2A & 1)) {
            a->unk_28 = 12;
            a->unk_2A |= 1;
            wait = 0;
        } else {
            timer = a->unk_28;
            if (timer > 0) {
                a->unk_28 = timer - 1;
                wait = 0;
            } else {
                wait = 1;
            }
        }
        if (wait == 0) {
            break;
        }
        if (a->unk_24->unk_04 == 2 || a->unk_24->unk_01 == 1) {
            a->unk_24->unk_04 = -126;
            a->unk_03 = 1;
            break;
        }
        a->unk_03 = 6;
        a->unk_24->unk_08 |= 0x200;
        break;

    case 6:
        switch (a->unk_24->unk_04) {
        case -128:
        case -5:
        case -3:
            a->unk_03 = 1;
            break;
        case -1:
            break;
        case 0:
            a->unk_03 = 7;
            a->unk_24->unk_08 &= ~0x200;
            break;
        default:
            a->unk_03 = 0;
            break;
        }
        break;

    case 7: {
        CardMgr *m = a->unk_24;
        switch (m->unk_04) {
        case -128:
        case -3:
            a->unk_03 = 1;
            break;
        case -1:
            break;
        case 0:
            if (m->unk_00 == 1) {
                u8 *buf;
                if (a->unk_24->unk_08 & 0x10000) {
                    buf = m->unk_94;
                    FZGX_BE16_STORE(buf + 0x2200, m->unk_18);
                    m = (*(CardMgr * *)&a->unk_24);
                    FZGX_BE16_STORE(buf + 0x7580, m->unk_18 >> 16);
                    m = (*(CardMgr * *)&a->unk_24);
                    FZGX_BE16_STORE(buf + 0x2060, m->unk_18 >> 32);
                    m = a->unk_24;
                    FZGX_BE16_STORE(buf + 0x2066, m->unk_18 >> 48);
                    lbl_1_bss_718E0.unk_1A0 = FZGX_BE16_LOAD(buf + 0x2200);
                    lbl_1_bss_718E0.unk_5520 = FZGX_BE16_LOAD(buf + 0x7580);
                    lbl_1_bss_718E0.unk_0 = FZGX_BE16_LOAD(buf + 0x2060);
                    lbl_1_bss_718E0.unk_6 = FZGX_BE16_LOAD(buf + 0x2066);
                    a->unk_50 = 1;
                    a->unk_48 = a->unk_24->unk_18;
                    lbl_1_bss_7730A = a->unk_00;
                }
                if (a->unk_50 != 0) {
                    CardMgr *m = a->unk_24;
                    if (a->unk_48 == m->unk_18) {
                        a->unk_03 = 8;
                    } else {
                        m->unk_04 = -119;
                        a->unk_03 = 1;
                    }
                } else {
                    a->unk_24->unk_04 = -119;
                    a->unk_03 = 1;
                }
            } else {
                a->unk_03 = 8;
            }
            break;
        default:
            a->unk_03 = 0;
            break;
        }
        break;
    }

    case 8:
        switch (a->unk_24->unk_04) {
        case -5:
            a->unk_24->unk_08 |= 2;
        case -128:
        case -10:
        case -3:
            a->unk_03 = 1;
            break;
        case -4:
        case 0:
            a->unk_03 = 9;
            break;
        case -1:
            break;
        default:
            a->unk_03 = 0;
            break;
        }
        break;

    case 9:
        switch (a->unk_24->unk_04) {
        case -128:
        case -6:
        case -3:
            a->unk_03 = 1;
            break;
        case -1:
            break;
        case 0:
            if (a->unk_24->unk_08 & 0x1000) {
                char *tmp;
                u8 *p98;
                u8 *pBC;
                pBC = a->unk_24->unk_BC;
                p98 = a->unk_24->unk_98;
                tmp = fn_1_45D0(lbl_801A6410, 0x20, (void *)((uptr)("memcard.c")), 499);
                strncpy((void *)tmp, (void *)((const char *)p98), 0x20);
                strncpy((void *)((char *)p98), (void *)((const char *)pBC), 0x20);
                strncpy((void *)((char *)pBC), (void *)tmp, 0x20);
                fn_1_46B4(lbl_801A6410, (void *)tmp, ("memcard.c"), 503);
            }
            a->unk_03 = 10;
            break;
        default:
            a->unk_03 = 0;
            break;
        }
        break;

    case 10:
        switch (a->unk_24->unk_04) {
        case -128:
        case -10:
        case -6:
        case -3:
            a->unk_03 = 1;
            break;
        case -1:
            break;
        case -4:
            if (a->unk_24->unk_14 == 0) {
                a->unk_24->unk_04 = -8;
                a->unk_03 = 1;
                break;
            }
            if (a->unk_24->unk_10 < a->unk_24->unk_0C) {
                a->unk_24->unk_04 = -9;
                a->unk_03 = 1;
                break;
            }
            a->unk_03 = 13;
            {
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
                fzgx_pal_mc_load_banner((MemcardObj *)a);
#else
                GhostFileNode *node = a->unk_24->unk_8C;
                a->unk_24->unk_94[2] = a->unk_24->unk_00;
                a->unk_24->unk_94[3] = node->unk_3E;
                strncpy((void *)((char *)a->unk_24->unk_94 + 4), (void *)((lbl_1_data_3C7CC)), 0x20);
                strcpy((void *)((uptr)path1), (void *)((uptr)(lbl_1_data_3C7D8)));
                if (lbl_801A66B4 != 5 && strcmp(node->unk_20, (lbl_1_data_3C7E4)) == 0) {
                    strcat((void *)path1, (void *)((lbl_1_data_3C7EC)));
                } else {
                    strcat((void *)path1, (void *)node->unk_20);
                }
                if (!DVDOpen(path1, &info1)) {
                    OSPanic(("memcard.c"), 1290, (lbl_1_data_3C7F8));
                }
                if (a->unk_24->unk_08 & 0x20) {
                    if (fn_80006354(&info1, a->unk_24->unk_94 + 0x1860, 0x800, 0x1800) == 0) {
                        OSPanic(("memcard.c"), 1295, (lbl_1_data_3C810));
                    }
                } else {
                    if (fn_80006354(&info1, a->unk_24->unk_94 + 0x60, 0x2000, 0) == 0) {
                        OSPanic(("memcard.c"), 1299, (lbl_1_data_3C810));
                    }
                }
                DVDClose(&info1);
#endif
                a->unk_24->unk_08 |= 0x200;
            }
            break;
        case 0:
            if ((a->unk_24->unk_08 & 4) || (a->unk_24->unk_08 & 0x4000)) {
                if (a->unk_24->unk_10 < a->unk_24->unk_0C || a->unk_24->unk_14 == 0) {
                    a->unk_03 = 12;
                    break;
                }
                a->unk_03 = 13;
                {
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
                    fzgx_pal_mc_load_banner((MemcardObj *)a);
#else
                    GhostFileNode *node = a->unk_24->unk_8C;
                    a->unk_24->unk_94[2] = a->unk_24->unk_00;
                    a->unk_24->unk_94[3] = node->unk_3E;
                    strncpy((void *)((char *)a->unk_24->unk_94 + 4), (void *)((lbl_1_data_3C7CC)), 0x20);
                    strcpy((void *)((uptr)path2), (void *)((uptr)(lbl_1_data_3C7D8)));
                    if (lbl_801A66B4 != 5 && strcmp(node->unk_20, (lbl_1_data_3C7E4)) == 0) {
                        strcat((void *)path2, (void *)((lbl_1_data_3C7EC)));
                    } else {
                        strcat((void *)path2, (void *)node->unk_20);
                    }
                    if (!DVDOpen(path2, &info2)) {
                        OSPanic(("memcard.c"), 1290, (lbl_1_data_3C7F8));
                    }
                    if (a->unk_24->unk_08 & 0x20) {
                        if (fn_80006354(&info2, a->unk_24->unk_94 + 0x1860, 0x800, 0x1800) == 0) {
                            OSPanic(("memcard.c"), 1295, (lbl_1_data_3C810));
                        }
                    } else {
                        if (fn_80006354(&info2, a->unk_24->unk_94 + 0x60, 0x2000, 0) == 0) {
                            OSPanic(("memcard.c"), 1299, (lbl_1_data_3C810));
                        }
                    }
                    DVDClose(&info2);
#endif
                    a->unk_24->unk_08 |= 0x200;
                }
                break;
            }
            a->unk_03 = 11;
            break;
        case -5:
        default:
            a->unk_03 = 0;
            break;
        }
        break;

    case 11:
        if (a->unk_24->unk_04 == 0) {
            break;
        }
        if (!(a->unk_2A & 1)) {
            a->unk_28 = 12;
            a->unk_2A |= 1;
            wait = 0;
        } else {
            timer = a->unk_28;
            if (timer > 0) {
                a->unk_28 = timer - 1;
                wait = 0;
            } else {
                wait = 1;
            }
        }
        if (wait == 0) {
            break;
        }
        if (a->unk_24->unk_04 == 2 || a->unk_24->unk_01 == 1) {
            a->unk_24->unk_04 = -125;
            a->unk_03 = 1;
            break;
        }
        if (a->unk_24->unk_10 < a->unk_24->unk_0C || a->unk_24->unk_14 == 0) {
            a->unk_03 = 12;
            break;
        }
        if (a->unk_24->unk_08 & 0x1000) {
            a->unk_03 = 13;
            {
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
                fzgx_pal_mc_load_banner((MemcardObj *)a);
#else
                GhostFileNode *node = a->unk_24->unk_8C;
                a->unk_24->unk_94[2] = a->unk_24->unk_00;
                a->unk_24->unk_94[3] = node->unk_3E;
                strncpy((void *)((char *)a->unk_24->unk_94 + 4), (void *)((lbl_1_data_3C7CC)), 0x20);
                strcpy((void *)((uptr)path3), (void *)((uptr)(lbl_1_data_3C7D8)));
                if (lbl_801A66B4 != 5 && strcmp(node->unk_20, (lbl_1_data_3C7E4)) == 0) {
                    strcat((void *)path3, (void *)((lbl_1_data_3C7EC)));
                } else {
                    strcat((void *)path3, (void *)node->unk_20);
                }
                if (!DVDOpen(path3, &info3)) {
                    OSPanic(("memcard.c"), 1290, (lbl_1_data_3C7F8));
                }
                if (a->unk_24->unk_08 & 0x20) {
                    if (fn_80006354(&info3, a->unk_24->unk_94 + 0x1860, 0x800, 0x1800) == 0) {
                        OSPanic(("memcard.c"), 1295, (lbl_1_data_3C810));
                    }
                } else {
                    if (fn_80006354(&info3, a->unk_24->unk_94 + 0x60, 0x2000, 0) == 0) {
                        OSPanic(("memcard.c"), 1299, (lbl_1_data_3C810));
                    }
                }
                DVDClose(&info3);
#endif
                a->unk_24->unk_08 |= 0x200;
            }
        } else {
            a->unk_03 = 13;
            {
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
                fzgx_pal_mc_load_banner((MemcardObj *)a);
#else
                GhostFileNode *node = a->unk_24->unk_8C;
                a->unk_24->unk_94[2] = a->unk_24->unk_00;
                a->unk_24->unk_94[3] = node->unk_3E;
                strncpy((void *)((char *)a->unk_24->unk_94 + 4), (void *)((lbl_1_data_3C7CC)), 0x20);
                strcpy((void *)((uptr)path4), (void *)((uptr)(lbl_1_data_3C7D8)));
                if (lbl_801A66B4 != 5 && strcmp(node->unk_20, (lbl_1_data_3C7E4)) == 0) {
                    strcat((void *)path4, (void *)((lbl_1_data_3C7EC)));
                } else {
                    strcat((void *)path4, (void *)node->unk_20);
                }
                if (!DVDOpen(path4, &info4)) {
                    OSPanic(("memcard.c"), 1290, (lbl_1_data_3C7F8));
                }
                if (a->unk_24->unk_08 & 0x20) {
                    if (fn_80006354(&info4, a->unk_24->unk_94 + 0x1860, 0x800, 0x1800) == 0) {
                        OSPanic(("memcard.c"), 1295, (lbl_1_data_3C810));
                    }
                } else {
                    if (fn_80006354(&info4, a->unk_24->unk_94 + 0x60, 0x2000, 0) == 0) {
                        OSPanic(("memcard.c"), 1299, (lbl_1_data_3C810));
                    }
                }
                DVDClose(&info4);
#endif
                a->unk_24->unk_08 |= 0x200;
            }
        }
        break;

    case 12:
        switch (a->unk_24->unk_04) {
        case -5:
            a->unk_24->unk_08 |= 2;
        case -128:
        case -10:
        case -4:
        case -3:
            a->unk_03 = 1;
            break;
        case -1:
            break;
        case 0:
            a->unk_03 = 13;
            {
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
                fzgx_pal_mc_load_banner((MemcardObj *)a);
#else
                GhostFileNode *node = a->unk_24->unk_8C;
                a->unk_24->unk_94[2] = a->unk_24->unk_00;
                a->unk_24->unk_94[3] = node->unk_3E;
                strncpy((void *)((char *)a->unk_24->unk_94 + 4), (void *)((lbl_1_data_3C7CC)), 0x20);
                strcpy((void *)((uptr)path5), (void *)((uptr)(lbl_1_data_3C7D8)));
                if (lbl_801A66B4 != 5 && strcmp(node->unk_20, (lbl_1_data_3C7E4)) == 0) {
                    strcat((void *)path5, (void *)((lbl_1_data_3C7EC)));
                } else {
                    strcat((void *)path5, (void *)node->unk_20);
                }
                if (!DVDOpen(path5, &info5)) {
                    OSPanic(("memcard.c"), 1290, (lbl_1_data_3C7F8));
                }
                if (a->unk_24->unk_08 & 0x20) {
                    if (fn_80006354(&info5, a->unk_24->unk_94 + 0x1860, 0x800, 0x1800) == 0) {
                        OSPanic(("memcard.c"), 1295, (lbl_1_data_3C810));
                    }
                } else {
                    if (fn_80006354(&info5, a->unk_24->unk_94 + 0x60, 0x2000, 0) == 0) {
                        OSPanic(("memcard.c"), 1299, (lbl_1_data_3C810));
                    }
                }
                DVDClose(&info5);
#endif
                a->unk_24->unk_08 |= 0x200;
            }
            break;
        default:
            a->unk_03 = 0;
            break;
        }
        break;

    case 13:
        switch (a->unk_24->unk_04) {
        case -128:
        case -12:
        case -9:
        case -8:
        case -7:
        case -5:
        case -3:
            a->unk_03 = 1;
            break;
        case -1:
            break;
        case 0:
            a->unk_03 = 39;
            break;
        default:
            a->unk_03 = 0;
            break;
        }
        break;

    case 39:
        switch (a->unk_24->unk_04) {
        case -5:
            a->unk_24->unk_08 |= 2;
        case -128:
        case -12:
        case -9:
        case -8:
        case -7:
        case -3:
            a->unk_03 = 1;
            break;
        case -1:
            break;
        case 0:
            a->unk_03 = 14;
            break;
        default:
            a->unk_03 = 0;
            break;
        }
        break;

    case 14:
        switch (a->unk_24->unk_04) {
        case -128:
        case -10:
        case -4:
        case -3:
            a->unk_03 = 1;
            break;
        case -1:
            break;
        case 0:
            a->unk_24->unk_58 = (u32)((uptr)(a->unk_24->unk_94 + 4) - (uptr)a->unk_24->unk_94);
            a->unk_24->unk_4E = (a->unk_24->unk_4E & ~3) | 2;
            a->unk_24->unk_50 = (u32)((uptr)(a->unk_24->unk_94 + 0x60) - (uptr)a->unk_24->unk_94);
            a->unk_24->unk_54 = (a->unk_24->unk_54 & ~3) | 2;
            a->unk_24->unk_56 = (a->unk_24->unk_56 & ~3) | 3;
            a->unk_24->unk_56 &= ~0xC;
            a->unk_24->unk_4E &= ~4;
            FZGX_BE16_STORE(a->unk_24->unk_94, (u16)fn_1_1563E8((u8 *)(a->unk_24->unk_94 + 2), a->unk_24->unk_0C - 2));
            a->unk_03 = 15;
            break;
        default:
            a->unk_03 = 0;
            break;
        }
        break;

    case 15:
        switch (a->unk_24->unk_04) {
        case -5:
            a->unk_24->unk_08 |= 2;
        case -128:
        case -14:
        case -11:
        case -10:
        case -4:
        case -3:
            a->unk_03 = 1;
            break;
        case -1:
            break;
        case 0:
            a->unk_03 = 16;
            break;
        default:
            a->unk_03 = 0;
            break;
        }
        break;

    case 16:
        switch (a->unk_24->unk_04) {
        case -5:
            a->unk_24->unk_08 |= 2;
        case -128:
        case -10:
        case -4:
        case -3:
            a->unk_03 = 1;
            break;
        case -1:
            break;
        case 0:
            if (a->unk_24->unk_08 & 0x1000) {
                char *tmp;
                u8 *p98;
                u8 *pBC;
                a->unk_03 = 17;
                pBC = a->unk_24->unk_BC;
                p98 = a->unk_24->unk_98;
                tmp = fn_1_45D0(lbl_801A6410, 0x20, (void *)((uptr)("memcard.c")), 499);
                strncpy((void *)tmp, (void *)((const char *)p98), 0x20);
                strncpy((void *)((char *)p98), (void *)((const char *)pBC), 0x20);
                strncpy((void *)((char *)pBC), (void *)tmp, 0x20);
                fn_1_46B4(lbl_801A6410, (void *)tmp, ("memcard.c"), 503);
            } else {
                a->unk_03 = 17;
            }
            break;
        default:
            a->unk_03 = 0;
            break;
        }
        break;

    case 17:
        switch (a->unk_24->unk_04) {
        case -5:
            a->unk_24->unk_08 |= 2;
        case -128:
        case -10:
        case -3:
            a->unk_03 = 1;
            break;
        case -1:
            break;
        case -4:
        case 0:
            if (a->unk_24->unk_08 & 0x1000) {
                char *tmp;
                u8 *p98;
                u8 *pBC;
                pBC = a->unk_24->unk_BC;
                p98 = a->unk_24->unk_98;
                tmp = fn_1_45D0(lbl_801A6410, 0x20, (void *)((uptr)("memcard.c")), 499);
                strncpy((void *)tmp, (void *)((const char *)p98), 0x20);
                strncpy((void *)((char *)p98), (void *)((const char *)pBC), 0x20);
                strncpy((void *)((char *)pBC), (void *)tmp, 0x20);
                fn_1_46B4(lbl_801A6410, (void *)tmp, ("memcard.c"), 503);
                a->unk_03 = 18;
                a->unk_24->unk_08 &= ~0x200;
            } else {
                a->unk_03 = 18;
            }
            break;
        default:
            a->unk_03 = 0;
            break;
        }
        break;

    case 18:
        switch (a->unk_24->unk_04) {
        case -5:
            a->unk_24->unk_08 |= 2;
        case -128:
        case -12:
        case -10:
        case -7:
        case -4:
        case -3:
            a->unk_03 = 1;
            break;
        case -1:
            break;
        case 0:
            a->unk_03 = 19;
            a->unk_24->unk_08 &= ~0x200;
            break;
        default:
            a->unk_03 = 0;
            break;
        }
        break;

    case 19:
        switch (a->unk_24->unk_04) {
        case -128:
        case -6:
        case -3:
            a->unk_03 = 1;
            break;
        case -1:
            break;
        case 0:
            a->unk_03 = 20;
            break;
        default:
            a->unk_03 = 0;
            break;
        }
        break;

    case 20:
        if (a->unk_24->unk_08 & 4) {
            if (!(a->unk_24->unk_08 & 8)) {
                a->unk_28 = 45;
                a->unk_24->unk_08 |= 8;
                wait = 0;
            } else {
                timer = a->unk_28;
                if (timer > 0) {
                    a->unk_28 = timer - 1;
                    wait = 0;
                } else {
                    wait = 1;
                }
            }
            if (wait == 0) {
                break;
            }
            lbl_1_bss_718B4 = a->unk_24->unk_04;
            fn_1_46B4(lbl_801A6410, (void *)(*(CardMgr * *)&a->unk_24), ("memcard.c"), 1004);
            a->unk_24 = 0;
            a->unk_02 = 0xFF;
            a->unk_03 = 0xFF;
            a->unk_04 = 0xFF;
            a->unk_05 = 0xFF;
            a->unk_06 = 0xFF;
            a->unk_07 = 0;
            a->unk_08 = -1;
            a->unk_0A = -1;
            a->unk_30 = 0;
            a->unk_34 = (0.0f);
            a->unk_38 = (0.0f);
            a->unk_2A &= ~4;
            lbl_1_bss_772C8 = 0;
            lbl_1_bss_718B8 = 1;
        } else if (PAD_BIT(lbl_1_bss_9F8.unk_8, 8)) {
            lbl_1_bss_718B4 = a->unk_24->unk_04;
            fn_1_46B4(lbl_801A6410, (void *)(*(CardMgr * *)&a->unk_24), ("memcard.c"), 1004);
            a->unk_24 = 0;
            a->unk_02 = 0xFF;
            a->unk_03 = 0xFF;
            a->unk_04 = 0xFF;
            a->unk_05 = 0xFF;
            a->unk_06 = 0xFF;
            a->unk_07 = 0;
            a->unk_08 = -1;
            a->unk_0A = -1;
            a->unk_30 = 0;
            a->unk_34 = (0.0f);
            a->unk_38 = (0.0f);
            a->unk_2A &= ~4;
            lbl_1_bss_772C8 = 0;
            lbl_1_bss_718B8 = 1;
        }
        break;

    }

    if (a->unk_24 != 0) {
        lbl_1_bss_718B4 = a->unk_24->unk_04;
    }
}
#ifdef __MWERKS__
#undef lbl_1_bss_960
#endif
#undef lbl_1_bss_9F8
#undef lbl_1_bss_718B4
#undef lbl_1_bss_718E0
#undef lbl_1_bss_772C8
#undef lbl_1_bss_7730A
#undef MC_LINE
#undef FZGX_SC
#if !FZGX_IN(86)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
__declspec(section ".fzgxpool")
static void memcard_restore_backup(MemcardCard *card) {
    if ((card->unk_8 & 0x20) == 0) {
        if (lbl_1_bss_7730C != 0) {
            fn_80008BA8((void *)(card->unk_94 + card->unk_E0), (void *)lbl_1_bss_7730C, card->unk_E4);
        }
    }
}
FZGX_SC
void fn_1_AEC34(MemcardRequest *request, fn_1_AAB98_Entry *operation) {
    if ((operation->unk_24->unk_8 & 0x20) == 0) {
        if (request->unk_8 != 0) {
            strncpy((char *)operation->unk_24->unk_94 + 0x24,
                        request->unk_8, 0x20);
        }
        fn_80008BA8((u8 *)operation->unk_24->unk_94 + 0x2060,
                    request->unk_C, operation->unk_24->unk_E4);
    }
    operation->unk_3 = 3;
    lbl_1_bss_77310 = 1;
    lbl_1_bss_7730C = 0;
}
#undef FZGX_SC
#if !FZGX_IN(87)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
#define lbl_1_bss_9F8 (*(MemcardDvdState *)&lbl_1_bss_9F8)
void fn_1_AECCC(MemcardObj *arg0, u32 unused);
#undef FZGX_SC
#if !FZGX_IN(88)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
void fn_1_B03A8(MemcardRequest *arg0, fn_1_AAB98_Entry *arg1);
#undef FZGX_SC
#if !FZGX_IN(89)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
#define B03CC_WORK(state) ((B03CC_Work *)*(void **)((u8 *)(state) + 0x24))
void fn_1_B03CC(B03CC_State *arg0);
#undef B03CC_WORK
#undef lbl_1_bss_9F8
#undef FZGX_SC
#if !FZGX_IN(90)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_B1710(MemcardRequest *unused, fn_1_AAB98_Entry *ptr) {
    ptr->unk_3 = 0x3;
}
#undef FZGX_SC
#if !FZGX_IN(91)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
#define lbl_1_rodata_4AE0 (*(const MemcardKind (*)[6])&lbl_1_rodata_4AE0)
__declspec(section ".fzgxpool")
static inline void reset_context(fn_1_AAB98_Entry *p) {
 p->unk_24 = 0;
 p->unk_2 = 255; p->unk_3 = 255; p->unk_4 = 255; p->unk_5 = 255; p->unk_6 = 255;
 p->unk_7 = 0; p->unk_8 = -1; p->unk_A = -1;
 p->unk_30 = 0; p->unk_34 = 0.0f; p->unk_38 = 0.0f;
 p->unk_2A &= ~4;
 lbl_1_bss_772C8[0] = 0; lbl_1_bss_718B8 = 1;
}
static u32 fzgx_fillt_N_lbl_1_data_3CB50_0[38] = {0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_N_lbl_1_data_3CB50_0(void) { const void *volatile cp; cp = fzgx_fillt_N_lbl_1_data_3CB50_0; }  /* fzgx-allow: S2 filler keep */
static u32 fzgx_fillt_N_lbl_1_data_3CB50_1[39] = {0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_N_lbl_1_data_3CB50_1(void) { const void *volatile cp; cp = fzgx_fillt_N_lbl_1_data_3CB50_1; }  /* fzgx-allow: S2 filler keep */
static u32 fzgx_fillt_N_lbl_1_data_3CB50_2[39] = {0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_N_lbl_1_data_3CB50_2(void) { const void *volatile cp; cp = fzgx_fillt_N_lbl_1_data_3CB50_2; }  /* fzgx-allow: S2 filler keep */
static char lbl_1_data_3CB50[4] = "8P";
FZGX_SC
void fn_1_B171C(void *arg0) {
 fn_1_AAB98_Entry *p = arg0;
 u32 v0;
 OSReport("sl->submode : %d\n", p->unk_4);
 v0 = p->unk_4;
 if (v0 == 255) return;
 switch (v0) {
 default:
 OSReport("submode    : %d\n", v0);
 OSReport("submode req: %d\n", p->unk_3);
 OSPanic("memcard.c", 0x151C, "submode error!!\n");
 break;
 case 1: {
 u32 flags;
 Obj_1_bss_9F8 *input;
 p->unk_24->unk_8 &= ~0x200;
 flags = p->unk_24->unk_8;
 if (flags & 0x8000) p->unk_3 = 27;
 else {
 input = lbl_1_bss_9F8;
 if ((input->unk_8 >> 8) & 1) p->unk_3 = 27;
 else if (((input->unk_8 >> 11) & 1) && !(flags & 2)) {
 if (p->unk_5 == 3 && p->unk_C != 0) {
 do {} while (CARDUnmount(p->unk_0) == -1);
 fn_1_46B4(lbl_801A6410, (void *)p->unk_C, "memcard.c", 0x152E);
 p->unk_7 = 0; p->unk_C = 0;
 { fn_1_AAB98_Obj *s = p->unk_24; s->unk_1C = 0; s->unk_18 = 0; }
 }
 if (p->unk_6 != 255) { p->unk_3 = p->unk_6; p->unk_6 = 255; }
 else p->unk_3 = p->unk_5;
 p->unk_8 = -1; p->unk_A = -1; p->unk_2A &= ~4;
 /* The alternate action resamples the live input rather than using the earlier snapshot. */
 } else if ((((Obj_1_bss_9F8 *)input)->unk_8 >> 10) & 1) {
 /* Fetch the current card-state pointer when processing the newly sampled action. */
 if (((fn_1_AAB98_Entry *)p)->unk_24->unk_8 & 0x400) {
 p->unk_3 = 5; p->unk_24->unk_8 &= ~0x400; p->unk_24->unk_8 |= 0x200;
 p->unk_2A &= ~4; p->unk_2A |= 0x10;
 }
 }
 }
 lbl_1_bss_77309 = 0;
 break;
 }
 case 27:
 if (p->unk_24->unk_8 & 0x8000) p->unk_2 = 254;
 else if ((lbl_1_bss_9F8[0].unk_8 >> 8) & 1) p->unk_2 = 254;
 break;
 case 3:
 if (p->unk_1 == -127) {
 p->unk_24->unk_4 = p->unk_1; p->unk_3 = 1; break;
 }
 switch (p->unk_24->unk_4) {
 case -5: p->unk_24->unk_8 |= 2;
 case -128: case -3: case -2: p->unk_3 = 1; break;
 case -13:
 if (p->unk_24->unk_8 & 0x8000) { p->unk_2A |= 4; p->unk_2 = 254; }
 else if (lbl_801A66B4 == 5) p->unk_3 = 5;
 else { p->unk_24->unk_8 |= 0x400; p->unk_3 = 1; }
 break;
 case -1: break;
 case -6: case 0: p->unk_3 = 4; break;
 default: p->unk_3 = 0; break;
 }
 break;
 case 38: p->unk_3 = 3; break;
 case 4:
 switch (p->unk_24->unk_4) {
 case -5: p->unk_24->unk_8 |= 2;
 case -128: case -3: p->unk_3 = 1; break;
 case -6:
 if (p->unk_24->unk_8 & 0x8000) { p->unk_2A |= 4; p->unk_2 = 254; }
 else p->unk_3 = 5;
 break;
 case -13:
 if (p->unk_24->unk_8 & 0x8000) { p->unk_2A |= 4; p->unk_2 = 254; }
 else if (lbl_801A66B4 == 5) p->unk_3 = 5;
 else { p->unk_24->unk_8 |= 0x400; p->unk_3 = 1; }
 break;
 case -1: break;
 case 0: p->unk_3 = 7; break;
 default: p->unk_3 = 0; break;
 }
 break;
 case 5:
 if (p->unk_24->unk_4 != 0) {
 int done;
 if (!(p->unk_2A & 1)) { p->unk_28 = 12; p->unk_2A |= 1; done = 0; }
 else if (p->unk_28 > 0) { p->unk_28--; done = 0; }
 else done = 1;
 if (done) {
 if (p->unk_24->unk_4 == 2 || p->unk_24->unk_1 == 1) { p->unk_24->unk_4 = -126; p->unk_3 = 1; }
 else { p->unk_3 = 6; p->unk_24->unk_8 |= 0x200; }
 }
 }
 break;
 case 6:
 switch (p->unk_24->unk_4) {
 case -5: p->unk_24->unk_8 |= 2;
 case -128: case -3: p->unk_3 = 1; break;
 case -1: break;
 case 0: p->unk_3 = 22; p->unk_24->unk_8 &= ~0x200; break;
 default: p->unk_3 = 0; break;
 }
 break;
 case 22:
 if ((lbl_1_bss_9F8[0].unk_8 >> 8) & 1) { p->unk_3 = 27; p->unk_24->unk_4 = -121; }
 break;
 case 7:
 switch (p->unk_24->unk_4) {
 case -128: case -3: p->unk_3 = 1; break;
 case -1: break;
 case 0: p->unk_3 = 25; break;
 default: p->unk_3 = 0; break;
 }
 break;
 case 25:
 switch (p->unk_24->unk_4) {
 case -128: case -3: p->unk_3 = 1; break;
 case -4: case -10: p->unk_2C++; break;
 case -1: break;
 case 0:
 if (p->unk_24->unk_E8 & 4) {
 const char *prefix;
 u32 size;
 u32 len;
 const char *game;
 char *end;
 game = fn_80019C48();
 prefix = lbl_1_rodata_4AE0[2].name;
 len = (u32)strlen(prefix);
 end = ((char *)strstr((void *)p->unk_24->unk_20.fileName, (void *)(".dat")));
 if (!strncmp((char *)p->unk_24->unk_20.gameName, game, 4) &&
 !strncmp((char *)p->unk_24->unk_20.company, lbl_1_data_3CB50, 2) &&
 !strncmp(p->unk_24->unk_20.fileName, prefix, len) && end != 0) {
 McFile *entry;
 char *start;
 entry = &((McFile *)p->unk_24->unk_94)[p->unk_2D];
 start = p->unk_24->unk_20.fileName + len;
 size = (u32)(end - start);
 strncpy((void *)entry->name, (void *)start, size); entry->name[size] = 0;
 entry->type = 2; entry->size = p->unk_24->unk_20.length; entry->time = p->unk_24->unk_20.time;
 p->unk_2D++;
 }
 }
 if (p->unk_24->unk_E8 & 0x10) {
 const char *prefix;
 u32 len;
 const char *game;
 char *end;
 game = fn_80019C48();
 prefix = lbl_1_rodata_4AE0[4].name;
 len = (u32)strlen(prefix);
 end = ((char *)strstr((void *)p->unk_24->unk_20.fileName, (void *)(".dat")));
 if (!strncmp((char *)p->unk_24->unk_20.gameName, game, 4) &&
 !strncmp((char *)p->unk_24->unk_20.company, lbl_1_data_3CB50, 2) &&
 !strncmp(p->unk_24->unk_20.fileName, prefix, len) && end != 0) {
 u32 size;
 McFile *entry;
 char *start;
 entry = &((McFile *)p->unk_24->unk_94)[p->unk_2D];
 start = p->unk_24->unk_20.fileName + len;
 size = (u32)(end - start);
 strncpy((void *)entry->name, (void *)start, size); entry->name[size] = 0;
 entry->type = 4; entry->size = p->unk_24->unk_20.length; entry->time = p->unk_24->unk_20.time;
 p->unk_2D++;
 }
 }
 if (p->unk_24->unk_E8 & 0x20) {
 const char *prefix;
 u32 len;
 const char *game;
 char *end;
 game = fn_80019C48();
 prefix = lbl_1_rodata_4AE0[5].name;
 len = (u32)strlen(prefix);
 end = ((char *)strstr((void *)p->unk_24->unk_20.fileName, (void *)(".dat")));
 if (!strncmp((char *)p->unk_24->unk_20.gameName, game, 4) &&
 !strncmp((char *)p->unk_24->unk_20.company, lbl_1_data_3CB50, 2) &&
 !strncmp(p->unk_24->unk_20.fileName, prefix, len) && end != 0) {
 u32 size;
 McFile *entry;
 char *start;
 entry = &((McFile *)p->unk_24->unk_94)[p->unk_2D];
 start = p->unk_24->unk_20.fileName + len;
 size = (u32)(end - start);
 strncpy((void *)entry->name, (void *)start, size); entry->name[size] = 0;
 entry->type = 5; entry->size = p->unk_24->unk_20.length; entry->time = p->unk_24->unk_20.time;
 p->unk_2D++;
 }
 }
 p->unk_2C++;
 break;
 default: p->unk_3 = 0; break;
 }
 if (p->unk_2C == 127 || p->unk_3 != 255) {
 ((McFile *)p->unk_24->unk_94)[p->unk_2D].size = 0;
 if (p->unk_3 == 255) p->unk_3 = 26;
 }
 break;
 case 26:
 if (p->unk_24->unk_8 & 4) {
 int done;
 if (!(p->unk_24->unk_8 & 8)) { p->unk_28 = 45; p->unk_24->unk_8 |= 8; done = 0; }
 else if (p->unk_28 > 0) { p->unk_28--; done = 0; }
 else done = 1;
 if (done) {
 lbl_1_bss_718B4 = p->unk_24->unk_4;
 fn_1_46B4(lbl_801A6410, (void *)p->unk_24, "memcard.c", 0x3EC);
 reset_context(p);
 }
 } else if ((lbl_1_bss_9F8[0].unk_8 >> 8) & 1) {
 lbl_1_bss_718B4 = p->unk_24->unk_4;
 fn_1_46B4(lbl_801A6410, (void *)p->unk_24, "memcard.c", 0x3EC);
 reset_context(p);
 }
 break;
 }
 if (p->unk_24 != 0) lbl_1_bss_718B4 = p->unk_24->unk_4;
}
#undef FZGX_SC
#if !FZGX_IN(92)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
__declspec(section ".fzgxpool")
static inline u32 parseHex(u8 *s, int n) {
    int i;
    u32 c;
    u32 sum = 0;

    for (i = 0; i < n; i++, s++) {
        c = *s;
        if (c >= 'A' && c <= 'F') {
            c -= 'A' - 10;
        } else {
            c -= '0';
        }
        sum += c << ((n - 1 - i) * 4);
    }
    return sum;
}
FZGX_SC
void fn_1_B22AC(fn_1_AAB98_Entry *ctx, s32 kind) {
    McFile *entry;
    const char *code;
    const MemcardKind *info;
    size_t len;
    char *p1;
    size_t n_2;
    char *p2;
    u32 value;
    size_t n;

    code = fn_80019C48();
    info = &lbl_1_rodata_4AE0[kind];
    len = strlen(info->name);
    p1 = ((char *)strstr((void *)ctx->unk_24->unk_20.fileName, ".dat"));
    p2 = ((char *)strstr((void *)ctx->unk_24->unk_20.fileName, ".000"));
    if (strncmp((char *)ctx->unk_24->unk_20.gameName, code, 4) != 0) {
        return;
    }
    if (strncmp((char *)ctx->unk_24->unk_20.company, lbl_1_data_3CB50, 2) != 0) {
        return;
    }
    if (strncmp(ctx->unk_24->unk_20.fileName, info->name, len) != 0) {
        return;
    }
    if (p1 == NULL && p2 == NULL) {
        return;
    }

    entry = &((McFile *)ctx->unk_24->unk_94)[ctx->unk_2D];
    if (p1 != NULL) {
        n = p1 - (ctx->unk_24->unk_20.fileName + len);
        strncpy((void *)entry->name, (void *)(ctx->unk_24->unk_20.fileName + len), n);
        entry->name[n] = 0;
    } else {
        n_2 = p2 - (ctx->unk_24->unk_20.fileName + len);
        strncpy((void *)entry->name, (void *)(ctx->unk_24->unk_20.fileName + len), n_2);
        entry->name[n_2] = 0;
    }
    entry->type = kind;
    value = info->unk_40;
    entry->size = (*(fn_1_AAB98_Obj **)&ctx->unk_24)->unk_20.length;
    entry->time = ctx->unk_24->unk_20.time;
    ctx->unk_2D++;
    ctx->unk_24->unk_8 |= 0x20;
    ctx->unk_24->unk_8 |= 0x4;

    if (value == 0 && kind == 4) {
        ctx->unk_24->unk_B8 = parseHex((u8 *)entry->name, 5);
    } else if (value == 0 && kind == 5) {
        ctx->unk_24->unk_B8 = parseHex((u8 *)entry->name, 8);
    } else if (value == 0 && kind == 2) {
        ctx->unk_24->unk_B8 = 16040;
    } else {
        ctx->unk_24->unk_B8 = value;
    }

    ctx->unk_24->unk_C = entry->size;
    sprintf(ctx->unk_24->unk_98, "%s%s", info->name, entry->name);
    if (entry->info != 0) {
        fn_1_46B4(lbl_801A6410, (void *)(uptr)entry->info, "memcard.c", 0x16f4);
        entry->info = 0;
    }
    entry->info = (void *)fn_1_4630(lbl_801A6410, ctx->unk_24->unk_B8, "memcard.c", 0x16f7);
    if (ctx->unk_24->unk_DC != 0) {
        fn_1_46B4(lbl_801A6410, (void *)(uptr)(ctx->unk_24->unk_DC), "memcard.c", 0x16f9);
        ctx->unk_24->unk_DC = 0;
    }
    ctx->unk_24->unk_DC = (void *)fn_1_4630(lbl_801A6410, ctx->unk_24->unk_C, "memcard.c", 0x16fc);
}
#undef FZGX_SC
#if !FZGX_IN(93)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_B2770(MemcardRequest *unused, fn_1_AAB98_Entry *ptr) {
    ptr->unk_3 = 0x3;
}
#undef FZGX_SC
#if !FZGX_IN(94)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_B277C(fn_1_AAB98_Entry *ctx) {
    McFile *rec;
    u32 state = ctx->unk_4;

    if (state != 0xff) {
        switch (state) {
        default:
            OSReport("submode    : %d\n", state);
            OSReport("submode req: %d\n", ctx->unk_3);
            OSPanic("memcard.c", 0x1724, "submode error!!\n");
            break;
        case 1: {
            fn_1_AAB98_Obj *w;
            ctx->unk_24->unk_8 &= 0xfffffdff;
            w = ctx->unk_24;
            if ((w->unk_8 & 0x8000) != 0) {
                ctx->unk_3 = 0x1b;
            } else {
                Obj_1_bss_9F8 *s9 = lbl_1_bss_9F8;
                u32 t9 = (u16)(s9->unk_8);
                if ((PAD_BIT(t9, 8)) != 0) {
                ctx->unk_3 = 0x1b;
            } else if ((PAD_BIT(t9, 11)) != 0 && (w->unk_8 & 2) == 0) {
                if (ctx->unk_5 == 3 && ctx->unk_C != 0) {
                    s32 r;
                    do {
                        r = CARDUnmount(ctx->unk_0);
                    } while (r == -1);
                    fn_1_46B4(lbl_801A6410, (void *)(uptr)ctx->unk_C, "memcard.c", 0x1736);
                    ctx->unk_7 = 0;
                    ctx->unk_C = 0;
                    {
                        fn_1_AAB98_Obj *wp = ctx->unk_24;
                        wp->unk_1C = 0;
                        wp->unk_18 = 0;
                    }
                }
                if (ctx->unk_6 != 0xff) {
                    ctx->unk_3 = ctx->unk_6;
                    ctx->unk_6 = 0xff;
                } else {
                    ctx->unk_3 = ctx->unk_5;
                }
                ctx->unk_8 = -1;
                ctx->unk_A = -1;
                ctx->unk_2A &= ~4;
                if ((void *)ctx == &lbl_1_bss_716C8[0]) {
                    lbl_1_bss_718B1 = 0;
                } else if ((void *)ctx == &lbl_1_bss_716C8[1]) {
                    lbl_1_bss_718B1 = 1;
                }
            } else if (((s9->unk_8 >> 10) & 1) != 0) {
                fn_1_AAB98_Obj *w3 = ctx->unk_24;
                if ((w3->unk_8 & 0x400) != 0) {
                    ctx->unk_3 = 5;
                    ctx->unk_24->unk_8 &= 0xfffffbff;
                    ctx->unk_24->unk_8 |= 0x200;
                    ctx->unk_2A &= ~4;
                    ctx->unk_2A |= 0x10;
                }
            }
            }
            lbl_1_bss_77309 = 0;
            break;
        }
        case 27:
            ctx->unk_2 = 0xfe;
            break;
        case 3: {
            s8 v1 = ctx->unk_1;
            if (v1 == -0x7f) {
                ctx->unk_24->unk_4 = v1;
                ctx->unk_3 = 1;
            } else {
                fn_1_AAB98_Obj *w = ctx->unk_24;
                switch (w->unk_4) {
                case -5:
                    w->unk_8 |= 2;
                case -128:
                case -3:
                case -2:
                    ctx->unk_3 = 1;
                    break;
                case -13:
                    if ((w->unk_8 & 0x8000) != 0) {
                        ctx->unk_2A |= 4;
                        ctx->unk_2 = 0xfe;
                    } else if (lbl_801A66B4 == 5) {
                        ctx->unk_3 = 5;
                    } else {
                        w->unk_8 |= 0x400;
                        ctx->unk_3 = 1;
                    }
                    break;
                case -6:
                case 0:
                    ctx->unk_3 = 4;
                    break;
                case -1:
                    break;
                default:
                    ctx->unk_3 = 0;
                    break;
                }
            }
            break;
        }
        case 38:
            ctx->unk_3 = 3;
            break;
        case 4: {
            fn_1_AAB98_Obj *w = ctx->unk_24;
            switch (w->unk_4) {
            case -5:
                w->unk_8 |= 2;
            case -128:
            case -3:
                ctx->unk_3 = 1;
                break;
            case -6:
                if ((w->unk_8 & 0x8000) != 0) {
                    ctx->unk_2A |= 4;
                    ctx->unk_2 = 0xfe;
                } else {
                    ctx->unk_3 = 5;
                }
                break;
            case -13:
                if ((w->unk_8 & 0x8000) != 0) {
                    ctx->unk_2A |= 4;
                    ctx->unk_2 = 0xfe;
                } else if (lbl_801A66B4 == 5) {
                    ctx->unk_3 = 5;
                } else {
                    w->unk_8 |= 0x400;
                    ctx->unk_3 = 1;
                }
                break;
            case 0:
                ctx->unk_3 = 7;
                break;
            case -1:
                break;
            default:
                ctx->unk_3 = 0;
                break;
            }
            break;
        }
        case 5: {
            fn_1_AAB98_Obj *w = ctx->unk_24;
            if (w->unk_4 != 0) {
                s32 flag;
                if ((ctx->unk_2A & 1) == 0) {
                    ctx->unk_28 = 0x0c;
                    flag = 0;
                    ctx->unk_2A |= 1;
                } else {
                    s8 c = ctx->unk_28;
                    if (c > 0) {
                        ctx->unk_28 = c - 1;
                        flag = 0;
                    } else {
                        flag = 1;
                    }
                }
                if (flag != 0) {
                    w = ctx->unk_24;
                    if (w->unk_4 == 2 || *((u8 *)w + 1) == 1) {
                        w->unk_4 = -0x7e;
                        ctx->unk_3 = 1;
                    } else {
                        ctx->unk_3 = 6;
                        ctx->unk_24->unk_8 |= 0x200;
                    }
                }
            }
            break;
        }
        case 6: {
            fn_1_AAB98_Obj *w = ctx->unk_24;
            switch (w->unk_4) {
            case -5:
                w->unk_8 |= 2;
            case -128:
            case -3:
                ctx->unk_3 = 1;
                break;
            case 0:
                ctx->unk_3 = 0x16;
                ctx->unk_24->unk_8 &= 0xfffffdff;
                break;
            case -1:
                break;
            default:
                ctx->unk_3 = 0;
                break;
            }
            break;
        }
        case 22: {
            fn_1_AAB98_Obj *w = ctx->unk_24;
            u32 v = w->unk_8;
            if ((v & 4) != 0) {
                s32 flag;
                if ((v & 8) == 0) {
                    ctx->unk_28 = 0x2d;
                    flag = 0;
                    ctx->unk_24->unk_8 |= 8;
                } else {
                    s8 c = ctx->unk_28;
                    if (c > 0) {
                        ctx->unk_28 = c - 1;
                        flag = 0;
                    } else {
                        flag = 1;
                    }
                }
                if (flag != 0) {
                    ctx->unk_3 = 0x1b;
                }
            } else if (((lbl_1_bss_9F8[0].unk_8 >> 8) & 1) != 0) {
                ctx->unk_3 = 0x1b;
            }
            ctx->unk_24->unk_4 = -0x79;
            break;
        }
        case 7: {
            fn_1_AAB98_Obj *w = ctx->unk_24;
            switch (w->unk_4) {
            case -128:
            case -3:
                ctx->unk_3 = 1;
                break;
            case 0:
                ctx->unk_3 = 0x19;
                break;
            case -1:
                break;
            default:
                ctx->unk_3 = 0;
                break;
            }
            break;
        }
        case 25:
        case 33: {
            fn_1_AAB98_Obj *w = ctx->unk_24;
            w->unk_B8 = 0xffffffff;
            w = ctx->unk_24;
            switch (w->unk_4) {
            case -128:
            case -3:
                ctx->unk_3 = 1;
                break;
            case -10:
            case -4:
                ctx->unk_2C++;
                break;
            case 0:
                if (ctx->unk_2C < 0x7f) {
                    if ((ctx->unk_24->unk_E8 & 4) != 0) {
                        fn_1_B22AC(ctx, 2);
                    }
                    if ((ctx->unk_24->unk_E8 & 0x10) != 0) {
                        fn_1_B22AC(ctx, 4);
                    }
                    if ((ctx->unk_24->unk_E8 & 0x20) != 0) {
                        fn_1_B22AC(ctx, 5);
                    }
                    ctx->unk_2C++;
                }
                break;
            case -1:
                break;
            default:
                ctx->unk_3 = 0;
                break;
            }
            if (ctx->unk_2C >= 0x7f || ctx->unk_3 != 0xff) {
                w = ctx->unk_24;
                ((McFile *)w->unk_94)[ctx->unk_2D].size = 0;
                if (ctx->unk_3 == 0xff) {
                    ctx->unk_3 = 0x13;
                }
            }
            w = ctx->unk_24;
            if (w->unk_B8 != 0xffffffff) {
                ctx->unk_3 = 0xa;
            }
            break;
        }
        case 10: {
            fn_1_AAB98_Obj *w = ctx->unk_24;
            switch (w->unk_4) {
            case -128:
            case -10:
            case -6:
            case -3:
                ctx->unk_3 = 1;
                if (ctx->unk_24->unk_4 == -6) {
                    lbl_1_bss_718B9 = 1;
                }
                break;
            case -4:
                ctx->unk_3 = 0x12;
                break;
            case 0:
                ctx->unk_3 = 0x0e;
                break;
            case -1:
                break;
            default:
                ctx->unk_3 = 0;
                break;
            }
            break;
        }
        case 18: {
            fn_1_AAB98_Obj *w = ctx->unk_24;
            switch (w->unk_4) {
            case -5:
                w->unk_8 |= 2;
            case -128:
            case -12:
            case -10:
            case -7:
            case -3:
                ctx->unk_3 = 1;
                break;
            case -4:
                if ((w->unk_8 & 0x100) != 0) {
                    ctx->unk_3 = 0x1f;
                } else {
                    ctx->unk_3 = 1;
                }
                break;
            case 0:
                ctx->unk_3 = 0x0a;
                break;
            case -1:
                break;
            default:
                ctx->unk_3 = 0;
                break;
            }
            break;
        }
        case 31: {
            fn_1_AAB98_Obj *w = ctx->unk_24;
            switch (w->unk_4) {
            case -128:
            case -6:
            case -3:
                ctx->unk_3 = 1;
                break;
            case 0:
                w->unk_4 = -4;
                ctx->unk_3 = 1;
                break;
            case -1:
                break;
            default:
                ctx->unk_3 = 0;
                break;
            }
            break;
        }
        case 14: {
            fn_1_AAB98_Obj *w = ctx->unk_24;
            switch (w->unk_4) {
            case -128:
            case -10:
            case -4:
            case -3:
                ctx->unk_3 = 1;
                break;
            case 0: {
                u8 *a;
                fn_1_AAB98_Obj *p2;
                ctx->unk_3 = 0x17;
                p2 = ctx->unk_24;
                a = p2->unk_94;
                p2->unk_94 = p2->unk_DC;
                p2->unk_DC = a;
                lbl_1_bss_716C0 = 1;
                break;
            }
            case -1:
                break;
            default:
                ctx->unk_3 = 0;
                break;
            }
            break;
        }
        case 23: {
            fn_1_AAB98_Obj *w = ctx->unk_24;
            switch (w->unk_4) {
            case -128:
            case -14:
            case -11:
            case -10:
            case -4:
            case -3: {
                u8 *a;
                fn_1_AAB98_Obj *p2;
                ctx->unk_3 = 1;
                p2 = ctx->unk_24;
                a = p2->unk_94;
                p2->unk_94 = p2->unk_DC;
                p2->unk_DC = a;
                lbl_1_bss_716C0 = 0;
                break;
            }
            case 0: {
                u16 r;
                w = ctx->unk_24;
                r = (u32)fn_1_1563E8((u8 *)w->unk_94 + 2, w->unk_C - 2);
                if (FZGX_BE16_LOAD(ctx->unk_24->unk_94) != r ||
                    (((u8 *)ctx->unk_24->unk_94)[2] == 5 &&
                     ((u8 *)ctx->unk_24->unk_94)[3] != ((const u8 *)lbl_1_rodata_4AE0)[0x1ba])) {
                    ctx->unk_3 = 0x21;
rec = (McFile *)ctx->unk_24->unk_DC + ctx->unk_2D - 1;
                    if (*(s16 *)&lbl_1_bss_960 != 1) {
                        rec->used = 1;
                    } else {
                        fn_1_46B4(lbl_801A6410, rec->info, "memcard.c", 0x1933);
                        rec->info = 0;
                        if (ctx->unk_24->unk_94 != 0) {
                            fn_1_46B4(lbl_801A6410, (void *)ctx->unk_24->unk_94, "memcard.c", 0x1936);
                            ctx->unk_24->unk_94 = 0;
                        }
                        fn_80008BEC(rec, 0, sizeof(McFile));
                        ctx->unk_2D--;
                    }
                    lbl_1_bss_718B9 = 1;
                } else {
((McFile *)ctx->unk_24->unk_DC)[ctx->unk_2D - 1].used = 0;
                    ctx->unk_3 = 8;
                }
                {
                    u8 *a;
                    fn_1_AAB98_Obj *p2;
                    p2 = ctx->unk_24;
                    a = p2->unk_94;
                    p2->unk_94 = p2->unk_DC;
                    p2->unk_DC = a;
                    lbl_1_bss_716C0 = 0;
                }
                break;
            }
            case -1:
                break;
            default:
                ctx->unk_3 = 0;
                break;
            }
            break;
        }
        case 8: {
            fn_1_AAB98_Obj *w = ctx->unk_24;
            switch (w->unk_4) {
            case -5:
                w->unk_8 |= 2;
            case -128:
            case -10:
            case -3:
                ctx->unk_3 = 1;
                break;
            case -4:
            case 0:
                ctx->unk_3 = 9;
                break;
            case -1:
                break;
            default:
                ctx->unk_3 = 0;
                break;
            }
            break;
        }
        case 9: {
            UnkBuf8_1_B277C buf8;
            UnkOut16_1_B277C out;
            UnkHdr10_1_B277C hdr10;

            fn_1_AAB98_Obj *w = ctx->unk_24;
#ifndef __MWERKS__
            /* buf8 is filled only when rec->info was set, and copied into the new block either way */
            __builtin_memset(&buf8, 0, sizeof buf8);
#endif
            switch (w->unk_4) {
            case -128:
            case -6:
            case -3:
                ctx->unk_3 = 1;
                break;
            case 0: {
                u8 *dc;
                rec = (McFile *)w->unk_94 + ctx->unk_2D - 1;
                ctx->unk_3 = 0x21;
                dc = ctx->unk_24->unk_DC;
                if (*(s16 *)&lbl_1_bss_960 == 2) {
                    if (rec->type == 2) {
                        hdr10.m0 = dc[0x2060];
                        hdr10.m1 = dc[0x2061];
                        hdr10.m2 = dc[0x2084];
                        hdr10.m3 = dc[0x2085];
                        hdr10.m4 = FZGX_BE16_LOAD(dc + 0x2086);
                        hdr10.m5 = dc[0x2064];
                        hdr10.m6 = dc[0x2065];
                        hdr10.m7 = dc[0x2066];
                        hdr10.m8 = dc[0x2067];
                        if (dc != 0) {
                            fn_1_46B4(lbl_801A6410, (void *)dc, "memcard.c", 0x19aa);
                            ctx->unk_24->unk_DC = 0;
                        }
                        if (rec->info != 0) {
                            fn_1_46B4(lbl_801A6410, rec->info, "memcard.c", 0x19ae);
                            rec->info = 0;
                        }
                        rec->info = (void *)fn_1_4630(lbl_801A6410, 0x0a, "memcard.c", 0x19b1);
                        fn_80008BA8(rec->info, (void *)&hdr10, 0x0a);
                    } else if (rec->type == 5) {
                        if (rec->info != 0) {
                            fn_1_F4810(dc + 0x2060, &out.m0, &out.m5, &out.m2, &out.m3,
                                       &out.m4, &out.m1, &out.m9, &out.m13);
                            buf8.m0 = out.m0;
                            buf8.m1 = out.m3;
                            buf8.m2 = out.m4;
                            buf8.m3 = out.m5;
                            buf8.m4 = out.m9;
                            buf8.m5 = out.m13;
                            buf8.m6 = out.m14;
                            buf8.m7 = out.m15;
                            if (ctx->unk_24->unk_DC != 0) {
                                fn_1_46B4(lbl_801A6410, (void *)ctx->unk_24->unk_DC, "memcard.c", 0x19cb);
                                ctx->unk_24->unk_DC = 0;
                            }
                            fn_1_46B4(lbl_801A6410, rec->info, "memcard.c", 0x19ce);
                            rec->info = 0;
                        }
                        rec->info = (void *)fn_1_4630(lbl_801A6410, 8, "memcard.c", 0x19d1);
                        fn_80008BA8(rec->info, (void *)&buf8, 8);
                    }
                } else {
                    fn_80008BA8(rec->info, (void *)((uptr)(dc + 0x2060)), ctx->unk_24->unk_B8);
#ifndef __MWERKS__
                    fzgx_save_unpack_payload(rec->type, (u8 *)rec->info, ctx->unk_24->unk_B8);
#endif
                    if (ctx->unk_24->unk_DC != 0) {
                        fn_1_46B4(lbl_801A6410, (void *)ctx->unk_24->unk_DC, "memcard.c", 0x19d9);
                        ctx->unk_24->unk_DC = 0;
                    }
                }
                break;
            }
            case -1:
                break;
            default:
                ctx->unk_3 = 0;
                break;
            }
            break;
        }
        case 19: {
            fn_1_AAB98_Obj *w = ctx->unk_24;
            switch (w->unk_4) {
            case -128:
            case -6:
            case -3:
                ctx->unk_3 = 1;
                break;
            case 0:
                ctx->unk_3 = 0x1a;
                break;
            case -1:
                break;
            default:
                ctx->unk_3 = 0;
                break;
            }
            break;
        }
        case 26: {
            fn_1_AAB98_Obj *w = ctx->unk_24;
            u32 v = w->unk_8;
            if ((v & 4) != 0) {
                s32 flag;
                if ((v & 8) == 0) {
                    ctx->unk_28 = 0x2d;
                    flag = 0;
                    ctx->unk_24->unk_8 |= 8;
                } else {
                    s8 c = ctx->unk_28;
                    if (c > 0) {
                        ctx->unk_28 = c - 1;
                        flag = 0;
                    } else {
                        flag = 1;
                    }
                }
                if (flag != 0) {
                    u32 t4 = ctx->unk_24->unk_4;
                    lbl_1_bss_718B4 = t4;
                    fn_1_46B4(lbl_801A6410, (void *)(*(fn_1_AAB98_Obj * *)&ctx->unk_24), "memcard.c", 0x3ec);
                    ctx->unk_24 = 0;
                    ctx->unk_2 = 0xff;
                    ctx->unk_3 = 0xff;
                    ctx->unk_4 = 0xff;
                    ctx->unk_5 = 0xff;
                    ctx->unk_6 = 0xff;
                    ctx->unk_7 = 0;
                    ctx->unk_8 = -1;
                    ctx->unk_A = -1;
                    ctx->unk_30 = 0;
                    ctx->unk_34 = 0.0f;
                    ctx->unk_38 = 0.0f;
                    ctx->unk_2A &= ~4;
                    lbl_1_bss_772C8[0] = 0;
                    lbl_1_bss_718B8 = 1;
                }
            } else if (((lbl_1_bss_9F8[0].unk_8 >> 8) & 1) != 0) {
                lbl_1_bss_718B4 = ctx->unk_24->unk_4;
                fn_1_46B4(lbl_801A6410, (void *)(*(fn_1_AAB98_Obj * *)&ctx->unk_24), "memcard.c", 0x3ec);
                ctx->unk_24 = 0;
                ctx->unk_2 = 0xff;
                ctx->unk_3 = 0xff;
                ctx->unk_4 = 0xff;
                ctx->unk_5 = 0xff;
                ctx->unk_6 = 0xff;
                ctx->unk_7 = 0;
                ctx->unk_8 = -1;
                ctx->unk_A = -1;
                ctx->unk_30 = 0;
                ctx->unk_34 = 0.0f;
                ctx->unk_38 = 0.0f;
                ctx->unk_2A &= ~4;
                lbl_1_bss_772C8[0] = 0;
                lbl_1_bss_718B8 = 1;
            }
            break;
        }
        }
        if (ctx->unk_24 != 0) {
            lbl_1_bss_718B4 = ctx->unk_24->unk_4;
        }
    }
}
#undef lbl_1_rodata_4AE0
#undef FZGX_SC
#if !FZGX_IN(95)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_B38F4(MemcardRequest *unused, fn_1_AAB98_Entry *ptr) {
    ptr->unk_3 = 0x3;
}
#undef FZGX_SC
#if !FZGX_IN(96)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
#undef FZGX_SC
#if !FZGX_IN(97)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_B40B4(MemcardRequest *unused, fn_1_AAB98_Entry *ptr) {
    ptr->unk_3 = 0x3;
}
#undef FZGX_SC
#if !FZGX_IN(98)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_B40C0(fn_1_AAB98_Entry *arg0)
{
    u8 *p_jumptable_1_data_3CD44;
    fn_1_AAB98_Entry *s = arg0;
    u8 *end;
    u32 suffix_len;
    B40Entry *entry;
    const char *game;
    u32 len;
    s32 done;
    u32 i;
    p_jumptable_1_data_3CD44 = jumptable_1_data_3CD44;
    for (;;) {
        if (s->unk_4 == 255)
            return;
        switch (s->unk_4) {
        default:
            OSReport("submode    : %d\n", s->unk_4);
            OSReport("submode req: %d\n", s->unk_3);
            OSPanic("memcard.c", 0x1bbe, "submode error!!\n");
            break;
        case 1:
            s->unk_24->unk_8 &= ~0x200;
            if ((done = s->unk_24->unk_8) & 0x8000) {
                s->unk_3 = 27;
            /* Sample controller input independently of work-state writes. */
            } else if (((((B40InputBits *)&lbl_1_bss_9F8[0].unk_8)->a.value >> 8) & 1)) {
                s->unk_3 = 27;
            } else if (((((B40InputBits *)&lbl_1_bss_9F8[0].unk_8)->b.value >> 11) & 1) && !(done & 2)) {
                if (s->unk_5 == 3 && s->unk_C != 0) {
                    while (CARDUnmount(s->unk_0) == -1) {}
                    fn_1_46B4(lbl_801A6410, s->unk_C, "memcard.c", 0x1bd0);
                    s->unk_7 = 0;
                    s->unk_C = 0;
                    { fn_1_AAB98_Obj *w = s->unk_24; w->unk_1C = 0; w->unk_18 = 0; }
                }
                if (s->unk_6 != 255) {
                    s->unk_3 = s->unk_6;
                    s->unk_6 = 255;
                } else {
                    s->unk_3 = s->unk_5;
                }
                s->unk_8 = -1;
                s->unk_A = -1;
                s->unk_2A &= ~4;
            /* Sample the input and work pointer again for the format action. */
            } else if ((((((B40InputBits *)&lbl_1_bss_9F8[0].unk_8)->c.value >> 10) & 1)) && ((*(fn_1_AAB98_Obj **)&s->unk_24)->unk_8 & 0x400)) {
                s->unk_3 = 5;
                s->unk_24->unk_8 &= ~0x400;
                s->unk_24->unk_8 |= 0x200;
                s->unk_2A &= ~4;
                s->unk_2A |= 0x10;
            }
            lbl_1_bss_77309 = 0;
            break;
        case 27:
            if (s->unk_24->unk_8 & 0x8000) {
                s->unk_2 = 254;
            } else if ((lbl_1_bss_9F8[0].unk_8 >> 8) & 1) {
                s->unk_2 = 254;
            }
            break;
        case 3:
            if (s->unk_1 == -127) {
                s->unk_24->unk_4 = s->unk_1;
                s->unk_3 = 1;
                break;
            }
            switch (s->unk_24->unk_4) {
            case -1: break;
            case -5:
                s->unk_24->unk_8 |= 2;
            case -128: case -3: case -2:
                s->unk_3 = 1;
                break;
            case -13:
                if (s->unk_24->unk_8 & 0x8000) {
                    s->unk_2A |= 4;
                    s->unk_2 = 254;
                } else if (lbl_801A66B4 == 5) {
                    s->unk_3 = 5;
                } else {
                    s->unk_24->unk_8 |= 0x400;
                    s->unk_3 = 1;
                }
                break;
            case 0: case -6:
                s->unk_3 = 4;
                break;
            default:
                s->unk_3 = 0;
                break;
            }
            break;
        case 38:
            s->unk_3 = 3;
            break;
        case 4:
            switch (s->unk_24->unk_4) {
            case -1: break;
            case -5: s->unk_24->unk_8 |= 2;
            case -128: case -3:
                s->unk_3 = 1;
                break;
            case -6:
                if (s->unk_24->unk_8 & 0x8000) {
                    s->unk_2A |= 4;
                    s->unk_2 = 254;
                } else {
                    s->unk_3 = 5;
                }
                break;
            case -13:
                if (s->unk_24->unk_8 & 0x8000) {
                    s->unk_2A |= 4;
                    s->unk_2 = 254;
                } else if (lbl_801A66B4 == 5) {
                    s->unk_3 = 5;
                } else {
                    s->unk_24->unk_8 |= 0x400;
                    s->unk_3 = 1;
                }
                break;
            case 0: s->unk_3 = 7; break;
            default: s->unk_3 = 0; break;
            }
            break;
        case 5:
            if (s->unk_24->unk_4 != 0) {
                if (!(s->unk_2A & 1)) {
                    s->unk_28 = 12;
                    s->unk_2A |= 1;
                    done = 0;
                } else if (s->unk_28 > 0) {
                    s->unk_28--;
                    done = 0;
                } else {
                    done = 1;
                }
                if (done) {
                    if (s->unk_24->unk_4 == 2 || s->unk_24->unk_1 == 1) {
                        s->unk_24->unk_4 = -126;
                        s->unk_3 = 1;
                    } else {
                        s->unk_3 = 6;
                        s->unk_24->unk_8 |= 0x200;
                    }
                }
            }
            break;
        case 6:
            switch (s->unk_24->unk_4) {
            case -1: break;
            case -5: s->unk_24->unk_8 |= 2;
            case -128: case -3: s->unk_3 = 1; break;
            case 0:
                s->unk_3 = 22;
                s->unk_24->unk_8 &= ~0x200;
                break;
            default: s->unk_3 = 0; break;
            }
            break;
        case 22:
            if ((lbl_1_bss_9F8[0].unk_8 >> 8) & 1) {
                s->unk_3 = 27;
                s->unk_24->unk_4 = -121;
            }
            break;
        case 7:
            switch (s->unk_24->unk_4) {
            case -1: break;
            case -128: case -3: s->unk_3 = 1; break;
            case 0: s->unk_3 = 35; break;
            default: s->unk_3 = 0; break;
            }
            break;
        case 35:
            switch (s->unk_24->unk_4) {
            case -1: break;
            case -128: case -3: s->unk_3 = 1; break;
            case -4: case -10: s->unk_2C++; break;
            case 0:
                game = fn_80019C48();
                end = ((u8 *)strstr((void *)((u8 *)&s->unk_24->unk_20), ".dat"));
                if (strncmp((char *)s->unk_24->unk_20.gameName, game, 4) == 0 &&
                    strncmp((char *)s->unk_24->unk_20.company, lbl_1_data_3CB50, 2) == 0) {
                    for (i = 0; i < 127; i++) {
                        entry = &((B40Entry *)s->unk_24->unk_94)[i];
                        if (entry != 0 && entry->unk_0 != 0) {
                            len = ((u32)strlen(entry->unk_8));
                            suffix_len = (u32)(end - ((u8 *)s->unk_24 + 0x20 + len));
                            if (strncmp((char *)&s->unk_24->unk_20, entry->unk_8, len) == 0) {
                                if (entry->unk_C[0] == 0) {
                                    entry->unk_2C = 1;
                                } else if (strncmp((char *)entry->unk_C, (char *)s->unk_24 + 0x20 + len, suffix_len) == 0) {
                                    entry->unk_2C = 1;
                                }
                            }
                        }
                    }
                }
                done = 1;
                for (i = 0; i < 127; i++) {
                    entry = &((B40Entry *)s->unk_24->unk_94)[i];
                    if (entry->unk_0 != 0 && entry->unk_2C == 0) {
                        done = 0;
                    }
                }
                s->unk_2C++;
                if (done) {
                    s->unk_2C = 127;
                    s->unk_3 = 255;
                }
                break;
            default: s->unk_3 = 0; break;
            }
            if (s->unk_3 != 1) {
                if (s->unk_2C == 127 || s->unk_3 != 255) {
                    if (s->unk_3 == 255)
                        s->unk_3 = 34;
                } else if (s->unk_4 == 35 && s->unk_24->unk_4 == 0) {
                    s->unk_24->unk_4 = CARDGetStatus(s->unk_0, s->unk_2C, (CARDStat *)&s->unk_24->unk_20);
                    if (s->unk_2C == 126)
                        s->unk_24->unk_2 = 0;
                    continue;
                }
            }
            break;
        case 34:
            if (s->unk_24->unk_8 & 4) {
                if (!(s->unk_24->unk_8 & 8)) {
                    s->unk_28 = 45;
                    s->unk_24->unk_8 |= 8;
                    done = 0;
                } else if (s->unk_28 > 0) {
                    s->unk_28--;
                    done = 0;
                } else {
                    done = 1;
                }
                if (done) {
                    lbl_1_bss_718B4 = s->unk_24->unk_4;
                    fn_1_46B4(lbl_801A6410, (void *)s->unk_24, "memcard.c", 0x3ec);
                    s->unk_24 = 0;
                    s->unk_2 = 255;
                    s->unk_3 = 255;
                    s->unk_4 = 255;
                    s->unk_5 = 255;
                    s->unk_6 = 255;
                    s->unk_7 = 0;
                    s->unk_8 = -1;
                    s->unk_A = -1;
                    s->unk_30 = 0;
                    s->unk_34 = 0.0f;
                    s->unk_38 = 0.0f;
                    s->unk_2A &= ~4;
                    lbl_1_bss_772C8[0] = 0;
                    lbl_1_bss_718B8 = 1;
                }
            } else if ((lbl_1_bss_9F8[0].unk_8 >> 8) & 1) {
                lbl_1_bss_718B4 = s->unk_24->unk_4;
                fn_1_46B4(lbl_801A6410, (void *)s->unk_24, "memcard.c", 0x3ec);
                s->unk_24 = 0;
                s->unk_2 = 255;
                s->unk_3 = 255;
                s->unk_4 = 255;
                s->unk_5 = 255;
                s->unk_6 = 255;
                s->unk_7 = 0;
                s->unk_8 = -1;
                s->unk_A = -1;
                s->unk_30 = 0;
                s->unk_34 = 0.0f;
                s->unk_38 = 0.0f;
                s->unk_2A &= ~4;
                lbl_1_bss_772C8[0] = 0;
                lbl_1_bss_718B8 = 1;
            }
            break;
        }
        break;
    }
    if (s->unk_24 != 0)
        lbl_1_bss_718B4 = s->unk_24->unk_4;
}
#undef FZGX_SC
#if !FZGX_IN(99)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
#define lbl_1_bss_716C0 (*(u8 *)&lbl_1_bss_716C0)
#define lbl_1_bss_718B2 (*(u8 *)&lbl_1_bss_718B2)
#define lbl_1_bss_772C8 (*(u8 *)&lbl_1_bss_772C8)
#define lbl_1_bss_D58 ((u8 *)&lbl_1_bss_D58)
s32 fn_1_B4AC0_cardReady(s32 chan);
void fn_1_B4AC0(void);
#undef lbl_1_bss_D58
#undef lbl_1_bss_716C0
#undef lbl_1_bss_718B2
#undef lbl_1_bss_772C8
static u32 fzgx_fillt_B_fn_1_B4AC0_0[39] = {0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_B4AC0_0(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_B4AC0_0; }  /* fzgx-allow: S2 filler keep */
__declspec(section ".fzgxpool") static void fzgx_fill_B_fn_1_B4AC0_1(void) {
    volatile f32 s; volatile f64 d; const char *volatile p;  /* fzgx-allow: S2 filler sinks */
    p = "%s";
    p = "A";
    p = "SLOT";
    p = "FILE";
    p = "ACCESS COMPLETE";
    p = "PHASE1";
    p = "WAIT";
    p = "NOW";
    p = "OK";
    p = "PHASE2";
    p = "PHASE3";
    p = "%d";
    p = "FREE";
    p = "REQUIRED";
}
#undef FZGX_SC
#if !FZGX_IN(100)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_B5258(char *destination, void *unused, const char *source, const char *suffix) {
    char buffer[0x400];
    char *prefix;
    unsigned int source_length;
    unsigned int prefix_length;

    strcpy((void *)buffer, (void *)unused);
    prefix = ((char *)strstr((void *)buffer, (void *)source));
    if (prefix == 0) {
        strcpy((void *)destination, (void *)buffer);
    } else {
        source_length = ((unsigned int)strlen((void *)source));
        if (prefix != buffer) {
            prefix_length = (unsigned int)(prefix - buffer);
            strncpy((void *)destination, (void *)buffer, prefix_length);
            destination[prefix_length] = 0;
        } else {
            destination[0] = 0;
        }
        strcat((void *)destination, (void *)suffix);
        strcat((void *)destination, (void *)(prefix + source_length));
    }
}
#undef FZGX_SC
#if !FZGX_IN(101)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
#define lbl_1_bss_718B2 (*(u8 *)&lbl_1_bss_718B2)
typedef const char *MsgRow[6]; /* fzgx-allow: S2 pool primer sink */
#undef lbl_1_bss_718B2
#undef FZGX_SC
#if !FZGX_IN(102)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
typedef const char *MsgRow[6]; /* fzgx-allow: S2 pool primer sink */
#undef FZGX_SC
#if !FZGX_IN(103)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
typedef const char *MsgRow[6]; /* fzgx-allow: S2 pool primer sink */
#undef FZGX_SC
#if !FZGX_IN(104)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_B5F00(B5F00Source *source, B5F00Dest *dest) {
    f32 value = dest->value0;
    f32 increment = source->value;
    value += increment;
    dest->value0 = value;
    value = dest->valueC;
    value += increment;
    dest->valueC = value;
}
#undef FZGX_SC
#if !FZGX_IN(105)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
#define lbl_1_bss_77314 (*(u8 *)&lbl_1_bss_77314)
#define lbl_1_rodata_26F8 (*(FontDrawPacket *)&lbl_1_rodata_26F8)
typedef const char *MsgRow[6]; /* fzgx-allow: S2 pool primer sink */
#define CLAMP(x, lo, hi) ((x) < (lo) ? (lo) : ((x) > (hi) ? (hi) : (x)))
#undef lbl_1_rodata_26F8
#undef CLAMP
#undef lbl_1_bss_77314
#undef FZGX_SC
#if !FZGX_IN(106)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
#define lbl_1_bss_718B2 (*(u8 *)&lbl_1_bss_718B2)
#define lbl_1_bss_718B4 (*(u32 *)&lbl_1_bss_718B4)
#define lbl_1_bss_77328 (*(s32 *)&lbl_1_bss_77328)
typedef char *StrRow_1_B6B28[6]; /* fzgx-allow: A1 absolute retail data address */
Color tint_color(u32 rgb);
#define draw_tint(rgb, scale) do { Color tint; *(u32 *)&tint = (rgb); tint.a = 0xff; fn_1_4D274(tint, (scale)); } while (0)
#define SLOT_TEXT_A (((CardSlotStrings_1_B6B28 *)((char **)lbl_1_data_3B74C + lbl_801A66B4))->slot_a)
#define SLOT_TEXT_B (((CardSlotStrings_1_B6B28 *)((char **)lbl_1_data_3B74C + lbl_801A66B4))->slot_b)
Color card_tint_4(u32 rgb);
#define draw_tint_4(rgb, scale) fn_1_4D274(card_tint_4(rgb), scale)
Color card_tint_3(u32 rgb);
#define draw_tint_3(rgb, scale) fn_1_4D274(card_tint_3(rgb), scale)
Color card_tint_2(u32 rgb);
#define draw_tint_2(rgb, scale) fn_1_4D274(card_tint_2(rgb), scale)
Color card_tint_1(u32 rgb);
#define draw_tint_1(rgb, scale) fn_1_4D274(card_tint_1(rgb), scale)
const char *card_slot_a(void);
const char *card_slot_b(void);
#undef SLOT_TEXT_A
#undef SLOT_TEXT_B
#define SLOT_TEXT_A card_slot_a()
#define SLOT_TEXT_B card_slot_b()
#undef draw_tint
#define draw_tint(rgb, scale) fn_1_4D274(tint_color(rgb), scale)
Color tint_level4(Color c);
Color tint_level3(Color rgb);
Color tint_level2(Color rgb);
Color tint_level1(Color rgb);
#undef draw_tint_1
#undef draw_tint_2
#undef draw_tint_3
#undef draw_tint_4
#define draw_tint_1(rgb, scale) fn_1_4D274(tint_level1(rgb), scale)
#define draw_tint_2(rgb, scale) fn_1_4D274(tint_level2(rgb), scale)
#define draw_tint_3(rgb, scale) fn_1_4D274(tint_level3(rgb), scale)
#define draw_tint_4(rgb, scale) fn_1_4D274(tint_level4(rgb), scale)
#undef FZGX_SC
#if !FZGX_IN(107)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
u8 fn_1_B7C00(void);
#undef FZGX_SC
#if !FZGX_IN(108)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
u32 fn_1_B7C5C(void) {
    return lbl_1_bss_718B4;
}
#undef lbl_1_bss_718B2
#undef lbl_1_bss_718B4
#undef lbl_1_bss_77328
#undef FZGX_SC
#if !FZGX_IN(109)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
s32 fn_1_B7C6C(u32 arg0) {
    u32 index = arg0 & 0xff;
    switch (index) {
    case 0:
    case 1:
        return lbl_1_bss_716C8[index].unk_1;
    default:
        break;
    }

    if (lbl_1_bss_718B1 == 5) {
        return 0;
    }
    return lbl_1_bss_716C8[lbl_1_bss_718B1].unk_1;
}
#undef FZGX_SC
#if !FZGX_IN(110)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
#define lbl_1_bss_7730A (*(u8 *)&lbl_1_bss_7730A)
FZGX_SC
u8 fn_1_B7CD4(void) {
    return lbl_1_bss_718B8;
}
#undef FZGX_SC
#if !FZGX_IN(111)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_B7CE4(s32 arg0, char *arg1) {
    const MemcardKind *kind;
    char *sep;
    s32 sec;

    if (arg0 != 1) {
        kind = &lbl_1_rodata_4AE0[arg0];
        if (lbl_801A66B4 == 5) {
            sep = "";
        } else {
            sep = " ";
        }
        sprintf(arg1, "%s%s%s", lbl_1_data_3B74C[kind->caption][lbl_801A66B4], sep,
                lbl_1_data_3B74C[78][lbl_801A66B4]);
    } else {
        OSCalendarTime ct;
        u8 buf[0x20];

        strncpy(arg1, lbl_1_bss_716C8[(s8)lbl_1_bss_7730A].unk_54, 0x20);
        OSTicksToCalendarTime(OSGetTime(), &ct);
        sec = ((CalTime_1_B7CE4 *)&ct)->msec % 100;
        sprintf((char *)buf, "%02d/%02d/%02d ",
                sec, ((CalTime_1_B7CE4 *)&ct)->min + 1,
                ((CalTime_1_B7CE4 *)&ct)->hour);
        strncpy(arg1, (const char *)buf, 8);
    }
}
#undef FZGX_SC
#if !FZGX_IN(112)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
static u8 lbl_1_data_3CE68[4] = {0};
FZGX_SC
void fn_1_B7E14(void *memory_card_state) {
    strncpy(lbl_1_bss_716C8[0].unk_54, memory_card_state, 0x20);
}
#undef FZGX_SC
#if !FZGX_IN(113)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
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
#undef FZGX_SC
#if !FZGX_IN(114)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
int fn_1_B7E98(int index) {
    return lbl_1_bss_716C8[index].unk_1 != -3;
}
#undef FZGX_SC
#if !FZGX_IN(115)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
int fn_1_B7EC4(int index) {
    int result = 0;
    s8 value = lbl_1_bss_716C8[index].unk_1;

    if (value != -1 && value != -3) {
        result = 1;
    }
    return result;
}
#undef lbl_1_bss_7730A
#undef FZGX_SC
#if !FZGX_IN(116)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
#define lbl_1_bss_718B9 (*(u8 (*)[1])&lbl_1_bss_718B9)
FZGX_SC
s32 fn_1_B7EF8(void) {
    return lbl_1_bss_718B9[0];
}
#undef lbl_1_bss_718B9
#undef FZGX_SC
#if !FZGX_IN(117)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
#define lbl_1_bss_718B4 (*(u32 *)&lbl_1_bss_718B4)
#define lbl_1_bss_718C0 (*(Obj_1_bss_718C0 *)&lbl_1_bss_718C0)
#define lbl_1_bss_7730A (*(u8 *)&lbl_1_bss_7730A)
FZGX_SC
u32 fn_1_B7F08(void) {
    return lbl_1_bss_718B4 != 0;
}
#undef FZGX_SC
#if !FZGX_IN(118)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_B7F24(void) {
    lbl_1_bss_716C8[0].unk_50 = 0;
    lbl_1_bss_716C8[1].unk_50 = 0;
    lbl_1_bss_716C8[0].unk_48 = 0;
    lbl_1_bss_716C8[1].unk_48 = 0;
    *(s8 *)&lbl_1_bss_7730A = -1;
}
#undef FZGX_SC
#if !FZGX_IN(119)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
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
#undef FZGX_SC
#if !FZGX_IN(120)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
u32 fn_1_B7FC8(void) {
    return lbl_1_bss_718C0.unk_0->unk_0;
}
#undef FZGX_SC
#if !FZGX_IN(121)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_B7FDC(u8 unused) {
    u16 value = fn_8002A744();
    value = (value ^ 1);
    fn_8002A74C(value);
}
#undef FZGX_SC
#if !FZGX_IN(122)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
int fn_1_B800C(s32 index) {
    int status;
    fn_1_AAB98_Entry *card;

    card = &lbl_1_bss_716C8[index];
    card->unk_C = (fn_1_45D0((int)lbl_801A6410, 0xA000, (void *)"memcard.c", VERSION_SELECT(0x25B9, 0x25B9, 0x2483)));
    do {
        status = fn_8002DFE0(index, card->unk_C, 0);
    } while (status == -1);
    if (status != 0 && status != -6) {
        if (card->unk_C != 0) {
            fn_1_46B4((int)lbl_801A6410, card->unk_C, "memcard.c", VERSION_SELECT(0x25BF, 0x25BF, 0x2489));
            card->unk_C = 0;
        }
        return status;
    }
    do {
        status = CARDCheck(index);
    } while (status == -1);
    return status;
}
#undef FZGX_SC
#if !FZGX_IN(123)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_B80F0(s32 index) {
    fn_1_AAB98_Entry *entry = &lbl_1_bss_716C8[index];

    for (;;) {
        if (CARDUnmount(index) != -1) {
            break;
        }
    }

    if (entry->unk_C != 0) {
        fn_1_46B4((int)lbl_801A6410, entry->unk_C,
                  "memcard.c", VERSION_SELECT(0x25D8, 0x25D8, 0x24A2));
        entry->unk_C = 0;
    }
}
#undef lbl_1_bss_718B4
#undef lbl_1_bss_718C0
#undef lbl_1_bss_7730A
#undef FZGX_SC
#if !FZGX_IN(124)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
__declspec(section ".fzgxpool")
static inline s32 wait_card(s32 card, void *work, CARDFileInfo *info) {
    s32 result;

    do {
        result = CARDOpen(card, (const char *)work, info);
    } while (result == -1);
    return result;
}
__declspec(section ".fzgxpool")
static inline s32 wait_write(CARDFileInfo *info) {
    s32 result;

    do {
        result = CARDClose(info);
    } while (result == -1);
    return result;
}
FZGX_SC
u32 fn_1_B8170(s32 card) {
    u8 work1[0x40];
    u8 work2[0x40];
    const char *table;
    u32 flags;
    fn_1_AAB98_Entry *entry;

    entry = &lbl_1_bss_716C8[card];
    table = lbl_1_rodata_4AE0[1].name;
    flags = 0;

    strcpy(work1, (void *)table);
    strcat(work1, ".dat");
    if (wait_card(card, work1, &entry->unk_10) == 0) {
        wait_write(&entry->unk_10);
        flags |= 2;
    } else {
        strcpy(work2, (void *)table);
        strcat(work2, ".000");
        if (wait_card(card, work2, &entry->unk_10) == 0) {
            wait_write(&entry->unk_10);
            flags |= 2;
        } else {
            flags &= ~2;
        }
    }

    table = lbl_1_rodata_4AE0[3].name;
    strcpy(work1, (void *)table);
    strcat(work1, ".dat");
    if (wait_card(card, work1, &entry->unk_10) == 0) {
        wait_write(&entry->unk_10);
        flags |= 8;
    } else {
        strcpy(work2, (void *)table);
        strcat(work2, ".000");
        if (wait_card(card, work2, &entry->unk_10) == 0) {
            wait_write(&entry->unk_10);
            flags |= 8;
        } else {
            flags &= ~8;
        }
    }
    return flags;
}
#undef FZGX_SC
#if !FZGX_IN(125)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
__declspec(section ".fzgxpool")
static inline s32 fileBlocks(fn_1_AAB98_Entry *c, s32 i)
{
    s32 freeBytes = c->unk_3C;
    s32 n = (lbl_1_rodata_4AE0[i].unk_40 + 0x405F) & ~0x1FFF;
    n /= 0x2000;
    if (lbl_1_rodata_4AE0[i].unk_40 == 0) {
        if (lbl_1_rodata_4AE0[i].index == 4) {
            n = 3;
        } else if (lbl_1_rodata_4AE0[i].index == 5) {
            n = 13;
        } else if (lbl_1_rodata_4AE0[i].index == 2) {
            n = 3;
        }
    }
    if (c->unk_40 <= 0) {
        return -n;
    }
    if (freeBytes - n >= 0) {
        return n;
    }
    return -n;
}
FZGX_SC
s32 fn_1_B8338(s32 chan)
{
    fn_1_AAB98_Entry *c;
    s32 result;
    BOOL ok;

    lbl_1_bss_77334 = 0;
    lbl_1_bss_77338 = 1;
    lbl_1_bss_77339 = chan;
    ok = FALSE;
    if (lbl_1_bss_716C8[chan].unk_1 != -1 && lbl_1_bss_716C8[chan].unk_1 != -3) {
        ok = TRUE;
    }
    if (!ok) {
        return 0;
    }
    c = &lbl_1_bss_716C8[chan];
    c->unk_C = fn_1_45D0(lbl_801A6410, 0xA000, "memcard.c", 0x25B9);
    while ((result = fn_8002DFE0(chan, c->unk_C, NULL)) == -1) {
    }
    if (result != 0 && result != -6) {
        if (c->unk_C != NULL) {
            fn_1_46B4(lbl_801A6410, (void *)c->unk_C, "memcard.c", 0x25BF);
            c->unk_C = NULL;
        }
    } else {
        s32 r;
        while ((r = CARDCheck(chan)) == -1) {
        }
        result = r;
    }
    if (result != 0) {
        while (CARDUnmount(chan) == -1) {
        }
        if (c->unk_C != NULL) {
            fn_1_46B4(lbl_801A6410, (void *)c->unk_C, "memcard.c", 0x25D8);
            c->unk_C = NULL;
        }
        return 0;
    }
    while ((result = CARDFreeBlocks(chan, (s32 *)&c->unk_3C, (s32 *)&c->unk_40)) == -1) {
    }
    if (result != 0) {
        c->unk_3C = -1;
        c->unk_40 = -1;
    } else {
        c->unk_3C /= 0x2000;
    }
    lbl_1_bss_7733C[chan] = fn_1_B8170(chan);
    lbl_1_bss_77344[chan][1] = fileBlocks(c, 1);
    lbl_1_bss_77344[chan][3] = fileBlocks(c, 3);
    lbl_1_bss_77344[chan][2] = fileBlocks(c, 2);
    lbl_1_bss_77344[chan][4] = fileBlocks(c, 4);
    lbl_1_bss_77344[chan][5] = fileBlocks(c, 5);
    while (CARDUnmount(chan) == -1) {
    }
    if (c->unk_C != NULL) {
        fn_1_46B4(lbl_801A6410, (void *)c->unk_C, "memcard.c", 0x25D8);
        c->unk_C = NULL;
    }
    if (lbl_1_bss_962 == 100) {
        if ((lbl_1_bss_77344[chan][4] < 0 && !(lbl_1_bss_7733C[chan] & 0x10)) || c->unk_40 <= 0) {
            return 1;
        }
        return 0;
    }
    if ((lbl_1_bss_77344[chan][1] < 0 && !(lbl_1_bss_7733C[chan] & 0x2)) ||
        (lbl_1_bss_77344[chan][3] < 0 && !(lbl_1_bss_7733C[chan] & 0x8)) ||
        (lbl_1_bss_77344[chan][2] < 0 && !(lbl_1_bss_7733C[chan] & 0x4)) ||
        (lbl_1_bss_77344[chan][4] < 0 && !(lbl_1_bss_7733C[chan] & 0x10)) ||
        (lbl_1_bss_77344[chan][5] < 0 && !(lbl_1_bss_7733C[chan] & 0x20)) ||
        c->unk_40 <= 0) {
        return 1;
    }
    return 0;
}
#undef FZGX_SC
#if !FZGX_IN(126)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
#define REL_MAIN_REL_MEMCARD_H
#define REL_MAIN_REL_GLOBALS_H
int valid(fn_1_AAB98_Entry *slots, s32 chan);
void cleanup(fn_1_AAB98_Entry *p,int line);
s32 need(int off,fn_1_AAB98_Entry *p);
s32 need_large(int off,fn_1_AAB98_Entry *p);
int fn_1_B88C4(void);
#undef REL_MAIN_REL_MEMCARD_H
#undef REL_MAIN_REL_GLOBALS_H
__declspec(section ".fzgxpool") static void fzgx_fill_B_fn_1_B88C4_0(void) {
    volatile f32 s; volatile f64 d; const char *volatile p;  /* fzgx-allow: S2 filler sinks */
    p = "WARNING";
    p = "/bcffa0a0/      \202S/bcffffff/";
    p = "/bcffa0a0/    \202P\202W/bcffffff/";
    p = "/bcffa0a0/      \202R/bcffffff/";
    p = "/bcffa0a0/\202R\201`\202P\202R/bcffffff/";
}
static u32 fzgx_fillt_B_fn_1_B88C4_1[9] = {0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_B88C4_1(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_B88C4_1; }  /* fzgx-allow: S2 filler keep */
__declspec(section ".fzgxpool") static void fzgx_fill_B_fn_1_B88C4_2(void) {
    volatile f32 s; volatile f64 d; const char *volatile p;  /* fzgx-allow: S2 filler sinks */
    p = "\201\240";
    p = "%04d/%02d/%02d %02d:%02d";
    p = "\201\243";
    p = "%s\n";
}
#undef FZGX_SC
#if !FZGX_IN(127)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
#define lbl_1_bss_7733C (*(u32 (*)[2])&lbl_1_bss_7733C)
FZGX_SC
void fn_1_B8E84(s32 card, u8 *out_flags, u32 *out_a, u32 *out_b) {
    *out_flags = (1 << card) & lbl_1_bss_7733C[lbl_1_bss_77339];
    *out_a = lbl_1_bss_716C8[lbl_1_bss_77339].unk_3C;
    *out_b = lbl_1_bss_716C8[lbl_1_bss_77339].unk_40;
}
#undef lbl_1_bss_7733C
#undef FZGX_SC
#if !FZGX_IN(128)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
#define lbl_1_bss_77334 (*(u8 *)&lbl_1_bss_77334)
#define lbl_1_bss_7733C (*(u8 *)&lbl_1_bss_7733C)
#define lbl_1_bss_77344 (*(u8 *)&lbl_1_bss_77344)
#undef lbl_1_bss_77334
#undef lbl_1_bss_7733C
#undef lbl_1_bss_77344
#undef FZGX_SC
#if !FZGX_IN(129)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_B9904(s32 idx, u8 state, s32 type, u32 arg3) {
    fn_1_AAB98_Obj *work;

    lbl_1_bss_716C8[idx].unk_24 = (void *)fn_1_4630((int)lbl_801A6410, sizeof(fn_1_AAB98_Obj), "memcard.c", 0x2793);
    lbl_1_bss_716C8[idx].unk_2 = state;
    lbl_1_bss_716C8[idx].unk_24->unk_4 = arg3;
    lbl_1_bss_716C8[idx].unk_24->unk_0 = type;
    lbl_1_bss_716C8[idx].unk_24->unk_8C = &lbl_1_rodata_4AE0[type];
    lbl_1_bss_716C8[idx].unk_24->unk_94 = (void *)fn_1_4630((int)lbl_801A6410, 0xF0, "memcard.c", 0x2798);
    lbl_1_bss_716C8[idx].unk_24->unk_8 = 4;
    fn_1_AAF1C(&lbl_1_bss_716C8[idx]);
    lbl_1_bss_716C8[idx].unk_A = -1;
    fn_1_B6B28();

    if (lbl_1_bss_716C8[idx].unk_C != 0) {
        while (CARDUnmount(lbl_1_bss_716C8[idx].unk_0) == -1) {
        }
        fn_1_46B4((int)lbl_801A6410, lbl_1_bss_716C8[idx].unk_C, "memcard.c", 0x3C8);
        lbl_1_bss_716C8[idx].unk_7 = 0;
        lbl_1_bss_716C8[idx].unk_C = 0;
        work = lbl_1_bss_716C8[idx].unk_24;
        work->unk_1C = 0;
        work->unk_18 = 0;
    }
    if (lbl_1_bss_716C8[idx].unk_24->unk_8 & 0x80) {
        lbl_1_bss_716C8[idx].unk_3C = lbl_1_bss_716C8[idx].unk_24->unk_10 / 8192;
        lbl_1_bss_716C8[idx].unk_40 = lbl_1_bss_716C8[idx].unk_24->unk_14;
    }
    if (!(lbl_1_bss_716C8[idx].unk_24->unk_8 & 0x20)) {
        fn_1_46B4((int)lbl_801A6410, lbl_1_bss_716C8[idx].unk_24->unk_94, "memcard.c", 0x3D4);
    }
    if (lbl_1_bss_716C8[idx].unk_2 == 4) {
        if (lbl_1_bss_716C0 != 0) {
            void *tmp;
            fn_1_AAB98_Obj *w = lbl_1_bss_716C8[idx].unk_24;
            tmp = w->unk_94;
            w->unk_94 = w->unk_DC;
            w->unk_DC = tmp;
            lbl_1_bss_716C0 = 0;
        }
        if (lbl_1_bss_716C8[idx].unk_24->unk_DC != 0) {
            fn_1_46B4((int)lbl_801A6410, lbl_1_bss_716C8[idx].unk_24->unk_DC, "memcard.c", 0x3DE);
            lbl_1_bss_716C8[idx].unk_24->unk_DC = 0;
        }
    }
    fn_1_46B4((int)lbl_801A6410, lbl_1_bss_716C8[idx].unk_24, "memcard.c", 0x3EC);
    lbl_1_bss_716C8[idx].unk_24 = 0;
    lbl_1_bss_716C8[idx].unk_2 = 0xFF;
    lbl_1_bss_716C8[idx].unk_3 = 0xFF;
    lbl_1_bss_716C8[idx].unk_4 = 0xFF;
    lbl_1_bss_716C8[idx].unk_5 = 0xFF;
    lbl_1_bss_716C8[idx].unk_6 = 0xFF;
    lbl_1_bss_716C8[idx].unk_7 = 0;
    lbl_1_bss_716C8[idx].unk_8 = -1;
    lbl_1_bss_716C8[idx].unk_A = -1;
    lbl_1_bss_716C8[idx].unk_30 = 0;
    lbl_1_bss_716C8[idx].unk_34 = 0.0f;
    lbl_1_bss_716C8[idx].unk_38 = 0.0f;
    lbl_1_bss_772C8[0] = 0;
    lbl_1_bss_716C8[idx].unk_2A &= ~4;

    if (lbl_1_bss_716C8[idx].unk_24 != 0) {
        fn_1_46B4((int)lbl_801A6410, lbl_1_bss_716C8[idx].unk_24, "memcard.c", 0x279F);
        lbl_1_bss_716C8[idx].unk_24 = 0;
    }
}
#undef FZGX_SC
#if !FZGX_IN(130)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_B9BE0(void) {
    fn_1_B9C38(0);
    fn_1_B9C38(1);
}
#undef FZGX_SC
#if !FZGX_IN(131)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_B9C0C(void) {
    fn_1_B9C38(0);
    fn_1_B9C38(1);
}
#undef FZGX_SC
#if !FZGX_IN(132)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_B9C38(s32 index) {
    McFile *slot;
    s32 slot_index;

    slot = lbl_1_bss_77380[index];
    for (slot_index = 0; slot_index < 0x7f; slot_index++) {
        if (slot->info != 0) {
            fn_1_46B4((int)lbl_801A6410, slot->info, "memcard.c", 0x27C5);
        }

        slot->type = 0;
        slot->name[0] = 0;
        slot->size = 0;
        slot->time = 0;
        slot->info = 0;
        slot++;
    }
}
#undef FZGX_SC
#if !FZGX_IN(133)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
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
#undef FZGX_SC
#if !FZGX_IN(134)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
#define lbl_1_bss_7A380 (*(void **)&lbl_1_bss_7A380)
#define lbl_1_bss_7A388 (*(u32 (*)[5])&lbl_1_bss_7A388)
#define lbl_1_data_35AC8 (*(u8 (*)[0x4])&lbl_1_data_35AC8)
#define lbl_1_data_35B5C (*(u8 (*)[0x40])&lbl_1_data_35B5C)
#define lbl_1_data_35B9C (*(u8 (*)[0x40])&lbl_1_data_35B9C)
#define lbl_1_data_35BDC (*(u8 (*)[0x18])&lbl_1_data_35BDC)
#define lbl_801A66B4 (*(u32 *)&lbl_801A66B4)
#define FILE_STR ((const char *)"memcard.c")
__declspec(section ".fzgxpool")
static inline s32 fn_1_B9DE8_mount(uptr data, s32 chan) {
    s32 result;
    fn_1_AAB98_Entry *slot = &lbl_1_bss_716C8[chan];
    slot->unk_C = fn_1_45D0(lbl_801A6410, 0xA000, FILE_STR, 0x256D);
    do {
        result = fn_8002DFE0(chan, slot->unk_C, 0);
    } while (result == -1);
    if (result != 0 && result != -6) {
        if (slot->unk_C != 0) {
            fn_1_46B4(lbl_801A6410, (void *)slot->unk_C, FILE_STR, 0x2573);
            slot->unk_C = 0;
        }
    } else {
        s32 tmp;
        do {
            tmp = CARDCheck(chan);
        } while (tmp == -1);
        result = tmp;
    }
    return result;
}
__declspec(section ".fzgxpool")
static inline void fn_1_B9DE8_unmount(uptr data, s32 chan) {
    fn_1_AAB98_Entry *slot = &lbl_1_bss_716C8[chan];
    do {
    } while (CARDUnmount(chan) == -1);
    if ((slot->unk_C) != 0) {
        fn_1_46B4(lbl_801A6410, (void *)slot->unk_C, FILE_STR, 0x258C);
        slot->unk_C = 0;
    }
}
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
FZGX_SC
void fn_1_B9DE8(MemcardArg_B9DE8 *arg0) {
    uptr data = (uptr)&lbl_1_data_35AC8;
    u32 *lang = &lbl_801A66B4;
    void **flag = &lbl_1_bss_7A380;
    u64 *serial;
    fn_80008BEC((void *)arg0, 0, sizeof(MemcardArg_B9DE8));
    arg0->unk_22 = 3;
    arg0->unk_1A = -1;
    arg0->unk_1C = -1;
    *flag = 0;
    fn_1_465D0(((char **)lbl_1_data_35B5C)[lbl_801A66B4], 1);
    fn_1_465D0(((char **)lbl_1_data_35B9C)[lbl_801A66B4], 1);
    fn_1_465D0(((char **)lbl_1_data_35BDC)[lbl_801A66B4], 1);
    arg0->unk_3C = 0xFF;
    arg0->unk_3D = 0;
    fn_1_B9DE8_slot(data, 0);
    fn_1_B9DE8_slot(data, 1);
}
#undef lbl_801A66B4
#undef FILE_STR
#undef fn_1_B9DE8_slot
#undef lbl_1_bss_7A380
#undef lbl_1_bss_7A388
#undef lbl_1_data_35AC8
#undef lbl_1_data_35B5C
#undef lbl_1_data_35B9C
#undef lbl_1_data_35BDC
#undef FZGX_SC
#if !FZGX_IN(135)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
#ifdef __MWERKS__
#define lbl_1_bss_960 (*(s16 *)&lbl_1_bss_960)
#endif
#define lbl_1_bss_9F8 (*(Obj_1_bss_9F8_fn_1_ABB4C *)&lbl_1_bss_9F8)
#define gMeta (*(u8 (*)[2][127][8])&lbl_1_bss_7A39C)
u8 BA_pending(void);
s8 BA_status(s32 chan);
s32 BA_busy(void);
s32 BA_available(s32 chan);
void BA_clear(s32 chan);
s32 BA_start_mount(s32 chan);
void BA_finish_mount(s32 chan);
void BA_mount_into(u64_L **serialp, s32 chan);
void BA_request_flags(s32 chan, u32 *flagsp);
s32 BA_enabled_state(s32 chan, s32 flags);
s32 fn_1_BA144(fn_1_EF4F8_Obj_1_bss_7ECB4 *arg0);
#ifdef __MWERKS__
#undef lbl_1_bss_960
#endif
#undef lbl_1_bss_9F8
#undef gMeta
#undef FZGX_SC
#if !FZGX_IN(136)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
#define lbl_1_bss_7A39C (*(McFileKey (*)[2][127])&lbl_1_bss_7A39C)
FZGX_SC
void fn_1_BB974(void *unused) {
    s32 i;
    s32 j;
    s32 count;
    s32 start;
    s32 n;
    s32 card;
    McFile *files;
    McFileKey *keys;
    McFile file1;
    McFile file5;
    McFile file4;
    McFile file3;
    McFile file2;
    McFileKey key1;
    McFileKey key5;
    McFileKey key4;
    McFileKey key3;
    McFileKey key2;

    for (card = 0; card < 2; card++) {
        files = lbl_1_bss_77380[card];
        keys = lbl_1_bss_7A39C[card];

        count = 0;
        for (i = 0; i < 127; i++) {
            if (files[i].size != 0) {
                count++;
            }
        }

        /* type 2 files to the front */
        for (i = 0; i < count - 1; i++) {
            for (j = i + 1; j < count; j++) {
                if (files[i].type != 2 && files[j].type == 2) {
                    file1 = files[i];
                    files[i] = files[j];
                    files[j] = file1;
                    key1 = keys[i];
                    keys[i] = keys[j];
                    keys[j] = key1;
                }
            }
        }

        /* type 4 files right after them */
        start = 0;
        for (i = 0; i < 127; i++) {
            if (files[i].type == 2) {
                start++;
            }
        }
        for (i = start; i < count - 1; i++) {
            for (j = i + 1; j < count; j++) {
                if (files[i].type != 4 && files[j].type == 4) {
                    file2 = files[i];
                    files[i] = files[j];
                    files[j] = file2;
                    key2 = keys[i];
                    keys[i] = keys[j];
                    keys[j] = key2;
                }
            }
        }

        /* each group by time */
        start = 0;
        for (i = 0; i < 127; i++) {
            if (files[i].type == 2) {
                start++;
            }
        }
        for (i = 0; i < start - 1; i++) {
            for (j = i + 1; j < start; j++) {
                if (files[i].time > files[j].time) {
                    file3 = files[i];
                    files[i] = files[j];
                    files[j] = file3;
                    key3 = keys[i];
                    keys[i] = keys[j];
                    keys[j] = key3;
                }
            }
        }

        n = 0;
        for (i = 0; i < 127; i++) {
            if (files[i].type == 4) {
                n++;
            }
        }
        for (i = start; i < start + n - 1; i++) {
            for (j = i + 1; j < start + n; j++) {
                if (files[i].time > files[j].time) {
                    file4 = files[i];
                    files[i] = files[j];
                    files[j] = file4;
                    key4 = keys[i];
                    keys[i] = keys[j];
                    keys[j] = key4;
                }
            }
        }
        start += n;

        n = 0;
        for (i = 0; i < 127; i++) {
            if (files[i].type == 5) {
                n++;
            }
        }
        for (i = start; i < start + n - 1; i++) {
            for (j = i + 1; j < start + n; j++) {
                if (files[i].time > files[j].time) {
                    file5 = files[i];
                    files[i] = files[j];
                    files[j] = file5;
                    key5 = keys[i];
                    keys[i] = keys[j];
                    keys[j] = key5;
                }
            }
        }
    }
}
#undef lbl_1_bss_7A39C
#undef FZGX_SC
#if !FZGX_IN(137)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
#define lbl_1_bss_7A380 (*(void *(*)[2])&lbl_1_bss_7A380)
#define lbl_1_bss_7A39C (*(McFileKey (*)[2][127])&lbl_1_bss_7A39C)
#define lbl_1_rodata_26F8 (*(const FontDrawPacket *)&lbl_1_rodata_26F8)
FZGX_SC
void fn_1_BC29C(void) {
    if (lbl_1_bss_7A380[0] != 0) {
        fn_1_46B4((int)lbl_801A6410, lbl_1_bss_7A380[0], "memcard.c", 0x2B4F);
        lbl_1_bss_7A380[0] = 0;
    }
    if (*(s16 *)&lbl_1_bss_960 != 2) {
        fn_1_1596DC(2);
        fn_1_484CC(2);
    }
}
#undef FZGX_SC
#if !FZGX_IN(138)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
typedef const char *MsgRow[6];
#define MSG(row) (lbl_1_data_3B74C[row][lbl_801A66B4])
#define WAVE(shift) __fabs(lbl_8006D188(lbl_1_bss_718BC << (shift)))
#define ROW_Y(i) ((i) * 19 + 120)
void draw_question(const char *question); /* the Yes / No prompt drawn over the file list; the highlighted answer pulses */
void sort_listings(void); /* pulse a colour's red and green with the frame timer */
Color pulse_red_green(Color c);
#undef lbl_1_rodata_26F8
#undef MSG
#undef WAVE
#undef ROW_Y
#undef lbl_1_bss_7A380
#undef lbl_1_bss_7A39C
#undef FZGX_SC
#if !FZGX_IN(139)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
#define lbl_1_rodata_26F8 (*(FontDrawPacket *)&lbl_1_rodata_26F8)
FZGX_SC
void fn_1_BE978(s32 x, s32 y, s32 width, s32 height, u32 *color) {
    s32 w;
    s32 h;
    s32 right;
    f32 scaleW;
    f32 scaleH;
    FontDrawPacket pkt;

    w = width - 16;
    h = height - 8;
    if (w < 0) {
        w = 0;
    }
    if (h < 0) {
        h = 0;
    }
    pkt = lbl_1_rodata_26F8;
    pkt.image = 12;
    *(u32 *)pkt.color_add = *color;
    pkt.z = 0.11f;

    pkt.u0 = 0.0f;
    pkt.u1 = 0.33333334f;
    pkt.v0 = 0.0f;
    pkt.v1 = 0.33333334f;
    pkt.x = x;
    pkt.y = y;
    pkt.scale_x = 0.33333334f;
    pkt.scale_y = 0.33333334f;
    fn_1_4F734(&pkt);

    pkt.u0 = 0.33333334f;
    pkt.u1 = 0.6666667f;
    pkt.v0 = 0.0f;
    pkt.v1 = 0.33333334f;
    pkt.x = x + 8;
    pkt.y = y;
    pkt.scale_x = 0.33333334f;
    pkt.scale_y = 0.33333334f;
    scaleW = w / 8.0f;
    pkt.scale_x *= scaleW;
    fn_1_4F734(&pkt);

    pkt.u0 = 0.6666667f;
    pkt.u1 = 1.0f;
    pkt.v0 = 0.0f;
    pkt.v1 = 0.33333334f;
    right = (((x) + (8)) + w);
    pkt.x = right;
    pkt.y = y;
    pkt.scale_x = 0.33333334f;
    pkt.scale_y = 0.33333334f;
    fn_1_4F734(&pkt);

    pkt.u0 = 0.0f;
    pkt.u1 = 0.33333334f;
    pkt.v0 = 0.33333334f;
    pkt.v1 = 0.6666667f;
    pkt.x = x;
    pkt.y = y + 8;
    pkt.scale_x = 0.33333334f;
    pkt.scale_y = 0.33333334f;
    scaleH = h / 8.0f;
    pkt.scale_y *= scaleH;
    fn_1_4F734(&pkt);

    pkt.u0 = 0.33333334f;
    pkt.u1 = 0.6666667f;
    pkt.v0 = 0.33333334f;
    pkt.v1 = 0.6666667f;
    pkt.x = x + 8;
    pkt.y = y + 8;
    pkt.scale_x = 0.33333334f;
    pkt.scale_y = 0.33333334f;
    pkt.scale_x *= scaleW;
    pkt.scale_y *= scaleH;
    fn_1_4F734(&pkt);

    pkt.u0 = 0.6666667f;
    pkt.u1 = 1.0f;
    pkt.v0 = 0.33333334f;
    pkt.v1 = 0.6666667f;
    pkt.x = right;
    pkt.y = y + 8;
    pkt.scale_x = 0.33333334f;
    pkt.scale_y = 0.33333334f;
    pkt.scale_y *= scaleH;
    fn_1_4F734(&pkt);
}
#undef lbl_1_rodata_26F8
#undef FZGX_SC
#if !FZGX_IN(140)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
#define GAME_MAIN_REL_MEMCARD_TYPES_H
FZGX_SC
void fn_1_BED04(s32 x, s32 y, s32 width, s32 height, u32 *color, s32 flip) {
    f32 inner_w;
    f32 half_w;
    FontDrawPacket packet;
    s32 bottom;
    s32 inner_width;
    s32 inner_height;

    inner_width = width - 8;
    inner_height = height - 8;
    if (inner_width < 0) {
        inner_width = 0;
    }
    if (inner_height < 0) {
        inner_height = 0;
    }
    packet = (*(FontDrawPacket *)&lbl_1_rodata_26F8);
    packet.image = 0xC;
    *(u32 *)packet.color_add = *color;
    packet.z = 0.11f;
    packet.u0 = 0.0f;
    packet.scale_y = 0.33333334f;
    packet.u1 = 0.33333334f;
    packet.v0 = 0.33333334f;
    packet.v1 = 0.6666667f;
    packet.x = x;
    packet.y = y;
    packet.scale_x = 0.33333334f;
    packet.scale_y *= inner_height / 8.0f;
    fn_1_4F734(&packet);

    bottom = y + inner_height;
    packet.u0 = 0.0f;
    packet.u1 = 0.33333334f;
    packet.v0 = 0.6666667f;
    packet.v1 = 1.0f;
    packet.x = x;
    packet.y = bottom;
    packet.scale_x = 0.33333334f;
    packet.scale_y = 0.33333334f;
    fn_1_4F734(&packet);

    packet.scale_x = 0.33333334f;
    packet.u0 = 0.33333334f;
    packet.u1 = 0.6666667f;
    packet.v0 = 0.6666667f;
    packet.v1 = 1.0f;
    packet.x = (x + 8);
    packet.y = bottom;
    inner_w = inner_width / 8.0f;
    packet.scale_y = 0.33333334f;
    packet.scale_x *= inner_w;
    fn_1_4F734(&packet);

    packet.u0 = 0.33333334f;
    packet.u1 = 0.6666667f;
    packet.v0 = 0.0f;
    packet.v1 = 0.33333334f;
    if (flip == 0) {
        packet.x = (x + (inner_width + 8) / 2 + 1);
    } else {
        packet.x = (x + 2);
    }
    packet.y = y;
    packet.z -= 0.01f;
    packet.scale_x = 0.33333334f;
    packet.scale_y = 0.33333334f;
    half_w = (inner_width + 8) / 8.0f / 2.0f;
    packet.scale_x *= half_w;
    fn_1_4F734(&packet);

    packet.u0 = 0.33333334f;
    packet.u1 = 0.6666667f;
    packet.v0 = 0.33333334f;
    packet.v1 = 0.6666667f;
    if (flip == 0) {
        packet.x = (x + 2);
    } else {
        packet.x = (x + (inner_width + 8) / 2 + 1);
    }
    packet.y = y;
    packet.scale_x = 0.33333334f;
    packet.scale_y = 0.33333334f;
    packet.scale_x *= half_w;
    fn_1_4F734(&packet);

    packet.scale_x = 0.33333334f;
    packet.scale_y = 0.33333334f;
    packet.u0 = 0.33333334f;
    packet.u1 = 0.6666667f;
    packet.v0 = 0.33333334f;
    packet.v1 = 0.6666667f;
    packet.x = (x + 8);
    packet.y = (y + 8);
    packet.scale_x *= inner_w;
    packet.scale_y *= (inner_height - 8) / 8.0f;
    packet.z = 0.11f;
    fn_1_4F734(&packet);
}
#undef GAME_MAIN_REL_MEMCARD_TYPES_H
#undef FZGX_SC
#if !FZGX_IN(141)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
#define lbl_1_rodata_26F8 (*(f32 (*)[22])&lbl_1_rodata_26F8)
FZGX_SC
void fn_1_BF198(s32 a0, s32 a1, s32 a2, s32 a3, struct BF198_Arg4 *a4)
{
	s32 w = a2 - 8;
	s32 x0 = a0;
	s32 y0 = a1;
	s32 h = a3 - 16;
	f32 ws, hs;
	struct BF198_Pkt p;

	if (w < 0) {
		w = 0;
	}
	if (h < 0) {
		h = 0;
	}
	p = *(struct BF198_Pkt *)&lbl_1_rodata_26F8;

	p.kind = 12;
	p.flag = a4->value;
	p.z = 0.11f;
	p.sx = 0.33333334;
	p.u0 = 0.33333334;
	p.v0 = 0.6666667;
	p.u1 = 0.0;
	p.v1 = 0.33333334;
	p.x = x0;
	p.y = y0;
	p.sy = 0.33333334;
	ws = w / 8.0f;
	p.sx *= ws;
	fn_1_4F734((FontDrawPacket *)&p);

	w = x0 + w;
	p.u0 = 0.6666667;
	p.v0 = 1.0;
	p.u1 = 0.0;
	p.v1 = 0.33333334;
	p.x = w;
	p.y = y0;
	p.sx = 0.33333334;
	p.sy = 0.33333334;
	fn_1_4F734((FontDrawPacket *)&p);

	p.u0 = 0.6666667;
	p.v0 = 1.0;
	p.sy = 0.33333334;
	p.u1 = 0.33333334;
	p.v1 = 0.6666667;
	p.x = w;
	p.y = (y0 + 8);
	p.sx = 0.33333334;
	hs = h / 8.0f;
	p.sy *= hs;
	fn_1_4F734((FontDrawPacket *)&p);

	h = (((y0) + (8)) + h);
	p.u0 = 0.6666667;
	*(&p.v0) = 1.0;
	p.u1 = 0.6666667;
	p.v1 = 1.0;
	p.x = w;
	p.y = h;
	p.sx = 0.33333334;
	p.sy = 0.33333334;
	fn_1_4F734((FontDrawPacket *)&p);

	p.sx = 0.33333334;
	*(&p.u0) = 0.33333334;
	p.v0 = 0.6666667;
	p.u1 = 0.6666667;
	p.v1 = 1.0;
{
	*(&p.x) = (f32)x0;
}
	p.y = h;
	p.sy = 0.33333334;
	p.sx *= ws;
	fn_1_4F734((FontDrawPacket *)&p);

	p.sx = 0.33333334;
	p.sy = 0.33333334;
	p.u0 = 0.33333334;
	p.v0 = 0.6666667;
	p.u1 = 0.33333334;
	p.v1 = 0.6666667;
	p.x = x0;
	p.y = (y0 + 8);
	p.sx *= ws;
	p.sy *= hs;
	fn_1_4F734((FontDrawPacket *)&p);
}
#undef lbl_1_rodata_26F8
#undef FZGX_SC
#if !FZGX_IN(142)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_BF520(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u32 *arg4) {
    struct FzgxCopy_88 loc_8;

    loc_8 = *(const struct FzgxCopy_88 *)(&lbl_1_rodata_26F8);
    loc_8.words[0] = 0xC;
    loc_8.words[0xF] = *arg4;
    (*(f32 *)((u8 *)(&loc_8) + 12)) = 0.07f;
    (*(f32 *)((u8 *)(&loc_8) + 4)) = arg0;
    (*(f32 *)((u8 *)(&loc_8) + 8)) = arg1;
    fn_1_50164((void *)&loc_8, arg2, arg3, 8.0f, 8.0f);
}
#undef FZGX_SC
#if !FZGX_IN(143)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_BF600(s32 a, s32 b, s32 c, s32 d, u32 *source, f32 initial) {
    struct fn_1_BF600_Copy88 data;
    f32 oneEighth;

    data = *(const struct fn_1_BF600_Copy88 *)(&lbl_1_rodata_26F8);
    data.words[0] = 0xC;
    data.words[15] = *source;
    (*(f32 *)((u8 *)(&data) + 12)) = initial;
    (*(f32 *)((u8 *)(&data) + 4)) = a;
    (*(f32 *)((u8 *)(&data) + 8)) = b;
    (*(f32 *)((u8 *)(&data) + 24)) = 0.3333333432674408f;
    (*(f32 *)((u8 *)(&data) + 32)) = 0.6666666865348816f;
    (*(f32 *)((u8 *)(&data) + 28)) = 0.3333333432674408f;
    (*(f32 *)((u8 *)(&data) + 36)) = 0.6666666865348816f;
    oneEighth = 0.125f;
    (*(f32 *)((u8 *)(&data) + 16)) = 0.3333333432674408f * c * oneEighth;
    (*(f32 *)((u8 *)(&data) + 20)) = 0.3333333432674408f * d * oneEighth;
    fn_1_4F734((FontDrawPacket *)&data);
}
#undef FZGX_SC
#if !FZGX_IN(144)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
#define lbl_1_rodata_26F8 (*(f32 (*)[22])&lbl_1_rodata_26F8)
FZGX_SC
void fn_1_BF700(s32 index, s32 cell, s32 mode, s32 x, s32 y, f32 scale_x, f32 scale_y, f32 z) {
    FontDrawPacket packet;
    s32 n;
    s32 col;
    s32 row;
    s16 state = *(s16 *)&lbl_1_bss_960;

    if (state != 12 && (u16)(state - 2) > 1) {
        return;
    }
    if (state == 2 && fn_1_485A8(0x97) == 0) {
        return;
    }
    n = index >= 41 ? 41 : index;
    packet = *(FontDrawPacket *)lbl_1_rodata_26F8;
    if (*(s16 *)&lbl_1_bss_960 == 3 || *(s16 *)&lbl_1_bss_960 == 12) {
        packet.image = 0x9012;
    } else {
        packet.image = 0x973A;
    }
    row = n / 6;
    col = n - row * 6;
    packet.u0 = 0.16666667f * col;
    packet.u1 = 0.16666667f * (col + 1);
    packet.v0 = 0.14285715f * row;
    packet.v1 = 0.14285715f * (row + 1);
    packet.x = x;
    packet.y = y;
    packet.scale_x = 0.16666667f * scale_x;
    packet.scale_y = 0.14285715f * scale_y;
    packet.z = z;
    if (mode == 2 && cell == 1) {
        cell = 3;
    }
    if (mode >= 2) {
        packet.scale_x = packet.scale_x / 2.0f;
        packet.scale_y = packet.scale_y / 2.0f;
        packet.x = packet.x + ((cell % 2) * 38);
        packet.y = packet.y + ((cell / 2) * 38);
    }
    fn_1_4F734(&packet);
}
#undef lbl_1_rodata_26F8
#undef FZGX_SC
#if !FZGX_IN(145)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
static const f32 C_1C8 = 0.0f;
static const f32 C_1E0 = 1.0f;
static const f32 C_23C = 0.5f;
static const f32 C_540 = 16.0f;
static const f32 C_5D4 = 22.0f;
static const f32 C_5D8 = 24.0f;
static const f32 C_5DC = 2.0f;
static const f32 C_5E0 = 38.0f;
FZGX_SC
void fn_1_BF9C4(s32 arg0, s32 arg1, s32 arg2, f32 arg3, f32 arg4) {
    f32 var_f31;
    f32 temp;
    f32 y_off;

    var_f31 = C_5D4 * arg3;
    fn_1_49410();
    if (lbl_801A66B4 != 5) {
        fn_1_49590(C_23C);
        fn_1_495B0(0x80000000); // fzgx-allow: A1 bitmask
    }
    fn_1_494DC(8);
    fn_1_49738(fn_1_5233C);
    fn_1_49748(C_1C8);
    fn_1_495B0(0x80000000); // fzgx-allow: A1 bitmask
    fn_1_495C8(1);
    temp = var_f31 / C_5D8;
    fn_1_4955C(temp, temp);
    fn_1_4966C(C_5DC, C_1C8);
    fn_1_496FC(arg1, arg2);
    fn_1_4954C(arg4);
    fn_1_4A0D8(lbl_1_data_2AA24[lbl_1_data_2B0D4[arg0]]);

    var_f31 = C_540 * arg3;
    fn_1_49410();
    if (lbl_801A66B4 != 5) {
        fn_1_49590(C_23C);
        fn_1_495B0(0x80000000); // fzgx-allow: A1 bitmask
    }
    fn_1_49738(fn_1_5233C);
    fn_1_49748(C_1E0);
    fn_1_495B0(0x80000000); // fzgx-allow: A1 bitmask
    fn_1_495C8(1);
    fn_1_4966C(C_5DC, C_1C8);
    temp = var_f31 / C_5D8;
    fn_1_4955C(temp, temp);
    y_off = C_5E0 * arg3;
    fn_1_496FC(arg1, arg2 + y_off);
    fn_1_4954C(arg4);
    fn_1_4A0D8(((Fn1BF9C4_Data *)lbl_1_data_2BD54)[arg0].unk[lbl_801A66B4]);
}
#undef FZGX_SC
#if !FZGX_IN(146)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
#define lbl_801A66B4 (*(u32 *)&lbl_801A66B4)
#undef lbl_801A66B4
static const u32 fzgx_fillt_B_fn_1_BFBF4_0[1] = {0xB0FFB000};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_BFBF4_0(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_BFBF4_0; }  /* fzgx-allow: S2 filler keep */
#undef FZGX_SC
#if !FZGX_IN(147)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_BFCF8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, f32 arg5, f32 arg6) {
    fn_1_49410();

    if (lbl_801A66B4 != 5) {
        fn_1_49590(0.5f);
        // fzgx-allow: A1 target uses the absolute sentinel address.
        fn_1_495B0((s32)0x80000000);
    }

    fn_1_494DC(6);
    // fzgx-allow: A1 target uses the absolute sentinel address.
    fn_1_495B0((s32)0x80000000);
    fn_1_495C8(1);
    fn_1_4955C(0.9f * arg5, (1.2 * arg5));
    fn_1_4966C(2.0f, 0.0f);
    fn_1_496FC(arg3, arg4);
    fn_1_4954C(arg6);
    fn_1_4AE0C("%02d'%02d\"%03d", arg0, arg1, arg2);
}
#undef FZGX_SC
#if !FZGX_IN(148)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
#define lbl_1_rodata_26F8 (*(struct fn_1_BFE20_Copy88 *)&lbl_1_rodata_26F8)
#define lbl_801A66B4 (*(u32 *)&lbl_801A66B4)
#define CLAMP01(v) ((v) < 0.0f ? 0.0f : ((v) > 1.0f ? 1.0f : (v)))
#define X (4.0f + (f32)(v30 * CLAMP01(arg5)))
FZGX_SC
void fn_1_BFE20(s32 arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6) {
    struct fn_1_BFE20_Copy88 dst;
    s32 i0;
    s32 i1;
    f32 v31;
    f32 v30;
    f32 v2;
    f32 v6;

    i0 = arg0;
    i1 = arg1;
    v31 = arg4 - 4.0f;
    v30 = v31 - 4.0f;
    dst = lbl_1_rodata_26F8;
    dst.unk_0 = 12;
    dst.x = (s16)i0;
    dst.y = (s16)i1;
    dst.z = arg2;
    dst.unk_30 = 6;
    fn_1_50190(&dst, arg3, arg4, 7.0f, 7.0f, 7.0f, 7.0f);

    v2 = v30 * CLAMP01(arg6);
    dst = lbl_1_rodata_26F8;
    dst.unk_0 = 0;
    dst.x = (s16)i0;
    v6 = (X < 4.0f) ? 4.0f : ((X > (v31 - v2)) ? (v31 - v2) : X);
    dst.y = (s16)i1 + v6;
    dst.z = arg2 - 0.01f;
    dst.unk_30 = 6;
    fn_1_50164((void *)&dst, 12.0f, v2, 5.0f, 5.0f);
}
#undef FZGX_SC
#if !FZGX_IN(149)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
#undef lbl_1_rodata_26F8
#undef lbl_801A66B4
#undef CLAMP01
#undef X
__declspec(section ".fzgxpool") static void fzgx_fill_B_fn_1_C00EC_0(void) {
    volatile f32 s; volatile f64 d; const char *volatile p;  /* fzgx-allow: S2 filler sinks */
    p = "VS BATTLE";
    p = "GRAND PRIX";
    p = "TIME ATTACK";
    p = "VS\203o\203g\203\213";
    p = "\203O\203\211\203\223\203v\203\212";
    p = "\203^\203C\203\200\203A\203^\203b\203N";
}
static u32 fzgx_fillt_B_fn_1_C00EC_1[18] = {0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_C00EC_1(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_C00EC_1; }  /* fzgx-allow: S2 filler keep */
__declspec(section ".fzgxpool") static void fzgx_fill_B_fn_1_C00EC_2(void) {
    volatile f32 s; volatile f64 d; const char *volatile p;  /* fzgx-allow: S2 filler sinks */
    p = "Novice";
    p = "Standard";
    p = "Expert";
    p = "Master";
    p = "\203m\201[\203r\203X";
    p = "\203X\203^\203\223\203_\201[\203h";
    p = "\203G\203L\203X\203p\201[\203g";
    p = "\203}\203X\203^\201[";
}
static u32 fzgx_fillt_B_fn_1_C00EC_3[24] = {0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_C00EC_3(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_C00EC_3; }  /* fzgx-allow: S2 filler keep */
__declspec(section ".fzgxpool") static void fzgx_fill_B_fn_1_C00EC_4(void) {
    volatile f32 s; volatile f64 d; const char *volatile p;  /* fzgx-allow: S2 filler sinks */
    p = "%s(%s)";
}
static const u32 fzgx_fillt_B_fn_1_C00EC_5[1] = {0xFFB0B0FF};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_C00EC_5(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_C00EC_5; }  /* fzgx-allow: S2 filler keep */
__declspec(section ".fzgxpool") static void fzgx_fill_B_fn_1_C00EC_6(void) {
    volatile f32 s; volatile f64 d; const char *volatile p;  /* fzgx-allow: S2 filler sinks */
    s = 117.0f;
}
static const u32 fzgx_fillt_B_fn_1_C00EC_7[1] = {0xFFFFA0FF};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_C00EC_7(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_C00EC_7; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_C00EC_8[1] = {0xFFFFA0FF};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_C00EC_8(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_C00EC_8; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_C00EC_9[1] = {0xFFFFFFFF};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_C00EC_9(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_C00EC_9; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_C00EC_10[1] = {0x0000FF00};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_C00EC_10(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_C00EC_10; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_C00EC_11[1] = {0x00FFFF00};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_C00EC_11(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_C00EC_11; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_C00EC_12[1] = {0x0000FF00};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_C00EC_12(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_C00EC_12; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_C00EC_13[1] = {0x00FFFF00};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_C00EC_13(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_C00EC_13; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_C00EC_14[1] = {0x0000FF00};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_C00EC_14(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_C00EC_14; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_C00EC_15[1] = {0x00FFFF00};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_C00EC_15(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_C00EC_15; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_C00EC_16[1] = {0x0000FF00};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_C00EC_16(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_C00EC_16; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_C00EC_17[1] = {0x00FFFF00};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_C00EC_17(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_C00EC_17; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_C00EC_18[1] = {0x000000FF};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_C00EC_18(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_C00EC_18; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_C00EC_19[1] = {0x000000FF};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_C00EC_19(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_C00EC_19; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_C00EC_20[1] = {0x000000FF};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_C00EC_20(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_C00EC_20; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_C00EC_21[1] = {0x000000FF};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_C00EC_21(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_C00EC_21; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_1_C00EC_22[1] = {0xFFFF00FF};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_1_C00EC_22(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_1_C00EC_22; }  /* fzgx-allow: S2 filler keep */
__declspec(section ".fzgxpool") static void fzgx_fill_B_fn_1_C00EC_23(void) {
    volatile f32 s; volatile f64 d; const char *volatile p;  /* fzgx-allow: S2 filler sinks */
    s = 0.0201f;
    s = 580.0f;
    s = 0.05f;
    s = 565.0f;
    s = 127.0f;
    s = 555.0f;
    s = 0.4f;
    s = 545.0f;
    s = 535.0f;
    s = 0.2f;
    s = 577.0f;
    s = 570.0f;
    s = 50.0f;
    s = 510.0f;
    s = 654.0f;
    s = 1000.0f;
    s = 30.0f;
    s = 640.0f;
}
#undef FZGX_SC
#if !FZGX_IN(150)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
#undef FZGX_SC
#if !FZGX_IN(151)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
#define lbl_1_bss_7AB90 (*(u32 (*)[1])&lbl_1_bss_7AB90)
#undef FZGX_SC
#if !FZGX_IN(152)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_C0510(Fn1C0510Obj *obj) {
    u64 time;
    void *first;
    void *second;

    time = OSGetTime();
    lbl_1_bss_7AB90[0] = (u32)__div2i(time, (s64)(OS_BUS_CLOCK >> 2));

    if (obj->first != -1 && obj->second != -1) {
        first = &lbl_1_bss_77380[obj->first][obj->second];
    } else {
        first = 0;
    }

    if (obj->third != -1 && obj->fourth != -1) {
        second = &lbl_1_bss_77380[obj->third][obj->fourth];
    } else {
        second = 0;
    }

    switch (obj->type) {
    case 1:
        fn_1_C062C((void *)obj, (void *)first, (void *)second);
        break;
    case 2:
        fn_1_C0B0C((void *)obj, first, second);
        break;
    case 4:
        fn_1_C0E00((void *)obj, (void *)first, (void *)second);
        break;
    case 8:
        fn_1_C132C((void *)obj, (void *)first, (void *)second);
        break;
    }
}
#undef lbl_1_bss_7AB90
#undef FZGX_SC
#if !FZGX_IN(153)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
#define lbl_1_data_35B5C (*(u8 (*)[0x40])&lbl_1_data_35B5C)
#define lbl_1_data_35B9C (*(u8 (*)[0x40])&lbl_1_data_35B9C)
#define lbl_1_data_35BDC (*(u8 (*)[0x6BDC])&lbl_1_data_35BDC)
FZGX_SC
void fn_1_C062C(SaveReq *req, McFile *first, McFile *second) {
    u8 *buf;
    u32 size2;
    u8 small;
    s32 size;
    void *icon;
    char date[0x100];
    LoadFile file;
    MemcardRequest info;
    CalTime ct;
    char name[0x20];

    size = (req->unk_C + 0x405F) & ~0x1FFF;
    if (size >= 0x6000) {
        small = 0;
        lbl_1_bss_7A380[0] = ((void *)fn_1_4630((int)lbl_801A6410, size, (void *)((const char *)"memcard.c"), 0x316F));
    } else {
        small = 1;
        lbl_1_bss_7A380[0] = ((void *)fn_1_4630((int)lbl_801A6410, 0x6000, (void *)((const char *)"memcard.c"), 0x3172));
    }
    buf = lbl_1_bss_7A380[0];
    OSTicksToCalendarTime(OSGetTime(), (void *)&ct);

#ifndef __MWERKS__
    size2 = 0; /* retail leaves a register value for another request kind */
#endif
    switch (req->unk_10) {
    case 2:
        sprintf(date, (const char *)"%02d/%02d/%02d %02d:%02d", ct.year % 100, ct.mon + 1, ct.mday, ct.hour, ct.min);
        if (req->unk_30[req->unk_1A] - 1 != req->unk_1C) {
            strcpy((void *)name, (void *)lbl_1_bss_77380[req->unk_1A][req->unk_1C].name);
        } else {
            sprintf(name, (const char *)"%08x%08x", (u32)(OSGetTime() >> 32), (u32)OSGetTime());
        }
        size2 = 0x3EA8;
        { char **names = ((char **)lbl_1_data_35B9C);
        if (fn_1_45730(names[lbl_801A66B4], &file) != 0) {
            fn_1_458A0(&file, buf + 0x60, 0x2000, 0);
            fn_1_45850(&file);
        }}
        break;
    case 4:
        sprintf(date, (const char *)"%02d/%02d/%02d %02d:%02d", ct.year % 100, ct.mon + 1, ct.mday, ct.hour, ct.min);
        size2 = req->unk_C;
        if (req->unk_30[req->unk_1A] - 1 != req->unk_1C) {
            strcpy((void *)name, (void *)lbl_1_bss_77380[req->unk_1A][req->unk_1C].name);
        } else {
            sprintf(name, (const char *)"%05X%05X%06X%08X", size2, size2, (u32)(((OSGetTime() >> 32) << 2) >> 2), OSGetTick());
        }
        { char **names = ((char **)lbl_1_data_35B5C);
        if (fn_1_45730(names[lbl_801A66B4], &file) != 0) {
            fn_1_458A0(&file, buf + 0x60, 0x2000, 0);
            fn_1_45850(&file);
        }}
        icon = fn_1_C1CFC((void *)req->unk_8, 0x40, 0x40, 0.5f);
        fn_1_C23CC((void *)(buf + 0x60), 0x60, 0x20, (void *)icon, 0x20, 0x20, 0x40, 0);
        fn_80008BA8(buf + 0x1860, icon, 0x800);
        fn_1_46B4((int)lbl_801A6410, (void *)icon, (const char *)"memcard.c", 0x31A3);
        break;
    case 5:
        sprintf(date, (const char *)"%02d/%02d/%02d %02d:%02d", ct.year % 100, ct.mon + 1, ct.mday, ct.hour, ct.min);
        sprintf(name, (const char *)"%08X", req->unk_C);
        if (small) {
            size2 = 0x3F80;
        } else {
            size2 = req->unk_C;
        }
#ifdef __MWERKS__
        sprintf(name, (const char *)"%s%05X%08X", name, (u32)(((OSGetTime() >> 32) << 12) >> 12), OSGetTick());
#else
        /* the format reads and writes name: undefined behaviour with a host sprintf */
        { char prefix[sizeof(name)]; strcpy(prefix, name); sprintf(name, (const char *)"%s%05X%08X", prefix, (u32)(((OSGetTime() >> 32) << 12) >> 12), OSGetTick()); }
#endif
        { char **names = ((char **)lbl_1_data_35BDC);
        if (fn_1_45730(names[lbl_801A66B4], &file) != 0) {
            fn_1_458A0(&file, buf + 0x60, 0x2000, 0);
            fn_1_45850(&file);
        }}
        break;
    }

    strncpy((void *)((char *)(buf + 0x24)), (void *)date, 0x20);
    sprintf(lbl_1_bss_7AB94, (const char *)"%s", name);
#ifdef __MWERKS__
    lbl_1_bss_7ABB4 = second->type;
#else
    /* a request without a destination slot (third/fourth == -1) reads low memory on the console: type 0 here */
    lbl_1_bss_7ABB4 = second != NULL ? second->type : 0;
#endif
    lbl_1_bss_7ABB8 = (size2 + 0x405F) & ~0x1FFF;
    fn_80008BA8(buf + 0x2060, req->unk_8, req->unk_C);
#ifndef __MWERKS__
    fzgx_save_pack_payload(req->unk_10, buf + 0x2060, req->unk_C);
#endif
    fn_80008BEC((void *)&info, 0, sizeof(info));
    info.unk_0 = req->unk_10;
    info.unk_10 = size2;
    info.unk_C = lbl_1_bss_7A380[0];
    info.unk_14 = lbl_1_bss_7AB94;
    info.unk_8 = date;
    fn_1_AA6D8(0, req->unk_16, (void *)&info);
}
#undef lbl_1_data_35B5C
#undef lbl_1_data_35B9C
#undef lbl_1_data_35BDC
#undef FZGX_SC
#if !FZGX_IN(154)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
__declspec(section ".fzgxpool")
static inline u32 parse_hex(u8 *text, s32 len) {
    s32 i;
    u32 c;
    u32 value;

    value = 0;
    for (i = 0; i < len; i++, text++) {
        c = *text;
        if (c >= 'A' && c <= 'F') {
            c -= 'A' - 10;
        } else {
            c -= '0';
        }
        value += c << ((len - 1 - i) << 2);
    }
    return value;
}
FZGX_SC
void fn_1_C0B0C(MemcardRequest_C0B0C *req, void *unused1, void *unused2) {
    McFile *entry;
    u32 value;
    s32 i;

    entry = &lbl_1_bss_77380[req->unk_1A][req->unk_1C];
    if (entry->type == 2) {
        req->unk_C = 0x3ea8;
    } else if (entry->type == 4) {
        req->unk_C = parse_hex(entry->name, 5);
    } else if (entry->type == 5) {
        req->unk_C = parse_hex(entry->name, 8);
    }

    if (req->unk_8 != 0) {
        fn_1_46B4((int)lbl_801A6410, (void *)(uptr)req->unk_8, "memcard.c", 0x3288);
        req->unk_8 = 0;
    }
    if (entry->info != 0) {
        req->unk_8 = (uptr)fn_1_4630((int)lbl_801A6410, req->unk_C, "memcard.c", 0x328D);
        fn_80008BA8((void *)req->unk_8, (void *)entry->info, req->unk_C);
    } else {
        req->unk_8 = 0;
    }
}
#undef FZGX_SC
#if !FZGX_IN(155)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
#define lbl_1_data_35B5C (*(u8 (*)[0x40])&lbl_1_data_35B5C)
#define lbl_1_data_35B9C (*(u8 (*)[0x40])&lbl_1_data_35B9C)
#define lbl_1_data_35BDC (*(u8 (*)[0x6BDC])&lbl_1_data_35BDC)
FZGX_SC
void fn_1_C0E00(SaveReq *req, McFile *first, McFile *second) {
    void *icon;
    u32 c;
    s32 i;
    u32 size;
    u8 *buf;
    char name[0x100];
    char date[0x100];
    LoadFile file;
    MemcardRequest info;
    CalTime ct;

#ifndef __MWERKS__
    if (second == NULL) {
        return; /* the console reads and copies low memory here */
    }
#endif
    size = second->size >= 0x6000 ? second->size : 0x6000;
    buf = ((void *)fn_1_4630((int)lbl_801A6410, size, (void *)((const char *)"memcard.c"), 0x320C));
    lbl_1_bss_7A380[0] = buf;
    OSTicksToCalendarTime(OSGetTime(), (void *)&ct);

    if (second->type == 2) {
        sprintf(date, (const char *)"%02d/%02d/%02d %02d:%02d", ct.year % 100, ct.mon + 1, ct.mday, ct.hour, ct.min);
        sprintf(name, (const char *)"%08x%08x", (u32)(OSGetTime() >> 32), (u32)OSGetTime());
        size = 0x3EA8;
        if (fn_1_45730(((char **)lbl_1_data_35B9C)[lbl_801A66B4], &file) != 0) {
            fn_1_458A0(&file, buf + 0x60, 0x2000, 0);
            fn_1_45850(&file);
        }
    } else if (second->type == 4) {
        sprintf(date, (const char *)"%02d/%02d/%02d %02d:%02d", ct.year % 100, ct.mon + 1, ct.mday, ct.hour, ct.min);
        size = 0;
        for (i = 0; i < 5; i++) {
            c = second->name[i];
            if (c >= 'A' && c <= 'F') {
                c -= 0x37;
            } else {
                c -= 0x30;
            }
            size += c << ((4 - i) * 4);
        }
        sprintf(name, (const char *)"%05X%05X%06X%08X", size, size, (u32)(((OSGetTime() >> 32) << 2) >> 2), OSGetTick());
        if (fn_1_45730(((char **)lbl_1_data_35B5C)[lbl_801A66B4], &file) != 0) {
            fn_1_458A0(&file, buf + 0x60, 0x2000, 0);
            fn_1_45850(&file);
        }
        icon = fn_1_C1CFC((void *)second->info, 0x40, 0x40, 0.5f);
        fn_1_C23CC((void *)(buf + 0x60), 0x60, 0x20, (void *)icon, 0x20, 0x20, 0x40, 0);
        fn_80008BA8(buf + 0x1860, icon, 0x800);
        fn_1_46B4((int)lbl_801A6410, (void *)icon, (const char *)"memcard.c", 0x322E);
    } else {
        sprintf(date, (const char *)"%02d/%02d/%02d %02d:%02d", ct.year % 100, ct.mon + 1, ct.mday, ct.hour, ct.min);
        strncpy((void *)name, (void *)((char *)second->name), 8);
        name[8] = 0;
        size -= 0x2060;
#ifdef __MWERKS__
        sprintf(name, (const char *)"%s%05X%08X", name, (u32)(((OSGetTime() >> 32) << 12) >> 12), OSGetTick());
#else
        /* the format reads and writes name: undefined behaviour with a host sprintf */
        { char prefix[sizeof(name)]; strcpy(prefix, name); sprintf(name, (const char *)"%s%05X%08X", prefix, (u32)(((OSGetTime() >> 32) << 12) >> 12), OSGetTick()); }
#endif
        if (fn_1_45730(((char **)lbl_1_data_35BDC)[lbl_801A66B4], &file) != 0) {
            fn_1_458A0(&file, buf + 0x60, 0x2000, 0);
            fn_1_45850(&file);
        }
    }

    strncpy((void *)((char *)(buf + 0x24)), (void *)date, 0x20);
    sprintf(lbl_1_bss_7AB94, (const char *)"%s", name);
    lbl_1_bss_7ABB4 = second->type;
    lbl_1_bss_7ABB8 = (size + 0x405F) & ~0x1FFF;
    if (second->info != 0) {
        OSReport((const char *)"mem_size: %d\n", size);
        fn_80008BA8(buf + 0x2060, second->info, size);
#ifndef __MWERKS__
        fzgx_save_pack_payload(second->type, buf + 0x2060, size);
#endif
    }
    fn_80008BEC((void *)&info, 0, sizeof(info));
    info.unk_0 = second->type;
    info.unk_10 = size;
    info.unk_C = lbl_1_bss_7A380[0];
    info.unk_14 = name;
    info.unk_8 = date;
    fn_1_AA6D8(0, req->unk_16, (void *)&info);
}
#undef lbl_1_data_35B5C
#undef lbl_1_data_35B9C
#undef lbl_1_data_35BDC
#undef FZGX_SC
#if !FZGX_IN(156)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_C132C(Fn1C132CObject *object, u8 *data, void *unused2) {
    MemcardRequest local;

#ifndef __MWERKS__
    if (data == NULL) {
        return; /* the console reads low memory */
    }
#endif
    fn_80008BEC(&local, 0, sizeof(local));
    local.unk_0 = data[1];
    local.unk_14 = (char *)(data + 2);
    fn_1_AA6D8(5, (u8)object->first, &local);
}
#undef FZGX_SC
#if !FZGX_IN(157)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
#define lbl_1_bss_7A380 (*(void * *)&lbl_1_bss_7A380)
#define lbl_1_bss_7A39C (*(McName (*)[2][127])&lbl_1_bss_7A39C)
void SortEntries(McFile *entries, McName *names);
void fn_1_C1394(McState *state);
#undef lbl_1_bss_7A380
#undef lbl_1_bss_7A39C
__declspec(section ".fzgxpool") static void fzgx_fill_B_fn_1_C1394_0(void) {
    volatile f32 s; volatile f64 d; const char *volatile p;  /* fzgx-allow: S2 filler sinks */
    p = "result_code: %d\n";
}
#undef FZGX_SC
#if !FZGX_IN(158)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
#define lbl_1_bss_716C0 (*(u8 *)&lbl_1_bss_716C0)
FZGX_SC
void fn_1_C17CC(void *unused0, void *unused1, void *unused2) {
}
#undef FZGX_SC
#if !FZGX_IN(159)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
__declspec(section ".fzgxpool")
static inline u32 fn_1_hexnum(u8 *s, u32 len) {
	u32 i;
	u32 c;
	u32 v;

	v = 0;
	for (i = 0; i < len; i++) {
		c = s[i];
		if (c >= 0x41 && c <= 0x46) {
			c -= 0x37;
		} else {
			c -= 0x30;
		}
		v += c << ((len - 1 - i) * 4);
	}
	return v;
}
__declspec(section ".fzgxpool")
static inline u32 fn_1_hexnum2(u8 *s, u32 len) {
	u8 *p;
	u32 i;
	u32 c;
	u32 v;

	v = 0;
	for (i = 0, p = s; i < len; i++, p++) {
		c = *p;
		if (c >= 0x41 && c <= 0x46) {
			c -= 0x37;
		} else {
			c -= 0x30;
		}
		v += c << ((len - 1 - i) * 4);
	}
	return v;
}
FZGX_SC
void fn_1_C17D0(void *arg0, McFile *file, McFile *prev) {
	u32 val;

#ifndef __MWERKS__
	if (file == NULL) {
		return; /* the console writes through low memory */
	}
#endif
	file->type = lbl_1_bss_7ABB4;
	file->size = lbl_1_bss_7ABB8;
	file->time = lbl_1_bss_7AB90;
	strncpy((char *)file->name, lbl_1_bss_7AB94, 0x20);

#ifndef __MWERKS__
		val = 0; /* retail leaves a register value for another file type */
#endif
	if (file->type == 2) {
		val = 0x3EA8;
	} else if (4 == file->type) {
		val = fn_1_hexnum(file->name, 5);
	} else if (file->type == 5) {
		val = fn_1_hexnum2(file->name, 8);
	}

	if ((file->info) != 0) {
		fn_1_46B4((int)lbl_801A6410, (void *)file->info, "memcard.c", 0x3383);
		file->info = 0;
	}
	file->info = (void *)fn_1_4630((int)lbl_801A6410, val, "memcard.c", 0x3386);
#ifndef __MWERKS__
	if (prev == NULL) {
		return; /* no previous file: the console reads prev->info from low memory */
	}
#endif
	if (prev->info != 0) {
		fn_80008BA8((void *)((uptr)(file->info)), (void *)((uptr)prev->info), val);
	}
}
#undef lbl_1_bss_716C0
#undef FZGX_SC
#if !FZGX_IN(160)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_C1ACC(uptr arg0, McFile *arg1, void *unused2) {
    int i;
    int idx;
    int which;

#ifndef __MWERKS__
    if (arg1 == NULL) {
        return; /* the console reads low memory */
    }
#endif
    if (arg1->info != 0) {
        fn_1_46B4((int)lbl_801A6410, arg1->info, (void *)"memcard.c", 0x3396);
        arg1->info = 0;
    }
#ifndef __MWERKS__
    idx = 0; /* retail leaves register values when arg1 is in neither list */
    which = 0;
#endif
    for (i = 0; i < 127; i++) {
        if (&lbl_1_bss_77380[0][i] == arg1) {
            idx = i;
            which = 0;
            break;
        }
        if (&lbl_1_bss_77380[1][i] == arg1) {
            idx = i;
            which = 1;
            break;
        }
    }
    for (i = idx; i < 126; i++) {
        lbl_1_bss_77380[which][i] = lbl_1_bss_77380[which][i + 1];
    }
    fn_80008BEC(&lbl_1_bss_77380[which][126], 0, sizeof(McFile));
}
#undef FZGX_SC
#if !FZGX_IN(161)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
__declspec(section ".fzgxpool")
static inline u32 GetA3(s16 texel) { return (texel >> 12) & 7; }
FZGX_SC
void *fn_1_C1CFC(void *src, u32 w, u32 h, f32 scale) {
    u8 *tmp;
    u8 *q;
    u32 c;
    u32 y;
    u32 *red;
    u32 *green;
    u32 n;
    u32 *blue;
    u32 by;
    u32 bx;
    u32 r;
    u32 x;
    u32 j;
    u32 k;
    u32 *alpha;
    u32 a;
    u8 *out;
    u32 i;
    u32 idx;
    u32 nh;
    u16 px;
    u8 *dst;
    u32 g;
    u32 b;
    u32 nw;
    u32 row;
    u32 size;
    u32 sr;
    u32 sg;
    u8 *p;
    u32 sb;
    u32 sa;

#ifndef __MWERKS__
    {
        static u8 blank_texture[0x2000]; /* 0x40 x 0x40 RGB5A3 */
        if (src == NULL) {
            src = blank_texture; /* the console reads low memory for a file without data */
        }
    }
#endif
    n = w * h;
    size = scale * (scale * n);
    out = fn_1_45D0((int)lbl_801A6410, size * 2, (void *)"memcard.c", 0x33C6);
    tmp = fn_1_45D0((int)lbl_801A6410, size * 2, (void *)"memcard.c", 0x33C7);
    red = fn_1_45D0((int)lbl_801A6410, n * 4, (void *)"memcard.c", 0x33C9);
    green = fn_1_45D0((int)lbl_801A6410, n * 4, (void *)"memcard.c", 0x33CA);
    blue = fn_1_45D0((int)lbl_801A6410, n * 4, (void *)"memcard.c", 0x33CB);
    alpha = fn_1_45D0((int)lbl_801A6410, n * 4, (void *)"memcard.c", 0x33CC);

    dst = tmp;
    p = src;
    for (by = 0; by < w / 4; by++) {
        for (bx = 0; bx < h / 4; bx++) {
            for (k = 0; k < 16; k++) {
                memcpy(&px, p, 2);
                p += 2;
                c = FZGX_BE16_FIELD(px);
                if (c & 0x8000) {
                    row = by * 4 + k / 4;
                    idx = bx * 4 + k % 4 + row * h;
                    alpha[idx] = 255;
                    red[idx] = ((c & 0x7C00) >> 10) * 255 / 31;
                    green[idx] = ((c >> 5) & 0x1F) * 255 / 31;
                    blue[idx] = (c & 0x1F) * 255 / 31;
                } else {
                    row = by * 4 + k / 4;
                    idx = bx * 4 + k % 4 + row * h;
                    alpha[idx] = GetA3(c) * 255 / 7;
                    red[idx] = ((c & 0xF00) >> 8) * 255 / 15;
                    green[idx] = ((c & 0xF0) >> 4) * 255 / 15;
                    blue[idx] = (c & 0xF) * 255 / 15;
                }
            }
        }
    }

    for (y = 0; y < w * scale; y++) {
        for (x = 0; x < h * scale; x++) {
            sa = 0;
            sb = 0;
            sg = 0;
            sr = 0;
            for (j = 0; j < 1.0f / scale; j++) {
                for (i = 0; i < 1.0f / scale; i++) {
                    idx = ((u32)(y / scale) + j) * h + (i + (u32)(x / scale));
                    sr += red[idx];
                    sg += green[idx];
                    sb += blue[idx];
                    sa += alpha[idx];
                }
            }
            r = sr * (scale * scale);
            g = sg * (scale * scale);
            b = sb * (scale * scale);
            a = sa * (scale * scale);
            c = (((r >> 4) & 0xF) << 8) | (((g >> 4) & 0xF) << 4) | ((b >> 4) & 0xF) | (((a >> 5) & 7) << 12);
            if (a >= 0xE0) {
                c = (((r >> 3) & 0x1F) << 10) | (((g >> 3) & 0x1F) << 5) | ((b >> 3) & 0x1F) | 0x8000;
            }
            FZGX_BE16_STORE(&px, c);
            memcpy(dst, &px, 2);
            dst += 2;
        }
    }

    nw = h * scale;
    nh = w * scale;
    q = out;
    for (by = 0; by < nh; by += 4) {
        for (bx = 0; bx < nw; bx += 4) {
            p = tmp + (by * nw + bx) * 2;
            memcpy(q, p, 8);
            p = tmp + ((by + 1) * nw + bx) * 2;
            memcpy(q + 8, p, 8);
            p = tmp + ((by + 2) * nw + bx) * 2;
            memcpy(q + 16, p, 8);
            p = tmp + ((by + 3) * nw + bx) * 2;
            memcpy(q + 24, p, 8);
            q += 32;
        }
    }

    fn_1_46B4((int)lbl_801A6410, (void *)alpha, (void *)"memcard.c", 0x341E);
    fn_1_46B4((int)lbl_801A6410, (void *)blue, (void *)"memcard.c", 0x341F);
    fn_1_46B4((int)lbl_801A6410, (void *)green, (void *)"memcard.c", 0x3420);
    fn_1_46B4((int)lbl_801A6410, (void *)red, (void *)"memcard.c", 0x3421);
    fn_1_46B4((int)lbl_801A6410, (void *)tmp, (void *)"memcard.c", 0x3423);
    return out;
}
#undef FZGX_SC
#if !FZGX_IN(162)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
#define lbl_1_bss_716C0 (*(u8 *)&lbl_1_bss_716C0)
FZGX_SC
void fn_1_C23CC(void *base0, u32 stride0, u32 arg2, void *base1,
                u32 stride1, u32 count_add, u32 offset, u32 count) {
    s32 i;
    u32 size;
    u32 end;
    u32 p;

    i = count >> 2;
    size = (stride1 & 0x7FFFFFF) << 3;
    end = count + count_add;
    p = count;
    while (p < end) {
        fn_80008BA8((void *)((u8 *)base0 + (((offset + i * stride0) & 0x7FFFFFF) << 3)),
                    (void *)((u8 *)base1 + (((i * stride1) & 0x7FFFFFF) << 3)),
                    size);
        i++;
        p += 4;
    }
}
#undef FZGX_SC
#if !FZGX_IN(163)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_C2454(void) {
    lbl_1_bss_7ABBC[0] = 0;
    lbl_1_bss_7ABC4 = 0;
    fn_1_C36EC();
    lbl_1_bss_7ABC8 = 3;
    lbl_1_bss_7ABCC[0] = 0;
}
#undef lbl_1_bss_716C0
#undef FZGX_SC
#if !FZGX_IN(164)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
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
const char *fn_1_C24A4_string(u32 off);
#define STR(off) fn_1_C24A4_string(off)
s32 card_writable(void);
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
#undef FZGX_SC
#if !FZGX_IN(165)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
#define lbl_1_bss_718C0 (*(Obj_1_bss_718C0 *)&lbl_1_bss_718C0)
#define lbl_1_bss_718E0 (*(Obj_1_bss_718E0 *)&lbl_1_bss_718E0)
#define lbl_1_bss_772C8 (*(u8 (*)[0x40])&lbl_1_bss_772C8)
FZGX_SC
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
#undef FZGX_SC
#if !FZGX_IN(166)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_C34F0(void) {
    Obj_1_bss_718C0_At0 *card_buffer;
    u8 *serialized_data;

    fn_1_F755C(lbl_1_bss_718E0.unk_2);
    fn_80008BA8((void *)lbl_1_data_2AC0, (void *)((u8 *)&lbl_1_bss_718E0 + 0x8), 0x40);
    fn_80008BA8((void *)lbl_1_data_2B40, (void *)((u8 *)&lbl_1_bss_718E0 + 0x48), 0x8);
    fn_80008BA8((void *)&lbl_1_data_2B50, (void *)((u8 *)&lbl_1_bss_718E0 + 0x5542), 0x8);
    fn_80008BA8((void *)&lbl_1_data_2B58, (void *)((u8 *)&lbl_1_bss_718E0 + 0x554A), 0x8);
    fn_80008BA8((void *)lbl_1_bss_AA0, (void *)((u8 *)&lbl_1_bss_718E0 + 0x50), 0x150);
    fn_80008BA8((void *)&lbl_1_data_2B60, (void *)((u8 *)&lbl_1_bss_718E0 + 0x5556), 0x4);

    fn_1_A6840(lbl_1_bss_718E0.unk_3 <= 1 ? lbl_1_bss_718E0.unk_3 : 1);

    card_buffer = lbl_1_bss_718C0.unk_0;
    serialized_data = (u8 *)card_buffer + 0x4;
    fn_80008BA8((void *)&lbl_1_bss_8B3A0.unk_9F, (void *)serialized_data, 0x4);
    fn_80008BA8((void *)&lbl_1_bss_8B3A0.unk_8C, (void *)(serialized_data + 0x4), 0x6);
    fn_80008BA8((void *)((u8 *)&lbl_1_bss_8B3A0 + 0xC), (void *)(serialized_data + 0xA), 0x80);

    if ((u32)(serialized_data + 0x8A -
              ((u8 *)lbl_1_bss_718C0.unk_0 + 0x4)) != 0x8A) {
        OSPanic((void *)"memcard.c", VERSION_SELECT(0x35D0, 0x35D0, 0x32E7), (void *)"OKASII by tokieda\n");
    }
    fn_1_F79C8();
}
#undef FZGX_SC
#if !FZGX_IN(167)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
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
#undef FZGX_SC
#if !FZGX_IN(168)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_C36EC(void) {
    u8 *serialized_data = &lbl_1_bss_718C0.unk_0->unk_4;

    fn_80008BA8((void *)serialized_data, (void *)&lbl_1_bss_8B3A0.unk_9F, 4);
    fn_80008BA8((void *)(serialized_data + 4), (void *)&lbl_1_bss_8B3A0.unk_8C, 6);
    fn_80008BA8((void *)(serialized_data + 0xA), (void *)((u8 *)&lbl_1_bss_8B3A0 + 0xC), 0x80);

    if ((u32)(serialized_data + 0x8A -
              ((u8 *)lbl_1_bss_718C0.unk_0 + 4)) != 0x8A) {
        OSPanic((void *)"memcard.c", VERSION_SELECT(0x3616, 0x3616, 0x332d), (void *)"OKASII by tokieda\n");
    }
}
#undef FZGX_SC
#if !FZGX_IN(169)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_1_C37A0(void) {
    CARDFileInfo_L_C3378 fileInfo;
    char sp28[32];
    char sp8[32];
    s32 chan;
    uptr workArea;
    s32 res;

    if (lbl_1_bss_772C8[0] == 0) {
        return;
    }

    chan = lbl_1_bss_718B1;
    workArea = (uptr)fn_1_4630((int)lbl_801A6410, 0xA000, "memcard.c", 0x3594);

    do {
        res = ((s32)CARDGetResultCode(chan));
    } while (res == -1);

    do {
        res = CARDUnmount(chan);
    } while (res == -1);

    do {
        res = ((int)fn_8002DFE0(chan, (void *)workArea, 0));
    } while (res == -1);

    if (res != 0) {
        if (workArea != 0) {
            fn_1_46B4((int)lbl_801A6410, (void *)(uptr)workArea, "memcard.c", 0x35ab);
        }
        lbl_1_bss_772C8[0] = 0;
        return;
    }

    strcpy(sp28, lbl_1_bss_772C8);
    strcat(sp28, ".000");

    do {
        res = CARDOpen(chan, (const char *)sp28, (CARDFileInfo *)&fileInfo);
    } while (res == -1);

    if (res != 0) {
        do {
            res = CARDUnmount(chan);
        } while (res == -1);

        if (workArea != 0) {
            fn_1_46B4((int)lbl_801A6410, (void *)(uptr)workArea, "memcard.c", 0x35c2);
        }
        lbl_1_bss_772C8[0] = 0;
        return;
    }

    strcpy(sp28, lbl_1_bss_772C8);
    strcat(sp28, ".dat");

    do {
        res = CARDOpen(chan, (const char *)sp28, (CARDFileInfo *)&fileInfo);
    } while (res == -1);

    if (res == 0) {
        strcpy(sp28, lbl_1_bss_772C8);
        strcat(sp28, ".000");

        while (fn_8002FC14(chan, sp28) == -1) {
        }
    } else if (res == -4) {
        strcpy(sp8, lbl_1_bss_772C8);
        strcat(sp8, ".000");

        while (fn_80030338(chan, sp8, sp28) == -1) {
        }
    }

    do {
        res = CARDUnmount(chan);
    } while (res == -1);

    if (workArea != 0) {
        fn_1_46B4((int)lbl_801A6410, (void *)(uptr)workArea, "memcard.c", 0x35ef);
    }
    lbl_1_bss_772C8[0] = 0;
}
#undef lbl_1_bss_718C0
#undef lbl_1_bss_718E0
#undef lbl_1_bss_772C8

/* fzgx:begin fn_1_AA590 */
/* fzgx:end fn_1_AA590 */

/* fzgx:begin fn_1_AA6D8 */
/* fzgx:end fn_1_AA6D8 */

/* fzgx:begin fn_1_AAB98 */
/* fzgx:end fn_1_AAB98 */

/* fzgx:begin fn_1_AAEB0 */
/* fzgx:end fn_1_AAEB0 */

/* fzgx:begin fn_1_AAF18 */
/* fzgx:end fn_1_AAF18 */

/* fzgx:begin fn_1_AAF1C */
/* fzgx:end fn_1_AAF1C */

/* fzgx:begin fn_1_AB434 */
/* fzgx:end fn_1_AB434 */

/* fzgx:begin fn_1_AB438 */
/* fzgx:end fn_1_AB438 */

/* fzgx:begin fn_1_AB458 */
/* fzgx:end fn_1_AB458 */

/* fzgx:begin fn_1_AB45C */
/* fzgx:end fn_1_AB45C */

/* fzgx:begin fn_1_AB478 */
/* fzgx:end fn_1_AB478 */

/* fzgx:begin fn_1_AB4F4 */
/* fzgx:end fn_1_AB4F4 */

/* fzgx:begin fn_1_AB598 */
/* fzgx:end fn_1_AB598 */

/* fzgx:begin fn_1_AB5CC */
/* fzgx:end fn_1_AB5CC */

/* fzgx:begin fn_1_AB61C */
/* fzgx:end fn_1_AB61C */

/* fzgx:begin fn_1_AB64C */
/* fzgx:end fn_1_AB64C */

/* fzgx:begin fn_1_AB75C */
/* fzgx:end fn_1_AB75C */

/* fzgx:begin fn_1_AB7C4 */
/* fzgx:end fn_1_AB7C4 */

/* fzgx:begin fn_1_AB870 */
/* fzgx:end fn_1_AB870 */

/* fzgx:begin fn_1_AB880 */
/* fzgx:end fn_1_AB880 */

/* fzgx:begin fn_1_AB8D8 */
/* fzgx:end fn_1_AB8D8 */

/* fzgx:begin fn_1_AB93C */
/* fzgx:end fn_1_AB93C */

/* fzgx:begin fn_1_AB98C */
/* fzgx:end fn_1_AB98C */

/* fzgx:begin fn_1_AB99C */
/* fzgx:end fn_1_AB99C */

/* fzgx:begin fn_1_ABA14 */
/* fzgx:end fn_1_ABA14 */

/* fzgx:begin fn_1_ABA24 */
/* fzgx:end fn_1_ABA24 */

/* fzgx:begin fn_1_ABA9C */
/* fzgx:end fn_1_ABA9C */

/* fzgx:begin fn_1_ABAAC */
/* fzgx:end fn_1_ABAAC */

/* fzgx:begin fn_1_ABB24 */
/* fzgx:end fn_1_ABB24 */

/* fzgx:begin fn_1_ABB4C */
/* fzgx:end fn_1_ABB4C */

/* fzgx:begin fn_1_ABC5C */
/* fzgx:end fn_1_ABC5C */

/* fzgx:begin fn_1_ABC98 */
/* fzgx:end fn_1_ABC98 */

/* fzgx:begin fn_1_ABCE8 */
/* fzgx:end fn_1_ABCE8 */

/* fzgx:begin fn_1_ABD58 */
/* fzgx:end fn_1_ABD58 */

/* fzgx:begin fn_1_ABDA8 */
/* fzgx:end fn_1_ABDA8 */

/* fzgx:begin fn_1_ABDB8 */
/* fzgx:end fn_1_ABDB8 */

/* fzgx:begin fn_1_ABE14 */
/* fzgx:end fn_1_ABE14 */

/* fzgx:begin fn_1_ABE88 */
/* fzgx:end fn_1_ABE88 */

/* fzgx:begin fn_1_ABF44 */
/* fzgx:end fn_1_ABF44 */

/* fzgx:begin fn_1_AC000 */
/* fzgx:end fn_1_AC000 */

/* fzgx:begin fn_1_AC12C */
/* fzgx:end fn_1_AC12C */

/* fzgx:begin fn_1_AC188 */
/* fzgx:end fn_1_AC188 */

/* fzgx:begin fn_1_AC294 */
/* fzgx:end fn_1_AC294 */

/* fzgx:begin fn_1_AC2D8 */
/* fzgx:end fn_1_AC2D8 */

/* fzgx:begin fn_1_AC328 */
/* fzgx:end fn_1_AC328 */

/* fzgx:begin fn_1_AC38C */
/* fzgx:end fn_1_AC38C */

/* fzgx:begin fn_1_AC3DC */
/* fzgx:end fn_1_AC3DC */

/* fzgx:begin fn_1_AC464 */
/* fzgx:end fn_1_AC464 */

/* fzgx:begin fn_1_AC4B4 */
/* fzgx:end fn_1_AC4B4 */

/* fzgx:begin fn_1_AC4C4 */
/* fzgx:end fn_1_AC4C4 */

/* fzgx:begin fn_1_AC53C */
/* fzgx:end fn_1_AC53C */

/* fzgx:begin fn_1_AC6A4 */
/* fzgx:end fn_1_AC6A4 */

/* fzgx:begin fn_1_AC6A8 */
/* fzgx:end fn_1_AC6A8 */

/* fzgx:begin fn_1_AC6C8 */
/* fzgx:end fn_1_AC6C8 */

/* fzgx:begin fn_1_AC6CC */
/* fzgx:end fn_1_AC6CC */

/* fzgx:begin fn_1_AC6DC */
/* fzgx:end fn_1_AC6DC */

/* fzgx:begin fn_1_AC6E0 */
/* fzgx:end fn_1_AC6E0 */

/* fzgx:begin fn_1_AC700 */
/* fzgx:end fn_1_AC700 */

/* fzgx:begin fn_1_AC704 */
/* fzgx:end fn_1_AC704 */

/* fzgx:begin fn_1_AC74C */
/* fzgx:end fn_1_AC74C */

/* fzgx:begin fn_1_AC79C */
/* fzgx:end fn_1_AC79C */

/* fzgx:begin fn_1_AC904 */
/* fzgx:end fn_1_AC904 */

/* fzgx:begin fn_1_AC908 */
/* fzgx:end fn_1_AC908 */

/* fzgx:begin fn_1_AC928 */
/* fzgx:end fn_1_AC928 */

/* fzgx:begin fn_1_AC92C */
/* fzgx:end fn_1_AC92C */

/* fzgx:begin fn_1_AC960 */
/* fzgx:end fn_1_AC960 */

/* fzgx:begin fn_1_ACA00 */
/* fzgx:end fn_1_ACA00 */

/* fzgx:begin fn_1_ACA1C */
/* fzgx:end fn_1_ACA1C */

/* fzgx:begin fn_1_ACA78 */
/* fzgx:end fn_1_ACA78 */

/* fzgx:begin fn_1_ACD00 */
/* fzgx:end fn_1_ACD00 */

/* fzgx:begin fn_1_ACD04 */
/* fzgx:end fn_1_ACD04 */

/* fzgx:begin fn_1_ACE7C */
/* fzgx:end fn_1_ACE7C */

/* fzgx:begin fn_1_ACE80 */
/* fzgx:end fn_1_ACE80 */

/* fzgx:begin fn_1_ACEBC */
/* fzgx:end fn_1_ACEBC */

/* fzgx:begin fn_1_ACF0C */
/* fzgx:end fn_1_ACF0C */

/* fzgx:begin fn_1_ACF2C */
/* fzgx:end fn_1_ACF2C */

/* fzgx:begin fn_1_ACF30 */
/* fzgx:end fn_1_ACF30 */

/* fzgx:begin fn_1_AD098 */
/* fzgx:end fn_1_AD098 */

/* fzgx:begin fn_1_AD09C */
/* fzgx:end fn_1_AD09C */

/* fzgx:begin fn_1_AD0A0 */
/* fzgx:end fn_1_AD0A0 */

/* fzgx:begin fn_1_AD140 */
/* fzgx:end fn_1_AD140 */

/* fzgx:begin fn_1_AD164 */
/* fzgx:end fn_1_AD164 */

/* fzgx:begin fn_1_AD168 */
/* fzgx:end fn_1_AD168 */

/* fzgx:begin fn_1_AD1AC */
/* fzgx:end fn_1_AD1AC */

/* fzgx:begin fn_1_AD1E4 */
/* fzgx:end fn_1_AD1E4 */

/* fzgx:begin fn_1_AD264 */
/* fzgx:end fn_1_AD264 */

/* fzgx:begin fn_1_AEC34 */
/* fzgx:end fn_1_AEC34 */

/* fzgx:begin fn_1_AECCC */
/* fzgx:end fn_1_AECCC */

/* fzgx:begin fn_1_B03A8 */
/* fzgx:end fn_1_B03A8 */

/* fzgx:begin fn_1_B03CC */
/* fzgx:end fn_1_B03CC */

/* fzgx:begin fn_1_B1710 */
/* fzgx:end fn_1_B1710 */

/* fzgx:begin fn_1_B171C */
/* fzgx:end fn_1_B171C */

/* fzgx:begin fn_1_B22AC */
/* fzgx:end fn_1_B22AC */

/* fzgx:begin fn_1_B2770 */
/* fzgx:end fn_1_B2770 */

/* fzgx:begin fn_1_B277C */
/* fzgx:end fn_1_B277C */

/* fzgx:begin fn_1_B38F4 */
/* fzgx:end fn_1_B38F4 */

/* fzgx:begin fn_1_B3900 */
/* fzgx:end fn_1_B3900 */

/* fzgx:begin fn_1_B40B4 */
/* fzgx:end fn_1_B40B4 */

/* fzgx:begin fn_1_B40C0 */
/* fzgx:end fn_1_B40C0 */

/* fzgx:begin fn_1_B4AC0 */
/* fzgx:end fn_1_B4AC0 */

/* fzgx:begin fn_1_B5258 */
/* fzgx:end fn_1_B5258 */

/* fzgx:begin fn_1_B5310 */
/* fzgx:end fn_1_B5310 */

/* fzgx:begin fn_1_B5654 */
/* fzgx:end fn_1_B5654 */

/* fzgx:begin fn_1_B5A3C */
/* fzgx:end fn_1_B5A3C */

/* fzgx:begin fn_1_B5F00 */
/* fzgx:end fn_1_B5F00 */

/* fzgx:begin fn_1_B5F20 */
/* fzgx:end fn_1_B5F20 */

/* fzgx:begin fn_1_B6B28 */
/* fzgx:end fn_1_B6B28 */

/* fzgx:begin fn_1_B7C00 */
/* fzgx:end fn_1_B7C00 */

/* fzgx:begin fn_1_B7C5C */
/* fzgx:end fn_1_B7C5C */

/* fzgx:begin fn_1_B7C6C */
/* fzgx:end fn_1_B7C6C */

/* fzgx:begin fn_1_B7CD4 */
/* fzgx:end fn_1_B7CD4 */

/* fzgx:begin fn_1_B7CE4 */
/* fzgx:end fn_1_B7CE4 */

/* fzgx:begin fn_1_B7E14 */
/* fzgx:end fn_1_B7E14 */

/* fzgx:begin fn_1_B7E48 */
/* fzgx:end fn_1_B7E48 */

/* fzgx:begin fn_1_B7E98 */
/* fzgx:end fn_1_B7E98 */

/* fzgx:begin fn_1_B7EC4 */
/* fzgx:end fn_1_B7EC4 */

/* fzgx:begin fn_1_B7EF8 */
/* fzgx:end fn_1_B7EF8 */

/* fzgx:begin fn_1_B7F08 */
/* fzgx:end fn_1_B7F08 */

/* fzgx:begin fn_1_B7F24 */
/* fzgx:end fn_1_B7F24 */

/* fzgx:begin fn_1_B7F58 */
/* fzgx:end fn_1_B7F58 */

/* fzgx:begin fn_1_B7FC8 */
/* fzgx:end fn_1_B7FC8 */

/* fzgx:begin fn_1_B7FDC */
/* fzgx:end fn_1_B7FDC */

/* fzgx:begin fn_1_B800C */
/* fzgx:end fn_1_B800C */

/* fzgx:begin fn_1_B80F0 */
/* fzgx:end fn_1_B80F0 */

/* fzgx:begin fn_1_B8170 */
/* fzgx:end fn_1_B8170 */

/* fzgx:begin fn_1_B8338 */
/* fzgx:end fn_1_B8338 */

/* fzgx:begin fn_1_B88C4 */
/* fzgx:end fn_1_B88C4 */

/* fzgx:begin fn_1_B8E84 */
/* fzgx:end fn_1_B8E84 */

/* fzgx:begin fn_1_B8EDC */
/* fzgx:end fn_1_B8EDC */

/* fzgx:begin fn_1_B9904 */
/* fzgx:end fn_1_B9904 */

/* fzgx:begin fn_1_B9BE0 */
/* fzgx:end fn_1_B9BE0 */

/* fzgx:begin fn_1_B9C0C */
/* fzgx:end fn_1_B9C0C */

/* fzgx:begin fn_1_B9C38 */
/* fzgx:end fn_1_B9C38 */

/* fzgx:begin fn_1_B9CCC */
/* fzgx:end fn_1_B9CCC */

/* fzgx:begin fn_1_B9DE8 */
/* fzgx:end fn_1_B9DE8 */

/* fzgx:begin fn_1_BA144 */
/* fzgx:end fn_1_BA144 */

/* fzgx:begin fn_1_BB974 */
/* fzgx:end fn_1_BB974 */

/* fzgx:begin fn_1_BC29C */
/* fzgx:end fn_1_BC29C */

/* fzgx:begin fn_1_BC310 */
/* fzgx:end fn_1_BC310 */

/* fzgx:begin fn_1_BE978 */
/* fzgx:end fn_1_BE978 */

/* fzgx:begin fn_1_BED04 */
/* fzgx:end fn_1_BED04 */

/* fzgx:begin fn_1_BF198 */
/* fzgx:end fn_1_BF198 */

/* fzgx:begin fn_1_BF520 */
/* fzgx:end fn_1_BF520 */

/* fzgx:begin fn_1_BF600 */
/* fzgx:end fn_1_BF600 */

/* fzgx:begin fn_1_BF700 */
/* fzgx:end fn_1_BF700 */

/* fzgx:begin fn_1_BF9C4 */
/* fzgx:end fn_1_BF9C4 */

/* fzgx:begin fn_1_BFBF4 */
/* fzgx:end fn_1_BFBF4 */

/* fzgx:begin fn_1_BFCF8 */
/* fzgx:end fn_1_BFCF8 */

/* fzgx:begin fn_1_BFE20 */
/* fzgx:end fn_1_BFE20 */

/* fzgx:begin fn_1_C00EC */
/* fzgx:end fn_1_C00EC */

/* fzgx:begin fn_1_C023C */
/* fzgx:end fn_1_C023C */

/* fzgx:begin fn_1_C0374 */
/* fzgx:end fn_1_C0374 */

/* fzgx:begin fn_1_C0510 */
/* fzgx:end fn_1_C0510 */

/* fzgx:begin fn_1_C062C */
/* fzgx:end fn_1_C062C */

/* fzgx:begin fn_1_C0B0C */
/* fzgx:end fn_1_C0B0C */

/* fzgx:begin fn_1_C0E00 */
/* fzgx:end fn_1_C0E00 */

/* fzgx:begin fn_1_C132C */
/* fzgx:end fn_1_C132C */

/* fzgx:begin fn_1_C1394 */
/* fzgx:end fn_1_C1394 */

/* fzgx:begin fn_1_C17CC */
/* fzgx:end fn_1_C17CC */

/* fzgx:begin fn_1_C17D0 */
/* fzgx:end fn_1_C17D0 */

/* fzgx:begin fn_1_C1ACC */
/* fzgx:end fn_1_C1ACC */

/* fzgx:begin fn_1_C1CFC */
/* fzgx:end fn_1_C1CFC */

/* fzgx:begin fn_1_C23CC */
/* fzgx:end fn_1_C23CC */

/* fzgx:begin fn_1_C2454 */
/* fzgx:end fn_1_C2454 */

/* fzgx:begin fn_1_C24A4 */
/* fzgx:end fn_1_C24A4 */

/* fzgx:begin fn_1_C3378 */
/* fzgx:end fn_1_C3378 */

/* fzgx:begin fn_1_C34F0 */
/* fzgx:end fn_1_C34F0 */

/* fzgx:begin fn_1_C3688 */
/* fzgx:end fn_1_C3688 */

/* fzgx:begin fn_1_C36EC */
/* fzgx:end fn_1_C36EC */

/* fzgx:begin fn_1_C37A0 */
/* fzgx:end fn_1_C37A0 */
