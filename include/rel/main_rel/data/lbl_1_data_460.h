#ifndef DATA_LBL_1_DATA_460_H
#define DATA_LBL_1_DATA_460_H

#include "types.h"

/* One table entry: a 0x20-byte name and handler slots; the retail stride is 0x30 (32-bit pointers). */
typedef struct {
    char name[0x20];
    void (*at_20)(void);
    void (*at_24)(void);
    void (*at_28)(void);
    void (*at_2C)(void);
} Data_lbl_1_data_460_Entry;
extern Data_lbl_1_data_460_Entry lbl_1_data_460[18];

#endif
