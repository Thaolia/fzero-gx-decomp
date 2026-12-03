#ifndef REL_INTERVIEW_INTERVIEW_RODATA_H
#define REL_INTERVIEW_INTERVIEW_RODATA_H

#include "types.h"

/* Hand-owned: the interview module's .rodata, 0x0-0x324 (lbl_17_rodata_0 .. the end of
 * lbl_17_rodata_25C). Retail defines 31 objects there (data/lbl_17_rodata_0.c), but interview.c's
 * functions read the run through views of lbl_17_rodata_0 (float tables indexed past its 0x18
 * bytes, PrologRodata, Pool, ...). Under MWCC lbl_17_rodata_0 keeps its retail definition. Elsewhere
 * data/lbl_17_rodata_0.c also defines the run as one InterviewRodata and lbl_17_rodata_0 names it
 * as a float array, so the views stay inside one object; the other retail names keep their own
 * const definitions with the same bytes. Members are named by their retail offset; the layout
 * holds no pointer and is checked on every target in data/lbl_17_rodata_0.c. */
typedef struct InterviewRodata {
    f32 unk_0[6];
    f32 unk_18;
    f32 unk_1C;
    f32 unk_20;
    f32 unk_24;
    f32 unk_28;
    u32 unk_2C;
    u32 unk_30;
    u32 unk_34;
    u32 unk_38;
    f32 unk_3C;
    f32 unk_40[10];
    u32 unk_68[27]; /* f32 words and big-endian word pairs of f64, like unk_E0 */
    u32 unk_D4[3];
    f32 unk_E0[54];
    u32 unk_1B8[23];
    f32 unk_214;
    u32 unk_218[3];
    u32 unk_224;
    f32 unk_228[3];
    f32 unk_234;
    f32 unk_238;
    f32 unk_23C;
    f32 unk_240;
    f32 unk_244;
    f32 unk_248;
    f32 unk_24C;
    f32 unk_250;
    f32 unk_254;
    f32 unk_258;
    u32 unk_25C[50];
} InterviewRodata;

#ifndef __MWERKS__
extern const InterviewRodata interview_rodata;
#define lbl_17_rodata_0 (*(f32 (*)[])&interview_rodata)
#endif

#endif  // REL_INTERVIEW_INTERVIEW_RODATA_H
