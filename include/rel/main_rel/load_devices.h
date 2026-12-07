#ifndef REL_MAIN_REL_LOAD_DEVICES_H
#define REL_MAIN_REL_LOAD_DEVICES_H

#include "types.h"
#include "font_color.h"

/* Hand-owned: the call-shape devices of the loader, defined once for the USA unit (load.c) and every PAL/JP fragment
 * of load_regional.c (each fragment is its own unit and would otherwise carry its own copy). */

/* WARNING: compiler-diff device, not original code: retail callers also load r9 = 0, one argument
   past the callee's parameters. */
#ifdef __MWERKS__
extern s32 fn_80006DAC(void *, void *, s32, s32, void *, uptr, s32);
#define FN_80006DAC_PAD , 0
#else
extern s32 fn_80006DAC(void *, void *, s32, s32, void *, uptr);
#define FN_80006DAC_PAD
#endif

/* Port: a read still pending here may be a DVD read whose callback the platform delivers from
   DVDGetDriveStatus (retail's interrupt did it); the wait loops must give it that chance. */
#ifdef __MWERKS__
/* WARNING: compiler-diff device, not original code */
#define LOAD_WAIT_PUMP()
#else
extern s32 DVDGetDriveStatus(void);
#define LOAD_WAIT_PUMP() DVDGetDriveStatus()
#endif

#ifdef __MWERKS__
/* WARNING: compiler-diff device, not original code: GXSetTevColor (fn_800371F8) takes its colour by
   value (MWCC passes a pointer to a copy); this unit passes the address of its own copy */
extern u32 fn_800371F8(u32, void *);
#else
extern void fn_800371F8(s32, FontColorRGBA);
#endif

#endif  // REL_MAIN_REL_LOAD_DEVICES_H
