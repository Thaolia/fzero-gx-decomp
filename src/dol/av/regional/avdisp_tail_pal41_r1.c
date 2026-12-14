/* PAL (GFZP01) sub-range fragment of dol/av/avdisp_tail.c: the USA source without the functions PAL compiles differently or that another fragment covers (fn_800789D8, func_8008D6BC, fn_80078D60, fn_80078DA8, fn_80078F0C, fn_800791A4, fn_800791E8, fn_800793D4, fn_800794F0). USA does not build this file. */
#include "sdk_addresses.h"
#include "types.h"
#include "dol/globals.h"
#include "dol/avdisp_diagnostics.h"
#include "dolphin/gx_wgpipe.h"
#include "mmu_addr.h"
#include "fzgx_endian.h"

/* The two retail labels remain distinct: the material warnings address
 * lbl_8015AD48 directly, while the display tail uses the start of the pool. */
char lbl_8015AD38[14] __attribute__((aligned(8))) = "Invalid Model";
AvDispDiagnostics lbl_8015AD48 __attribute__((aligned(8))) = {
    "Warning: not effective model.\n",
    "Warning: not skinning model.\n",
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 3, 3, 1, 1, 2, 2, 2, 2, 2, 2, 2, 2},
    "Error <%s>\n",
    "avdisp.c",
    "not enough texobj memory.",
    "Warning: texture init : model <%s> use texno <%d> in tpl invalid.\n"
};

/* Retail reaches the diagnostics through lbl_8015AD38 + offset; outside MWCC each offset names its member. */
#ifdef __MWERKS__ /* WARNING: compiler-diff device, not original code */
#define AVDISP_DIAG(base, off, member) ((const char *)((base) + (off)))
#else
#define AVDISP_DIAG(base, off, member) ((void)(base), (const char *)lbl_8015AD48.member)
#endif

typedef u32 (*fn_800789D8_Fn0)(void *);
struct fn_800789D8_Arg0 { u8 pad_0[4]; u32 unk_4; };
struct fn_800789D8_Arg1 { u32 unk_0; };

typedef struct {
    u8 pad_00[0x1e];
    u8 count;
    u8 pad_1f[0x9];
    u8 entries[8];
} Fn80078C28Arg0;

typedef struct {
    u8 pad_00[0x18];
    u32 unk_18;
} Fn80078CDCData;

struct fn_80078D60_gx_T {
    u8 pad_0[0x204];
    u32 unk_204;
};

/* A model table entry, relocated in place from file offsets: both words are 32-bit addresses
   (FZGX_MMU_HANDLE of the model and of its name). */
struct fn_80078DA8_entry { u32 unk_0; u32 unk_4; };
struct fn_80078DA8_in { u32 unk_0; u32 unk_4; };
struct fn_80078DA8_out {
    u32 unk_0;
    u32 unk_4;
    struct fn_80078DA8_entry *unk_8;
    u32 unk_C;
    u32 unk_10;
    uptr unk_14;
};

typedef struct Sig_fn_80071C04_Entry { u32 pad00; uptr data; } Sig_fn_80071C04_Entry;
typedef struct Sig_fn_80071C04_Object { u32 flags; u16 index; u16 pad06; u32 value; u8 pad0C[0x14]; } Sig_fn_80071C04_Object;

typedef struct Model {
    u32 unk0;
    u32 flags;
    u8 pad08[0x10];
    u16 count;
    u16 n1A;
    u16 n1C;
    u16 pad1E;
    u32 meshOfs;
    u32 buf;
} Model;

extern void *lbl_801A6D90;
extern u32 lbl_801A6D94;
extern u32 lbl_801A6D98;
extern u32 lbl_801A6D9C;
extern uptr lbl_801A6D00;
extern void **lbl_801A6DA4;
extern uptr lbl_801A6DA8;
extern f32 lbl_8019F130[4];
extern f32 lbl_801A74A8;
extern struct fn_80078D60_gx_T *gx;
#include "dol/data/lbl_801A6628.h"
extern uptr lbl_801A6DB0;
extern s32 lbl_801A6DB8;
extern u8 lbl_801A6DB4;

extern u32 fn_80075908(uptr, uptr);
extern u32 fn_80078344(uptr, u32);
extern void fn_8003458C(void);
extern void fn_8007245C(u32);
extern void u_gxutil_upload_some_mtx(uptr, s32);
extern void lbl_8006DFFC(void *, void *, void *);
extern void GXSetCurrentMtx(s32);
extern void fn_8007264C(s32, s32, s32, s32, s32);
extern void *fn_80071794(u32);
extern void OSPanic(const char *, int, const char *, ...);
extern void OSReport(const char *, ...);
extern void fn_80071C04(Sig_fn_80071C04_Object *, Sig_fn_80071C04_Entry *);
extern uptr fn_800702E4(u32);
extern u32 fn_8007048C(void);
extern u32 LCStoreBlocks(void *, void *, u32);
extern void LCQueueWait(u32);
extern void DCFlushRange(void *, u32);
extern void DCFlushRangeNoSync(void *, u32);
extern void LCLoadBlocks(void *, void *, u32);
extern void *memset(void *, int, u32);

void fn_80078BC4(u8 *arg0);
void fn_80078D60(s32 arg0);
u32 fn_80078F0C(Model *arg0, Sig_fn_80071C04_Entry *arg1, u32 arg2, const char *arg3);
void fn_800794F0(u8 *dst, u8 *src, s32 len);

void *fn_800789D8(struct fn_800789D8_Arg0 *arg0, struct fn_800789D8_Arg1 *entry, uptr arg2);

void fn_80078BC4(u8 *arg0) {
    u8 *ptr;
    s32 i;

    ptr = arg0;
    i = 0;
    do {
        if ((s32)*ptr != 0xFF) {
            u_gxutil_upload_some_mtx(lbl_801A6DA8 + *ptr * 48, i + 1);
        }
        i++;
        ptr++;
    } while (i < 8);
}

static inline void fn_80078C28_upload(Fn80078C28Arg0 *arg0) {
    s32 i;

    i = 0;
    do {
        if ((s32)arg0->entries[i] != 0xFF) {
            u_gxutil_upload_some_mtx(lbl_801A6DA8 + arg0->entries[i] * 0x30, i + 1);
        }
        i++;
    } while (i < 8);
}

void fn_80078C28(Fn80078C28Arg0 *arg0) {
    u32 index;

    index = 0;
    while (index < arg0->count) {
        lbl_8006DFFC((void *)lbl_801A6D00,
                     lbl_801A6DA4[index],
                     (void *)(lbl_801A6DA8 + index * 0x30));
        index++;
    }

    fn_80078C28_upload(arg0);
}

void fn_80078CDC(s32 arg0) {
    s32 value;
    Fn80078CDCData *data;

    if (arg0 != 0) {
        GXSetCurrentMtx(0);
    }

    value = lbl_801A6D9C;
    lbl_8019F130[3] = lbl_801A74A8;
    if (value != 0) {
        value ^= 3;
    }
    data = (Fn80078CDCData *)lbl_801A6D38;
    data->unk_18 = value;
    fn_8007264C(0, 10, 0, 4, 0);
}

#ifdef __MWERKS__
u32 func_8008D6BC(u32 value);
#else
/* BP register write; the asm leaves `value` in r3. */
u32 func_8008D6BC(u32 value) {
    GX_WRITE_RAS_REG(value);
    return value;
}
#endif

void fn_80078D60(s32 arg0);

static inline void fn_80078DA8_load(struct fn_80078DA8_out *out, void *p2, u32 total) {
    struct fn_80078DA8_entry *e;
    u8 *cur;
    u32 i;
    u32 off;
    cur = (u8 *)out->unk_14;
    for (i = 0, off = 0; i < out->unk_0; off += 8, i++) {
        e = (struct fn_80078DA8_entry *)((u8 *)out->unk_8 + off);
        if (e->unk_0 == 0) {
            continue;
        }
        fn_80078F0C((Model *)FZGX_MMU_ADDR(e->unk_0), (Sig_fn_80071C04_Entry *)p2, FZGX_MMU_HANDLE(cur), (const char *)FZGX_MMU_ADDR(e->unk_4));
        if (total != 0) {
            cur += FZGX_BE16_LOAD((u8 *)(FZGX_MMU_ADDR(e->unk_0) + 0x18)) * 32;
        }
    }
}

void fn_80078DA8(struct fn_80078DA8_out *out, struct fn_80078DA8_in *in, void *arg2);

static inline void fn_80078F0C_bind(Model *m, Sig_fn_80071C04_Object *obj, Sig_fn_80071C04_Entry *entries, const char *id, uptr diagnosticsBase) {
    s32 i;
    Sig_fn_80071C04_Object *child;
    u32 off;
    child = obj;
    for (i = 0, off = 0; i < FZGX_BE16_LOAD(&m->count); off += 32, child++, i++) {
        child->value = m->buf + off;
        fn_80071C04(child, entries);
        if ((FZGX_BE32_LOAD(&child->flags) & 0x200000) == 0 && child->value == 0)
            OSReport(AVDISP_DIAG(diagnosticsBase, 216, invalidTextureIndex), id, FZGX_BE16_LOAD(&child->index));
    }
}

#ifndef __MWERKS__
/* The model's transform matrices (0x30 bytes each, after the texture records) are the one part of
   the file the game reads as host floats (skinning, fn_80078C28, fn_80077A20); they are put in
   host order once, here. Everything else in the file stays big-endian. */
static void fn_80078F0C_host_matrices(Model *m) {
    u8 *p = (u8 *)m + 0x40 + ((u32)FZGX_BE16_LOAD(&m->count) << 5);
    u32 n = *((u8 *)m + 0x1E) * 12;
    u32 i;

    for (i = 0; i < n; i++, p += 4) {
        f32 f = FZGX_BE_F32_LOAD(p);
        __builtin_memcpy(p, &f, sizeof(f));
    }
}
#endif

u32 fn_80078F0C(Model *arg0, Sig_fn_80071C04_Entry *arg1, u32 arg2, const char *arg3);

void fn_800791A4(void);

void fn_800791E8(u8 *dst, u8 *src, u32 nBytes);

void fn_800793D4(u8 *arg0, u32 arg1, u32 arg2);

void fn_800794F0(u8 *dst, u8 *src, s32 len);
