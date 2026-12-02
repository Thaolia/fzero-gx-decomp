#ifndef REL_MAIN_REL_TRACK_QUERY_H
#define REL_MAIN_REL_TRACK_QUERY_H

#include "types.h"
#include "fzgx_layout.h"
#include "layout_check.h"

/* Hand-owned: the track-query record of a machine (CarBody::unk_488[0..3]). fn_1_2277C allocates
 * four of them per body, fn_1_235C8 clears one and points its two cursors into data. Retail size
 * 0xC0; the allocator must use sizeof, since the two pointers widen on LP64. */
typedef struct TrackQuery {
    u8 *unk_0;      /* &data[0] */
    u8 *unk_4;      /* &data[0x5C] */
    u8 data[0xB8];
} TrackQuery;

#if FZGX_RETAIL_LAYOUT
CHECK_SIZE(TrackQuery, 0xC0);
#endif

#endif
