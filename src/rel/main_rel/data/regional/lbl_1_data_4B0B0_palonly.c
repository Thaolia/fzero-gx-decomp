/* PAL fragment (M-160, pal_split): the PAL-only .data run 0x4B0B0..0x4B198 of main_rel, PAL retail bytes written as C
   (strings, pointer tables with the retail relocation targets, raw gap objects); data scaffold, not game code.
   Placed by `pal_split` (explicit PAL addresses): no USA counterpart. */
#include "types.h"


extern char lbl_1_data_4B0B0[60];
extern char lbl_1_data_4B0EC[56];
extern char lbl_1_data_4B124[76];
#ifdef __MWERKS__
extern u8 lbl_1_data_4B170[40];
#else
extern char lbl_1_data_4B170[42];
#endif

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4B0B0[60] __attribute__((aligned(8))) = "Versuche auf dieser Strecke so oft wie m\366glich zu springen!\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4B0EC[56] __attribute__((aligned(4))) = "Faites le plus de sauts possible pour gagner du temps. \000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4B124[76] __attribute__((aligned(4))) = "\241S\341cale el m\341ximo partido a las plataformas de salto que ir\341s encontrado!\000\000\000";
#pragma explicit_zero_data reset

#ifdef __MWERKS__
#pragma explicit_zero_data on
__declspec(section ".data") u8 lbl_1_data_4B170[40] __attribute__((aligned(8))) = {0x55, 0x73, 0x61, 0x20, 0x6C, 0x65, 0x20, 0x70, 0x65, 0x64, 0x61, 0x6E, 0x65, 0x20, 0x64, 0x69, 0x20, 0x73, 0x61, 0x6C, 0x74, 0x6F, 0x20, 0x6C, 0x75, 0x6E, 0x67, 0x6F, 0x20, 0x69, 0x6C, 0x20, 0x70, 0x65, 0x72, 0x63, 0x6F, 0x72, 0x73, 0x6F};
#pragma explicit_zero_data reset
#else
/* the string continues in the next object (2 byte(s) of it here, up to its NUL): the host reads it whole */
char lbl_1_data_4B170[42] __attribute__((aligned(8))) = "Usa le pedane di salto lungo il percorso!\000";
#endif

