/* JP (GFZJ01) copy of dol/runtime/ansi_files.c: the JP runtime is built at optimisation level 0; only the functions of this address run. */
#include "types.h"
#include "msl/file_callbacks.h"

#include "msl/file.h"

typedef FILE AnsiFile;

extern u8 lbl_801A35B8[256];
extern u8 lbl_801A34B8[256];
extern u8 lbl_801A33B8[256];

/* The retail table contains the three console streams and a zeroed spare. */
extern AnsiFile __files[4];

extern void __begin_critical_region(s32);
extern void __end_critical_region(s32);
extern void fclose(AnsiFile *);
extern s32 fflush(AnsiFile *);
extern void *fn_8007A1C0(u32);
extern void fn_8007A150(void *);
extern void *memset(void *, int, u32);
extern int setvbuf(AnsiFile *, char *, int, size_t);

s32 fn_8007B028(void);
s32 fn_8007B0B4(void);
void __close_all(void);
void fn_8007B1CC(AnsiFile *file, FileMode mode, char *buf, u32 size);
AnsiFile *fn_8007B2A8(void);

AnsiFile *fn_8007B2A8(void);

void fn_8007B1CC(AnsiFile *file, FileMode mode, char *buf, u32 size);

void __close_all(void);

s32 fn_8007B0B4(void);

s32 fn_8007B028(void);

s32 fn_8007B028(void) {
    s32 result;
    AnsiFile *file;

    file = __files;
    result = 0;
    while (file != 0) {
        if (file->mode.bits.file_kind != 0 && (file->mode.bits.buffer_mode & 1) && file->state.io_state == 1) {
            if (fflush(file) != 0) {
                result = -1;
            }
        }
        file = file->next_file;
    }
    return result;
}

s32 fn_8007B0B4(void) {
    s32 result;
    AnsiFile *file;

    result = 0;
    file = __files;
    while (file != 0) {
        if (file->mode.bits.file_kind != 0) {
            if (fflush(file) != 0) {
                result = -1;
            }
        }
        file = file->next_file;
    }
    return result;
}

void __close_all(void) {
    AnsiFile *file;

    file = __files;
    __begin_critical_region(2);
    while (file != 0) {
        if (file->mode.bits.file_kind != 0) {
            fclose(file);
        }
        {
            AnsiFile *current;

            current = file;
            file = file->next_file;
            if (current->is_dynamically_allocated != 0) {
                fn_8007A150(current);
            } else {
                current->mode.bits.file_kind = 3;
                if (file != 0 && file->is_dynamically_allocated != 0) {
                    current->next_file = 0;
                }
            }
        }
    }
    __end_critical_region(2);
}

void fn_8007B1CC(AnsiFile *file, FileMode mode, char *buf, u32 size) {
    file->handle = 0;
    file->mode.bits = mode;
    file->state.io_state = 0;
    file->state.free_buffer = 0;
    file->state.eof = 0;
    file->state.error = 0;
    file->position = 0;
    if (size != 0) {
        setvbuf(file, buf, 2, size);
    } else {
        setvbuf(file, 0, 0, 0);
    }
    file->buffer_ptr = file->buffer;
    file->buffer_length = 0;
    if (file->mode.bits.file_kind == 1) {
        file->position_proc = fn_8008D7CC;
        file->read_proc = fn_8008DB5C;
        file->write_proc = fn_8008DAA8;
        file->close_proc = fn_8008D8A8;
    }
    file->idle_proc = 0;
}
