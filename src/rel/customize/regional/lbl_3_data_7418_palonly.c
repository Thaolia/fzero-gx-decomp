/* PAL fragment (M-160, pal_split): the PAL-only .data run 0x7418..0x74A0 of customize, PAL retail bytes written as C
   (strings, pointer tables with the retail relocation targets, raw gap objects); data scaffold, not game code.
   Placed by `pal_split` (explicit PAL addresses): no USA counterpart. */
#include "types.h"


extern char lbl_3_data_7418[32];
extern char lbl_3_data_7438[36];
extern char lbl_3_data_745C[32];
#ifdef __MWERKS__
extern u8 lbl_3_data_747C[36];
#else
extern char lbl_3_data_747C[37];
#endif

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_7418[32] __attribute__((aligned(8))) = "Original-Zubeh\366r erh\344ltlich!\000\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_7438[36] __attribute__((aligned(8))) = "El\351ments personnalis\351s disponibles!\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_3_data_745C[32] __attribute__((aligned(4))) = "\241Consigue m\363dulos originales!\000\000\000";
#pragma explicit_zero_data reset

#ifdef __MWERKS__
#pragma explicit_zero_data on
__declspec(section ".data") u8 lbl_3_data_747C[36] __attribute__((aligned(4))) = {0x44, 0x69, 0x73, 0x70, 0x6F, 0x6E, 0x69, 0x62, 0x69, 0x6C, 0x69, 0x20, 0x50, 0x65, 0x7A, 0x7A, 0x69, 0x20, 0x56, 0x65, 0x74, 0x74, 0x75, 0x72, 0x61, 0x20, 0x4F, 0x72, 0x69, 0x67, 0x69, 0x6E, 0x61, 0x6C, 0x69, 0x21};
#pragma explicit_zero_data reset
#else
/* the string continues in the next object (1 byte(s) of it here, up to its NUL): the host reads it whole */
char lbl_3_data_747C[37] __attribute__((aligned(4))) = "Disponibili Pezzi Vettura Originali!\000";
#endif

