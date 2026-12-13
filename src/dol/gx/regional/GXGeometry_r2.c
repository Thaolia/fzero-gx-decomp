/* PAL (GFZP01) sub-range fragment of dol/gx/GXGeometry.c: the USA source without the functions PAL compiles differently or that need a device (fn_8003458C, fn_8003462C, __GXSendFlushPrim, GXSetLineWidth, GXSetPointSize, fn_80034834, fn_80034890, GXSetCoPlanar). USA does not build this file. */
#include <types.h>
#include "sdk_addresses.h"
#include "types.h"
#include <dolphin/gx.h>
#include <dolphin/gx/GXPriv.h>

void __GXSetSUTexRegs(void);
void fn_80036F24(void);
void __GXSetGenMode(void);
void __GXSetVCD(void);
void fn_80033650(void);
void __GXCalculateVLim(void);
void __GXSendFlushPrim(void);

void fn_8003458C(void);

void fn_8003462C(u32 type, u32 vtxfmt, u16 nverts);

void __GXSendFlushPrim(void);

void GXSetLineWidth(u8 width, GXTexOffset offsets);

void GXSetPointSize(u32 arg0, u32 arg1);

void fn_80034834(u32 arg0, u32 arg1, u32 arg2);

void fn_80034890(s32 mode);

void GXSetCoPlanar(u32 arg0);

void __GXSetGenMode(void) {
    GX_WRITE_U8(0x61);
    GX_WRITE_U32(gx->genMode);
    gx->bpSentNot = 0;
}
