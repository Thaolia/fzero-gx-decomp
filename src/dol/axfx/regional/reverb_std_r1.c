/* PAL (GFZP01) sub-range fragment of dol/axfx/reverb_std.c: the USA source without the functions PAL compiles differently or that need a device (fn_800244C8, fn_800248D4, fn_80024C88, fn_80024D84, fn_80024DF0). USA does not build this file. */
#include "types.h"
#include "version.h"
#include <dolphin/os.h>

typedef struct Fn800244C8_DelayLine {
    s32 in_point;
    s32 out_point;
    s32 length;
    f32 *inputs;
    f32 last_output;
} Fn800244C8_DelayLine;

typedef struct Fn800244C8_ReverbStd {
    Fn800244C8_DelayLine all_pass[6];
    Fn800244C8_DelayLine comb[6];
    f32 all_pass_coef;
    f32 comb_coef[6];
    f32 lp_last_out[3];
    f32 level;
    f32 damping;
    s32 pre_delay_time;
    f32 *pre_delay_line[3];
    f32 *pre_delay_ptr[3];
} Fn800244C8_ReverbStd;

extern void *memset(void *, int, u32);
extern void *(*lbl_801A64F8)(u32);
extern f32 fn_800885B8(f32 x, f32 y);
extern u32 lbl_80128180[4];

static inline void fn_800244C8_SetDelay(Fn800244C8_DelayLine *dl, s32 lag) {
    dl->out_point = dl->in_point - lag * sizeof(f32);
    while (dl->out_point < 0) {
        dl->out_point += dl->length;
    }
}

#if VERSION == VERSION_PAL
/* PAL's DLcreate fails when the allocator returns NULL (USA's does not check). */
static inline BOOL fn_800244C8_Create(Fn800244C8_DelayLine *dl, s32 len) {
    dl->length = len * sizeof(f32);
    dl->inputs = lbl_801A64F8(len * sizeof(f32));
    if (dl->inputs == NULL) {
        return FALSE;
    }
    memset(dl->inputs, 0, len * sizeof(f32));
    dl->last_output = 0.0f;
    fn_800244C8_SetDelay(dl, len >> 1);
    dl->in_point = 0;
    dl->out_point = 0;
    return TRUE;
}

extern void fn_80024C88(Fn800244C8_ReverbStd *rv);
#else
static inline void fn_800244C8_Create(Fn800244C8_DelayLine *dl, s32 len) {
    dl->length = len * sizeof(f32);
    dl->inputs = lbl_801A64F8(len * sizeof(f32));
    memset(dl->inputs, 0, len * sizeof(f32));
    dl->last_output = 0.0f;
    fn_800244C8_SetDelay(dl, len >> 1);
    dl->in_point = 0;
    dl->out_point = 0;
}
#endif

#if VERSION == VERSION_PAL
BOOL fn_800244C8(Fn800244C8_ReverbStd *rv, f32 coloration, f32 time, f32 mix, f32 damping, f32 predelay);
#else
BOOL fn_800244C8(Fn800244C8_ReverbStd *rv, f32 coloration, f32 time, f32 mix, f32 damping, f32 predelay) {
    u8 i;
    u8 k;

    if (coloration < 0.0f || coloration > 1.0f || time < 0.01f || time > 10.0f || mix < 0.0f || mix > 1.0f ||
        damping < 0.0f || damping > 1.0f || predelay < 0.0f || predelay > 0.1f) {
        return FALSE;
    }

    memset(rv, 0, sizeof(Fn800244C8_ReverbStd));
    for (k = 0; k < 3; k++) {
        for (i = 0; i < 2; i++) {
            fn_800244C8_Create(&rv->comb[i + k * 2], lbl_80128180[i] + 2);
            fn_800244C8_SetDelay(&rv->comb[i + k * 2], lbl_80128180[i]);
            rv->comb_coef[i + k * 2] = fn_800885B8(10.0f, (s32)(lbl_80128180[i] * -3) / (32000.0f * time));
        }
        for (i = 0; i < 2; i++) {
            fn_800244C8_Create(&rv->all_pass[i + k * 2], lbl_80128180[i + 2] + 2);
            fn_800244C8_SetDelay(&rv->all_pass[i + k * 2], lbl_80128180[i + 2]);
        }
        rv->lp_last_out[k] = 0.0f;
    }

    rv->all_pass_coef = coloration;
    rv->level = mix;
    rv->damping = damping;
    if (rv->damping < 0.05f) {
        rv->damping = 0.05f;
    }
    rv->damping = 1.0f - (0.05f + 0.8f * rv->damping);

    if (predelay != 0.0f) {
        rv->pre_delay_time = 32000.0f * predelay;
        for (k = 0; k < 3; k++) {
            rv->pre_delay_line[k] = lbl_801A64F8(rv->pre_delay_time << 2);
            memset(rv->pre_delay_line[k], 0, rv->pre_delay_time << 2);
            rv->pre_delay_ptr[k] = rv->pre_delay_line[k];
        }
    } else {
        rv->pre_delay_time = 0;
        for (k = 0; k < 3; k++) {
            rv->pre_delay_ptr[k] = NULL;
            rv->pre_delay_line[k] = NULL;
        }
    }
    return TRUE;
}
#endif

typedef struct Fn80024D84_ReverbStdParam {
    Fn800244C8_ReverbStd rv;
    u8 active;
    f32 coloration;
    f32 mix;
    f32 time;
    f32 damping;
    f32 predelay;
} Fn80024D84_ReverbStdParam;

extern void (*lbl_801A64FC)(void *);
extern const f32 lbl_801A6FE8;
extern const f32 lbl_801A6FEC;
extern const f64 lbl_801A6FF0;

/* Dolphin SDK axfx/reverb_std.c: the per-frame reverb kernel is a CodeWarrior asm function
 * in the original (hand-scheduled FPR code with its own stmw/stfd frame and the 2^52
 * int-to-float bias); the rest is C. */
#ifdef __MWERKS__
void fn_800248D4(s32 *input, Fn800244C8_ReverbStd *rv);
#else
/* Reads one sample of a delay line and writes the next input after it: positions are byte
   offsets into `inputs`, wrapping at `length`. */
static f32 fn_800248D4_tap(Fn800244C8_DelayLine *dl, f32 in) {
    f32 out;

    *(f32 *)((u8 *)dl->inputs + dl->in_point) = in;
    out = *(f32 *)((u8 *)dl->inputs + dl->out_point);
    dl->in_point += 4;
    if (dl->in_point == dl->length) {
        dl->in_point = 0;
    }
    dl->out_point += 4;
    if (dl->out_point == dl->length) {
        dl->out_point = 0;
    }
    return out;
}

/* One 160-sample frame of each of the three channels, stored one after the other in `input`:
   optional predelay, two parallel combs, an all-pass, the damping low-pass, a second all-pass,
   then the wet/dry mix, truncated back to integers in place. */
void fn_800248D4(s32 *input, Fn800244C8_ReverbStd *rv) {
    f32 coef = rv->all_pass_coef;
    f32 damping = rv->damping;
    f32 wet = rv->level * 0.6f;
    f32 dry = 0.6f - wet;
    Fn800244C8_DelayLine *comb;
    Fn800244C8_DelayLine *ap;
    f32 *pre;
    f32 lp;
    f32 x;
    f32 in;
    f32 y;
    f32 t;
    s32 ch;
    s32 i;

    for (ch = 0; ch < 3; ch++) {
        comb = &rv->comb[ch * 2];
        ap = &rv->all_pass[ch * 2];
        lp = rv->lp_last_out[ch];
        pre = rv->pre_delay_ptr[ch];
        for (i = 0; i < 160; i++, input++) {
            x = (f32)*input;
            in = x;
            if (rv->pre_delay_time != 0) {
                in = *pre;
                *pre++ = x;
                if (pre == rv->pre_delay_line[ch] + (rv->pre_delay_time - 1)) {
                    pre = rv->pre_delay_line[ch];
                }
            }
            comb[0].last_output = fn_800248D4_tap(&comb[0], rv->comb_coef[ch * 2] * comb[0].last_output + in);
            comb[1].last_output = fn_800248D4_tap(&comb[1], rv->comb_coef[ch * 2 + 1] * comb[1].last_output + in);
            t = comb[0].last_output + comb[1].last_output;

            y = coef * ap[0].last_output + t;
            t = ap[0].last_output - coef * y;
            ap[0].last_output = fn_800248D4_tap(&ap[0], y);

            t *= 0.3f;
            t = damping * lp + t;
            lp = t;

            y = coef * ap[1].last_output + t;
            t = ap[1].last_output - coef * y;
            ap[1].last_output = fn_800248D4_tap(&ap[1], y);

            *input = (s32)(wet * t + dry * x);
        }
        rv->lp_last_out[ch] = lp;
        rv->pre_delay_ptr[ch] = pre;
    }
}
#endif

#if VERSION == VERSION_PAL
void fn_80024C88(Fn800244C8_ReverbStd *rv);
#else
void fn_80024C88(Fn800244C8_ReverbStd *rv) {
    u8 i;

    for (i = 0; i < 6; i++) {
        lbl_801A64FC(rv->all_pass[i].inputs);
    }
    for (i = 0; i < 6; i++) {
        lbl_801A64FC(rv->comb[i].inputs);
    }
    if (rv->pre_delay_time != 0) {
        for (i = 0; i < 3; i++) {
            lbl_801A64FC(rv->pre_delay_line[i]);
        }
    }
}
#endif

BOOL fn_80024D84(Fn80024D84_ReverbStdParam *reverb);

BOOL fn_80024DF0(Fn80024D84_ReverbStdParam *reverb);

void fn_80024E3C(s32 **buffer, Fn80024D84_ReverbStdParam *reverb) {
    if (reverb->active == 0) {
        fn_800248D4(*buffer, &reverb->rv);
    }
}
