/* PAL fragment (M-160, pal_split): the PAL-only .data run 0x5190..0x51E0 of customize, PAL retail bytes written as C
   (strings, pointer tables with the retail relocation targets, raw gap objects); data scaffold, not game code.
   Placed by `pal_split` (explicit PAL addresses): no USA counterpart. */
#include "types.h"


extern char lbl_3_data_5190[16];
extern char lbl_3_data_51A0[28];
extern char lbl_3_data_51BC[20];
#ifdef __MWERKS__
extern u8 lbl_3_data_51D0[16];
#else
extern char lbl_3_data_51D0[17];
#endif

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_5190[16] __attribute__((aligned(8))) = "W\344hle Teile!\000\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_51A0[28] __attribute__((aligned(8))) = "S\351lectionnez un \351l\351ment.\000\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_51BC[20] __attribute__((aligned(4))) = "Elige los m\363dulos.\000\000";
#pragma explicit_zero_data reset

#ifdef __MWERKS__
#pragma explicit_zero_data on
__declspec(section ".data") u8 lbl_3_data_51D0[16] __attribute__((aligned(8))) = {0x53, 0x65, 0x6C, 0x65, 0x7A, 0x69, 0x6F, 0x6E, 0x61, 0x20, 0x70, 0x65, 0x7A, 0x7A, 0x69, 0x2E};
#pragma explicit_zero_data reset
#else
/* the string continues in the next object (1 byte(s) of it here, up to its NUL): the host reads it whole */
char lbl_3_data_51D0[17] __attribute__((aligned(8))) = "Seleziona pezzi.\000";
#endif

