#ifndef DATA_LBL_801322D0_H
#define DATA_LBL_801322D0_H

#include "types.h"

/* Reserved interface slots: pointer-sized, as the readers declare them. */
typedef struct {
    void *at_0;
    void *at_4;
    void *at_8;
    void (*at_C)(void);
    void (*at_10)(void);
    void (*at_14)(void);
    void (*at_18)(void);
    void (*at_1C)(void);
    void (*at_20)(void);
    void (*at_24)(void);
    void (*at_28)(void);
    void (*at_2C)(void);
} Data_lbl_801322D0;
extern Data_lbl_801322D0 lbl_801322D0;

#endif
