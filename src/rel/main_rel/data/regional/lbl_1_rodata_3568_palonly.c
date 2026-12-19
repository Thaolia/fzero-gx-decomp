/* PAL fragment (M-160, pal_split): the PAL-only .rodata run 0x3568..0x3698 of main_rel, PAL retail bytes as typed C (f32 / f64 /
   u32 words by their dtk class, strings, pointer tables with the retail relocation targets), so the host reads the retail values; data scaffold,
   not game code. Placed by `pal_split` (explicit PAL addresses): no USA counterpart. Objects another source already defines for the host are
   MWCC only. */
#include "types.h"

typedef struct { u8 m0[4]; f32 m1[2]; u8 m2[8]; f32 m3[2]; u8 m4[8]; f32 m5[2]; u8 m6[8]; f32 m7[2]; u8 m8[8]; f32 m9[3]; } PalRo_lbl_1_rodata_3278;
#ifdef __MWERKS__
typedef char PalRo_lbl_1_rodata_3278_size[(sizeof(PalRo_lbl_1_rodata_3278) == 80) ? 1 : -1];
#endif
typedef struct { f32 m0; u8 m1[4]; f32 m2[17]; } PalRo_lbl_1_rodata_35D0;
#ifdef __MWERKS__
typedef char PalRo_lbl_1_rodata_35D0_size[(sizeof(PalRo_lbl_1_rodata_35D0) == 76) ? 1 : -1];
#endif
typedef struct { u32 m0[8]; u8 m1[4]; u32 m2[16]; } PalRo_lbl_1_rodata_3634;
#ifdef __MWERKS__
typedef char PalRo_lbl_1_rodata_3634_size[(sizeof(PalRo_lbl_1_rodata_3634) == 100) ? 1 : -1];
#endif

extern const PalRo_lbl_1_rodata_3278 lbl_1_rodata_3278;
extern const f32 lbl_1_rodata_32C8;
extern const f32 lbl_1_rodata_32CC;
extern const f64 lbl_1_rodata_32D0;
extern const f64 lbl_1_rodata_32D8;
extern const PalRo_lbl_1_rodata_35D0 lbl_1_rodata_35D0;
extern const f32 lbl_1_rodata_361C;
extern const f32 lbl_1_rodata_3620[5];
extern const PalRo_lbl_1_rodata_3634 lbl_1_rodata_3634;

#pragma explicit_zero_data on
__declspec(section ".rodata") const PalRo_lbl_1_rodata_3278 lbl_1_rodata_3278 __attribute__((aligned(8))) = {
    {0x04, 0x05, 0x00, 0x00},
    {-200.0f, 1000.0f},
    {0x00, 0x6E, 0x96, 0x00, 0x08, 0x05, 0x00, 0x00},
    {-200.0f, 2000.0f},
    {0x0A, 0x0A, 0x28, 0x00, 0x07, 0x04, 0x00, 0x00},
    {0.0f, 3000.0f},
    {0x17, 0x1A, 0x1D, 0x00, 0x0C, 0x02, 0x00, 0x00},
    {0.0f, 820.0f},
    {0x6E, 0x78, 0x79, 0x00, 0xFF, 0x04, 0x00, 0x00},
    {0.0f, 100.0f, 0.0f}
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const f32 lbl_1_rodata_32C8 __attribute__((aligned(8))) = 0.03125f;
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const f32 lbl_1_rodata_32CC __attribute__((aligned(4))) = 1.0f;
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const f64 lbl_1_rodata_32D0 __attribute__((aligned(8))) = 4503601774854144.0;
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const f64 lbl_1_rodata_32D8 __attribute__((aligned(8))) = 4503599627370496.0;
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const PalRo_lbl_1_rodata_35D0 lbl_1_rodata_35D0 __attribute__((aligned(8))) = {
    0.0166666675f,
    {0xFF, 0xFF, 0xFF, 0xFF},
    {0.0f, 640.0f, 480.0f, 320.0f, 240.0f, 0.0299999993f, 0.75f, 0.0199999996f, 1.5f, 360.0f, 128.0f, 0.5f, 8.0f, 408.0f, 100.0f, 1.1920929e-07f, 2.0f}
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const f32 lbl_1_rodata_361C __attribute__((aligned(4))) = 60.0f;
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const f32 lbl_1_rodata_3620[5] __attribute__((aligned(8))) = {
    182.044449f, 255.0f, 0.0f, 0.0f,
    0.0f
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const PalRo_lbl_1_rodata_3634 lbl_1_rodata_3634 __attribute__((aligned(4))) = {
    {0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U},
    {0x00, 0x40, 0x3A, 0xFF},
    {0x427C0000U, 0x3F7EFEFFU, 0x3F4CCCCDU, 0x3F70F0F1U, 0x3F666666U, 0x43D58000U, 0x44558000U, 0x46000000U, 0x45800000U, 0x46800000U, 0x425C0000U, 0x3F99999AU, 0x3DCCCCCDU, 0x47AFC800U, 0x459C71C7U, 0x00000000U}
};
#pragma explicit_zero_data reset

