/* JP (GFZJ01) copy of dol/runtime/direct_io.c (fread): the JP runtime is built at optimisation level 0. */
#include "types.h"

#include "msl/file.h"

int fseek(FILE *file, u32 offset, int origin);
int fwide(FILE *file, int mode);
void __prep_buffer(FILE *file);
void *memcpy(void *destination, const void *source, unsigned long size);
extern void __begin_critical_region(int);
extern void __end_critical_region(int);
extern s32 fn_8007B028(void);
extern s32 fn_8007EC80(FILE *, unsigned int *, s32);

int fn_8007F13C(void *dst, unsigned long size, unsigned long count, FILE *file);

int fn_8007F13C(void *dst, unsigned long size, unsigned long count, FILE *file) {
    int flag;
    unsigned char *cursor;
    unsigned long total;
    unsigned long red;
    unsigned long savedbase;
    unsigned long savedsize;
    unsigned int chunk;
    int r;

    if (fwide(file, 0) == 0) {
        fwide(file, -1);
    }

    total = size * count;
    if (total == 0 || file->state.error != 0 || file->mode.bits.file_kind == 0) {
        return 0;
    }

    flag = !file->mode.bits.binary_io || file->mode.bits.buffer_mode == 2;

    if (file->state.io_state == 0 && (file->mode.bits.io_mode & 1) != 0) {
        file->state.io_state = 2;
        file->buffer_length = 0;
    }

    if (file->state.io_state < 2) {
        file->state.error = 1;
        file->buffer_length = 0;
        return 0;
    }

    if ((file->mode.bits.buffer_mode & 1) != 0 && fn_8007B028() != 0) {
        file->state.error = 1;
        file->buffer_length = 0;
        return 0;
    }

    cursor = (unsigned char *)dst;
    red = 0;

    if (total != 0 && file->state.io_state >= 3) {
        do {
            if (fwide(file, 0) == 1) {
                red += 2;
                total -= 2;
                *(unsigned short *)cursor = file->ungetc_wide_buffer[file->state.io_state - 3];
                cursor += 2;
            } else {
                red += 1;
                total -= 1;
                *cursor = file->ungetc_buffer[file->state.io_state - 3];
                cursor += 1;
            }
            file->state.io_state = file->state.io_state - 1;
        } while (total != 0 && file->state.io_state >= 3);

        if (file->state.io_state == 2) {
            file->buffer_length = file->saved_buffer_length;
        }
    }

    if (total != 0 && (file->buffer_length != 0 || flag != 0)) {
        do {
            if (file->buffer_length == 0) {
                r = fn_8007EC80(file, 0, 0);
                if (r != 0) {
                    if (r == 1) {
                        file->state.error = 1;
                        file->buffer_length = 0;
                    } else {
                        file->state.io_state = 0;
                        file->state.eof = 1;
                        file->buffer_length = 0;
                    }
                    total = 0;
                    break;
                }
            }
            chunk = file->buffer_length;
            if (chunk > total) {
                chunk = total;
            }
            memcpy(cursor, file->buffer_ptr, chunk);
            cursor += chunk;
            red += chunk;
            total -= chunk;
            file->buffer_ptr += chunk;
            file->buffer_length -= chunk;
        } while (total != 0 && flag != 0);
    }

    if (total != 0 && flag == 0) {
        savedbase = (uptr)file->buffer;
        savedsize = file->buffer_size;
        file->buffer = (u8 *)cursor;
        file->buffer_size = total;
        r = fn_8007EC80(file, &chunk, 1);
        if (r != 0) {
            if (r == 1) {
                file->state.error = 1;
                file->buffer_length = 0;
            } else {
                file->state.io_state = 0;
                file->state.eof = 1;
                file->buffer_length = 0;
            }
        }
        red += chunk;
        file->buffer = (u8 *)savedbase;
        file->buffer_size = savedsize;
        __prep_buffer(file);
        file->buffer_length = 0;
    }

    return red / size;
}

int fn_8007F48C(void *dst, unsigned long size, unsigned long count, FILE *file) {
    int result;

    __begin_critical_region(2);
    result = fn_8007F13C(dst, size, count, file);
    __end_critical_region(2);
    return result;
}
