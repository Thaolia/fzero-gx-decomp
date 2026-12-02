#ifndef DATA_LBL_1_DATA_2CC30_H
#define DATA_LBL_1_DATA_2CC30_H

#include "types.h"

/* background.c's motion block: the model lists fn_1_9CF78 walks (NULL-terminated), then the
 * strings fn_1_9D420 formats the skeleton and motion file names with. */
typedef struct BgMotionNames {
    void *groups[2];
    char motion[8];
    char skl0[8];
    char skl[8];
    char skl_path[8];
    char mta_path[12];
    char up[4];
} Data_lbl_1_data_2CC30;
extern Data_lbl_1_data_2CC30 lbl_1_data_2CC30;

#endif
