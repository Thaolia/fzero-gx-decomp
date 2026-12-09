#include "types.h"
#include "mmu_addr.h"
#include "sofdec/mpv_context.h"
#include "sfxmc.h"
#include "psvec_quant.h"

typedef struct Stride {
    u32 off0;
    u32 off1;
} Stride;

typedef struct Src {
    u8 *base0;
    u8 *base1;
    u8 *base2;
} Src;

typedef struct Dst {
    u8 *base0;
    u8 *base1;
    u8 *base2;
    s16 count0;
    s16 count1;
} Dst;

typedef struct McBiSrc {
    u8 pad_0[4];
    s16 *coef;
    u8 *pred0;
    u8 *pred1;
} McBiSrc;

typedef struct McBlock {
    u8 *dst;
    u32 stride;
} McBlock;

typedef struct McDst {
    u8 pad_0[4];
    McBlock blocks[6];
} McDst;

typedef struct McSrc {
    u8 pad_0[4];
    s16 *coef;
    u8 *pred;
} McSrc;

#include "fzgx_layout.h"
#if !FZGX_RETAIL_LAYOUT
/* Dst, Src, McSrc, McBiSrc and McDst are views of the plane sets, the macroblock sources and the output
 * blocks (their pointers widen, the words after them follow). */
_Static_assert(sizeof(Dst) == sizeof(MPVPlaneSet), "Dst is an MPVPlaneSet");
_Static_assert(LAYOUT_OFFSETOF(Dst, count0) == LAYOUT_OFFSETOF(MPVPlaneSet, chroma_stride), "Dst.count0");
_Static_assert(LAYOUT_OFFSETOF(Dst, count1) == LAYOUT_OFFSETOF(MPVPlaneSet, luma_stride), "Dst.count1");
_Static_assert(LAYOUT_OFFSETOF(McSrc, coef) == LAYOUT_OFFSETOF(MPVMacroblockSources, residual), "McSrc.coef");
_Static_assert(LAYOUT_OFFSETOF(McSrc, pred) == LAYOUT_OFFSETOF(MPVMacroblockSources, prediction0), "McSrc.pred");
_Static_assert(LAYOUT_OFFSETOF(McBiSrc, pred1) == LAYOUT_OFFSETOF(MPVMacroblockSources, prediction1), "McBiSrc.pred1");
_Static_assert(LAYOUT_OFFSETOF(McDst, blocks) == LAYOUT_OFFSETOF(MPVOutputBlocks, blocks), "McDst.blocks");
_Static_assert(sizeof(McBlock) == sizeof(MPVOutputBlock), "McBlock is an MPVOutputBlock");
#endif

extern void fn_12_112D4(Stride *stride, Src *src, Dst *dst);
extern const f32 lbl_12_rodata_9E8[2];
extern MPVMCFunction lbl_12_bss_6968[2][2][2];
extern MPVMCFunction lbl_12_bss_6948[2][2][2];
extern void fn_12_12324(u8 *src, MPVOutputBlocks *table, void *unused);
extern void fn_12_11F5C(MPVContext_u1 *context, u8 *destination, MPVBlockOffsets *offsets, const MPVPlaneSet *planes, const MPVMotionInfo *motion);
extern void fn_12_118E8(McBiSrc *src, McDst *out, s32 cbp);
extern uptr fn_12_11CE0(McSrc *src, McDst *out, s32 cbp);
extern void fn_12_DC78(MPVMCContext_u1 *context);
extern void fn_12_1FADC(MPVMCContext_u1 *context);
extern void fn_12_D55C(MPVMCContext_u1 *context);
extern void fn_12_D948(MPVMCContext_u1 *context);
extern void fn_12_D42C(MPVMCContext_u1 *context);
extern void fn_12_1F1AC(MPVMCContext_u1 *context);
extern void fn_12_1F61C(MPVMCContext_u1 *context);
extern void fn_12_1EF80(MPVMCContext_u1 *context);


/* fzgx:begin fn_12_112D4 */
/* --- rel/movie_module/fn_12_112D4.c --- */



/* One 8x8 block row pair: two 8-byte rows a stride apart, then advance two rows. */
#define ROW2_DCBZ(_n) \
    __dcbz(d, 0); \
    f0 = *(f64 *)s; \
    __dcbz(d, (_n) * 8); \
    f1 = *(f64 *)(s + (_n) * 8); \
    s += (_n) * 16; \
    *(f64 *)d = f0; \
    *(f64 *)(d + (_n) * 8) = f1; \
    d += (_n) * 16

#define ROW2(_n) \
    f0 = *(f64 *)s; \
    f1 = *(f64 *)(s + (_n) * 8); \
    s += (_n) * 16; \
    *(f64 *)d = f0; \
    *(f64 *)(d + (_n) * 8) = f1; \
    d += (_n) * 16

/* One 16-byte row, then advance one row. */
#define ROW16_DCBZ(_n) \
    __dcbz(d, 0); \
    f0 = *(f64 *)s; \
    f1 = *(f64 *)(s + 8); \
    s += (_n) * 8; \
    *(f64 *)d = f0; \
    *(f64 *)(d + 8) = f1; \
    d += (_n) * 8

#define ROW16(_n) \
    f0 = *(f64 *)s; \
    f1 = *(f64 *)(s + 8); \
    s += (_n) * 8; \
    *(f64 *)d = f0; \
    *(f64 *)(d + 8) = f1; \
    d += (_n) * 8

void fn_12_112D4(Stride *stride, Src *src, Dst *dst) {
    s32 n;
    u8 *s;
    u8 *d;
    f64 f0;
    f64 f1;

    n = dst->count0 / 8;
    if ((stride->off0 & 0x1F) == 0) {
        s = src->base0 + stride->off0;
        d = dst->base0 + stride->off0;
        ROW2_DCBZ(n); ROW2_DCBZ(n); ROW2_DCBZ(n); ROW2_DCBZ(n);
        s = src->base1 + stride->off0;
        d = dst->base1 + stride->off0;
        ROW2_DCBZ(n); ROW2_DCBZ(n); ROW2_DCBZ(n); ROW2_DCBZ(n);
    } else {
        s = src->base0 + stride->off0;
        d = dst->base0 + stride->off0;
        ROW2(n); ROW2(n); ROW2(n); ROW2(n);
        s = src->base1 + stride->off0;
        d = dst->base1 + stride->off0;
        ROW2(n); ROW2(n); ROW2(n); ROW2(n);
    }

    n = dst->count1 / 8;
    if ((stride->off1 & 0x1F) == 0) {
        s = src->base2 + stride->off1;
        d = dst->base2 + stride->off1;
        ROW16_DCBZ(n); ROW16_DCBZ(n); ROW16_DCBZ(n); ROW16_DCBZ(n);
        ROW16_DCBZ(n); ROW16_DCBZ(n); ROW16_DCBZ(n); ROW16_DCBZ(n);
        ROW16_DCBZ(n); ROW16_DCBZ(n); ROW16_DCBZ(n); ROW16_DCBZ(n);
        ROW16_DCBZ(n); ROW16_DCBZ(n); ROW16_DCBZ(n); ROW16_DCBZ(n);
    } else {
        s = src->base2 + stride->off1;
        d = dst->base2 + stride->off1;
        ROW16(n); ROW16(n); ROW16(n); ROW16(n);
        ROW16(n); ROW16(n); ROW16(n); ROW16(n);
        ROW16(n); ROW16(n); ROW16(n); ROW16(n);
        ROW16(n); ROW16(n); ROW16(n); ROW16(n);
    }
}
#undef ROW2_DCBZ
#undef ROW2
#undef ROW16_DCBZ
#undef ROW16
/* fzgx:end fn_12_112D4 */

/* fzgx:begin fn_12_11860 */
#pragma use_lmw_stmw on

/* --- rel/movie_module/fn_12_11860.c --- */
void fn_12_11860(MPVContext_u1 *context, s32 count) {
    MPVBlockOffsets local;
    MPVPlaneSet *first = &context->frame_buffers.forward;
    MPVPlaneSet *second = first + 1;

    while (--count) {
        context->get_offsets(context, context->macroblock_index - count, &local, first);
        fn_12_112D4((Stride *)&local, (Src *)first, (Dst *)second);
    }
}
/* fzgx:end fn_12_11860 */

/* fzgx:begin fn_12_118E8 */
/* --- rel/movie_module/fn_12_118E8.c --- */
void fn_12_118E8(McBiSrc *src, McDst *out, s32 cbp) {
    u8 *pred1;
    u8 *d;
    u32 stride;
    u8 *pred0;
    s16 *coef;
    McBlock *blk;
    s32 i;
    s32 j;

    coef = src->coef;
    pred0 = src->pred0;
    sfxmc_load_bias(lbl_12_rodata_9E8);
    blk = out->blocks;
    pred1 = src->pred1;
    for (i = 0; i < 6; i++) {
        d = blk->dst;
        stride = blk->stride;
        blk++;
        if (cbp >= 0) {
            if (((uptr)d & 0x1F) == 0) {
                coef += 64;
                for (j = 4; j != 0; j--) {
                    __dcbz(d, 0);
                    sfxmc_avg_row0(pred0, pred1, d);
                    d += stride;
                    __dcbz(d, 0);
                    sfxmc_avg_row1(pred0, pred1, d);
                    d += stride;
                    pred0 += 0x10;
                    pred1 += 0x10;
                }
            } else {
                coef += 64;
                for (j = 4; j != 0; j--) {
                    sfxmc_avg_row0(pred0, pred1, d);
                    d += stride;
                    sfxmc_avg_row1(pred0, pred1, d);
                    d += stride;
                    pred0 += 0x10;
                    pred1 += 0x10;
                }
            }
        } else if (((uptr)d & 0x1F) == 0) {
            for (j = 4; j != 0; j--) {
                __dcbz(d, 0);
                sfxmc_avg_add_row0(coef, pred0, pred1, d);
                d += stride;
                __dcbz(d, 0);
                sfxmc_avg_add_row1(coef, pred0, pred1, d);
                d += stride;
                pred0 += 0x10;
                pred1 += 0x10;
                coef += 0x10;
            }
        } else {
            for (j = 4; j != 0; j--) {
                sfxmc_avg_add_row0(coef, pred0, pred1, d);
                d += stride;
                sfxmc_avg_add_row1(coef, pred0, pred1, d);
                d += stride;
                pred0 += 0x10;
                pred1 += 0x10;
                coef += 0x10;
            }
        }
        cbp <<= 1;
    }
}
/* fzgx:end fn_12_118E8 */

/* fzgx:begin fn_12_11CE0 */
/* --- rel/movie_module/fn_12_11CE0.c --- */
/* Six 8x8 blocks: a coded block adds its residual to the prediction, an
 * uncoded one copies the prediction; aligned destinations are zeroed by line
 * first so the stores do not fetch them. */
uptr fn_12_11CE0(McSrc *src, McDst *out, s32 cbp) {
    s16 * coef_base;
    u8 *d;
    s16 *coef;
    s16 *next_coef;
    McBlock *blk;
    u8 * q2;
    u8 *pred;
    s32 i;
    s32 j;
    u32 stride;
    u8 *q;
    u32 n;
    f64 f8;
    f64 f9;
    f64 f10;
    f64 f11;

    coef_base = src->coef;
    coef = coef_base;
    blk = out->blocks;
    pred = src->pred;
    for (i = 0; i < 6; i++) {
        d = blk->dst;
        stride = blk->stride;
        blk++;
        if (cbp >= 0) {
            next_coef = coef + 64;
            n = stride / 8;
            if (((uptr)d & 0x1F) == 0) {
                __dcbz(d, 0);
                f8 = ((f64 *)pred)[0];
                f9 = ((f64 *)pred)[1];
                f10 = ((f64 *)pred)[2];
                f11 = ((f64 *)pred)[3];
                *(f64 *)d = f8;
                q = d + n * 8;
                __dcbz(q, 0);
                *(f64 *)q = f9;
                q += n * 8;
                __dcbz(q, 0);
                *(f64 *)q = f10;
                q += n * 8;
                __dcbz(q, 0);
                *(f64 *)q = f11;
                q += n * 8;
                __dcbz(q, 0);
                f8 = ((f64 *)pred)[4];
                f9 = ((f64 *)pred)[5];
                f10 = ((f64 *)pred)[6];
                f11 = ((f64 *)pred)[7];
                *(f64 *)q = f8;
                q += n * 8;
                __dcbz(q, 0);
                *(f64 *)q = f9;
                q += n * 8;
                __dcbz(q, 0);
                *(f64 *)q = f10;
                q += n * 8;
                __dcbz(q, 0);
                *(f64 *)q = f11;
            } else {
                f8 = ((f64 *)pred)[0];
                f9 = ((f64 *)pred)[1];
                f10 = ((f64 *)pred)[2];
                f11 = ((f64 *)pred)[3];
                *(f64 *)d = f8;
                q2 = d + n * 8;
                *(f64 *)q2 = f9;
                q2 += n * 8;
                *(f64 *)q2 = f10;
                q2 += n * 8;
                *(f64 *)q2 = f11;
                q2 += n * 8;
                f8 = ((f64 *)pred)[4];
                f9 = ((f64 *)pred)[5];
                f10 = ((f64 *)pred)[6];
                f11 = ((f64 *)pred)[7];
                *(f64 *)q2 = f8;
                q2 += n * 8;
                *(f64 *)q2 = f9;
                q2 += n * 8;
                *(f64 *)q2 = f10;
                *(f64 *)(q2 + n * 8) = f11;
            }
            pred += 0x40;
        } else if (((uptr)d & 0x1F) == 0) {
            for (j = 4; j != 0; j--) {
                __dcbz(d, 0);
                sfxmc_add_row0(coef, pred, d);
                d += stride;
                __dcbz(d, 0);
                sfxmc_add_row1(coef, pred, d);
                d += stride;
                pred += 0x10;
                coef += 0x10;
            }
            next_coef = coef;
        } else {
            for (j = 4; j != 0; j--) {
                sfxmc_add_row0(coef, pred, d);
                d += stride;
                sfxmc_add_row1(coef, pred, d);
                d += stride;
                pred += 0x10;
                coef += 0x10;
            }
            next_coef = coef;
        }
        coef = next_coef;
        cbp <<= 1;
    }
    return (uptr)pred;
}
/* fzgx:end fn_12_11CE0 */

/* fzgx:begin fn_12_11F5C */
/* --- rel/movie_module/fn_12_11F5C.c --- */
static inline MPVMCFunction *mpvumc_ChromaRow(u32 mc_table, u32 vertical) {
    return lbl_12_bss_6968[mc_table][vertical & 1];
}

void fn_12_11F5C(MPVContext_u1 *context, u8 *destination, MPVBlockOffsets *offsets,
                 const MPVPlaneSet *planes, const MPVMotionInfo *motion) {
    s32 horizontal;
    s32 vertical;
    s32 chroma_stride;
    s32 luma_stride;
    s32 chroma_offset;
    s32 luma_offset;
    MPVMCContext_u1 *mc;
    MPVMCFunction chroma_function;
    MPVMCFunction luma_function;
    s32 mc_table;
    s32 luma_extra;
    s32 chroma_extra;
    const u8 *reference;

    mc_table = context->condition_state.decoder.mc_table;
    luma_stride = planes->luma_stride;
    chroma_stride = planes->chroma_stride;
    context->get_offsets(context, context->macroblock_index, offsets, planes);
    mc = &context->mc;
    horizontal = motion->horizontal;
    vertical = motion->vertical;
    luma_offset = offsets->luma + (horizontal >> 1) + (vertical >> 1) * luma_stride;
    luma_extra = horizontal & 1;
    luma_function = lbl_12_bss_6948[mc_table][vertical & 1][luma_extra];
    luma_extra &= mc_table;
    chroma_offset = offsets->chroma + ((horizontal / 2) >> 1) + ((vertical / 2) >> 1) * chroma_stride;
    chroma_extra = (horizontal / 2) & 1;
    chroma_function = mpvumc_ChromaRow(mc_table, vertical / 2)[chroma_extra];
    chroma_extra &= mc_table;
    mc->reference_stride = chroma_stride;
    mc->destination = destination;
    reference = planes->planes[0] + chroma_offset;
    mc->reference0 = reference;
    mc->reference1 = reference + chroma_stride + chroma_extra;
    chroma_function(mc);
    mc->destination = destination + 0x40;
    reference = planes->planes[1] + chroma_offset;
    mc->reference0 = reference;
    mc->reference1 = reference + chroma_stride + chroma_extra;
    chroma_function(mc);
    mc->reference_stride = luma_stride;
    mc->destination = destination + 0x80;
    reference = planes->planes[2] + luma_offset;
    mc->reference0 = reference;
    mc->reference1 = luma_stride + luma_extra + reference;
    luma_function(mc);
}
#pragma use_lmw_stmw reset
/* fzgx:end fn_12_11F5C */

/* fzgx:begin fn_12_120E4 */
#pragma opt_propagation off
void fn_12_120E4(MPVContext_u1 *context) {
    MPVBlockOffsets local;
    MPVPlaneSet *data = &context->frame_buffers.forward;
    MPVMacroblockSources *header = &context->sources;
    MPVMotionInfo *end = &context->forward_motion;

    fn_12_11F5C(context, header->prediction0, &local, data, end);
    fn_12_11F5C(context, header->prediction1, &local, data + 1, &context->backward_motion);

    context->output_blocks.blocks[0].destination = context->output.planes[0] + local.chroma;
    context->output_blocks.blocks[1].destination = context->output.planes[1] + local.chroma;
    context->output_blocks.blocks[2].destination = context->output.planes[2] + local.luma;
    context->output_blocks.blocks[3].destination = context->output_blocks.blocks[2].destination + 8;
    context->output_blocks.blocks[4].destination = context->output_blocks.blocks[2].destination + ((s32)context->output.luma_stride << 3);
    context->output_blocks.blocks[5].destination = context->output_blocks.blocks[4].destination + 8;

    {
        MPVOutputBlocks *p120 = &context->output_blocks;
        fn_12_118E8((McBiSrc *)header, (McDst *)p120, context->cbp_mask);
    }
}
#pragma opt_propagation reset
/* fzgx:end fn_12_120E4 */

/* fzgx:begin fn_12_121BC */
#pragma opt_propagation off
void fn_12_121BC(MPVContext_u1 *context) {
    MPVBlockOffsets local;
    u8 *base = (u8 *)&context->sources;
    MPVOutputBlocks *blocks;
    u8 *p120;

    fn_12_11F5C(context, context->sources.prediction0, &local, &context->frame_buffers.backward, &context->backward_motion);
    p120 = (u8 *)&context->output_blocks;
    blocks = &context->output_blocks;
    blocks->blocks[0].destination = context->output.planes[0] + local.chroma;
    blocks->blocks[1].destination = context->output.planes[1] + local.chroma;
    blocks->blocks[2].destination = context->output.planes[2] + local.luma;
    blocks->blocks[3].destination = blocks->blocks[2].destination + 8;
    blocks->blocks[4].destination = blocks->blocks[2].destination + ((s32)context->output.luma_stride << 3);
    blocks->blocks[5].destination = blocks->blocks[4].destination + 8;
    fn_12_11CE0((McSrc *)(void *)base, (McDst *)(void *)p120, context->cbp_mask);
}
/* fzgx:end fn_12_121BC */

/* fzgx:begin fn_12_12270 */
/* --- rel/movie_module/fn_12_12270.c --- */
void fn_12_12270(MPVContext_u1 *context) {
    MPVBlockOffsets local;
    u8 *lab_t1;
    u8 *base;

    base = (u8 *)&context->sources;
    lab_t1 = context->sources.prediction0;
    fn_12_11F5C(context, lab_t1, &local, &context->frame_buffers.forward, &context->forward_motion);
    context->output_blocks.blocks[0].destination = context->output.planes[0] + local.chroma;
    context->output_blocks.blocks[1].destination = context->output.planes[1] + local.chroma;
    context->output_blocks.blocks[2].destination = context->output.planes[2] + local.luma;
    context->output_blocks.blocks[3].destination = context->output_blocks.blocks[2].destination + 8;
    context->output_blocks.blocks[4].destination = context->output_blocks.blocks[2].destination + ((s32)context->output.luma_stride << 3);
    context->output_blocks.blocks[5].destination = context->output_blocks.blocks[4].destination + 8;
    {
        u8 *p120 = (u8 *)&context->output_blocks;
        fn_12_11CE0((McSrc *)(void *)base, (McDst *)(void *)p120, context->cbp_mask);
    }
}
/* fzgx:end fn_12_12270 */

/* fzgx:begin fn_12_12324 */
#pragma opt_dead_assignments reset

/* --- rel/movie_module/fn_12_12324.c --- */
void fn_12_12324(u8 *src, MPVOutputBlocks *table, void *unused) {
    MPVOutputBlock *q;
    s32 count;
    u32 stride;
    u8 *p;
    s32 i;

    q = table->blocks;
    count = 6;
    do {
        p = q->destination;
        stride = q->stride;
        q++;
        if (((uptr)p & 0x1F) == 0) {
            for (i = 2; i != 0; i--) {
                __dcbz(p, 0);
                psq3_row(src, p);
                p += stride;
                __dcbz(p, 0);
                psq3_row(src + 0x10, p);
                p += stride;
                __dcbz(p, 0);
                psq3_row(src + 0x20, p);
                p += stride;
                __dcbz(p, 0);
                psq3_row(src + 0x30, p);
                p += stride;
                src += 0x40;
            }
        } else {
            for (i = 2; i != 0; i--) {
                psq3_row(src, p);
                p += stride;
                psq3_row(src + 0x10, p);
                p += stride;
                psq3_row(src + 0x20, p);
                p += stride;
                psq3_row(src + 0x30, p);
                p += stride;
                src += 0x40;
            }
        }
    } while (--count > 0);
}
#pragma opt_propagation reset
/* fzgx:end fn_12_12324 */

/* fzgx:begin fn_12_124A0 */
void fn_12_124A0(MPVContext_u1 *context) {
    MPVBlockOffsets local;
    MPVOutputBlocks *output = &context->output_blocks;
    MPVPlaneSet *data = &context->output;
    s32 offset;

    context->get_offsets(context, context->macroblock_index, &local, data);
    offset = data->luma_stride;
    offset = offset << 3;
    output->blocks[0].destination = data->planes[0] + local.chroma;
    output->blocks[1].destination = data->planes[1] + local.chroma;
    output->blocks[2].destination = data->planes[2] + local.luma;
    output->blocks[3].destination = output->blocks[2].destination + 8;
    output->blocks[4].destination = output->blocks[2].destination + offset;
    output->blocks[5].destination = output->blocks[4].destination + 8;
    fn_12_12324((u8 *)context->transform.blocks, output, context->clip_base);
}
/* fzgx:end fn_12_124A0 */

/* fzgx:begin fn_12_12564 */
/* Original assembly (CodeWarrior asm function): programs GQR4, GQR3 and GQR5, the quantizer formats of the
 * motion-compensation row kernels above (sfxmc.h) and of the frame setup that calls it. */
#ifdef __MWERKS__
asm void fn_12_12564(void) {
    nofralloc
    li r0, 0x4
    oris r0, r0, 0x4
    mtspr GQR4, r0
    li r0, 0x4
    oris r0, r0, 0x7
    mtspr GQR3, r0
    li r0, 0x3f04
    oris r0, r0, 0x3f07
    mtspr GQR5, r0
    blr
}
#else
void fn_12_12564(void) {
    fzgx_platform_set_gqr(4, 0x00040004);
    fzgx_platform_set_gqr(3, 0x00070004);
    fzgx_platform_set_gqr(5, 0x3F073F04);
}
#endif
/* fzgx:end fn_12_12564 */

/* fzgx:begin fn_12_1258C */
/* --- rel/movie_module/fn_12_1258C.c --- */
// fn_12_1258C: empty in retail (single blr).
void fn_12_1258C(void *context) {
}
/* fzgx:end fn_12_1258C */

/* fzgx:begin fn_12_12590 */
/* --- rel/movie_module/fn_12_12590.c --- */
void fn_12_12590(MPVContext_u1 *m) {
    s16 *fzgx_value;
    s32 w0;
    s32 rows;
    s32 rows16;
    s32 rbit;
    s32 half;
    s32 wide;
    s32 h32;
    s32 w32;
    s32 h0;
    s32 cols;
    u32 c16;
    u8 *base;
    w0 = m->condition_state.decoder.picture.width;
    rows = (w0 + 15) / 16;
    rows16 = rows << 4;
    rbit = (s32)((u32)rows >> 27 & 1u);
    half = (rows16 + 31) / 32;
    wide = (((rbit + rows16) >> 1) + 31) / 32;
    h32 = half << 5;
    w32 = wide << 5;
    h0 = m->condition_state.decoder.picture.height;
    cols = (h0 + 15) / 16;
    h0 = cols << 4;
    rbit = h0;
    wide = rbit;
    c16 = wide;
    base = m->frame_buffers.output_rfb;

    m->output.luma_stride = (s16)h32;
    fzgx_value = &(m->output.chroma_stride);
    *fzgx_value = (s16)w32;
    m->output.planes[2] = base;
    m->output.planes[0] = m->output.planes[2] + (((((c16)) * ((h32)))));
    {
        s32 cbit = (s32)((u32)cols >> 27 & 1u);
        s32 csum = (cbit + (s32)c16) >> 1;
        m->output.planes[1] = m->output.planes[0] + (((csum) * (w32)));
    }
}
/* fzgx:end fn_12_12590 */

/* fzgx:begin fn_12_12624 */
/* --- rel/movie_module/fn_12_12624.c --- */

void fn_12_12624(void) {
    lbl_12_bss_6968[0][0][0] = fn_12_DC78;
    lbl_12_bss_6968[0][0][1] = fn_12_D55C;
    lbl_12_bss_6968[0][1][0] = fn_12_D948;
    lbl_12_bss_6968[0][1][1] = fn_12_D42C;
    lbl_12_bss_6968[1][0][0] = fn_12_DC78;
    lbl_12_bss_6968[1][0][1] = fn_12_D55C;
    lbl_12_bss_6968[1][1][0] = fn_12_D948;
    lbl_12_bss_6968[1][1][1] = fn_12_D948;
    lbl_12_bss_6948[0][0][0] = fn_12_1FADC;
    lbl_12_bss_6948[0][0][1] = fn_12_1F1AC;
    lbl_12_bss_6948[0][1][0] = fn_12_1F61C;
    lbl_12_bss_6948[0][1][1] = fn_12_1EF80;
    lbl_12_bss_6948[1][0][0] = fn_12_1FADC;
    lbl_12_bss_6948[1][0][1] = fn_12_1F1AC;
    lbl_12_bss_6948[1][1][0] = fn_12_1F61C;
    lbl_12_bss_6948[1][1][1] = fn_12_1F61C;
}
/* fzgx:end fn_12_12624 */
