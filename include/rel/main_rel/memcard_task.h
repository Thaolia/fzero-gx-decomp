#ifndef REL_MAIN_REL_MEMCARD_TASK_H
#define REL_MAIN_REL_MEMCARD_TASK_H

#include "types.h"
#include "rel/main_rel/memcard_card.h"

/* Hand-owned: main_rel's memory-card task state, .bss 0x8CA40-0x8E380 (lbl_1_bss_8CA40,
 * lbl_1_bss_8CA44, lbl_1_bss_8CA6C). fn_1_130EE8 starts the task, fn_1_130F98 runs the operation
 * unk_0 (an entry of lbl_1_data_40D50) after promoting the request unk_4; archive.c and
 * custom_memcard.c address the run off one base. Under MWCC the three retail objects keep their
 * definitions (data/lbl_1_bss_8CA40.c) and MEMCARD_TASK views lbl_1_bss_8CA40. Elsewhere the run is
 * one MemcardTask, since the buffers below widen on LP64: every retail name, and custom_memcard.c's
 * per-function copies, name its members. The layout checks are in data/lbl_1_bss_8CA40.c.
 *
 * Members are named by their retail offset from lbl_1_bss_8CA40. */
typedef struct MemcardTask {
    s32 unk_0;           /* lbl_1_bss_8CA40: running operation, -1 when idle */
    s32 unk_4;           /* lbl_1_bss_8CA44: requested operation, -1 when none */
    s32 unk_8;           /* card slot, -1 when none */
    uptr unk_C;          /* save data to write (fn_1_131050) */
    uptr unk_10;         /* buffer the card image is read into (fn_1_131084) */
    void **unk_14;       /* file info table fn_1_131620 fills */
    uptr unk_18;         /* 0x20700-byte card image (fn_1_4630) */
    uptr unk_1C;         /* task pools (fn_1_130EE8's arguments) */
    uptr unk_20;
    u32 unk_24;          /* task ids (fn_1_3F8C), released with fn_1_426C */
    u32 unk_28;
    u32 unk_2C;          /* lbl_1_bss_8CA6C */
    u8 unk_30;
    u8 pad_31[0x3];
    char unk_34[0x1C];   /* save comment: the date fn_1_131194 prints */
    u8 pad_50[0xF0];
    McFile unk_140[128]; /* the card's file list (fn_1_131558) */
} MemcardTask;

#ifdef __MWERKS__
#define MEMCARD_TASK (*(MemcardTask *)&lbl_1_bss_8CA40)
#else
extern MemcardTask memcard_task;
#define MEMCARD_TASK memcard_task
#define lbl_1_bss_8CA40 (memcard_task.unk_0)
#define lbl_1_bss_8CA44 (&memcard_task.unk_4)
#define lbl_1_bss_8CA6C (&memcard_task.unk_2C)
#endif

#endif  // REL_MAIN_REL_MEMCARD_TASK_H
