#ifndef REL_MAIN_REL_GAME_TASK_H
#define REL_MAIN_REL_GAME_TASK_H

#include "types.h"

/* The head of main_rel's game task (lbl_1_bss_3C30, game.c's Obj3C30) as a mode's init callback
   (fn_1_3EFF0) receives it: flags and the step hooks the mode installs. The 30 object slots at
   0x2C are pointers, so the hooks sit past 0xA8 on LP64; this view keeps Obj3C30's layout on both
   ABIs. */
typedef s32 (*GameTaskHook)(void);

typedef struct GameTaskHooks {
    u32 flags;
    u8 pad_4[0x28];
    void *objects[30];
    u8 pad_A4[4];
    GameTaskHook unk_A8;
    GameTaskHook unk_AC;
    void *pad_B0[5];
    GameTaskHook unk_C4;
    void *pad_C8;
    GameTaskHook unk_CC;
} GameTaskHooks;

#endif
