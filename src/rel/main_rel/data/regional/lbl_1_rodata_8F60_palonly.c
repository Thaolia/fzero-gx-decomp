/* PAL fragment (M-160, pal_split): the PAL-only .rodata run 0x8F60..0x8F68 of main_rel, PAL retail bytes as typed C (f32 / f64 /
   u32 words by their dtk class, strings, pointer tables with the retail relocation targets), so the host reads the retail values; data scaffold,
   not game code. Placed by `pal_split` (explicit PAL addresses): no USA counterpart. Objects another source already defines for the host are
   MWCC only. */
#include "types.h"


extern const f32 lbl_1_rodata_8BD0;
extern const f32 lbl_1_rodata_8B60;

#pragma explicit_zero_data on
__declspec(section ".rodata") const f32 lbl_1_rodata_8BD0 __attribute__((aligned(8))) = 2.20000005f;
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const f32 lbl_1_rodata_8B60 __attribute__((aligned(4))) = 312.0f;
#pragma explicit_zero_data reset

