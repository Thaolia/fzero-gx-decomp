/* PAL (GFZP01) sub-range fragment of dol/axfx/delay.c (lot 36): the USA source with PAL's GX layout (include/dolphin/gx/GXPriv.h, VERSION_GFZP01) and the functions of this run only. USA does not build this file. */
#include "types.h"
#include "version.h"

typedef struct AXFXDelaySrc {
    s32 *unk_0;
    s32 *unk_4;
    s32 *unk_8;
} AXFXDelaySrc;

typedef struct AXFXDelayElem {
    s32 unk_0;
    s32 unk_4;
} AXFXDelayElem;

typedef struct AXFXDelay {
    u32 unk_00;
    u32 unk_04;
    u32 unk_08;
    u32 unk_0C;
    u32 unk_10;
    u32 unk_14;
    s32 unk_18;
    s32 unk_1C;
    s32 unk_20;
    s32 unk_24;
    s32 unk_28;
    s32 unk_2C;
    uptr unk_30;
    uptr unk_34;
    uptr unk_38;
    u32 unk_3C;
    u32 unk_40;
    u32 unk_44;
    u32 unk_48;
    u32 unk_4C;
    u32 unk_50;
    u32 unk_54;
    u32 unk_58;
    u32 unk_5C;
} AXFXDelay;

extern void *(*lbl_801A64F8)(u32);
extern void (*lbl_801A64FC)(void *);
extern BOOL OSDisableInterrupts(void);
extern BOOL OSRestoreInterrupts(BOOL);

s32 fn_80025C70(AXFXDelay *arg0);

void fn_80025854(AXFXDelaySrc *arg0, AXFXDelay *arg1);

s32 fn_80025A24(AXFXDelay *arg0);

void fn_80025C28(AXFXDelay *state);

#pragma opt_propagation off
s32 fn_80025C70(AXFXDelay *arg0) {
    uptr v0;
    uptr v1;
    u32 t0;

    t0 = OSDisableInterrupts();
    v0 = arg0->unk_30;
    v1 = t0;
    if (v0 != 0) {
        v1 = v0;
        lbl_801A64FC((void *)v0);
    }
    if (arg0->unk_34 != 0) {
        lbl_801A64FC((void *)arg0->unk_34);
    }
    if (arg0->unk_38 != 0) {
        lbl_801A64FC((void *)arg0->unk_38);
    }
#if VERSION == VERSION_PAL
    arg0->unk_30 = 0;
    arg0->unk_34 = 0;
    arg0->unk_38 = 0;
#endif
    OSRestoreInterrupts(t0);
    return 1;
}
#pragma opt_propagation reset

#if VERSION == VERSION_PAL && !defined(__MWERKS__)
/* Host definitions of PAL's expanded high reverb (AXFXReverbHiExp, the fifth effect of PAL's AXFX): retail has them as asm in the auto unit that follows
 * this fragment (USA has no such effect), and dol/axfx/reverb_hi.c carries the same C under VERSION_PAL, but that unit is not compiled for PAL. The
 * bodies are those of reverb_hi.c; the delay-length table is the retail data object, private here. */
#include "sasnd/axfx_exp.h"

extern void *memset(void *, int, u32);
extern f32 fn_800885B8(f32, f32);

static const s32 fn_80026D0C_delays[10] = {0x6FD, 0x7CF, 0x91D, 0x1B1, 0x95, 0x2F, 0x49, 0x43, 0x47, 0};

static inline s32 exp_delay_alloc(AXFXExpDelay *d, s32 n) {
    s32 size = n * 4;

    d->size = size;
    d->buf = lbl_801A64F8(size);
    if (d->buf == NULL) {
        return 0;
    }
    memset(d->buf, 0, size);
    d->val = 0.0f;
    d->rpos = d->wpos - (n >> 1) * 4;
    while (d->rpos < 0) {
        d->rpos += d->size;
    }
    d->wpos = 0;
    d->rpos = 0;
    return 1;
}

static inline void exp_delay_set(AXFXExpDelay *d, s32 len) {
    d->rpos = d->wpos - len * 4;
    while (d->rpos < 0) {
        d->rpos += d->size;
    }
}

s32 fn_80026D0C(AXFXReverbHiExp *r, f32 coloration, f32 time, f32 mix, f32 damping, f32 predelay) {
    u8 i;
    u8 j;
    u8 k;
    f32 rate;

    if (coloration < 0.0f || coloration > 1.0f || time < 0.01f || time > 10.0f || mix < 0.0f || mix > 1.0f ||
        damping < 0.0f || damping > 1.0f || predelay < 0.0f || predelay > 0.1f) {
        return 0;
    }

    memset(r, 0, sizeof(AXFXReverbHiExp));
    rate = 32000.0f * time;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            if (!exp_delay_alloc(&r->comb[i * 3 + j], fn_80026D0C_delays[j] + 2)) {
                fn_80027788(r);
                return 0;
            }
            exp_delay_set(&r->comb[i * 3 + j], fn_80026D0C_delays[j]);
            r->gain[i * 3 + j] = fn_800885B8(10.0f, (fn_80026D0C_delays[j] * -3) / rate);
        }
        for (j = 0; j < 2; j++) {
            if (!exp_delay_alloc(&r->ap[i * 3 + j], fn_80026D0C_delays[3 + j] + 2)) {
                fn_80027788(r);
                return 0;
            }
            exp_delay_set(&r->ap[i * 3 + j], fn_80026D0C_delays[3 + j]);
        }
        if (!exp_delay_alloc(&r->ap[i * 3 + 2], fn_80026D0C_delays[5 + i] + 2)) {
            fn_80027788(r);
            return 0;
        }
        exp_delay_set(&r->ap[i * 3 + 2], fn_80026D0C_delays[5 + i]);
        r->lp[i] = 0.0f;
    }

    r->coloration = coloration;
    r->mix = mix;
    r->damping = damping;
    if (r->damping < 0.05f) {
        r->damping = 0.05f;
    }
    r->damping = 1.0f - (0.05f + (f32)(0.8f * r->damping));

    if (0.0f != predelay) {
        r->preLen = (32000.0f * predelay);
        for (k = 0; k < 4; k++) {
            r->preBuf[k] = lbl_801A64F8(r->preLen * 4);
            if (r->preBuf[k] == NULL) {
                fn_80027788(r);
                return 0;
            }
            memset(r->preBuf[k], 0, r->preLen * 4);
            r->prePos[k] = r->preBuf[k];
        }
    } else {
        r->preLen = 0;
        r->prePos[0] = 0;
        r->preBuf[0] = 0;
        r->prePos[1] = 0;
        r->preBuf[1] = 0;
        r->prePos[2] = 0;
        r->preBuf[2] = 0;
        r->prePos[3] = 0;
        r->preBuf[3] = 0;
    }
    return 1;
}

static f32 fn_8002727C_tap(AXFXExpDelay *d, f32 in) {
    f32 out;

    *(f32 *)(d->buf + d->wpos) = in;
    out = *(f32 *)(d->buf + d->rpos);
    d->wpos += 4;
    if (d->wpos == d->size) {
        d->wpos = 0;
    }
    d->rpos += 4;
    if (d->rpos == d->size) {
        d->rpos = 0;
    }
    return out;
}

/* Retail stores the advanced predelay cursor to preBuf[channel] + 0x244 instead of prePos[channel] (as USA's
 * reverb does): the cursor never moves, every sample swaps through the same slot, and the stray store is not kept. */
void fn_8002727C(uptr input_addr, uptr rv_addr, u32 channel) {
    s32 *input = (s32 *)input_addr;
    AXFXReverbHiExp *rv = (AXFXReverbHiExp *)rv_addr;
    AXFXExpDelay *comb = &rv->comb[channel * 3];
    AXFXExpDelay *ap = &rv->ap[channel * 3];
    f32 *gain = &rv->gain[channel * 3];
    f32 coef = rv->coloration;
    f32 damp = rv->damping;
    f32 wet = rv->mix * 0.6f;
    f32 dry = 0.6f - wet;
    f32 lp = rv->lp[channel];
    f32 *pre;
    f32 x;
    f32 in;
    f32 y;
    f32 t;
    s32 i;
    s32 k;

    for (i = 0; i < 160; i++) {
        x = (f32)input[i];
        in = x;
        if (rv->preLen != 0) {
            pre = rv->prePos[channel];
            in = *pre;
            *pre = x;
        }
        for (k = 0; k < 3; k++) {
            comb[k].val = fn_8002727C_tap(&comb[k], gain[k] * comb[k].val + in);
        }
        t = comb[0].val + comb[1].val + comb[2].val;

        for (k = 0; k < 2; k++) {
            y = coef * ap[k].val + t;
            t = ap[k].val - coef * y;
            ap[k].val = fn_8002727C_tap(&ap[k], y);
        }

        t *= 0.3f;
        t = damp * lp + t;
        lp = t;

        y = coef * ap[2].val + t;
        t = ap[2].val - coef * y;
        ap[2].val = fn_8002727C_tap(&ap[2], y);

        input[i] = (s32)(wet * t + dry * x);
    }
    rv->lp[channel] = lp;
}

void fn_80027788(AXFXReverbHiExp *r) {
    u8 i;

    for (i = 0; i < 12; i++) {
        if (r->ap[i].buf != NULL) {
            lbl_801A64FC(r->ap[i].buf);
            r->ap[i].buf = NULL;
        }
    }
    for (i = 0; i < 12; i++) {
        if (r->comb[i].buf != NULL) {
            lbl_801A64FC(r->comb[i].buf);
            r->comb[i].buf = NULL;
        }
    }
    if (r->preLen != 0) {
        for (i = 0; i < 4; i++) {
            if (r->preBuf[i] != NULL) {
                lbl_801A64FC(r->preBuf[i]);
                r->preBuf[i] = NULL;
            }
        }
    }
}

s32 fn_800278AC(SndFx4 *fx) {
    s32 result;
    BOOL old;

    old = OSDisableInterrupts();
    fx->active = 0;
    result = fn_80026D0C(&fx->rv, fx->coloration, fx->time, fx->mix, fx->damping, fx->predelay);
    OSRestoreInterrupts(old);
    return result;
}

s32 fn_80027918(SndFx4 *fx) {
    BOOL old;

    old = OSDisableInterrupts();
    fn_80027788(&fx->rv);
    OSRestoreInterrupts(old);
    return 1;
}

void fn_80027964(AXFXExpBuf *buf, SndFx4 *fx) {
    if (!fx->active) {
        fn_8002727C((uptr)buf->left, (uptr)fx, 0);
        fn_8002727C((uptr)buf->right, (uptr)fx, 1);
        fn_8002727C((uptr)buf->surLeft, (uptr)fx, 2);
        fn_8002727C((uptr)buf->surRight, (uptr)fx, 3);
    }
}
#endif
