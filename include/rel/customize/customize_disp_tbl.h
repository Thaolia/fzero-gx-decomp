#ifndef REL_CUSTOMIZE_CUSTOMIZE_DISP_TBL_H
#define REL_CUSTOMIZE_CUSTOMIZE_DISP_TBL_H

#include "types.h"

/* Hand-owned: lbl_3_data_3234 (.data 0xA8 in retail). Ten {id, string, handler} records that
 * fn_3_12910 indexes by the leading-zero count of the pad flags (retail stride 0xC), then twelve
 * words of string data. The records hold pointers, so the object is wider outside MWCC: users
 * index with sizeof(CustomizeDispTblEnt), never with 0xC. Layout checks: data/lbl_3_data_2EC0.c. */
typedef struct CustomizeDispTblEnt {
    u32 id;
    u8 *name;
    void (*handler)(void);
} CustomizeDispTblEnt;

struct CustomizeDispTbl {
    CustomizeDispTblEnt ent[10];
    u32 tail[12];
};

#endif  // REL_CUSTOMIZE_CUSTOMIZE_DISP_TBL_H
