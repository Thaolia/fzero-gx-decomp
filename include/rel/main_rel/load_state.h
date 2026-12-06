#ifndef REL_MAIN_REL_LOAD_STATE_H
#define REL_MAIN_REL_LOAD_STATE_H

#include "types.h"
#include "dol/avfile.h"
#include "dolphin/arq.h"
#include "layout_check.h"
#include "rel/main_rel/loadfile.h"

/* Hand-owned: the state of main_rel's loader (load.c's .bss, 0x384C0-0x3E000). The generated
 * load.h declares the structured objects with these struct tags. Every object has one definition
 * (src/rel/main_rel/data/lbl_1_bss_*.c); the per-function copies the matching build binds to the
 * retail addresses name these members outside MWCC. */

/* lbl_1_bss_384C0: the head of the loader's run (lbl_1_bss_384C0 .. lbl_1_bss_3DD30). Retail orders the accesses to the
 * whole run by one declared object, so under MWCC the object spans it (the generated load.h declares it with this
 * tag); elsewhere the objects behind the head are separate and only the queue head exists. */
typedef struct LoadRun {
    u32 unk_0;  /* load queue: next command to post */
#ifdef __MWERKS__
    u8 pad_4[0x586C];
#endif
} LoadRun;

/* a request of the load queue (lbl_1_bss_384D8.commands), run by fn_1_451E4: 1-6 open a file
 * (arg0 its id), 7-10 stream it, 11 sets the ARAM cursor (arg0), 12 the work buffer (arg0, arg1
 * its size), 13 calls arg0(arg1), 14 cancelled */
typedef struct LoadCommand {
    u32 type;
    uptr arg0;
    uptr arg1;
} LoadCommand;

/* the file fn_1_451E4 is streaming into ARAM, through the work buffer */
typedef struct LoadWork {
    u32 flags;
    AvFile file;
    LoadEntry *block;
    u32 index;
    u32 chunk;
    u32 remaining;
    uptr total;
} LoadWork;

/* lbl_1_bss_384D8: the ARAM slot table and the load queue */
typedef struct LoadTable {
    LoadEntry entries[0x400];
    LoadCommand commands[0x200];
} LoadTable;

/* lbl_1_bss_384D0: a synchronous ARQ read in flight (cleared by fn_1_45890), and the ring of the
 * 16 asynchronous ones: the next slot fn_1_45964 posts and the next one fn_1_45A58 completes */
typedef struct LoadArqState {
    s32 busy;
    u8 post;
    u8 done;
} LoadArqState;

/* lbl_1_bss_3DCDC: start of the ARAM area the loader allocates from, and the next free slot */
typedef struct LoadArena {
    u32 start;
    s32 next_slot;
} LoadArena;

/* lbl_1_bss_3DCE4: the pending flags of the 16 asynchronous reads, and the kind (0-5) of the file
 * fn_1_451E4 is loading */
typedef struct LoadArqSlots {
    s32 pending[16];
    s32 open_kind;
} LoadArqSlots;

/* lbl_1_bss_3DD28 */
typedef struct LoadStream {
    s32 mode;  /* fn_1_46EA8; fn_1_465D0 turns kinds 1/3/5 into 2/4/6 while it is set */
    uptr buffer;
    u32 buffer_size;
    LoadWork work;
    ARQRequest request;
    ARQRequest requests[16];  /* fn_1_45964's ring */
    ARQCallback callbacks[16];
} LoadStream;

/* lbl_1_bss_3DFF4: end of the ARAM area */
typedef struct LoadArenaEnd {
    u32 end;
    u8 unk_4[8];
} LoadArenaEnd;

CHECK_SIZE(LoadCommand, 0xC);
CHECK_OFFSET(LoadWork, block, 0x4C);
CHECK_OFFSET(LoadWork, total, 0x5C);
CHECK_SIZE(LoadWork, 0x60);
CHECK_OFFSET(LoadTable, commands, 0x4000);
CHECK_SIZE(LoadTable, 0x5800);
CHECK_OFFSET(LoadArqState, post, 0x4);
CHECK_OFFSET(LoadArqState, done, 0x5);
CHECK_SIZE(LoadArqState, 0x8);
CHECK_SIZE(LoadArena, 0x8);
CHECK_OFFSET(LoadArqSlots, open_kind, 0x40);
CHECK_SIZE(LoadArqSlots, 0x44);
CHECK_OFFSET(LoadStream, work, 0xC);
CHECK_OFFSET(LoadStream, request, 0x6C);
CHECK_OFFSET(LoadStream, requests, 0x8C);
CHECK_OFFSET(LoadStream, callbacks, 0x28C);
CHECK_SIZE(LoadStream, 0x2CC);
CHECK_SIZE(LoadArenaEnd, 0xC);

extern LoadRun lbl_1_bss_384C0;
extern u32 lbl_1_bss_384C4;  /* next command to run */
extern u32 lbl_1_bss_384C8;  /* result of the DVD read in flight (DVD callbacks) */
extern u32 lbl_1_bss_384CC;  /* an ARQ transfer of the stream in flight (fn_1_451D4 clears it) */
extern LoadArqState lbl_1_bss_384D0;
extern LoadTable lbl_1_bss_384D8;
extern u32 lbl_1_bss_3DCD8;  /* ARAM allocation cursor */
extern LoadArena lbl_1_bss_3DCDC;
extern LoadArqSlots lbl_1_bss_3DCE4;
extern LoadStream lbl_1_bss_3DD28;
extern LoadArenaEnd lbl_1_bss_3DFF4;

#endif  // REL_MAIN_REL_LOAD_STATE_H
