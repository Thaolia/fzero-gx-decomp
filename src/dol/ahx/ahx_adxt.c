#include "types.h"
#include "fzgx_layout.h"
#include "adx/adx_bsc.h"

typedef struct AhxPlayer AhxPlayer;

/* The decoder of an ADXT object (adx_bsc.c's), as far as the AHX hooks use it. */
typedef AdxBasicDecoderExt AhxAdxDecoder;

typedef struct AhxAdxSjd {
    u8 pad_0[4];
    AhxAdxDecoder *decoder;
} AhxAdxSjd;

typedef struct AhxAdxt {
    u8 pad_0[4];
    AhxAdxSjd *sjd;
#if FZGX_RETAIL_LAYOUT
    u8 pad_8[8];
    void *input;
    u8 pad_14[4];
    u8 output[1];
#else
    /* ADXTHandle's host offsets: its SJ pointers widen */
    u8 pad_10[0x10];
    void *input;
    u8 pad_28[8];
    u8 output[1];
#endif
} AhxAdxt;

typedef void (*AhxAdxtHook)(AhxAdxt *adxt);

extern AhxAdxtHook lbl_8017E58C;
extern void (*lbl_8017A280[1])(AhxAdxDecoder *);
extern void (*lbl_8017A284[1])(AhxPlayer *, void *);

extern void ADXT_Stop(AhxAdxt *adxt);
extern void fn_80047464(const char *, const char *);
extern void fn_8004EBB4(void);
extern void fn_8004EBD4(void);
extern u32 fn_80053EA0(AhxPlayer *);
extern u32 fn_80053EA8(AhxPlayer *);
extern void fn_80053EB0(AhxPlayer *);
extern void fn_800541EC(AhxPlayer *);
extern void fn_80054224(AhxPlayer *);
extern void fn_800542B4(AhxPlayer *, void *);
extern int fn_800542BC(AhxPlayer *);
extern void fn_800542C8(AhxPlayer *);
extern AhxPlayer *fn_80054354(void *, s32, void *, void *, u32);
extern s32 fn_800545B0(void);
extern s32 fn_80054608(void);

void fn_80051CC0(AhxAdxDecoder *decoder) {
    s32 i;
    AhxPlayer *player;

    fn_8004EBD4();
    player = (AhxPlayer *)decoder->ahx_decoder;
    if (fn_800542BC(player) == 0) {
        decoder->base.total_decoded_samples = 0;
        fn_800541EC(player);
    }
    if (decoder->base.status == 1) {
        decoder->base.total_decoded_samples = 0;
        fn_80054224(player);
        decoder->base.status = 2;
    } else if (decoder->base.status == 2) {
        for (i = 0; i < decoder->ahx_max_decoded_blocks; i++) {
            fn_80053EB0(player);
        }
        decoder->base.decoded_samples = fn_80053EA0(player) - decoder->base.total_decoded_samples;
        decoder->base.total_decoded_samples += decoder->base.decoded_samples;
        decoder->base.decoded_data_length = fn_80053EA8(player);
        if (fn_800542BC(player) == 3) {
            fn_800541EC(player);
            decoder->base.status = 0;
        }
    }
    fn_8004EBB4();
}

void fn_80051DC4(AhxAdxt *adxt) {
    AhxAdxDecoder *decoder;
    AhxPlayer *player;

    ADXT_Stop(adxt);
    decoder = adxt->sjd->decoder;
    player = (AhxPlayer *)decoder->ahx_decoder;
    if (player != 0) {
        fn_8004EBD4();
        fn_800541EC(player);
        fn_800542C8(player);
        decoder->ahx_decoder = 0;
        fn_8004EBB4();
        fn_800545B0();
    }
}

void fn_80051E30(AhxAdxt *adxt) {
    if (lbl_8017E58C != 0) {
        lbl_8017E58C(adxt);
    }
}

void fn_80051E64(AhxAdxt *adxt, void *work, u32 size) {
    AhxAdxSjd *sjd;
    AhxAdxDecoder *decoder;
    void *input;
    AhxPlayer *player;

    ADXT_Stop(adxt);
    if (lbl_8017E58C != 0) {
        lbl_8017E58C(adxt);
    }
    fn_80054608();
    sjd = adxt->sjd;
    input = adxt->input;
    decoder = sjd->decoder;
    fn_8004EBD4();
    player = fn_80054354(input, 1, adxt->output, work, size);
    if (player == 0) {
        fn_80047464("E1052501 ADXT_AttachAHX", "can not attach AHX.");
    } else {
        decoder->ahx_decoder = player;
        lbl_8017E58C = fn_80051DC4;
        lbl_8017A280[0] = fn_80051CC0;
        lbl_8017A284[0] = fn_800542B4;
        fn_8004EBB4();
    }
}
