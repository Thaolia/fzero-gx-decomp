/* PAL fragment (M-160, pal_split): the PAL-only .rodata run 0x4138..0x43F0 of main_rel, PAL retail bytes as typed C (f32 / f64 /
   u32 words by their dtk class, strings, pointer tables with the retail relocation targets), so the host reads the retail values; data scaffold,
   not game code. Placed by `pal_split` (explicit PAL addresses): no USA counterpart. Objects another source already defines for the host are
   MWCC only. */
#include "types.h"

typedef struct { u8 *m0[10]; } PalRo_lbl_1_rodata_3E48;
#ifdef __MWERKS__
typedef char PalRo_lbl_1_rodata_3E48_size[(sizeof(PalRo_lbl_1_rodata_3E48) == 40) ? 1 : -1];
#endif
typedef struct { u8 *m0[4]; u32 m1[59]; } PalRo_lbl_1_rodata_3E70;
#ifdef __MWERKS__
typedef char PalRo_lbl_1_rodata_3E70_size[(sizeof(PalRo_lbl_1_rodata_3E70) == 252) ? 1 : -1];
#endif
typedef struct { f32 m0[4]; f64 m1; u8 m2[4]; f32 m3; u8 m4[4]; f32 m5[3]; } PalRo_lbl_1_rodata_3F70;
#ifdef __MWERKS__
typedef char PalRo_lbl_1_rodata_3F70_size[(sizeof(PalRo_lbl_1_rodata_3F70) == 48) ? 1 : -1];
#endif
typedef struct { u32 m0[20]; f64 m1; u32 m2[4]; f64 m3; } PalRo_lbl_1_rodata_3FA0;
#ifdef __MWERKS__
typedef char PalRo_lbl_1_rodata_3FA0_size[(sizeof(PalRo_lbl_1_rodata_3FA0) == 112) ? 1 : -1];
#endif
typedef struct { f32 m0[4]; u8 m1[4]; f32 m2[55]; } PalRo_lbl_1_rodata_4010;
#ifdef __MWERKS__
typedef char PalRo_lbl_1_rodata_4010_size[(sizeof(PalRo_lbl_1_rodata_4010) == 240) ? 1 : -1];
#endif

extern char lbl_1_data_27750[];
extern char lbl_1_data_27754[];
extern char lbl_1_data_2775C[];
extern char lbl_1_data_27764[];
extern char lbl_1_data_2776C[];
extern char lbl_1_data_27774[];
extern char lbl_1_data_2777C[];
extern char lbl_1_data_27784[];
extern const PalRo_lbl_1_rodata_3E48 lbl_1_rodata_3E48;
extern const PalRo_lbl_1_rodata_3E70 lbl_1_rodata_3E70;
extern const f32 lbl_1_rodata_3F6C;
extern const PalRo_lbl_1_rodata_3F70 lbl_1_rodata_3F70;
extern const PalRo_lbl_1_rodata_3FA0 lbl_1_rodata_3FA0;
extern const PalRo_lbl_1_rodata_4010 lbl_1_rodata_4010;

#pragma explicit_zero_data on
__declspec(section ".rodata") const PalRo_lbl_1_rodata_3E48 lbl_1_rodata_3E48 __attribute__((aligned(8))) = {
    {(u8 *)&lbl_1_data_27750, (u8 *)&lbl_1_data_27750, (u8 *)&lbl_1_data_27754, (u8 *)&lbl_1_data_2775C, (u8 *)&lbl_1_data_27764, (u8 *)&lbl_1_data_27750, (u8 *)&lbl_1_data_2776C, (u8 *)&lbl_1_data_27754, (u8 *)&lbl_1_data_2775C, (u8 *)&lbl_1_data_27764}
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const PalRo_lbl_1_rodata_3E70 lbl_1_rodata_3E70 __attribute__((aligned(8))) = {
    {(u8 *)&lbl_1_data_27750, (u8 *)&lbl_1_data_27774, (u8 *)&lbl_1_data_2777C, (u8 *)&lbl_1_data_27784},
    {0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U}
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const f32 lbl_1_rodata_3F6C __attribute__((aligned(4))) = 0.0f;
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const PalRo_lbl_1_rodata_3F70 lbl_1_rodata_3F70 __attribute__((aligned(8))) = {
    {1.0f, 100.0f, 180.0f, 32767.0f},
    4503601774854144.0,
    {0xFF, 0xFF, 0xFF, 0xFF},
    -1.0f,
    {0xFF, 0xFF, 0xFF, 0xFF},
    {55.0f, 30.0f, 1000.0f}
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const PalRo_lbl_1_rodata_3FA0 lbl_1_rodata_3FA0 __attribute__((aligned(8))) = {
    {0x404040FFU, 0x00000000U, 0x00000000U, 0x00000000U, 0x3B963DC5U, 0xBD6DD053U, 0xBD953A3FU, 0x3B963DC5U, 0xBD6DD053U, 0x3CF0307FU, 0xBB963DC5U, 0xBD6DD053U, 0xBD953A3FU, 0xBB963DC5U, 0xBD6DD053U, 0x3CF0307FU, 0x43360B61U, 0x3E4F5C29U, 0x3D851EB8U, 0x3DAE147BU},
    0.050000000000000003,
    {0x3D4CCCCDU, 0x3BA3D70AU, 0xBC8F5C29U, 0x477FFF00U},
    4503599627370496.0
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const PalRo_lbl_1_rodata_4010 lbl_1_rodata_4010 __attribute__((aligned(8))) = {
    {50.0f, -1.0f, 3.00588989f, 0.0f},
    {0x00, 0x20, 0x40, 0x80},
    {0.5f, 0.0f, 0.0f, -0.0850000009f, 0.0f, -0.0850000009f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.25f, 0.150000006f, 65536.0f, 0.0f, 0.0f, 0.0f, 320.0f, 420.0f, 315.0f, 5.0f, 435.0f, 4.0f, 15.0f, 450.0f, 3.0f, 80.0f, 175.0f, 195.0f, 20.0f, 215.0f, 330.0f, 355.0f, 375.0f, 390.0f, 395.0f, 482.0f, 500.0f, 18.0f, 520.0f, 2.5f, 0.400000006f, 1.39999998f, 0.0f}
};
#pragma explicit_zero_data reset

/* pal2c:host-text begin */
#ifndef __MWERKS__
/* PAL text (retail bytes) that no PAL source defines for the host and the pointer tables above name: host only, MWCC links the retail object. */
char lbl_1_data_27750[4] __attribute__((aligned(8))) = {0};
char lbl_1_data_27754[6] __attribute__((aligned(4))) = "_1000\000";
char lbl_1_data_2775C[5] __attribute__((aligned(4))) = "_500\000";
char lbl_1_data_27764[5] __attribute__((aligned(4))) = "_100\000";
char lbl_1_data_2776C[6] __attribute__((aligned(4))) = "_3000\000";
char lbl_1_data_27774[5] __attribute__((aligned(4))) = "_cv1\000";
char lbl_1_data_2777C[5] __attribute__((aligned(4))) = "_cv2\000";
char lbl_1_data_27784[5] __attribute__((aligned(4))) = "_cv3\000";
#endif
/* pal2c:host-text end */
