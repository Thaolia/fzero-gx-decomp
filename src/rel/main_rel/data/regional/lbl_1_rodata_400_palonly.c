/* PAL fragment (M-160, pal_split): the PAL-only .rodata run 0x400..0x4E0 of main_rel, PAL retail bytes as typed C (f32 / f64 /
   u32 words by their dtk class, strings, pointer tables with the retail relocation targets), so the host reads the retail values; data scaffold,
   not game code. Placed by `pal_split` (explicit PAL addresses): no USA counterpart. Objects another source already defines for the host are
   MWCC only. */
#include "types.h"

#pragma pack(push, 4)
typedef struct { f64 m0[2]; u32 m1[3]; } PalRo_lbl_1_rodata_480;
#pragma pack(pop)
#ifdef __MWERKS__
typedef char PalRo_lbl_1_rodata_480_size[(sizeof(PalRo_lbl_1_rodata_480) == 28) ? 1 : -1];
#endif
typedef struct { f64 m0[5]; u8 m1[12]; u32 m2; } PalRo_lbl_1_rodata_4A8;
#ifdef __MWERKS__
typedef char PalRo_lbl_1_rodata_4A8_size[(sizeof(PalRo_lbl_1_rodata_4A8) == 56) ? 1 : -1];
#endif

extern const f64 lbl_1_rodata_400[15];
extern const f64 lbl_1_rodata_478;
extern const PalRo_lbl_1_rodata_480 lbl_1_rodata_480;
extern const f32 lbl_1_rodata_49C;
extern const f32 lbl_1_rodata_4A0;
extern const PalRo_lbl_1_rodata_4A8 lbl_1_rodata_4A8;

#pragma explicit_zero_data on
__declspec(section ".rodata") const f64 lbl_1_rodata_400[15] __attribute__((aligned(8))) = {
    0.0078125017986167226, 5.3776428550048916e-19, 0.0, 0.0,
    0.0, 0.040000000000000008, 1.0, 4.0,
    140.0, 50.0, 60.0, 0.089999999999999997,
    0.29999999999999999, 0.10000000000000001, 90000.0
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const f64 lbl_1_rodata_478 __attribute__((aligned(8))) = 4503599627370496.0;
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const PalRo_lbl_1_rodata_480 lbl_1_rodata_480 __attribute__((aligned(8))) = {
    {4503601774854144.0, 0.02},
    {0x42700000U, 0x41700000U, 0x3F666666U}
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const f32 lbl_1_rodata_49C __attribute__((aligned(4))) = 0.0f;
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const f32 lbl_1_rodata_4A0 __attribute__((aligned(8))) = 0.5f;
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const PalRo_lbl_1_rodata_4A8 lbl_1_rodata_4A8 __attribute__((aligned(8))) = {
    {55.0, 524288.0, 0.0, 0.5, 0.0001},
    {0x00, 0xFF, 0x00, 0xFF, 0x80, 0x80, 0x80, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF},
    0x40000000U
};
#pragma explicit_zero_data reset

