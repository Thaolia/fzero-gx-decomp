#ifndef SOFDEC_SFD_MEDIA_INFO_H
#define SOFDEC_SFD_MEDIA_INFO_H

#include "types.h"
#include "fzgx_layout.h"
#include "layout_check.h"

/* Hand-owned: what fn_12_23E0C (sfd_con.c, the movie-data probe) fills in: 0x40 bytes in retail, the
 * three words at 4, 8 and 0xC being addresses, so the fields after them sit 0x10 bytes later elsewhere.
 * mwsfdcre.c's fn_12_35E84 reads it through these members. */
typedef struct SfdMediaInfo {
    u8 unk_00;
    u8 unk_01;
    sptr unk_04;
    void *unk_08;
    void *unk_0c;
    s32 unk_10;
    s32 unk_14;
    s32 unk_18;
    s32 unk_1c;
    s32 unk_20;
    s32 unk_24;
    u8 unk_28;
    s32 unk_2c;
    u8 pad_30[0x10];
} SfdMediaInfo;

#if FZGX_RETAIL_LAYOUT
CHECK_SIZE(SfdMediaInfo, 0x40);
CHECK_OFFSET(SfdMediaInfo, unk_2c, 0x2C);
#endif

#endif
