#ifndef SOFDEC_SFD_PTS_H
#define SOFDEC_SFD_PTS_H

#include "types.h"
#include "layout_check.h"

/* One entry of a buffer's PTS queue (fn_12_2CF20 appends, fn_12_2CDD0 looks up by address): the
 * presentation time stamp, the address of the data it stamps in the ring buffer and the length.
 * Retail's address is a 32-bit word; the host entry holds a real pointer, so it is larger there
 * and every stride is sizeof. */
typedef struct SfdPtsEntry {
    s32 pts;
    uptr address;
    s32 length;
} SfdPtsEntry;

CHECK_SIZE(SfdPtsEntry, 0xC);

#endif
