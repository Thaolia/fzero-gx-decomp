/* Previously matched Japan/PAL units of sound.c, retained until that TU matches those releases as one unit. */
#include "types.h"
#include "rel_module.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/sound.h"

extern void *lbl_801A6410;
extern void fn_1_44A4(void);
extern int fn_80008E84(int heap);
extern void *fn_1_45D0(int heap, s32 size, const char *file, int line);
extern void fn_1_46B4(int heap, void *ptr, const char *file, int line);
extern s8 lbl_1_bss_6EAA6;
extern u8 lbl_1_bss_6EAA4;
extern void fn_80067974(void);
extern void AXARTServiceSounds(void);
extern void fn_80026FE0(void);
extern u8 lbl_1_bss_6EAA8[8];
extern u8 lbl_1_bss_6EAB0;
extern void ARInit(u8 *arg0, int arg1);
extern void ARQInit(void);
extern u8 lbl_1_bss_6F1E1;
extern void fn_1_A2DF4(s32, u32, s32);
extern void fn_1_A2E24(u32 arg0, u32 arg1, s32 arg2);
extern void fn_80008BEC(void *, s32, s32);
extern void fn_1_A0680(void);
extern void fn_80067898(u32);
extern void fn_800674FC(u16 arg0, u32 arg1, s16 arg2);
extern s32 camera_get_mode(void);
extern u8 lbl_1_bss_6F2D8[62];
extern void fn_80067344(s32, s32, u32, s32);
extern void fn_1_A5470(s32 value);
extern u32 fn_1_3F13C(void);
extern u32 fn_1_EB0B0(void);
extern s32 fn_1_F1B94(void);
extern u32 lbl_1_rodata_45D0[];
extern u32 lbl_1_rodata_4718[];
extern u32 lbl_1_rodata_4730[];
extern u32 lbl_1_rodata_47A8[];
extern u8 lbl_1_bss_6F41C[260];
extern s32 fn_1_86690(s32 value);
extern const u32 lbl_1_rodata_4820[41];
extern int fn_8004C658(void *obj);
extern int fn_8004BBCC(void *obj);
extern void ADXT_Pause(void *obj, int arg);
extern int fn_1_3FC38(void);

extern void fn_1_A2DF4(s32, u32, s32);
extern void fn_80008BEC(void *, s32, s32);
extern s32 fn_1_86690(s32 value);
extern void fn_80067344(s32 arg0, s32 arg1, u32 arg2, s32 arg3);
extern void fn_80067898(u32 value);
extern const u32 lbl_1_rodata_4820[41];

extern void *lbl_801A6410;
extern void fn_1_44A4(void);

extern void *lbl_801A6410;
extern void fn_1_44A4(void);
extern void *fn_1_45D0(int heap, s32 size, const char *file, int line);
extern s32 fn_80063094(s32 arg0, s32 arg1, s32 arg2);
extern void fn_80065D70(int);

/* fzgx:begin fn_1_A2D84 */
void fn_1_A2D84(u32 arg0) {
    if (lbl_1_bss_6F1D8 == 0 && lbl_1_bss_6F1DC <= 0x2D) {
        fn_80067898(arg0);
    }
}
/* fzgx:end fn_1_A2D84 */

/* fzgx:begin fn_1_A2DC4 */
void fn_1_A2DC4(u32 arg0) {
    if (lbl_1_bss_6F1DC <= 0x2D) {
        fn_80067898(arg0);
    }
}
/* fzgx:end fn_1_A2DC4 */

/* fzgx:begin fn_1_A2E5C noprologue */
#include "types.h"

typedef struct {
    u8 unk_0[0x740];
    u8 unk_740;
    u8 unk_741[3];
    u32 unk_744;
    u8 unk_748[4];
    u8 unk_74C[0xE0];
    u8 unk_82C;
} SoundState;

typedef struct {
    u8 unk_0[0x3A0];
    void *unk_3A0;
} SoundObject;

typedef struct {
    u8 unk_0[0x6C0];
    s16 unk_6C0;
} SoundData;

#ifdef __MWERKS__
extern SoundState lbl_1_bss_6EA98;
#else
/* sound_state.h: the slots, the slot count and the mix counters are separate typed objects */
#include "rel/main_rel/globals.h"
#include "rel/main_rel/sound.h"
#include "rel/main_rel/sound_state.h"
extern SoundSlots lbl_1_bss_6F1E4;
#define SND_SLOTS lbl_1_bss_6F1E4
extern s8 lbl_1_bss_6F2C4;
#endif

extern s32 fn_1_3F864(void);
extern s8 fn_1_86690(s8 arg0);
extern SoundObject *fn_1_86854(s8 arg0);
extern void fn_1_14E9E4(s16 arg0, void *arg1);
extern void fn_80067344(u32 arg0, u32 arg1, u32 arg2, u32 arg3);
extern void fn_80067898(u32 arg0);

extern u32 lbl_1_rodata_451C[5];
extern u32 lbl_1_rodata_4478[41];

#ifdef __MWERKS__
void fn_1_A2E5C(s32 arg0, s32 arg1) {
    SoundState *state = &lbl_1_bss_6EA98;
    s16 local[8];
    u8 *entry;
    s8 i;

    if (fn_1_3F864() != 0) {
        entry = &state->unk_74C[0];
        i = 0;
        while (i < (s8)state->unk_82C) {
            if (arg0 == entry[1] && entry[2] != 0) {
                fn_80067344(1, 0x10, 0xB0270000, entry[2]);
                if (arg1 != 0) {
                    if (state->unk_740 == 0 && state->unk_744 <= 0x2D) {
                        fn_80067898(0xA9090B00);
                    }
                } else if (fn_1_86690(arg0) > 0x28) {
                    SoundData *data;
                    u32 snd;
                    s16 half;
                    data = (SoundData *)fn_1_86854(fn_1_86690(arg0))->unk_3A0;
                    fn_1_14E9E4(data->unk_6C0, local);
                    half = (local[4] >> 1);
                    snd = lbl_1_rodata_451C[half];
                    if (state->unk_740 == 0 && state->unk_744 <= 0x2D) {
                        fn_80067898(snd);
                    }
                } else {
                    u32 snd = lbl_1_rodata_4478[fn_1_86690(arg0)];
                    if (state->unk_740 == 0 && state->unk_744 <= 0x2D) {
                        fn_80067898(snd);
                    }
                }
            }
            entry += 0x14;
            i++;
        }
    }
}
#else
void fn_1_A2E5C(s32 arg0, s32 arg1) {
    s16 local[8];
    SoundSlot *entry;
    s8 i;

    if (fn_1_3F864() != 0) {
        entry = SND_SLOTS.slot;
        i = 0;
        while (i < lbl_1_bss_6F2C4) {
            if (arg0 == entry->id && entry->unk_2 != 0) {
                fn_80067344(1, 0x10, 0xB0270000, entry->unk_2);
                if (arg1 != 0) {
                    if (lbl_1_bss_6F1D8 == 0 && lbl_1_bss_6F1DC <= 0x2D) {
                        fn_80067898(0xA9090B00);
                    }
                } else if (fn_1_86690(arg0) > 0x28) {
                    SoundData *data;
                    u32 snd;
                    s16 half;
                    data = (SoundData *)fn_1_86854(fn_1_86690(arg0))->unk_3A0;
                    fn_1_14E9E4(data->unk_6C0, local);
                    half = (local[4] >> 1);
                    snd = lbl_1_rodata_451C[half];
                    if (lbl_1_bss_6F1D8 == 0 && lbl_1_bss_6F1DC <= 0x2D) {
                        fn_80067898(snd);
                    }
                } else {
                    u32 snd = lbl_1_rodata_4478[fn_1_86690(arg0)];
                    if (lbl_1_bss_6F1D8 == 0 && lbl_1_bss_6F1DC <= 0x2D) {
                        fn_80067898(snd);
                    }
                }
            }
            entry++;
            i++;
        }
    }
}
#endif
/* fzgx:end fn_1_A2E5C */

/* fzgx:begin fn_1_A31E4 noprologue */
#include "types.h"

extern const struct fn_1_A31E4_lbl_1_rodata_4540_pool {
    f32 unk_0;
} lbl_1_rodata_4540;

typedef struct {
    u8 unk_0;
    u8 unk_1;
    u8 unk_2;
    u8 unk_3[7];
    u8 unk_A;
    u8 unk_B[9];
} SoundEntry;

typedef struct {
    u8 unk_0[0x1C];
    u32 unk_1C;
    s8 unk_20[0x720];
    u8 unk_740;
    u8 unk_741[3];
    u32 unk_744;
    u8 unk_748[4];
    SoundEntry unk_74C[4];
    u8 unk_79C[0xC];
    s8 unk_7A8;
    s8 unk_7A9;
} SoundState;

typedef struct {
    u8 b0 : 4;
    u8 b4 : 1;
    u8 b5 : 3;
    u8 pad[5];
} BssA88;

typedef struct {
    u8 b0 : 4;
    u8 b4 : 1;
    u8 b5 : 3;
} BssCC0;

#ifdef __MWERKS__
extern SoundState lbl_1_bss_6EA98;
#else
/* sound_state.h: the slots, the control flags and the race counters are separate typed objects */
#include "rel/main_rel/globals.h"
#include "rel/main_rel/sound.h"
#include "rel/main_rel/sound_state.h"
extern SoundSlots lbl_1_bss_6F1E4;
#define SND_SLOTS lbl_1_bss_6F1E4
#define SND_CONTROL (*(SoundControl *)&lbl_1_bss_6EAB4)
extern SoundRaceState lbl_1_bss_6F23C;
#endif
extern BssA88 lbl_1_bss_A88[4];
extern BssCC0 lbl_1_bss_CC0[152];

extern s32 fn_1_3F864(void);
extern s32 fn_1_3F854(void);
extern u32 fn_1_864E8(s32 arg0);
extern u32 fn_1_86514(s32 arg0);
extern f32 fn_1_8652C(s32 arg0);
extern s16 fn_1_3F0C8(void);
extern void fn_80067344(u32 arg0, u32 arg1, u32 arg2, u32 arg3);
extern void fn_80067898(u32 arg0);

#ifdef __MWERKS__
void fn_1_A31E4(void) {
    SoundState *state = &lbl_1_bss_6EA98;
    SoundEntry *tbl;
    s32 n;
    s32 count = 0;
    u8 count2;
    s32 id;
    u32 flags;
    f32 f;
    s32 i;
    count2 = 0;

    if (fn_1_3F864() != 0) {
        n = fn_1_3F854();
        tbl = state->unk_74C;
        for (i = 0; i < n; i++) {
            id = tbl[i].unk_1;
            flags = fn_1_864E8(id);
            if (id != 0xFF && !(flags & 0x280)) {
                if ((fn_1_86514(id) >> 27) & 1) {
                    if (!(state->unk_1C & 0x20)) {
                        fn_80067344(1, 7, 0xB0070000, tbl[i].unk_A);
                    }
                    count++;
                }
                if (lbl_1_bss_A88[i].b4) {
                    count2++;
                }
                f = fn_1_8652C(id);
                if (lbl_1_bss_CC0[i].b4 && f > lbl_1_rodata_4540.unk_0 && fn_1_3F0C8() != 0x28) {
                    fn_80067344(1, 0x10, 0xB0270000, tbl[i].unk_2);
                    if (state->unk_740 == 0 && state->unk_744 <= 0x2D) {
                        fn_80067898(0xA9091500);
                    }
                }
            }
        }
        if (state->unk_7A8 < (u8)count) {
            if (state->unk_740 == 0 && state->unk_744 <= 0x2D) {
                fn_80067898(0xA9090C00);
            }
        } else if (state->unk_7A8 > (u8)count && (u8)count == 0) {
            if (state->unk_740 == 0 && state->unk_744 <= 0x2D) {
                fn_80067898(0xA9090D00);
            }
        }
        if (state->unk_7A9 > count2 && count2 == 0) {
            if (state->unk_740 == 0 && state->unk_744 <= 0x2D) {
                fn_80067898(0xA9091600);
            }
        }
        state->unk_7A8 = count;
        state->unk_7A9 = count2;
    }
}
#else
void fn_1_A31E4(void) {
    SoundEntry *tbl;
    s32 n;
    s32 count = 0;
    u8 count2;
    s32 id;
    u32 flags;
    f32 f;
    s32 i;
    count2 = 0;

    if (fn_1_3F864() != 0) {
        n = fn_1_3F854();
        tbl = (SoundEntry *)SND_SLOTS.slot;
        for (i = 0; i < n; i++) {
            id = tbl[i].unk_1;
            flags = fn_1_864E8(id);
            if (id != 0xFF && !(flags & 0x280)) {
                if ((fn_1_86514(id) >> 27) & 1) {
                    if (!(SND_CONTROL.flags & 0x20)) {
                        fn_80067344(1, 7, 0xB0070000, tbl[i].unk_A);
                    }
                    count++;
                }
                if (lbl_1_bss_A88[i].b4) {
                    count2++;
                }
                f = fn_1_8652C(id);
                if (lbl_1_bss_CC0[i].b4 && f > lbl_1_rodata_4540.unk_0 && fn_1_3F0C8() != 0x28) {
                    fn_80067344(1, 0x10, 0xB0270000, tbl[i].unk_2);
                    if (lbl_1_bss_6F1D8 == 0 && lbl_1_bss_6F1DC <= 0x2D) {
                        fn_80067898(0xA9091500);
                    }
                }
            }
        }
        if (lbl_1_bss_6F23C.unk_4 < (u8)count) {
            if (lbl_1_bss_6F1D8 == 0 && lbl_1_bss_6F1DC <= 0x2D) {
                fn_80067898(0xA9090C00);
            }
        } else if (lbl_1_bss_6F23C.unk_4 > (u8)count && (u8)count == 0) {
            if (lbl_1_bss_6F1D8 == 0 && lbl_1_bss_6F1DC <= 0x2D) {
                fn_80067898(0xA9090D00);
            }
        }
        if (lbl_1_bss_6F23C.unk_5 > count2 && count2 == 0) {
            if (lbl_1_bss_6F1D8 == 0 && lbl_1_bss_6F1DC <= 0x2D) {
                fn_80067898(0xA9091600);
            }
        }
        lbl_1_bss_6F23C.unk_4 = count;
        lbl_1_bss_6F23C.unk_5 = count2;
    }
}
#endif
/* fzgx:end fn_1_A31E4 */

/* fzgx:begin fn_1_A358C noprologue */
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/sound.h"

extern void *lbl_801A6410;
extern void fn_1_44A4(void);
extern int fn_80008E84(int heap);
extern void *fn_1_45D0(int heap, s32 size, const char *file, int line);
extern void fn_1_46B4(int heap, void *ptr, const char *file, int line);
extern s8 lbl_1_bss_6EAA6;
extern u8 lbl_1_bss_6EAA4;
extern void fn_80067974(void);
extern void AXARTServiceSounds(void);
extern void fn_80026FE0(void);
extern u8 lbl_1_bss_6EAA8[8];
extern u8 lbl_1_bss_6EAB0;
extern void ARInit(u8 *arg0, int arg1);
extern void ARQInit(void);
extern u8 lbl_1_bss_6F1E1;
extern void fn_1_A2DF4(s32, u32, s32);
extern void fn_1_A2E24(u32 arg0, u32 arg1, s32 arg2);
extern void fn_80008BEC(void *, s32, s32);
extern void fn_1_A0680(void);
extern void fn_80067898(u32);
extern void fn_800674FC(u16 arg0, u32 arg1, s16 arg2);
extern s32 camera_get_mode(void);
extern u8 lbl_1_bss_6F2D8[62];
extern void fn_80067344(s32, s32, u32, s32);
extern void fn_1_A5470(s32 value);
extern u32 fn_1_3F13C(void);
extern u32 fn_1_EB0B0(void);
extern s32 fn_1_F1B94(void);
extern u32 lbl_1_rodata_45D0[];
extern u32 lbl_1_rodata_4718[];
extern u32 lbl_1_rodata_4730[];
extern u32 lbl_1_rodata_47A8[];
extern u8 lbl_1_bss_6F41C[260];
extern s32 fn_1_86690(s32 value);
extern const u32 lbl_1_rodata_4820[41];
extern int fn_8004C658(void *obj);
extern int fn_8004BBCC(void *obj);
extern void ADXT_Pause(void *obj, int arg);
extern int fn_1_3FC38(void);

extern void fn_1_A2DF4(s32, u32, s32);
extern void fn_80008BEC(void *, s32, s32);
extern s32 fn_1_86690(s32 value);
extern void fn_80067344(s32 arg0, s32 arg1, u32 arg2, s32 arg3);
extern void fn_80067898(u32 value);
extern const u32 lbl_1_rodata_4820[41];

extern void *lbl_801A6410;
extern void fn_1_44A4(void);

extern void *lbl_801A6410;
extern void fn_1_44A4(void);
extern void *fn_1_45D0(int heap, s32 size, const char *file, int line);
extern s32 fn_80063094(s32 arg0, s32 arg1, s32 arg2);
extern void fn_80065D70(int);

extern s32 fn_1_3F864(void);
extern u32 fn_1_864E8(s32 arg0);
extern void fn_80067898(u32 arg0);
/* WARNING: compiler-diff device, not original code: opt_propagation off; removal changes 12 disassembly lines (sound/fn_1_A358C.c) */
#pragma opt_propagation off
#ifdef __MWERKS__
void fn_1_A358C(s32 arg0) {
    u8* base = (u8*)&lbl_1_bss_6EA98;
    u8* entry;
    u32* flags;
    s32 id = arg0;
    s32 i;
    if (fn_1_3F864() != 0) {
        entry = base + 0x74C;
        flags = (u32*)(base + 0x830);
        i = 0;
        while (i < (s8)base[0x82C]) {
            if (id == entry[1] && entry[2] != 0 && (fn_1_864E8(id) & 0x400) != 0 &&
                (*flags & 0x400) == 0 && base[0x740] == 0 && *(u32*)(base + 0x744) <= 0x2D) {
                fn_80067898(0xA9091000);
            }
            entry += 0x14;
            flags++;
            i++;
        }
    }
}
#else
#include "rel/main_rel/sound_state.h"
extern SoundSlots lbl_1_bss_6F1E4;
#define SND_SLOTS lbl_1_bss_6F1E4
extern s8 lbl_1_bss_6F2C4;
extern u32 lbl_1_bss_6F2C8[4];

void fn_1_A358C(s32 arg0) {
    SoundSlot *entry;
    u32 *flags;
    s32 id = arg0;
    s32 i;
    if (fn_1_3F864() != 0) {
        entry = SND_SLOTS.slot;
        flags = lbl_1_bss_6F2C8;
        i = 0;
        while (i < lbl_1_bss_6F2C4) {
            if (id == entry->id && entry->unk_2 != 0 && (fn_1_864E8(id) & 0x400) != 0 &&
                (*flags & 0x400) == 0 && lbl_1_bss_6F1D8 == 0 && lbl_1_bss_6F1DC <= 0x2D) {
                fn_80067898(0xA9091000);
            }
            entry++;
            flags++;
            i++;
        }
    }
}
#endif
/* fzgx:end fn_1_A358C */

/* fzgx:begin fn_1_A3D5C noprologue */
#include "types.h"
#include "dolphin/os/OSFastCast.h"

typedef struct {
    f32 x, y, z;
} SndVec;

extern s16 camera_get_mode(void);
#ifdef __MWERKS__
/* WARNING: compiler-diff device, not original code: both definitions take an int car index, but declaring
 * them so renumbers this unit's float literals and changes the index setup; MWCC keeps pointer prototypes */
extern void fn_1_862D4(void *, SndVec *);
extern f32 fn_1_8652C(void *);
#define SND_CAR_INDEX(x) ((void *)(x))
#else
extern void fn_1_862D4(int index, SndVec *out);
extern f32 fn_1_8652C(int index);
#define SND_CAR_INDEX(x) ((int)(uptr)(x))
#endif
extern s32 fn_1_5910(void);
extern void fn_1_681C(u32, SndVec *);
extern s32 fn_1_58C4(void);
extern u32 lbl_8006DCA4(void);
extern void lbl_8006E1B0(SndVec *, SndVec *);
extern void fn_8006EF10(void *, s16 *, s16 *);
extern f32 lbl_8006D188(s32);
extern u32 OSGetSoundMode(void);

#pragma pool_data off

#define ABS(x) __abs(x)
#define SQ(x) ((x) * (x))
static inline f32 CLAMP(f32 x, f32 lo, f32 hi) {
    if (x < lo) {
        return lo;
    }
    if (x > hi) {
        return hi;
    }
    return x;
}

u8 fn_1_A3D5C(void *obj, s8 *pan, s8 *span, u8 *vol) {
    sptr other;
    f32 distSq;
    f32 fade;
    f32 level;
    f32 balance;
    f32 t;
    u8 ret;
    SndVec local;
    SndVec pos;
    SndVec cam;
    s16 pitch;
    s16 yaw;

    other = camera_get_mode();
    fn_1_862D4(SND_CAR_INDEX(obj), &pos);
    fn_1_681C((u8)fn_1_5910(), &cam);
    {
        f32 dz, dy, dx;
        /* load-then-subtract keeps each load in its difference's register (retail: fsubs f3, f3, f0) */
        dx = cam.x;
        dx -= pos.x;
        dy = cam.y;
        dy -= pos.y;
        dz = cam.z;
        dz -= pos.z;
        distSq = dx * dx;
        distSq += dy * dy;
        distSq += dz * dz;
    }
    if (distSq > 90000.0f) {
        *pan = 0;
        *span = 0;
        *vol = 0;
        return 0;
    }

    lbl_8006DCA4();
    lbl_8006E1B0(&pos, &local);
    fn_8006EF10(&local, &pitch, &yaw);

    balance = fn_1_8652C(SND_CAR_INDEX(obj));
    if (other != -1) {
        t = 0.001f * (balance - fn_1_8652C(SND_CAR_INDEX(other)));
        t = (t < -1.0f) ? -1.0f : ((t > 1.0f) ? 1.0f : t);
        if (t < 0.0f) {
            balance = 1.0f - lbl_8006D188((s16)(0.5f * (32768.0f * -t)));
        } else {
            balance = 1.0f + lbl_8006D188((s16)(0.5f * (32768.0f * t)));
        }
    } else {
        balance = 1.0f;
    }

    level = 0.5f * (32768.0f * (distSq / 90000.0f));
    level = lbl_8006D188((s16)(__OSf32tou16(level) + 0x4000));
    level = CLAMP(127.0f * (balance * (level * level)), 0.0f, 127.0f);
    fade = 127.0f * CLAMP(1.0f - distSq / 5625.0f, 0.0f, 1.0f);

    switch (fn_1_58C4()) {
    case 1:
        break;
    case 2:
        level *= 0.9f;
        fade *= 0.9f;
        break;
    case 3:
        level *= 0.85f;
        fade *= 0.85f;
        break;
    case 4:
        level *= 0.8f;
        fade *= 0.8f;
        break;
    }

    ret = __OSf32tou8(level);
    *vol = __OSf32tou8(fade);

    if (ABS(yaw) < 0x4000) {
        *pan = (s8)(0.0039f * (f32)(-yaw));
    } else if (yaw > 0) {
        *pan = (s8)(0.0039f * (f32)(-(0x8000 - yaw)));
    } else {
        *pan = (s8)(0.0039f * (f32)(-(-0x8000 - yaw)));
    }
    *span = (s8)(0.0039 * (ABS(yaw) - 0x4000));

    *pan = (*pan < -64) ? -64 : ((*pan > 63) ? 63 : *pan);
    *span = (*span < -64) ? -64 : ((*span > 63) ? 63 : *span);

    if (OSGetSoundMode() == 0) {
        *pan = 0;
    }
    return ret;
}
/* fzgx:end fn_1_A3D5C */

/* fzgx:begin fn_1_A47F4 noprologue */
#include "types.h"
#include "game/vec3.h"
#include "dolphin/os/OSFastCast.h"
#include "mathutil_vec_distance_sq.h"

typedef struct {
    u8 flags;
    u8 id;
    u8 pad2[0xE];
    f32 pitch;
} SndSlot;

extern SndSlot lbl_1_bss_6F1E4[];

#ifdef __MWERKS__
extern void fn_1_862D4(u8, Vec3 *);
extern void fn_1_8658C(u8, Vec3 *);
extern f32 fn_1_8652C(u8);
#else
/* the definitions (car.c) take an int car index */
extern void fn_1_862D4(int, Vec3 *);
extern void fn_1_8658C(int, Vec3 *);
extern f32 fn_1_8652C(int);
#endif
extern void fn_1_681C(u32, Vec3 *);
extern void fn_1_6898(u32, Vec3 *);
extern s16 camera_get_mode(void);
extern s32 camera_get_state(void);
extern f32 lbl_8006D0B4(f32);


#pragma pool_data off

static inline f32 CLAMP(f32 x, f32 lo, f32 hi) {
    if (x < lo) {
        return lo;
    }
    if (x > hi) {
        return hi;
    }
    return x;
}


void fn_1_A47F4(s32 index, u8 vol, u32 player, s8 *pitch, s8 *fine) {
    s32 closer;
    s32 faster;
    u8 id;
    s32 mode;
    s32 state;
    f32 speed;
    f32 bend;
    f32 scale;
    f32 d0;
    f32 d1;
    f32 base;
    f32 dist;
    f32 rel;
    Vec3 pos;
    Vec3 next;
    Vec3 cam;
    Vec3 eye;

    id = lbl_1_bss_6F1E4[index].id;
    fn_1_862D4(id, &pos);
    fn_1_8658C(id, &next);
    speed = fn_1_8652C(id);
    fn_1_681C(player, &cam);
    fn_1_6898(player, &eye);

    dist = 216.0 * lbl_8006D0B4(mathutil_vec_distance_sq(&cam, &eye));
    d1 = mathutil_vec_distance_sq(&next, &eye);
    d0 = mathutil_vec_distance_sq(&pos, &cam);
    if (d0 <= d1) {
        closer = 1;
    } else {
        closer = 0;
    }
    if (dist > speed) {
        faster = 1;
    } else {
        faster = 0;
    }
    base = 1.7322835f * __OSu8tof32(&vol);
    base = 220.0f + base;
    rel = dist - speed;
    if (speed >= 1025.0f) {
        speed = 1025.0f;
    }
    if (dist >= 925.0f) {
        dist = 925.0f;
    }
    speed = 1225.0f - speed;
    dist = 1225.0f - dist;

    mode = camera_get_mode();
    state = camera_get_state();
    if (mode == id && (s8)state != 9) {
        scale = 1.0f;
    } else if (faster) {
        scale = 1.0f;
    } else {
        rel = __fabs(rel);
        if (rel > 50.0f) {
            scale = 50.0f / rel;
        } else {
            scale = 1.0f;
        }
    }
    bend = base * (dist / (speed * scale));
    bend = (bend - base) / 1.0594631;
    bend = 0.01f * bend;
    bend = CLAMP(bend, -3.0f, 32.0f);
    if (closer | (lbl_1_bss_6F1E4[index].flags & 1)) {
        lbl_1_bss_6F1E4[index].pitch = bend;
    } else {
        bend = lbl_1_bss_6F1E4[index].pitch;
        bend -= 1.0f;
        bend = CLAMP(bend, -3.0f, 32.0f);
        lbl_1_bss_6F1E4[index].pitch = bend;
    }
    *pitch = __OSf32tos8(bend);
    bend = (bend - __OSs8tof32(pitch)) / 0.015625f;
    *fine = __OSf32tos8(bend);
    *pitch = (*pitch < -3) ? -3 : ((*pitch > 32) ? 32 : *pitch);
    *fine = (*fine < -64) ? -64 : ((*fine > 63) ? 63 : *fine);
}
/* fzgx:end fn_1_A47F4 */

/* fzgx:begin fn_1_A59AC noprologue */
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/sound.h"

extern void *lbl_801A6410;
extern void fn_1_44A4(void);
extern int fn_80008E84(int heap);
extern void *fn_1_45D0(int heap, s32 size, const char *file, int line);
extern void fn_1_46B4(int heap, void *ptr, const char *file, int line);
extern s8 lbl_1_bss_6EAA6;
extern u8 lbl_1_bss_6EAA4;
extern void fn_80067974(void);
extern void AXARTServiceSounds(void);
extern void fn_80026FE0(void);
extern u8 lbl_1_bss_6EAA8[8];
extern u8 lbl_1_bss_6EAB0;
extern void ARInit(u8 *arg0, int arg1);
extern void ARQInit(void);
extern u8 lbl_1_bss_6F1E1;
extern void fn_1_A2DF4(s32, u32, s32);
extern void fn_1_A2E24(u32 arg0, u32 arg1, s32 arg2);
extern void fn_80008BEC(void *, s32, s32);
extern void fn_1_A0680(void);
extern void fn_80067898(u32);
extern void fn_800674FC(u16 arg0, u32 arg1, s16 arg2);
extern s32 camera_get_mode(void);
extern u8 lbl_1_bss_6F2D8[62];
extern void fn_80067344(s32, s32, u32, s32);
extern void fn_1_A5470(s32 value);
extern u32 fn_1_3F13C(void);
extern u32 fn_1_EB0B0(void);
extern s32 fn_1_F1B94(void);
extern u32 lbl_1_rodata_45D0[];
extern u32 lbl_1_rodata_4718[];
extern u32 lbl_1_rodata_4730[];
extern u32 lbl_1_rodata_47A8[];
extern u8 lbl_1_bss_6F41C[260];
extern s32 fn_1_86690(s32 value);
extern const u32 lbl_1_rodata_4820[41];
#ifdef __MWERKS__
extern int fn_8004C658(u32 obj);
extern int fn_8004BBCC(u32 obj);
extern void ADXT_Pause(u32 obj, int arg);
#else
/* the handles are pointers: sound_system.h's SoundStreams holds them */
#include "rel/main_rel/sound_state.h"
extern int fn_8004C658(struct ADXTHandle *obj);
extern int fn_8004BBCC(struct ADXTHandle *obj);
extern void ADXT_Pause(struct ADXTHandle *obj, int arg);
#define SND_CONTROL (*(SoundControl *)&lbl_1_bss_6EAB4)
#define SND_SYSTEM (*(SoundSystem *)&lbl_1_bss_6EAD0)
#endif
extern int fn_1_3FC38(void);

extern void fn_1_A2DF4(s32, u32, s32);
extern void fn_80008BEC(void *, s32, s32);
extern s32 fn_1_86690(s32 value);
extern void fn_80067344(s32 arg0, s32 arg1, u32 arg2, s32 arg3);
extern void fn_80067898(u32 value);
extern const u32 lbl_1_rodata_4820[41];

extern void *lbl_801A6410;
extern void fn_1_44A4(void);

extern void *lbl_801A6410;
extern void fn_1_44A4(void);
extern void *fn_1_45D0(int heap, s32 size, const char *file, int line);
extern s32 fn_80063094(s32 arg0, s32 arg1, s32 arg2);
extern void fn_80065D70(int);

// Updates active sound handles and emits the sound-system notification when enabled.
#ifdef __MWERKS__
void fn_1_A59AC(void) {
    u8 *sound = (u8 *)&lbl_1_bss_6EA98;

    if (*(u32 *)(sound + 0x38) != 0) {
        if (*(u32 *)(*(u32 *)(sound + 0x38)) != 0 &&
            fn_8004C658(*(u32 *)(*(u32 *)(sound + 0x38))) == 3 &&
            fn_8004BBCC(*(u32 *)(*(u32 *)(sound + 0x38))) != 0) {
            ADXT_Pause(*(u32 *)(*(u32 *)(sound + 0x38)), 0);
        }

        if (fn_1_3FC38() == 0 || *(sound + 0x749) == 0) {
            if (*(u32 *)(*(u32 *)(sound + 0x38) + 4) != 0 &&
                fn_8004C658(*(u32 *)(*(u32 *)(sound + 0x38) + 4)) == 3 &&
                fn_8004BBCC(*(u32 *)(*(u32 *)(sound + 0x38) + 4)) != 0) {
                ADXT_Pause(*(u32 *)(*(u32 *)(sound + 0x38) + 4), 0);
            }
        }

        if (fn_1_3FC38() != 0 && *(sound + 0x2e) != 0) {
            fn_800674FC(0, 0xA0030000, 0);
        }
    }
}
#else
void fn_1_A59AC(void) {
    SoundStreams *streams = SND_SYSTEM.unk_0;

    if (streams != NULL) {
        if (streams->unk_0 != NULL && fn_8004C658(streams->unk_0) == 3 && fn_8004BBCC(streams->unk_0) != 0) {
            ADXT_Pause(streams->unk_0, 0);
        }

        if (fn_1_3FC38() == 0 || lbl_1_bss_6F1E1 == 0) {
            if (streams->unk_4 != NULL && fn_8004C658(streams->unk_4) == 3 && fn_8004BBCC(streams->unk_4) != 0) {
                ADXT_Pause(streams->unk_4, 0);
            }
        }

        if (fn_1_3FC38() != 0 && SND_CONTROL.started != 0) {
            fn_800674FC(0, 0xA0030000, 0);
        }
    }
}
#endif
/* fzgx:end fn_1_A59AC */

/* fzgx:begin fn_1_A5AA0 noprologue */
#include "rel_module.h"
#include "types.h"
#include "rel/main_rel/sound.h"
#include "dol/avfile.h"
#include "fzgx_endian.h"
#include "layout_check.h"

extern u32 lbl_1_bss_6F5C0;
#ifdef __MWERKS__
extern u8 lbl_1_bss_6F5C4[44];
#else
/* the stack of loaded modules: pointer slots (lbl_1_bss_6F5C0.c) */
extern void *lbl_1_bss_6F5C4[11];
#endif
extern u32 lbl_801A6410;

extern void *fn_1_45D0(int heap, s32 size, const char *file, int line);
extern s32 fn_80006B70(const char *, AvFile *);
extern u32 fn_80006DE8(AvFile *);
extern s32 fn_80006D1C(AvFile *, void *, s32, s32);
extern s32 fn_80006CE4(AvFile *);
extern long fn_80009CD4(void *ptr, u32 arg1, const char *file, int line);
extern void OSReport(const char *, ...);
extern void OSPanic(const char *, int, const char *, ...);
extern void OSLink(void *, void *);
extern void OSLinkFixed(void *, void *);

typedef struct Fn1A5AA0Section {
    u8 pad_0[0x20];
    u32 unk20;
    u8 pad_24[0x10];
#ifdef __MWERKS__
    void (*unk34)(void);
#else
    /* The prolog offset of the disc REL header: 32 bits, so fixSize stays at 0x48 (M-052). */
    u32 unk34;
#endif
    u8 pad_38[0x10];
    u32 unk48;
} Fn1A5AA0Section;
CHECK_OFFSET_FIXED(Fn1A5AA0Section, unk20, 0x20);
CHECK_OFFSET_FIXED(Fn1A5AA0Section, unk48, 0x48);

typedef struct Fn1A5AA0Object {
    void *unk0;
    void *unk4;
} Fn1A5AA0Object;

/* The strings from lbl_1_data_33FF0 + 0x150 on are lbl_1_data_34140, a separate object. */
#ifdef __MWERKS__ /* WARNING: compiler-diff device, not original code */
#define SOUND_LINK_STR(p, off) ((p) + (off))
#else
extern u8 lbl_1_data_34140[0x54];
#define SOUND_LINK_STR(p, off) ((void)(p), lbl_1_data_34140 + ((off) - 0x150))
#endif

void fn_1_A5AA0(const char *arg0, Fn1A5AA0Object *arg1) {
    u8 *p = (u8 *)&lbl_1_data_33FF0;
    AvFile buf;
    u32 count;
    s32 flag;
    u32 avail;
    uptr link;
    Fn1A5AA0Section *s;
    u32 sz;
    void *b;

    if ((s32)lbl_1_bss_6F5C0 >= 10) {
        OSReport((const char *)(p + 0x148), arg0);
        OSPanic((const char *)SOUND_LINK_STR(p, 0x150), 0x3b, (const char *)SOUND_LINK_STR(p, 0x160));
    }

    count = lbl_1_bss_6F5C0;
    lbl_1_bss_6F5C0 = count + 1;
#ifdef __MWERKS__
    *(u32 *)((u8 *)&lbl_1_bss_6F5C4 + (count << 2)) = (uptr)arg1;
#else
    /* The stack of loaded modules holds full pointers (lbl_1_bss_6F5C0.c). */
    ((void **)lbl_1_bss_6F5C4)[count] = arg1;
#endif
    arg1->unk0 = 0;
    arg1->unk4 = 0;

    if (fn_80006B70(arg0, &buf) != 0) {
        avail = (fn_80006DE8(&buf) + 0x1f) & ~0x1f;
        flag = avail;
        arg1->unk0 = (void *)fn_1_45D0(lbl_801A6410, avail, (const char *)SOUND_LINK_STR(p, 0x150), 0x48);
        flag = fn_80006D1C(&buf, arg1->unk0, flag, 0);
        fn_80006CE4(&buf);

        if (flag != 0) {
            s = (Fn1A5AA0Section *)arg1->unk0;
            /* The REL header is big-endian disc data until OSLink. */
            link = ((((0x1f) + ((uptr)s)) + FZGX_BE32_LOAD(&s->unk48))) & ~0x1f;
            sz = (u32)((link + FZGX_BE32_LOAD(&s->unk20)) - (uptr)s);

            if (sz > avail) {
                flag = ((s32)fn_80009CD4(s, sz, (const char *)SOUND_LINK_STR(p, 0x150), 0x55));
                if (flag == 0) {
                    b = (void *)fn_1_45D0(lbl_801A6410, FZGX_BE32_LOAD(&((Fn1A5AA0Section *)arg1->unk0)->unk20), (const char *)SOUND_LINK_STR(p, 0x150), 0x58);
                    arg1->unk4 = b;
                    link = (uptr)b;
                }
            }

            if (flag != 0) {
                OSLinkFixed(arg1->unk0, (void *)link);
            } else {
                OSLink(arg1->unk0, (void *)link);
            }

            FZGX_MODULE_ENTRY(void (*)(void), arg1->unk0, FZGX_MODULE_PROLOG,
                              ((Fn1A5AA0Section *)arg1->unk0)->unk34)();
        } else {
            OSReport((const char *)(p + 0x148), arg0);
            OSPanic((const char *)SOUND_LINK_STR(p, 0x150), 0x64, (const char *)SOUND_LINK_STR(p, 0x17c));
        }
    } else {
        OSReport((const char *)(p + 0x148), arg0);
        OSPanic((const char *)SOUND_LINK_STR(p, 0x150), 0x69, (const char *)SOUND_LINK_STR(p, 0x190));
    }
}
/* fzgx:end fn_1_A5AA0 */
