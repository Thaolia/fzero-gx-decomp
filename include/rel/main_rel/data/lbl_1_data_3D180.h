#ifndef DATA_LBL_1_DATA_3D180_H
#define DATA_LBL_1_DATA_3D180_H

#include "types.h"

/* Every slot is a pointer on the console; the NULL ones are pointer slots too (a u32 would be
   half a pointer on a 64-bit host). */
typedef struct {
    u8 *at_0;
    u8 *at_4;
    u8 *at_8;
    u8 *at_C;
    u8 *at_10;
    u8 *at_14;
    u8 *at_18;
    u8 *at_1C;
    u8 *at_20;
    u8 *at_24;
    u8 *at_28;
    u8 *at_2C;
    u8 *at_30;
    u8 *at_34;
    u8 *at_38;
    u8 *at_3C;
    u8 *at_40;
    u8 *at_44;
    u8 *at_48;
    u8 *at_4C;
    u8 *at_50;
    u8 *at_54;
    u8 *at_58;
    u8 *at_5C;
    u8 *at_60;
    u8 *at_64;
    u8 *at_68;
    u8 *at_6C;
    u8 *at_70;
    u8 *at_74;
    u8 *at_78;
    u8 *at_7C;
    u8 *at_80;
    u8 *at_84;
    u8 *at_88;
    u8 *at_8C;
    u8 *at_90;
    u8 *at_94;
    u8 *at_98;
    u8 *at_9C;
    u8 *at_A0;
    u8 *at_A4;
    u8 *at_A8;
    u8 *at_AC;
} Data_lbl_1_data_3D180;
extern Data_lbl_1_data_3D180 lbl_1_data_3D180;

#endif
