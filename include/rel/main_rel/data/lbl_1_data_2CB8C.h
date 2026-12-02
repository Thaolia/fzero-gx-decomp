#ifndef DATA_LBL_1_DATA_2CB8C_H
#define DATA_LBL_1_DATA_2CB8C_H

#include "types.h"
#include "rel/main_rel/coli_course.h"

/* four course elements and the group record that addresses them (ColiGroup 0x41, 4, elems, 0) */
typedef struct {
    ColiElem elems[4];
    ColiGroup group;
} Data_lbl_1_data_2CB8C;
extern Data_lbl_1_data_2CB8C lbl_1_data_2CB8C;

#endif
