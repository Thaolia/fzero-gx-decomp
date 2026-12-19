/* PAL fragment (M-160, pal_split): the PAL-only .rodata run 0x4E8..0x548 of customize, PAL retail bytes as typed C (f32 / f64 /
   u32 words by their dtk class, strings, pointer tables with the retail relocation targets), so the host reads the retail values; data scaffold,
   not game code. Placed by `pal_split` (explicit PAL addresses): no USA counterpart. Objects another source already defines for the host are
   MWCC only. */
#include "types.h"


extern const f32 lbl_3_rodata_4E8[24];

#pragma explicit_zero_data on
__declspec(section ".rodata") const f32 lbl_3_rodata_4E8[24] __attribute__((aligned(8))) = {
    0.0f, 165.0f, 38.0f, 50.0f,
    320.0f, 240.0f, 10.0f, 90.0f,
    0.800000012f, 148.0f, 9.0f, 5.0f,
    0.666666687f, 7.0f, 0.5f, 0.550000012f,
    0.600000024f, 49.0f, 8.0f, 458.0f,
    110.0f, 0.0f, 176.0f, -0.0f
};
#pragma explicit_zero_data reset

