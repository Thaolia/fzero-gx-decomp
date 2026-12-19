/* PAL fragment (M-160, pal_split): the PAL-only .data run 0x74F8..0x7578 of customize, PAL retail bytes written as C
   (strings, pointer tables with the retail relocation targets, raw gap objects); data scaffold, not game code.
   Placed by `pal_split` (explicit PAL addresses): no USA counterpart. */
#include "types.h"


extern char lbl_3_data_74F8[36];
extern char lbl_3_data_751C[40];
extern char lbl_3_data_7544[28];
#ifdef __MWERKS__
extern u8 lbl_3_data_7560[24];
#else
extern char lbl_3_data_7560[28];
#endif

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_74F8[36] __attribute__((aligned(8))) = "Hier gibt es verschiedene Items!\000\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_751C[40] __attribute__((aligned(4))) = "Vous pouvez acheter divers articles!\000\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_7544[28] __attribute__((aligned(4))) = "\241Consigue nuevos objetos!\000\000\000";
#pragma explicit_zero_data reset

#ifdef __MWERKS__
#pragma explicit_zero_data on
__declspec(section ".data") u8 lbl_3_data_7560[24] __attribute__((aligned(8))) = {0x50, 0x75, 0x6F, 0x69, 0x20, 0x6F, 0x74, 0x74, 0x65, 0x6E, 0x65, 0x72, 0x65, 0x20, 0x76, 0x61, 0x72, 0x69, 0x20, 0x6F, 0x67, 0x67, 0x65, 0x74};
#pragma explicit_zero_data reset
#else
/* the string continues in the next object (4 byte(s) of it here, up to its NUL): the host reads it whole */
char lbl_3_data_7560[28] __attribute__((aligned(8))) = "Puoi ottenere vari oggetti!\000";
#endif

