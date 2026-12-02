#ifndef REL_MAIN_REL_STATIC_DISP_RECORD_H
#define REL_MAIN_REL_STATIC_DISP_RECORD_H

#include "types.h"
#include "fzgx_layout.h"

/* Hand-owned: the static-display record of sel_static_disp_c.c (fn_1_14D728 builds it, fn_1_14DBCC /
 * fn_1_14DC68 free it, fn_1_14DEC8 / fn_1_14E09C / fn_1_14E1E0 / fn_1_14E2DC draw it) and the set
 * of three records the customize, sel and pilotpoint modules keep in their .bss
 * (lbl_3_bss_21960 + index * 0xa20, lbl_10_bss_493A0, lbl_14_bss_8340, ...).
 * `object` and `handle` hold host pointers, so on LP64 the record and the set are larger than
 * retail's 0x360 / 0xA20 bytes: strides use sizeof, not the retail constants. The record has the
 * same size as CarPart (car_types.h), the part set the machines point to. */
typedef struct StaticDispRecord {
    s16 index;
    u8 pad_2[0x1E];
    char text[0x320];      /* 0x20: name buffer fn_1_12A7C4 fills; fn_1_14DD68/fn_1_14DDF4 return pieces of it */
    void *object;          /* 0x340 */
    void *handle[6];       /* 0x344: CarPart.unk_344[6]; with 4-byte pointers the sixth ends at 0x35C */
    u8 tail[0x4];
} StaticDispRecord;

typedef struct StaticDispSet {
    StaticDispRecord records[3];
} StaticDispSet;

/* Retail offsets 0x23C and 0x228 of a record, inside `text` (fn_1_14DD68 / fn_1_14DDF4 and the draw
 * routines return their addresses). */
#ifdef __MWERKS__
#define STATIC_DISP_POINT_A ((int)(uptr)&((StaticDispRecord *)0)->text[0x21C])
#define STATIC_DISP_POINT_B ((int)(uptr)&((StaticDispRecord *)0)->text[0x208])
#else
#define STATIC_DISP_POINT_A ((int)(__builtin_offsetof(StaticDispRecord, text) + 0x21C))
#define STATIC_DISP_POINT_B ((int)(__builtin_offsetof(StaticDispRecord, text) + 0x208))
#endif

#if FZGX_RETAIL_LAYOUT
#ifdef __MWERKS__
#define STATIC_DISP_OFFSETOF(m) ((unsigned long)&((StaticDispRecord *)0)->m)
#else
#define STATIC_DISP_OFFSETOF(m) __builtin_offsetof(StaticDispRecord, m)
#endif
typedef char static_disp_record_size_check[(sizeof(StaticDispRecord) == 0x360) ? 1 : -1];
typedef char static_disp_record_object_check[(STATIC_DISP_OFFSETOF(object) == 0x340) ? 1 : -1];
typedef char static_disp_record_handle_check[(STATIC_DISP_OFFSETOF(handle) == 0x344) ? 1 : -1];
typedef char static_disp_set_size_check[(sizeof(StaticDispSet) == 0xA20) ? 1 : -1];
#endif

#endif
