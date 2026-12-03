#ifndef REL_MAIN_REL_OBJPUT_FILE_H
#define REL_MAIN_REL_OBJPUT_FILE_H

#include "fzgx_layout.h"

/* Hand-owned: lbl_1_bss_6C7DC, the file handle objput.c's fn_1_565E8 hands to the avload callbacks
 * (fn_1_45730 and the other LoadFile functions write it as a LoadFile). Retail reserves 100 bytes for
 * the 0x5C-byte LoadFile; LoadFile holds a DVDFileInfo and is 0x80 bytes where pointers are 8 bytes,
 * so a 100-byte slot let every open overwrite the next object (port request M-101). */
#if FZGX_RETAIL_LAYOUT
#define OBJPUT_FILE_SIZE 100
#define OBJPUT_FILE_ALIGN
#else
#include "rel/main_rel/loadfile.h"
#define OBJPUT_FILE_SIZE sizeof(LoadFile)
#define OBJPUT_FILE_ALIGN __attribute__((aligned(8)))
#endif

#endif  // REL_MAIN_REL_OBJPUT_FILE_H
