#ifndef DATA_LBL_1_DATA_2A774_H
#define DATA_LBL_1_DATA_2A774_H

#include "types.h"
#include "rel/main_rel/bg_name_rule.h"

/* Eleven name rules and the type 3 terminator (fn_1_9CF78 walks them), then three unused words that
 * end the 0x6C-byte object. */
typedef struct {
    BgNameRule rules[12];
    u32 tail[3];
} Data_lbl_1_data_2A774;
extern Data_lbl_1_data_2A774 lbl_1_data_2A774;

#endif
