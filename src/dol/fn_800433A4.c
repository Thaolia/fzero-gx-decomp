#include "types.h"
#include "adx/adx_bsc.h"


/* --- dol/fn_800433A4.c --- */
struct AhxAdxDecoder;
struct AhxPlayer;

extern void (*lbl_8017A280[])(struct AhxAdxDecoder *);

void fn_800433A4(void *arg0) {
    lbl_8017A280[0](arg0);
}

/* --- dol/fn_800433D0.c --- */
void fn_800433D0(AdxBasicDecoderExt *arg0, s32 value) {
    arg0->ahx_max_decoded_samples = value;
    arg0->ahx_max_decoded_blocks = value / 96;
}

/* --- dol/fn_800433F4.c --- */
/* --- dol/fn_800433F4.c --- */
extern void (*lbl_8017A284[])(struct AhxPlayer *, void *);

void fn_800433F4(AdxBasicDecoderExt *arg0, void *arg1) {
    struct AhxPlayer *player;

    player = (struct AhxPlayer *)arg0->ahx_decoder;
    if (player != 0) {
        lbl_8017A284[0](player, arg1);
    }
}
