/* PAL fragment (M-160, pal_split): the PAL-only .data run 0x57F8..0x5828 of customize, PAL retail bytes written as C
   (strings, pointer tables with the retail relocation targets, raw gap objects); data scaffold, not game code.
   Placed by `pal_split` (explicit PAL addresses): no USA counterpart. */
#include "types.h"


extern char lbl_3_data_57F8[16];
extern char lbl_3_data_5808[12];
extern char lbl_3_data_5814[12];
#ifdef __MWERKS__
extern u8 lbl_3_data_5820[8];
#else
extern char lbl_3_data_5820[11];
#endif

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_57F8[16] __attribute__((aligned(8))) = "\203\237 Anbringen\000\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_5808[12] __attribute__((aligned(8))) = "\203\237 Poser\000\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_5814[12] __attribute__((aligned(4))) = "\203\237 Pegar\000\000\000\000";
#pragma explicit_zero_data reset

#ifdef __MWERKS__
#pragma explicit_zero_data on
__declspec(section ".data") u8 lbl_3_data_5820[8] __attribute__((aligned(8))) = {0x83, 0x9F, 0x20, 0x41, 0x70, 0x70, 0x6C, 0x69};
#pragma explicit_zero_data reset
#else
/* the string continues in the next object (3 byte(s) of it here, up to its NUL): the host reads it whole */
char lbl_3_data_5820[11] __attribute__((aligned(8))) = "\203\237 Applica\000";
#endif

