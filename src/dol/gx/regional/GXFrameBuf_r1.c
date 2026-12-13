/* PAL (GFZP01) sub-range fragment of dol/gx/GXFrameBuf.c: the USA source without the functions PAL compiles differently or that need a device (GXAdjustForOverscan, GXSetDispCopySrc, GXSetTexCopySrc, fn_80034B7C, fn_80034BB8, GXSetDispCopyFrame2Field, fn_80034D34, GXSetDispCopyYScale, GXSetCopyClear, fn_80034ECC, GXSetDispCopyGamma, fn_80035110, fn_8003526C). USA does not build this file. */
#include <dolphin/gx.h>
#include <dolphin/gx/GXPriv.h>
#include <types.h>
#include "sdk_addresses.h"
#include "types.h"
#include "dolphin/hw_regs.h"
#include "dolphin/gx_platform.h"

void GXAdjustForOverscan(GXRenderModeObj *rmin, GXRenderModeObj *rmout, u16 hor, u16 ver);

void GXSetDispCopySrc(u16 left, u16 top, u16 width, u16 height);

void GXSetTexCopySrc(u16 left, u16 top, u16 width, u16 height);

#define SET_REG_FIELD(reg, size, shift, val) \
    ((reg) = ((reg) & ~(((1 << (size)) - 1) << (shift))) | ((val) << (shift)))

#define OLD_SET(reg, size, shift, val) ((reg) = ((u32)(reg) & ~(((1 << (size)) - 1) << (shift))) | ((u32)(val) << (shift)))
void fn_80034B7C(u16 value, u16 ht);

extern void __GetImageTileCount(s32 fmt, u16 width, u16 height, u32 *row_tiles, u32 *col_tiles, u32 *cmp_tiles);

void fn_80034BB8(u16 width, u16 height, s32 fmt, u8 mipmap);

void GXSetDispCopyFrame2Field(GXCopyMode arg0);

void fn_80034D34(u32 flags);

static inline u32 __GXGetNumXfbLines(u32 height, u32 scale) {
    u32 numLines;
    u32 actualHeight;
    u32 newScale;
    numLines = (height - 1) * 0x100;
    actualHeight = (numLines / scale) + 1;
    newScale = scale;
    if (newScale > 0x80 && newScale < 0x100) {
        while (newScale % 2 == 0) {
            newScale /= 2;
        }
        if (height % newScale == 0) {
            actualHeight++;
        }
    }
    if (actualHeight > 0x400) {
        actualHeight = 0x400;
    }
    return actualHeight;
}

u32 GXSetDispCopyYScale(f32 vertScale);

void GXSetCopyClear(GXColor color, u32 clear_z);

void fn_80034ECC(GXBool useAA, u8 samplePattern[12][2], GXBool doVertFilt, u8 vFilt[7]);

void fn_80034ECC(GXBool useAA, u8 samplePattern[12][2], GXBool doVertFilt, u8 vFilt[7]);

void GXSetDispCopyGamma(u32 arg0);

void fn_80035110(void *dest, GXBool doClear);

void fn_80035110(void *dest, GXBool doClear);

void fn_8003526C(void *dest, GXBool doClear);

void fn_8003526C(void *dest, GXBool doClear);

static inline void set_x2(u16 value) { gx->bpSentNot = value; }

void GXClearBoundingBox(void) {
    GX_WRITE_U8(0x61);
    GX_WRITE_U32(0x550003FF);
    GX_WRITE_U8(0x61);
    GX_WRITE_U32(0x560003FF);
    set_x2(((GXBool)0));
}
