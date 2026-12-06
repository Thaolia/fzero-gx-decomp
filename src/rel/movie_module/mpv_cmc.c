#include "types.h"
#include "sofdec/mpv_context.h"

void fn_12_2013C(MPVMCContext_u1 *context);

/* fzgx:begin fn_12_8AEC */
/* --- rel/movie_module/fn_12_8AEC.c --- */
void fn_12_8AEC(MPVContext_u1 *context) {
    s32 value = 4;

    if (context->condition_state.decoder.field_1A4 == 0) {
        value = -1;
    }
    context->secondary_output_blocks.count = value;
    context->output_blocks.count = value;
}
/* fzgx:end fn_12_8AEC */

/* fzgx:begin fn_12_8B0C */
/* --- rel/movie_module/fn_12_8B0C.c --- */
void fn_12_8B0C(MPVContext_u1 *context) {
    s32 value = 4;
    MPVOutputBlock *blocks = context->output_blocks.blocks;
    s16 sample;

    if (context->condition_state.decoder.field_1A4 == 0) {
        value = -1;
    }
    context->output_blocks.count = value;
    sample = context->frame_buffers.backward.chroma_stride;
    blocks[0].stride = sample;
    blocks[1].stride = sample;
    sample = context->frame_buffers.backward.luma_stride;
    blocks[2].stride = sample;
    blocks[3].stride = sample;
    blocks[4].stride = sample;
    blocks[5].stride = sample;
}
/* fzgx:end fn_12_8B0C */
