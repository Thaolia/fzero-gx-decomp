#include "types.h"
#include "mmu_addr.h"
#include "sofdec/mpv_context.h"

struct fn_12_7E58_a {
    f64 v[16];
    f64 w[32];
};

struct fn_12_7E58_b {
    u32 unk_0;
    u32 unk_4;
};

struct fn_12_7E58_c_u0 {
    uptr unk_0;
    uptr unk_4;
    uptr unk_8;
    s16 unk_C;
    s16 unk_E;
};

extern void fn_12_7E58(struct fn_12_7E58_a *arg0, struct fn_12_7E58_b *arg1, struct fn_12_7E58_c_u0 *arg2);
extern void fn_12_847C(MPVContext_u1 *obj, u8 *arg1, s32 *arg2, MPVPlaneSet *arg3, MPVMotionInfo *arg4);
extern void fn_12_80BC(f64 *output, MPVMacroblockSources *context, s32 mask);
extern void fn_12_8344(f64 *output, MPVMacroblockSources *context, s32 mask);
extern void fn_12_8878(s16 *source, f64 *output, MPVOutputBlocks *entries, const u8 *table);

/* fzgx:begin fn_12_7870 */
/* --- rel/movie_module/fn_12_7870.c --- */
struct fn_12_7870_Arg2 {
u32 unk_0;
s32 unk_4;
};
#pragma opt_propagation off
#pragma opt_lifetimes off
void fn_12_7870(uptr arg0, uptr arg1, struct fn_12_7870_Arg2 *arg2, MPVPlaneSet *arg3) {
u8 *entry;
s16 y;
s8 a;
s8 b;
s32 a8;
y = arg3->luma_stride;
arg1 <<= 1;
entry = (u8 *)arg1 + LAYOUT_OFFSETOF(MPVContext_u1, mb_position);
entry = (u8 *)arg0 + (uptr)entry;
a = (s8)entry[0];
b = (s8)entry[1];
a8 = a << 3;
arg2->unk_0 = (a8 * arg3->chroma_stride) + (b << 3);
arg2->unk_4 = (a << 4) * y + (b << 4);
}
/* fzgx:end fn_12_7870 */

/* fzgx:begin fn_12_78C0 */
#pragma opt_lifetimes reset
#pragma opt_propagation reset

/* --- rel/movie_module/fn_12_78C0.c --- */
/* --- rel/movie_module/fn_12_78C0.c --- */
void fn_12_78C0(MPVContext_u1 *movie, s32 frame) {
    s32 end;
    s32 current;
    void (*update)(MPVContext_u1 *);

    end = movie->macroblock_index;
    current = end - frame + 1;
    movie->cbp_mask = 0;
    update = movie->motion_skipped;
    while (current < end) {
        movie->macroblock_index = current;
        update(movie);
        current++;
    }
    movie->macroblock_index = end;
}
/* fzgx:end fn_12_78C0 */

/* fzgx:begin fn_12_7940 */
/* --- rel/movie_module/fn_12_7940.c --- */
typedef struct Sig_fn_12_7E58_MovieBlockOffsets {
    u32 luma;
    u32 chroma;
} Sig_fn_12_7E58_MovieBlockOffsets;
typedef struct Sig_fn_12_7E58_MovieFrameBuffer {
    u8 *luma_top;
    u8 *luma_bottom;
    u8 *chroma;
    s16 luma_stride;
    s16 chroma_stride;
} Sig_fn_12_7E58_MovieFrameBuffer;
#if !FZGX_RETAIL_LAYOUT
/* the frame-buffer view is an MPVPlaneSet (fn_12_7940 casts &frame_buffers.forward and steps by one) */
_Static_assert(sizeof(Sig_fn_12_7E58_MovieFrameBuffer) == sizeof(MPVPlaneSet), "view steps like a plane set");
_Static_assert(LAYOUT_OFFSETOF(Sig_fn_12_7E58_MovieFrameBuffer, luma_stride) == LAYOUT_OFFSETOF(MPVPlaneSet, chroma_stride),
               "first stride word");
_Static_assert(LAYOUT_OFFSETOF(Sig_fn_12_7E58_MovieFrameBuffer, chroma_stride) == LAYOUT_OFFSETOF(MPVPlaneSet, luma_stride),
               "second stride word");
_Static_assert(LAYOUT_OFFSETOF(struct fn_12_7E58_c_u0, unk_C) == LAYOUT_OFFSETOF(MPVPlaneSet, chroma_stride),
               "fn_12_7E58 reads the plane set as fn_12_7E58_c_u0");
#endif


/* Gathers an 8x8 block of 8-byte rows from the reference pointer (row pitch mc.stride). */
static inline u8 * read_block_read_pointer(MPVContext_u1 * owner) { return (u8 *)owner->mc.reference0; }
static inline void read_block(MPVContext_u1 *m, f64 *b) {
    u8 * s;
    s32 st = m->mc.stride;
    s = read_block_read_pointer(m);
    st &= ~7;

    b[0] = *(f64 *)s;
    s += st;
    b[1] = *(f64 *)s;
    s += st;
    b[2] = *(f64 *)s;
    s += st;
    b[3] = *(f64 *)s;
    s += st;
    b[4] = *(f64 *)s;
    s += st;
    b[5] = *(f64 *)s;
    s += st;
    b[6] = *(f64 *)s;
    b[7] = *(f64 *)(s + st);
}

/* Appends the block to m->dst and returns the advanced output pointer. */
static inline f64 *write_block(MPVContext_u1 *m, f64 *b) {
    f64 *d = m->mc.block_destination;

    d[0] = b[0];
    d[1] = b[1];
    d[2] = b[2];
    d[3] = b[3];
    d[4] = b[4];
    d[5] = b[5];
    d[6] = b[6];
    d[7] = b[7];
    return d + 8;
}

void fn_12_7940(MPVContext_u1 *m, s32 n) {
    s32 skip;
    f64 *blk;
    Sig_fn_12_7E58_MovieFrameBuffer *fb;
    Sig_fn_12_7E58_MovieFrameBuffer *fbout;
    s16 ystride;
    s16 cstride;
    f64 *out;
    Sig_fn_12_7E58_MovieBlockOffsets ofs;

    fb = (Sig_fn_12_7E58_MovieFrameBuffer *)&m->frame_buffers.forward;
    blk = (f64 *)m->field_CC0;
    fbout = fb + 1;
    out = (f64 *)m->frame_buffers.output_rfb;
    cstride = fb->chroma_stride;
    ystride = fb->luma_stride;
    m->frame_buffers.output_rfb = (u8 *)(out + n * 48 - 48);
    skip = (cstride - 1) * 8;
    while (--n != 0) {
        m->get_offsets(m, m->macroblock_index - n, (MPVBlockOffsets *)&ofs, (const MPVPlaneSet *)fb);
        m->mc.stride = ystride;
        m->mc.block_destination = out;
        m->mc.reference0 = fb->luma_top + ofs.luma;
        read_block(m, blk);
        m->mc.block_destination = write_block(m, blk);
        m->mc.reference0 = fb->luma_bottom + ofs.luma;
        read_block(m, blk + 8);
        {
            f64 *d = m->mc.block_destination;
            d[0] = blk[8];
            d[1] = blk[9];
            d[2] = blk[10];
            d[3] = blk[11];
            d[4] = blk[12];
            d[5] = blk[13];
            d[6] = blk[14];
            d[7] = blk[15];
            m->mc.stride = cstride;
            m->mc.block_destination = d + 8;
        }
        (void)ystride;
        m->mc.reference0 = fb->chroma + ofs.chroma;
        read_block(m, blk + 16);
        m->mc.block_destination = write_block(m, blk + 16);
        m->mc.reference0 += 8;
        read_block(m, blk + 24);
        m->mc.block_destination = write_block(m, blk + 24);
        m->mc.reference0 += skip;
        read_block(m, blk + 32);
        m->mc.block_destination = write_block(m, blk + 32);
        m->mc.reference0 += 8;
        read_block(m, blk + 40);
        out = write_block(m, blk + 40);
        blk = (f64 *)m->field_CC0;
        fn_12_7E58( (struct fn_12_7E58_a *)(f64 *)(blk), (struct fn_12_7E58_b *)(Sig_fn_12_7E58_MovieBlockOffsets *)(&ofs), (struct fn_12_7E58_c_u0 *)(Sig_fn_12_7E58_MovieFrameBuffer *)(fbout));
    }
}
/* fzgx:end fn_12_7940 */

/* fzgx:begin fn_12_7E58 */
/* --- rel/movie_module/fn_12_7E58.c --- */



static inline f64 fn_12_7E58_array_read(f64 *array, s32 index) { return array[index]; }
#pragma opt_dead_assignments off
#pragma opt_common_subs off
void fn_12_7E58(struct fn_12_7E58_a *arg0, struct fn_12_7E58_b *arg1, struct fn_12_7E58_c_u0 *arg2) { u32 st0;
    u32 st1;
    u8 *d0;
    u8 *q0;
    u8 *q1;
    f64 *w;
    f64 *p;
    f64 *s;

    st0 = arg2->unk_C & ~7;

    d0 = (u8 *)(arg2->unk_0 + arg1->unk_0);
    *(f64 *)d0 = fn_12_7E58_array_read(arg0->v, 0);
    d0 += st0;
    *(f64 *)d0 = fn_12_7E58_array_read(arg0->v, 1);
    d0 += st0;
    *(f64 *)d0 = fn_12_7E58_array_read(arg0->v, 2);
    d0 += st0;
    *(f64 *)d0 = fn_12_7E58_array_read(arg0->v, 3);
    d0 += st0;
    *(f64 *)d0 = fn_12_7E58_array_read(arg0->v, 4);
    d0 += st0;
    *(f64 *)d0 = fn_12_7E58_array_read(arg0->v, 5);
    d0 += st0;
    *(f64 *)d0 = fn_12_7E58_array_read(arg0->v, 6);
    d0 += st0;
    *(f64 *)d0 = fn_12_7E58_array_read(arg0->v, 7);

    d0 = (u8 *)(arg2->unk_4 + arg1->unk_0);
    *(f64 *)d0 = fn_12_7E58_array_read(arg0->v, 8);
    d0 += st0;
    *(f64 *)d0 = fn_12_7E58_array_read(arg0->v, 9);
    d0 += st0;
    *(f64 *)d0 = fn_12_7E58_array_read(arg0->v, 10);
    d0 += st0;
    *(f64 *)d0 = fn_12_7E58_array_read(arg0->v, 11);
    d0 += st0;
    *(f64 *)d0 = fn_12_7E58_array_read(arg0->v, 12);
    d0 += st0;
    *(f64 *)d0 = fn_12_7E58_array_read(arg0->v, 13);
    d0 += st0;
    *(f64 *)d0 = fn_12_7E58_array_read(arg0->v, 14);
    d0 += st0;
    *(f64 *)d0 = fn_12_7E58_array_read(arg0->v, 15);

    st1 = arg2->unk_E & ~7;

    q0 = (u8 *)(arg2->unk_8 + arg1->unk_4);
    q1 = q0 + 8;

    w = arg0->w;
    p = w + 3;
    s = w + 11;

    *(f64 *)q0 = fn_12_7E58_array_read(w, 0);
    *(f64 *)q1 = fn_12_7E58_array_read(w, 8);
    q0 += st1;
    q1 += st1;
    *(f64 *)q0 = fn_12_7E58_array_read(w, 1);
    *(f64 *)q1 = fn_12_7E58_array_read(w, 9);
    q0 += st1;
    q1 += st1;
    *(f64 *)q0 = fn_12_7E58_array_read(w, 2);
    q0 += st1;
    *(f64 *)q1 = fn_12_7E58_array_read(w, 10);
    q1 += st1;

    *(f64 *)q0 = fn_12_7E58_array_read(p, 0);
    *(f64 *)q1 = fn_12_7E58_array_read(s, 0);
    q0 += st1;
    q1 += st1;
    *(f64 *)q0 = fn_12_7E58_array_read(p, 1);
    *(f64 *)q1 = fn_12_7E58_array_read(s, 1);
    q0 += st1;
    q1 += st1;
    *(f64 *)q0 = fn_12_7E58_array_read(p, 2);
    *(f64 *)q1 = fn_12_7E58_array_read(s, 2);
    q0 += st1;
    q1 += st1;
    *(f64 *)q0 = fn_12_7E58_array_read(p, 3);
    *(f64 *)q1 = fn_12_7E58_array_read(s, 3);
    q0 += st1;
    q1 += st1;
    *(f64 *)q0 = fn_12_7E58_array_read(p, 4);
    *(f64 *)q1 = fn_12_7E58_array_read(s, 4);
    q0 += st1;
    q1 += st1;

    *(f64 *)q0 = fn_12_7E58_array_read(p, 13);
    *(f64 *)q1 = fn_12_7E58_array_read(s, 13);
    q0 += st1;
    q1 += st1;
    *(f64 *)q0 = fn_12_7E58_array_read(p, 14);
    *(f64 *)q1 = fn_12_7E58_array_read(s, 14);
    q0 += st1;
    q1 += st1;
    *(f64 *)q0 = fn_12_7E58_array_read(p, 15);
    *(f64 *)q1 = fn_12_7E58_array_read(s, 15);
    q0 += st1;
    q1 += st1;
    *(f64 *)q0 = fn_12_7E58_array_read(p, 16);
    *(f64 *)q1 = fn_12_7E58_array_read(s, 16);
    q0 += st1;
    q1 += st1;
    *(f64 *)q0 = fn_12_7E58_array_read(p, 17);
    *(f64 *)q1 = fn_12_7E58_array_read(s, 17);
    q0 += st1;
    q1 += st1;
    *(f64 *)q0 = fn_12_7E58_array_read(p, 18);
    *(f64 *)q1 = fn_12_7E58_array_read(s, 18);
    q0 += st1;
    q1 += st1;
    *(f64 *)q0 = fn_12_7E58_array_read(p, 19);
    *(f64 *)q1 = fn_12_7E58_array_read(s, 19);
    q0 += st1;
    q1 += st1;
    *(f64 *)q0 = fn_12_7E58_array_read(p, 20);
    *(f64 *)q1 = fn_12_7E58_array_read(s, 20);
}
/* fzgx:end fn_12_7E58 */

/* fzgx:begin fn_12_80BC */
#pragma opt_common_subs reset

#pragma opt_dead_assignments reset

/* --- rel/movie_module/fn_12_80BC.c --- */
/* --- rel/movie_module/fn_12_80BC.c --- */
/* --- rel/movie_module/fn_12_80BC.c --- */

void fn_12_80BC(f64 *output, MPVMacroblockSources *context, s32 mask) {
    u8 *data;
    u8 *ref;
    s16 *table;
    u8 *lookup;
    s32 count;
    s32 i;
    u8 last;

    table = context->residual;
    data = context->prediction0;
    ref = context->prediction1;
    lookup = (u8 *)context->field_00;
    count = 0;
    do {
        if (mask >= 0) {
            table += 0x40;
            for (i = 0; i < 8; i++) {
                data[0] = (data[0] + ref[0] + 1) >> 1;
                data[1] = (data[1] + ref[1] + 1) >> 1;
                data[2] = (data[2] + ref[2] + 1) >> 1;
                data[3] = (data[3] + ref[3] + 1) >> 1;
                data[4] = (data[4] + ref[4] + 1) >> 1;
                data[5] = (data[5] + ref[5] + 1) >> 1;
                data[6] = (data[6] + ref[6] + 1) >> 1;
                last = ref[7];
                data[7] = (data[7] + last + 1) >> 1;
                ref += 8;
                data += 8;
            }
        } else {
            for (i = 0; i < 8; i++) {
                data[0] = lookup[((data[0] + ref[0] + 1) >> 1) + table[0]];
                data[1] = lookup[((data[1] + ref[1] + 1) >> 1) + table[1]];
                data[2] = lookup[((data[2] + ref[2] + 1) >> 1) + table[2]];
                data[3] = lookup[((data[3] + ref[3] + 1) >> 1) + table[3]];
                data[4] = lookup[((data[4] + ref[4] + 1) >> 1) + table[4]];
                data[5] = lookup[((data[5] + ref[5] + 1) >> 1) + table[5]];
                data[6] = lookup[((data[6] + ref[6] + 1) >> 1) + table[6]];
                last = ref[7];
                data[7] = lookup[((data[7] + last + 1) >> 1) + table[7]];
                ref += 8;
                data += 8;
                table += 8;
            }
        }
        {
            s32 j;
            for (j = 0; j < 8; j++) {
                output[j] = ((f64 *)data)[j - 8];
            }
        }
        output += 8;
        mask <<= 1;
        count++;
    } while (count < 6);
}
/* fzgx:end fn_12_80BC */

/* fzgx:begin fn_12_8344 */
/* --- rel/movie_module/fn_12_8344.c --- */

void fn_12_8344(f64 *output, MPVMacroblockSources *context, s32 mask) {
    u8 *data;
    s16 *table;
    s32 i;
    u8 *lookup;
    s32 count;
    u8 *next;

    table = context->residual;
    data = context->prediction0;
    lookup = (u8 *)context->field_00;
    count = 0;
    do {
        if (mask >= 0) {
            table += 0x40;
        } else {
            for (i = 0; i < 8; i++) {
                data[0] = lookup[data[0] + table[0]];
                data[1] = lookup[data[1] + table[1]];
                data[2] = lookup[data[2] + table[2]];
                data[3] = lookup[data[3] + table[3]];
                data[4] = lookup[data[4] + table[4]];
                data[5] = lookup[data[5] + table[5]];
                data[6] = lookup[data[6] + table[6]];
                data[7] = lookup[data[7] + table[7]];
                data += 8;
                table += 8;
            }
            data -= 0x40;
        }
        next = data + 0x40;
        for (i = 0; i < 8; i++) {
            output[i] = ((f64 *)data)[i];
        }
        data = next;
        output += 8;
        mask <<= 1;
        count++;
    } while (count < 6);
}
/* fzgx:end fn_12_8344 */

/* fzgx:begin fn_12_847C */
/* --- rel/movie_module/fn_12_847C.c --- */
extern void (*lbl_12_bss_4E40[2][4])(void *);

void fn_12_847C(MPVContext_u1 *obj, u8 *arg1, s32 *arg2, MPVPlaneSet *arg3, MPVMotionInfo *arg4) {
    s32 ah;
    s32 al;
    s32 h;
    s32 w;
    s32 x;
    s32 y;
    MPVMCContext_u1 *d;
    void (*f)(void *);
    void (*g)(void *);
    s32 sel;
    s32 a;
    s32 b;
    uptr v;

    sel = obj->condition_state.decoder.mc_table;
    w = arg3->luma_stride;
    h = arg3->chroma_stride;
    obj->get_offsets(obj, obj->macroblock_index, (MPVBlockOffsets *)arg2, arg3);
    a = arg4->horizontal;
    b = arg4->vertical;
    ah = (a / 2) & 1;
    al = a & 1;
    x = ((((b / 2) >> 1) * h) + ((arg2[0]) + (((a / 2) >> 1))));
    y = (((b >> 1) * w) + ((arg2[1]) + ((a >> 1))));
    f = lbl_12_bss_4E40[sel][(((b / 2) & 1) << 1) + ah];
    g = lbl_12_bss_4E40[sel][((b & 1) << 1) + al];
    d = &obj->mc;
    d->reference_stride = h;
    d->destination = arg1;
    v = (uptr)arg3->planes[0] + x;
    d->reference0 = (const u8 *)v;
    d->reference1 = (const u8 *)((h + (ah & (sel != 0 ? -1 : 0))) + v);
    f(d);
    d->destination = arg1 + 0x40;
    v = (uptr)arg3->planes[1] + x;
    d->reference0 = (const u8 *)v;
    d->reference1 = (const u8 *)((h + (ah & (sel != 0 ? -1 : 0))) + v);
    f(d);
    d->reference_stride = w;
    d->destination = arg1 + 0x80;
    v = (uptr)arg3->planes[2] + y;
    d->reference0 = (const u8 *)v;
    d->reference1 = (const u8 *)((w + (al & (sel != 0 ? -1 : 0))) + v);
    g(d);
    d->destination = arg1 + 0xC0;
    d->reference0 = d->reference0 + 8;
    d->reference1 = d->reference1 + 8;
    g(d);
    d->destination = arg1 + 0x100;
    d->reference0 = d->reference0 + (w - 1) * 8;
    d->reference1 = d->reference1 + (w - 1) * 8;
    g(d);
    d->destination = arg1 + 0x140;
    d->reference0 = d->reference0 + 8;
    d->reference1 = d->reference1 + 8;
    g(d);
}
/* fzgx:end fn_12_847C */

/* fzgx:begin fn_12_86B8 */

void fn_12_86B8(MPVContext_u1 *arg0) {
    u8 *temp_r3;
    MPVBlockOffsets sp8;
    MPVPlaneSet *temp_r31;
    MPVMacroblockSources *temp_r30;
    void *lab_t2;
    void *lab_t2_;

    temp_r31 = &arg0->frame_buffers.forward;
    temp_r30 = &arg0->sources;
    lab_t2 = (void *)(&sp8);
    lab_t2_ = lab_t2;
    fn_12_847C(arg0, arg0->sources.prediction0, (s32 *)(void *)(lab_t2_), temp_r31, &arg0->forward_motion);
    lab_t2 = (void *)(&sp8);
    lab_t2_ = lab_t2;
    fn_12_847C(arg0, temp_r30->prediction1, (s32 *)(void *)(lab_t2_), temp_r31 + 1, &arg0->backward_motion);
    temp_r3 = arg0->frame_buffers.output_rfb;
    arg0->frame_buffers.output_rfb = temp_r3 + 0x180;
    fn_12_80BC( (f64 *)(temp_r3), temp_r30, arg0->cbp_mask);
}
/* fzgx:end fn_12_86B8 */

/* fzgx:begin fn_12_873C */
/* --- rel/movie_module/fn_12_873C.c --- */
#pragma opt_propagation off
void fn_12_873C(MPVContext_u1 *module) {
    MPVMacroblockSources *field110 = &module->sources;
    MPVBlockOffsets value;

    fn_12_847C(module, module->sources.prediction0, (s32 *)(void *)(&value), &module->frame_buffers.backward, &module->backward_motion);
    {
        u8 *old_value = module->frame_buffers.output_rfb;
        module->frame_buffers.output_rfb = old_value + 0x180;
        fn_12_8344( (f64 *)(old_value), field110, module->cbp_mask);
    }
}
/* fzgx:end fn_12_873C */

/* fzgx:begin fn_12_879C */
#pragma opt_propagation reset

/* --- rel/movie_module/fn_12_879C.c --- */
#pragma opt_propagation off
void fn_12_879C(MPVContext_u1 *module) {
    MPVMacroblockSources *field110 = &module->sources;
    MPVBlockOffsets value;

    fn_12_847C(module, module->sources.prediction0, (s32 *)(void *)(&value), &module->frame_buffers.forward, &module->forward_motion);
    {
        u8 *old_value = module->frame_buffers.output_rfb;
        module->frame_buffers.output_rfb = old_value + 0x180;
        fn_12_8344( (f64 *)(old_value), field110, module->cbp_mask);
    }
}
#pragma opt_propagation reset
/* fzgx:end fn_12_879C */

/* fzgx:begin fn_12_87FC */
/* --- rel/movie_module/fn_12_87FC.c --- */
#pragma opt_dead_assignments off
void fn_12_87FC(MPVContext_u1 *module) {
    MPVBlockOffsets local;
    MPVPlaneSet *field_234 = &module->frame_buffers.forward;
    MPVMacroblockSources *field_110 = &module->sources;
    void * lab_t2;
    lab_t2 = &local;
    fn_12_847C(module, module->sources.prediction0, (s32 *)(void *)(lab_t2), field_234, &module->forward_motion);
    {
        u8 *value = module->frame_buffers.output_rfb;
        module->frame_buffers.output_rfb = value + 0x180;
        fn_12_8344( (f64 *)(value), field_110, module->cbp_mask);
    }
    fn_12_7E58( (struct fn_12_7E58_a *)(void *)(field_110->prediction0), (struct fn_12_7E58_b *)(void *)(&local), (struct fn_12_7E58_c_u0 *)(void *)(field_234 + 1));
}
/* fzgx:end fn_12_87FC */

/* fzgx:begin fn_12_8878 */
#pragma opt_dead_assignments reset

/* --- rel/movie_module/fn_12_8878.c --- */
static inline void decode8(u8 *dst, const s16 *source, const u8 *table) {
    dst[0] = table[source[0]];
    dst[1] = table[source[1]];
    dst[2] = table[source[2]];
    dst[3] = table[source[3]];
    dst[4] = table[source[4]];
    dst[5] = table[source[5]];
    dst[6] = table[source[6]];
    dst[7] = table[source[7]];
}

void fn_12_8878(s16 *source, f64 *output, MPVOutputBlocks *entries, const u8 *table) {
    MPVOutputBlock *p;
    s32 groups;
    u8 *base;
    s32 stride;
    u8 *dst;
    s32 rows;
    s32 i;

    p = entries->blocks;
    for (groups = 6; groups > 0; groups--) {
        dst = p->destination;
        stride = p->stride;
        p++;
        base = dst;
        for (rows = 8; rows != 0; rows--) {
            decode8(dst, source, table);
            dst += stride;
            source += 8;
        }
        stride &= ~7;
        for (rows = 0; rows < 8; rows++) {
            *output++ = *(f64 *)base;
            base += stride;
        }
    }
}
/* fzgx:end fn_12_8878 */

/* fzgx:begin fn_12_89D4 */
/* --- rel/movie_module/fn_12_89D4.c --- */
void fn_12_89D4(MPVContext_u1 *context) {
    u8 *value = context->frame_buffers.output_rfb;

    context->frame_buffers.output_rfb = value + 0x180;
    fn_12_8878(context->transform.blocks[0].samples, (f64 *)value, &context->secondary_output_blocks, context->clip_base);
}
/* fzgx:end fn_12_89D4 */

/* fzgx:begin fn_12_8A10 */
/* --- rel/movie_module/fn_12_8A10.c --- */
void fn_12_8A10(MPVContext_u1 *context) {
    MPVOutputBlocks *blocks;
    MPVPlaneSet *planes;
    u8 *v2;
    s16 v3;
    MPVBlockOffsets loc_8;
    /* frame */
    blocks = &context->output_blocks;
    planes = &context->frame_buffers.backward;
    v2 = context->frame_buffers.output_rfb;
    context->frame_buffers.output_rfb = v2 + 384;
    context->get_offsets(context, context->macroblock_index, &loc_8, planes);
    v3 = planes->luma_stride;
    blocks->blocks[0].destination = planes->planes[0] + loc_8.chroma;
    blocks->blocks[1].destination = planes->planes[1] + loc_8.chroma;
    blocks->blocks[2].destination = planes->planes[2] + loc_8.luma;
    blocks->blocks[3].destination = blocks->blocks[2].destination + 8;
    blocks->blocks[4].destination = blocks->blocks[2].destination + (v3 << 3);
    blocks->blocks[5].destination = blocks->blocks[4].destination + 8;
    fn_12_8878(context->transform.blocks[0].samples, (f64 *)v2, blocks, context->clip_base);
}
/* fzgx:end fn_12_8A10 */
