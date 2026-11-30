#ifndef PLATFORM_TRK_HOOKS_H
#define PLATFORM_TRK_HOOKS_H

#include "types.h"

/* MetroTRK (the CodeWarrior target debugger) on a host. The debugger never attaches to a port:
 * its exception vectors, its EXI2/BBA transports and its context switches have no host
 * equivalent. Its asm entry points therefore compile, outside MWCC, to one of
 *   - the MSR accessors below (the MSR words the debugger saves and restores),
 *   - fzgx_platform_trk_unreachable, for code that resumes or captures a PowerPC register file
 *     and is only reached from the debugger's exception vectors or message loop,
 *   - a body that reports "unavailable" through the return codes the callers already handle. */
#ifndef __MWERKS__
u32 fzgx_platform_read_msr(void);
void fzgx_platform_write_msr(u32 msr);
__attribute__((noreturn)) void fzgx_platform_trk_unreachable(const char *entry);
#endif

#endif
