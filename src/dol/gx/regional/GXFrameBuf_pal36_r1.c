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

void GXSetDispCopySrc(u16 left, u16 top, u16 width, u16 height) {
    gx->cpDispSrc = 0;
    gx->cpDispSrc = __rlwimi(gx->cpDispSrc, (int)(left), 0, 22, 31);
    gx->cpDispSrc = __rlwimi(gx->cpDispSrc, (int)(top), 10, 12, 21);
    gx->cpDispSrc = __rlwimi(gx->cpDispSrc, (int)(73), 24, 0, 7);
    gx->cpDispSize = 0;
    gx->cpDispSize = __rlwimi(gx->cpDispSize, (int)(width - 1), 0, 22, 31);
    gx->cpDispSize = __rlwimi(gx->cpDispSize, (int)(height - 1), 10, 12, 21);
    gx->cpDispSize = __rlwimi(gx->cpDispSize, (int)(74), 24, 0, 7);
}

void GXSetTexCopySrc(u16 left, u16 top, u16 width, u16 height) {
    gx->cpTexSrc = 0;
    gx->cpTexSrc = __rlwimi(gx->cpTexSrc, (int)(left), 0, 22, 31);
    gx->cpTexSrc = __rlwimi(gx->cpTexSrc, (int)(top), 10, 12, 21);
    gx->cpTexSrc = __rlwimi(gx->cpTexSrc, (int)(0x49), 24, 0, 7);
    gx->cpTexSize = 0;
    gx->cpTexSize = __rlwimi(gx->cpTexSize, (int)(width - 1), 0, 22, 31);
    gx->cpTexSize = __rlwimi(gx->cpTexSize, (int)(height - 1), 10, 12, 21);
    gx->cpTexSize = __rlwimi(gx->cpTexSize, (int)(0x4A), 24, 0, 7);
}

#define SET_REG_FIELD(reg, size, shift, val) \
    ((reg) = ((reg) & ~(((1 << (size)) - 1) << (shift))) | ((val) << (shift)))

#define OLD_SET(reg, size, shift, val) ((reg) = ((u32)(reg) & ~(((1 << (size)) - 1) << (shift))) | ((u32)(val) << (shift)))
void fn_80034B7C(u16 value, u16 ht) {
    GXData *state = gx;
    state->cpDispStride = 0;
    state->cpDispStride = __rlwimi(state->cpDispStride, (u16)(value << 1) >> 5, 0, 22, 31);
    state->cpDispStride = __rlwimi(state->cpDispStride, 0x4d, 24, 0, 7);
}

extern void __GetImageTileCount(s32 fmt, u16 width, u16 height, u32 *row_tiles, u32 *col_tiles, u32 *cmp_tiles);

void fn_80034BB8(u16 width, u16 height, s32 fmt, u8 mipmap) {
    u32 row_tiles;
    u32 col_tiles;
    u32 cmp_tiles;
    u32 pe_tex_fmt;
    u32 pe_tex_fmt_h;

    gx->cpTexZ = 0;
    pe_tex_fmt = fmt & 0xf;
    if (fmt == 0x13) {
        pe_tex_fmt = 0xb;
    }
    switch (fmt) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 0x26:
        SET_REG_FIELD_RL(gx->cpTex, 2, 15, 3);
        break;
    default:
        SET_REG_FIELD_RL(gx->cpTex, 2, 15, 2);
        break;
    }
    gx->cpTexZ = 0x10 == (fmt & 0x10);
    pe_tex_fmt_h = (pe_tex_fmt & 8) >> 3;
    SET_REG_FIELD_RL(gx->cpTex, 1, 3, pe_tex_fmt_h);
    pe_tex_fmt = pe_tex_fmt & 7;
    __GetImageTileCount(fmt, width, height, &row_tiles, &col_tiles, &cmp_tiles);
    gx->cpTexStride = 0;
    SET_REG_FIELD_RL(gx->cpTexStride, 10, 0, row_tiles * cmp_tiles);
    SET_REG_FIELD_RL(gx->cpTexStride, 8, 24, 0x4d);
    SET_REG_FIELD_RL(gx->cpTex, 1, 9, mipmap);
    SET_REG_FIELD_RL(gx->cpTex, 3, 4, pe_tex_fmt);
}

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

void GXSetDispCopyGamma(u32 gamma);

void fn_80035110(void *dest, GXBool doClear);

void fn_80035110(void *dest, GXBool doClear);

void fn_8003526C(void *dest, GXBool doClear);

void fn_8003526C(void *dest, GXBool doClear);

static inline void set_x2(u16 value) { gx->bpSentNot = value; }

void GXClearBoundingBox(void);
