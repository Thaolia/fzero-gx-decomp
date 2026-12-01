#include "types.h"


/* --- dol/fn_800433A4.c --- */
struct AhxAdxDecoder;
struct AhxPlayer;

extern void (*lbl_8017A280[])(struct AhxAdxDecoder *);

void fn_800433A4(void *arg0) {
    lbl_8017A280[0](arg0);
}

/* --- dol/fn_800433D0.c --- */
struct fn_800433D0_Arg0 {
    u8 pad_0[0xB4];
    s32 unk_B4;
    s32 unk_B8;
};

void fn_800433D0(struct fn_800433D0_Arg0 *arg0, s32 value) {
    arg0->unk_B4 = value;
    arg0->unk_B8 = value / 96;
}

/* --- dol/fn_800433F4.c --- */
/* --- dol/fn_800433F4.c --- */
extern void (*lbl_8017A284[])(struct AhxPlayer *, void *);

struct fn_800433F4_Arg0 {
    u8 pad_0[0xB0];
    struct AhxPlayer *player;
};

void fn_800433F4(struct fn_800433F4_Arg0 *arg0, void *arg1) {
    struct AhxPlayer *player;

    player = arg0->player;
    if (player != 0) {
        lbl_8017A284[0](player, arg1);
    }
}
