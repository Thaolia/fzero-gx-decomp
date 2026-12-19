/* PAL fragment (M-160, pal_split): the PAL-only .rodata run 0xD8B8..0xD968 of main_rel, PAL retail bytes as typed C (f32 / f64 /
   u32 words by their dtk class, strings, pointer tables with the retail relocation targets), so the host reads the retail values; data scaffold,
   not game code. Placed by `pal_split` (explicit PAL addresses): no USA counterpart. Objects another source already defines for the host are
   MWCC only. */
#include "types.h"

#pragma pack(push, 4)
typedef struct { f32 m0[8]; f64 m1; f32 m2[19]; } PalRo_lbl_1_rodata_D508;
#pragma pack(pop)
#ifdef __MWERKS__
typedef char PalRo_lbl_1_rodata_D508_size[(sizeof(PalRo_lbl_1_rodata_D508) == 116) ? 1 : -1];
#endif

extern const PalRo_lbl_1_rodata_D508 lbl_1_rodata_D508;
extern const u32 lbl_1_rodata_D57C[7];
extern const f32 lbl_1_rodata_D598;
extern const f32 lbl_1_rodata_D59C;
extern const f32 lbl_1_rodata_D5A0;
extern const f64 lbl_1_rodata_D5A8;
extern const f32 lbl_1_rodata_D960;
extern const u8 fzgx_gap_mD964[4];

#pragma explicit_zero_data on
__declspec(section ".rodata") const PalRo_lbl_1_rodata_D508 lbl_1_rodata_D508 __attribute__((aligned(8))) = {
    {0.150000006f, -0.949999988f, 0.0309999995f, 0.00499999989f, -0.0320000015f, -0.922999978f, 1.0f, 0.0f},
    4503601774854144.0,
    {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 200.0f, 50.0f, 0.100000001f, 5.0f}
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const u32 lbl_1_rodata_D57C[7] __attribute__((aligned(4))) = {
    0x00000000U, 0x00000000U, 0x00000000U, 0x3F7B22D1U,
    0x46FFFE00U, 0xBF6D9168U, 0x00000000U
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const f32 lbl_1_rodata_D598 __attribute__((aligned(8))) = 1.0f;
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const f32 lbl_1_rodata_D59C __attribute__((aligned(4))) = 0.5f;
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const f32 lbl_1_rodata_D5A0 __attribute__((aligned(8))) = 0.0f;
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const f64 lbl_1_rodata_D5A8 __attribute__((aligned(8))) = 4503601774854144.0;
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const f32 lbl_1_rodata_D960 __attribute__((aligned(8))) = 60.0f;
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const u8 fzgx_gap_mD964[4] __attribute__((aligned(4))) = {0x00, 0x00, 0x00, 0x00};
#pragma explicit_zero_data reset

