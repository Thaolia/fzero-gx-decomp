/* PAL fragment (M-160, pal_split): the PAL-only .data run 0x5108..0x5160 of customize, PAL retail bytes written as C
   (strings, pointer tables with the retail relocation targets, raw gap objects); data scaffold, not game code.
   Placed by `pal_split` (explicit PAL addresses): no USA counterpart. */
#include "types.h"


extern char lbl_3_data_5108[24];
extern char lbl_3_data_5120[20];
extern char lbl_3_data_5134[28];
#ifdef __MWERKS__
extern u8 lbl_3_data_5150[16];
#else
extern char lbl_3_data_5150[17];
#endif

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_5108[24] __attribute__((aligned(8))) = "Abzeichen entfernen\077\000\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_5120[20] __attribute__((aligned(8))) = "Enlever l'embl\350me\077\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_5134[28] __attribute__((aligned(4))) = "\277Quieres quitar el escudo\077\000\000";
#pragma explicit_zero_data reset

#ifdef __MWERKS__
#pragma explicit_zero_data on
__declspec(section ".data") u8 lbl_3_data_5150[16] __attribute__((aligned(8))) = {0x52, 0x69, 0x6D, 0x75, 0x6F, 0x76, 0x69, 0x20, 0x73, 0x69, 0x6D, 0x62, 0x6F, 0x6C, 0x6F, 0x3F};
#pragma explicit_zero_data reset
#else
/* the string continues in the next object (1 byte(s) of it here, up to its NUL): the host reads it whole */
char lbl_3_data_5150[17] __attribute__((aligned(8))) = "Rimuovi simbolo\077\000";
#endif

