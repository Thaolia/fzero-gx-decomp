#include "types.h"
#include <types.h>


/* --- dol/fn_8008580C.c --- */
/* --- dol/fn_8008580C.c --- */
/* --- dol/fn_8008580C.c --- */
// fn_8008580C: returns a constant.

/* --- dol/fn_80085814.c --- */
extern u32 OSGetConsoleType(void *arg);
extern s32 InitializeUART(u32 arg);
extern s32 WriteUARTN(void *arg0, u32 arg1);
extern void fn_8008DC10(void *arg0, void *arg1, u32 *arg2, void *arg3);


/* --- dol/wchar_io.c --- */
typedef unsigned long fpos_t;

typedef unsigned short wchar_t;

enum __file_kinds {
    __closed_file,
    __disk_file,
    __console_file,
    __unavailable_file,
};

enum __file_orientation {
    UNORIENTED,
    CHAR_ORIENTED,
    WIDE_ORIENTED,
};

#include "msl/file.h"

int fwide(FILE *file, int mode);

int fwide(FILE *file, int mode) {
    if (file == 0 || file->mode.bits.file_kind == __closed_file) {
        return 0;
    }
    switch (file->mode.bits.file_orientation) {
    case UNORIENTED:
        if (mode > 0) {
            file->mode.bits.file_orientation = WIDE_ORIENTED;
        } else if (mode < 0) {
            file->mode.bits.file_orientation = CHAR_ORIENTED;
        }
        return mode;
    case WIDE_ORIENTED:
        return 1;
    case CHAR_ORIENTED:
        return -1;
    }
}
