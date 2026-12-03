#ifndef REL_MAIN_REL_TRACK_QUERY_H
#define REL_MAIN_REL_TRACK_QUERY_H

#include "types.h"
#include "fzgx_layout.h"
#include "layout_check.h"

/* Hand-owned: the track-query record of a machine (CarBody::unk_488[0..3]). fn_1_2277C allocates
 * four of them per body, fn_1_235C8 clears one and points its two cursors into data. Retail size
 * 0xC0; the allocator must use sizeof, since the two pointers widen on LP64. */
/* data holds two hit records (count, flags, four node pointers, four f32, four u32 flags, four ids): 0x5C bytes
 * each in retail; the node pointers widen on the host, which makes a record 0x70 bytes. The second record
 * starts at data[TRACK_QUERY_REC1]. */
#if FZGX_RETAIL_LAYOUT
#define TRACK_QUERY_REC1 0x5C
#define TRACK_QUERY_DATA_SIZE 0xB8
#else
#define TRACK_QUERY_REC1 0x70
#define TRACK_QUERY_DATA_SIZE 0xE0
#endif

typedef struct TrackQuery {
    u8 *unk_0;      /* &data[0] */
    u8 *unk_4;      /* &data[TRACK_QUERY_REC1] */
    u8 data[TRACK_QUERY_DATA_SIZE];
} TrackQuery;

/* One hit record of data (coli.c's Rec_19AE0 and its siblings are views of it). */
typedef struct TrackQueryHit {
    s32 count;
    u8 pad_4[4];
    u32 unk_8;
    u8 pad_C[0xC];
    u32 unk_18;
    void *nodes[4];
    f32 unk_2C[4];
    u32 unk_3C[4];
    s32 unk_4C[4];
} TrackQueryHit;

#if FZGX_RETAIL_LAYOUT
CHECK_SIZE(TrackQuery, 0xC0);
CHECK_SIZE(TrackQueryHit, 0x5C);
#else
_Static_assert(sizeof(TrackQueryHit) == TRACK_QUERY_REC1, "TrackQueryHit stride");
_Static_assert(sizeof(TrackQuery) == 2 * sizeof(void *) + 2 * TRACK_QUERY_REC1, "TrackQuery size");
#endif

#endif
