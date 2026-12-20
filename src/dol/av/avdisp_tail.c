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
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
/* PAL's GX spins on WPAR bit 0 (the write-gather pipe is not empty) around the calls that touch the FIFO */
extern u32 PPCMfwpar(void);
#endif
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

void *fn_800789D8(struct fn_800789D8_Arg0 *arg0, struct fn_800789D8_Arg1 *entry, uptr arg2) {
    uptr v0;
    u32 v1;
    uptr v2;
    u8 v3;
    uptr v9;
    s32 v10;
    s32 v5;
    s32 v4;
    uptr v7;
    struct fn_800789D8_Arg1 *arg1 = entry;
    uptr v8;
    u32 v13;
    u32 v12;
    struct { u32 unk_0; void *mesh; void *materials; u32 unk_C[13]; } loc_8;
    v8 = arg2;
    arg2 = lbl_801A6D98 ^ 2;
    entry = (struct fn_800789D8_Arg1 *)(uptr)FZGX_BE32_LOAD(&entry->unk_0);
    v0 = (uptr)entry;
    v1 = arg2;
    if (v0 & 2) v1 = 0;
    v4 = v1;
    if (FZGX_BE32_LOAD(&arg0->unk_4) & 4) fn_80078BC4((u8 *)arg1 + 32);
    fn_8007245C(FZGX_BE32_LOAD((u8 *)arg1 + 28));
    v7 = (uptr)arg1;
    v7 += 96;
    if (lbl_801A6D90 != 0) {
        loc_8.mesh = arg1;
        loc_8.materials = (void *)v8;
        v3 = ((fn_800789D8_Fn0)lbl_801A6D90)(&loc_8);
    } else {
        if ((s32)lbl_801A6D94 == 0) fn_80075908((uptr)arg1, v8);
        v3 = 1;
    }
    if (v3) {
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
        while (PPCMfwpar() & 1u)
            ;
#endif
        fn_8003458C();
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
        while (PPCMfwpar() & 1u)
            ;
#endif
        for (v5 = 0; v5 < 2; v5++) {
            if (*((u8 *)arg1 + 19) & (1 << v5)) {
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
                while (PPCMfwpar() & 1u)
                    ;
#endif
                fn_80078D60(v4);
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
                while (PPCMfwpar() & 1u)
                    ;
#endif
                fn_80078344(v7, FZGX_BE32_LOAD((u8 *)arg1 + 40 + v5 * 4));
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
                while (PPCMfwpar() & 1u)
                    ;
#endif
                v7 += FZGX_BE32_LOAD((u8 *)arg1 + 40 + v5 * 4);
            }
            if (v4 != 0) v4 = lbl_801A6D98 ^ 1;
        }
        if (*((u8 *)arg1 + 19) & 12) {
            fn_80078BC4((u8 *)v7);
            v9 = v7;
            v7 += 32;
            for (v10 = 0; v10 < 2; v10++) {
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
                while (PPCMfwpar() & 1u)
                    ;
#endif
                if (v10 == 0) fn_80078D60(lbl_801A6D98 ^ 2);
                else fn_80078D60(lbl_801A6D98 ^ 1);
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
                while (PPCMfwpar() & 1u)
                    ;
#endif
                fn_80078344(v7, FZGX_BE32_LOAD((void *)(v9 + 8)));
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
                while (PPCMfwpar() & 1u)
                    ;
#endif
                v7 += FZGX_BE32_LOAD((void *)(v9 + 8));
                v9 += 4;
            }
        }
    } else {
        v2 = (uptr)arg1 + 96;
        for (v5 = 0; v5 < 2; v5++) {
            if (*((u8 *)arg1 + 19) & (1 << v5))
                v2 += FZGX_BE32_LOAD((u8 *)arg1 + 40 + v5 * 4);
        }
        if (*((u8 *)arg1 + 19) & 12) {
            v12 = FZGX_BE32_LOAD((void *)(v2 + 8));
            v13 = FZGX_BE32_LOAD((void *)(v2 + 12));
            v2 += 32;
            v2 += v12;
            v2 += v13;
        }
        return (void *)v2;
    }
    return (void *)v7;
}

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
asm u32 func_8008D6BC(register u32 value) {
    nofralloc
    lis r5, 0xcc00
    li r4, 0x61
    ori r5, r5, 0x8000
    stb r4, 0x0(r5)
    stw r3, 0x0(r5)
    blr
}
#else
/* BP register write; the asm leaves `value` in r3. */
u32 func_8008D6BC(u32 value) {
    GX_WRITE_RAS_REG(value);
    return value;
}
#endif

void fn_80078D60(s32 arg0) {
    u32 temp_r3;

    if ((s32)(lbl_801A6D9C) != arg0) {
        lbl_801A6D9C = arg0;
        temp_r3 = ((*(struct fn_80078D60_gx_T **)(&gx))->unk_204 & 0xFFFF3FFF) | (arg0 << 0xE);
        (*(struct fn_80078D60_gx_T **)(&gx))->unk_204 = temp_r3;
        func_8008D6BC(temp_r3);
    }
}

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

void fn_80078DA8(struct fn_80078DA8_out *out, struct fn_80078DA8_in *in, void *arg2) {
    u32 total = 0;
    void *p2 = arg2;
    u32 i;
    uptr base;

    out->unk_0 = FZGX_BE32_LOAD(&in->unk_0);
    out->unk_4 = FZGX_MMU_HANDLE(in) + FZGX_BE32_LOAD(&in->unk_4);
    out->unk_8 = (struct fn_80078DA8_entry *)((u8 *)in + 8);
    out->unk_C = ((FZGX_BE32_LOAD(&in->unk_0) * 8) + FZGX_MMU_HANDLE(out->unk_8));
    out->unk_10 = 0;
    out->unk_14 = 0;
    for (i = 0; i < out->unk_0; i++) {
        struct fn_80078DA8_entry *en = &out->unk_8[i];
        u32 v = FZGX_BE32_LOAD(&en->unk_0);
        if (v + 0x10000 == 0xFFFF) {
            en->unk_0 = 0;
            en->unk_4 = FZGX_MMU_HANDLE(lbl_801A6628.at_0);
        } else {
            base = out->unk_4 + v;
            en->unk_0 = base;
            en->unk_4 = out->unk_C + FZGX_BE32_LOAD(&en->unk_4);
            total += FZGX_BE16_LOAD((u8 *)(FZGX_MMU_ADDR(base) + 0x18));
        }
    }
    if (p2 != 0 && total != 0) {
        out->unk_14 = (uptr)fn_80071794(total * 32);
    } else {
        total = 0;
    }
    fn_80078DA8_load(out, p2, total);
}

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

u32 fn_80078F0C(Model *arg0, Sig_fn_80071C04_Entry *arg1, u32 arg2, const char *arg3) {
    Sig_fn_80071C04_Object *child;
    uptr diagnosticsBase;
    s32 reset;
    Sig_fn_80071C04_Object *v4;
    s32 v3;
    s32 v5;
    s32 v1;
    s32 v14;
    uptr v15;
    u32 v11;
    uptr v16;
    uptr v18;
    s32 j;
#ifndef __MWERKS__
    fn_80078F0C_host_matrices(arg0);
#endif
    child = (Sig_fn_80071C04_Object *)((u8 *)arg0 + 0x40);
    /* The original code addresses both adjacent diagnostic objects from one
     * DOL address. Keep address arithmetic out of the short string's bounds. */
    diagnosticsBase = (uptr)lbl_8015AD38;
    reset = 0;
    if (arg1 == 0) {
        v5 = FZGX_BE16_LOAD(&arg0->count);
        v4 = child;
        v1 = 0;
        for (v3 = 0; v3 < v5; v3++) {
            if (FZGX_BE32_LOAD(&v4->flags) & 0x200000) v1++;
            v4++;
        }
        if (v1 != v5) {
            reset = 1;
            FZGX_BE16_STORE(&arg0->count, 0);
        }
    }
    if (FZGX_BE16_LOAD(&arg0->count) != 0) {
        if (arg2 != 0) {
            arg0->buf = arg2;
            arg2 += FZGX_BE16_LOAD(&arg0->count) << 5;
        } else {
            arg0->buf = FZGX_MMU_HANDLE(fn_80071794(FZGX_BE16_LOAD(&arg0->count) * 0x20U));
        }
        if (arg0->buf == 0) {
            OSReport(AVDISP_DIAG(diagnosticsBase, 164, modelError), arg3);
            OSPanic(AVDISP_DIAG(diagnosticsBase, 176, sourceFile), 2411, AVDISP_DIAG(diagnosticsBase, 188, textureObjectMemory));
        }
    } else {
        arg0->buf = 0;
    }
    fn_80078F0C_bind(arg0, child, arg1, arg3, diagnosticsBase);
    v11 = FZGX_BE32_LOAD(&arg0->flags);
    v15 = (uptr)arg0 + FZGX_BE32_LOAD(&arg0->meshOfs);
    if (v11 & 0x18) {
        FZGX_BE32_STORE((void *)(v15 + 28), v11);
        v15 += 32;
    }
    v14 = 0;
    while (v14 < FZGX_BE16_LOAD(&arg0->n1A) + FZGX_BE16_LOAD(&arg0->n1C)) {
        if (reset) *(u8 *)(v15 + 18) = 0;
        if (FZGX_BE32_LOAD(&arg0->flags) & 0x18) {
            v16 = v15;
            v15 += 96;
            if (FZGX_BE32_LOAD((void *)(v16 + 28)) & 0x800) FZGX_BE32_STORE((void *)(v16), FZGX_BE32_LOAD((void *)(v16)) | 256);
            if (*(u8 *)(v16 + 18) == 0) FZGX_BE32_STORE((void *)(v16), FZGX_BE32_LOAD((void *)(v16)) | 128);
        } else {
            if (FZGX_BE32_LOAD((void *)(v15 + 28)) & 0x800) FZGX_BE32_STORE((void *)(v15), FZGX_BE32_LOAD((void *)(v15)) | 256);
            if (*(u8 *)(v15 + 18) == 0) FZGX_BE32_STORE((void *)(v15), FZGX_BE32_LOAD((void *)(v15)) | 128);
            v18 = v15 + 96;
            for (j = 0; j < 2; j++) {
                if (*(u8 *)(v15 + 19) & (1 << j))
                    v18 += FZGX_BE32_LOAD((void *)(v15 + 40 + j * 4));
            }
            if (*(u8 *)(v15 + 19) & 0xC) {
                u32 b;
                u32 a;
                a = FZGX_BE32_LOAD((void *)(v18 + 8));
                b = FZGX_BE32_LOAD((void *)(v18 + 12));
                v18 += 32;
                v18 += a;
                v18 += b;
            }
            v15 = v18;
        }
        v14++;
    }
    return arg2;
}

void fn_800791A4(void) {
    u32 t0;
    uptr t1;
    t0 = fn_8007048C();
    lbl_801A6DB4 = t0;
    t1 = fn_800702E4((t0 & 0xFF));
    lbl_801A6DB0 = t1;
    if (lbl_801A6DB4 != 0) {
        lbl_801A6DB8 = 1;
    }
}

void fn_800791E8(u8 *dst, u8 *src, u32 nBytes) {
    u32 numBlocks;
    u32 i;
    u32 numBytes;
    u32 numBlockLoops;
    u32 j;
    u8 *q;
    u8 *p;
    u32 remBytes;

    if (lbl_801A6DB8 == 0) {
        fn_800794F0(dst, src, nBytes);
        return;
    }
    numBlocks = nBytes >> 10;
    remBytes = nBytes & 0x1F;
    numBlockLoops = numBlocks / lbl_801A6DB4;
    numBytes = ((nBytes - (numBlocks << 10)) - remBytes) >> 5;
    numBlocks = numBlocks % lbl_801A6DB4;
    DCFlushRange(src, nBytes);
    DCFlushRangeNoSync(dst, nBytes);
    for (i = 0; i < numBlockLoops; i++) {
        p = (u8 *)lbl_801A6DB0;
        q = p;
        for (j = 0; j < lbl_801A6DB4; j++) {
            LCQueueWait(14);
            LCLoadBlocks(p, src, 0x20);
            p += 0x400;
            src += 0x400;
        }
        for (j = 0; j < lbl_801A6DB4; j++) {
            LCQueueWait(14);
            LCStoreBlocks(dst, q, 0x20);
            dst += 0x400;
            q += 0x400;
        }
    }
    p = (u8 *)lbl_801A6DB0;
    q = p;
    for (j = 0; j < numBlocks; j++) {
        LCQueueWait(14);
        LCLoadBlocks(p, src, 0x20);
        p += 0x400;
        src += 0x400;
    }
    for (j = 0; j < numBlocks; j++) {
        LCQueueWait(14);
        LCStoreBlocks(dst, q, 0x20);
        dst += 0x400;
        q += 0x400;
    }
    if (numBytes != 0) {
        LCQueueWait(14);
        LCLoadBlocks(p, src, numBytes);
        src += numBytes << 5;
        LCQueueWait(14);
        LCStoreBlocks(dst, q, numBytes);
        dst += numBytes << 5;
    }
    if (remBytes != 0) {
        fn_800794F0(dst, src, remBytes);
    }
    LCQueueWait(0);
}

void fn_800793D4(u8 *arg0, u32 arg1, u32 arg2) {
    u32 i;
    u32 blocks;
    u32 tail;
    u32 chunks;
    s32 did;

    did = 0;
    if (lbl_801A6DB8 == 0) {
        memset(arg0, arg1 & 0xFF, arg2);
        return;
    }
    tail = arg2 & 0x1F;
    blocks = arg2 >> 10;
    chunks = ((arg2 - (arg2 & ~0x3FF)) - tail) >> 5;
    DCFlushRangeNoSync(arg0, arg2);
    if (blocks != 0) {
        memset((void *)lbl_801A6DB0, arg1 & 0xFF, 0x400);
        did = 1;
        for (i = 0; i < blocks; i++) {
            LCQueueWait(0xE);
            LCStoreBlocks(arg0, (void *)lbl_801A6DB0, 0x20);
            arg0 += 0x400;
        }
    }
    if (chunks != 0) {
        if (did == 0) {
            memset((void *)lbl_801A6DB0, arg1 & 0xFF, chunks << 5);
        }
        LCQueueWait(0xE);
        LCStoreBlocks(arg0, (void *)lbl_801A6DB0, chunks);
        arg0 += chunks << 5;
    }
    if (tail != 0) {
        memset(arg0, arg1 & 0xFF, tail);
    }
    LCQueueWait(0);
}

void fn_800794F0(u8 *dst, u8 *src, s32 len) {
    s32 n = len >> 4;
    s32 m;
    while (n > 0) {
        ((u32 *)dst)[0] = ((u32 *)src)[0];
        ((u32 *)dst)[1] = ((u32 *)src)[1];
        ((u32 *)dst)[2] = ((u32 *)src)[2];
        ((u32 *)dst)[3] = ((u32 *)src)[3];
        dst += 16;
        src += 16;
        n--;
    }
    m = len & 15;
    while (m > 0) {
        *dst++ = *src++;
        m--;
    }
}
