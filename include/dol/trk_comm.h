#ifndef DOL_TRK_COMM_H
#define DOL_TRK_COMM_H

#include "types.h"

/* MetroTRK's debugger communication table (dolphin_trk_glue.c) and the transports that fill it:
   gdev (Hudson EXI2, gdev/main.c), ddh (AMC DDH, ddh/main.c) and the UDP stubs (UDP_Stubs.c).
   The table's slots have one type each; transports whose functions take other parameters are
   stored through a cast, as InitMetroTRKCommTable does. */
typedef void (*DBCommCallback)(s32 chan);
typedef s32 (*DBCommInitFn)(u8 **inputPendingPtrRef, DBCommCallback callback);
typedef u32 (*DBCommVoidFn)(void);
typedef u32 (*DBCommReadFn)(void *buffer, u32 length);
typedef u32 (*DBCommWriteFn)(const void *buffer, u32 length);

typedef struct DBCommTable {
    DBCommInitFn initialize;
    DBCommVoidFn initialize_interrupts;
    DBCommVoidFn shutdown;
    DBCommVoidFn peek;
    DBCommReadFn read;
    DBCommWriteFn write;
    DBCommVoidFn open;
    DBCommVoidFn close;
    DBCommVoidFn pre_continue;
    DBCommVoidFn post_stop;
} DBCommTable;

extern DBCommTable gDBCommTable[1];

s32 InitMetroTRKCommTable(s32 transport);

int udp_cc_initialize(void);
int udp_cc_open(void);
int udp_cc_close(void);
int udp_cc_read(void);
int udp_cc_write(void);
int udp_cc_shutdown(void);
int udp_cc_peek(void);
int udp_cc_pre_continue(void);
int udp_cc_post_stop(void);

s32 gdev_cc_initialize(u8 **inputPendingPtrRef, DBCommCallback callback);
s32 gdev_cc_open(u32 arg0);
int gdev_cc_close(void);
s32 gdev_cc_read(uptr buffer, s32 size);
u32 gdev_cc_write(void *buffer, s32 size);
int gdev_cc_shutdown(void);
s32 gdev_cc_peek(void);
s32 gdev_cc_pre_continue(void);
s32 gdev_cc_post_stop(void);
s32 gdev_cc_initinterrupts(void);

s32 ddh_cc_initialize(u8 **inputPendingPtrRef, DBCommCallback callback);
s32 ddh_cc_open(u32 arg0);
int ddh_cc_close(void);
s32 ddh_cc_read(uptr buffer, s32 size);
s32 ddh_cc_write(u8 *dst, s32 size);
int ddh_cc_shutdown(void);
s32 ddh_cc_peek(void);
s32 ddh_cc_pre_continue(void);
s32 ddh_cc_post_stop(void);
s32 ddh_cc_initinterrupts(void);

#endif
