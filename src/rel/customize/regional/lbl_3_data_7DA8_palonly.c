/* PAL fragment (M-160, pal_split): the PAL-only .data run 0x7DA8..0x7DF0 of customize, PAL retail bytes written as C
   (strings, pointer tables with the retail relocation targets, raw gap objects); data scaffold, not game code.
   Placed by `pal_split` (explicit PAL addresses): no USA counterpart. */
#include "types.h"


extern char lbl_3_data_7DA8[20];
extern char lbl_3_data_7DBC[20];
extern char lbl_3_data_7DD0[20];
#ifdef __MWERKS__
extern u8 lbl_3_data_7DE4[12];
#else
extern char lbl_3_data_7DE4[15];
#endif

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_7DA8[20] __attribute__((aligned(8))) = "Abzeichen-Editor\000\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_7DBC[20] __attribute__((aligned(4))) = "Editeur d'embl\350me\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_7DD0[20] __attribute__((aligned(8))) = "Editor de escudos\000\000\000";
#pragma explicit_zero_data reset

#ifdef __MWERKS__
#pragma explicit_zero_data on
__declspec(section ".data") u8 lbl_3_data_7DE4[12] __attribute__((aligned(4))) = {0x45, 0x64, 0x69, 0x74, 0x6F, 0x72, 0x20, 0x73, 0x69, 0x6D, 0x62, 0x6F};
#pragma explicit_zero_data reset
#else
/* the string continues in the next object (3 byte(s) of it here, up to its NUL): the host reads it whole */
char lbl_3_data_7DE4[15] __attribute__((aligned(4))) = "Editor simbolo\000";
#endif

