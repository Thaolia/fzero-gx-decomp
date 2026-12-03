#ifndef REL_MAIN_REL_GAME_TASK_H
#define REL_MAIN_REL_GAME_TASK_H

#include "types.h"
#include "layout_check.h"
#include "rel/main_rel/game_player.h"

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

/* The whole game task object (lbl_1_bss_3C30, 0x14B8 bytes on retail). fn_1_3EF14 copies it into a
   caller's buffer, so every caller declares that buffer as Obj3C30 and reads it by member: on LP64
   the pointers widen and PowerPC offsets no longer reach the same fields. */
struct Obj3C30;
struct Racer;

typedef u32 (*GameStepFn)(struct Obj3C30 *gs);
typedef int (*GameModeFn)(struct Obj3C30 *gs);

typedef struct GameTaskVec3 {
    f32 x;
    f32 y;
    f32 z;
} GameTaskVec3;

typedef struct GameTaskRecord {
    u32 time;      /* 0x00 */
    u32 lap;       /* 0x04 */
    u8 pad_8[0x10];
    u16 speed;     /* 0x18 */
    u8 c1A;
    u8 c1B;
    u8 c1C;
    u8 c1D;
    u8 c1E;
    u8 c1F;
} GameTaskRecord;

typedef struct Obj3C30 {
    u32 unk_0;
    u8 unk_4;
    u8 unk_5;
    u8 unk_6;
    u8 unk_7;
    u8 unk_8;
    u8 unk_9;
    u8 unk_A;
    u8 unk_B;
    u8 unk_C;
    u8 unk_D;
    u8 unk_E[30];
    void *unk_2C[30];
    u16 unk_A4;
    u8 unk_A6;
    u8 unk_A7;
    GameStepFn unk_A8;
    GameStepFn unk_AC;
    GameStepFn unk_B0;
    GameStepFn unk_B4;
    GameStepFn unk_B8;
    GameStepFn unk_BC;
    u32 (*unk_C0)();
    s32 (*unk_C4)(void);
    GameStepFn unk_C8;
    GameModeFn unk_CC;
    void (*unk_D0)(struct Obj3C30 *, struct Racer *);
    GamePlayer unk_D4[30];
    u8 unk_1394[32];
    u32 unk_13B4[8];
    u32 unk_13D4[8];
    u8 unk_13F4;
    u8 unk_13F5;
    u8 unk_13F6;
    u8 pad_13F7[0x1];
    u16 unk_13F8[5];
    u8 unk_1402;
    u8 unk_1403;
    u8 unk_1404;
    u8 unk_1405;
    u8 pad_1406[0x2];
    GameTaskVec3 unk_1408[5];
    GameTaskRecord unk_1444;
    u32 unk_1464;
    u8 unk_1468[4];
    u8 unk_146C;
    u8 unk_146D;
    u16 unk_146E;
    u8 unk_1470;
    u8 unk_1471;
    u8 unk_1472;
    u8 unk_1473;
    u32 unk_1474;
    u16 unk_1478[4];
    u32 unk_1480[4];
    s64 unk_1490;
    s64 unk_1498;
    s64 unk_14A0;
    u32 unk_14A8;
    u8 pad_14AC[0xC];
} Obj3C30;

CHECK_SIZE(GameTaskRecord, 0x20);
CHECK_SIZE(Obj3C30, 0x14B8);
CHECK_OFFSET(Obj3C30, unk_A8, 0xA8);
CHECK_OFFSET(Obj3C30, unk_D4, 0xD4);
CHECK_OFFSET(Obj3C30, unk_1394, 0x1394);
CHECK_OFFSET(Obj3C30, unk_1408, 0x1408);
CHECK_OFFSET(Obj3C30, unk_1444, 0x1444);
CHECK_OFFSET(Obj3C30, unk_1490, 0x1490);

/* the hook view reaches the hooks where Obj3C30 keeps them, on every target */
typedef char game_task_hooks_unk_A8[(LAYOUT_OFFSETOF(GameTaskHooks, unk_A8) == LAYOUT_OFFSETOF(Obj3C30, unk_A8)) ? 1 : -1];
typedef char game_task_hooks_unk_C4[(LAYOUT_OFFSETOF(GameTaskHooks, unk_C4) == LAYOUT_OFFSETOF(Obj3C30, unk_C4)) ? 1 : -1];
typedef char game_task_hooks_unk_CC[(LAYOUT_OFFSETOF(GameTaskHooks, unk_CC) == LAYOUT_OFFSETOF(Obj3C30, unk_CC)) ? 1 : -1];

void fn_1_3EF14(Obj3C30 *dst);

#endif
