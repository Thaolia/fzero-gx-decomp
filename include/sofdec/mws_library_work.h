#ifndef SOFDEC_MWS_LIBRARY_WORK_H
#define SOFDEC_MWS_LIBRARY_WORK_H

#include "types.h"
#include "fzgx_layout.h"
#include "layout_check.h"
#include "sofdec/mwsfdlib_state.h"
#include "sofdec/mws_player.h"

/* Hand-owned: the MWSFD library work (lbl_12_bss_1BAAC, mwsfd_libwork), one type for mwsfdcre.c,
 * mwsfdsvr.c and mwsfdlib.c. Header 0x68 bytes and eight 0x228-byte players in retail (0x11A8); where
 * pointers are 8 bytes the constants of mwsfdlib_state.h give the layout (header 0x78, MWS_PLAYER_SIZE
 * players, the server border callbacks after them). */
typedef void *(*MwsMallocFn)(void *object, s32 size);
typedef void (*MwsFreeFn)(void *object, void *memory);
typedef void (*MwsServerBorderCallback)(void *object);

/* The enter/leave server border callbacks. Retail keeps them in the work's header at 0x40; the LP64 header
 * has no room for pointers there, so they sit at MWS_WORK_BORDERS_OFFSET. */
typedef struct MwsServerBorders {
    MwsServerBorderCallback enter_server;
    void *enter_server_object;
    MwsServerBorderCallback leave_server;
    void *leave_server_object;
} MwsServerBorders;

#if FZGX_RETAIL_LAYOUT
#define MWS_WORK_BORDERS MwsServerBorders borders;
#define MWS_WORK_BORDERS_TAIL
#else
#define MWS_WORK_BORDERS unsigned char reserved_04C[0x10];
#define MWS_WORK_BORDERS_TAIL MwsServerBorders borders;
#endif
#define MWS_BORDERS(work) (&(work)->borders)

typedef struct MwsLibraryWork {
    int reserved_000;
    float frame_rate;
    int max_width;
    int decoder_count;
    int server_mode;
    unsigned char reserved_014[0x10];
    int sleeping_server;
    MwsMallocFn malloc_fn;
    MwsFreeFn free_fn;
    void *allocator_object;
    unsigned char reserved_034[4];
    int use_picture_user_data;
    int pause_border;
    MWS_WORK_BORDERS
    int reserved_050;
    s32 server_flag;
    s32 server_lock;
    unsigned char reserved_05C[0x08];
    int error_code;
    MWS_WORK_TAIL_PAD
    MwsPlayer players[8];
    MWS_WORK_BORDERS_TAIL
} MwsLibraryWork;

typedef char mwslibwork_players_check[LAYOUT_OFFSETOF(MwsLibraryWork, players) == MWS_WORK_HEADER ? 1 : -1];
typedef char mwslibwork_error_check[LAYOUT_OFFSETOF(MwsLibraryWork, error_code) == MWS_WORD_ERROR_CODE * 4 ? 1 : -1];
typedef char mwslibwork_pic_check[LAYOUT_OFFSETOF(MwsLibraryWork, use_picture_user_data) == MWS_WORD_USE_PICTURE_USER_DATA * 4 ? 1 : -1];
typedef char mwslibwork_pause_check[LAYOUT_OFFSETOF(MwsLibraryWork, pause_border) == MWS_WORD_PAUSE_BORDER * 4 ? 1 : -1];
typedef char mwslibwork_borders_check[LAYOUT_OFFSETOF(MwsLibraryWork, borders) == MWS_WORK_BORDERS_OFFSET ? 1 : -1];
#if FZGX_RETAIL_LAYOUT
typedef char mwslibwork_size_check[sizeof(MwsLibraryWork) == 0x11A8 ? 1 : -1];
#else
typedef char mwslibwork_fit_check[sizeof(MwsLibraryWork) <= MWSFDLIB_WORK_VERSTR_OFFSET ? 1 : -1];
#endif

#endif
