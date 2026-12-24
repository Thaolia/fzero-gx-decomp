/* JP (GFZJ01) copy of dol/runtime/file_io.c: the JP runtime is built at optimisation level 0; only the functions of this address run. */
#include "types.h"

#include "msl/file.h"

enum { __must_exist, __create_if_necessary, __create_or_truncate };
enum { __read = 1, __write = 2, __read_write = 3, __append = 4 };
enum { __disk_file = 1 };
enum { __unoriented = 0 };

int fn_8007F508(const char *mode, FileMode *modes) {
    int ch;
    unsigned char open_mode;
    int io_mode;
    const char *p;

    modes->file_kind = __disk_file;
    modes->file_orientation = __unoriented;
    modes->binary_io = 0;

    p = mode;
    ch = *p++;
    switch (ch) {
    case 'r':
        open_mode = __must_exist;
        break;
    case 'w':
        open_mode = __create_or_truncate;
        break;
    case 'a':
        open_mode = __create_if_necessary;
        break;
    default:
        return 0;
    }
    modes->open_mode = open_mode;

    switch (*p++) {
    case 'b':
        modes->binary_io = 1;
        if (*p == '+') {
            ch = (ch << 8) | '+';
        }
        break;
    case '+':
        ch = (ch << 8) | '+';
        if (*p == 'b') {
            modes->binary_io = 1;
        }
        break;
    }

    switch (ch) {
    case 'r':
        io_mode = __read;
        break;
    case 'w':
        io_mode = __write;
        break;
    case 'a':
        io_mode = __write | __append;
        break;
    case ('r' << 8) | '+':
        io_mode = __read_write;
        break;
    case ('w' << 8) | '+':
        io_mode = __read_write;
        break;
    case ('a' << 8) | '+':
        io_mode = __read_write | __append;
        break;
    }
    modes->io_mode = io_mode;

    return 1;
}
