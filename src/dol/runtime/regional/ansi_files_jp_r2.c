/* JP (GFZJ01) copy of dol/runtime/ansi_files.c (__find_unopened_file): the JP runtime is built at optimisation level 0. */
#include "types.h"

#include "msl/file.h"

typedef FILE AnsiFile;

extern AnsiFile __files[4];
extern void *fn_8007A1C0(u32);
extern void *memset(void *, int, u32);

AnsiFile *fn_8007B2A8(void) {
    AnsiFile *file;
    AnsiFile *last;

    file = __files[2].next_file;
    while (file != 0) {
        if (!(file->mode.bits.file_kind != 0)) {
            return file;
        } else {
            last = file;
            file = file->next_file;
        }
    }
    file = fn_8007A1C0(sizeof(AnsiFile));
    if (file != 0) {
        memset(file, 0, sizeof(AnsiFile));
        file->is_dynamically_allocated = 1;
        last->next_file = file;
        return file;
    }
    return 0;
}
