#ifndef MSL_FILE_H
#define MSL_FILE_H

#include "types.h"
#include "layout_check.h"

/* MSL C stdio FILE, the one definition every dol translation unit shares. Retail's layout is the
 * 32-bit one (0x50 bytes); size fields are size_t and the buffer/callback members are real
 * pointers, so wider targets get a consistent (larger) object instead of a truncated one. */
typedef u32 file_handle;
typedef u32 file_position;

typedef struct FileMode {
    u32 open_mode : 2;
    u32 io_mode : 3;
    u32 buffer_mode : 2;
    u32 file_kind : 3;
    u32 file_orientation : 2;
    u32 binary_io : 1;
} FileMode;

/* `bits` is first so a braced initialiser fills the bit-fields. */
typedef union FileModeWord {
    FileMode bits;
    u32 value;
    u16 half[2];
} FileModeWord;

typedef struct FileState {
    u32 io_state : 3;
    u32 free_buffer : 1;
    u8 eof;
    u8 error;
} FileState;

typedef void (*IdleProc)(void);
typedef int (*PositionProc)(file_handle handle, file_position *position, int mode, IdleProc idle);
typedef int (*IOProc)(file_handle handle, u8 *buffer, size_t *count, IdleProc idle);
typedef int (*CloseProc)(file_handle handle);

typedef struct FILE {
    file_handle handle;
    FileModeWord mode;
    FileState state;
    u8 is_dynamically_allocated;
    u8 char_buffer;
    u8 char_buffer_overflow;
    u8 ungetc_buffer[2];
    u16 ungetc_wide_buffer[2];
    u32 position;
    u8 *buffer;
    size_t buffer_size;
    u8 *buffer_ptr;
    size_t buffer_length;
    size_t buffer_alignment;
    size_t saved_buffer_length;
    u32 buffer_position;
    PositionProc position_proc;
    IOProc read_proc;
    IOProc write_proc;
    CloseProc close_proc;
    IdleProc idle_proc;
    struct FILE *next_file;
} FILE;

CHECK_SIZE(FILE, 0x50);
CHECK_OFFSET(FILE, buffer, 0x1C);
CHECK_OFFSET(FILE, buffer_length, 0x28);
CHECK_OFFSET(FILE, position_proc, 0x38);
CHECK_OFFSET(FILE, next_file, 0x4C);

#endif
