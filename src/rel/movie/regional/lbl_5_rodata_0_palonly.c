/* PAL fragment (M-160, pal_split): the PAL-only .rodata run 0x0..0xF0 of movie, PAL retail bytes as typed C (f32 / f64 /
   u32 words by their dtk class, strings, pointer tables with the retail relocation targets), so the host reads the retail values; data scaffold,
   not game code. Placed by `pal_split` (explicit PAL addresses): no USA counterpart. Objects another source already defines for the host are
   MWCC only. */
#include "types.h"

typedef struct { f32 m0[7]; u8 m1[16]; f32 m2[17]; u8 *m3[5]; u32 m4; u8 m5[16]; f32 m6; u8 m7[4]; f32 m8[19]; } PalRo_lbl_5_rodata_4;
#ifdef __MWERKS__
typedef char PalRo_lbl_5_rodata_4_size[(sizeof(PalRo_lbl_5_rodata_4) == 236) ? 1 : -1];
#endif

extern char lbl_5_data_1778[];
extern char lbl_5_data_1790[];
extern char lbl_5_data_17A0[];
extern char lbl_5_data_17B8[];
extern char lbl_5_data_17D4[];
extern const f32 lbl_5_rodata_0;
extern const PalRo_lbl_5_rodata_4 lbl_5_rodata_4;

#pragma explicit_zero_data on
__declspec(section ".rodata") const f32 lbl_5_rodata_0 __attribute__((aligned(8))) = 0.0f;
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const PalRo_lbl_5_rodata_4 lbl_5_rodata_4 __attribute__((aligned(4))) = {
    {1.0f, 0.100000001f, 8.0f, 0.5f, 0.0f, 176.0f, -0.0f},
    {0x80, 0xFF, 0x80, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0x80, 0xFF, 0x80, 0xFF, 0xFF, 0xFF, 0x80, 0xFF},
    {12.0f, 4.0f, 80.0f, 360.0f, 0.600000024f, 0.0f, 59.9399986f, 50.0f, 0.790000021f, 0.860000014f, 0.0166666675f, 30000.0f, 0.03125f, 24.0f, 320.0f, 321.0f, 500.0f},
    {(u8 *)&lbl_5_data_1778, (u8 *)&lbl_5_data_1790, (u8 *)&lbl_5_data_17A0, (u8 *)&lbl_5_data_17B8, (u8 *)&lbl_5_data_17D4},
    0x000000FFU,
    {0xFF, 0x91, 0x00, 0x00, 0xFF, 0x76, 0x00, 0x44, 0x66, 0x00, 0xFF, 0x32, 0x94, 0x00, 0x94, 0x94},
    -8390095.0f,
    {0x00, 0xFF, 0x00, 0x00},
    {0.0f, 167.0f, 38.0f, 90.0f, 16.0f, 464.0f, 0.00999999978f, 616.0f, 424.0f, 2.0f, 0.75f, 3.0f, 640.0f, 480.0f, 0.125f, 240.0f, 224.0f, 0.000100000005f, 0.10001f}
};
#pragma explicit_zero_data reset

