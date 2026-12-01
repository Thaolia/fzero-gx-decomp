#ifndef REL_CUSTOMIZE_CUSTOMIZE_FILES_H
#define REL_CUSTOMIZE_CUSTOMIZE_FILES_H

#include "types.h"

/* Hand-owned: lbl_3_data_1134 (.data 0xA0), the garage's pattern tables and file names. Blocks
 * that address it from the .data base use its PowerPC offsets (0x28 table_count, 0x30 and 0x4C
 * the archives, 0x9C the shift that selects a part's mask bit); everywhere else names the
 * members, since the pointers widen on LP64. Defined in _prolog.c (fn_3_15A0's block). */
typedef struct {
    u8 *tables[10];
    s32 table_count;
    u8 **table_list;
    char vehicle_archive[28];
    char parts_archive[32];
    char stage_tpl_format[20];
    char stage_dir[8];
    char stage_gma_format[20];
    s16 at_9C;
    s16 at_9E;
} Data_lbl_3_data_1134;

extern Data_lbl_3_data_1134 lbl_3_data_1134;

#endif  // REL_CUSTOMIZE_CUSTOMIZE_FILES_H
