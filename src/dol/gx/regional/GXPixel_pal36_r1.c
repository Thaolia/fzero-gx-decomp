/* PAL (GFZP01) sub-range fragment of dol/gx/GXPixel.c (lot 36): the USA source with PAL's GX layout (include/dolphin/gx/GXPriv.h, VERSION_GFZP01) and the functions of this run only. USA does not build this file. */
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

void fn_80037B14(s32 type, s32 src_factor, s32 dst_factor, s32 op);

void fn_80037B68(u8 enable);

void fn_80037B94(u8 enable);

void fn_80037BC0(u8 compare_enable, s32 func, u8 update_enable);

void GXSetZCompLoc(u8 before_tex) {
    gx->peCtrl = __rlwimi(gx->peCtrl, before_tex, 6, 25, 25);
    GX_WRITE_U8(0x61);
    GX_WRITE_U32(gx->peCtrl);
    gx->bpSentNot = 0;
}

#define GET_REG_FIELD(reg, size, shift) (((reg) >> (shift)) & ((1 << (size)) - 1))

extern u32 lbl_8012B3E0[8];

void fn_80037C2C(s32 pix_fmt, s32 z_fmt);

void fn_80037D14(u8 enable);

void fn_80037D40(u8 enable, u8 alpha);

void GXSetFieldMask(GXBool enableEven, GXBool enableOdd);

extern void __GXFlushTextureState(void);

void GXSetFieldMode(u8 arg0, u8 arg1);
