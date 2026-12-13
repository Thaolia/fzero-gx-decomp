/* PAL (GFZP01) sub-range fragment of dol/card/CARDStat.c: the USA source without the functions PAL compiles differently or that need a device (CARDGetStatus, CARDSetStatusAsync, fn_800300F4). USA does not build this file. */
#include <dolphin/card/CARDPriv.h>
#include "sdk_addresses.h"
#ifndef __MWERKS__
void *memcpy(void *, const void *, unsigned long);
#endif


/* --- dol/UpdateIconOffsets.c --- */
void UpdateIconOffsets(CARDDir *ent, CARDStat *stat);

void UpdateIconOffsets(CARDDir *ent, CARDStat *stat) {
    u32 offset;
    BOOL iconTlut;
    int i;
    offset = ent->iconAddr;
    if (offset == 0xffffffff) {
        stat->bannerFormat = 0;
        stat->iconFormat = 0;
        stat->iconSpeed = 0;
        offset = 0;
    }
    iconTlut = 0;
    switch ((((ent)->bannerFormat) & 3)) {
    case 1:
        stat->offsetBanner = offset;
        offset += 96 * 32;
        stat->offsetBannerTlut = offset;
        offset += 2 * 256;
        break;
    case 2:
        stat->offsetBanner = offset;
        offset += 2 * 96 * 32;
        stat->offsetBannerTlut = 0xffffffff;
        break;
    default:
        stat->offsetBanner = 0xffffffff;
        stat->offsetBannerTlut = 0xffffffff;
        break;
    }
    for (i = 0; i < 8; ++i) {
        switch ((((ent)->iconFormat >> (2 * (i))) & 3)) {
        case 1:
            stat->offsetIcon[i] = offset;
            offset += 32 * 32;
            iconTlut = 1;
            break;
        case 2:
            stat->offsetIcon[i] = offset;
            offset += 2 * 32 * 32;
            break;
        default:
            stat->offsetIcon[i] = 0xffffffff;
            break;
        }
    }
    if (iconTlut) {
        stat->offsetIconTlut = offset;
        offset += 2 * 256;
    } else {
        stat->offsetIconTlut = 0xffffffff;
    }
    stat->offsetData = offset;
}

/* --- dol/CARDGetStatus.c --- */
void UpdateIconOffsets(CARDDir *ent, CARDStat *stat);

s32 CARDGetStatus(s32 chan, s32 fileNo, CARDStat *stat);

/* --- dol/CARDSetStatusAsync.c --- */
OSTime OSGetTime(void);

void UpdateIconOffsets(CARDDir *ent, CARDStat *stat);

#ifdef __MWERKS__
u32 __OSBusClock : FZGX_ADDR___OSBusClock;
#else
extern u32 __OSBusClock;
#endif

s32 CARDSetStatusAsync(s32 chan, s32 fileNo, CARDStat *stat, CARDCallback callback);

extern s32 __CARDSync(s32 chan);
extern void __CARDSyncCallback(s32 chan, s32 result);

s32 fn_800300F4(s32 chan, s32 fileNo, CARDStat *stat);
