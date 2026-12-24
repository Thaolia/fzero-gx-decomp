/* JP (GFZJ01) copy of dol/runtime/FILE_POS.c: _ftell is a function of its own at optimisation level 0. */
#include "types.h"

#include "msl/file.h"

extern int lbl_801A6DE0;

long _ftell(FILE *file) {
    int chars = 0;
    long position;
    u8 kind = file->mode.bits.file_kind;

    if (!(kind == 1 || kind == 2) || file->state.error != 0) {
        lbl_801A6DE0 = 0x28;
        return -1;
    }
    if (file->state.io_state == 0) {
        return file->position;
    }
    position = file->buffer_position + (file->buffer_ptr - file->buffer);
    if (file->state.io_state >= 3) {
        chars = file->state.io_state - 2;
        position -= chars;
    }
    return position;
}
