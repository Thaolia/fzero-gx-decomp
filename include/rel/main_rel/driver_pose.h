#ifndef REL_MAIN_REL_DRIVER_POSE_H
#define REL_MAIN_REL_DRIVER_POSE_H

#include "types.h"

/* Hand-owned: the default pilot poses lbl_1_data_345D4 (44 entries of 0x5C bytes). fn_1_A7B5C reads them through
 * its own views as native s16/f32, so the data must hold native numbers on the host (a disc-order byte list read as
 * s16/f32 gives garbage poses). The extern in the generated driver.h names only the table struct; driver.c includes
 * this file for the definition. */
struct DriverPose {
    s16 angle[13];
    s16 pad_1A;
    f32 pos[16];
};

struct DriverPoseTable {
    struct DriverPose entry[44];
};

#endif
