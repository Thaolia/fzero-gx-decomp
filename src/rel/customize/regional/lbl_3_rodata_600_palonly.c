/* PAL fragment (M-160, pal_split): the PAL-only .rodata run 0x600..0x788 of customize, PAL retail bytes as typed C (f32 / f64 /
   u32 words by their dtk class, strings, pointer tables with the retail relocation targets), so the host reads the retail values; data scaffold,
   not game code. Placed by `pal_split` (explicit PAL addresses): no USA counterpart. Objects another source already defines for the host are
   MWCC only. */
#include "types.h"

typedef struct { f32 m0[2]; u8 m1[4]; } PalRo_lbl_3_rodata_5FC;
#ifdef __MWERKS__
typedef char PalRo_lbl_3_rodata_5FC_size[(sizeof(PalRo_lbl_3_rodata_5FC) == 12) ? 1 : -1];
#endif
typedef struct { u32 m0[34]; f64 m1[2]; } PalRo_lbl_3_rodata_608;
#ifdef __MWERKS__
typedef char PalRo_lbl_3_rodata_608_size[(sizeof(PalRo_lbl_3_rodata_608) == 152) ? 1 : -1];
#endif

extern const u32 lbl_3_rodata_5F0[3];
extern const PalRo_lbl_3_rodata_5FC lbl_3_rodata_5FC;
extern const PalRo_lbl_3_rodata_608 lbl_3_rodata_608;
extern const f32 lbl_3_rodata_6B0[15];
extern const f32 lbl_3_rodata_6EC[27];
extern const u32 lbl_3_rodata_740;
extern const u32 lbl_3_rodata_744[3];
extern const u32 rgn_lbl_3_rodata_768;
extern const u32 rgn_lbl_3_rodata_76C;
extern const u32 rgn_lbl_3_rodata_770[3];
extern const u32 rgn_lbl_3_rodata_77C;
extern const f32 rgn_lbl_3_rodata_780;
extern const u32 rgn_lbl_3_rodata_784;

#pragma explicit_zero_data on
__declspec(section ".rodata") const u32 lbl_3_rodata_5F0[3] __attribute__((aligned(8))) = {
    0x000000FFU, 0x000000FFU, 0x000000FFU
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const PalRo_lbl_3_rodata_5FC lbl_3_rodata_5FC __attribute__((aligned(4))) = {
    {0.0f, 1.82499993f},
    {0xA0, 0x00, 0x00, 0x00}
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const PalRo_lbl_3_rodata_608 lbl_3_rodata_608 __attribute__((aligned(8))) = {
    {0x000000FFU, 0x3F800000U, 0x3DCCCCCDU, 0x43E40000U, 0x42AC0000U, 0x42960000U, 0x43ED0000U, 0x430D0000U, 0x42700000U, 0x41200000U, 0x43930000U, 0x440D0000U, 0x42B60000U, 0x42200000U, 0x4412C000U, 0x440D4000U, 0x43180000U, 0x42480000U, 0x44124000U, 0x477FFF00U, 0x42F00000U, 0x3F000000U, 0x43EC0000U, 0x44080000U, 0x40400000U, 0x3FC00000U, 0x41F00000U, 0x43F20000U, 0x432E0000U, 0x43570000U, 0x437F0000U, 0x44148000U, 0x42B80000U, 0x00000000U},
    {4503601774854144.0, 4503599627370496.0}
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const f32 lbl_3_rodata_6B0[15] __attribute__((aligned(8))) = {
    24.0f, 86.0f, 100.0f, 385.0f,
    170.0f, 104.0f, 40.0f, 96.0f,
    90.0f, 0.5f, 20.0f, 60.0f,
    80.0f, 15.0f, 30.0f
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const f32 lbl_3_rodata_6EC[27] __attribute__((aligned(4))) = {
    320.0f, 372.0f, 0.100000001f, 0.600000024f,
    375.0f, 0.75f, 248.0f, 1.0f,
    0.800000012f, 330.0f, 240.0f, 25.0f,
    1.01999998f, 1.00999999f, 0.400000006f, 32768.0f,
    10.0f, 81.0f, 399.0f, 18.0f,
    12.0f, 232.0f, 0.649999976f, 176.0f,
    -0.0f, 176.0f, 0.0f
};
#pragma explicit_zero_data reset

#ifdef __MWERKS__
#pragma explicit_zero_data on
__declspec(section ".rodata") const u32 lbl_3_rodata_740 __attribute__((aligned(8))) = 0x00000000U;
#pragma explicit_zero_data reset
#endif

#ifdef __MWERKS__
#pragma explicit_zero_data on
__declspec(section ".rodata") const u32 lbl_3_rodata_744[3] __attribute__((aligned(4))) = {
    0x00000000U, 0x00000000U, 0xBF800000U
};
#pragma explicit_zero_data reset
#endif

#pragma explicit_zero_data on
__declspec(section ".rodata") const u32 rgn_lbl_3_rodata_768 __attribute__((aligned(8))) = 0x3FE00000U;
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const u32 rgn_lbl_3_rodata_76C __attribute__((aligned(4))) = 0x00000000U;
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const u32 rgn_lbl_3_rodata_770[3] __attribute__((aligned(8))) = {
    0x40000000U, 0xC0000000U, 0xC0800000U
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const u32 rgn_lbl_3_rodata_77C __attribute__((aligned(4))) = 0x40800000U;
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const f32 rgn_lbl_3_rodata_780 __attribute__((aligned(8))) = 260.0f;
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const u32 rgn_lbl_3_rodata_784 __attribute__((aligned(4))) = 0x00000000U;
#pragma explicit_zero_data reset

