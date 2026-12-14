/* PAL (GFZP01) sub-range fragment of dol/gx/GXPixel.c (lot 42): the USA source with the functions of this run only (PAL spellings, if any, from the lot spec). USA does not build this file. */
#pragma section code_type ".fzgxpool"
#pragma section code_type ".text"
#include <dolphin/gx.h>
#include <dolphin/gx/GXPriv.h>
#include <types.h>
#include "sdk_addresses.h"
#include "types.h"
#include "dolphin/hw_regs.h"

#define SET_REG_FIELD(reg, size, shift, val) \
    ((reg) = ((reg) & ~(((1 << (size)) - 1) << (shift))) | ((u32)(val) << (shift)))

__declspec(section ".fzgxpool")
void fn_800377F8(GXFogType type, f32 startz, f32 endz, f32 nearz, f32 farz, GXColor color) {
    u32 fogclr;
    u32 fog0;
    u32 fog1;
    u32 fog2;
    u32 fog3;
    f32 A;
    f32 B;
    f32 B_mant;
    f32 C;
    f32 a;
    f32 c;
    s32 B_expn;
    u32 b_m;
    u32 b_s;
    u32 a_hex;
    u32 c_hex;
    u32 fsel;
    u32 proj;

    fog1 = 0;
    fog2 = 0;
    fogclr = 0;
    fog0 = 0;
    fog3 = 0;

    fsel = type & 7;
    proj = (type >> 3) & 1;

    if (proj) {
        if (farz == nearz || endz == startz) {
            a = 0.0f;
            c = 0.0f;
        } else {
            A = 1.0f / (endz - startz);
            a = A * (farz - nearz);
            c = A * (startz - nearz);
        }
    } else {
        if (farz == nearz || endz == startz) {
            A = 0.0f;
            B = 0.5f;
            C = 0.0f;
        } else {
            A = (farz * nearz) / ((farz - nearz) * (endz - startz));
            B = farz / (farz - nearz);
            C = startz / (endz - startz);
        }

        B_mant = B;
        B_expn = 0;
        while (B_mant > 1.0) {
            B_mant /= 2;
            B_expn++;
        }
        while (B_mant > 0 && B_mant < 0.5) {
            B_mant *= 2;
            B_expn--;
        }

        a = A / (1 << (B_expn + 1));
        b_m = (8.388638e6f * B_mant);
        b_s = B_expn + 1;
        c = C;

        fog1 = __rlwimi(fog1, b_m, 0, 8, 31);
        fog1 = __rlwimi(fog1, 0xEF, 24, 0, 7);
        fog2 = __rlwimi(fog2, b_s, 0, 27, 31);
        fog2 = __rlwimi(fog2, 0xF0, 24, 0, 7);
    }

    a_hex = *(u32 *)&a;
    c_hex = *(u32 *)&c;

    fog0 = __rlwimi(fog0, (a_hex >> 12) & 0x7FF, 0, 21, 31);
    fog0 = __rlwimi(fog0, (a_hex >> 23) & 0xFF, 11, 13, 20);
    fog0 = __rlwimi(fog0, (a_hex >> 31), 19, 12, 12);
    fog0 = __rlwimi(fog0, 0xEE, 24, 0, 7);

    fog3 = __rlwimi(fog3, (c_hex >> 12) & 0x7FF, 0, 21, 31);
    fog3 = __rlwimi(fog3, (c_hex >> 23) & 0xFF, 11, 13, 20);
    fog3 = __rlwimi(fog3, (c_hex >> 31), 19, 12, 12);
    fog3 = __rlwimi(fog3, proj, 20, 11, 11);
    fog3 = __rlwimi(fog3, fsel, 21, 8, 10);
    fog3 = __rlwimi(fog3, 0xF1, 24, 0, 7);

    fogclr = __rlwimi(fogclr, color.b, 0, 24, 31);
    fogclr = __rlwimi(fogclr, color.g, 8, 16, 23);
    fogclr = __rlwimi(fogclr, color.r, 16, 8, 15);
    fogclr = __rlwimi(fogclr, 0xF2, 24, 0, 7);

    GX_WRITE_U8(0x61);
    GX_WRITE_S32(fog0);
    GX_WRITE_U8(0x61);
    GX_WRITE_S32(fog1);
    GX_WRITE_U8(0x61);
    GX_WRITE_S32(fog2);
    GX_WRITE_U8(0x61);
    GX_WRITE_S32(fog3);
    GX_WRITE_U8(0x61);
    GX_WRITE_S32(fogclr);

    gx->bpSentNot = 0;
}

__declspec(section ".fzgxpool")
void GXSetFogRangeAdj(GXBool enable, u16 center, GXFogAdjTable *table) {
    u32 fogRangeReg;
    u32 fogRangeRegK;
    u32 i;
    if (enable) {
        for (i = 0; i < 10; i += 2) {
            fogRangeRegK = 0;
            (fogRangeRegK) = (fogRangeRegK &
                              ~(((1 << ((GX_BP_FOGRANGEK_HI_END - GX_BP_FOGRANGEK_HI_ST + 1))) - 1)
                                << (31 - (GX_BP_FOGRANGEK_HI_ST) -
                                    ((GX_BP_FOGRANGEK_HI_END - GX_BP_FOGRANGEK_HI_ST + 1)) + 1))) |
                             ((int)(table->fogVals[i])
                              << (31 - (GX_BP_FOGRANGEK_HI_ST) -
                                  ((GX_BP_FOGRANGEK_HI_END - GX_BP_FOGRANGEK_HI_ST + 1)) + 1));
            (fogRangeRegK) = (fogRangeRegK &
                              ~(((1 << ((GX_BP_FOGRANGEK_LO_END - GX_BP_FOGRANGEK_LO_ST + 1))) - 1)
                                << (31 - (GX_BP_FOGRANGEK_LO_ST) -
                                    ((GX_BP_FOGRANGEK_LO_END - GX_BP_FOGRANGEK_LO_ST + 1)) + 1))) |
                             ((int)(table->fogVals[i + 1])
                              << (31 - (GX_BP_FOGRANGEK_LO_ST) -
                                  ((GX_BP_FOGRANGEK_LO_END - GX_BP_FOGRANGEK_LO_ST + 1)) + 1));
            (fogRangeRegK) =
                (fogRangeRegK & ~(((1 << ((7 - 0 + 1))) - 1) << (31 - (0) - ((7 - 0 + 1)) + 1))) |
                ((int)(GX_BP_REG_FOGRANGEK0 + (i / 2)) << (31 - (0) - ((7 - 0 + 1)) + 1));
            GX_WRITE_S8(GX_FIFO_CMD_LOAD_BP_REG);
            GX_WRITE_S32((fogRangeRegK));
            ;
        }
    }
    fogRangeReg = 0;
    (fogRangeReg) =
        (fogRangeReg & ~(((1 << ((GX_BP_FOGRANGE_CENTER_END - GX_BP_FOGRANGE_CENTER_ST + 1))) - 1)
                         << (31 - (GX_BP_FOGRANGE_CENTER_ST) -
                             ((GX_BP_FOGRANGE_CENTER_END - GX_BP_FOGRANGE_CENTER_ST + 1)) + 1))) |
        ((int)(center + 342) << (31 - (GX_BP_FOGRANGE_CENTER_ST) -
                                 ((GX_BP_FOGRANGE_CENTER_END - GX_BP_FOGRANGE_CENTER_ST + 1)) + 1));
    (fogRangeReg) =
        (fogRangeReg & ~(((1 << ((GX_BP_FOGRANGE_ENABLED_END - GX_BP_FOGRANGE_ENABLED_ST + 1))) - 1)
                         << (31 - (GX_BP_FOGRANGE_ENABLED_ST) -
                             ((GX_BP_FOGRANGE_ENABLED_END - GX_BP_FOGRANGE_ENABLED_ST + 1)) + 1))) |
        ((int)(enable) << (31 - (GX_BP_FOGRANGE_ENABLED_ST) -
                           ((GX_BP_FOGRANGE_ENABLED_END - GX_BP_FOGRANGE_ENABLED_ST + 1)) + 1));
    (fogRangeReg) =
        (fogRangeReg & ~(((1 << ((7 - 0 + 1))) - 1) << (31 - (0) - ((7 - 0 + 1)) + 1))) |
        ((int)(GX_BP_REG_FOGRANGE) << (31 - (0) - ((7 - 0 + 1)) + 1));
    GX_WRITE_S8(GX_FIFO_CMD_LOAD_BP_REG);
    GX_WRITE_S32((fogRangeReg));
    ;
    gx->bpSentNot = ((GXBool)0);
}

#define SET_REG_FIELD_RLWIMI(reg, size, shift, val) \
    ((reg) = __rlwimi((reg), (val), (shift), 32 - (shift) - (size), 31 - (shift)))

__declspec(section ".fzgxpool")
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

__declspec(section ".fzgxpool")
void fn_80037B68(u8 enable) {
    u32 reg = gx->cmode0;

    SET_REG_FIELD_RLWIMI(reg, 1, 3, enable);
    GX_FIFO_LITERAL_U8(0x61);
    GX_FIFO_LITERAL_U32(reg);
    gx->cmode0 = reg;
    gx->bpSentNot = 0;
}

__declspec(section ".fzgxpool")
void fn_80037B94(u8 enable) {
    u32 reg = gx->cmode0;

    SET_REG_FIELD_RLWIMI(reg, 1, 4, enable);
    GX_FIFO_LITERAL_U8(0x61);
    GX_FIFO_LITERAL_U32(reg);
    gx->cmode0 = reg;
    gx->bpSentNot = 0;
}

__declspec(section ".fzgxpool")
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

__declspec(section ".fzgxpool")
void GXSetZCompLoc(u32 arg0) {
    GXData *state = gx;
    u32 value;

    state->peCtrl = (state->peCtrl & 0xffffffbf) | ((arg0 & 0xff) << 6);
    GX_WRITE_U8(0x61);
    value = state->peCtrl;
    GX_WRITE_U32(value);
    state->bpSentNot = 0;
}

#define GET_REG_FIELD(reg, size, shift) (((reg) >> (shift)) & ((1 << (size)) - 1))

extern u32 lbl_8012B3E0[8];

void fn_80037C2C(s32 pix_fmt, s32 z_fmt) {
    u32 old_pe_ctrl;
    u8 aa;

    old_pe_ctrl = gx->peCtrl;
    gx->peCtrl = __rlwimi(gx->peCtrl, lbl_8012B3E0[pix_fmt], 0, 29, 31);
    gx->peCtrl = __rlwimi(gx->peCtrl, z_fmt, 3, 26, 28);
    if (old_pe_ctrl != gx->peCtrl) {
        GX_WRITE_RAS_REG(gx->peCtrl);
        if (pix_fmt == 2) {
            aa = 1;
        } else {
            aa = 0;
        }
        gx->genMode = __rlwimi(gx->genMode, aa, 9, 22, 22);
        gx->dirtyState |= 4;
    }
    if (lbl_8012B3E0[pix_fmt] == 4) {
        gx->cmode1 = __rlwimi(gx->cmode1, (pix_fmt - 4) & 3, 9, 21, 22);
        gx->cmode1 = __rlwimi(gx->cmode1, 0x42, 24, 0, 7);
        GX_WRITE_RAS_REG(gx->cmode1);
    }
    gx->bpSentNot = 0;
}

__declspec(section ".fzgxpool")
void fn_80037D14(u8 enable) {
    u32 reg = gx->cmode0;

    SET_REG_FIELD_RLWIMI(reg, 1, 2, enable);
    GX_FIFO_LITERAL_U8(0x61);
    GX_FIFO_LITERAL_U32(reg);
    gx->cmode0 = reg;
    gx->bpSentNot = 0;
}

__declspec(section ".fzgxpool")
void fn_80037D40(u8 enable, u8 alpha) {
    u32 reg = gx->cmode1;

    SET_REG_FIELD_RLWIMI(reg, 8, 0, alpha);
    SET_REG_FIELD_RLWIMI(reg, 1, 8, enable);
    GX_FIFO_LITERAL_U8(0x61);
    GX_FIFO_LITERAL_U32(reg);
    gx->cmode1 = reg;
    gx->bpSentNot = 0;
}

__declspec(section ".fzgxpool")
void GXSetFieldMask(GXBool odd_mask, GXBool even_mask) {
    u32 reg = 0;
    reg = __rlwimi(reg, even_mask, 0, 31, 31);
    reg = __rlwimi(reg, odd_mask, 1, 30, 30);
    reg = __rlwimi(reg, 0x44, 24, 0, 7);
    GX_WRITE_U8(0x61);
    GX_WRITE_U32(reg);
    gx->bpSentNot = 0;
}

extern void __GXFlushTextureState(void);

__declspec(section ".fzgxpool")
void GXSetFieldMode(u8 field_mode, u8 half_aspect_ratio) {
    GXData *state = gx;
    state->lpSize = __rlwimi(state->lpSize, half_aspect_ratio, 22, 9, 9);
    GX_WRITE_U8(0x61);
    GX_WRITE_U32(state->lpSize);
    __GXFlushTextureState();
    GX_WRITE_U8(0x61);
    GX_WRITE_U32(((field_mode & 0xFF) | 0x68000000));
    __GXFlushTextureState();
}
