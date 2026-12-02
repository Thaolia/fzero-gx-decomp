#ifndef REL_MAIN_REL_LOADFILE_H
#define REL_MAIN_REL_LOADFILE_H

#include "types.h"
#include "dol/avfile.h"
#include "dolphin/arq.h"
#include "layout_check.h"

/* Hand-owned: the file handle of main_rel's loader (load.c). Callers keep one LoadFile on their
 * stack and pass it to every function below; it holds a DVDFileInfo, so its size differs between
 * PowerPC (0x5C) and LP64. */

/* one slot of the load table (lbl_1_bss_384D8) */
typedef struct LoadEntry {
    u32 flags;
    s32 id;
    u32 addr; /* ARAM address of the slot, not a host pointer */
    u32 size;
} LoadEntry;

/* a file opened by fn_1_45730: from an ARAM archive slot (kind 1) or from the disc */
typedef struct LoadFile {
    s32 kind;
    AvFile file;
    LoadEntry entry;
} LoadFile;

CHECK_SIZE(LoadEntry, 0x10);
CHECK_OFFSET(LoadFile, file, 0x4);
CHECK_OFFSET(LoadFile, entry, 0x4C);
CHECK_SIZE(LoadFile, 0x5C);

s32 fn_1_45730(const char *path, LoadFile *result);
s32 fn_1_45850(LoadFile *file);
s32 fn_1_458A0(LoadFile *file, void *dest, u32 size, u32 offset);
s32 fn_1_45964(LoadFile *file, void *dest, u32 size, u32 offset, ARQCallback callback);
s32 fn_1_45B2C(LoadFile *file);
u32 fn_1_45B68(LoadFile *file);

#endif  // REL_MAIN_REL_LOADFILE_H
