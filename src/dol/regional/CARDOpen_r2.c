/* PAL (GFZP01) sub-range fragment of dol/CARDOpen.c: the USA source without the functions PAL compiles differently or that need a device (__CARDCompareFileName, __CARDAccess, __CARDIsPublic, __CARDGetFileNo, CARDOpen). USA does not build this file. */
#include <dolphin/card/CARDPriv.h>
#include "types.h"
#ifndef __MWERKS__
int memcmp(const void *, const void *, unsigned long);
#endif


/* --- dol/CARDOpen.c --- */
extern DVDDiskID lbl_80177B80;


BOOL __CARDCompareFileName(CARDDir *ent, const char *fileName);

s32 __CARDAccess(CARDControl *card, CARDDir *ent);

s32 __CARDIsPublic(CARDDir *ent);

s32 __CARDGetFileNo(CARDControl *card, const char *fileName, s32 *pfileNo);

s32 CARDOpen(s32 chan, const char *fileName, CARDFileInfo *fileInfo);

s32 CARDClose(CARDFileInfo *fileInfo) {
    CARDControl *card;
    s32 result;
    (void)0;
    (void)0;
    result = __CARDGetControlBlock(fileInfo->chan, &card);
    if (result < 0)
        return result;
    fileInfo->chan = -1;
    return __CARDPutControlBlock(card, 0);
}

/* --- dol/fn_8002EDA0.c --- */
// fn_8002EDA0: returns a constant.
int fn_8002EDA0(void) {
    return 0;
}
