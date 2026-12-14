/* PAL (GFZP01) sub-range fragment of dol/gx/GXGeometry.c (lot 36): the USA source with PAL's GX layout (include/dolphin/gx/GXPriv.h, VERSION_GFZP01) and the functions of this run only. USA does not build this file. */
#include <types.h>
#include "sdk_addresses.h"
#include "types.h"
#include <dolphin/gx.h>
#include <dolphin/gx/GXPriv.h>
#define SET_REG_FIELD_RL(reg, size, shift, val) \
    ((reg) = __rlwimi((reg), (val), (shift), 32 - (shift) - (size), 31 - (shift)))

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

void GXSetLineWidth(u8 width, GXTexOffset offsets) {
    GXData *data = gx;
    data->lpSize = __rlwimi(data->lpSize, (int)(width), 0, 24, 31);
    data->lpSize = __rlwimi(data->lpSize, (int)(offsets), 16, 13, 15);
    GX_WRITE_U8(0x61);
    GX_WRITE_U32(data->lpSize);
    data->bpSentNot = 0;
}

void GXSetPointSize(u8 width, GXTexOffset offsets) {
    GXData *data = gx;
    data->lpSize = __rlwimi(data->lpSize, width, 8, 16, 23);
    data->lpSize = __rlwimi(data->lpSize, offsets, 19, 10, 12);
    GX_WRITE_U8(0x61);
    GX_WRITE_U32(data->lpSize);
    data->bpSentNot = 0;
}

void fn_80034834(u32 arg0, u32 arg1, u32 arg2);

void fn_80034890(s32 mode);

void GXSetCoPlanar(u8 enable);

void __GXSetGenMode(void);
