/* PAL (GFZP01) sub-range fragment of dol/gx/GXPixel.c: the USA source without the functions PAL compiles differently or that need a device (fn_800377F8, GXSetFogRangeAdj, GXSetZCompLoc, fn_80037C2C, fn_80037D14, fn_80037D40, GXSetFieldMask, GXSetFieldMode). USA does not build this file. */
#include <dolphin/gx.h>
#include <dolphin/gx/GXPriv.h>
#include <types.h>
#include "sdk_addresses.h"
#include "types.h"
#include "dolphin/hw_regs.h"

#define SET_REG_FIELD(reg, size, shift, val) \
    ((reg) = ((reg) & ~(((1 << (size)) - 1) << (shift))) | ((u32)(val) << (shift)))

void fn_800377F8(GXFogType type, f32 startz, f32 endz, f32 nearz, f32 farz, GXColor color);

void GXSetFogRangeAdj(GXBool enable, u16 center, GXFogAdjTable *table);

#define SET_REG_FIELD_RLWIMI(reg, size, shift, val) \
    ((reg) = __rlwimi((reg), (val), (shift), 32 - (shift) - (size), 31 - (shift)))

void fn_80037B14(s32 type, s32 src_factor, s32 dst_factor, s32 op) {
    u32 reg = gx->cmode0;

    SET_REG_FIELD_RLWIMI(reg, 1, 11, type == 3);
    SET_REG_FIELD_RLWIMI(reg, 1, 0, type);
    SET_REG_FIELD_RLWIMI(reg, 1, 1, type == 2);
    SET_REG_FIELD_RLWIMI(reg, 4, 12, op);
    SET_REG_FIELD_RLWIMI(reg, 3, 8, src_factor);
    SET_REG_FIELD_RLWIMI(reg, 3, 5, dst_factor);
    GX_WRITE_RAS_REG(reg);
    gx->cmode0 = reg;
    gx->bpSentNot = 0;
}

void fn_80037B68(u8 enable) {
    u32 reg = gx->cmode0;

    SET_REG_FIELD_RLWIMI(reg, 1, 3, enable);
    GX_FIFO_LITERAL_U8(0x61);
    GX_FIFO_LITERAL_U32(reg);
    gx->cmode0 = reg;
    gx->bpSentNot = 0;
}

void fn_80037B94(u8 enable) {
    u32 reg = gx->cmode0;

    SET_REG_FIELD_RLWIMI(reg, 1, 4, enable);
    GX_FIFO_LITERAL_U8(0x61);
    GX_FIFO_LITERAL_U32(reg);
    gx->cmode0 = reg;
    gx->bpSentNot = 0;
}

void fn_80037BC0(u8 compare_enable, s32 func, u8 update_enable) {
    u32 reg = gx->zmode;

    SET_REG_FIELD_RLWIMI(reg, 1, 0, compare_enable);
    GX_FIFO_LITERAL_U8(0x61);
    SET_REG_FIELD_RLWIMI(reg, 3, 1, func);
    SET_REG_FIELD_RLWIMI(reg, 1, 4, update_enable);
    GX_FIFO_LITERAL_U32(reg);
    gx->zmode = reg;
    gx->bpSentNot = 0;
}

void GXSetZCompLoc(u32 arg0);

#define GET_REG_FIELD(reg, size, shift) (((reg) >> (shift)) & ((1 << (size)) - 1))

extern u32 lbl_8012B3E0[8];

void fn_80037C2C(s32 pix_fmt, s32 z_fmt);

void fn_80037D14(u8 enable);

void fn_80037D40(u8 enable, u8 alpha);

void GXSetFieldMask(GXBool enableEven, GXBool enableOdd);

extern void __GXFlushTextureState(void);

void GXSetFieldMode(u8 arg0, u8 arg1);
