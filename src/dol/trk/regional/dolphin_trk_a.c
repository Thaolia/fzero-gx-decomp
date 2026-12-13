/* PAL (GFZP01) regional piece of dol/trk/dolphin_trk.c: the USA source of fn_80005518; the other functions of the USA unit sit in another PAL range or are PAL-specific. USA does not build this file. */
#include "dol/trk_memory.h"
#include "mmu_addr.h"

struct gTRKState_t {
    u8 pad_0[0x8C];
    u32 unk_8C;
    u8 pad_90[0x8];
    u32 unk_98;
};

struct lbl_801A5638_t {
    u32 unk_0;
};

extern struct gTRKState_t gTRKState;
extern struct lbl_801A5638_t lbl_801A5638[];
extern u32 gTRKCPUState[];
extern u32 lbl_8015B898[];
#ifdef __MWERKS__
extern u8 gTRKInterruptVectorTable[];
#else
/* The exception vector templates (an asm unit in .init) that the debugger copies over the PowerPC
   vectors. A host has no such vectors and never starts the debugger, so the table is empty bytes of
   retail's size. */
u8 gTRKInterruptVectorTable[0x1F34];
#endif

extern u32 fn_8008B0E0(void);
extern void fn_8008AFF0(uptr, u32);
extern u32 fn_8008D440(void);

void TRKSaveExtended1Block(void);
void InitMetroTRKCommTable(int hwId);
void TRK_main(void);
extern u8 _db_stack_addr[];

/* MetroTRK Os/dolphin/dolphin_trk.c: InitMetroTRK and InitMetroTRK_BBA are CodeWarrior asm
 * functions in the original. They save the caller's register file into gTRKCPUState with
 * stmw, disable external interrupts in the MSR, switch r1 to the debugger stack and enter
 * TRK_main, with no compiler frame. The register file is reloaded with `lmw r0`, an invalid
 * form GNU as rejects but CodeWarrior assembles. */
#ifdef __MWERKS__
asm void InitMetroTRK(void);
#else
/* No debugger transport exists on a host: return to the caller, as the original does when
 * InitMetroTRKCommTable reports failure. */
void InitMetroTRK(void) {
}
#endif

#ifdef __MWERKS__
__declspec(weak) asm void InitMetroTRK_BBA(void);
#else
__declspec(weak) void InitMetroTRK_BBA(void) {
}
#endif

s32 TRKInitializeTarget(void);

#pragma use_lmw_stmw on
#pragma opt_dead_assignments off
#pragma opt_common_subs off
void fn_8008D028(void);
#pragma opt_common_subs reset
#pragma opt_dead_assignments reset
#pragma use_lmw_stmw reset

u32 fn_8008D154(u32 arg0);

void EnableMetroTRKInterrupts(void);

extern void OSResetSystem(int, u32, int);

/* MetroTRK reset entry reached from the .init vector table. */
__declspec(section ".init") void fn_80005518(void) {
    OSResetSystem(0, 0, 0);
}
