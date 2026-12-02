#ifndef SOFDEC_MWSFDLIB_RODATA_H
#define SOFDEC_MWSFDLIB_RODATA_H

#include "types.h"
#include "layout_check.h"

/* lbl_12_rodata_22C4 (retail 0x1BC bytes): mwsfdlib.c's transport registry (mwsfd_trentry), library
 * configuration (mwsfd_initsfdpara), the mwPlySfdInit size word and the text pool that follows. Outside MWCC the
 * object is defined with this type (data/lbl_12_rodata_0.c): host pointers, and the text as bytes. The
 * retail data unit holds the same bytes as big-endian words. */
typedef struct MwsfdLibRodata {
    const void *registry[15];
    struct {
        const void *registry;
        int timer_source;
    } config;
    int siz_mwplyhn;
    char text[0x174];
} MwsfdLibRodata;

CHECK_SIZE(MwsfdLibRodata, 0x1BC);
CHECK_OFFSET(MwsfdLibRodata, config, 0x3C);
CHECK_OFFSET(MwsfdLibRodata, siz_mwplyhn, 0x44);
CHECK_OFFSET(MwsfdLibRodata, text, 0x48);

extern const MwsfdLibRodata lbl_12_rodata_22C4;

#endif
