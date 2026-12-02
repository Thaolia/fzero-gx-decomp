#ifndef DATA_LBL_8012AA50_H
#define DATA_LBL_8012AA50_H

#include "types.h"

typedef struct {
    void (*at_0)(void);
    u32 at_4;
    uptr at_8;  /* OSResetFunctionInfo next */
    uptr at_C;  /* OSResetFunctionInfo prev */
} Data_lbl_8012AA50;
extern Data_lbl_8012AA50 lbl_8012AA50;

#endif
