/* PAL (GFZP01) sub-range fragment of dol/sasnd/sasnd_voice.c (lot 42): the USA source with the functions of this run only (PAL spellings, if any, from the lot spec). USA does not build this file. */
#pragma section code_type ".fzgxpool"
#pragma section code_type ".text"
#include "sasnd/sasnd.h"
#include "fzgx_endian.h"
#include "fzgx_ppcfp_f64.h"
#include "fzgx_ppcfp_fma64.h"
#pragma use_lmw_stmw on

/* MSL __float_nan / __float_huge */
extern u32 lbl_801A6648[];
extern u32 lbl_801A664C[];

#define NAN (*(float *)lbl_801A6648)
#define INFINITY (*(float *)lbl_801A664C)

/* Host: the audio callback and the game thread both release voices (obj cleared before state, retail
 * order); a slot whose obj is already NULL is being released on the other thread (M-112, M-114). */
#ifdef __MWERKS__
#define SND_HOST_VOICE_LIVE(i)
#else
#define SND_HOST_VOICE_LIVE(i) && lbl_801A6C80->voice[i].obj != NULL
#endif

/* GFZP01 differs from USA/JP in the voice code below (PAL retail: auxiliary levels in 16.16 fixed point, the pan
 * curve index, the sample-rate converter type and low-pass filter of a note, PCM loop ends, link reset of mono voices).
 * USA/JP expand to the original text. */
#if VERSION == VERSION_PAL
/* Index into the left/right curve tables: level / 4, minus one only above 15 (USA: level / 4 - 1). */
static inline u32 fzgx_pal_curve_idx(s16 level) {
    u32 idx = (level / 4) & 0xFF;

    if (idx > 15) {
        idx--;
    }
    return (u8)idx;
}

static inline void fzgx_pal_set_lpf(void *voice, const SndNote *note);

#define SND_CURVE_IDX(level) fzgx_pal_curve_idx(level)
/* PAL retail stores the auxiliary sends in 16.16 fixed point (`slwi 16` before the voice+0x9C/0xA8 stores in PAL's fn_8005DF28);
 * its AXARTAddSound/AXARTServiceSound shift them back (`srawi 16`, dolphin/axart_lpf.h). */
#define SND_AUX_LEVEL(x) ((x) << 16)
#define SND_SRC_TYPE(note) ((note)->unk_2F)
#define SND_SET_LPF(voice, note) fzgx_pal_set_lpf(voice, note)
#define SND_LOOP_END(usa, pal) (pal)
#define SND_PCM_END_ADJ - 1
#define SND_MONO_UNLINK(wave, v) if ((wave)->stereo != 1) { (v)->link0 = 0xFF; (v)->link1 = 0xFF; }
/* Leaving surround with the effect bank loaded stops the effects first (PAL fn_8005EC20). */
#define SND_FX_SURROUND_OFF() if (fn_80021928() == 2 && lbl_801A6C80->unk_470 == 4) { fn_8006331C(0, 0x7f); }
#else
#define SND_CURVE_IDX(level) (((level) / 4 - 1) & 0xFF)
#define SND_AUX_LEVEL(x) (x)
#define SND_SRC_TYPE(note) 1
#define SND_SET_LPF(voice, note)
#define SND_LOOP_END(usa, pal) (usa)
#define SND_PCM_END_ADJ
#define SND_MONO_UNLINK(wave, v)
#define SND_FX_SURROUND_OFF()
#endif

extern f64 __frsqrte(f64);
extern f64 __fabs(f64);

static inline double sqrt(double x);

static const s16 lbl_800929D8[16] = {
    -900, -420, -390, -360, -330, -300, -270, -240, -210, -180, -150, -120, -90, -60, -30, 0
};
static const u8 lbl_800929F8[32] = {
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xEF, 0xDF, 0xCF, 0xBF, 0xAF, 0x9F, 0x8F, 0x7F, 0x6F, 0x5F, 0x4F, 0x3F, 0x2F, 0x1F, 0x0F, 0x00
};
static const u8 lbl_80092A18[32] = {
    0x0F, 0x1F, 0x2F, 0x3F, 0x4F, 0x5F, 0x6F, 0x7F, 0x8F, 0x9F, 0xAF, 0xBF, 0xCF, 0xDF, 0xEF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x00
};
static const u8 lbl_80092A38[128] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x01,
    0x01, 0x02, 0x02, 0x02, 0x02, 0x03, 0x03, 0x04, 0x04, 0x05, 0x05, 0x06, 0x07, 0x07, 0x08, 0x09,
    0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x13, 0x14, 0x15, 0x17, 0x18, 0x1A, 0x1C, 0x1D,
    0x1F, 0x21, 0x23, 0x25, 0x27, 0x29, 0x2B, 0x2E, 0x30, 0x32, 0x34, 0x36, 0x38, 0x3A, 0x3C, 0x3E,
    0x40, 0x42, 0x44, 0x46, 0x48, 0x4A, 0x4C, 0x4E, 0x50, 0x52, 0x54, 0x57, 0x59, 0x5B, 0x5D, 0x5E,
    0x60, 0x62, 0x64, 0x65, 0x67, 0x68, 0x6A, 0x6B, 0x6C, 0x6E, 0x6F, 0x70, 0x71, 0x72, 0x73, 0x74,
    0x75, 0x76, 0x77, 0x77, 0x78, 0x79, 0x79, 0x7A, 0x7B, 0x7B, 0x7C, 0x7C, 0x7C, 0x7D, 0x7D, 0x7D,
    0x7E, 0x7E, 0x7E, 0x7E, 0x7E, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F
};
static const u8 lbl_80092AB8[128] = {
    0x00, 0x0B, 0x0F, 0x13, 0x16, 0x19, 0x1B, 0x1D, 0x1F, 0x21, 0x23, 0x25, 0x27, 0x28, 0x2A, 0x2B,
    0x2D, 0x2E, 0x2F, 0x31, 0x32, 0x33, 0x34, 0x36, 0x37, 0x38, 0x39, 0x3A, 0x3B, 0x3C, 0x3D, 0x3E,
    0x3F, 0x40, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x49, 0x4A, 0x4B, 0x4C, 0x4D,
    0x4E, 0x4E, 0x4F, 0x50, 0x51, 0x52, 0x52, 0x53, 0x54, 0x55, 0x55, 0x56, 0x57, 0x58, 0x58, 0x59,
    0x5A, 0x5A, 0x5B, 0x5C, 0x5C, 0x5D, 0x5E, 0x5E, 0x5F, 0x60, 0x60, 0x61, 0x62, 0x62, 0x63, 0x64,
    0x64, 0x65, 0x66, 0x66, 0x67, 0x67, 0x68, 0x69, 0x69, 0x6A, 0x6A, 0x6B, 0x6C, 0x6C, 0x6D, 0x6D,
    0x6E, 0x6E, 0x6F, 0x70, 0x70, 0x71, 0x71, 0x72, 0x72, 0x73, 0x74, 0x74, 0x75, 0x75, 0x76, 0x76,
    0x77, 0x77, 0x78, 0x78, 0x79, 0x79, 0x7A, 0x7A, 0x7B, 0x7B, 0x7C, 0x7C, 0x7D, 0x7D, 0x7E, 0x7F
};

extern void fn_80060BDC(u32);
extern void fn_80063F38(u16 event, u8 channel);
extern u32 fn_8006953C(u32);
extern void fn_8006413C(u16);
void fn_8005DB68(s16 arg0, f32 arg1, s16 arg2, s16 *arg3, s16 *arg4);
void fn_8005FBDC(u32 index);
void fn_8005FCD8(u32 arg0);
extern f32 AXARTSine[];
extern f32 AXARTSquare[];
extern f32 AXARTSaw[];
extern f32 AXARTReverseSaw[];
extern f32 AXARTTriangle[];
extern f32 AXARTNoise[];

extern u32 rand(void);
extern s32 fn_80063EF4(u8, u8, u8);
extern s32 fn_8006496C(u8);
extern void AXARTInitSound(void *, void *, u32);
extern f64 fn_80088578(f64);
extern void fn_80023568(void *, u16 *);
extern void fn_80023284(void *, SndVoiceParams *);
extern void fn_80023394(void *, SndAdpcm *);
extern void fn_800230A4(void *, s32);
extern void AXARTInitArtPanning(void *);
extern void AXARTInitArtPitch(void *);
extern void AXARTInitArtVolume(void *);
extern void AXARTInitArtAuxAVolume(void *);
extern void AXARTInitArtAuxBVolume(void *);
extern void AXARTInitArtVolumeEnv(void *);
extern void AXARTInitArtPitchMod(void *);
extern void AXARTInitArtVolumeMod(void *);
extern void AXARTInitLfo(void *, f32 *, u32, f32);
extern void AXARTAddArticulator(void *, void *);
extern void AXARTAddSound(void *);
extern void fn_80026E04(void *);
extern void fn_80026DD4(void *);
extern void fn_80026E84(void *);
extern void fn_80026E54(void *);
extern void fn_80026FB8(void *, s16);
extern void fn_80023168(void *, u16);
extern void fn_80020CB0(void *, u32);
extern void fn_80026D70(void *);
extern void fn_80020ABC(void *);
extern void AXARTRemoveSound(void *);

extern void fn_80064A30(u16, u32);
extern void fn_800643F4(u16);
extern void fn_800622B0(void);
extern u32 fn_80021928(void);
extern void fn_80021914(u32);
extern u32 fn_80025EEC(void);
extern void fn_80025EE4(u32);
extern void fn_800647B8(u32);
extern u32 fn_80069AE0(void);
extern void fn_80064230(u16, u16);
extern void fn_800641A8(u16);
extern void fn_80065528(u32);
extern void fn_80065390(void);
extern void fn_8006331C(u8, u8);
extern void fn_80062654(void);
extern void fn_80064E84(u8, u8);

void fn_8005C298(s32 id, u8 mode);

static inline s16 Pitch(u8 slot, u8 *seq, u8 key, SndHeader *hdr, s16 *rnd, SndNote *note);

void fn_8005C478(u32 voice);

#define LEVEL(dst, v)                                                    \
    if ((v) != 0) {                                                      \
        dst = (10.0 * (20.0 * fn_80088578(v / 127.0f)));     \
    } else {                                                             \
        dst = -904;                                                      \
    }

void fn_8005C5C8(s32 arg0);

static inline void fn_8005C7C0_levels(u8 *tbl, s16 arg0, f32 arg1, s16 arg2, s32 *arg3, s32 *arg4);

void fn_8005C7C0(u32 arg0);

static inline void fn_8005C9D8_levels(u8 *tbl, s16 arg0, f32 arg1, s16 arg2, s32 *arg3, s32 *arg4);

void fn_8005C9D8(u32 arg0);

#if VERSION == VERSION_PAL
/* PAL only: a note's surround pan follows the track's value when the note has none (event 0xB00B, fn_80064A30). */
void fn_8005E128(u32 voice);
#endif

void fn_8005CBF4(u32 arg0);

s16 fn_8005D258(SndHeader *arg0, SndNote *info, u8 slot, u8 count, f32 *out_db, s16 *out_level);

static inline void stop(u32 i);
s32 fn_8005D5A4(SndNote *arg0);

void fn_8005DB68(s16 arg0, f32 arg1, s16 arg2, s16 *arg3, s16 *arg4) {
    u32 idx = SND_CURVE_IDX(arg0);
    f32 a;
    f32 b;

    a = arg1 + (f32)(20.0 * fn_80088578(lbl_800929F8[idx] / 255.0f));
    b = arg1 + (f32)(20.0 * fn_80088578(lbl_80092A18[idx] / 255.0f));

    *arg3 = (s16)(s32)FZGX_ADD_MUL((f32)arg2, 10.0f, a);
    *arg4 = (s16)(s32)FZGX_ADD_MUL((f32)arg2, 10.0f, b);

    if (*arg3 < -960) {
        *arg3 = -960;
    }
    if (*arg4 < -960) {
        *arg4 = -960;
    }
}

static inline void StereoLevels(s16 arg0, f32 arg1, s16 arg2, s16 *arg3, s16 *arg4);

static inline void KillVoice(u32 arg0);

static inline s32 fn_scale(s32 x, s32 range, u8 slot);

static inline SndWave *GetBankWave(u16 sample);

void fn_8005DCEC(u16 *arg0, u8 arg1);

void fn_8005FBDC(u32 index);

void fn_8005FCD8(u32 arg0);

#pragma opt_dead_assignments off
void fn_8005FDE0(u32 arg0);
#pragma opt_dead_assignments reset

#pragma opt_dead_assignments reset
