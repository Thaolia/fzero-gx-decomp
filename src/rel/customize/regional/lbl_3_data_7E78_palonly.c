/* PAL fragment (M-160, pal_split): the PAL-only .data run 0x7E78..0x7F20 of customize, PAL retail bytes written as C
   (strings, pointer tables with the retail relocation targets, raw gap objects); data scaffold, not game code.
   Placed by `pal_split` (explicit PAL addresses): no USA counterpart. */
#include "types.h"


extern char lbl_3_data_7E78[48];
extern char lbl_3_data_7EA8[44];
extern char lbl_3_data_7ED4[40];
#ifdef __MWERKS__
extern u8 lbl_3_data_7EFC[36];
#else
extern char lbl_3_data_7EFC[37];
#endif

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_7E78[48] __attribute__((aligned(8))) = "Dr\374cke c0x83ad oder c0x83b5 f\374r die Auswahl.\000\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_7EA8[44] __attribute__((aligned(8))) = "Utilisez c0x83ad ou c0x83b5 pour choisir.\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_7ED4[40] __attribute__((aligned(4))) = "Elige una opci\363n con c0x83ad o c0x83b5.\000";
#pragma explicit_zero_data reset

#ifdef __MWERKS__
#pragma explicit_zero_data on
__declspec(section ".data") u8 lbl_3_data_7EFC[36] __attribute__((aligned(4))) = {0x55, 0x73, 0x61, 0x20, 0x63, 0x30, 0x78, 0x38, 0x33, 0x61, 0x64, 0x20, 0x6F, 0x20, 0x63, 0x30, 0x78, 0x38, 0x33, 0x62, 0x35, 0x20, 0x70, 0x65, 0x72, 0x20, 0x73, 0x63, 0x65, 0x67, 0x6C, 0x69, 0x65, 0x72, 0x65, 0x2E};
#pragma explicit_zero_data reset
#else
/* the string continues in the next object (1 byte(s) of it here, up to its NUL): the host reads it whole */
char lbl_3_data_7EFC[37] __attribute__((aligned(4))) = "Usa c0x83ad o c0x83b5 per scegliere.\000";
#endif

