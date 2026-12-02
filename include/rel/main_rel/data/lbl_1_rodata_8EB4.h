#ifndef DATA_LBL_1_RODATA_8EB4_H
#define DATA_LBL_1_RODATA_8EB4_H

#include "types.h"

/* Five records of {s16 first; u16 pad; six pointers}: the head word is two halves, not a u32, so the
   value is the same big-endian bytes on a little-endian host, and the record is the 0x38-byte entry
   fn_1_13F72C reads when pointers are 8 bytes wide. */
typedef struct {
    s16 first;
    u16 pad;
} Data_lbl_1_rodata_8EB4_Head;

typedef struct {
    Data_lbl_1_rodata_8EB4_Head at_0;
    u8 *at_4;
    u8 *at_8;
    u8 *at_C;
    u8 *at_10;
    u8 *at_14;
    u8 *at_18;
    Data_lbl_1_rodata_8EB4_Head at_1C;
    u8 *at_20;
    u8 *at_24;
    u8 *at_28;
    u8 *at_2C;
    u8 *at_30;
    u8 *at_34;
    Data_lbl_1_rodata_8EB4_Head at_38;
    u8 *at_3C;
    u8 *at_40;
    u8 *at_44;
    u8 *at_48;
    u8 *at_4C;
    u8 *at_50;
    Data_lbl_1_rodata_8EB4_Head at_54;
    u8 *at_58;
    u8 *at_5C;
    u8 *at_60;
    u8 *at_64;
    u8 *at_68;
    u8 *at_6C;
    Data_lbl_1_rodata_8EB4_Head at_70;
    u8 *at_74;
    u8 *at_78;
    u8 *at_7C;
    u8 *at_80;
    u8 *at_84;
    u8 *at_88;
} Data_lbl_1_rodata_8EB4;
extern const Data_lbl_1_rodata_8EB4 lbl_1_rodata_8EB4;

#endif
