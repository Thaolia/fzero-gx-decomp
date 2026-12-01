#include "types.h"

typedef struct AdxXpndParams {
    int channel_count;
    const signed char *input;
    int num_blocks;
    short *output_left;
    short *output_right;
} AdxXpndParams;

typedef struct AdxXpnd {
    int used;
    int index;
    int mode;
    int status;
    int num_decoded_blocks;
    AdxXpndParams params;
    short delay[2][2];
    short coefficients[2];
    short random_state;
    short random_multiplier;
    short random_increment;
    short reserved;
} AdxXpnd;

extern void fn_80046D94(int cutoff, int sample_rate, short *coefficient0, short *coefficient1);
extern void *memset(void *destination, int value, unsigned long size);
extern int fn_8004F55C(const signed char *input, int num_blocks, short *output, short delay[2],
                       short coefficient0, short coefficient1, short *random_state,
                       short random_multiplier, short random_increment);
extern int fn_8004EFA8(const signed char *input, int num_blocks, short *output_left,
                       short delay_left[2], short *output_right, short delay_right[2],
                       short coefficient0, short coefficient1, short *random_state,
                       short random_multiplier, short random_increment);

extern int lbl_8017E5B8;
#define ADXPD_MAX_HANDLES 16
extern AdxXpnd lbl_8017E5BC[ADXPD_MAX_HANDLES];
#ifndef __MWERKS__
/* dol/data/lbl_8017E5B8.c gives the PowerPC build its extent; elsewhere the table is typed here. */
AdxXpnd lbl_8017E5BC[ADXPD_MAX_HANDLES];
#endif

void ADXPD_ExecHndl(AdxXpnd *decoder) {
    if (decoder->status == 1) {
        decoder->status = 2;
    }
    if (decoder->status == 2) {
        if (decoder->params.channel_count == 1) {
            decoder->num_decoded_blocks = fn_8004F55C(
                decoder->params.input, decoder->params.num_blocks, decoder->params.output_left,
                decoder->delay[0], decoder->coefficients[0], decoder->coefficients[1],
                &decoder->random_state, decoder->random_multiplier, decoder->random_increment);
        } else {
            decoder->num_decoded_blocks = fn_8004EFA8(
                decoder->params.input, decoder->params.num_blocks, decoder->params.output_left,
                decoder->delay[0], decoder->params.output_right, decoder->delay[1],
                decoder->coefficients[0], decoder->coefficients[1], &decoder->random_state,
                decoder->random_multiplier, decoder->random_increment);
            if ((decoder->num_decoded_blocks % 2) == 1) {
                lbl_8017E5B8 = 1;
            }
        }
        decoder->status = 3;
    }
}

u32 fn_8004E190(AdxXpnd *decoder) {
    return decoder->num_decoded_blocks;
}

void fn_8004E198(AdxXpnd *decoder) {
    if (decoder->status != 3) {
        return;
    }
    decoder->status = 0;
}

void fn_8004E1B0(AdxXpnd *decoder) {
    decoder->status = 0;
    memset(decoder->delay, 0, sizeof(decoder->delay));
}

void fn_8004E1E4(AdxXpnd *decoder) {
    if (decoder->status != 0) {
        return;
    }
    decoder->num_decoded_blocks = 0;
    decoder->status = 1;
}

s32 fn_8004E204(AdxXpnd *decoder, const u16 *input, s32 blocks, s16 *left, s16 *right) {
    if (decoder->status == 0) {
        decoder->params.channel_count = 2;
        decoder->params.input = (const signed char *)input;
        decoder->params.num_blocks = blocks;
        decoder->params.output_left = left;
        decoder->params.output_right = right;
        return 1;
    }
    return 0;
}

s32 fn_8004E238(AdxXpnd *decoder, const u16 *input, s32 blocks, s16 *output) {
    if (decoder->status == 0) {
        decoder->params.channel_count = 1;
        decoder->params.input = (const signed char *)input;
        decoder->params.num_blocks = blocks;
        decoder->params.output_left = output;
        decoder->params.output_right = 0;
        return 1;
    }
    return 0;
}

u32 ADXPD_GetStat(AdxXpnd *decoder) {
    return decoder->status;
}

void fn_8004E278(AdxXpnd *decoder) {
    if ((uptr)decoder != 0) {
        decoder->used = 0;
        memset(decoder, 0, sizeof(AdxXpnd));
    }
}

void fn_8004E2B0(AdxXpnd *decoder, s16 *state, s16 *multiplier, s16 *increment) {
    *state = decoder->random_state;
    *multiplier = decoder->random_multiplier;
    *increment = decoder->random_increment;
}

void fn_8004E2CC(AdxXpnd *decoder, u32 state, u32 multiplier, u32 increment) {
    decoder->random_state = state;
    decoder->random_multiplier = multiplier;
    decoder->random_increment = increment;
}

struct fn_8004E2DC_Arg1 {
    u16 unk_0;
    u16 unk_2;
};
struct fn_8004E2DC_Arg2 {
    u16 unk_0;
    u16 unk_2;
};

void fn_8004E2DC(AdxXpnd *decoder, struct fn_8004E2DC_Arg1 *arg1,
                 struct fn_8004E2DC_Arg2 *arg2) {
    arg1->unk_0 = decoder->delay[0][0];
    arg2->unk_0 = decoder->delay[0][1];
    arg1->unk_2 = decoder->delay[1][0];
    arg2->unk_2 = decoder->delay[1][1];
}

void fn_8004E300(AdxXpnd *decoder, s16 *value_1, s16 *value_2) {
    decoder->delay[0][0] = value_1[0];
    decoder->delay[0][1] = value_2[0];
    decoder->delay[1][0] = value_1[1];
    decoder->delay[1][1] = value_2[1];
}

void fn_8004E324(AdxXpnd *decoder, u32 arg1, u32 arg2) {
    fn_80046D94(arg2, arg1, &decoder->coefficients[0], &decoder->coefficients[1]);
}

AdxXpnd *ADXPD_Create(void) {
    int index;
    AdxXpnd *candidate;
    AdxXpnd *decoder;
    candidate = lbl_8017E5BC;
    for (index = 0; index < ADXPD_MAX_HANDLES; candidate++, index++) {
        if (candidate->used == 0) {
            break;
        }
    }
    if (index == ADXPD_MAX_HANDLES) {
        return 0;
    }
    decoder = &lbl_8017E5BC[index];
    memset(decoder, 0, sizeof(*decoder));
    decoder->used = 1;
    decoder->index = index;
    decoder->mode = 0;
    decoder->status = 0;
    fn_80046D94(500, 44100, &decoder->coefficients[0], &decoder->coefficients[1]);
    memset(decoder->delay, 0, sizeof(decoder->delay));
    return decoder;
}

void fn_8004E4AC(void) {
    memset(lbl_8017E5BC, 0, sizeof(lbl_8017E5BC));
}
