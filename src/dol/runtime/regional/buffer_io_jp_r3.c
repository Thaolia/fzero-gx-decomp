/* JP (GFZJ01) copy of dol/runtime/buffer_io.c: the JP runtime is built at optimisation level 0; only the functions of this address run. */
#include "types.h"

#include "msl/file.h"

extern int fflush(FILE *file);
extern void *fn_8007A1C0(unsigned long size);
extern void fn_8007A150(void *allocation);

void __begin_critical_region(int region);
void __end_critical_region(int region);
void __prep_buffer(FILE *buffer);
void __convert_to_newlines(u8 *buffer, size_t *length);
void __convert_from_newlines(u8 *buffer, size_t *length);

int setvbuf(FILE *file, char *buffer, int mode, size_t size) {
    int io_mode;
#ifdef __MWERKS__
    io_mode = (file->mode.half[0] >> 6) & 7;
#else
    /* half[0] is the high half of the big-endian mode word on retail (bits 7-9 from the MSB: file_kind); the host's is the low one */
    io_mode = file->mode.bits.file_kind;
#endif
    if (mode == 0) {
        fflush(file);
    }
    if (file->state.io_state != 0 || io_mode == 0) {
        return -1;
    }
    if (mode != 0 && mode != 1 && mode != 2) {
        return -1;
    }
    if (file->buffer != 0 && file->state.free_buffer) {
        fn_8007A150(file->buffer);
    }
    __begin_critical_region(2);
    file->mode.bits.buffer_mode = mode;
    file->state.free_buffer = 0;
    file->buffer = (u8 *)&file->char_buffer;
    file->buffer_ptr = (u8 *)&file->char_buffer;
    file->buffer_size = 1;
    file->buffer_length = 0;
    file->buffer_alignment = 0;
    if (mode == 0 || size < 1) {
        *file->buffer_ptr = 0;
        __end_critical_region(2);
        return 0;
    }
    if (buffer == 0) {
        if ((buffer = fn_8007A1C0(size)) == 0) {
            __end_critical_region(2);
            return -1;
        }
        file->state.free_buffer = 1;
    }
    file->buffer = (u8 *)buffer;
    file->buffer_ptr = file->buffer;
    file->buffer_size = size;
    file->buffer_alignment = 0;
    __end_critical_region(2);
    return 0;
}

int __flush_buffer(FILE *file, size_t *bytes_flushed) {
    size_t buffer_len;
    int io_result;

    buffer_len = file->buffer_ptr - file->buffer;
    if (buffer_len != 0) {
        file->buffer_length = buffer_len;
        if (!file->mode.bits.binary_io) {
            __convert_from_newlines(file->buffer, &file->buffer_length);
        }
        io_result = file->write_proc(file->handle, file->buffer, &file->buffer_length, file->idle_proc);
        if (bytes_flushed != 0) {
            *bytes_flushed = file->buffer_length;
        }
        if (io_result != 0) {
            return io_result;
        }
        file->position += file->buffer_length;
    }
    __prep_buffer(file);
    return 0;
}

s32 fn_8007EC80(FILE *file, u32 *bytes_loaded, s32 alignment) {
    s32 result;

    __prep_buffer(file);
    if (alignment == 1) {
        file->buffer_length = file->buffer_size;
    }
    result = file->read_proc(file->handle, file->buffer, &file->buffer_length, file->idle_proc);
    if (result == 2) {
        file->buffer_length = 0;
    }
    if (bytes_loaded != 0) {
        *bytes_loaded = file->buffer_length;
    }
    if (result != 0) {
        return result;
    }
    file->position += file->buffer_length;
    if (!file->mode.bits.binary_io) {
        __convert_to_newlines(file->buffer, &file->buffer_length);
    }
    return 0;
}
