#ifndef REL_MAIN_REL_ARCHIVE_STATE_H
#define REL_MAIN_REL_ARCHIVE_STATE_H

#include "types.h"
#include "rel/main_rel/archive.h"

/* Hand-owned: archive.c's archive table, .bss 0x897A0-0x8B2E0 (lbl_1_bss_897A0, 897A4, 897A8,
 * 897AC). fn_1_12A8A4, fn_1_12A9BC and fn_1_12AB38 read the run through one view of
 * &lbl_1_bss_897A0. Under MWCC the retail objects keep their definitions
 * (data/lbl_1_bss_897A8.c). Elsewhere the run is one ArchiveState, so those views reach the
 * table instead of whatever the linker places after a 4-byte object: every retail name, and
 * the byte views archive.c's per-function copies take of them, name its members. An entry
 * ends with the heap block of the archive it holds, a pointer, so its stride and the position
 * of the table are ARCHIVE_ENTRY_SIZE and ARCHIVE_TABLE_PAD on every target (retail: 0x6C, 4);
 * the checks are in data/lbl_1_bss_897A8.c.
 *
 * Members are named by their retail offset from lbl_1_bss_897A0. */
/* The ARCHandle fn_8006A3DC fills holds pointers: 0x1C bytes at retail offset 0x4C, 0x30 bytes
 * (src/dol/arc.c, 8-aligned) elsewhere, so the heap block that follows it moves too. */
#include "fzgx_layout.h"
#if FZGX_RETAIL_LAYOUT
#define ARCHIVE_FILE_OFF 0x4C
#define ARCHIVE_FILE_SIZE 0x1C
#else
#define ARCHIVE_FILE_OFF 0x50
#define ARCHIVE_FILE_SIZE 0x30
#endif
#define ARCHIVE_DATA_OFF (ARCHIVE_FILE_OFF + ARCHIVE_FILE_SIZE)

typedef struct ArchiveEntry {
    s32 state;        /* 1 while the slot is in use */
    u8 pad_4[ARCHIVE_FILE_OFF - 4];
    u8 file[ARCHIVE_FILE_SIZE]; /* what fn_8006A3DC fills, at retail offset 0x4C */
    uptr data;        /* heap block holding the archive, at retail offset 0x68 */
} ArchiveEntry;

typedef struct ArchiveTable {
    union {
        ArchiveEntry entries[64];
        uptr unk_0;   /* the table as an array of pointer-sized words (retail: u32), what fn_1_12A290 indexes */
    };
    u8 tail[0x34];    /* the 0x20-byte header read from disc sits at +0x14 */
} ArchiveTable;

#ifdef __MWERKS__
#define ARCHIVE_ENTRY_SIZE 0x6c
#define ARCHIVE_TABLE_PAD 4
#else
#define ARCHIVE_ENTRY_SIZE ((int)sizeof(ArchiveEntry))
#define ARCHIVE_TABLE_PAD 8
#endif

typedef struct ArchiveState {
    u32 unk_0;              /* lbl_1_bss_897A0: entry the files are read from */
    s32 unk_4;              /* lbl_1_bss_897A4: nonzero once an archive is loaded */
    s32 unk_8;              /* lbl_1_bss_897A8 */
    ArchiveTable unk_C;     /* lbl_1_bss_897AC: 0x40 entries, then the header */
} ArchiveState;

#ifndef __MWERKS__
extern ArchiveState archive_state;
#define lbl_1_bss_897A0 (archive_state.unk_0)
#define lbl_1_bss_897A4 (archive_state.unk_4)
#define lbl_1_bss_897A8 (archive_state.unk_8)
#define lbl_1_bss_897AC (archive_state.unk_C)
#define lbl_1_bss_897A0__fzgx_owner ((u8 *)&archive_state.unk_0)
#define lbl_1_bss_897A4__fzgx_owner ((u8 *)&archive_state.unk_4)
#define lbl_1_bss_897A8__fzgx_owner ((u8 *)&archive_state.unk_8)
#define lbl_1_bss_897AC__fzgx_owner ((u8 *)&archive_state.unk_C)
#define lbl_1_bss_897AC_TAIL (archive_state.unk_C.tail)
#endif

#endif  // REL_MAIN_REL_ARCHIVE_STATE_H
