/* PAL fragment (M-160, pal_split): the PAL-only .data run 0x4F58..0x4FC0 of customize, PAL retail bytes written as C
   (strings, pointer tables with the retail relocation targets, raw gap objects); data scaffold, not game code.
   Placed by `pal_split` (explicit PAL addresses): no USA counterpart. */
#include "types.h"


extern char lbl_3_data_4F58[28];
extern char lbl_3_data_4F74[28];
extern char lbl_3_data_4F90[20];
#ifdef __MWERKS__
extern u8 lbl_3_data_4FA4[28];
#else
extern char lbl_3_data_4FA4[30];
#endif

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_4F58[28] __attribute__((aligned(8))) = "Abzeichen wird geladen...\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_4F74[28] __attribute__((aligned(4))) = "Chargement de l'embl\350me...\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_4F90[20] __attribute__((aligned(8))) = "Cargando escudo...\000\000";
#pragma explicit_zero_data reset

#ifdef __MWERKS__
#pragma explicit_zero_data on
__declspec(section ".data") u8 lbl_3_data_4FA4[28] __attribute__((aligned(4))) = {0x43, 0x61, 0x72, 0x69, 0x63, 0x61, 0x6D, 0x65, 0x6E, 0x74, 0x6F, 0x20, 0x53, 0x69, 0x6D, 0x62, 0x6F, 0x6C, 0x6F, 0x20, 0x69, 0x6E, 0x20, 0x63, 0x6F, 0x72, 0x73, 0x6F};
#pragma explicit_zero_data reset
#else
/* the string continues in the next object (2 byte(s) of it here, up to its NUL): the host reads it whole */
char lbl_3_data_4FA4[30] __attribute__((aligned(4))) = "Caricamento Simbolo in corso\205\000";
#endif

