#ifndef DATA_LBL_3_DATA_3320_H
#define DATA_LBL_3_DATA_3320_H

#include "types.h"

typedef struct {
    char path[0x14];
    u8 *at_14;
    u8 *at_18;
    u8 *at_1C;
    u8 *at_20;
    u8 *at_24;
    u8 *at_28;
    char name[0x14];
} Data_lbl_3_data_3320;
extern Data_lbl_3_data_3320 lbl_3_data_3320;

#endif
