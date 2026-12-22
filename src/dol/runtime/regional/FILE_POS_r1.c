/* PAL (GFZP01) sub-range fragment of dol/runtime/FILE_POS.c: the USA source without the functions PAL compiles differently or that need a device (_fseek, ftell). USA does not build this file. */
#include "types.h"

/* --- dol/fseek.c --- */
/* --- dol/fclose.c --- */
#include "msl/file.h"

extern int __flush_buffer(FILE *file, size_t *bytes_flushed);
extern void __begin_critical_region(int region);
extern void __end_critical_region(int region);
extern int lbl_801A6DE0;

static inline long _ftell(FILE *file) {
    long position;
    u8 io_state;

    if ((file->mode.bits.file_kind != 1 && file->mode.bits.file_kind != 2) || file->state.error != 0) {
        lbl_801A6DE0 = 0x28;
        return -1;
    }
    io_state = file->state.io_state;
    if (io_state == 0) {
        return file->position;
    }
    position = file->buffer_position + (file->buffer_ptr - file->buffer);
    if (io_state >= 3) {
        position -= io_state - 2;
    }
    return position;
}

long ftell(FILE *file);

int _fseek(FILE *file, u32 offset, int file_mode);

int fseek(FILE *file, long offset, int file_mode) {
    int retval;

    __begin_critical_region(2);
    retval = _fseek(file, offset, file_mode);
    __end_critical_region(2);
    return retval;
}
