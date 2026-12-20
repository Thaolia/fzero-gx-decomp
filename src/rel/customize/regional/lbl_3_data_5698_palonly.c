/* PAL fragment (M-160, pal_split): the PAL-only .data run 0x5698..0x56D0 of customize, PAL retail bytes written as C
   (strings, pointer tables with the retail relocation targets, raw gap objects); data scaffold, not game code.
   Placed by `pal_split` (explicit PAL addresses): no USA counterpart. */
#include "types.h"


extern char lbl_3_data_5698[12];
extern char lbl_3_data_56A4[12];
extern char lbl_3_data_56B0[16];
extern char lbl_3_data_56C0[16];

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_5698[12] __attribute__((aligned(8))) = "\203\244 Vorschau\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_56A4[12] __attribute__((aligned(4))) = "\203\244 Aper\347u\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_56B0[16] __attribute__((aligned(8))) = "\203\244 Vista previa\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_56C0[16] __attribute__((aligned(8))) = "\203\244 Anteprima\000\000\000\000";
#pragma explicit_zero_data reset

