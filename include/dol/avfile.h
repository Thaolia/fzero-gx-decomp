#ifndef DOL_AVFILE_H
#define DOL_AVFILE_H

#include "types.h"
#include "dolphin/dvd.h"
#include "layout_check.h"

/* A file handle of the av file layer (dol/av/avfile.c). Callers own it; kind 1 is not a DVD file
 * (the wrappers skip the DVD calls for it). */
typedef struct AvFile {
    u32 kind;
    DVDFileInfo info;
    u8 unk_40[8];
} AvFile;
CHECK_OFFSET(AvFile, info, 0x4);
CHECK_SIZE(AvFile, 0x48);

/* The DVD file avdisp loads models through (lbl_8019E210); retail reserves 0x40 bytes for it. */
typedef struct AvDispModelFile {
    DVDFileInfo info;
    u8 unk_3C[4];
} AvDispModelFile;
CHECK_SIZE(AvDispModelFile, 0x40);

#endif
