/* PAL fragment (M-160, pal_split): the PAL-only .data run 0x4B5C8..0x4B6A0 of main_rel, PAL retail bytes written as C
   (strings, pointer tables with the retail relocation targets, raw gap objects); data scaffold, not game code.
   Placed by `pal_split` (explicit PAL addresses): no USA counterpart. */
#include "types.h"


extern char lbl_1_data_4B5C8[68];
extern char lbl_1_data_4B60C[60];
extern char lbl_1_data_4B648[32];
#ifdef __MWERKS__
extern u8 lbl_1_data_4B668[56];
#else
extern char lbl_1_data_4B668[58];
#endif

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4B5C8[68] __attribute__((aligned(8))) = "Hole aus den Energiestreifen auf der Strecke das Maximum heraus!\000\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4B60C[60] __attribute__((aligned(4))) = "Assurez-vous de recharger votre \351nergie durant la course!\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4B648[32] __attribute__((aligned(8))) = "\241Esquiva las zonas con trampas!\000";
#pragma explicit_zero_data reset

#ifdef __MWERKS__
#pragma explicit_zero_data on
__declspec(section ".data") u8 lbl_1_data_4B668[56] __attribute__((aligned(8))) = {0x55, 0x73, 0x61, 0x20, 0x61, 0x6C, 0x20, 0x6D, 0x65, 0x67, 0x6C, 0x69, 0x6F, 0x20, 0x6C, 0x65, 0x20, 0x41, 0x72, 0x65, 0x65, 0x20, 0x64, 0x69, 0x20, 0x52, 0x69, 0x66, 0x6F, 0x72, 0x6E, 0x69, 0x6D, 0x65, 0x6E, 0x74, 0x6F, 0x20, 0x6C, 0x75, 0x6E, 0x67, 0x6F, 0x20, 0x69, 0x6C, 0x20, 0x74, 0x72, 0x61, 0x63, 0x63, 0x69, 0x61, 0x74, 0x6F};
#pragma explicit_zero_data reset
#else
/* the string continues in the next object (2 byte(s) of it here, up to its NUL): the host reads it whole */
char lbl_1_data_4B668[58] __attribute__((aligned(8))) = "Usa al meglio le Aree di Rifornimento lungo il tracciato!\000";
#endif

