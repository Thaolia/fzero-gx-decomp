/* PAL (GFZP01) sub-range fragment of dol/CARDOpen.c: the USA source without the functions PAL compiles differently or that need a device (__CARDAccess, __CARDIsPublic, __CARDGetFileNo, CARDOpen, CARDClose, fn_8002EDA0). USA does not build this file. */
#include <dolphin/card/CARDPriv.h>
#include "types.h"
#ifndef __MWERKS__
int memcmp(const void *, const void *, unsigned long);
#endif


/* --- dol/CARDOpen.c --- */
extern DVDDiskID lbl_80177B80;


BOOL __CARDCompareFileName(CARDDir *ent, const char *fileName) {
    char *entName = (char *)ent->fileName;
    char c1;
    char c2;
    int n = 32;
    while (--n >= 0) {
        if ((c1 = *entName++) != (c2 = *fileName++))
            return 0;
        else if (c2 == '\0')
            return 1;
    }
    if (*fileName == '\0')
        return 1;
    return 0;
}

s32 __CARDAccess(CARDControl *card, CARDDir *ent);

s32 __CARDIsPublic(CARDDir *ent);

s32 __CARDGetFileNo(CARDControl *card, const char *fileName, s32 *pfileNo);

s32 CARDOpen(s32 chan, const char *fileName, CARDFileInfo *fileInfo);

s32 CARDClose(CARDFileInfo *fileInfo);

/* --- dol/fn_8002EDA0.c --- */
// fn_8002EDA0: returns a constant.
int fn_8002EDA0(void);
