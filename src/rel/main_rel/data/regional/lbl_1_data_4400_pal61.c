/* PAL fragment (r810 round 6 lot 61): PAL retail bytes 44A0..44C0 of the main_rel .data, written as C data
   (strings, pointer tables with the retail relocation targets, raw gap objects); data scaffold, not game code. */
#include "types.h"


extern char lbl_1_data_43B8[];
#ifdef __MWERKS__
extern char lbl_1_data_4464[];
extern char lbl_1_data_446C[];
#else
/* the retail labels of the objects "JUMP" and "ENEMYHIT" that the PAL data unit builds from the USA C under their USA names */
extern char lbl_1_data_43C4[];
extern char lbl_1_data_43CC[];
#define lbl_1_data_4464 lbl_1_data_43C4
#define lbl_1_data_446C lbl_1_data_43CC
#endif
extern char lbl_1_data_43D8[];
extern char lbl_1_data_43E0[];
extern char lbl_1_data_43EC[];
extern char lbl_1_data_43F4[];
extern char lbl_1_data_43FC[];
extern u8 *lbl_1_data_4400[8];

#pragma explicit_zero_data on
__declspec(section ".data") u8 *lbl_1_data_4400[8] __attribute__((aligned(8))) = {
    (u8 *)&lbl_1_data_43B8, (u8 *)&lbl_1_data_4464, (u8 *)&lbl_1_data_446C, (u8 *)&lbl_1_data_43D8,
    (u8 *)&lbl_1_data_43E0, (u8 *)&lbl_1_data_43EC, (u8 *)&lbl_1_data_43F4, (u8 *)&lbl_1_data_43FC,
};
#pragma explicit_zero_data reset

