#ifndef SOFDEC_SFH_HANDLE_H
#define SOFDEC_SFH_HANDLE_H

#include "types.h"
#include "fzgx_layout.h"

/* Hand-owned: the SFH (stream header analyser) handle table, lbl_12_bss_7A50. SFD_Init (fn_12_24924) clears
 * SFH_HANDLE_COUNT records of this type in it (fn_12_331A8). Retail's record is 16 bytes (state, header pointer,
 * header size, version) and the object 0x208 bytes: 32 records and 8 bytes of tail. With 8-byte pointers a record
 * is 24 bytes, so the object must be 0x308 bytes there; at 0x208 the clearing ran 0xF8 bytes past it and
 * zeroed whatever the link put next (M-157: the MPS work, whose free entries then read as busy). */
typedef struct SFHHandle {
    int state;
    const unsigned char *header;
    int header_size;
    int version;
} SFHHandle;

#define SFH_HANDLE_COUNT 0x20
#define SFH_HANDLE_TABLE_SIZE (SFH_HANDLE_COUNT * sizeof(SFHHandle) + 8)

#if FZGX_RETAIL_LAYOUT
typedef char sfh_handle_size_is_retails[(sizeof(SFHHandle) == 16 && SFH_HANDLE_TABLE_SIZE == 0x208) ? 1 : -1];
#endif

#endif
