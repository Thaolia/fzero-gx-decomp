/* PAL fragment (M-160, pal_split): the PAL-only .data run 0x53E0..0x5450 of customize, PAL retail bytes written as C
   (strings, pointer tables with the retail relocation targets, raw gap objects); data scaffold, not game code.
   Placed by `pal_split` (explicit PAL addresses): no USA counterpart. */
#include "types.h"


extern char lbl_3_data_53E0[32];
extern char lbl_3_data_5400[36];
extern char lbl_3_data_5424[24];
#ifdef __MWERKS__
extern u8 lbl_3_data_543C[20];
#else
extern char lbl_3_data_543C[24];
#endif

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_53E0[32] __attribute__((aligned(8))) = "Speichervorgang best\344tigt...\000\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_5400[36] __attribute__((aligned(8))) = "Confirmation de la sauvegarde...\000\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_5424[24] __attribute__((aligned(4))) = "Confirmando guardado...\000";
#pragma explicit_zero_data reset

#ifdef __MWERKS__
#pragma explicit_zero_data on
__declspec(section ".data") u8 lbl_3_data_543C[20] __attribute__((aligned(4))) = {0x43, 0x6F, 0x6E, 0x66, 0x65, 0x72, 0x6D, 0x61, 0x20, 0x73, 0x61, 0x6C, 0x76, 0x61, 0x74, 0x61, 0x67, 0x67, 0x69, 0x6F};
#pragma explicit_zero_data reset
#else
/* the string continues in the next object (4 byte(s) of it here, up to its NUL): the host reads it whole */
char lbl_3_data_543C[24] __attribute__((aligned(4))) = "Conferma salvataggio...\000";
#endif

