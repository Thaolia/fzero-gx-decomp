#ifndef SOFDEC_SFMPV_WORK_H
#define SOFDEC_SFMPV_WORK_H

#include "types.h"
#include "fzgx_layout.h"
#include "layout_check.h"
#include "sofdec/mpv_context.h"
#include "sofdec/sfd_mpv_defaults.h"
#include "sofdec/sfd_movie.h"

/* Hand-owned: the Sfmpv work, embedded in the movie object (sfd_movie.h). It holds the MPV decoder, the description copied from
 * the defaults (fn_12_26D68), the frame planes and the 16 frames the decoder fills. */
typedef struct SfdMpvPictureUserData {
    void *buffer;
    int size;
} SfdMpvPictureUserData;

typedef struct SfmpvFrame {
    int state;                              /* 0x00: 0 free, 1 taken, 2 and 4 ready, see fn_12_2AAD4 */
    u8 *frame_buffer;                       /* 0x04 */
    int display_time_value;                 /* 0x08 */
    int display_time_scale;                 /* 0x0C */
    int decoded_dct_count;                  /* 0x10 */
    int skipped_dct_count;                  /* 0x14 */
    int picture_order;                      /* 0x18 */
    int field_4C;                           /* 0x1C */
    int field_50;                           /* 0x20 */
    SfdMpvPictureUserData *picture_user_buffer; /* 0x24 */
    MPVPictureAttributes picture;           /* 0x28 */
} SfmpvFrame;

/* The picture user data queue (fn_12_2A434): `buffer`/`size` are what the decoder fills. */
typedef struct SfmpvPictureQueue {
    void *source;                           /* 0x8B8 */
    int count;
    int capacity;
    void *buffer;
    int size;
    SfdMpvPictureUserData entries[16];      /* 0x8CC */
} SfmpvPictureQueue;

typedef struct SfmpvPtsEntry {
    int field_00;
    int field_04;
    int field_08;
} SfmpvPtsEntry;

typedef struct SfmpvWork {
    MPVContext_u1 *decoder;                 /* 0x000 */
    SfdMpvInfo info;                        /* 0x004 */
    u8 *pair[2];                            /* 0x028 */
    u8 *bufs[16];                           /* 0x030 */
    SfmpvFrame *current_frame;              /* 0x070 */
    int state;                              /* 0x074 */
    int field_78;                           /* 0x078 */
    int field_7C;                           /* 0x07C */
    int field_80;                           /* 0x080 */
    int field_84;                           /* 0x084 */
    int concat_count;                       /* 0x088 */
    MPVPictureAttributes picture;           /* 0x08C */
    int group_count;                        /* 0x0DC */
    int group_changed;                      /* 0x0E0 */
    int field_E4;
    int field_E8;
    int field_EC;
    int field_F0;
    SfmpvPtsEntry pts_entry;                /* 0x0F4 */
    u32 plane_index[2];                     /* 0x100 */
    MPVPlaneSet planes[2];                  /* 0x108 */
    SfmpvFrame *reference_frames[2];        /* 0x128 */
    SfmpvFrame *pending_frame;              /* 0x130 */
    int frame_count;                        /* 0x134 */
    SfmpvFrame frames[16];                  /* 0x138 */
    SfmpvPictureQueue user_queue;           /* 0x8B8 */
} SfmpvWork;

CHECK_SIZE(SfmpvFrame, 0x78);
CHECK_SIZE(SfmpvWork, SFD_MOVIE_MPV_SIZE);
CHECK_OFFSET(SfmpvWork, info, 0x04);
CHECK_OFFSET(SfmpvWork, pair, 0x28);
CHECK_OFFSET(SfmpvWork, bufs, 0x30);
CHECK_OFFSET(SfmpvWork, current_frame, 0x70);
CHECK_OFFSET(SfmpvWork, state, 0x74);
CHECK_OFFSET(SfmpvWork, field_84, 0x84);
CHECK_OFFSET(SfmpvWork, picture, 0x8C);
CHECK_OFFSET(SfmpvWork, group_count, 0xDC);
CHECK_OFFSET(SfmpvWork, pts_entry, 0xF4);
CHECK_OFFSET(SfmpvWork, plane_index, 0x100);
CHECK_OFFSET(SfmpvWork, planes, 0x108);
CHECK_OFFSET(SfmpvWork, reference_frames, 0x128);
CHECK_OFFSET(SfmpvWork, pending_frame, 0x130);
CHECK_OFFSET(SfmpvWork, frame_count, 0x134);
CHECK_OFFSET(SfmpvWork, frames, 0x138);
CHECK_OFFSET(SfmpvWork, user_queue, 0x8B8);
CHECK_OFFSET(SfmpvWork, user_queue.entries, 0x8CC);

#if !FZGX_RETAIL_LAYOUT
/* the host storage in SfdMovie must hold the widened work */
typedef char SfmpvHostSizeCheck[sizeof(SfmpvWork) <= SFD_MOVIE_MPV_HOST_SLOTS * sizeof(void *) ? 1 : -1];
#endif

#endif
