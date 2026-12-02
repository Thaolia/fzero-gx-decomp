#ifndef REL_MAIN_REL_CREDIT_RECORD_H
#define REL_MAIN_REL_CREDIT_RECORD_H

#include "types.h"

/* One credits/staff-roll record: 0x1C bytes on the console, with its text pointer last. The data
 * units lbl_1_data_4A430, 4B368 and 4BDCC are arrays of these; the 16-bit pairs are written as
 * pairs, not as the 32-bit words that hold them in the retail image. unk_14 is the text colour as
 * a big-endian RGBA number. */
typedef struct CreditRecord {
    s16 unk_0;
    s16 unk_2;
    s16 unk_4;
    s16 unk_6;
    u32 unk_8;
    s16 unk_C;
    s16 unk_E;
    u32 unk_10;
    u32 unk_14;
    u8 *unk_18;
} CreditRecord;

#endif
