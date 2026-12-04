#ifndef SOFDEC_SFD_MOVIE_H
#define SOFDEC_SFD_MOVIE_H

#include "types.h"
#include "fzgx_layout.h"
#include "layout_check.h"
#include "sofdec/sfd_transport.h"

/* Hand-owned: the Sofdec movie object (SfdHandle), 0x29D8 bytes in retail, partially described.
 *
 * Retail's object is a run of 32-bit words addressed by raw offsets from about twenty views
 * (sfd_*.c, mwsfd*.c). Fields that hold a host pointer cannot widen in place without moving every
 * later offset, so the port keeps the body at retail's offsets (pointer slots stay unused 4-byte
 * padding there) and keeps the pointer-bearing objects in `host`, after the body. Only what a
 * member below names has moved; sizeof(SfdMovie) is the allocation size on every target.
 *
 * Moved to `host`: the Sfmps work (0x1AEC pointer, which always points at the storage embedded at
 * 0x1D04, and the storage itself) and the Sfmpv work (0x1B30 pointer, which always points at the
 * storage embedded at 0x1EC0, and the storage itself).
 * Also moved (sfd_transport.h): the pointers of the 9 transports at 0x1AA0 (context, interface; the
 * contexts above are transports 1, 2, 3 and 7), of the 8 buffers at 0x1140 (stream joint, memory,
 * delimiters, user channels), the ADXT work (0x280C) and the seek source (0x2908, never written).
 * Also moved: the user output channels transport 8's context points at (0x28D8, SFD_MOVIE_USER_OUTPUT)
 * and the copy of the create configuration (first 0x44 bytes, SFD_MOVIE_CREATE_CONFIG: its three
 * pointers are in `host`, its integer words are also stored in the body, SfdCreateConfigBody).
 * Also moved: the 16 video frame records (0x14E0, SfdVideoFrameRecord: their frame buffer and picture
 * user data pointers) and the time function table (0xCC0, SFD_MOVIE_TIME_FUNCTION).
 * Still in the body as 32-bit slots although they hold or are used as pointers (need the same
 * treatment): 0x2918... */
typedef struct MpsHandle MpsHandle;

typedef struct SfmpsWork {
    MpsHandle *decoder;
    s32 max_video_bound;
    s32 max_audio_bound;
    s32 video_pts_baseline;
    s32 audio_pts_baseline;
    s32 concat_count;
    s32 previous_video_stream;
    s32 previous_audio_stream;
    s32 first_video_stream;
    s32 first_audio_stream;
    s32 selected_video_id;
    s32 selected_audio_id;
    s32 delimiter_state;
    void *element_outputs[0x44];
    void (*element_callback)(void *, u32);
    void *element_callback_argument;
} SfmpsWork;

/* The ADXT output table 0x1C84 points at: the rna handle and five entry points, set by fn_12_208C4
 * (sfd_adxt.c) and called through by sfd_aoap.c. Retail keeps it in the body at 0x28B8. */
typedef struct SfdAdxtOps {
    void *rna;
    void *op_04;
    void *op_08;
    void *op_0c;
    void *op_10;
    void *op_14;
} SfdAdxtOps;

/* The Sfmpv work (SfmpvWork, sfmpv_work.h): retail embeds it in the movie object at 0x1EC0 (0x94C
 * bytes) and points the transport context slot at 0x1B30 to it. This header keeps it as raw storage
 * (sfmpv_work.h pulls in the MPV decoder types, which some users define themselves); a file that
 * names its members includes sfmpv_work.h. */
typedef struct SfmpvWork SfmpvWork;

#define SFD_MOVIE_WORK_SLOT 0x1AEC
#define SFD_MOVIE_WORK_STORAGE 0x1D04
#define SFD_MOVIE_MPV_SLOT 0x1B30
#define SFD_MOVIE_MPV_STORAGE 0x1EC0
#define SFD_MOVIE_MPV_SIZE 0x94C
/* the host size of SfmpvWork, in pointers (sfmpv_work.h checks it) */
#define SFD_MOVIE_MPV_HOST_SLOTS 0x180
#define SFD_MOVIE_BODY_SIZE 0x29D8

typedef void (*SfdTimeFunction)(void);
#define SFD_TIME_FUNCTION_COUNT 16

#if FZGX_RETAIL_LAYOUT
typedef struct SfdMovie {
    u8 pad_0000[SFD_MOVIE_WORK_SLOT];
    SfmpsWork *work;
    u8 pad_1AF0[SFD_MOVIE_MPV_SLOT - 0x1AF0];
    SfmpvWork *mpv;
    u8 pad_1B34[SFD_MOVIE_WORK_STORAGE - 0x1B34];
    SfmpsWork mps_work_storage;
    u8 pad_1E50[SFD_MOVIE_MPV_STORAGE - SFD_MOVIE_WORK_STORAGE - 0x14C];
    u8 mpv_work_storage[SFD_MOVIE_MPV_SIZE];
    u8 pad_280C[SFD_MOVIE_BODY_SIZE - SFD_MOVIE_MPV_STORAGE - SFD_MOVIE_MPV_SIZE];
} SfdMovie;
#define SFD_MOVIE_CREATE_CONFIG(m) (*(SfdMovieCreateConfig *)(m))
/* The user output channels transport 8's context (0x1CC8) points at: retail keeps them at 0x28D8,
 * after a word at 0x28D4 that fn_12_2F970 clears. */
#define SFD_MOVIE_USER_OUTPUT(m) ((SfdUserChannel *)((u8 *)(m) + 0x28D8))
#define SFD_MOVIE_WORK(m) (((SfdMovie *)(m))->work)
#define SFD_MOVIE_WORK_STORE(m) (((SfdMovie *)(m))->mps_work_storage)
#define SFD_MOVIE_SET_WORK(m, w) (SFD_MOVIE_WORK(m) = (w))
#define SFD_MOVIE_MPV(m) (((SfdMovie *)(m))->mpv)
#define SFD_MOVIE_MPV_STORE(m) (*(SfmpvWork *)((SfdMovie *)(m))->mpv_work_storage)
#define SFD_MOVIE_SET_MPV(m, w) (SFD_MOVIE_MPV(m) = (w))
#define SFD_MOVIE_ADXT_OPS(m) (*(SfdAdxtOps **)((u8 *)(m) + 0x1C84))
#define SFD_MOVIE_ADXT_TABLE(m) ((SfdAdxtOps *)((u8 *)(m) + 0x28B8))
#define SFD_MOVIE_SET_ADXT_OPS(m) (SFD_MOVIE_ADXT_OPS(m) = SFD_MOVIE_ADXT_TABLE(m))
CHECK_SIZE(SfdAdxtOps, 0x18);
CHECK_SIZE(SfmpsWork, 0x14C);
CHECK_SIZE(SfdMovie, SFD_MOVIE_BODY_SIZE);
CHECK_OFFSET(SfdMovie, work, SFD_MOVIE_WORK_SLOT);
CHECK_OFFSET(SfdMovie, mps_work_storage, SFD_MOVIE_WORK_STORAGE);
CHECK_OFFSET(SfdMovie, mpv, SFD_MOVIE_MPV_SLOT);
CHECK_OFFSET(SfdMovie, mpv_work_storage, SFD_MOVIE_MPV_STORAGE);
#else
typedef struct SfdMovie {
    u8 body[SFD_MOVIE_BODY_SIZE];
    struct {
        SfmpsWork mps_work;
        SfdAdxtOps adxt_ops;
        void *mpv_work[SFD_MOVIE_MPV_HOST_SLOTS];
        /* sfd_transport.h: the pointers of the 9 transports, the 8 buffers, the ADXT work, the seek source */
        SfdTransportHost transports[SFD_TRANSPORT_COUNT];
        SfdBufferHost buffers[SFD_BUFFER_COUNT];
        SfdAdxtWork adxt_work;
        void *seek_source;
        SfdUserChannel user_output[3];
        SfdMovieCreateConfig create_config;
        /* the 16 video frame records retail keeps in the body at 0x14E0 (SfdVideoFrameRecord) */
        SfdVideoFrameRecord video_frames[SFD_VIDEO_FRAME_COUNT];
        /* the time function table retail keeps at 0xCC0 (SFD_MOVIE_TIME_FUNCTION) */
        SfdTimeFunction time_functions[SFD_TIME_FUNCTION_COUNT];
        /* the error callback and its context, retail words at 0x98C and 0x990 (fn_12_249BC); the words after
           them (the error code at 0x994, two counters the MPV decoder bumps at 0x998 and 0x99C) stay in the body */
        void (*error_callback)(void *, s32);
        void *error_context;
    } host;
} SfdMovie;
#define SFD_MOVIE_CREATE_CONFIG(m) (((SfdMovie *)(m))->host.create_config)
#define SFD_MOVIE_USER_OUTPUT(m) (((SfdMovie *)(m))->host.user_output)
#define SFD_MOVIE_WORK(m) (&((SfdMovie *)(m))->host.mps_work)
#define SFD_MOVIE_WORK_STORE(m) (((SfdMovie *)(m))->host.mps_work)
#define SFD_MOVIE_SET_WORK(m, w) (SFD_TRANSPORT_CONTEXT(m, 1) = (w))
#define SFD_MOVIE_MPV(m) ((SfmpvWork *)((SfdMovie *)(m))->host.mpv_work)
#define SFD_MOVIE_MPV_STORE(m) (*SFD_MOVIE_MPV(m))
#define SFD_MOVIE_SET_MPV(m, w) (SFD_TRANSPORT_CONTEXT(m, 2) = (w))
#define SFD_MOVIE_ADXT_OPS(m) (&((SfdMovie *)(m))->host.adxt_ops)
#define SFD_MOVIE_ERROR_CALLBACK(m) (((SfdMovie *)(m))->host.error_callback)
#define SFD_MOVIE_ERROR_CONTEXT(m) (((SfdMovie *)(m))->host.error_context)
#define SFD_MOVIE_ADXT_TABLE(m) SFD_MOVIE_ADXT_OPS(m)
#define SFD_MOVIE_SET_ADXT_OPS(m) (SFD_TRANSPORT_CONTEXT(m, 7) = SFD_MOVIE_ADXT_TABLE(m))
#endif

/* The address `off` bytes past the work, for an object that retail reaches from the work pointer
 * (the handler table sits 0x2BC bytes before it, in the movie body). */
#if FZGX_RETAIL_LAYOUT
#define SFD_MOVIE_WORK_REL(work, m, off) ((u8 *)(work) + (off))
#else
#define SFD_MOVIE_WORK_REL(work, m, off) ((u8 *)(m) + SFD_MOVIE_WORK_SLOT + (off))
#endif

/* The time function table at 0xCC0 (sfd_tim.c; slot 6, 0xCD8, is the video time callback sfd_mpv.c
 * reads): function pointers retail keeps as 4-byte slots in the body, so that the next 0x40 bytes
 * of body words stay where they are; elsewhere they are in SfdMovie.host. `T` is the function
 * type the reader calls, SFD_MOVIE_SET_TIME_FUNCTION stores one. */
#define SFD_MOVIE_TIME_FUNCTION_OFFSET 0xCC0
#if FZGX_RETAIL_LAYOUT
#define SFD_MOVIE_TIME_FUNCTION(m, T, i) (((T *)((u8 *)(m) + SFD_MOVIE_TIME_FUNCTION_OFFSET))[i])
/* the same read where MWCC folds the table offset into the load displacement (fn_12_2EBAC) */
#define SFD_MOVIE_TIME_FUNCTION_FOLDED(m, T, i) (*(T *)((u8 *)(m) + (i) * sizeof(T) + SFD_MOVIE_TIME_FUNCTION_OFFSET))
#define SFD_MOVIE_SET_TIME_FUNCTION(m, i, f) (((SfdTimeFunction *)((u8 *)(m) + SFD_MOVIE_TIME_FUNCTION_OFFSET))[i] = (f))
#else
#define SFD_MOVIE_TIME_FUNCTION(m, T, i) ((T)((SfdMovie *)(m))->host.time_functions[i])
#define SFD_MOVIE_TIME_FUNCTION_FOLDED(m, T, i) SFD_MOVIE_TIME_FUNCTION(m, T, i)
#define SFD_MOVIE_SET_TIME_FUNCTION(m, i, f) (((SfdMovie *)(m))->host.time_functions[i] = (f))
#endif

#define SFD_MOVIE_SIZEOF ((int)sizeof(SfdMovie))

/* mwsfdcre.c builds the movie in SFD_HANDLE_MEMORY_SIZE bytes; fn_12_2BCF4 needs sizeof + 0x20 of them */
#include "sofdec/sfd_handle_memory.h"
#if !FZGX_RETAIL_LAYOUT
_Static_assert(sizeof(SfdMovie) + 0x20 <= SFD_HANDLE_MEMORY_SIZE, "SFD_HANDLE_MEMORY_SIZE covers the movie object");
#endif

#endif
