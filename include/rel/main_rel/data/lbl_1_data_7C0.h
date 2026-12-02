#ifndef DATA_LBL_1_DATA_7C0_H
#define DATA_LBL_1_DATA_7C0_H

#include "types.h"

/* One table entry: a 0x20-byte name and handler slots; the retail stride is 0x2C (32-bit pointers). */
typedef struct {
    char name[0x20];
    void (*at_20)(void);
    void (*at_24)(void);
    void (*at_28)(void);
} Data_lbl_1_data_7C0_Entry;
extern Data_lbl_1_data_7C0_Entry lbl_1_data_7C0[200];

#endif
