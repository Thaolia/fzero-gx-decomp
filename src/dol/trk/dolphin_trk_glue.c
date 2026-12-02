#include "dol/trk_memory.h"
#include "platform/trk_hooks.h"
#include "dol/trk_comm.h"

extern u8 EndofProgramInstruction[];
extern u8 TRK_Use_BBA[];
extern u8 lbl_80095BCC[0x104];

/* Retail reads the TRK messages as EndofProgramInstruction + offset (adjacent in its link); outside
   MWCC the offset names lbl_80095BCC, which follows it. */
#ifdef __MWERKS__ /* WARNING: compiler-diff device, not original code */
#define TRK_GLUE_STR(str, off) ((str) + (off))
#else
#define TRK_GLUE_STR(str, off) ((void)(str), lbl_80095BCC + ((off) - 4))
#endif

extern void ICInvalidateRange(void *, u32);
extern void DCFlushRange(void *, u32);
extern void PPCHalt(void);
extern void OSReport(const char *, ...);
extern s32 OSEnableScheduler(void);
void TRKInterruptHandler(void);

extern int Hu_IsStub(void);
extern int AMC_IsStub(void);

void TRKEXICallBack(u32 arg0, u32 arg1);

// TRKUARTInterruptHandler: empty in retail (single blr).
/* MetroTRK Os/dolphin/dolphin_trk_glue.c: TRKLoadContext is a CodeWarrior asm function in
 * the original. It reloads the saved register file with lmw, restores CR/LR/CTR/XER and the
 * SPRGs, clears MSR[EE|RI] with mtmsr and branches to TRKInterruptHandler, with no compiler
 * frame. */
#ifdef __MWERKS__
asm void TRKLoadContext(register u32 context, register u32 exception) {
    nofralloc
    lwz r0, 0x0(r3)
    lwz r1, 0x4(r3)
    lwz r2, 0x8(r3)
    lhz r5, 0x1a2(r3)
    rlwinm. r6, r5, 0, 30, 30
    beq L_8008D24C
    rlwinm r5, r5, 0, 31, 29
    sth r5, 0x1a2(r3)
    lmw r5, 0x14(r3)
    b L_8008D250
L_8008D24C:
    lmw r13, 0x34(r3)
L_8008D250:
    mr r31, r3
    mr r3, r4
    lwz r4, 0x80(r31)
    mtcrf 255, r4
    lwz r4, 0x84(r31)
    mtlr r4
    lwz r4, 0x88(r31)
    mtctr r4
    lwz r4, 0x8c(r31)
    mtxer r4
    mfmsr r4
    rlwinm r4, r4, 0, 17, 15
    rlwinm r4, r4, 0, 31, 29
    mtmsr r4
    mtsprg 1, r2
    lwz r4, 0xc(r31)
    mtsprg 2, r4
    lwz r4, 0x10(r31)
    mtsprg 3, r4
    lwz r2, 0x198(r31)
    lwz r4, 0x19c(r31)
    lwz r31, 0x7c(r31)
    b TRKInterruptHandler
}
#else
void TRKLoadContext(u32 context, u32 exception) {
    fzgx_platform_trk_unreachable("TRKLoadContext");
}
#endif

void TRKUARTInterruptHandler(void) {
}

void InitializeProgramEndTrap(void) {
    u8 *trap = (u8 *)PPCHalt;

    fn_800035C0(trap + 4, EndofProgramInstruction, 4);
    ICInvalidateRange(trap + 4, 4);
    DCFlushRange(trap + 4, 4);
}

void TRK_board_display(const char *arg0) {
    OSReport((const char *)&lbl_80095BCC, arg0);
}

void UnreserveEXI2Port(void) {
    gDBCommTable[0].pre_continue();
}

void ReserveEXI2Port(void) {
    gDBCommTable[0].post_stop();
}

s32 fn_8008D398(const void *arg0, u32 arg1) {
    u32 t0;
    t0 = gDBCommTable[0].write(arg0, arg1);
    return ((s32)((-t0) | t0) >> 31);
}

s32 fn_8008D3D4(void *arg0, u32 arg1) {
    u32 t0;
    t0 = gDBCommTable[0].read(arg0, arg1);
    return ((s32)((-t0) | t0) >> 31);
}

s32 fn_8008D410(void) {
    return gDBCommTable[0].peek();
}

void fn_8008D440(void) {
    if (TRK_Use_BBA[0] == 0 && gDBCommTable[0].initialize_interrupts != 0) {
        gDBCommTable[0].initialize_interrupts();
    }
}

s32 TRKInitializeIntDrivenUART(u32 arg0, u32 arg1, u32 arg2, void **arg3) {
    gDBCommTable[0].initialize((u8 **)arg3, (DBCommCallback)TRKEXICallBack);
    gDBCommTable[0].open();
    return 0;
}

s32 InitMetroTRKCommTable(s32 transport) {
    s32 result = 1;
    u8 *str = (u8 *)EndofProgramInstruction;

    OSReport((const char *)TRK_GLUE_STR(str, 8), transport);
    TRK_Use_BBA[0] = 0;
    if (transport == 2) {
        OSReport((const char *)TRK_GLUE_STR(str, 0x20));
        TRK_Use_BBA[0] = 1;
        gDBCommTable[0].initialize = (DBCommInitFn)udp_cc_initialize;
        gDBCommTable[0].open = (DBCommVoidFn)udp_cc_open;
        gDBCommTable[0].close = (DBCommVoidFn)udp_cc_close;
        gDBCommTable[0].read = (DBCommReadFn)udp_cc_read;
        gDBCommTable[0].write = (DBCommWriteFn)udp_cc_write;
        gDBCommTable[0].shutdown = (DBCommVoidFn)udp_cc_shutdown;
        gDBCommTable[0].peek = (DBCommVoidFn)udp_cc_peek;
        gDBCommTable[0].pre_continue = (DBCommVoidFn)udp_cc_pre_continue;
        gDBCommTable[0].post_stop = (DBCommVoidFn)udp_cc_post_stop;
        gDBCommTable[0].initialize_interrupts = NULL;
        /* BBA setup succeeds directly; stub status only applies to the other transports. */
        return 0;
    } else if (transport == 1) {
        OSReport((const char *)TRK_GLUE_STR(str, 0x38));
        result = Hu_IsStub();
        gDBCommTable[0].initialize = gdev_cc_initialize;
        gDBCommTable[0].open = (DBCommVoidFn)gdev_cc_open;
        gDBCommTable[0].close = (DBCommVoidFn)gdev_cc_close;
        gDBCommTable[0].read = (DBCommReadFn)gdev_cc_read;
        gDBCommTable[0].write = (DBCommWriteFn)gdev_cc_write;
        gDBCommTable[0].shutdown = (DBCommVoidFn)gdev_cc_shutdown;
        gDBCommTable[0].peek = (DBCommVoidFn)gdev_cc_peek;
        gDBCommTable[0].pre_continue = (DBCommVoidFn)gdev_cc_pre_continue;
        gDBCommTable[0].post_stop = (DBCommVoidFn)gdev_cc_post_stop;
        gDBCommTable[0].initialize_interrupts = (DBCommVoidFn)gdev_cc_initinterrupts;
    } else if (transport == 0) {
        OSReport((const char *)TRK_GLUE_STR(str, 0x5c));
        result = AMC_IsStub();
        gDBCommTable[0].initialize = ddh_cc_initialize;
        gDBCommTable[0].open = (DBCommVoidFn)ddh_cc_open;
        gDBCommTable[0].close = (DBCommVoidFn)ddh_cc_close;
        gDBCommTable[0].read = (DBCommReadFn)ddh_cc_read;
        gDBCommTable[0].write = (DBCommWriteFn)ddh_cc_write;
        gDBCommTable[0].shutdown = (DBCommVoidFn)ddh_cc_shutdown;
        gDBCommTable[0].peek = (DBCommVoidFn)ddh_cc_peek;
        gDBCommTable[0].pre_continue = (DBCommVoidFn)ddh_cc_pre_continue;
        gDBCommTable[0].post_stop = (DBCommVoidFn)ddh_cc_post_stop;
        gDBCommTable[0].initialize_interrupts = (DBCommVoidFn)ddh_cc_initinterrupts;
    } else {
        OSReport((const char *)TRK_GLUE_STR(str, 0x80), transport);
        OSReport((const char *)TRK_GLUE_STR(str, 0xac));
        OSReport((const char *)TRK_GLUE_STR(str, 0xdc));
    }
    return result;
}

void TRKEXICallBack(u32 arg0, u32 arg1) {
    OSEnableScheduler();
    TRKLoadContext(arg1, 1280);
}
