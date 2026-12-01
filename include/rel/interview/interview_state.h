#ifndef REL_INTERVIEW_INTERVIEW_STATE_H
#define REL_INTERVIEW_INTERVIEW_STATE_H

#include "types.h"
#include "layout_check.h"

/* Hand-owned: the interview module's .bss (0x0-0x370). Retail defines every object separately
 * (src/rel/interview/data/lbl_17_bss_*.c) and interview.c addresses them off one section base;
 * these are the objects whose words hold pointers. The generated headers name these struct tags
 * (config/GFZE01/interview/typedefs.json); the per-function copies of interview.c name their
 * members outside MWCC. */

/* lbl_17_bss_0, one byte. WARNING: compiler-diff device, not original code: under MWCC globals.h's
 * declaration is the module's .bss seen from its base (0x100 bytes); MWCC schedules the
 * base-relative accesses of 3 interview.c units by that declared size. */
#ifdef __MWERKS__
struct InterviewTuBss {
    u8 bytes[0x100];
};
#else
struct InterviewTuBss {
    u8 unk_0;
};
#endif

/* lbl_17_bss_4 */
typedef struct InterviewBss4 {
    u32 unk_0;
    void *unk_4; /* fn_17_4858's projector, 0x10440 bytes from fn_1_45D0 */
} InterviewBss4;

/* lbl_17_bss_18 */
typedef struct InterviewBss18 {
    uptr unk_0; /* the second 0x173C-byte buffer _prolog allocates */
    s32 unk_4;
} InterviewBss18;

/* lbl_17_bss_150 */
typedef struct InterviewBss150 {
    uptr unk_0; /* fn_17_2D5C's second buffer (lbl_17_bss_18's), released by fn_17_3A28 */
    u32 unk_4[3];
} InterviewBss150;

/* lbl_17_bss_198 */
typedef struct InterviewBss198 {
    void *unk_0;
    u8 unk_4[15][0x18];
    s16 unk_16C;
    void *unk_170; /* fn_17_4858's model */
    void *unk_174;
    u8 unk_178[3];
} InterviewBss198;

CHECK_OFFSET(InterviewBss4, unk_4, 0x4);
CHECK_SIZE(InterviewBss4, 0x8);
CHECK_OFFSET(InterviewBss18, unk_4, 0x4);
CHECK_SIZE(InterviewBss18, 0x8);
CHECK_OFFSET(InterviewBss150, unk_4, 0x4);
CHECK_SIZE(InterviewBss150, 0x10);
CHECK_OFFSET(InterviewBss198, unk_16C, 0x16C);
CHECK_OFFSET(InterviewBss198, unk_170, 0x170);
CHECK_OFFSET(InterviewBss198, unk_178, 0x178);
CHECK_SIZE(InterviewBss198, 0x17C);

#endif  // REL_INTERVIEW_INTERVIEW_STATE_H
