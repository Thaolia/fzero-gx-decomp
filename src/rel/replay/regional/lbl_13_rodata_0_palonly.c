/* PAL fragment (M-160, pal_split): the PAL-only .rodata run 0x0..0x1C of replay, PAL retail bytes as typed C (f32 / f64 /
   u32 words by their dtk class, strings, pointer tables with the retail relocation targets), so the host reads the retail values; data scaffold,
   not game code. Placed by `pal_split` (explicit PAL addresses): no USA counterpart. Objects another source already defines for the host are
   MWCC only. */
#include "types.h"


extern const u32 lbl_13_rodata_0[3];
extern const u8 lbl_13_rodata_C[4];
extern const u32 lbl_13_rodata_10[3];

#pragma explicit_zero_data on
__declspec(section ".rodata") const u32 lbl_13_rodata_0[3] __attribute__((aligned(8))) = {
    0x43270000U, 0x42180000U, 0x42B40000U
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const u8 lbl_13_rodata_C[4] __attribute__((aligned(4))) = {0xFF, 0xFF, 0xFF, 0xFF};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const u32 lbl_13_rodata_10[3] __attribute__((aligned(8))) = {
    0x00000000U, 0x00000000U, 0x00000000U
};
#pragma explicit_zero_data reset

