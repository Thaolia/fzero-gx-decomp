/* PAL fragment (M-160, pal_split): the PAL-only .rodata run 0xDCD0..0xDD10 of main_rel, PAL retail bytes as typed C (f32 / f64 /
   u32 words by their dtk class, strings, pointer tables with the retail relocation targets), so the host reads the retail values; data scaffold,
   not game code. Placed by `pal_split` (explicit PAL addresses): no USA counterpart. Objects another source already defines for the host are
   MWCC only. */
#include "types.h"

typedef struct { f32 m0[14]; f64 m1; } PalRo_lbl_1_rodata_D920;
#ifdef __MWERKS__
typedef char PalRo_lbl_1_rodata_D920_size[(sizeof(PalRo_lbl_1_rodata_D920) == 64) ? 1 : -1];
#endif

extern const PalRo_lbl_1_rodata_D920 lbl_1_rodata_D920;

#pragma explicit_zero_data on
__declspec(section ".rodata") const PalRo_lbl_1_rodata_D920 lbl_1_rodata_D920 __attribute__((aligned(8))) = {
    {0.0f, 448.0f, 1.0f, 30.0f, 5.0f, 0.5f, 24.0f, 18.0f, 3.0f, 9.0f, 7.0f, 0.100000001f, 284.0f, 0.75f},
    4503601774854144.0
};
#pragma explicit_zero_data reset

