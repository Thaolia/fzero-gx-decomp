#ifndef SOFDEC_MWSFDLIB_STATE_H
#define SOFDEC_MWSFDLIB_STATE_H

#include "types.h"
#include "fzgx_layout.h"

/* Hand-owned: MWSFD's library globals, .bss 0x1B9D8..0x1BAAB. lbl_12_bss_1B9D8 is mwsfd_init_cnt;
 * dtk's lbl_12_bss_1B9DC (s32[52]) runs from mwsfd_init_flag over the error state
 * (mwsfd_err_sfdhn, mwsfd_err_mwsfdhn, mwg_sfd_errstr, mwg_sfd_errcnt, mwg_sfd_errcode).
 * fn_12_388C4 addresses the error state off &lbl_12_bss_1B9D8: under MWCC MWSFDLIB_BSS is that
 * view. Elsewhere lbl_12_bss_1B9DC is one MwsfdLibBss, so the two handles can widen without
 * relying on retail adjacency (mwsfdsvr.c reads its first word, init_flag).
 * The layout checks are in data/lbl_12_bss_1B9D8.c. */
typedef struct MwsfdLibBss MwsfdLibBss;

#ifdef __MWERKS__
struct MwsfdLibBss {
    union {
        unsigned char padding_extent[212];
        struct {
            unsigned char padding_sdk_mwsfd_err_sfdhn[8];
            struct SfdHandle *mwsfd_err_sfdhn;
        } view_sdk_mwsfd_err_sfdhn;
        struct {
            unsigned char padding_sdk_mwsfd_err_mwsfdhn[12];
            void *mwsfd_err_mwsfdhn;
        } view_sdk_mwsfd_err_mwsfdhn;
        struct {
            unsigned char padding_sdk_mwg_sfd_errstr[16];
            char mwg_sfd_errstr[128];
        } view_sdk_mwg_sfd_errstr;
        struct {
            unsigned char padding_sdk_mwg_sfd_errcnt[144];
            int mwg_sfd_errcnt;
        } view_sdk_mwg_sfd_errcnt;
        struct {
            unsigned char padding_sdk_mwg_sfd_errcode[148];
            int mwg_sfd_errcode[16];
        } view_sdk_mwg_sfd_errcode;
    } fields;
};
#define MWSFDLIB_BSS ((MwsfdLibBss *)&lbl_12_bss_1B9D8)
#else
struct MwsfdLibBss {
    struct {
        int mwsfd_init_flag;
        struct {
            struct SfdHandle *mwsfd_err_sfdhn;
        } view_sdk_mwsfd_err_sfdhn;
        struct {
            void *mwsfd_err_mwsfdhn;
        } view_sdk_mwsfd_err_mwsfdhn;
        struct {
            char mwg_sfd_errstr[128];
        } view_sdk_mwg_sfd_errstr;
        struct {
            int mwg_sfd_errcnt;
        } view_sdk_mwg_sfd_errcnt;
        struct {
            int mwg_sfd_errcode[16];
        } view_sdk_mwg_sfd_errcode;
    } fields;
};
extern MwsfdLibBss lbl_12_bss_1B9DC;
#define MWSFDLIB_BSS (&lbl_12_bss_1B9DC)
#endif

/* lbl_12_bss_1BAAC is the library work: players, and in its last word the version string
 * pointer (cri_verstr_ptr). Outside MWCC the players hold pointers (MwsLibraryWork is 0x1B18
 * bytes with 8-byte pointers), so the object is 0x2000 bytes with the pointer in the last aligned slot. */
#if FZGX_RETAIL_LAYOUT
#define MWSFDLIB_WORK_WORDS 1131
#define MWSFDLIB_WORK_VERSTR_OFFSET 0x11A8
#else
#define MWSFDLIB_WORK_WORDS 0x800
#define MWSFDLIB_WORK_VERSTR_OFFSET 0x1FF0
#endif

/* The work's header size (offset of players[0]), a player's size and the word indices of the header
 * fields mwsfdlib.c writes through the word view. Retail's values hold wherever pointers are 4 bytes; elsewhere they
 * are mws_library_work.h's MwsLibraryWork / MwsPlayer on LP64 (header 0x78, player 0x350, the int-only
 * header words sitting in its reserved_034 run), which mwsfdcre.c checks. */
#if FZGX_RETAIL_LAYOUT
#define MWS_WORK_HEADER 0x68
#define MWS_PLAYER_SIZE 0x228
#define MWS_WORD_USE_PICTURE_USER_DATA 14
#define MWS_WORD_PAUSE_BORDER 15
#define MWS_WORD_ERROR_CODE 25
#define MWS_WORK_RESERVED_014 0x24
#define MWS_WORK_TAIL_PAD
#define MWS_WORK_BORDERS_OFFSET 0x40
#else
#define MWS_WORK_HEADER 0x78
#define MWS_PLAYER_SIZE 0x350
#define MWS_WORD_USE_PICTURE_USER_DATA 17
#define MWS_WORD_PAUSE_BORDER 18
#define MWS_WORD_ERROR_CODE 28
#define MWS_WORK_RESERVED_014 0x30
#define MWS_WORK_TAIL_PAD unsigned char pad_074[4];
/* mwsfdsvr.c's server border callbacks (four pointers): retail has them at 0x40, where LP64 has no room. They sit
 * after the players, before the version string pointer. */
#define MWS_WORK_BORDERS_OFFSET 0x1AF8
#endif

#endif
