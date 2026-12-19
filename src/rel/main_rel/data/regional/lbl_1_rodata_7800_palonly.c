/* PAL fragment (M-160, pal_split): the PAL-only .rodata run 0x7800..0x7810 of main_rel, PAL retail bytes as typed C (f32 / f64 /
   u32 words by their dtk class, strings, pointer tables with the retail relocation targets), so the host reads the retail values; data scaffold,
   not game code. Placed by `pal_split` (explicit PAL addresses): no USA counterpart. Objects another source already defines for the host are
   MWCC only. */
#include "types.h"


extern const f64 lbl_1_rodata_7800;
extern const f64 lbl_1_rodata_7808;

#pragma explicit_zero_data on
__declspec(section ".rodata") const f64 lbl_1_rodata_7800 __attribute__((aligned(8))) = 1.5;
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const f64 lbl_1_rodata_7808 __attribute__((aligned(8))) = 4503599627370496.0;
#pragma explicit_zero_data reset

