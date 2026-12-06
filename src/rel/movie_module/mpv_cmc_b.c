#include "types.h"
#include "sofdec/mpv_context.h"

void fn_12_2013C(MPVMCContext_u1 *context);


/* fzgx:begin fn_12_8B4C */
void fn_12_E0C8(MPVMCFunction functions[4]);


void fn_12_8B4C(MPVContext_u1 *object) {
    u8 *destination;
    MPVOutputBlocks *output_blocks;
    MPVOutputBlock *blocks;
    s32 count;
    s32 i;
    fn_12_E0C8(object->mc.functions08);
    fn_12_2013C(&object->mc);
    output_blocks = &object->secondary_output_blocks;
    blocks = output_blocks->blocks;
    destination = object->field_CC0;
    if (object->condition_state.conditions[5] == 0) {
        count = -1;
    } else {
        count = 4;
    }
    output_blocks->count = count;
    for (i = 0; i < 6; i++) {
        blocks[i].destination = destination;
    }
    for (i = 0; i < 6; i++) {
        blocks[i].stride = 8;
    }
}
/* fzgx:end fn_12_8B4C */
