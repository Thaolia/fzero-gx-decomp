#ifndef SOFDEC_SFD_TRANSPORT_H
#define SOFDEC_SFD_TRANSPORT_H

#include "types.h"
#include "fzgx_layout.h"
#include "layout_check.h"
#include "sofdec/sfd_adxt.h"
#include "sofdec/sj.h"

/* Hand-owned: the parts of the Sofdec movie object (SfdMovie, sfd_movie.h) that hold pointers next
 * to integers, in the scheme sfd_movie.h describes: retail's words stay in the body at retail's
 * offsets, a pointer slot is unused 4-byte padding there, and the pointers live in
 * SfdMovie.host.
 *
 * Transports: 9 entries of 0x44 bytes at 0x1AA0 (SFD_TRANSPORT_*). Entry n is the n-th output of
 * the transport setup (0 input, 1 demux, 2 video decoder, 3 audio decoder, 7 audio output, 8
 * user output); `context` is the object the transport created for itself (always embedded in the
 * movie object: the Sfmps work for 1, the Sfmpv work for 2, the ADXT work for 3, the ADXT ops for
 * 7), `interface` the table of its functions (init, finish, ... see the SfdTransportInterface
 * copies in the sfd_*.c views) taken from the setup by fn_12_2F63C.
 *
 * Buffers: 8 entries of 0x74 bytes at 0x1140 (SFD_BUFFER_*), created by fn_12_22954: 0..2 rings
 * of stream joints, 3 and 5 video frame stores, 4 and 6 audio, 7 the user output channels. */

#define SFD_TRANSPORT_BASE 0x1AA0
#define SFD_TRANSPORT_COUNT 9
#define SFD_TRANSPORT_SIZE 0x44

#define SFD_BUFFER_BASE 0x1140
#define SFD_BUFFER_COUNT 8
#define SFD_BUFFER_SIZE 0x74

#define SFD_MOVIE_ADXT_WORK_STORAGE 0x280C
#define SFD_MOVIE_SEEK_STATE 0x2908

/* A pointer-sized member that is a 4-byte slot at retail's layout; elsewhere an unused word whose
 * pointer is in SfdMovie.host (naming it by mistake does not compile). */
#if FZGX_RETAIL_LAYOUT
#define SFD_SLOT(type, name) type name
#else
#define SFD_SLOT(type, name) u32 name##_slot
#endif

typedef struct SfdTransportBody {
    int prepared;                       /* 0x00 */
    int terminated;                     /* 0x04 */
    SFD_SLOT(void *, context);          /* 0x08 */
    SFD_SLOT(const void *, interface);  /* 0x0C */
    int parameter_10;
    int parameter_14;
    int parameter_18;
    int buffer_output3;                 /* 0x1C */
    int state;                          /* 0x20 */
    unsigned char unknown_24[0x20];
} SfdTransportBody;

/* What a buffer's work area holds depends on its storage_mode; `work` is a union of the views. */
typedef struct SfdBufferPtsQueueBody {
    SFD_SLOT(void *, entries);
    int capacity;
    int count;
    int write_index;
    int read_index;
} SfdBufferPtsQueueBody;

typedef struct SfdBufferRingBody {
    int kind;                               /* 0x00 */
    SFD_SLOT(void *, stream_joint);         /* 0x04 */
    SFD_SLOT(unsigned char *, buffer);      /* 0x08 */
    int buffer_size;                        /* 0x0C */
    int extra_size;                         /* 0x10 */
    int field_14;                           /* 0x14 */
    SFD_SLOT(unsigned char *, delimiter_position); /* 0x18 */
    SFD_SLOT(unsigned char *, delimiter_end);      /* 0x1C */
    int write_total;                        /* 0x20 */
    int read_total;                         /* 0x24 */
    SfdBufferPtsQueueBody pts_queue;        /* 0x28 */
} SfdBufferRingBody;

typedef struct SfdBufferVideoBody {
    SFD_SLOT(unsigned char *, buffer);
    int buffer_size;
    int reserved_08;
    int reserved_0C;
    SFD_SLOT(void *, video_frames);
} SfdBufferVideoBody;

typedef struct SfdBufferAudioBody {
    SFD_SLOT(unsigned char *, buffer);
    int buffer_size;
    int reserved[7];
    int reserved_tail[3];
} SfdBufferAudioBody;

typedef struct SfdBufferChannelBody {
    SFD_SLOT(void *, stream_joint);
    SFD_SLOT(void *, handle_callback);
    SFD_SLOT(void *, object_callback);
    SFD_SLOT(void *, object);
} SfdBufferChannelBody;

typedef union SfdBufferWorkBody {
    SfdBufferRingBody ring;
    SfdBufferVideoBody video;
    SfdBufferAudioBody audio;
    SfdBufferChannelBody user_channels[3];
} SfdBufferWorkBody;

typedef struct SfdBufferBody {
    int storage_mode;                   /* 0x00 */
    int active;                         /* 0x04 */
    int prepared;                       /* 0x08 */
    int terminated;                     /* 0x0C */
    SfdBufferWorkBody work;             /* 0x10 */
    int input_transport;                /* 0x4C */
    int output_transport;               /* 0x50 */
    int reserved_54[8];
} SfdBufferBody;

/* A user output channel as the code that sets and gets it sees it (sfd_uo.c, sfd_mps.c); the
 * callbacks take the movie object and the object the user registered. */
typedef void (*SfdBufferHandleCallbackFn)(void *handle, int stream_index);
typedef void (*SfdBufferObjectCallbackFn)(void *object, int stream_index);

typedef struct SfdUserChannel {
    void *stream_joint;
    SfdBufferHandleCallbackFn handle_callback;
    SfdBufferObjectCallbackFn object_callback;
    void *object;
} SfdUserChannel;

/* One of the 16 video frame records (0x5C bytes) of the video decoder buffers (fn_12_269E4 fills
 * one and hands out the address of `width`; fn_12_2692C releases it). Retail keeps them in the
 * movie body from 0x14E0; elsewhere they are in SfdMovie.host, with the two pointers the record
 * holds (the frame buffer and the picture user data) in members of their own after the words,
 * reached from the handed-out address by SFD_VIDEO_FRAME_OF. */
typedef struct SfdVideoFrameRecord {
    int state;                          /* 0x00: 1 while handed out */
    int width;                          /* 0x04 */
    int height;
    int macroblocks_per_row;
    int macroblock_rows;
    int picture_type;
    int display_time_value;
    int display_time_scale;
    int field_20;
    SFD_SLOT(unsigned char *, frame_buffer);           /* 0x24 */
    int decoded_dct_count;
    int skipped_dct_count;
    int picture_order;
    int field_34;
    int field_38;
    SFD_SLOT(void *, picture_user_buffer);             /* 0x3C */
    int picture_field_34;
    int picture_field_38;
    int picture_field_3C;
    int picture_field_40;
    int picture_field_44;
    int picture_field_48;
    int picture_field_4C;               /* 0x58 */
#if !FZGX_RETAIL_LAYOUT
    unsigned char *frame_buffer;
    void *picture_user_buffer;
#endif
} SfdVideoFrameRecord;
#define SFD_VIDEO_FRAME_COUNT 16
#define SFD_VIDEO_FRAME_BODY_SIZE 0x5C
/* The record whose `width` member is at `payload`, the address fn_12_269E4 hands out. */
#define SFD_VIDEO_FRAME_OF(payload) ((SfdVideoFrameRecord *)((unsigned char *)(payload) - 4))
#if FZGX_RETAIL_LAYOUT
CHECK_SIZE(SfdVideoFrameRecord, SFD_VIDEO_FRAME_BODY_SIZE);
CHECK_OFFSET(SfdVideoFrameRecord, frame_buffer, 0x24);
CHECK_OFFSET(SfdVideoFrameRecord, picture_user_buffer, 0x3C);
#endif

/* The pointers of one buffer and of one transport, in SfdMovie.host. */
typedef struct SfdBufferHost {
    void *stream_joint;                 /* ring */
    unsigned char *buffer;              /* ring, video and audio: the memory they manage */
    unsigned char *delimiter_position;  /* ring */
    unsigned char *delimiter_end;       /* ring */
    void *pts_entries;                  /* ring: the PTS queue's array */
    void *video_frames;                 /* video */
    SfdUserChannel channels[3];       /* user output */
} SfdBufferHost;

typedef struct SfdTransportHost {
    void *context;
    const void *interface;
} SfdTransportHost;

/* What fn_12_22390 and fn_12_224FC return for a ring: the two stretches of memory (the second is
 * empty unless the ring wraps) and three words they clear. Retail: seven words. */
typedef struct SfdRingChunks {
    unsigned char *data0;
    long len0;
    unsigned char *data1;
    long len1;
    int reserved[3];
} SfdRingChunks;

/* A ring's supply (what fn_12_226D0 takes and fn_12_22954 builds): the first 0x18 bytes of a ring
 * buffer's work. Natural layout; in the movie object the integers are in the body and the two
 * pointers in SfdMovie.host. */
typedef struct SfdSupply {
    int kind;
    void *stream_joint;
    unsigned char *buffer;
    int buffer_size;
    int extra_size;
    int field_14;
} SfdSupply;

/* The buffer part of the create configuration (fn_12_22954, fn_12_2F63C), retail 0x2C bytes. */
typedef struct SfdTransportSetupTable SfdTransportSetupTable;
typedef struct SfdBufferCreateConfig {
    const SfdTransportSetupTable *transport_setup;
    unsigned char *memory;
    int buffer_sizes[7];
    int field_24;
    int ring_alignment;
} SfdBufferCreateConfig;

/* The whole create configuration handed to fn_12_2BCF4 (retail 0x44 bytes): the buffer part, the
 * decoder's limits and the memory the movie object lives in. The movie keeps a copy of it (reset
 * re-creates a movie from it): retail in the first 0x44 bytes of the body, elsewhere in
 * SfdMovie.host with the integer words also stored in the body (SfdCreateConfigBody). */
typedef struct SfdMovieCreateConfig {
    SfdBufferCreateConfig buffer;
    int picture_user_buffer_minimum;
    int maximum_width;
    int maximum_height;
    int video_output_format;
    unsigned char *handle_memory;
    int handle_memory_size;
} SfdMovieCreateConfig;

/* The configuration copy in the movie body (first 0x44 bytes), the words views of the body read:
 * retail's layout with a 4-byte slot where the configuration holds a pointer. */
typedef struct SfdCreateConfigBody {
    SFD_SLOT(const SfdTransportSetupTable *, transport_setup);
    SFD_SLOT(unsigned char *, memory);
    int buffer_sizes[7];
    int field_24;
    int ring_alignment;
    int picture_user_buffer_minimum;
    int maximum_width;
    int maximum_height;
    int video_output_format;
    SFD_SLOT(unsigned char *, handle_memory);
    int handle_memory_size;
} SfdCreateConfigBody;

/* The transport setup (SfdTransportSetup of mwsfdcre.c): the interface of each entry, or null for
 * a transport the movie does not use. It is the first member of the create configuration. */
struct SfdTransportSetupTable {
    const void *entries[SFD_TRANSPORT_COUNT];
};

/* The ADXT transport's work (context of transport 3): the ADX decoder and the stream joint it
 * reads, the decoder parameters, and the playback state. Retail embeds it at 0x280C (0x50 bytes);
 * elsewhere it is in SfdMovie.host. `decoder` is an ADXTHandle, `stream_joint` an SJ. */
typedef void (*SfdAdxtCopyFn)(void *handle, const unsigned char *data, int size, int *consumed);

typedef struct SfdAdxtWork {
    void *decoder;
    void *stream_joint;
    SfdAdxtParameters para;
    int maximum_time_value;
    int maximum_time_scale;
    int paused;
    int discarded_samples;
    int header_inserted;
    int sample_offset;
    SfdAdxtCopyFn copy;
    int seek_depth;
    int server_frequency;
    int copied_bytes;
    int field_4C;
} SfdAdxtWork;

CHECK_SIZE(SfdTransportBody, SFD_TRANSPORT_SIZE);
CHECK_OFFSET(SfdTransportBody, context, 0x08);
CHECK_OFFSET(SfdTransportBody, interface, 0x0C);
CHECK_OFFSET(SfdTransportBody, parameter_10, 0x10);
CHECK_OFFSET(SfdTransportBody, buffer_output3, 0x1C);
CHECK_OFFSET(SfdTransportBody, state, 0x20);
CHECK_SIZE(SfdBufferWorkBody, 0x3C);
CHECK_SIZE(SfdBufferBody, SFD_BUFFER_SIZE);
CHECK_OFFSET(SfdBufferBody, work, 0x10);
CHECK_OFFSET(SfdBufferBody, input_transport, 0x4C);
CHECK_OFFSET(SfdBufferRingBody, pts_queue, 0x28);
CHECK_SIZE(SfdAdxtWork, 0x50);
CHECK_SIZE(SfdRingChunks, 0x1C);
CHECK_SIZE(SfdSupply, 0x18);
CHECK_SIZE(SfdBufferCreateConfig, 0x2C);
CHECK_SIZE(SfdMovieCreateConfig, 0x44);
CHECK_SIZE(SfdCreateConfigBody, 0x44);

/* A buffer seen from the address of its slot-sized stride (movie object + i * SFD_BUFFER_SIZE). */
typedef struct SfdBufferSlotView {
    unsigned char pad[SFD_BUFFER_BASE];
    SfdBufferBody buffer;
} SfdBufferSlotView;

/* Retail's words, in both layouts: the integer members of entry n / buffer i of movie m. */
#define SFD_TRANSPORT(m, n) (((SfdTransportBody *)((u8 *)(m) + SFD_TRANSPORT_BASE))[n])
#define SFD_BUFFER(m, i) (((SfdBufferBody *)((u8 *)(m) + SFD_BUFFER_BASE))[i])

/* The integer members of the buffer whose slot address (movie object + i * SFD_BUFFER_SIZE) is held. */
#define SFD_BUFFER_AT(slot) (((SfdBufferSlotView *)(slot))->buffer)

/* The pointers. The movie object type (sfd_movie.h) must be complete where these are used. */
#if FZGX_RETAIL_LAYOUT
#define SFD_TRANSPORT_CONTEXT(m, n) (SFD_TRANSPORT(m, n).context)
#define SFD_TRANSPORT_INTERFACE(m, n) (SFD_TRANSPORT(m, n).interface)
#define SFD_TRANSPORT_INTERFACE_OF(t, m, n) ((t)->interface)
/* The same buffer pointers for code that already holds the buffer's address (`slot` = the movie
 * object + i * SFD_BUFFER_SIZE; an access `slot + SFD_BUFFER_BASE + off`): retail keeps that
 * address, elsewhere the pointer is looked up by (m, i). */
#define SFD_BUFFER_SJ_R(r, m, i) ((r)->stream_joint)
#define SFD_BUFFER_DELIMITER_R(r, m, i) ((r)->delimiter_position)
#define SFD_BUFFER_DELIMITER_END_R(r, m, i) ((r)->delimiter_end)
#define SFD_BUFFER_SJ_B(b, m, i) ((b)->work.ring.stream_joint)
#define SFD_BUFFER_DATA_B(b, m, i) ((b)->work.ring.buffer)
#define SFD_BUFFER_DELIMITER_B(b, m, i) ((b)->work.ring.delimiter_position)
#define SFD_BUFFER_DELIMITER_END_B(b, m, i) ((b)->work.ring.delimiter_end)
#define SFD_BUFFER_VIDEO_DATA_B(b, m, i) ((b)->work.video.buffer)
#define SFD_BUFFER_VIDEO_FRAMES_B(b, m, i) ((b)->work.video.video_frames)
#define SFD_BUFFER_AUDIO_DATA_B(b, m, i) ((b)->work.audio.buffer)
#define SFD_BUFFER_SJ_OF(slot, m, i) (SFD_BUFFER_AT(slot).work.ring.stream_joint)
#define SFD_BUFFER_DATA_OF(slot, m, i) (SFD_BUFFER_AT(slot).work.ring.buffer)
#define SFD_BUFFER_DELIMITER_OF(slot, m, i) (SFD_BUFFER_AT(slot).work.ring.delimiter_position)
#define SFD_BUFFER_DELIMITER_END_OF(slot, m, i) (SFD_BUFFER_AT(slot).work.ring.delimiter_end)
#define SFD_BUFFER_PTS_ENTRIES_OF(slot, m, i) (SFD_BUFFER_AT(slot).work.ring.pts_queue.entries)
#define SFD_BUFFER_VIDEO_FRAMES_OF(slot, m, i) (SFD_BUFFER_AT(slot).work.video.video_frames)
#define SFD_BUFFER_SJ(m, i) (SFD_BUFFER(m, i).work.ring.stream_joint)
#define SFD_BUFFER_DATA(m, i) (SFD_BUFFER(m, i).work.ring.buffer)
#define SFD_BUFFER_DELIMITER(m, i) (SFD_BUFFER(m, i).work.ring.delimiter_position)
#define SFD_BUFFER_DELIMITER_END(m, i) (SFD_BUFFER(m, i).work.ring.delimiter_end)
#define SFD_BUFFER_PTS_ENTRIES(m, i) (SFD_BUFFER(m, i).work.ring.pts_queue.entries)
#define SFD_BUFFER_VIDEO_DATA(m, i) (SFD_BUFFER(m, i).work.video.buffer)
#define SFD_BUFFER_VIDEO_FRAMES(m, i) (SFD_BUFFER(m, i).work.video.video_frames)
#define SFD_BUFFER_AUDIO_DATA(m, i) (SFD_BUFFER(m, i).work.audio.buffer)
#else
#define SFD_TRANSPORT_CONTEXT(m, n) (((SfdMovie *)(m))->host.transports[n].context)
#define SFD_TRANSPORT_INTERFACE(m, n) (((SfdMovie *)(m))->host.transports[n].interface)
#define SFD_TRANSPORT_INTERFACE_OF(t, m, n) SFD_TRANSPORT_INTERFACE(m, n)
#define SFD_BUFFER_SJ_R(r, m, i) SFD_BUFFER_SJ(m, i)
#define SFD_BUFFER_DELIMITER_R(r, m, i) SFD_BUFFER_DELIMITER(m, i)
#define SFD_BUFFER_DELIMITER_END_R(r, m, i) SFD_BUFFER_DELIMITER_END(m, i)
#define SFD_BUFFER_SJ_B(b, m, i) SFD_BUFFER_SJ(m, i)
#define SFD_BUFFER_DATA_B(b, m, i) SFD_BUFFER_DATA(m, i)
#define SFD_BUFFER_DELIMITER_B(b, m, i) SFD_BUFFER_DELIMITER(m, i)
#define SFD_BUFFER_DELIMITER_END_B(b, m, i) SFD_BUFFER_DELIMITER_END(m, i)
#define SFD_BUFFER_VIDEO_DATA_B(b, m, i) SFD_BUFFER_VIDEO_DATA(m, i)
#define SFD_BUFFER_VIDEO_FRAMES_B(b, m, i) SFD_BUFFER_VIDEO_FRAMES(m, i)
#define SFD_BUFFER_AUDIO_DATA_B(b, m, i) SFD_BUFFER_AUDIO_DATA(m, i)
#define SFD_BUFFER_SJ_OF(slot, m, i) SFD_BUFFER_SJ(m, i)
#define SFD_BUFFER_DATA_OF(slot, m, i) SFD_BUFFER_DATA(m, i)
#define SFD_BUFFER_DELIMITER_OF(slot, m, i) SFD_BUFFER_DELIMITER(m, i)
#define SFD_BUFFER_DELIMITER_END_OF(slot, m, i) SFD_BUFFER_DELIMITER_END(m, i)
#define SFD_BUFFER_PTS_ENTRIES_OF(slot, m, i) SFD_BUFFER_PTS_ENTRIES(m, i)
#define SFD_BUFFER_VIDEO_FRAMES_OF(slot, m, i) SFD_BUFFER_VIDEO_FRAMES(m, i)
#define SFD_BUFFER_SJ(m, i) (((SfdMovie *)(m))->host.buffers[i].stream_joint)
#define SFD_BUFFER_DATA(m, i) (((SfdMovie *)(m))->host.buffers[i].buffer)
#define SFD_BUFFER_DELIMITER(m, i) (((SfdMovie *)(m))->host.buffers[i].delimiter_position)
#define SFD_BUFFER_DELIMITER_END(m, i) (((SfdMovie *)(m))->host.buffers[i].delimiter_end)
#define SFD_BUFFER_PTS_ENTRIES(m, i) (((SfdMovie *)(m))->host.buffers[i].pts_entries)
#define SFD_BUFFER_VIDEO_DATA(m, i) SFD_BUFFER_DATA(m, i)
#define SFD_BUFFER_VIDEO_FRAMES(m, i) (((SfdMovie *)(m))->host.buffers[i].video_frames)
#define SFD_BUFFER_AUDIO_DATA(m, i) SFD_BUFFER_DATA(m, i)
#endif

/* Helpers that retail passes only a buffer's address take, elsewhere, the movie and the index too
 * (to find the host pointers): `fn(SFD_BUFFER_PARAMS body)` called as `fn(SFD_BUFFER_ARGS(m, i) b)`;
 * SFD_BUFFER_INDEX_* when the movie is a parameter anyway. */
#if FZGX_RETAIL_LAYOUT
#define SFD_BUFFER_PARAMS
#define SFD_BUFFER_ARGS(m, i)
#define SFD_BUFFER_INDEX_PARAM
#define SFD_BUFFER_INDEX_ARG(i)
#else
#define SFD_BUFFER_PARAMS SfdMovie *handle, int index,
#define SFD_BUFFER_ARGS(m, i) (SfdMovie *)(m), i,
#define SFD_BUFFER_INDEX_PARAM int index,
#define SFD_BUFFER_INDEX_ARG(i) i,
#endif

/* Channel k of buffer i, by value (the retail copy is a 16-byte struct copy). */
#if FZGX_RETAIL_LAYOUT
#define SFD_BUFFER_CHANNEL(m, i, k) (*(SfdUserChannel *)&SFD_BUFFER(m, i).work.user_channels[k])
#define SFD_BUFFER_CHANNEL_B(b, m, i, k) ((b)->work.user_channels[k])
#else
#define SFD_BUFFER_CHANNEL(m, i, k) (((SfdMovie *)(m))->host.buffers[i].channels[k])
#define SFD_BUFFER_CHANNEL_B(b, m, i, k) SFD_BUFFER_CHANNEL(m, i, k)
#endif

/* The ADXT work (context of transport 3). */
#if FZGX_RETAIL_LAYOUT
#define SFD_MOVIE_ADXT_WORK_STORE(m) (*(SfdAdxtWork *)((u8 *)(m) + SFD_MOVIE_ADXT_WORK_STORAGE))
#else
#define SFD_MOVIE_ADXT_WORK_STORE(m) (((SfdMovie *)(m))->host.adxt_work)
#endif
#define SFD_MOVIE_ADXT_WORK(m) ((SfdAdxtWork *)SFD_TRANSPORT_CONTEXT(m, 3))
#define SFD_MOVIE_SET_ADXT_WORK(m) (SFD_TRANSPORT_CONTEXT(m, 3) = &SFD_MOVIE_ADXT_WORK_STORE(m))

/* The seek source (0x2908): a pointer to the movie object whose timing the seek estimate reads.
 * No code stores it: fn_12_2D450 zeroes the seek state when a movie is created and every other
 * access is a read, so it is always null. */
#if FZGX_RETAIL_LAYOUT
#define SFD_MOVIE_SEEK_SOURCE(m) (*(void **)((u8 *)(m) + SFD_MOVIE_SEEK_STATE))
#else
#define SFD_MOVIE_SEEK_SOURCE(m) (((SfdMovie *)(m))->host.seek_source)
#endif

#endif
