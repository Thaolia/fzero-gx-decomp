#include "types.h"
#include "rel_module.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/relocation.h"

extern u32 lbl_1_bss_6F5C0;
#ifdef __MWERKS__
extern u8 lbl_1_bss_6F5C4[44];
#else
/* the stack of loaded modules: pointer slots (lbl_1_bss_6F5C0.c) */
extern void *lbl_1_bss_6F5C4[11];
#endif
extern u32 lbl_801A6410;
extern void OSUnlink(void *);
extern void OSPanic(const char *file, int line, const char *msg, ...);
extern void fn_1_46B4(int heap, void *ptr, const char *file, int line);

/* fzgx:begin fn_1_A5AA0 noprologue */
#include "types.h"
#include "version.h"
#include "game/main_rel/car_types.h"
#include "fzgx_layout.h"
#include "rel/main_rel/game_task.h"
#include "fzgx_interior.h"
#include "rel_module.h"
#include "dolphin/types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/sound.h"
#include "rel/main_rel/sound_state.h"
#include "dolphin/hw_regs.h"
#include "dolphin/os/OSTime.h"
#include "dolphin/ar.h"
#include "dolphin/arq.h"
#include "dolphin/ax.h"
#include "dolphin/axfx.h"
#include "dolphin/mix.h"
#include "dolphin/dvd.h"
#include "dol/avfile.h"
#include "rel/main_rel/ptclput.h"
#include "sofdec/sj.h"
#include "dolphin/os/OSFastCast.h"
#include "game/vec3.h"
#include "mathutil_vec_distance_sq.h"
#include "fzgx_ppcfp_expr.h"
#include "rel/main_rel/car_test.h"

#if VERSION == VERSION_PAL
/* GFZP01's bank files, in retail order (.data 0x344E8-0x34670): per channel a PCM file (.bin) and a header file (.tbl), the two
 * size tables fn_800678E4 lays the pools out from, and the file name the heap calls are given. USA/JP name the same string
 * lbl_1_data_33F1C. */
#define lbl_1_data_33F1C lbl_1_data_34668
#if defined(__MWERKS__) && !defined(FZGX_PAL_ORACLE)
/* The retail data objects (the GFZP01 build links them from its own .data): declarations only. FZGX_PAL_ORACLE is defined by the
 * PAL proof compiles (tools of the PAL sound work), which need the objects in the TU to get retail's base-relative accesses. */
extern char lbl_1_data_344E8[25];
extern char lbl_1_data_34504[25];
extern char lbl_1_data_34520[25];
extern char lbl_1_data_3453C[25];
extern const char *lbl_1_data_34558[4];
extern char lbl_1_data_34568[25];
extern char lbl_1_data_34584[25];
extern char lbl_1_data_345A0[25];
extern char lbl_1_data_345BC[25];
extern const char *lbl_1_data_345D8[4];
extern u32 lbl_1_data_345E8[16];
extern u32 lbl_1_data_34628[16];
extern char lbl_1_data_34668[8];
#else
#ifdef __MWERKS__
/* the sound TU's .data starts 0x7488 bytes earlier: the objects below are reached off that base, as in retail */
char fzgx_pool_pal_data_gap[0x7488] = {1};
#endif
char lbl_1_data_344E8[25] = "/snd/normal_se/PACK0.bin";
char lbl_1_data_34504[25] = "/snd/normal_se/PACK1.bin";
char lbl_1_data_34520[25] = "/snd/normal_se/PACK2.bin";
char lbl_1_data_3453C[25] = "/snd/normal_se/PACK3.bin";
const char *lbl_1_data_34558[4] = {lbl_1_data_344E8, lbl_1_data_34504, lbl_1_data_34520, lbl_1_data_3453C};
char lbl_1_data_34568[25] = "/snd/normal_se/PACK0.tbl";
char lbl_1_data_34584[25] = "/snd/normal_se/PACK1.tbl";
char lbl_1_data_345A0[25] = "/snd/normal_se/PACK2.tbl";
char lbl_1_data_345BC[25] = "/snd/normal_se/PACK3.tbl";
const char *lbl_1_data_345D8[4] = {lbl_1_data_34568, lbl_1_data_34584, lbl_1_data_345A0, lbl_1_data_345BC};
u32 lbl_1_data_345E8[16] = {0x10000, 0x10000};   /* main-memory bytes per bank header buffer */
u32 lbl_1_data_34628[16] = {0x7A140, 0x635F00};  /* ARAM bytes per channel */
char lbl_1_data_34668[8] = "sound.c";
#endif

#endif

/* the __LINE__ the retail sound.c passed to the heap allocator: GFZP01's file has more lines above */
#define SND_LINE(usa, pal) VERSION_SELECT(usa, pal, usa)

#if VERSION == VERSION_PAL
#define SND_CHANNELS 2 /* GFZP01 drives two bank channels where USA/JP have four (keys 1-3 and the music one) */
#else
#define SND_CHANNELS 4
#endif

#include "adx/adxt.h"
#include "rel/main_rel/game_mode.h"

#ifdef __MWERKS__

#else

#endif

#ifdef __MWERKS__
#define BSS_B4(v) ((v).b4)
#else
/* MWCC allocates bitfields from the MSB (b0 = 0xF0, b4 = 0x08, b5 = 0x07); GCC little-endian from the LSB */
#define BSS_B4(v) (((v).bits >> 3) & 1)
#endif

typedef struct {
    u8 flags;
    u8 id;
    u8 pad2[0xE];
    f32 pitch;
} SndSlot;
extern u32 lbl_801A6410;
#include "sasnd/sasnd_api.h"
extern void *fn_1_45D0(int heap, s32 size, const char *file, int line);
#if VERSION == VERSION_PAL

#endif

#ifdef __MWERKS__

#else

#endif

#ifdef __MWERKS__

#define SND_CAR_INDEX(x) ((void *)(x))
#else

#define SND_CAR_INDEX(x) ((int)(uptr)(x))
#endif

#ifdef __MWERKS__
extern Obj_1_bss_6EAC6 lbl_1_bss_6EAB4__fzgx_offset_12;
#else

#define SND_WAIT lbl_1_bss_6EA9C
#define SND_CONTROL (*(SoundControl *)&lbl_1_bss_6EAB4)
#define SND_SYSTEM (*(SoundSystem *)&lbl_1_bss_6EAD0)
#define SND_SLOTS (*(SoundSlots *)&lbl_1_bss_6F1E4)
#define lbl_1_bss_6EAB4__fzgx_offset_12 (*(Obj_1_bss_6EAC6 *)&SND_CONTROL.started)
#endif

#ifdef __MWERKS__

#endif

extern SndSlot lbl_1_bss_6F1E4[];
extern u32 lbl_1_bss_6F5C0;
#ifdef __MWERKS__
extern u8 lbl_1_bss_6F5C4[44];
#else
/* the stack of loaded modules: pointer slots (lbl_1_bss_6F5C0.c) */
extern void *lbl_1_bss_6F5C4[11];
#endif
extern s32 fn_80006B70(const char *, AvFile *);
extern u32 fn_80006DE8(AvFile *);
extern s32 fn_80006D1C(AvFile *, void *, s32, s32);
extern s32 fn_80006CE4(AvFile *);
extern long fn_80009CD4(void *ptr, u32 arg1, const char *file, int line);
extern void OSReport(const char *msg, ...);
extern void OSPanic(const char *file, int line, const char *msg, ...);
extern void OSLink(void *, void *);
extern void OSLinkFixed(void *, void *);

#include "fzgx_endian.h"
#include "layout_check.h"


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

/* fzgx:begin fn_1_A5C98 */
#include "types.h"

typedef struct Fn1A5C98Object {
    void *unk0;
    void *unk4;
    u8 pad8[0x30];
    void (*unk38)(void *);
} Fn1A5C98Object;

void fn_1_A5C98(Fn1A5C98Object *self) {
    uptr v1;
    if (self->unk0 != 0) {
        FZGX_MODULE_ENTRY(void (*)(void *), self->unk0, FZGX_MODULE_EPILOG,
                          ((Fn1A5C98Object *)self->unk0)->unk38)(self->unk0);
        OSUnlink(self->unk0);

#ifdef __MWERKS__
        v1 = (uptr)lbl_1_bss_6F5C4;
        v1 = (v1 + (lbl_1_bss_6F5C0 << 2));
#define FN_1_A5C98_NOT_TOP (*(u32 *)(v1 - 4) != (uptr)self)
#else
        /* The stack of loaded modules holds full pointers (lbl_1_bss_6F5C0.c). */
#define FN_1_A5C98_NOT_TOP (((void **)lbl_1_bss_6F5C4)[lbl_1_bss_6F5C0 - 1] != (void *)self)
#endif
        if (FN_1_A5C98_NOT_TOP) {
            OSPanic((const char *)(*(u8 (*)[84])&lbl_1_data_34140), 0x78, (*(char (*)[31])&lbl_1_data_34194));
        }

        lbl_1_bss_6F5C0--;

        if (self->unk4 != 0) {
            fn_1_46B4(lbl_801A6410, self->unk4, (const char *)(*(u8 (*)[84])&lbl_1_data_34140), 0x7b);
        }
        fn_1_46B4(lbl_801A6410, self->unk0, (const char *)(*(u8 (*)[84])&lbl_1_data_34140), 0x7c);

        self->unk0 = 0;
        self->unk4 = 0;
    }
}
/* fzgx:end fn_1_A5C98 */
