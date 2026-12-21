/* PAL (GFZP01) sub-range fragment of dol/sasnd/sasnd_core.c (lot 42): the USA source with the functions of this run only (PAL spellings, if any, from the lot spec). USA does not build this file. */
#pragma section code_type ".fzgxpool"
#pragma section code_type ".text"
#include "sasnd/sasnd.h"
#include "sasnd/sasnd_api.h"
#include "sasnd/axfx_exp.h"
#include "dolphin/ax.h"
#include "dolphin/types.h"
#include "dolphin/hw_regs.h"
#include "sdk_addresses.h"
#include "dolphin/dvd.h"
#include "dolphin/ar.h"
#include "fzgx_endian.h"
#pragma use_lmw_stmw on

#ifndef __MWERKS__
#include "dolphin/axart.h"

/* The articulators a voice embeds are the AXART library's own types (M-126): every payload word and
 * the end of the last one lie where the library puts them, on retail's 32-bit layout and on the host's. */
#define SND_ART_AT(T, art, member, field) \
    typedef char LAYOUT_CHECK_JOIN(snd_art_, __LINE__) \
        [(LAYOUT_OFFSETOF(SndVoice, member) - LAYOUT_OFFSETOF(SndVoice, art) == LAYOUT_OFFSETOF(T, field)) ? 1 : -1]
SND_ART_AT(AXART_PITCH, unk_70, unk_78, cents);
SND_ART_AT(AXART_VOLUME, unk_7C, volDelta, attenuation);
SND_ART_AT(AXART_PANNING, unk_88, unk_90, pan);
SND_ART_AT(AXART_PANNING, unk_88, unk_91, span);
SND_ART_AT(AXART_AUXA_VOLUME, unk_94, unk_9C, attenuation);
SND_ART_AT(AXART_AUXB_VOLUME, unk_A0, unk_A8, attenuation);
SND_ART_AT(AXART_VOLUME_ENV, unk_AC, unk_B4, delta);
SND_ART_AT(AXART_VOLUME_ENV, unk_AC, unk_B8, target);
SND_ART_AT(AXART_VOLUME_ENV, unk_AC, unk_BC, attenuation);
SND_ART_AT(AXART_PITCH_MOD, unk_C0, unk_C8, lfo);
SND_ART_AT(AXART_PITCH_MOD, unk_C0, unk_E8, cents);
SND_ART_AT(AXART_VOLUME_MOD, unk_EC, unk_F4, lfo);
SND_ART_AT(AXART_VOLUME_MOD, unk_EC, volEnv, attenuation);
typedef char snd_art_slots[(sizeof(((SndVoice *)0)->unk_70) == sizeof(AXART_ART) &&
                            sizeof(((SndVoice *)0)->unk_C8) == sizeof(AXART_LFO) &&
                            sizeof(((SndVoice *)0)->env) >= sizeof(AXART_SOUND)) ? 1 : -1];
#define SND_ART_END(T, art, next) \
    typedef char LAYOUT_CHECK_JOIN(snd_art_end_, __LINE__) \
        [(LAYOUT_OFFSETOF(SndVoice, art) + sizeof(T) <= LAYOUT_OFFSETOF(SndVoice, next)) ? 1 : -1]
SND_ART_END(AXART_PITCH, unk_70, unk_7C);
SND_ART_END(AXART_VOLUME, unk_7C, unk_88);
SND_ART_END(AXART_PANNING, unk_88, unk_94);
SND_ART_END(AXART_AUXA_VOLUME, unk_94, unk_A0);
SND_ART_END(AXART_AUXB_VOLUME, unk_A0, unk_AC);
SND_ART_END(AXART_VOLUME_ENV, unk_AC, unk_C0);
SND_ART_END(AXART_PITCH_MOD, unk_C0, unk_EC);
typedef char snd_art_last[(LAYOUT_OFFSETOF(SndVoice, unk_EC) + sizeof(AXART_VOLUME_MOD) <= sizeof(SndVoice)) ? 1 : -1];
#endif

/* the AX voice block read by the sequencer tick */
typedef struct SndAxVoice {
    u8 pad_0[0x146];
    u16 state;
} SndAxVoice;

/* sound bank file header: magics "gcax" and "DTPK" at +0x0, "TBLD" at +0xA4 */
typedef struct SndFileHeader {
    u32 unk_0;
    u32 unk_4;
    u32 unk_8;
    u8 pad_C[0x98];
    u32 unk_A4;
    u8 pad_A8[4];
    u32 unk_AC;
    u8 pad_B0[0x10];
    u32 unk_C0;
    u32 unk_C4;
    u8 pad_C8;
    u8 unk_C9;
    u8 pad_CA[2];
    u8 unk_CC;
    u8 unk_CD;
    u8 pad_CE[2];
    u32 unk_D0;
    u32 unk_D4;
} SndFileHeader;

/* the block after the TBLD data: magic "PCMD" at +0x4 */
typedef struct SndFileChunk {
    u32 unk_0;
    u32 unk_4;
    u8 pad_8[4];
    u32 unk_C;
    u8 pad_10[0x10];
    u32 unk_20;
} SndFileChunk;

extern BOOL OSDisableInterrupts(void);
extern BOOL OSRestoreInterrupts(BOOL);
extern u32 OSGetTick(void);
extern BOOL DVDOpen(char *, DVDFileInfo *);
extern s32 DVDReadPrio(DVDFileInfo *, void *, s32, s32, s32);
extern BOOL DVDClose(DVDFileInfo *);
extern void DCInvalidateRange(void *, u32);
extern void *memcpy(void *dst, const void *src, unsigned long n);
extern int sprintf(char *, const char *, ...);
extern double floor(double);
extern void *fn_80008E34(u32, u32);
extern void fn_80008E5C(u32, void *);
extern u32 fn_80024378(void *);
extern u32 fn_80024DF0(void *);
extern s32 fn_800253F0(void *);
extern s16 fn_80025C70(void *);
extern void fn_80026D90(void *, s32);
extern s32 fn_80026DB8(void *);
extern void fn_8005CBF4(u32);
extern void fn_8005FCD8(u32);
extern void fn_8005FDE0(u32);
extern u32 fn_8006060C(u32);
extern void fn_800622B0(void);
extern void fn_800631EC(void);
extern void fn_80064D4C(u8 channel, u8 kind);
extern void fn_800657F4(u8);
extern s32 fn_80069CE4(u32, s32, s16);
extern void fn_8006A1F8(void);

extern u32 lbl_801A6410;
#if VERSION == VERSION_PAL
SndFx4 lbl_801964A8; /* the fifth effect: aux A only */
#endif
SndFx3 lbl_801932A8;
SndFx3 lbl_80193308;
SndFx2 lbl_80193368;
SndFx2 lbl_80193404;
SndFx1 lbl_801934A0;
SndFx1 lbl_80193680;
SndFx0 lbl_80193860;
SndFx0 lbl_801939B4;
ARQRequest lbl_80193B08;
ARQRequest lbl_80193B28;
SndState lbl_80193B48;
SndState *lbl_801A6C80;
volatile s32 lbl_801A6C7C; /* Updated asynchronously by the ARQ callback while polling. */
BOOL lbl_801A6C78;
static const char lbl_80092BD8[] = "\nsasnd Ver 1.13h Build:Jul  1 2003 21:06:15\n";
static const char lbl_80092C08[] = "Cannot open %s";
static const char lbl_80092C18[] = "Not Sound Allocation Size %d";
static const u16 lbl_80092C38[132] = {
    0xA3D7, 0x6D3A, 0x51EB, 0x4189, 0x369D, 0x2ECF, 0x28F5, 0x2468, 0x20C4, 0x1DCA, 0x1B4E, 0x1934,
    0x1767, 0x15D8, 0x147A, 0x1346, 0x1234, 0x113F, 0x1062, 0x0F9A, 0x0EE5, 0x0E3F, 0x0DA7, 0x0D1B,
    0x0C9A, 0x0C22, 0x0BB3, 0x0B4C, 0x0AEC, 0x0A92, 0x0A3D, 0x09EE, 0x09A3, 0x095C, 0x091A, 0x08D8,
    0x089F, 0x0866, 0x0831, 0x07EE, 0x07CD, 0x079E, 0x0772, 0x0748, 0x071F, 0x06F8, 0x06D3, 0x06AF,
    0x068D, 0x066C, 0x064D, 0x062E, 0x0611, 0x05F5, 0x05D9, 0x05BF, 0x05A6, 0x058D, 0x0576, 0x055F,
    0x0549, 0x0533, 0x051E, 0x050A, 0x04F7, 0x04E4, 0x04D1, 0x04BF, 0x04AE, 0x049D, 0x048D, 0x047D,
    0x046D, 0x045E, 0x044F, 0x0441, 0x0433, 0x0425, 0x0418, 0x040B, 0x03FF, 0x03F2, 0x03E6, 0x03DA,
    0x03CF, 0x03C4, 0x03B9, 0x03AE, 0x03A4, 0x0399, 0x038F, 0x0386, 0x037C, 0x0373, 0x0369, 0x0360,
    0x0357, 0x034F, 0x0346, 0x033E, 0x0336, 0x032E, 0x0326, 0x031E, 0x0317, 0x030F, 0x0308, 0x0301,
    0x02FA, 0x02F3, 0x02EC, 0x02E6, 0x02DF, 0x02D9, 0x02D3, 0x02CC, 0x02C6, 0x02C0, 0x02BB, 0x02B5,
    0x02AF, 0x02AA, 0x02A4, 0x029F, 0x0299, 0x0294, 0x028F, 0x028A, 0x0000, 0x0000, 0x0000, 0x0000
};
/* 4,200 signed 16-bit samples of concatenated oscillator waveforms: a 64-sample sine cycle at the
 * start, a sawtooth ramp at +0x440, noise, and a constant tail. It is copied to ARAM at init. */
static const s16 lbl_80092D40[4200] = {
#include "sasnd/wave_table.inc"
};
const char *const lbl_801A7328 = lbl_80092BD8;
extern u8 lbl_801A6608[8];

void fn_80065AC4(uptr request);
void fn_80065AD0(uptr request);
s32 fn_80065B08(uptr arg0);
void fn_80068EB4(void);
void fn_800692A4(u32 arg0);
void fn_8006953C(u32 cmd);

#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool")
static void fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
#if VERSION == VERSION_PAL
    s = *(u8 *)&lbl_801964A8;
#endif
    s = *(u8 *)&lbl_801932A8;
    s = *(u8 *)&lbl_80193308;
    s = *(u8 *)&lbl_80193368;
    s = *(u8 *)&lbl_80193404;
    s = *(u8 *)&lbl_801934A0;
    s = *(u8 *)&lbl_80193680;
    s = *(u8 *)&lbl_80193860;
    s = *(u8 *)&lbl_801939B4;
    s = *(u8 *)&lbl_80193B08;
    s = *(u8 *)&lbl_80193B28;
    s = *(u8 *)&lbl_80193B48;
}
#pragma section code_type ".text"

__declspec(section ".fzgxpool")
static inline s32 QueuePush(u32 value) {
    s32 status = 0;

    if (lbl_801A6C80->busy != 0) {
        status = -3;
    } else {
        lbl_801A6C80->busy = -1;
        if ((value & 0x80000000) == 0) {
            status = -2;
        } else {
            BOOL enabled;
            enabled = OSDisableInterrupts();
            lbl_801A6C78 = enabled;
            if (lbl_801A6C80->inCount < 64 && lbl_801A6C80->inQueue[lbl_801A6C80->inWrite] == 0) {
                lbl_801A6C80->inQueue[lbl_801A6C80->inWrite] = value;
                lbl_801A6C80->inWrite = (lbl_801A6C80->inWrite + 1) & 0x3F;
                lbl_801A6C80->inCount = lbl_801A6C80->inCount + 1;
            } else {
                status = -1;
            }
            OSRestoreInterrupts(lbl_801A6C78);
        }
        lbl_801A6C80->busy = 0;
    }
    return status;
}

__declspec(section ".fzgxpool")
s32 fn_800658B4(s32 arg0, u32 arg1) {
    s32 status;
    u32 lab_t0;
    switch (arg0) {
    case 0xA4000000:
        lab_t0 = (arg1 & 0x7F00) - 0x5B900000;
        status = QueuePush(lab_t0);
        if (status != 0) {
            return status;
        }
        arg1 = ((arg1 & 0x7F) << 8) - 0x5C000000;
        break;
    default:
        return -2;
    }
    return QueuePush(arg1);
}

__declspec(section ".fzgxpool")
void fn_80065A7C(u32 arg0) {
    if (lbl_801A6C80->outCount >= 0x40) {
        return;
    }
    lbl_801A6C80->outQueue[lbl_801A6C80->outWrite] = arg0;
    lbl_801A6C80->outWrite = (lbl_801A6C80->outWrite + 1) & 0x3f;
    lbl_801A6C80->outCount = lbl_801A6C80->outCount + 1;
}

#ifndef __MWERKS__
extern void OSReport(const char *msg, ...);
extern void *memmove(void *dst, const void *src, unsigned long n);

/* A bank's sample data reaches ARAM as the disc's bytes (big-endian), but the PCM16 everything else puts in
 * ARAM (the ADX decoder's output, the built-in waveform table) is in host order, and the port's AX reads PCM16
 * in host order. The first time a bank wave of PCM16 format (SndWave.format & 3 == 0) starts, its halfwords
 * are swapped in ARAM, once: waves may share sample data, so the converted byte ranges are kept (sorted,
 * disjoint) and dropped when a bank's samples are loaded again. ADPCM and PCM8 are bytes and stay as loaded. */
#define SND_PCM16_RANGES 128
static struct { u32 start; u32 end; } fzgx_pcm16_done[SND_PCM16_RANGES];
static u32 fzgx_pcm16_count;

__declspec(section ".fzgxpool")
static void fzgx_pcm16_swap(u32 start, u32 end) {
    u8 buf[2048];

    while (start < end) {
        u32 n = end - start < sizeof(buf) ? end - start : sizeof(buf);
        u32 i;

        ARStartDMA(ARAM_DIR_ARAM_TO_MRAM, (uptr)buf, start, n);
        for (i = 0; i < n; i += 2) {
            u8 t = buf[i];

            buf[i] = buf[i + 1];
            buf[i + 1] = t;
        }
        ARStartDMA(ARAM_DIR_MRAM_TO_ARAM, (uptr)buf, start, n);
        start += n;
    }
}

__declspec(section ".fzgxpool")
static void fzgx_pcm16_convert(u32 start, u32 length) {
    u32 end = start + length;
    u32 cur = start;
    u32 lo = start;
    u32 hi = end;
    u32 first = fzgx_pcm16_count;
    u32 last = 0;
    u32 i;

    if ((start & 1) || length == 0 || length > 0x1000000 || end < start) {
        OSReport("sasnd: PCM16 wave at ARAM 0x%x, 0x%x bytes: not converted\n", start, length);
        return;
    }
    for (i = 0; i < fzgx_pcm16_count; i++) {
        if (fzgx_pcm16_done[i].end >= start && fzgx_pcm16_done[i].start <= end) {
            if (first == fzgx_pcm16_count) {
                first = i;
            }
            last = i;
            if (fzgx_pcm16_done[i].start < lo) {
                lo = fzgx_pcm16_done[i].start;
            }
            if (fzgx_pcm16_done[i].end > hi) {
                hi = fzgx_pcm16_done[i].end;
            }
        }
    }
    if (first == fzgx_pcm16_count && fzgx_pcm16_count == SND_PCM16_RANGES) {
        OSReport("sasnd: PCM16 range table full, wave at ARAM 0x%x not converted\n", start);
        return;
    }
    for (i = 0; i < fzgx_pcm16_count; i++) {
        u32 s = fzgx_pcm16_done[i].start;
        u32 e = fzgx_pcm16_done[i].end;

        if (e <= cur) {
            continue;
        }
        if (s >= end) {
            break;
        }
        if (s > cur) {
            fzgx_pcm16_swap(cur, s);
        }
        cur = e;
    }
    if (cur < end) {
        fzgx_pcm16_swap(cur, end);
    }
    if (first == fzgx_pcm16_count) {
        for (first = 0; first < fzgx_pcm16_count && fzgx_pcm16_done[first].start < start; first++) {
        }
        last = first;
        memmove(&fzgx_pcm16_done[first + 1], &fzgx_pcm16_done[first], (fzgx_pcm16_count - first) * sizeof(fzgx_pcm16_done[0]));
        fzgx_pcm16_count++;
    } else if (last > first) {
        memmove(&fzgx_pcm16_done[first + 1], &fzgx_pcm16_done[last + 1], (fzgx_pcm16_count - last - 1) * sizeof(fzgx_pcm16_done[0]));
        fzgx_pcm16_count -= last - first;
    }
    fzgx_pcm16_done[first].start = lo;
    fzgx_pcm16_done[first].end = hi;
    OSReport("sasnd: PCM16 bank wave at ARAM 0x%x, 0x%x bytes: converted to host order\n", start, length);
}

/* Called when a bank wave (sample >= 0x100) of PCM16 format starts; `base` is its channel's sample base. */
__declspec(section ".fzgxpool")
void fzgx_snd_pcm16_prepare(const SndWave *wave, u32 base) {
    u32 length = (FZGX_BE32_LOAD(&wave->loop_end) + 1) * 2;
    u32 start = base + FZGX_BE32_LOAD(&wave->offset);
    BOOL irq = OSDisableInterrupts();

    fzgx_pcm16_convert(start, length);
    if (wave->stereo == 1) {
        fzgx_pcm16_convert(start + FZGX_BE32_LOAD(&wave->offset2), length);
    }
    OSRestoreInterrupts(irq);
}

/* A bank's samples are loaded into ARAM again: its converted ranges no longer hold host-order data. */
__declspec(section ".fzgxpool")
static void fzgx_snd_pcm16_forget(u32 aram, u32 length) {
    u32 i;
    u32 kept = 0;
    BOOL irq = OSDisableInterrupts();

    for (i = 0; i < fzgx_pcm16_count; i++) {
        if (fzgx_pcm16_done[i].end <= aram || fzgx_pcm16_done[i].start >= aram + length) {
            fzgx_pcm16_done[kept++] = fzgx_pcm16_done[i];
        }
    }
    fzgx_pcm16_count = kept;
    OSRestoreInterrupts(irq);
}
#endif

__declspec(section ".fzgxpool")
void fn_80065AC4(uptr request) {
    lbl_801A6C7C = 0;
}

__declspec(section ".fzgxpool")
void fn_80065AD0(uptr request) {
    uptr source = ((ARQRequest *)request)->source;

    if (source != 0) {
        fn_80008E5C(lbl_801A6410, (void *)source);
    }
    lbl_801A6C7C = 0;
}

#ifdef __MWERKS__
#pragma opt_dead_assignments off
s32 fn_80065B08(uptr arg0);
#pragma opt_dead_assignments reset
#else
s32 fn_80065B08(uptr arg0) {
    SndState *state = lbl_801A6C80;
    const u32 *sizes = (const u32 *)arg0;
    u32 total;
    s32 i;

    total = 0;
    for (i = 1; i < 16; i++) {
        uptr end = state->unk_104[i - 1] + FZGX_BE32_LOAD(sizes);
        total += FZGX_BE32_LOAD(sizes);
        state->unk_144[i - 1] = FZGX_BE32_LOAD(sizes);
        if (end > state->unk_104[0] + state->unk_194) {
            return -1;
        }
        state->unk_104[i] = end;
        sizes++;
    }
    total += FZGX_BE32_LOAD(sizes);
    state->unk_144[15] = FZGX_BE32_LOAD(sizes);
    state->unk_198 = (u8 *)(state->unk_104[0] + total);
    sizes++;
    state->unk_19C = state->unk_194 - total;
    for (i = 1; i < 16; i++) {
        u32 end = state->unk_1AC[i - 1] + FZGX_BE32_LOAD(sizes);
        state->unk_1EC[i - 1] = FZGX_BE32_LOAD(sizes);
        if (end > state->unk_1AC[0] + state->unk_23C) {
            return -1;
        }
        state->unk_1AC[i] = end;
        sizes++;
    }
    state->unk_1EC[15] = FZGX_BE32_LOAD(sizes);
    state->unk_45F = 1;
    return 0;
}
#endif


__declspec(section ".fzgxpool")
s32 fn_80065D70(u32 arg0) {
    s32 ret;
    u32 i;
#ifndef __MWERKS__
    BOOL fzgx_irq = OSDisableInterrupts(); /* host: keep the AX callback out of the unload */
#endif

    ret = 0;
    if (arg0 >= 16) {
        ret = -1;
    } else if (lbl_801A6C80->chan[arg0].unk_0 + 0x10000 != 65535) {
        fn_8006060C(arg0);
        fn_80064D4C(arg0, 0);
        fn_80064D4C(arg0, 1);
        lbl_801A6C80->unk_460 -= lbl_801A6C80->chan[arg0].unk_C;
        lbl_801A6C80->chan[arg0].unk_0 = -1;
        lbl_801A6C80->chan[arg0].unk_E = 0xFF;
        lbl_801A6C80->chan[arg0].id = 0xFF;
        lbl_801A6C80->chan[arg0].unk_C = 0;
        for (i = 0; i < 16; i++) {
            if (lbl_801A6C80->unk_104[i] == (uptr)lbl_801A6C80->chan[arg0].bank) {
                lbl_801A6C80->unk_184[i] = 0;
                lbl_801A6C80->chan[arg0].bank = NULL;
            }
            if (lbl_801A6C80->unk_1AC[i] == lbl_801A6C80->chan[arg0].base) {
                lbl_801A6C80->unk_22C[i] = 0;
                lbl_801A6C80->chan[arg0].base = 0;
            }
        }
    } else {
        ret = -2;
    }
#ifndef __MWERKS__
    OSRestoreInterrupts(fzgx_irq);
#endif
    return ret;
}

__declspec(section ".fzgxpool")
static inline void fn_80065F34_unload(u32 arg0) {
    u32 i;
#ifndef __MWERKS__
    BOOL fzgx_irq = OSDisableInterrupts(); /* host: keep the AX callback out of the unload */
#endif

    if (arg0 >= 16) {
    } else if (lbl_801A6C80->chan[arg0].unk_0 + 0x10000 != 65535) {
        fn_8006060C(arg0);
        fn_80064D4C(arg0, 0);
        fn_80064D4C(arg0, 1);
        lbl_801A6C80->unk_460 -= lbl_801A6C80->chan[arg0].unk_C;
        lbl_801A6C80->chan[arg0].unk_0 = -1;
        lbl_801A6C80->chan[arg0].unk_E = 0xFF;
        lbl_801A6C80->chan[arg0].id = 0xFF;
        lbl_801A6C80->chan[arg0].unk_C = 0;
        for (i = 0; i < 16; i++) {
            if (lbl_801A6C80->unk_104[i] == (uptr)lbl_801A6C80->chan[arg0].bank) {
                lbl_801A6C80->unk_184[i] = 0;
                lbl_801A6C80->chan[arg0].bank = NULL;
            }
            if (lbl_801A6C80->unk_1AC[i] == lbl_801A6C80->chan[arg0].base) {
                lbl_801A6C80->unk_22C[i] = 0;
                lbl_801A6C80->chan[arg0].base = 0;
            }
        }
    }
#ifndef __MWERKS__
    OSRestoreInterrupts(fzgx_irq);
#endif
}

#define SND_ALLOC(dst, sz) { BOOL en = OSDisableInterrupts(); dst = fn_80008E34(lbl_801A6410, sz); OSRestoreInterrupts(en); }
__declspec(section ".fzgxpool")
static inline s32 fn_80065F34_read_size(SndState * owner) { return owner->unk_19C; }
__declspec(section ".fzgxpool")
s32 fn_80065F34(char *name, u32 slot) {
    u32 i;
    char msg[0x400];
    u32 id;
    u32 *hdr;
    u32 off;
    u32 key_2;
    s32 idx;
    s32 cnt;
    u32 size;
    u32 psize;
    s32 read_len;
    u32 key;
    s32 pidx;
    s32 ret;
    u8 *bank;
    struct { s32 value; } n;
    u8 *buf;
    struct { u32 value; } dst;
    s32 rem;
    s32 tries;
    u32 chunk;
    BOOL enabled;
    SndState *p;
    DVDFileInfo fi;
    s32 len;

    ret = 0;
    if (slot >= 16) {
        return -1;
    }
    if (lbl_801A6C80->chan[slot].unk_0 + 0x10000 == 65535) {
        if (!DVDOpen(name, &fi)) {
            sprintf(msg, lbl_80092C08, name);
            return -1;
        }
        SND_ALLOC(hdr, 0x20);
        len = DVDReadPrio(&fi, hdr, 0x20, 0, 2);
        off = len;
        DCInvalidateRange(hdr, len);
        if (FZGX_BE32_LOAD(hdr + 0) == 0x67636178) {
            if (FZGX_BE32_LOAD(hdr + 1) == 0x4454504B) {
                if (FZGX_BE32_LOAD(hdr + 2) >= 0x2280000) {
                    if (lbl_801A6C80->unk_45F == 0) {
                        fn_80008E5C(lbl_801A6410, hdr);
                        SND_ALLOC(hdr, 0x80);
                        n.value = DVDReadPrio(&fi, hdr, 0x80, off, 2);
                        off += n.value;
                        DCInvalidateRange(hdr, n.value);
                        if (fn_80065B08((uptr)hdr) != 0) {
                            ret = -4;
                        }
                    } else {
                        off += 0x80;
                    }
                } else {
                    ret = -9;
                }
            } else {
                ret = -2;
            }

            fn_80008E5C(lbl_801A6410, hdr);
            SND_ALLOC(hdr, 0x40);
            n.value = DVDReadPrio(&fi, hdr, 0x40, off, 2);
            off += 0x20;
            DCInvalidateRange(hdr, n.value);
            if (FZGX_BE32_LOAD(hdr + 1) == 0x54424C44 && ret == 0) {
                p = lbl_801A6C80;
                idx = -1;
                cnt = (FZGX_BE32_LOAD(hdr + 10) >> 16) & 0xFF;
                size = FZGX_BE32_LOAD(hdr + 3);
                key = FZGX_BE32_LOAD(hdr + 8);
                id = FZGX_BE32_LOAD(hdr + 9);
                if (p->unk_460 + cnt <= 0x40) {
                    for (i = 0; i < 16; i++) {
                        if (lbl_801A6C80->unk_144[i] == key && lbl_801A6C80->unk_184[i] == 0) {
                            idx = i;
                            break;
                        }
                    }
                    if (idx >= 0) {
                        bank = (u8 *)p->unk_104[idx];
                        n.value = DVDReadPrio(&fi, bank, size, off, 2);
                        off += n.value;
                        DCInvalidateRange(bank, n.value);
                        lbl_801A6C80->unk_184[idx] = 1;
                        lbl_801A6C80->chan[slot].bank = (SndBank *)bank;
                        lbl_801A6C80->chan[slot].unk_C = cnt;
                        lbl_801A6C80->chan[slot].unk_0 = id;
                        lbl_801A6C80->chan[slot].id = FZGX_BE32_LOAD(hdr + 11) >> 24;
                        lbl_801A6C80->chan[slot].unk_E = (FZGX_BE32_LOAD(hdr + 11) >> 16) & 0xFF;
                        lbl_801A6C80->unk_478 = FZGX_BE32_LOAD(hdr + 12);
                        lbl_801A6C80->unk_47C = FZGX_BE32_LOAD(hdr + 13);
                        lbl_801A6C80->unk_460 += cnt;
#ifndef __MWERKS__
                        /* Host: this rewrites the mix channel's sequence pointers that the AX callback walks. */
                        {
                            BOOL fzgx_irq = OSDisableInterrupts();
                            fn_800657F4(slot);
                            OSRestoreInterrupts(fzgx_irq);
                        }
#else
                        fn_800657F4(slot);
#endif
                    } else {
                        ret = -6;
                    }
                } else {
                    ret = -5;
                }
            }

            pidx = -1;
            if (ret == 0) {
                fn_80008E5C(lbl_801A6410, hdr);
                SND_ALLOC(hdr, 0x40);
                n.value = DVDReadPrio(&fi, hdr, 0x40, off, 2);
                off += 0x20;
                DCInvalidateRange(hdr, n.value);
                if (FZGX_BE32_LOAD(hdr + 1) == 0x50434D44) {
                    p = lbl_801A6C80;
                    psize = FZGX_BE32_LOAD(hdr + 3);
                    key_2 = FZGX_BE32_LOAD(hdr + 8);
                    for (i = 0; i < 16; i++) {
                        if (lbl_801A6C80->unk_1EC[i] == key_2 && lbl_801A6C80->unk_22C[i] == 0) {
                            pidx = i;
                            break;
                        }
                    }
                    if (pidx >= 0) {
                        p->unk_22C[pidx] = 1;
                        lbl_801A6C80->chan[slot].base = lbl_801A6C80->unk_1AC[pidx];
#ifndef __MWERKS__
                        fzgx_snd_pcm16_forget(lbl_801A6C80->unk_1AC[pidx], psize);
#endif
                        if (psize != 0) {
                            SND_ALLOC(buf, psize);
                            if (buf != NULL) {
                                n.value = DVDReadPrio(&fi, buf, psize, off, 2);
                                DCInvalidateRange(buf, n.value);
                                lbl_801A6C7C = 1;
                                ARQPostRequest(&lbl_80193B08, 0, 0, 1, (uptr)buf, lbl_801A6C80->unk_1AC[pidx], psize, fn_80065AD0);
                                while (1) {
                                    if (lbl_801A6C7C == 0) {
                                        break;
                                    }
                                }
                            } else {
                                rem = psize;
                                if (psize >= 0x20000) {
                                    enabled = OSDisableInterrupts();
                                    for (tries = 20, chunk = 0x14000; tries != 0; tries--, chunk -= 0x1000) {
                                        psize = chunk;
                                        buf = fn_80008E34(lbl_801A6410, chunk);
                                        if (buf != NULL) {
                                            break;
                                        }
                                    }
                                    OSRestoreInterrupts(enabled);
                                } else {
                                    buf = NULL;
                                }
                                if (buf != NULL) {
                                    read_len = psize;
                                    dst.value = lbl_801A6C80->unk_1AC[pidx];
                                    while ((s32)(rem - psize) > 0) {
                                        n.value = DVDReadPrio(&fi, buf, read_len, off, 2);
                                        off += n.value;
                                        rem -= n.value;
                                        DCInvalidateRange(buf, n.value);
                                        lbl_801A6C7C = 1;
                                        ARQPostRequest(&lbl_80193B08, 0, 0, 1, (uptr)buf, dst.value, psize, fn_80065AC4);
                                        while (lbl_801A6C7C != 0) {
                                        }
                                        dst.value += n.value;
                                    }
                                    if (rem >= 0) {
                                        n.value = DVDReadPrio(&fi, buf, rem, off, 2);
                                        DCInvalidateRange(buf, n.value);
                                        lbl_801A6C7C = 1;
                                        ARQPostRequest(&lbl_80193B08, 0, 0, 1, (uptr)buf, dst.value, rem, fn_80065AD0);
                                        while (1) {
                                            if (lbl_801A6C7C == 0) {
                                                break;
                                            }
                                        }
                                    }
                                } else {
                                    if ((psize = fn_80065F34_read_size(lbl_801A6C80)) != 0) {
                                        buf = lbl_801A6C80->unk_198;
                                        dst.value = lbl_801A6C80->unk_1AC[pidx];
                                        while ((s32)(rem - psize) >= 0) {
                                            n.value = DVDReadPrio(&fi, buf, psize, off, 2);
                                            off += n.value;
                                            rem -= n.value;
                                            DCInvalidateRange(buf, n.value);
                                            lbl_801A6C7C = 1;
                                            ARQPostRequest(&lbl_80193B08, 0, 0, 1, (uptr)buf, dst.value, psize, fn_80065AC4);
                                            while (lbl_801A6C7C != 0) {
                                            }
                                            dst.value += n.value;
                                        }
                                        if (rem != 0) {
                                            n.value = DVDReadPrio(&fi, buf, rem, off, 2);
                                            DCInvalidateRange(buf, n.value);
                                            lbl_801A6C7C = 1;
                                            ARQPostRequest(&lbl_80193B08, 0, 0, 1, (uptr)buf, dst.value, rem, fn_80065AC4);
                                            while (1) {
                                                if (lbl_801A6C7C == 0) {
                                                    break;
                                                }
                                            }
                                        }
                                    } else {
                                        fn_80065F34_unload(slot);
                                        ret = -8;
                                    }
                                }
                            }
                        }
                    } else {
                        fn_80065F34_unload(slot);
                        ret = -7;
                    }
                } else {
                    fn_80065F34_unload(slot);
                    ret = -2;
                }
            }
        } else {
            ret = -2;
        }
        fn_80008E5C(lbl_801A6410, hdr);
        DVDClose(&fi);
    } else {
        ret = -3;
    }
    return ret;
}

__declspec(section ".fzgxpool")
static inline s32 inline_fn_80065D70(u32 arg0) {
    s32 ret;
    u32 i;
#ifndef __MWERKS__
    BOOL fzgx_irq = OSDisableInterrupts(); /* host: keep the AX callback out of the unload */
#endif

    ret = 0;
    if (arg0 >= 16) {
        ret = -1;
    } else if (lbl_801A6C80->chan[arg0].unk_0 != 0xFFFFFFFF) {
        fn_8006060C(arg0);
        fn_80064D4C(arg0, 0);
        fn_80064D4C(arg0, 1);
        lbl_801A6C80->unk_460 -= lbl_801A6C80->chan[arg0].unk_C;
        lbl_801A6C80->chan[arg0].unk_0 = -1;
        lbl_801A6C80->chan[arg0].unk_E = 0xFF;
        lbl_801A6C80->chan[arg0].id = 0xFF;
        lbl_801A6C80->chan[arg0].unk_C = 0;
        for (i = 0; i < 16; i++) {
            if (lbl_801A6C80->unk_104[i] == (uptr)lbl_801A6C80->chan[arg0].bank) {
                lbl_801A6C80->unk_184[i] = 0;
                lbl_801A6C80->chan[arg0].bank = NULL;
            }
            if (lbl_801A6C80->unk_1AC[i] == lbl_801A6C80->chan[arg0].base) {
                lbl_801A6C80->unk_22C[i] = 0;
                lbl_801A6C80->chan[arg0].base = 0;
            }
        }
    } else {
        ret = -2;
    }
#ifndef __MWERKS__
    OSRestoreInterrupts(fzgx_irq);
#endif
    return ret;
}

__declspec(section ".fzgxpool")
s32 fn_80066C14(SndFileHeader *data, u32 arg1) {
    u32 size;
    u32 word;
    s32 ret;
    s32 slot2;
    u32 i;
    u32 off;
    s32 slot;
    u32 key;
    u8 count;
    uptr dst;
    SndFileChunk *chunk;
    u32 length;
    uptr src;

    ret = 0;
    if (arg1 >= 16) {
        return -1;
    }
    if (lbl_801A6C80->chan[arg1].unk_0 == 0xFFFFFFFF) {
        off = 0x20;
        if (FZGX_BE32_LOAD(&data->unk_0) == 'gcax') {
            if (FZGX_BE32_LOAD(&data->unk_4) == 'DTPK') {
                if (FZGX_BE32_LOAD(&data->unk_8) >= 0x2280000) {
                    if (lbl_801A6C80->unk_45F == 0) {
                        off = 0xA0;
                        if (fn_80065B08((uptr)data + 0x20) != 0) {
                            ret = -4;
                        }
                    } else {
                        off = 0xA0;
                    }
                } else {
                    ret = -9;
                }
            } else {
                ret = -2;
            }
            off += 0x20;
            if (FZGX_BE32_LOAD(&data->unk_A4) == 'TBLD' && ret == 0) {
                slot = -1;
                count = data->unk_C9;
                size = FZGX_BE32_LOAD(&data->unk_AC);
                key = FZGX_BE32_LOAD(&data->unk_C0);
                word = FZGX_BE32_LOAD(&data->unk_C4);
                if (lbl_801A6C80->unk_460 + count <= 0x40) {
                    for (i = 0; i < 16; i++) {
                        if (lbl_801A6C80->unk_144[i] == key && lbl_801A6C80->unk_184[i] == 0) {
                            slot = i;
                            break;
                        }
                    }
                    if (slot >= 0) {
                        dst = lbl_801A6C80->unk_104[slot];
                        memcpy((void *)dst, (u8 *)data + off, size);
                        off += size;
                        lbl_801A6C80->unk_184[slot] = 1;
                        lbl_801A6C80->chan[arg1].bank = (SndBank *)dst;
                        lbl_801A6C80->chan[arg1].unk_C = count;
                        lbl_801A6C80->chan[arg1].unk_0 = word;
                        lbl_801A6C80->chan[arg1].id = data->unk_CC;
                        lbl_801A6C80->chan[arg1].unk_E = data->unk_CD;
                        lbl_801A6C80->unk_478 = FZGX_BE32_LOAD(&data->unk_D0);
                        lbl_801A6C80->unk_47C = FZGX_BE32_LOAD(&data->unk_D4);
                        lbl_801A6C80->unk_460 += count;
#ifndef __MWERKS__
                        /* Host: this rewrites the mix channel's sequence pointers that the AX callback walks. */
                        {
                            BOOL fzgx_irq = OSDisableInterrupts();
                            fn_800657F4(arg1);
                            OSRestoreInterrupts(fzgx_irq);
                        }
#else
                        fn_800657F4(arg1);
#endif
                    } else {
                        ret = -6;
                    }
                } else {
                    ret = -5;
                }
            }
            slot2 = -1;
            if (ret == 0) {
                chunk = (SndFileChunk *)((uptr)data + off);
                if (FZGX_BE32_LOAD(&chunk->unk_4) == 'PCMD') {
                    length = FZGX_BE32_LOAD(&chunk->unk_C);
                    key = FZGX_BE32_LOAD(&chunk->unk_20);
                    for (i = 0; i < 16; i++) {
                        if (lbl_801A6C80->unk_1EC[i] == key && lbl_801A6C80->unk_22C[i] == 0) {
                            slot2 = i;
                            break;
                        }
                    }
                    if (slot2 >= 0) {
                        lbl_801A6C80->unk_22C[slot2] = 1;
                        src = (uptr)data + (off + 0x20);
                        lbl_801A6C80->chan[arg1].base = lbl_801A6C80->unk_1AC[slot2];
#ifndef __MWERKS__
                        fzgx_snd_pcm16_forget(lbl_801A6C80->unk_1AC[slot2], length);
#endif
                        if (length != 0) {
                            lbl_801A6C7C = 1;
                            ARQPostRequest(&lbl_80193B08, 0, 0, 1, src, lbl_801A6C80->unk_1AC[slot2], length,
                                           fn_80065AC4);
                            while (1) {
                                if (lbl_801A6C7C == 0) {
                                    break;
                                }
                            }
                        }
                    } else {
                        inline_fn_80065D70(arg1);
                        ret = -7;
                    }
                } else {
                    inline_fn_80065D70(arg1);
                    ret = -2;
                }
            }
        } else {
            ret = -2;
        }
    } else {
        ret = -3;
    }
    return ret;
}

#if VERSION == VERSION_PAL
/* GFZP01's core bank loaders (USA/JP: fn_80065D70, fn_80065B08, and the two halves of fn_80065F34/fn_80066C14): a bank per
 * channel, loaded from two buffers (header, then the PCMD chunk), its two 16-entry size tables checked in a separate step.
 * They follow the PAL retail (same instruction stream and relocation targets) and are named by their PAL addresses. Nothing
 * calls them yet: the PAL callers in main_rel (init, bank load, unload) have to switch to them together. */

/* PAL sound bank header (the loaded 0xC0-byte header): magics "gcax" and "DTPK" at +0x0 */
typedef struct SndPalHeader {
    u32 unk_0;
    u32 unk_4;
    u32 unk_8;
    u32 unk_C;
    u8 pad_10[0x34];
    u32 unk_44;
    u8 pad_48;
    u8 unk_49;
    u8 pad_4A[2];
    u8 unk_4C;
    u8 unk_4D;
    u8 pad_4E[2];
    u32 unk_50;
    u32 unk_54;
} SndPalHeader;

__declspec(section ".fzgxpool")
s32 fn_800677D8(u32 arg0) {
    s32 ret;
#ifndef __MWERKS__
    BOOL fzgx_irq = OSDisableInterrupts(); /* host: keep the AX callback out of the unload */
#endif

    ret = 0;
    if (arg0 >= 16) {
        ret = -1;
    } else if (lbl_801A6C80->chan[arg0].unk_0 + 0x10000 != 65535) {
        fn_8006060C(arg0);
        fn_80064D4C(arg0, 0);
        fn_80064D4C(arg0, 1);
        lbl_801A6C80->unk_460 -= lbl_801A6C80->chan[arg0].unk_C;
        lbl_801A6C80->chan[arg0].unk_0 = -1;
        lbl_801A6C80->chan[arg0].unk_E = 0xFF;
        lbl_801A6C80->chan[arg0].id = 0xFF;
        lbl_801A6C80->chan[arg0].unk_C = 0;
        lbl_801A6C80->unk_184[arg0] = 0;
        lbl_801A6C80->chan[arg0].bank = NULL;
        lbl_801A6C80->unk_22C[arg0] = 0;
        lbl_801A6C80->chan[arg0].base = 0;
    } else {
        ret = -2;
    }
#ifndef __MWERKS__
    OSRestoreInterrupts(fzgx_irq);
#endif
    return ret;
}

/* PAL: validates the two 16-entry bank size tables against what is already loaded, then lays the ARAM/main-memory
 * pools out from them (the USA fn_80065B08 without the check) */
__declspec(section ".fzgxpool")
s32 fn_800678E4(u32 *arg0, u32 *arg1) {
    s32 ret;
    u32 total;
    s32 loaded;
    u32 *p;
    s32 diff;
    s32 i;
    s32 diff2;
    uptr end;
    s32 j;

    ret = 0;
    total = 0;
    loaded = -1;
    diff = 16;
    p = arg0;
    for (i = 1; i < 16; i++) {
        if (lbl_801A6C80->unk_184[i - 1] == 1) {
            loaded = i - 1;
            break;
        }
    }
    for (i = 1; i < 16; i++, p++) {
        if (lbl_801A6C80->unk_144[i - 1] != *p) {
            diff = i - 1;
            break;
        }
    }
    p = arg0;
    for (i = 0; i < 16; i++, p++) {
        if ((*p & 0x1F) != 0) {
            ret = -3;
            break;
        }
    }
    if (loaded < diff && ret == 0) {
        for (i = 1; i < 16; i++, arg0++) {
            end = lbl_801A6C80->unk_104[i - 1] + *arg0;
            total += *arg0;
            if (total <= lbl_801A6C80->unk_194) {
                lbl_801A6C80->unk_144[i - 1] = *arg0;
                lbl_801A6C80->unk_104[i] = end;
            } else {
                ret = -1;
                break;
            }
        }
        if (ret == 0) {
            total += *arg0;
            lbl_801A6C80->unk_144[15] = *arg0;
            lbl_801A6C80->unk_198 = (u8 *)(lbl_801A6C80->unk_104[0] + total);
            lbl_801A6C80->unk_19C = lbl_801A6C80->unk_194 - total;
        }
    } else {
        ret = -2;
    }
    if (ret == 0) {
        p = arg1;
        diff2 = 16;
        for (j = 1; j < 16; j++, p++) {
            if (lbl_801A6C80->unk_1EC[j - 1] != *p) {
                diff2 = j - 1;
                break;
            }
        }
        p = arg1;
        for (j = 0; j < 16; j++, p++) {
            if ((*p & 0x3F) != 0) {
                ret = -4;
                break;
            }
        }
        total = 0;
        if (loaded < diff2 && ret == 0) {
            for (j = 1; j < 16; j++, arg1++) {
                end = lbl_801A6C80->unk_1AC[j - 1] + *arg1;
                total += *arg1;
                if (total <= lbl_801A6C80->unk_23C) {
                    lbl_801A6C80->unk_1AC[j] = end;
                    lbl_801A6C80->unk_1EC[j - 1] = *arg1;
                } else {
                    ret = -5;
                    break;
                }
            }
            if (ret == 0) {
                lbl_801A6C80->unk_1EC[15] = *arg1;
            }
        } else {
            ret = -6;
        }
        if (ret == 0) {
            lbl_801A6C80->unk_45F = 1;
        }
    }
    return ret;
}

__declspec(section ".fzgxpool")
s32 fn_80067EC0(u32 arg0) {
    SndPalHeader *hdr;
    s32 ret;

    ret = 0;
    if (arg0 >= 16) {
        return -1;
    }
    if (lbl_801A6C80->unk_45F == 0) {
        return -4;
    }
    if (lbl_801A6C80->chan[arg0].unk_0 + 0x10000 == 65535) {
        if (lbl_801A6C80->unk_184[arg0] == 0) {
            hdr = (SndPalHeader *)lbl_801A6C80->unk_104[arg0];
            if (FZGX_BE32_LOAD(&hdr->unk_0) != 'gcax' || FZGX_BE32_LOAD(&hdr->unk_4) != 'DTPK') {
                ret = -2;
            } else if (FZGX_BE32_LOAD(&hdr->unk_8) < 0x23C0000) {
                ret = -7;
            } else if (lbl_801A6C80->unk_460 + hdr->unk_49 <= 0x40) {
                lbl_801A6C80->unk_460 += hdr->unk_49;
                lbl_801A6C80->unk_184[arg0] = 1;
                lbl_801A6C80->chan[arg0].bank = (SndBank *)hdr;
                lbl_801A6C80->chan[arg0].unk_C = hdr->unk_49;
                lbl_801A6C80->chan[arg0].unk_0 = FZGX_BE32_LOAD(&hdr->unk_44);
                lbl_801A6C80->chan[arg0].id = hdr->unk_4C;
                lbl_801A6C80->chan[arg0].unk_E = hdr->unk_4D;
                lbl_801A6C80->unk_478 = FZGX_BE32_LOAD(&hdr->unk_50);
                lbl_801A6C80->unk_47C = FZGX_BE32_LOAD(&hdr->unk_54);
#ifndef __MWERKS__
                /* Host: this rewrites the mix channel's sequence pointers that the AX callback walks. */
                {
                    BOOL fzgx_irq = OSDisableInterrupts();
                    fn_800657F4(arg0);
                    OSRestoreInterrupts(fzgx_irq);
                }
#else
                fn_800657F4(arg0);
#endif
            } else {
                ret = -5;
            }
        } else {
            ret = -6;
        }
    } else {
        ret = -3;
    }
    return ret;
}

/* PAL: the bank header and its PCM data arrive in two buffers (header first, PCMD chunk second) */
__declspec(section ".fzgxpool")
s32 fn_800686C4(SndPalHeader *data, SndFileChunk *pcm, u32 arg2) {
    s32 ret;
    s32 slot;
    SndPalHeader *hdr;
    uptr dst;

    ret = 0;
    if (arg2 >= 16) {
        return -1;
    }
    if (lbl_801A6C80->unk_45F == 0) {
        return -4;
    }
    if (lbl_801A6C80->chan[arg2].unk_0 + 0x10000 == 65535) {
        if (FZGX_BE32_LOAD(&data->unk_0) != 'gcax' || FZGX_BE32_LOAD(&data->unk_4) != 'DTPK') {
            ret = -2;
        } else if (FZGX_BE32_LOAD(&data->unk_8) < 0x23C0000) {
            ret = -9;
        } else {
#ifndef __MWERKS__
            slot = -1; /* retail leaves it uninitialised: LR is negative, so the test below fails */
#endif
            if (lbl_801A6C80->unk_144[arg2] >= FZGX_BE32_LOAD(&data->unk_C) + 0x20 && lbl_801A6C80->unk_184[arg2] == 0) {
                slot = arg2;
            }
            if (slot >= 0) {
                if (lbl_801A6C80->unk_460 + data->unk_49 <= 0x40 && ret == 0) {
                    dst = lbl_801A6C80->unk_104[arg2];
                    memcpy((void *)dst, data, FZGX_BE32_LOAD(&data->unk_C) + 0x20);
                    hdr = (SndPalHeader *)lbl_801A6C80->unk_104[arg2];
                    lbl_801A6C80->unk_460 += hdr->unk_49;
                    lbl_801A6C80->unk_184[arg2] = 1;
                    lbl_801A6C80->chan[arg2].bank = (SndBank *)dst;
                    lbl_801A6C80->chan[arg2].unk_C = hdr->unk_49;
                    lbl_801A6C80->chan[arg2].unk_0 = FZGX_BE32_LOAD(&hdr->unk_44);
                    lbl_801A6C80->chan[arg2].id = hdr->unk_4C;
                    lbl_801A6C80->chan[arg2].unk_E = hdr->unk_4D;
                    lbl_801A6C80->unk_478 = FZGX_BE32_LOAD(&hdr->unk_50);
                    lbl_801A6C80->unk_47C = FZGX_BE32_LOAD(&hdr->unk_54);
#ifndef __MWERKS__
                    /* Host: this rewrites the mix channel's sequence pointers that the AX callback walks. */
                    {
                        BOOL fzgx_irq = OSDisableInterrupts();
                        fn_800657F4(arg2);
                        OSRestoreInterrupts(fzgx_irq);
                    }
#else
                    fn_800657F4(arg2);
#endif
                } else {
                    ret = -5;
                }
            } else {
                ret = -6;
            }
        }
    } else {
        ret = -3;
    }
    if (ret == 0) {
        slot = -1;
        if (lbl_801A6C80->unk_1EC[arg2] >= FZGX_BE32_LOAD(&pcm->unk_C) + 0x20) {
            slot = arg2;
        }
        if (slot >= 0) {
            if (FZGX_BE32_LOAD(&pcm->unk_0) != 'gcax' || FZGX_BE32_LOAD(&pcm->unk_4) != 'PCMD') {
                ret = -8;
            }
            if (ret == 0) {
                lbl_801A6C80->unk_22C[slot] = 1;
                lbl_801A6C80->chan[arg2].base = lbl_801A6C80->unk_1AC[slot];
#ifndef __MWERKS__
                fzgx_snd_pcm16_forget(lbl_801A6C80->unk_1AC[slot], FZGX_BE32_LOAD(&pcm->unk_C) + 0x20);
#endif
                if (FZGX_BE32_LOAD(&pcm->unk_C) != 0) {
                    lbl_801A6C7C = 1;
                    ARQPostRequest(&lbl_80193B08, 0, 0, 1, (uptr)pcm, lbl_801A6C80->unk_1AC[slot],
                                   FZGX_BE32_LOAD(&pcm->unk_C) + 0x20, fn_80065AC4);
                    while (1) {
                        if (lbl_801A6C7C == 0) {
                            break;
                        }
                    }
                }
            }
        } else {
            ret = -7;
        }
    }
    return ret;
}
#endif

__declspec(section ".fzgxpool")
s32 fn_800672E4(u32 arg0, s32 arg1) {
    u8 *base;
    u32 offset;
    if (arg0 >= 0x10) {
        return -0x80;
    }
    switch (arg1) {
    case (s32)0xA0040000:
        base = (u8 *)lbl_801A6C80;
        offset = arg0 * sizeof(SndMix);
        return base[offset + SND_OFS(mix[0].unk_A)];
    case (s32)0xA0100000:
        base = (u8 *)lbl_801A6C80;
        offset = arg0 * sizeof(SndMix);
        return base[offset + SND_OFS(mix[0].unk_B)];
    default:
        return -0x80;
    }
}


__declspec(section ".fzgxpool")
s32 fn_80067344(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    u8 *p;
    s32 ret;
    s32 val;

    val = (0x1F & arg0) + ((((arg1 - 1) & 0xF) << 24));
    val = val + arg2;
    if (arg2 != 0) {
        switch (arg2) {
        case 0xB0780000:
            break;
        case 0xB0270000:
        case 0xB0070000:
        case 0xB00D0000:
        case 0xB00E0000:
        case 0xB02D0000:
        case 0xB02E0000:
            val += (arg3 & 0x7F) << 8;
            break;
        case 0xA0110000:
        case 0xB00A0000:
        case 0xB02A0000:
            val += ((arg3 + 0x40) & 0x7F) << 8;
            break;
        default:
            return -2;
        }
    }
    ret = 0;
    p = (u8 *)lbl_801A6C80;
    if ((s8)p[SND_OFS(busy)] != 0) {
        ret = -3;
    } else {
        *(s8 *)(p + SND_OFS(busy)) = -1;
        if ((val & 0x80000000) == 0) {
            ret = -2;
        } else {
            lbl_801A6C78 = OSDisableInterrupts();
            p = (u8 *)lbl_801A6C80;
            if (p[SND_OFS(inCount)] < 0x40 && ((u32 *)(p + SND_OFS(inQueue)))[p[SND_OFS(inWrite)]] == 0) {
                ((u32 *)(p + SND_OFS(inQueue)))[p[SND_OFS(inWrite)]] = val;
                p = (u8 *)lbl_801A6C80;
                p[SND_OFS(inWrite)] = (p[SND_OFS(inWrite)] + 1) & 0x3F;
                p = (u8 *)lbl_801A6C80;
                p[SND_OFS(inCount)] = p[SND_OFS(inCount)] + 1;
            } else {
                ret = -1;
            }
            OSRestoreInterrupts(lbl_801A6C78);
        }
        p = (u8 *)lbl_801A6C80;
        p[SND_OFS(busy)] = 0;
    }
    return ret;
}

__declspec(section ".fzgxpool")
s32 fn_800674FC(u32 id, s32 command, s16 value) {
    s32 result;
    u32 message;
    s32 i;
    u16 port;

    port = id;
    message = (id & 0x1F) + command;
    if (command & 0x00FF0000) {
        switch (command) {
        case 0xA0010000:
        case 0xA0040000:
        case 0xA0090000:
        case 0xA00A0000:
        case 0xA0100000:
        case 0xA0190000:
        case 0xA01C0000:
            message += (value & 0x7F) << 8;
            break;
        case 0xA0050000:
        case 0xA0070000:
        case 0xA0110000:
            message += ((value + 0x40) & 0x7F) << 8;
            break;
        case 0xA0280000:
        case 0xA0290000:
            message += ((value - 1) & 0xF) << 8;
            break;
        case 0xA0310000:
            lbl_801A6C80->unk_5A12 = value;
            break;
        case 0xA0340000:
            if (port & 0x10) {
                for (i = 0; i < 16; i++) {
                    lbl_801A6C80->unk_5AB4[i] = value;
                }
            } else {
                lbl_801A6C80->unk_5AB4[(u16)id] = value;
            }
            break;
        case 0xA0400000:
            if (port & 0x10) {
                for (i = 0; i < 16; i++) {
                    lbl_801A6C80->unk_5AD4[i] = value;
                }
            } else {
                lbl_801A6C80->unk_5AD4[(u16)id] = value;
            }
            break;
        case 0xA0020000:
        case 0xA0030000:
            break;
        default:
            return -2;
        }
    }

    result = 0;
    if (lbl_801A6C80->busy) {
        result = -3;
    } else {
        lbl_801A6C80->busy = -1;
        if (!(message & 0x80000000)) {
            result = -2;
        } else {
            lbl_801A6C78 = OSDisableInterrupts();
            if (lbl_801A6C80->inCount < 64 && lbl_801A6C80->inQueue[lbl_801A6C80->inWrite] == 0) {
                lbl_801A6C80->inQueue[lbl_801A6C80->inWrite] = message;
                lbl_801A6C80->inWrite = (lbl_801A6C80->inWrite + 1) & 0x3F;
                lbl_801A6C80->inCount++;
            } else {
                result = -1;
            }
            OSRestoreInterrupts(lbl_801A6C78);
        }
        lbl_801A6C80->busy = 0;
    }
    return result;
}

__declspec(section ".fzgxpool")
s32 fn_80067898(u32 value) {
    s32 result = 0;
    SndState *queue;

    queue = lbl_801A6C80;
    if (queue->busy != 0) {
        return -3;
    }

    queue->busy = -1;
    if ((value & 0x80000000) == 0) {
        result = -2;
    } else {
        lbl_801A6C78 = OSDisableInterrupts();
        queue = lbl_801A6C80;
        if (queue->inCount < 0x40 && queue->inQueue[queue->inWrite] == 0) {
            queue->inQueue[queue->inWrite] = value;
            queue = lbl_801A6C80;
            queue->inWrite = (queue->inWrite + 1) & 0x3f;
            queue = lbl_801A6C80;
            queue->inCount++;
        } else {
            result = -1;
        }
        OSRestoreInterrupts(lbl_801A6C78);
    }

    queue = lbl_801A6C80;
    queue->busy = 0;
    return result;
}


#if VERSION == VERSION_PAL
extern void fn_8006A3A4(void);
extern void fn_80061DF8(void);
extern void fn_80061DA8(void);
extern void fn_80061D38(void);
extern void fn_80061FB4(void);
extern void fn_80061E64(void);
extern void fn_80061E28(void);

/* GFZP01: the per-voice update of fn_80067974 is a function of its own */
__declspec(section ".fzgxpool")
void fn_800675D4(void) {
    u8 i;
    u8 type;
    s32 r;
    SndNote *motion;

    for (i = 0; i < 0x40; i++) {
        type = lbl_801A6C80->voice[i].state;
        if (type == 0xFF) {
            continue;
        }
#ifndef __MWERKS__
        /* Host: a voice release on another thread clears obj before state (retail order). */
        if (lbl_801A6C80->voice[i].obj == NULL) {
            continue;
        }
#endif
        if (((SndAxVoice *)lbl_801A6C80->voice[i].obj)->state == 0) {
            if (type != 4 || lbl_801A6C80->voice[i].active != 0) {
                fn_8005FCD8(i);
            }
        } else if (lbl_801A6C80->voice[i].active == 2) {
            if (type == 3) {
                r = fn_80026DB8(lbl_801A6C80->voice[i].obj);
                if (lbl_801A6C80->voice[i].unk_E == 0 || r <= -450) {
                    fn_8005FCD8(i);
                } else {
                    lbl_801A6C80->voice[i].unk_E--;
                    r += lbl_801A6C80->voice[i].step;
                    fn_80026D90(lbl_801A6C80->voice[i].obj, r);
                }
            } else if (lbl_801A6C80->voice[i].unk_E == 2 && lbl_801A6C80->voice[i].unk_BC == (s32)0xFC400000) {
                fn_8005FCD8(i);
            }
        } else if (lbl_801A6C80->voice[i].active == 1) {
            if (lbl_801A6C80->voice[i].unk_E == 0 && lbl_801A6C80->voice[i].unk_BC == 0) {
                motion = lbl_801A6C80->voice[i].note;
                lbl_801A6C80->voice[i].unk_B4 = FZGX_BE16S_FIELD(motion->unk_E) << 16;
                lbl_801A6C80->voice[i].unk_B8 = FZGX_BE16S_FIELD(motion->unk_10) << 16;
                lbl_801A6C80->voice[i].unk_E = 1;
            }
        }
    }
}

/* GFZP01: the sequencer message dispatcher (USA fn_8005FDE0) only picks the handler; the handlers read the message back from
 * lbl_801A6C80->command. */
__declspec(section ".fzgxpool")
static inline void fn_80067974_dispatch(u32 msg) {
    u32 v0;
    v0 = (msg >> 24);
    lbl_801A6C80->command = msg;
    if (v0 >= 0x80) {
        switch (v0 & 0xf0) {
        case 0x80:
            fn_80061DF8();
            break;
        case 0x90:
            fn_80061DA8();
            break;
        case 0xa0:
            fn_80061D38();
            break;
        case 0xb0:
            fn_80061FB4();
            break;
        case 0xc0:
            fn_80061E64();
            break;
        case 0xd0:
            break;
        case 0xe0:
            fn_80061E28();
            break;
        case 0xf0:
            break;
        }
    }
}

__declspec(section ".fzgxpool")
void fn_80067974(void) {
    u8 n;
    u32 msg;

    if (lbl_801A6C80->ready != 1) {
        return;
    }
    lbl_801A6C80->ready = 0;
    fn_8006A3A4();
    fn_800675D4();

    n = lbl_801A6C80->budget;
    if (lbl_801A6C80->inCount != 0) {
        do {
            msg = lbl_801A6C80->inQueue[lbl_801A6C80->inRead];
            if ((msg >> 24) == 0xA0) {
                if (lbl_801A6C80->outCount < 0x40) {
                    lbl_801A6C80->outQueue[lbl_801A6C80->outWrite] = msg | 0x40;
                    lbl_801A6C80->outWrite = (lbl_801A6C80->outWrite + 1) & 0x3F;
                    lbl_801A6C80->outCount++;
                }
                fn_8006953C(msg | 0x40);
            } else if ((msg >> 24) < 0xA8) {
                if (lbl_801A6C80->outCount < 0x40) {
                    lbl_801A6C80->outQueue[lbl_801A6C80->outWrite] = msg;
                    lbl_801A6C80->outWrite = (lbl_801A6C80->outWrite + 1) & 0x3F;
                    lbl_801A6C80->outCount++;
                }
            } else if ((msg >> 24) < 0xAD) {
                fn_8006953C(msg);
            } else {
                if (lbl_801A6C80->outCount < 0x40) {
                    lbl_801A6C80->outQueue[lbl_801A6C80->outWrite] = msg;
                    lbl_801A6C80->outWrite = (lbl_801A6C80->outWrite + 1) & 0x3F;
                    lbl_801A6C80->outCount++;
                }
            }
            n--;
            lbl_801A6C80->inQueue[lbl_801A6C80->inRead] = 0;
            lbl_801A6C80->inRead = (lbl_801A6C80->inRead + 1) & 0x3F;
            lbl_801A6C80->inCount--;
        } while (lbl_801A6C80->inCount != 0 && n != 0);
    }

    if (lbl_801A6C80->outCount != 0) {
        do {
            fn_80067974_dispatch(lbl_801A6C80->outQueue[lbl_801A6C80->outRead]);
            lbl_801A6C80->outQueue[lbl_801A6C80->outRead] = 0;
            lbl_801A6C80->outRead = (lbl_801A6C80->outRead + 1) & 0x3F;
            lbl_801A6C80->outCount--;
        } while (lbl_801A6C80->outCount != 0);
    }

    fn_80068EB4();
    lbl_801A6C80->ready = 1;
}
#else
void fn_80067974(void) {
    u32 tick;
    u32 elapsed;
    u8 i;
    u8 n;
    SndNote *motion;
    u32 msg;
    s32 r;
    s32 active;
    u16 count;
    u8 type;

    if (lbl_801A6C80->ready != 1) {
        return;
    }
    lbl_801A6C80->ready = 0;
    tick = OSGetTick();
    /* OSTicksToMilliseconds, rounded */
    elapsed = floor((f32)(0.5 + (f32)(((tick - lbl_801A6C80->lastTick) * 8) / (OS_TIMER_CLOCK / 125000)) / 1000.0));
    lbl_801A6C80->elapsed = elapsed;
    if (elapsed != 0) {
        for (i = 0; i < 0x10; i++) {
            active = lbl_801A6C80->seq[i].flags;
            if (active != 0 && !(active & 1)) {
                lbl_801A6C80->seq[i].wait -= lbl_801A6C80->seq[i].tempo * elapsed;
            }
        }
    }
    lbl_801A6C80->lastTick = tick;

    for (i = 0; i < 0x40; i++) {
        type = lbl_801A6C80->voice[i].state;
        if (type == 0xFF) {
            continue;
        }
#ifndef __MWERKS__
        /* Host: a voice release on another thread clears obj before state (retail order). */
        if (lbl_801A6C80->voice[i].obj == NULL) {
            continue;
        }
#endif
        if (((SndAxVoice *)lbl_801A6C80->voice[i].obj)->state == 0) {
            if (type != 4 || lbl_801A6C80->voice[i].active != 0) {
                fn_8005FCD8(i);
            }
        } else if (lbl_801A6C80->voice[i].active == 2) {
            if (type == 3) {
                r = fn_80026DB8(lbl_801A6C80->voice[i].obj);
                if (lbl_801A6C80->voice[i].unk_E == 0 || r <= -450) {
                    fn_8005FCD8(i);
                } else {
                    lbl_801A6C80->voice[i].unk_E--;
                    r += lbl_801A6C80->voice[i].step;
                    fn_80026D90(lbl_801A6C80->voice[i].obj, r);
                }
            } else if (lbl_801A6C80->voice[i].unk_E == 2 && lbl_801A6C80->voice[i].unk_BC == (s32)0xFC400000) {
                fn_8005FCD8(i);
            }
        } else if (lbl_801A6C80->voice[i].active == 1) {
            if (lbl_801A6C80->voice[i].unk_E == 0 && lbl_801A6C80->voice[i].unk_BC == 0) {
                motion = lbl_801A6C80->voice[i].note;
                lbl_801A6C80->voice[i].unk_B4 = FZGX_BE16S_FIELD(motion->unk_E) << 16;
                lbl_801A6C80->voice[i].unk_B8 = FZGX_BE16S_FIELD(motion->unk_10) << 16;
                lbl_801A6C80->voice[i].unk_E = 1;
            }
        }
    }

    n = lbl_801A6C80->budget;
    if (lbl_801A6C80->inCount != 0) {
        do {
            msg = lbl_801A6C80->inQueue[lbl_801A6C80->inRead];
            if ((msg >> 24) == 0xA0) {
                if (lbl_801A6C80->outCount < 0x40) {
                    lbl_801A6C80->outQueue[lbl_801A6C80->outWrite] = msg | 0x40;
                    lbl_801A6C80->outWrite = (lbl_801A6C80->outWrite + 1) & 0x3F;
                    lbl_801A6C80->outCount++;
                }
                fn_8006953C(msg | 0x40);
            } else if ((msg >> 24) < 0xA8) {
                if (lbl_801A6C80->outCount < 0x40) {
                    lbl_801A6C80->outQueue[lbl_801A6C80->outWrite] = msg;
                    lbl_801A6C80->outWrite = (lbl_801A6C80->outWrite + 1) & 0x3F;
                    lbl_801A6C80->outCount++;
                }
            } else if ((msg >> 24) < 0xAD) {
                fn_8006953C(msg);
            } else {
                if (lbl_801A6C80->outCount < 0x40) {
                    lbl_801A6C80->outQueue[lbl_801A6C80->outWrite] = msg;
                    lbl_801A6C80->outWrite = (lbl_801A6C80->outWrite + 1) & 0x3F;
                    lbl_801A6C80->outCount++;
                }
            }
            n--;
            lbl_801A6C80->inQueue[lbl_801A6C80->inRead] = 0;
            lbl_801A6C80->inRead = (lbl_801A6C80->inRead + 1) & 0x3F;
            lbl_801A6C80->inCount--;
        } while (lbl_801A6C80->inCount != 0 && n != 0);
    }

    if (lbl_801A6C80->outCount != 0) {
        do {
            fn_8005FDE0(lbl_801A6C80->outQueue[lbl_801A6C80->outRead]);
            lbl_801A6C80->outQueue[lbl_801A6C80->outRead] = 0;
            lbl_801A6C80->outRead = (lbl_801A6C80->outRead + 1) & 0x3F;
            lbl_801A6C80->outCount--;
        } while (lbl_801A6C80->outCount != 0);
    }

    fn_80068EB4();
    lbl_801A6C80->frames++;
    lbl_801A6C80->ready = 1;
}
#endif

__declspec(section ".fzgxpool")
u32 fn_80067DE4(void) {
	SndState *base;
	SndState *base_2;
	u32 val;
	char buf[0x404];

	base = lbl_801A6C80;
	base->command = 0xA0000110;

#ifndef __MWERKS__
	/* Host: the game thread releases every voice and track; the AX callback must not walk the table meanwhile. */
	{
		BOOL fzgx_irq = OSDisableInterrupts();
		fn_8005CBF4(0xA0000100);
		fn_800622B0();
		OSRestoreInterrupts(fzgx_irq);
	}
#else
	fn_8005CBF4(0xA0000100);
	fn_800622B0();
#endif
	fn_80069CE4(0x10, 0xA0000500, 0);

	base_2 = lbl_801A6C80;
	if (base_2->unk_454 == 0) {
		fn_80008E5C(lbl_801A6410, (void *)base_2->unk_100);
		ARFree(&val);
		base_2 = lbl_801A6C80;
		if (base_2->unk_23C != val) {
			sprintf(buf, lbl_80092C18, val);
			return val;
		}
	}

	base_2 = lbl_801A6C80;
	switch (base_2->unk_470) {
	case 0:
		fn_80024DF0(&lbl_801939B4);
		break;
	case 1:
		fn_80024378(&lbl_80193680);
		break;
	case 2:
		fn_800253F0(&lbl_80193404);
		break;
	case 3:
		fn_80025C70(&lbl_80193308);
		break;
#if VERSION == VERSION_PAL
	case 4:
		fn_80027918(&lbl_801964A8);
		break;
#endif
	}
	AXRegisterAuxACallback(0, 0);

	base_2 = lbl_801A6C80;
	switch (base_2->unk_471) {
	case 0:
		fn_80024DF0(&lbl_80193860);
		break;
	case 1:
		fn_80024378(&lbl_801934A0);
		break;
	case 2:
		fn_800253F0(&lbl_80193368);
		break;
	case 3:
		fn_80025C70(&lbl_801932A8);
		break;
	}
	AXRegisterAuxBCallback(0, 0);
	return 0;
}

__declspec(section ".fzgxpool")
void fn_80067F68(u32 arg0, u32 arg1, u32 arg2, uptr arg3, u32 arg4, uptr arg5) {
    u32 i;
    u32 j;
    u32 k;
#ifndef __MWERKS__
    BOOL fzgx_irq = OSDisableInterrupts(); /* host: the AX callback must not see the tables half-reset */
#endif

    lbl_801A6C80->outCount = 0;
    lbl_801A6C80->inCount = 0;
    lbl_801A6C80->outRead = 0;
    lbl_801A6C80->inWrite = 0;
    lbl_801A6C80->command = 0;
    lbl_801A6C80->outWrite = 0;
    lbl_801A6C80->unk_44C = 1;
    lbl_801A6C80->ready = 1;
    lbl_801A6C80->inRead = 0;
    lbl_801A6C80->unk_448 = 0;
    lbl_801A6C80->frames = 0;
    lbl_801A6C80->unk_45F = 0;
    lbl_801A6C80->unk_460 = 0;
    lbl_801A6C80->masterVolume = 0x7F;
    lbl_801A6C80->unk_462 = 1;
    lbl_801A6C80->unk_463 = 1;
    lbl_801A6C80->budget = 0x40;
    lbl_801A6C80->busy = 0;
    lbl_801A6C80->unk_470 = 0xFF;
    lbl_801A6C80->unk_471 = 0xFF;
    lbl_801A6C80->unk_472 = 0xFF;
    lbl_801A6C80->unk_473 = 0xFF;
    lbl_801A6C80->unk_46C = 0;
    lbl_801A6C80->unk_465 = 0;
    lbl_801A6C80->unk_5B18 = 0;
    lbl_801A6C80->callback = 0;
    lbl_801A6C80->unk_5B20 = -1;

    for (i = 0; i < 64; i++) {
        lbl_801A6C80->inQueue[i] = 0;
        lbl_801A6C80->outQueue[i] = 0;
    }

    for (i = 0; i < 64; i++) {
        lbl_801A6C80->voice[i].state = 0xFF;
        lbl_801A6C80->voice[i].note = 0;
        lbl_801A6C80->voice[i].hdr = 0;
        lbl_801A6C80->voice[i].obj = 0;
        lbl_801A6C80->voice[i].active = 0;
        lbl_801A6C80->voice[i].link0 = 0xFF;
        lbl_801A6C80->voice[i].link1 = 0xFF;
    }

    for (i = 0; i < 64; i++) {
        lbl_801A6C80->slot[i].unk_0 = 0;
        lbl_801A6C80->slot[i].unk_2 = 0;
        lbl_801A6C80->slot[i].unk_11 = 0x40;
        lbl_801A6C80->slot[i].unk_12 = 0;
        lbl_801A6C80->slot[i].unk_13 = 0;
        lbl_801A6C80->slot[i].unk_14 = 0;
        lbl_801A6C80->slot[i].unk_15 = 0;
    }

    for (i = 0; i < 16; i++) {
        lbl_801A6C80->chan[i].unk_0 = -1;
        lbl_801A6C80->chan[i].bank = 0;
        lbl_801A6C80->chan[i].id = 0xFF;
        lbl_801A6C80->chan[i].unk_E = 0xFF;
        lbl_801A6C80->mix[i].unk_8 = 0xFF;
        lbl_801A6C80->mix[i].unk_A = 0x7F;
        lbl_801A6C80->mix[i].unk_B = 0x7F;
        lbl_801A6C80->mix[i].unk_C = 0x40;
        lbl_801A6C80->mix[i].unk_D = 0x40;
        lbl_801A6C80->unk_184[i] = 0;
        lbl_801A6C80->unk_104[i] = 0;
        lbl_801A6C80->unk_144[i] = 0;
        lbl_801A6C80->unk_22C[i] = 0;
        lbl_801A6C80->unk_1AC[i] = 0;
        lbl_801A6C80->unk_1EC[i] = 0;
        for (j = 0; j < 16; j++) {
            for (k = 0; k < 4; k++) {
                lbl_801A6C80->voiceMap[i][j][k] = 0xFF;
            }
        }
    }

    for (i = 0; i < 16; i++) {
        lbl_801A6C80->seq[i].flags = 0;
    }

    lbl_801A6C80->unk_5A10 = 0;
    lbl_801A6C80->unk_5A12 = 0;
    for (i = 0; i < 16; i++) {
        lbl_801A6C80->chanLevel[i] = 0;
        lbl_801A6C80->unk_5A34[i] = 0;
        lbl_801A6C80->unk_5A54[i] = 0;
        lbl_801A6C80->unk_5AB4[i] = 0;
        lbl_801A6C80->unk_5AD4[i] = 0;
    }
    for (i = 0; i < 16; i++) {
        lbl_801A6C80->trackLevel[i] = 0;
        lbl_801A6C80->unk_5A94[i] = 0;
        lbl_801A6C80->trackLevelInit[i] = 0;
    }

    fn_8006A1F8();
#ifndef __MWERKS__
    OSRestoreInterrupts(fzgx_irq);
#endif
}

const s16 *const lbl_801A7348 = lbl_80092D40;

/* Retail DMAs the 0x20D0-byte waveform table rounded up to 0x20E0 (32-byte units), 16 bytes past the object. */
#ifdef __MWERKS__
#define SND_WAVE_TABLE_DMA 0x20e0
#else
#define SND_WAVE_TABLE_DMA sizeof(lbl_80092D40)
#endif

s32 fn_80068BFC(u32 arg0,u32 arg1,u32 arg2,uptr arg3,u32 arg4) {
    BOOL enabled;
    u32 *buffer;
    u32 i;
    uptr arg5 = (uptr)lbl_801A7328;
    lbl_801A6C78 = 0;
    lbl_801A6C7C = 0;
    lbl_801A6C80 = &lbl_80193B48;
    fn_80067F68(arg0,arg1,arg2,arg3,arg4,arg5);
    fn_800631EC();
    if (arg1 == 0) return -1;
    if (arg2 == 0) return -2;
    lbl_801A6C80->unk_194 = arg1;
    lbl_801A6C80->unk_23C = arg2 - 0x21e0;
    lbl_801A6C80->unk_454 = arg0;
    if (arg0 != 0) {
        if (arg3 == 0) return -3;
        if (arg4 == 0) return -4;
        lbl_801A6C80->unk_1A0 = arg4;
        lbl_801A6C80->unk_1A4 = lbl_801A6C80->unk_1A0;
        lbl_801A6C80->unk_100 = arg3;
    } else {
        lbl_801A6C80->unk_1A0 = ARAlloc(arg2);
        lbl_801A6C80->unk_1A4 = lbl_801A6C80->unk_1A0;
        enabled = OSDisableInterrupts();
        lbl_801A6C80->unk_100 = (uptr)fn_80008E34(lbl_801A6410,arg1);
        OSRestoreInterrupts(enabled);
    }
    arg4 = OSDisableInterrupts();
    buffer = (u32 *)fn_80008E34(lbl_801A6410,0x100);
    OSRestoreInterrupts(arg4);
#ifndef __MWERKS__
    if (buffer == NULL) {
        extern void OSPanic(const char *file, int line, const char *msg, ...);
        OSPanic("sasnd_core.c", __LINE__, "sound init: no heap for the 0x100-byte ARAM staging buffer");
    }
#endif
    for (i = 0; i < 64; i++) buffer[i] = 0;
    lbl_801A6C7C = 1;
    ARQPostRequest(&lbl_80193B28,0,0,1,(uptr)buffer,lbl_801A6C80->unk_1A4,0x100,fn_80065AD0);
    while (lbl_801A6C7C != 0) {}
    lbl_801A6C7C = 1;
    ARQPostRequest(&lbl_80193B28,0,0,1,(uptr)lbl_801A7348,lbl_801A6C80->unk_1A4 + 0x100,SND_WAVE_TABLE_DMA,fn_80065AC4);
    while (lbl_801A6C7C != 0) {}
    lbl_801A6C80->unk_1AC[0] = lbl_801A6C80->unk_1A4 + 0x21e0;
    lbl_801A6C80->unk_1A8 = lbl_801A6C80->unk_1A4 + 0x100;
    lbl_801A6C80->unk_104[0] = lbl_801A6C80->unk_100;
    AXRegisterAuxACallback(0,0);
    AXRegisterAuxBCallback(0,0);
    return 0;
}


/* Sentinel stored in SeqTrack.loop: no return address pending. */
#define SEQ_NO_LOOP 0xFF000000u

#pragma opt_lifetimes off
__declspec(section ".fzgxpool")
void fn_80068EB4(void) {
    u8 i;
    u8 *q;
    u8 *p;
    s32 flags;
    u32 msg;
    u32 w;
    u32 cmd;
    u32 arg;
    s32 c;
    u32 s;
    u32 b;
    u32 lo;
    u32 more;
    u32 b0;
    u32 b1;

    for (i = 0; i < 16; i++) {
        flags = ((i)[lbl_801A6C80->seq]).flags;
        if (flags == 0) {
            continue;
        }
        if (flags & 2) {
            ((i)[lbl_801A6C80->seq]).vol += ((i)[lbl_801A6C80->seq]).volStep;
            if (((i)[lbl_801A6C80->seq]).vol < 0) {
                ((i)[lbl_801A6C80->seq]).vol = 0;
            } else if (((i)[lbl_801A6C80->seq]).vol > 0x7F0000) {
                ((i)[lbl_801A6C80->seq]).vol = 0x7F0000;
            }
        }
        if (((i)[lbl_801A6C80->seq]).flags & 2) {
            ((i)[lbl_801A6C80->seq]).vol &= 0x7F0000;
            if (((i)[lbl_801A6C80->seq]).vol != ((i)[lbl_801A6C80->seq]).prevVol) {
                ((i)[lbl_801A6C80->seq]).prevVol = ((i)[lbl_801A6C80->seq]).vol;
                fn_80065A7C((((i)[lbl_801A6C80->seq]).vol << 8) | 0xA01C0000 | ((i)[lbl_801A6C80->seq]).chan);
                if (((i)[lbl_801A6C80->seq]).vol == 0) {
                    fn_80065A7C(((i)[lbl_801A6C80->seq]).chan | 0xA0000000 | 0x1200);
                    ((i)[lbl_801A6C80->seq]).flags = 0;
                } else if (((i)[lbl_801A6C80->seq]).vol == 0x7F0000) {
                    ((i)[lbl_801A6C80->seq]).flags &= 0xF9;
                }
            }
        }
        if ((((i)[lbl_801A6C80->seq]).wait >> 16) > 0) {
            continue;
        }
        p = ((i)[lbl_801A6C80->seq]).cur;
    top:
        /* labels: the event parser restarts from two nested loops */
        q = p;
        c = *p;
        if (c == 0xFF) {
            p = (u8 *)((i)[lbl_801A6C80->seq]).loop;
            if ((uptr)p == SEQ_NO_LOOP) {
                ((i)[lbl_801A6C80->seq]).flags = 0;
                continue;
            }
            for (;;) {
                w = FZGX_BE32_LOAD(p);
                p += 4;
                cmd = w >> 24;
                arg = w & 0xFFFFFF;
                if (cmd == 0) {
                    break;
                }
                if (cmd != 0x80) {
                    p = ((i)[lbl_801A6C80->seq]).base + arg;
                    if (cmd != 0x90) {
                        if (arg == 0) {
                            ((i)[lbl_801A6C80->seq]).flags = 0;
                            goto next; /* leave both loops */
                        }
                        ((i)[lbl_801A6C80->seq]).loop = SEQ_NO_LOOP;
                        goto top; /* resume parsing at p */
                    }
                } else {
                    fn_80065A7C((arg << 8) | ((i)[lbl_801A6C80->seq]).chan | 0x80);
                    if (((i)[lbl_801A6C80->seq]).flags & 0x18) {
                        msg = 0xA01C0000;
                        if (((i)[lbl_801A6C80->seq]).flags & 8) {
                            ((i)[lbl_801A6C80->seq]).flags &= 0xF5;
                        } else {
                            ((i)[lbl_801A6C80->seq]).flags &= 0xEF;
                            msg |= 0x7F00;
                        }
                        msg |= ((i)[lbl_801A6C80->seq]).chan;
                        fn_80065A7C(msg);
                    }
                }
            }
            /* command 0: call, the return address goes to loop */
            ((i)[lbl_801A6C80->seq]).loop = (uptr)p;
            p = ((i)[lbl_801A6C80->seq]).base + arg;
            goto top; /* resume parsing at p */
        }
        if (c & 0x80) {
            ((i)[lbl_801A6C80->seq]).status = *q;
            s = *q++;
        } else {
            s = ((i)[lbl_801A6C80->seq]).status;
        }
        b = *q++;
        lo = b & 0x7F;
        msg = (s << 24) | (lo << 16);
        more = b & 0x80;
        switch (s & 0xF0) {
        case 0x90:
        case 0xA0:
        case 0xB0:
        case 0xF0:
            b = *q++;
            msg |= (b & 0x7F) << 8;
            more = b & 0x80;
            break;
        case 0xE0:
            msg = (msg & 0xFF00FFFF) | (lo << 8);
            break;
        case 0xD0:
            if (((i)[lbl_801A6C80->seq]).flags2 & 0x80) {
                b1 = ((1)[q]);
                b0 = ((0)[q]);
                q += 2;
                msg &= 0xBFFFFFFF;
                msg |= ((b0 & 0x7F) << 8) | ((b1 & 0x7F) << 4);
                more = b1 & 0x80;
            }
            break;
        }
        msg |= ((i)[lbl_801A6C80->seq]).chan;
        fn_80065A7C(msg);
        if (more & 0x80) {
            p = q;
            goto top; /* another event follows without a delta time */
        }
        msg = *q++;
        if (msg & 0x80) {
            msg = (msg & 0x7F) << 7;
            msg = (msg | (*q++ & 0x7F)) & 0x3FFF;
        }
        ((i)[lbl_801A6C80->seq]).wait += msg << 16;
        ((i)[lbl_801A6C80->seq]).cur = q;
    next:;
    }
}
#pragma opt_lifetimes reset


__declspec(section ".fzgxpool")
void fn_800692A4(u32 arg0) {
    u32 v0;
    u32 v2;
    u32 v1;
    u8 i;

    if ((arg0 & 0xFF00) > 0x1900) return;
    v0 = arg0 & ~0xFF;
    v1 = arg0 & 0xF;
    v2 = arg0 & 0x80;
    switch (v0) {
    case (s32)0xA0000100:
        for (i = 0; i < 16; i++) {
            if (v2 == 0) {
                lbl_801A6C80->seq[i].flags = 0;
            } else {
                if (v1 == lbl_801A6C80->seq[i].chan) {
                    if ((lbl_801A6C80->seq[i].flags2 & 0x80) != 0) {
                        lbl_801A6C80->seq[i].flags = 0;
                    }
                } else {
                    lbl_801A6C80->seq[i].flags = 0;
                }
            }
        }
        break;
    case (s32)0xA0000200:
        for (i = 0; i < 16; i++) {
            if ((lbl_801A6C80->seq[i].flags2 & 0x80) == 0) {
                if (v2 == 0) {
                    lbl_801A6C80->seq[i].flags = 0;
                } else if (v1 != lbl_801A6C80->seq[i].chan) {
                    lbl_801A6C80->seq[i].flags = 0;
                }
            }
        }
        break;
    case (s32)0xA0000300:
        for (i = 0; i < 16; i++) {
            if ((lbl_801A6C80->seq[i].flags2 & 0x80) != 0)
                lbl_801A6C80->seq[i].flags = 0;
        }
        break;
    case (s32)0xA0001100:
        for (i = 0; i < 16; i++) {
            if (v1 == lbl_801A6C80->seq[i].chan) {
                if (v2 == 0) {
                    lbl_801A6C80->seq[i].flags = 0;
                } else if ((lbl_801A6C80->seq[i].flags2 & 0x80) != 0) {
                    lbl_801A6C80->seq[i].flags = 0;
                }
            }
        }
        break;
    case (s32)0xA0001200:
        if (v2 != 0) return;
        for (i = 0; i < 16; i++) {
            if (v1 == lbl_801A6C80->seq[i].chan &&
                (lbl_801A6C80->seq[i].flags2 & 0x80) == 0)
                lbl_801A6C80->seq[i].flags = 0;
        }
        break;
    case (s32)0xA0001300:
        for (i = 0; i < 16; i++) {
            if (v1 == lbl_801A6C80->seq[i].chan &&
                (lbl_801A6C80->seq[i].flags2 & 0x80) != 0)
                lbl_801A6C80->seq[i].flags = 0;
        }
        break;
    }
}

__declspec(section ".fzgxpool")
static inline void fn_8006953C_loop1(u32 cmd) {
    u8 i;
            for (i = 0; i < 16; i++) {
                if ((cmd & 0xF) == lbl_801A6C80->seq[i].chan && (s32)lbl_801A6C80->seq[i].flags != 0 &&
                    !(lbl_801A6C80->seq[i].flags2 & 0x80)) {
                    lbl_801A6C80->seq[i].flags &= ~1;
                }
            }
}

__declspec(section ".fzgxpool")
static inline void fn_8006953C_loop2(u32 cmd) {
    u8 i;
    for (i = 0; i < 16; i++) {
        if ((s32)lbl_801A6C80->seq[i].flags != 0 && (lbl_801A6C80->seq[i].flags2 & 0x80) &&
            (cmd & 0xF) == lbl_801A6C80->seq[i].chan) {
            lbl_801A6C80->seq[i].flags |= 6;
            lbl_801A6C80->seq[i].volStep = lbl_80092C38[(cmd >> 8) & 0x7F];
            lbl_801A6C80->seq[i].volStep = (lbl_801A6C80->seq[i].volStep ^ 0xFFFFFFFF) + 1;
        }
    }
}

__declspec(section ".fzgxpool")
void fn_8006953C(u32 cmd) {
    SndChan *fzgx_live;
    u8 idx;
    u8 *d;
    s8 found;
    struct { u8 value; } i;
    u8 j;
    u8 hit;
    u32 *p;
    u32 ofs;
    u32 off;
    u8 *rec;
    u32 sub;
    u8 *tbl;
    u8 flags;
    u8 * rec_2;

    found = -1;

    if ((cmd >> 24) == 0xA0) {
        if ((cmd & 0x00FF0000) > 0xA0000) {
            return;
        }
        switch (cmd & 0x00FF0000) {
        case 0:
            fn_800692A4(cmd);
            break;
        case 0x20000:
            for (i.value = 0; i.value < 16; i.value++) {
                if ((cmd & 0xF) == lbl_801A6C80->seq[i.value].chan && (s32)lbl_801A6C80->seq[i.value].flags != 0 &&
                    !(lbl_801A6C80->seq[i.value].flags2 & 0x80)) {
                    lbl_801A6C80->seq[i.value].flags |= 1;
                }
            }
            break;
        case 0x30000:
            fn_8006953C_loop1(cmd);
            break;
        case 0x60000:
            break;
        case 0x90000:
            lbl_801A6C80->unk_458 = cmd & 0xF;
            lbl_801A6C80->unk_448 = lbl_80092C38[((0x7F) & ((cmd >> 8)))];
            break;
        case 0xA0000:
            fn_8006953C_loop2(cmd);
            break;
        }
        return;
    }

    hit = 0;
    for (i.value = 0; i.value < 16; i.value++) {
        fzgx_live = lbl_801A6C80->chan;
        d = (u8 *)fzgx_live[i.value].bank;
        if (d == NULL) {
            continue;
        }
        p = (u32 *)(d + SND_BANK_OFS(0x24));
        ofs = 4;
        tbl = (u8 *)(FZGX_BE32_LOAD(p) + (uptr)d);
        for (j = 0; j <= tbl[0]; ofs += 4, j++) {
            p = (u32 *)(tbl + ofs);
            if ((FZGX_BE32_LOAD(p) >> 16) == (cmd >> 16)) {
                hit = 1;
                break;
            }
        }
        if (hit) {
            found = i.value;
            break;
        }
    }

    if (found != -1) {
    rec = tbl + (FZGX_BE32_LOAD(p) & 0xFFFF);
    sub = (cmd >> 8) & 0xFF;
    if (sub > rec[0]) {
        return;
    }
    rec = (u8 *)((sub << 2) + (uptr)rec); off = FZGX_BE32_LOAD(rec + 4);
    if (off == 0) {
        return;
    }
    rec_2 = tbl + off;
    idx = 0x7F;
    flags = rec_2[0];
    if (!(flags & 0x80)) {
        for (i.value = 0; i.value < 16; i.value++) {
            if ((s32)lbl_801A6C80->seq[i.value].flags != 0 && lbl_801A6C80->seq[i.value].chan == found &&
                !(lbl_801A6C80->seq[i.value].flags2 & 0x80)) {
                idx = i.value;
                break;
            }
        }
    } else if ((flags & 0x10) == 0x10) {
        for (i.value = 0; i.value < 16; i.value++) {
            if ((s32)lbl_801A6C80->seq[i.value].flags != 0 && (lbl_801A6C80->seq[i.value].flags2 & 0xF) == (flags & 0xF)) {
                idx = i.value;
                break;
            }
        }
    }
    if (idx == 0x7F) {
        for (i.value = 0; i.value < 16; i.value++) {
            if ((s32)lbl_801A6C80->seq[i.value].flags == 0) {
                idx = i.value;
                break;
            }
        }
    }
    if (idx == 0x7F) {
        for (i.value = 0; i.value < 16; i.value++) {
            if (lbl_801A6C80->seq[i.value].flags2 & 0x80) {
                idx = i.value;
                break;
            }
        }
    }

#ifndef __MWERKS__
    /* Retail bug kept under MWCC: with the 16 seq[] entries all running and none a finished 0x80 one, idx is
     * still 0x7F and the stores below land in seq[127], inside the voice array. The request is refused the way
     * an unknown command is. */
    if (idx == 0x7F) {
#if VERSION != VERSION_PAL
        if (lbl_801A6C80->callback != NULL) {
            lbl_801A6C80->callback(-3, cmd);
        }
#endif
        return;
    }
#endif
    lbl_801A6C80->seq[idx].chan = found;
    lbl_801A6C80->seq[idx].tempo = 0x10000;
    lbl_801A6C80->seq[idx].cmd = cmd;
    lbl_801A6C80->seq[idx].wait = 0;
    lbl_801A6C80->seq[idx].flags2 = rec_2[0];
    if (!(lbl_801A6C80->seq[idx].flags2 & 0x80)) {
        lbl_801A6C80->seq[idx].flags = 0x90;
        lbl_801A6C80->seq[idx].base = rec_2;
        lbl_801A6C80->seq[idx].loop = (uptr)(rec_2 + 4);
        lbl_801A6C80->seq[idx].cur = lbl_801A6608;
        if (lbl_801A6C80->unk_448 == 0) {
            lbl_801A6C80->seq[idx].vol = 0x7F0000;
            lbl_801A6C80->seq[idx].prevVol = 0x7F0000;
        } else if (lbl_801A6C80->unk_458 == found) {
            lbl_801A6C80->seq[idx].volStep = lbl_801A6C80->unk_448;
            lbl_801A6C80->seq[idx].vol = 0;
            lbl_801A6C80->seq[idx].prevVol = 0;
            lbl_801A6C80->seq[idx].flags ^= 0x98;
            lbl_801A6C80->unk_448 = 0;
        } else {
            lbl_801A6C80->seq[idx].vol = 0x7F0000;
            lbl_801A6C80->seq[idx].prevVol = 0x7F0000;
        }
    } else {
        lbl_801A6C80->seq[idx].flags = 0x80;
        lbl_801A6C80->seq[idx].loop = 0xFF000000;
        lbl_801A6C80->seq[idx].cur = rec_2 + 1;
    }
    fn_80068EB4();
    }
#if VERSION != VERSION_PAL
    else if (lbl_801A6C80->callback != NULL) {
        lbl_801A6C80->callback(-3, cmd);
    }
#endif
}

__declspec(section ".fzgxpool")
void fn_80069AE0(void) {
    u32 flags = lbl_801A6C80->command;

    if ((flags & 0x40) == 0) {
        fn_8006953C(flags);
    }
}

#if VERSION == VERSION_PAL && !defined(__MWERKS__)
/* Host definition of PAL's sequencer time step (retail: the asm of the auto unit that follows this fragment; USA has it inline in fn_80067974, whose text is kept
 * above): the milliseconds since the last call, rounded, taken off the wait of every running sequence. PAL also counts the steps in `frames`. Retail returns
 * 1 when a millisecond passed; its only caller ignores it. */
void fn_8006A3A4(void) {
    u32 tick;
    u32 elapsed;
    u8 i;
    s32 active;

    tick = OSGetTick();
    /* OSTicksToMilliseconds, rounded */
    elapsed = floor((f32)(0.5 + (f32)(((tick - lbl_801A6C80->lastTick) * 8) / (OS_TIMER_CLOCK / 125000)) / 1000.0));
    lbl_801A6C80->elapsed = elapsed;
    if (elapsed != 0) {
        for (i = 0; i < 0x10; i++) {
            active = lbl_801A6C80->seq[i].flags;
            if (active != 0 && !(active & 1)) {
                lbl_801A6C80->seq[i].wait -= lbl_801A6C80->seq[i].tempo * elapsed;
                lbl_801A6C80->frames++;
            }
        }
    }
    lbl_801A6C80->lastTick = tick;
}
#endif
