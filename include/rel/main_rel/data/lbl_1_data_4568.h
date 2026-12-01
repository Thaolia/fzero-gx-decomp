#ifndef DATA_LBL_1_DATA_4568_H
#define DATA_LBL_1_DATA_4568_H

#include "types.h"

typedef struct {
    char at_0[12];
    u8 *at_C;
    u8 *at_10;
    u8 *at_14;
    u8 *at_18;
    u8 *at_1C;
    u8 *at_20;
    u8 *at_24;
    /* strings: "\x81\xF4%s", the credit names, the livecam file names (fn_1_F6A8) */
    char at_28[0x1C4];
} Data_lbl_1_data_4568;
extern Data_lbl_1_data_4568 lbl_1_data_4568;

#endif
