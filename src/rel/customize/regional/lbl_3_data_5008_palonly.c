/* PAL fragment (M-160, pal_split): the PAL-only .data run 0x5008..0x50C8 of customize, PAL retail bytes written as C
   (strings, pointer tables with the retail relocation targets, raw gap objects); data scaffold, not game code.
   Placed by `pal_split` (explicit PAL addresses): no USA counterpart. */
#include "types.h"


extern char lbl_3_data_5044[52];
extern char lbl_3_data_5078[40];
extern char lbl_3_data_50A0[40];

#pragma explicit_zero_data on
__declspec(section ".data") u8 fzgx_gap_c5008[60] __attribute__((aligned(8))) = {0x65, 0x20, 0x64, 0x69, 0x65, 0x20, 0x53, 0x74, 0x65, 0x6C, 0x6C, 0x65, 0x2C, 0x20, 0x61, 0x6E, 0x20, 0x64, 0x65, 0x72, 0x20, 0x64, 0x61, 0x73, 0x20, 0x41, 0x62, 0x7A, 0x65, 0x69, 0x63, 0x68, 0x65, 0x6E, 0x20, 0x61, 0x6E, 0x67, 0x65, 0x62, 0x72, 0x61, 0x63, 0x68, 0x74, 0x20, 0x77, 0x65, 0x72, 0x64, 0x65, 0x6E, 0x20, 0x73, 0x6F, 0x6C, 0x6C, 0x21, 0x00, 0x00};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_5044[52] __attribute__((aligned(4))) = "S\351lectionnez le fichier o\371 enregistrer l'embl\350me.\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_5078[40] __attribute__((aligned(8))) = "Elige un lugar para colocar el escudo.\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_50A0[40] __attribute__((aligned(8))) = "Seleziona dove applicare il simbolo.\000\000\000\000";
#pragma explicit_zero_data reset

