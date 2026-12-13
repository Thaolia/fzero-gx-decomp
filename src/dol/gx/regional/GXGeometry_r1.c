/* PAL (GFZP01) sub-range fragment of dol/gx/GXGeometry.c: the USA source without the functions PAL compiles differently or that need a device (fn_8003458C, fn_8003462C, GXSetLineWidth, GXSetPointSize, fn_80034834, fn_80034890, GXSetCoPlanar, __GXSetGenMode). USA does not build this file. */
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

void __GXSendFlushPrim(void) {
    u32 i;
    u32 sz = gx->vNum * gx->vLim;
    GX_WRITE_U8(0x98);
    GX_WRITE_U16(gx->vNum);
    for (i = 0; i < sz; i += 4) {
        GX_WRITE_S32(0);
    }
    gx->bpSentNot = 1;
}

void GXSetLineWidth(u8 width, GXTexOffset offsets);

void GXSetPointSize(u32 arg0, u32 arg1);

void fn_80034834(u32 arg0, u32 arg1, u32 arg2);

void fn_80034890(s32 mode);

void GXSetCoPlanar(u32 arg0);

void __GXSetGenMode(void);
