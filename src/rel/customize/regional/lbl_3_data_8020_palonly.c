/* PAL fragment (M-160, pal_split): the PAL-only .data run 0x8020..0x80D0 of customize, PAL retail bytes written as C
   (strings, pointer tables with the retail relocation targets, raw gap objects); data scaffold, not game code.
   Placed by `pal_split` (explicit PAL addresses): no USA counterpart. */
#include "types.h"


extern char lbl_3_data_8020[44];
extern char lbl_3_data_804C[40];
extern char lbl_3_data_8074[52];
#ifdef __MWERKS__
extern u8 lbl_3_data_80A8[40];
#else
extern char lbl_3_data_80A8[42];
#endif

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_8020[44] __attribute__((aligned(8))) = "Zugriff auf die Memory Card (Speicherkarte)\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_804C[40] __attribute__((aligned(4))) = "Acc\350s \340 la Memory Card (carte m\351moire)\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_8074[52] __attribute__((aligned(4))) = "Accediendo a la Memory Card (tarjeta de memoria)\000\000\000\000";
#pragma explicit_zero_data reset

#ifdef __MWERKS__
#pragma explicit_zero_data on
__declspec(section ".data") u8 lbl_3_data_80A8[40] __attribute__((aligned(8))) = {0x41, 0x63, 0x63, 0x65, 0x73, 0x73, 0x6F, 0x20, 0x61, 0x6C, 0x6C, 0x61, 0x20, 0x4D, 0x65, 0x6D, 0x6F, 0x72, 0x79, 0x20, 0x43, 0x61, 0x72, 0x64, 0x20, 0x28, 0x53, 0x63, 0x68, 0x65, 0x64, 0x61, 0x20, 0x4D, 0x65, 0x6D, 0x6F, 0x72, 0x69, 0x61};
#pragma explicit_zero_data reset
#else
/* the string continues in the next object (2 byte(s) of it here, up to its NUL): the host reads it whole */
char lbl_3_data_80A8[42] __attribute__((aligned(8))) = "Accesso alla Memory Card (Scheda Memoria)\000";
#endif

