#ifndef PLATFORM_OS_HOOKS_H
#define PLATFORM_OS_HOOKS_H

/* Platform boundary of the OS and PPC architecture library (src/dol/OS.c, src/dol/os/,
 * src/dol/base/PPCArch.c, src/dol/db/db.c). Under MWCC the sources keep retail's assembly;
 * every other compiler calls these hooks, which a port implements. Declarations only. */

#ifndef __MWERKS__
#include <dolphin/types.h>

struct OSContext;

/* MSR[EE]: sets whether external interrupts (and so the OS's asynchronous callbacks) may run,
 * and returns the previous state (FALSE masked, TRUE enabled). OSDisableInterrupts,
 * OSEnableInterrupts and OSRestoreInterrupts. */
BOOL fzgx_platform_set_interrupts(BOOL enable);

/* Cache maintenance over [addr, addr + nBytes), whole 32-byte lines (the line holding addr
 * included). nBytes == 0 does nothing. */
#define FZGX_CACHE_DC_INVALIDATE 0 /* dcbi: drop data lines without writing them back */
#define FZGX_CACHE_DC_FLUSH 1      /* dcbf: write back dirty data lines and drop them */
#define FZGX_CACHE_DC_STORE 2      /* dcbst: write back dirty data lines, keep them */
#define FZGX_CACHE_IC_INVALIDATE 3 /* icbi: drop instruction lines (code was written) */
#define FZGX_CACHE_LC_ALLOCATE 4   /* dcbz_l: claim locked-cache lines, zero-filled */
void fzgx_platform_cache_range(int op, void *addr, u32 nBytes);

/* sync / isync / the HID0 system call: every earlier memory access, cache operation and
 * register write completes before any later one. */
void fzgx_platform_sync(void);

/* Locked-cache DMA (DMA_U/DMA_L): copies numBlocks 32-byte blocks (0 means 128) between main
 * memory and the locked cache (LC_BASE, dolphin/hw_regs.h). load: memory to cache, else cache to
 * memory. The transfer may be queued; HID2's DMA queue length (bits 4-7, PowerPC numbering)
 * reports the pending count, which LCQueueWait polls. */
void fzgx_platform_lc_dma(void *lcAddr, void *memAddr, u32 numBlocks, BOOL load);

/* Gekko special-purpose registers by SPR number (dolphin/base/PPCArch.h: HID0, HID2, L2CR, WPAR,
 * MMCR0/1, PMC1-4, GQR0-7, DEC = 22, the BATs...), the machine state register and the FPSCR. A
 * register the platform does not model reads as 0 and ignores writes. */
u32 fzgx_platform_read_spr(int spr);
void fzgx_platform_write_spr(int spr, u32 value);
u32 fzgx_platform_read_msr(void);
void fzgx_platform_write_msr(u32 value);
u32 fzgx_platform_read_fpscr(void);
void fzgx_platform_write_fpscr(u32 value);

/* PPCHalt: stop the program for good (a fatal OS error ends here). */
void fzgx_platform_halt(void) __attribute__((noreturn));

/* OSContext save and restore. save returns 0 after recording the caller's state; a later load of
 * that context resumes the caller as if save returned 1 (OSSaveContext/OSLoadContext). load
 * never returns. The FPU pair saves/restores only the floating-point and paired-single registers
 * and FPSCR (context->fpr, psf, fpscr; save also sets OS_CONTEXT_STATE_FPSAVED, state bit 0).
 * init prepares a context that starts executing at pc on the stack sp with every other register
 * cleared (OSInitContext). */
u32 fzgx_platform_save_context(struct OSContext *context) __attribute__((returns_twice));
void fzgx_platform_load_context(struct OSContext *context) __attribute__((noreturn));
void fzgx_platform_save_fpu_context(struct OSContext *context);
void fzgx_platform_load_fpu_context(struct OSContext *context);
/* pc and sp are host addresses: uptr, not u32 (the port adapts; context words stay retail u32). */
void fzgx_platform_init_context(struct OSContext *context, uptr pc, uptr sp);
/* A new thread's entry frame: the return address the entry function returns to (OSExitThread)
 * and its first argument, both host addresses (OSCreateThread). Retail stores them in the
 * context's 32-bit lr and gpr[3] words, which cannot hold them on a 64-bit host. */
void fzgx_platform_set_context_entry(struct OSContext *context, uptr lr, uptr arg);
#endif /* !__MWERKS__ */

#endif
