/* PAL (GFZP01) sub-range fragment of dol/gx/GXFrameBuf.c (lot 36): the USA source with PAL's GX layout (include/dolphin/gx/GXPriv.h, VERSION_GFZP01) and the functions of this run only. USA does not build this file. */
#include <dolphin/gx.h>
#include <dolphin/gx/GXPriv.h>
#include <types.h>
#include "sdk_addresses.h"
#include "types.h"
#include "dolphin/hw_regs.h"
#include "dolphin/gx_platform.h"
#define SET_REG_FIELD_RL(reg, size, shift, val) \
    ((reg) = __rlwimi((reg), (val), (shift), 32 - (shift) - (size), 31 - (shift)))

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

u32 GXSetDispCopyYScale(f32 vertScale) {
    u32 scale;
    GXBool check;
    u32 height;
    u32 reg;
    scale = (u32)(256.0f / vertScale) & 0x1FF;
    check = (scale != 0x100);
    reg = 0;
    reg = __rlwimi(reg, (int)(scale), 0, 23, 31);
    reg = __rlwimi(reg, (int)(0x4E), 24, 0, 7);
    GX_WRITE_S8(GX_FIFO_CMD_LOAD_BP_REG);
    GX_WRITE_S32((reg));
    ;
    gx->bpSentNot = ((GXBool)0);
    gx->cpDisp = __rlwimi(gx->cpDisp, (int)(check), 10, 21, 21);
    height = (gx->cpDispSize >> 10 & 0x3FF) + 1;
    return __GXGetNumXfbLines(height, scale);
}

void GXSetCopyClear(GXColor color, u32 clear_z) {
    u32 r6 = 0;
    r6 = __rlwimi(r6, (int)(color.r), 0, 24, 31);
    r6 = __rlwimi(r6, (int)(color.a), 8, 16, 23);
    r6 = __rlwimi(r6, (int)(0x4f), 24, 0, 7);
    GX_WRITE_U8(0x61);
    GX_WRITE_U32(r6);
    r6 = 0;
    r6 = __rlwimi(r6, (int)(color.b), 0, 24, 31);
    r6 = __rlwimi(r6, (int)(color.g), 8, 16, 23);
    r6 = __rlwimi(r6, (int)(0x50), 24, 0, 7);
    GX_WRITE_U8(0x61);
    GX_WRITE_U32(r6);
    r6 = 0;
    r6 = __rlwimi(r6, (int)(clear_z), 0, 8, 31);
    r6 = __rlwimi(r6, (int)(0x51), 24, 0, 7);
    GX_WRITE_U8(0x61);
    GX_WRITE_U32(r6);
    gx->bpSentNot = 0;
}

void fn_80034ECC(GXBool useAA, u8 samplePattern[12][2], GXBool doVertFilt, u8 vFilt[7]);

void fn_80034ECC(GXBool useAA, u8 samplePattern[12][2], GXBool doVertFilt, u8 vFilt[7]);

void GXSetDispCopyGamma(u32 gamma);

void fn_80035110(void *dest, GXBool doClear);

void fn_80035110(void *dest, GXBool doClear);

void fn_8003526C(void *dest, GXBool doClear);

void fn_8003526C(void *dest, GXBool doClear);

static inline void set_x2(u16 value) { gx->bpSentNot = value; }

void GXClearBoundingBox(void);
