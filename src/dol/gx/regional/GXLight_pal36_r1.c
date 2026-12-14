/* PAL (GFZP01) sub-range fragment of dol/gx/GXLight.c (lot 36): the USA source with PAL's GX layout (include/dolphin/gx/GXPriv.h, VERSION_GFZP01) and the functions of this run only. USA does not build this file. */
#include <dolphin/gx.h>
#include <dolphin/gx/GXPriv.h>
#include "types.h"
#include "fzgx_endian.h"
#include "psvec_fifo.h"
#include "dolphin/hw_regs.h"
#include <types.h>

typedef enum _GXSpotFn {
    GX_SP_OFF,
    GX_SP_FLAT,
    GX_SP_COS,
    GX_SP_COS2,
    GX_SP_SHARP,
    GX_SP_RING1,
    GX_SP_RING2,
} GXSpotFn;

typedef struct _GXLightObj {
    u32 dummy[16];
} GXLightObj;

struct __GXLightObjInt_struct {
    u32 reserved[3];
    u32 Color;
    f32 a[3];
    f32 k[3];
    f32 lpos[3];
    f32 ldir[3];
};

extern f32 fn_80088624(f32);

void fn_80035420(GXLightObj *lt_obj, f32 cutoff, GXSpotFn spot_func);

typedef enum _GXDistAttnFn {
    GX_DA_OFF,
    GX_DA_GENTLE,
    GX_DA_MEDIUM,
    GX_DA_STEEP,
} GXDistAttnFn;

void GXInitLightDistAttn(GXLightObj *lt_obj, f32 ref_dist, f32 ref_br, GXDistAttnFn dist_func);

void fn_80035680(GXLightObj *lt_obj, f32 x, f32 y, f32 z);

void fn_80035690(GXLightObj *lt_obj, f32 nx, f32 ny, f32 nz);

void fn_800356AC(GXLightObj *lt_obj, GXColor color);

void fn_800356B8(void *light_obj, u32 light_id);

#define SET_REG_FIELD(reg, size, shift, val) \
    ((reg) = ((reg) & ~(((1 << (size)) - 1) << (shift))) | ((val) << (shift)))

void fn_80035734(s32 chan, GXColor color);

void fn_80035828(s32 chan, GXColor color);

void fn_8003591C(u8 value) {
    gx->genMode = __rlwimi(gx->genMode, value, 4, 25, 27);
    GX_FIFO_LITERAL_U8(0x10);
    GX_FIFO_LITERAL_U32(0x1009);
    GX_FIFO_LITERAL_U32(value);
    gx->dirtyState |= 4;
}

void fn_80035960(s32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, s32 arg6);
