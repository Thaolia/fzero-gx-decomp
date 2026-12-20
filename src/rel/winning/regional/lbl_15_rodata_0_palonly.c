/* PAL fragment (M-160, pal_split): the PAL-only .rodata run 0x0..0x1F0 of winning, PAL retail bytes as typed C (f32 / f64 /
   u32 words by their dtk class, strings, pointer tables with the retail relocation targets), so the host reads the retail values; data scaffold,
   not game code. Placed by `pal_split` (explicit PAL addresses): no USA counterpart. Objects another source already defines for the host are
   MWCC only. */
#include "types.h"

typedef struct { u32 m0; u8 m1[12]; u32 m2[20]; u8 m3[4]; } PalRo_lbl_15_rodata_0;
#ifdef __MWERKS__
typedef char PalRo_lbl_15_rodata_0_size[(sizeof(PalRo_lbl_15_rodata_0) == 100) ? 1 : -1];
#endif
typedef struct { f32 m0; u32 m1; f32 m2; u8 m3[12]; f32 m4[5]; } PalRo_lbl_15_rodata_A4;
#ifdef __MWERKS__
typedef char PalRo_lbl_15_rodata_A4_size[(sizeof(PalRo_lbl_15_rodata_A4) == 44) ? 1 : -1];
#endif
typedef struct { u32 m0; u8 m1[4]; } PalRo_lbl_15_rodata_D0;
#ifdef __MWERKS__
typedef char PalRo_lbl_15_rodata_D0_size[(sizeof(PalRo_lbl_15_rodata_D0) == 8) ? 1 : -1];
#endif
typedef struct { f32 m0; u8 m1[12]; f32 m2; u8 m3[8]; f32 m4[27]; } PalRo_lbl_15_rodata_114;
#ifdef __MWERKS__
typedef char PalRo_lbl_15_rodata_114_size[(sizeof(PalRo_lbl_15_rodata_114) == 136) ? 1 : -1];
#endif
typedef struct { u8 m0[4]; u32 m1[20]; } PalRo_lbl_15_rodata_19C;
#ifdef __MWERKS__
typedef char PalRo_lbl_15_rodata_19C_size[(sizeof(PalRo_lbl_15_rodata_19C) == 84) ? 1 : -1];
#endif

extern const PalRo_lbl_15_rodata_0 lbl_15_rodata_0;
extern const f32 lbl_15_rodata_64[11];
extern const f64 lbl_15_rodata_90;
extern const u32 lbl_15_rodata_98[3];
extern const PalRo_lbl_15_rodata_A4 lbl_15_rodata_A4;
extern const PalRo_lbl_15_rodata_D0 lbl_15_rodata_D0;
extern const u32 lbl_15_rodata_D8[15];
extern const PalRo_lbl_15_rodata_114 lbl_15_rodata_114;
extern const PalRo_lbl_15_rodata_19C lbl_15_rodata_19C;

#pragma explicit_zero_data on
__declspec(section ".rodata") const PalRo_lbl_15_rodata_0 lbl_15_rodata_0 __attribute__((aligned(8))) = {
    0x00000000U,
    {0x00, 0xFF, 0x00, 0xFF, 0x80, 0x80, 0x80, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF},
    {0xC3ACEF3BU, 0x43FC728FU, 0x44241408U, 0xC3AD35A2U, 0x43FE58B4U, 0x44243FBEU, 0x00000000U, 0x3F800000U, 0x00000000U, 0xC3ACEF3BU, 0x43FC728FU, 0x44241408U, 0xC3AD35A2U, 0x43FE58B4U, 0x44243FBEU, 0x00000000U, 0x3F800000U, 0x00000000U, 0x43480000U, 0x3F800000U},
    {0xFF, 0xC8, 0x00, 0xFF}
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const f32 lbl_15_rodata_64[11] __attribute__((aligned(4))) = {
    30.0f, 1.03499997f, 89128.9609f, 2.0f,
    320.0f, 240.0f, 20.0f, 10.0f,
    0.5f, 3.0f, 0.0399999991f
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const f64 lbl_15_rodata_90 __attribute__((aligned(8))) = 4503601774854144.0;
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const u32 lbl_15_rodata_98[3] __attribute__((aligned(8))) = {
    0x00000000U, 0x00000000U, 0x43480000U
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const PalRo_lbl_15_rodata_A4 lbl_15_rodata_A4 __attribute__((aligned(4))) = {
    0.600000024f,
    0x000000FFU,
    3.00396705f,
    {0x40, 0x40, 0x88, 0xFF, 0xAA, 0xAA, 0xAA, 0xFF, 0xFF, 0x00, 0x00, 0xFF},
    {0.0f, 0.0f, 0.0f, 1.5f, -0.899999976f}
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const PalRo_lbl_15_rodata_D0 lbl_15_rodata_D0 __attribute__((aligned(8))) = {
    0x00000003U,
    {0x00, 0x04, 0x00, 0x06}
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const u32 lbl_15_rodata_D8[15] __attribute__((aligned(8))) = {
    0x00000000U, 0x3F800000U, 0x00000000U, 0xBFC00000U,
    0xC0100000U, 0xC0000000U, 0x3E4CCCCDU, 0xBE4CCCCDU,
    0xC00CCCCDU, 0x41100000U, 0x3F851EB8U, 0x447A0000U,
    0x40800000U, 0x40A00000U, 0xC0800000U
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const PalRo_lbl_15_rodata_114 lbl_15_rodata_114 __attribute__((aligned(4))) = {
    55.0f,
    {0x00, 0xFF, 0x00, 0xFF, 0x80, 0x80, 0x80, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF},
    40.0f,
    {0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF},
    {540.0f, 60.0f, 234.0f, 11.0f, 142.0f, 296.0f, 324.0f, 0.800000012f, 940.0f, 103.0f, 1.44000006f, 160.0f, 211.0f, 0.839999974f, 141.0f, 180.0f, 27.0f, 224.0f, 117.0f, 23.0f, 1.29999995f, 0.0f, 3.8125f, 0.0f, 250.0f, 1.55999994f, 0.400000006f}
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const PalRo_lbl_15_rodata_19C lbl_15_rodata_19C __attribute__((aligned(4))) = {
    {0xFF, 0xFF, 0xFF, 0xFF},
    {0x00000000U, 0x3FD9999AU, 0x00000000U, 0x00000000U, 0x3F99999AU, 0x00000000U, 0x40C00000U, 0xC1B00000U, 0x436E0000U, 0x3FB33333U, 0x43120000U, 0x43978000U, 0x3F99999AU, 0x438E8000U, 0x439A0000U, 0x43AA0000U, 0x43A50000U, 0x43390000U, 0x43720000U, 0x43870000U}
};
#pragma explicit_zero_data reset

