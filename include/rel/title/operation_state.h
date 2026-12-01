#ifndef REL_TITLE_OPERATION_STATE_H
#define REL_TITLE_OPERATION_STATE_H

#include "types.h"

/* Hand-owned: the title module's operation (attract/demo) state, .bss 0x2A8-0x540 (lbl_8_bss_2A8 ..
 * the end of lbl_8_bss_3D0). Retail defines nine objects there (src/rel/title/data/lbl_8_bss_{2A8,
 * 2B0,2B8,2C0,3D0}.c), but operation.c's and title.c's functions address the run off one base:
 * fn_8_8E00, fn_8_988C and fn_8_BD08 view all of it from &lbl_8_bss_2A8, others name the objects.
 * Under MWCC the retail objects keep their own definitions and TITLE_OPERATION is a view of
 * lbl_8_bss_2A8 (the includer declares it). Elsewhere the run is one TitleOperationState: every
 * retail name, and the per-function copies, name its members, since the heap pointers below widen
 * on LP64. The layout checks are in data/lbl_8_bss_2A8.c.
 *
 * Members are named by their retail offset from lbl_8_bss_2A8. */

/* One 0x3C-byte sprite record of the four at 0x24 (fn_8_6A70 clears each one). */
typedef struct TitleOperationPart {
    s16 unk_0;  /* rotation */
    u8 pad_2[0x2];
    f32 unk_4;
    f32 unk_8;
    f32 unk_C;  /* x */
    f32 unk_10; /* y */
    f32 unk_14;
    u8 pad_18[0x24];
} TitleOperationPart;

typedef struct TitleOperationState {
    s32 unk_0;         /* lbl_8_bss_2A8 */
    u32 unk_4;         /* lbl_8_bss_2AC: fn_1_F453C's read cursor into unk_8 */
    uptr unk_8;        /* lbl_8_bss_2B0: heap buffer (fn_1_4630) */
    u32 unk_C;         /* lbl_8_bss_2B4 */
    uptr unk_10;       /* lbl_8_bss_2B8: heap buffer (fn_8_663C), freed by fn_8_67F8 */
    uptr unk_14;       /* lbl_8_bss_2BC: heap buffer (fn_8_663C), freed by fn_8_67F8 */
    u32 unk_18;        /* lbl_8_bss_2C0: countdown */
    s32 unk_1C;
    s32 unk_20;        /* frame counter (fn_8_BD08) */
    TitleOperationPart unk_24;
    TitleOperationPart unk_60;
    TitleOperationPart unk_9C;
    TitleOperationPart unk_D8;
    s32 unk_114;
    s32 unk_118;
    s32 unk_11C;
    s32 unk_120;
    s32 unk_124;       /* lbl_8_bss_3CC: step timer */
    s32 unk_128;       /* lbl_8_bss_3D0: step duration */
    s32 unk_12C;
    s32 unk_130;
    s32 unk_134;       /* step index */
    s32 unk_138;
    uptr unk_13C[9];   /* per-entry heap buffers (fn_8_988C), freed by fn_8_8C80 */
    uptr unk_160[9];
    uptr unk_184[9];
    uptr unk_1A8[9];
    uptr unk_1CC[9][4];
    u32 unk_25C[9];    /* sizes of the unk_13C buffers */
    s32 unk_280;
    u8 pad_284[0x14];
} TitleOperationState;

#ifdef __MWERKS__
#define TITLE_OPERATION (*(TitleOperationState *)&lbl_8_bss_2A8)
#else
extern TitleOperationState title_operation;
#define TITLE_OPERATION title_operation
#define lbl_8_bss_2A8 (title_operation.unk_0)
#define lbl_8_bss_2AC (title_operation.unk_4)
#define lbl_8_bss_2B0 (title_operation.unk_8)
#define lbl_8_bss_2B4 (title_operation.unk_C)
#define lbl_8_bss_2B8 (title_operation.unk_10)
#define lbl_8_bss_2BC (title_operation.unk_14)
#define lbl_8_bss_2C0 (*(Obj_8_bss_2C0 *)&title_operation.unk_18)
#define lbl_8_bss_3CC (title_operation.unk_124)
#define lbl_8_bss_3D0 (*(Obj_8_bss_3D0 *)&title_operation.unk_128)
#endif

#endif  // REL_TITLE_OPERATION_STATE_H
