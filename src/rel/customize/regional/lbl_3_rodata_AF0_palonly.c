/* PAL fragment (M-160, pal_split): the PAL-only .rodata run 0xAF0..0xAF8 of customize, PAL retail bytes as typed C (f32 / f64 /
   u32 words by their dtk class, strings, pointer tables with the retail relocation targets), so the host reads the retail values; data scaffold,
   not game code. Placed by `pal_split` (explicit PAL addresses): no USA counterpart. Objects another source already defines for the host are
   MWCC only. */
#include "types.h"


extern const u32 rgn_lbl_3_rodata_AF0;
extern const u32 rgn_lbl_3_rodata_AF4;

#pragma explicit_zero_data on
__declspec(section ".rodata") const u32 rgn_lbl_3_rodata_AF0 __attribute__((aligned(8))) = 0x43C58000U;
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const u32 rgn_lbl_3_rodata_AF4 __attribute__((aligned(4))) = 0x41A00000U;
#pragma explicit_zero_data reset

