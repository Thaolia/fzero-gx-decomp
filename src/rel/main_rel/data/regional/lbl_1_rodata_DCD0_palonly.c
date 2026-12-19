/* PAL fragment (M-160, pal_split): the PAL-only .rodata run 0xDCD0..0xDD10 of main_rel, PAL retail bytes as typed C (f32 / f64 /
   u32 words by their dtk class, strings, pointer tables with the retail relocation targets), so the host reads the retail values; data scaffold,
   not game code. Placed by `pal_split` (explicit PAL addresses): no USA counterpart. Objects another source already defines for the host are
   MWCC only. */
#include "types.h"


extern const f32 lbl_1_rodata_D920[16];

#pragma explicit_zero_data on
__declspec(section ".rodata") const f32 lbl_1_rodata_D920[16] __attribute__((aligned(8))) = {
    0.0f, 448.0f, 1.0f, 30.0f,
    5.0f, 0.5f, 24.0f, 18.0f,
    3.0f, 9.0f, 7.0f, 0.100000001f,
    284.0f, 0.75f, 176.0f, -0.0f
};
#pragma explicit_zero_data reset

