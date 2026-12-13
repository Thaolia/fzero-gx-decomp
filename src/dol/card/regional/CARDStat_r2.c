/* PAL (GFZP01) sub-range fragment of dol/card/CARDStat.c: the USA source without the functions PAL compiles differently or that need a device (UpdateIconOffsets, CARDGetStatus). USA does not build this file. */
#include <dolphin/card/CARDPriv.h>
#include "sdk_addresses.h"
#ifndef __MWERKS__
void *memcpy(void *, const void *, unsigned long);
#endif


/* --- dol/UpdateIconOffsets.c --- */
void UpdateIconOffsets(CARDDir *ent, CARDStat *stat);

void UpdateIconOffsets(CARDDir *ent, CARDStat *stat);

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

s32 CARDSetStatusAsync(s32 chan, s32 fileNo, CARDStat *stat, CARDCallback callback) {
    CARDControl *card;
    CARDDir *dir;
    CARDDir *ent;
    s32 result;
    if (fileNo < 0 || 127 <= fileNo || (stat->iconAddr != 0xffffffff && 512 <= stat->iconAddr) ||
        (stat->commentAddr != 0xffffffff && (8 * 1024) - 64 < stat->commentAddr % (8 * 1024))) {
        return -128;
    }
    result = __CARDGetControlBlock(chan, &card);
    if (result < 0) {
        return result;
    }
    dir = fn_8002C4BC(card);
    ent = &dir[fileNo];
    result = __CARDAccess(card, ent);
    if (result < 0) {
        return __CARDPutControlBlock(card, result);
    }
    ent->bannerFormat = stat->bannerFormat;
    ent->iconAddr = stat->iconAddr;
    ent->iconFormat = stat->iconFormat;
    ent->iconSpeed = stat->iconSpeed;
    ent->commentAddr = stat->commentAddr;
    UpdateIconOffsets(ent, stat);
    if (ent->iconAddr == 0xffffffff) {
        ((ent)->iconSpeed = (u16)(((ent)->iconSpeed & ~(3 << (2 * (0)))) | ((1) << (2 * (0)))));
    }
    ent->time = (u32)((OSGetTime()) / ((u32)__OSBusClock / 4));
    result = __CARDUpdateDir(chan, callback);
    if (result < 0) {
        __CARDPutControlBlock(card, result);
    }
    return result;
}

extern s32 __CARDSync(s32 chan);
extern void __CARDSyncCallback(s32 chan, s32 result);

s32 fn_800300F4(s32 chan, s32 fileNo, CARDStat *stat) {
    s32 status = CARDSetStatusAsync(chan, fileNo, stat, __CARDSyncCallback);
    if (status < 0) {
        return status;
    }
    return __CARDSync(chan);
}
