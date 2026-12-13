/* PAL (GFZP01) sub-range fragment of dol/card/CARDRead.c: the USA source without the functions PAL compiles differently or that need a device (__CARDSeek, ReadCallback, CARDReadAsync). USA does not build this file. */
#include <dolphin/card/CARDPriv.h>
#include "sdk_addresses.h"


/* --- dol/CARDCreate.c --- */
#ifdef __MWERKS__
u32 __OSBusClock : FZGX_ADDR___OSBusClock;
#else
extern u32 __OSBusClock;
#endif

void fn_80029824(s32 chan, s32 result);


u16 *fn_8002C0B8(CARDControl *card);

extern CARDControl lbl_80177960[2];

/* --- dol/__CARDSeek.c --- */
u16 *fn_8002C0B8(CARDControl *card);

s32 __CARDSeek(CARDFileInfo *fileInfo, s32 length, s32 offset, CARDControl **pcard);

/* --- dol/ReadCallback.c --- */
u16 *fn_8002C0B8(CARDControl *card);


void ReadCallback(s32 chan, s32 result);

/* --- dol/CARDReadAsync.c --- */

void DCInvalidateRange(void *start, u32 nBytes);
extern void fn_80029824(s32 chan, s32 result);
void ReadCallback(s32 chan, s32 result);

s32 CARDReadAsync(CARDFileInfo *fileInfo, void *buf, s32 length, s32 offset,
                  CARDCallback callback);

extern s32 __CARDSync(s32 chan);
extern void __CARDSyncCallback(s32 chan, s32 result);

s32 fn_8002F570(CARDFileInfo *fileInfo, void *buf, s32 length, s32 offset) {
    s32 result = CARDReadAsync(fileInfo, buf, length, offset, __CARDSyncCallback);
    if (result < 0) {
        return result;
    }
    return __CARDSync(fileInfo->chan);
}
