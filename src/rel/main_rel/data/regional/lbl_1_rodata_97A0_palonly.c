/* PAL fragment (M-160, pal_split): the PAL-only .rodata run 0x97A0..0x9BD8 of main_rel, PAL retail bytes as typed C (f32 / f64 /
   u32 words by their dtk class, strings, pointer tables with the retail relocation targets), so the host reads the retail values; data scaffold,
   not game code. Placed by `pal_split` (explicit PAL addresses): no USA counterpart. Objects another source already defines for the host are
   MWCC only. */
#include "types.h"
#include "fzgx_endian.h"

typedef struct { f32 m0[2]; u32 m1[10]; u8 m2[4]; f32 m3[2]; } PalRo_lbl_1_rodata_93F0;
#ifdef __MWERKS__
typedef char PalRo_lbl_1_rodata_93F0_size[(sizeof(PalRo_lbl_1_rodata_93F0) == 60) ? 1 : -1];
#endif
typedef struct { f64 m0; u32 m1[4]; f64 m2[2]; u8 m3[16]; u32 m4[10]; f64 m5[2]; u32 m6[2]; f64 m7; u8 m8[20]; u32 m9[10]; u8 m10[8]; u32 m11; f64 m12[5]; u32 m13[3]; u8 m14[8]; u32 m15[4]; u8 m16[16]; u32 m17; f64 m18; u32 m19[11]; u8 m20[8]; u32 m21[5]; u8 m22[4]; u8 *m23[8]; u32 m24[11]; u8 m25[20]; u32 m26; u8 m27[16]; u32 m28; u8 m29[12]; u32 m30; u8 m31[20]; u32 m32; u8 m33[16]; u32 m34; u8 m35[4]; u32 m36[8]; u8 m37[4]; u32 m38[10]; } PalRo_lbl_1_rodata_9480;
#ifdef __MWERKS__
typedef char PalRo_lbl_1_rodata_9480_size[(sizeof(PalRo_lbl_1_rodata_9480) == 640) ? 1 : -1];
#endif
typedef struct { f32 m0; u32 m1[8]; f32 m2[4]; u8 m3[4]; f32 m4[3]; u8 m5[4]; f32 m6; u8 *m7[30]; f32 m8[14]; u32 m9[2]; f32 m10[4]; } PalRo_lbl_1_rodata_970C;
#ifdef __MWERKS__
typedef char PalRo_lbl_1_rodata_970C_size[(sizeof(PalRo_lbl_1_rodata_970C) == 276) ? 1 : -1];
#endif

extern char lbl_1_data_4C370[];
extern char lbl_1_data_4C384[];
extern char lbl_1_data_4C398[];
extern char lbl_1_data_4C3AC[];
extern char lbl_1_data_4C3C0[];
extern char lbl_1_data_4C3D4[];
extern char lbl_1_data_4C3E8[];
extern char lbl_1_data_4C3FC[];
extern char lbl_1_data_4C488[];
extern char lbl_1_data_4C498[];
extern char lbl_1_data_4C4A8[];
extern char lbl_1_data_4C4B4[];
extern char lbl_1_data_4C4C0[];
extern char lbl_1_data_4C4CC[];
extern char lbl_1_data_4C4D4[];
extern char lbl_1_data_4C4E4[];
extern char lbl_1_data_4C4F4[];
extern char lbl_1_data_4C500[];
extern char lbl_1_data_4C50C[];
extern char lbl_1_data_4C518[];
extern char lbl_1_data_4C520[];
extern char lbl_1_data_4C530[];
extern char lbl_1_data_4C538[];
extern char lbl_1_data_4C544[];
extern char lbl_1_data_4C550[];
extern char lbl_1_data_4C558[];
extern char lbl_1_data_4C560[];
extern char lbl_1_data_4C570[];
extern char lbl_1_data_4C578[];
extern char lbl_1_data_4C584[];
extern char lbl_1_data_4C58C[];
extern char lbl_1_data_4C594[];
extern char lbl_1_data_4C59C[];
extern char lbl_1_data_4C5B8[];
extern char lbl_1_data_4C5D8[];
extern char lbl_1_data_4C5FC[];
extern char lbl_1_data_4C61C[];
extern char lbl_1_data_4C63C[];
extern const f64 lbl_1_rodata_93E8;
extern const PalRo_lbl_1_rodata_93F0 lbl_1_rodata_93F0;
extern const f32 lbl_1_rodata_942C[16];
extern const f32 lbl_1_rodata_946C[2];
extern const f32 lbl_1_rodata_9474;
extern const f32 lbl_1_rodata_9478;
extern const PalRo_lbl_1_rodata_9480 lbl_1_rodata_9480;
extern const f32 lbl_1_rodata_9700[3];
extern const PalRo_lbl_1_rodata_970C lbl_1_rodata_970C;

#pragma explicit_zero_data on
__declspec(section ".rodata") const f64 lbl_1_rodata_93E8 __attribute__((aligned(8))) = 4503601774854144.0;
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const PalRo_lbl_1_rodata_93F0 lbl_1_rodata_93F0 __attribute__((aligned(8))) = {
    {596.0f, 528.0f},
    {0x0000001AU, 0x00000023U, 0x0000009CU, 0x000000A5U, 0x00000018U, 0x00000021U, 0x00000085U, 0x0000008EU, 0x000000F2U, 0x000000FBU},
    {0xC0, 0xC0, 0xC0, 0x00},
    {-4.0f, 40.0f}
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const f32 lbl_1_rodata_942C[16] __attribute__((aligned(4))) = {
    480.0f, 640.0f, 90000.0f, 0.300000012f,
    0.699999988f, -1.0f, 208.0f, -1000.0f,
    -50.0f, 1.0f, 10.0f, 140.0f,
    224.0f, 254.0f, 256.0f, -6.0f
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const f32 lbl_1_rodata_946C[2] __attribute__((aligned(4))) = {
    5.0f, 4.0f
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const f32 lbl_1_rodata_9474 __attribute__((aligned(4))) = 12.0f;
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const f32 lbl_1_rodata_9478 __attribute__((aligned(8))) = 15.0f;
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const PalRo_lbl_1_rodata_9480 lbl_1_rodata_9480 __attribute__((aligned(8))) = {
    4503599627370496.0,
    {FZGX_BE32_WORD(0x4E4F204EU), FZGX_BE32_WORD(0x414D4500U), FZGX_BE32_WORD(0x4E4F2044U), FZGX_BE32_WORD(0x41544100U)},
    {52776567004672.0, 68719493376.0},
    {0xFF, 0xFF, 0xFF, 0xFF, 0x00, 0xF0, 0xE6, 0xFF, 0x00, 0x78, 0x73, 0xFF, 0xA0, 0xFF, 0x00, 0xFF},
    {0x0000001AU, 0x00000023U, 0x0000013CU, 0x00000145U, 0x00000018U, 0x00000021U, 0x00000065U, 0x0000006EU, 0x000000B2U, 0x000000BBU},
    {4294968308.0, 412316929710.0},
    {0x47800000U, 0x42F00000U},
    1.1444099072832612e-06,
    {0x00, 0xF0, 0xE6, 0xFF, 0x00, 0x78, 0x73, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0x80, 0x80, 0xFF, 0xFF},
    {0x0000001AU, 0x00000023U, 0x0000013CU, 0x00000145U, 0x00000018U, 0x00000021U, 0x00000065U, 0x0000006EU, 0x000000B2U, 0x000000BBU},
    {0x19, 0xFF, 0x19, 0x00, 0x19, 0xFF, 0x19, 0x00},
    0x00000000U,
    {0.0, 0.0, 0.0, 255.0, 134217728.00000077},
    {0x00000023U, 0x0000013CU, 0x00000145U},
    {0xFF, 0xFF, 0xFF, 0x00, 0x19, 0xFF, 0x19, 0x00},
    {0x0000001AU, 0x00000023U, 0x0000013CU, 0x00000145U},
    {0x19, 0xFF, 0x19, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x00},
    0x3F4CCCCDU,
    -2.0000000000000115,
    {0x00000023U, 0x0000013CU, 0x00000145U, 0x00000018U, 0x00000021U, 0x0000001AU, 0x00000023U, 0x0000013CU, 0x00000145U, 0x00000018U, 0x00000021U},
    {0xFF, 0xFF, 0x00, 0xFF, 0x19, 0xFF, 0x19, 0x00},
    {0x00000000U, 0x0000001AU, 0x00000023U, 0x0000013CU, 0x00000145U},
    {0x19, 0xFF, 0x19, 0x00},
    {(u8 *)&lbl_1_data_4C370, (u8 *)&lbl_1_data_4C384, (u8 *)&lbl_1_data_4C398, (u8 *)&lbl_1_data_4C3AC, (u8 *)&lbl_1_data_4C3C0, (u8 *)&lbl_1_data_4C3D4, (u8 *)&lbl_1_data_4C3E8, (u8 *)&lbl_1_data_4C3FC},
    {0x42880000U, 0x42AC0000U, 0x3EC00000U, 0x42A00000U, 0x41600000U, 0x41A80000U, 0x3F8CCCCDU, 0x43C78000U, 0x440F8000U, 0x3F59999AU, 0x43FF0000U},
    {0x19, 0xFF, 0x19, 0x00, 0x19, 0xFF, 0x19, 0x00, 0xF4, 0x96, 0x28, 0x00, 0xF4, 0x96, 0x28, 0x00, 0xFF, 0xFF, 0x00, 0x00},
    0x00000000U,
    {0xFF, 0xFF, 0xFF, 0x00, 0xF4, 0x96, 0x28, 0x00, 0xF4, 0x96, 0x28, 0x00, 0xFF, 0xFF, 0x00, 0x00},
    0x00000000U,
    {0xFF, 0xFF, 0xFF, 0x00, 0xF4, 0x96, 0x28, 0x00, 0xFF, 0xFF, 0x00, 0xFF},
    0x00000000U,
    {0x19, 0xFF, 0x19, 0x00, 0x19, 0xFF, 0x19, 0x00, 0xF4, 0x96, 0x28, 0x00, 0xF4, 0x96, 0x28, 0x00, 0x80, 0x80, 0xFF, 0x00},
    0x00000000U,
    {0xFF, 0xFF, 0xFF, 0x00, 0xF4, 0x96, 0x28, 0x00, 0xF4, 0x96, 0x28, 0x00, 0x80, 0x80, 0xFF, 0x00},
    0x00000000U,
    {0xFF, 0xFF, 0xFF, 0x00},
    {0x43B10000U, 0x42A80000U, 0x41B00000U, 0x3F266666U, 0x43400000U, 0x42400000U, 0x42380000U, 0x425C0000U},
    {0xFA, 0xDC, 0x82, 0xFF},
    {0x00000000U, 0x441FC000U, 0x43EF8000U, 0x43A00000U, 0x428C0000U, 0x42E00000U, 0x43F60000U, 0x42040000U, 0x41980000U, 0x41C00000U}
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const f32 lbl_1_rodata_9700[3] __attribute__((aligned(8))) = {
    50.0f, 29.0f, 72.0f
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const PalRo_lbl_1_rodata_970C lbl_1_rodata_970C __attribute__((aligned(4))) = {
    47.0f,
    {0x00009736U, 0x00009737U, 0x00009738U, 0x00009739U, 0x0000973AU, 0x0000973BU, 0x0000973CU, 0x0000973DU},
    {45.0f, 42.0f, 38.0f, 0.0f},
    {0xC0, 0xC0, 0xC0, 0x00},
    {41.0f, 255.0f, 60.0f},
    {0xFF, 0xFF, 0x00, 0xFF},
    0.0f,
    {(u8 *)&lbl_1_data_4C488, (u8 *)&lbl_1_data_4C498, (u8 *)&lbl_1_data_4C4A8, (u8 *)&lbl_1_data_4C4B4, (u8 *)&lbl_1_data_4C4C0, (u8 *)&lbl_1_data_4C4CC, (u8 *)&lbl_1_data_4C4D4, (u8 *)&lbl_1_data_4C4E4, (u8 *)&lbl_1_data_4C4F4, (u8 *)&lbl_1_data_4C500, (u8 *)&lbl_1_data_4C50C, (u8 *)&lbl_1_data_4C518, (u8 *)&lbl_1_data_4C520, (u8 *)&lbl_1_data_4C530, (u8 *)&lbl_1_data_4C538, (u8 *)&lbl_1_data_4C544, (u8 *)&lbl_1_data_4C550, (u8 *)&lbl_1_data_4C558, (u8 *)&lbl_1_data_4C560, (u8 *)&lbl_1_data_4C570, (u8 *)&lbl_1_data_4C578, (u8 *)&lbl_1_data_4C584, (u8 *)&lbl_1_data_4C58C, (u8 *)&lbl_1_data_4C594, (u8 *)&lbl_1_data_4C59C, (u8 *)&lbl_1_data_4C5B8, (u8 *)&lbl_1_data_4C5D8, (u8 *)&lbl_1_data_4C5FC, (u8 *)&lbl_1_data_4C61C, (u8 *)&lbl_1_data_4C63C},
    {0.00999999978f, 0.0f, 0.751499951f, -5.18969491e+11f, 13.333334f, 9.0f, 7.0f, 170.0f, -10.0f, 74.0f, 92.0f, 105.0f, 110.0f, 302.0f},
    {0x0000FA00U, 0x0000FA00U},
    {550.0f, 0.400000006f, 11.0f, 580.0f}
};
#pragma explicit_zero_data reset

