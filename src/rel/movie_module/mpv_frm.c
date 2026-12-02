#include "types.h"
#include "sofdec/sj.h"
#include "sofdec/mpv_context.h"

/* --- rel/movie_module/fn_12_A7B0.c --- */
extern s32 fn_12_CAB4(void *movie);
extern s32 fn_12_A660(void *movie, s32 code);
extern int MPV_GoNextDelimSj(SJ *sj);
extern int MPV_MoveChunk(SJ *sj, int count, int size);

#pragma opt_propagation off
int fn_12_A7B0(void *movie, SJ *sj) {
    s32 tmp_fn_12_A660;
    void *movie_local = movie;
    u32 state;
    s32 lab_t1;

    if (fn_12_CAB4(movie_local)) {
        lab_t1 = 0xFF03020A;
        tmp_fn_12_A660 = fn_12_A660(0, lab_t1);
        return tmp_fn_12_A660;
    }

    state = 0xFF030305;
    for (;;) {
        int r = MPV_GoNextDelimSj(sj);

        if (r == 0) {
            break;
        }
        if (r & 0xcc) {
            state = 0;
            break;
        }
        if (MPV_MoveChunk(sj, 1, 4) != 4) {
            break;
        }
    }

    lab_t1 = state;
    tmp_fn_12_A660 = fn_12_A660(movie_local, lab_t1);
    return tmp_fn_12_A660;
}
#pragma opt_propagation reset

/* --- rel/movie_module/fn_12_A858.c --- */
extern int fn_12_AE70(MPVContext_u1 *context, SJ_u1 *stream);

extern int fn_12_20168(MPVContext_u1 *context, SJ_u1 *stream, MPVFrameBuffers *buffers);

extern void fn_12_12564(void);

extern void fn_12_52E8(void);

extern void fn_12_12590(MPVContext_u1 *context);

extern void fn_12_8B0C(MPVContext_u1 *context);

extern void fn_12_8AEC(MPVContext_u1 *context);

extern void fn_12_1258C(MPVContext_u1 *context);

extern void fn_12_33698(u32 saved[8]);

extern void fn_12_33664(u32 saved[8]);

#pragma peephole off
int fn_12_A858(MPVContext_u1 *context_arg, SJ_u1 *stream_arg, MPVFrameBuffers *buffers_arg) {
    u32 saved_gqr[8];
    int result;
    register MPVContext_u1 *context;
    int initial_decoded;
    int initial_skipped;
    register MPVFrameBuffers *buffers;
    register SJ_u1 *stream;

    stream = (SJ_u1 *)stream_arg;
    buffers = (MPVFrameBuffers *)buffers_arg;
    context = (MPVContext_u1 *)context_arg;
    if (fn_12_CAB4(context) != 0) {
        return fn_12_A660(0, 0xFF030209);
    }
    fn_12_33698(saved_gqr);
    fn_12_12564();
    fn_12_52E8();
    if (context->field_12d4 == 2) {
        return fn_12_20168(context, stream, buffers);
    }
    initial_decoded = context->error_info.field_0C;
    initial_skipped = context->error_info.field_10;
    context->frame_buffers = *buffers;
    fn_12_12590(context);
    fn_12_8B0C(context);
    fn_12_8AEC(context);

    result = fn_12_AE70(context, stream);
    fn_12_1258C(context);
    buffers->picture_info->attributes = context->condition_state.decoder.picture;
    buffers->decoded_dct_count = context->error_info.field_0C - initial_decoded;
    buffers->skipped_dct_count = context->error_info.field_10 - initial_skipped;
    fn_12_33664(saved_gqr);
    return result;
}
#pragma peephole reset

/* --- rel/movie_module/fn_12_A9C0.c --- */
/* --- rel/movie_module/fn_12_A9C0.c --- */
// fn_12_A9C0: empty in retail (single blr).
void fn_12_A9C0(void) {
}
