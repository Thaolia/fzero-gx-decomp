#include "types.h"

/* --- dol/fseek.c --- */
/* --- dol/fclose.c --- */
#include "msl/file.h"

extern int __flush_buffer(FILE *file, size_t *bytes_flushed);
extern void __begin_critical_region(int region);
extern void __end_critical_region(int region);
extern int lbl_801A6DE0;

#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
/* PAL's MSL adds one to the file position per '\n' among the buffered bytes of a text (not binary) stream */
static inline long pal_text_newlines(FILE *file, u32 count) {
    long extra = 0;
    const u8 *p;

    if (file->mode.bits.binary_io) {
        return 0;
    }
    for (p = file->buffer; count != 0; count--, p++) {
        if (*p == '\n') {
            extra++;
        }
    }
    return extra;
}
#endif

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
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
    position += pal_text_newlines(file, (u32)(file->buffer_ptr - file->buffer) - (io_state >= 3 ? io_state - 2 : 0));
#endif
    return position;
}

long ftell(FILE *file) {
    long retval;

    __begin_critical_region(2);
    retval = _ftell(file);
    __end_critical_region(2);
    return retval;
}

int _fseek(FILE *file, u32 offset, int file_mode) {
    file_position position;

    position = offset;
    if (file->mode.bits.file_kind != 1 || file->state.error != 0) {
        lbl_801A6DE0 = 0x28;
        return -1;
    }
    if (file->state.io_state == 1) {
        if (__flush_buffer(file, 0) != 0) {
            file->state.error = 1;
            file->buffer_length = 0;
            lbl_801A6DE0 = 0x28;
            return -1;
        }
    }
    if (file_mode == 1) {
        file_mode = 0;
        position += _ftell(file);
    }
    if (file_mode != 2 && file->mode.bits.io_mode != 3 &&
        (file->state.io_state == 2 || file->state.io_state == 3)) {
        if (position >= file->position || position < file->buffer_position) {
            file->state.io_state = 0;
        } else {
            file->buffer_ptr = file->buffer + (position - file->buffer_position);
            file->buffer_length = file->position - position;
            file->state.io_state = 2;
        }
    } else {
        file->state.io_state = 0;
    }
    if (file->state.io_state == 0) {
        if (file->position_proc != 0) {
            if (file->position_proc(file->handle, &position, file_mode, file->idle_proc) != 0) {
                file->state.error = 1;
                file->buffer_length = 0;
                lbl_801A6DE0 = 0x28;
                return -1;
            }
        }
        file->state.eof = 0;
        file->position = position;
        file->buffer_length = 0;
    }
    return 0;
}

int fseek(FILE *file, long offset, int file_mode) {
    int retval;

    __begin_critical_region(2);
    retval = _fseek(file, offset, file_mode);
    __end_critical_region(2);
    return retval;
}
