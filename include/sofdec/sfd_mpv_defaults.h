#ifndef SOFDEC_SFD_MPV_DEFAULTS_H
#define SOFDEC_SFD_MPV_DEFAULTS_H

#include "types.h"

/* The MPV description kept in .bss 0x96A0..0x970F: written by fn_12_2A6FC, read by
 * fn_12_26C2C, fn_12_26D68 and fn_12_2A34C. Retail has four objects (head word,
 * 16 buffer addresses, 2 reference buffer addresses, this info block); under MWCC
 * the code reaches them from the address of the first. Buffer addresses are uptr. */
typedef struct SfdMpvInfo {
    u32 field00;
    u32 field04;
    u32 field08;
    u32 field0c;
    u8 *buf0;      /* 0x10 */
    u32 field14;
    u32 field18;
    s32 count;     /* 0x1c */
    u8 *buf1;      /* 0x20 */
} SfdMpvInfo;

#ifndef __MWERKS__
typedef struct SfdMpvDefaults {
    u32 head;
    uptr buffers[16];
    uptr pair[2];
    SfdMpvInfo info;
} SfdMpvDefaults;

/* one object outside MWCC: the port links each definition alone */
extern SfdMpvDefaults lbl_12_bss_96A0;
#endif

#endif
