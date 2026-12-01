#ifndef DOLPHIN_AX_OUT_H
#define DOLPHIN_AX_OUT_H

#include "types.h"
#include "dolphin/types.h"
#include "dolphin/dsp.h"
#include "dolphin/ax.h"

/* Hand-owned: AXOut's task block, lbl_80160C80 (0x40A0 bytes, after the output buffers
 * lbl_80160500). Retail's AXOut.c addresses both objects off the buffers' base (fn_80021930,
 * fn_80021BB0); under MWCC lbl_80160C80 stays a byte array and those views remain. Elsewhere it is
 * this type and AXOut.c names its members, since DSPTaskInfo holds pointers. Checked in
 * data/lbl_8015CF68.c. */
typedef struct AXOutTask {
    DSPTaskInfo task;          /* fn_80021BB0 fills it, DSPAddTask */
    u8 dram_image[0x2000];     /* task.dram_mmem_addr */
    u8 unk_2050[0x2000];
    AXPROFILE profile;         /* fn_80021930's frame timestamps */
    u8 unk_4088[0x18];
} AXOutTask;

#endif
