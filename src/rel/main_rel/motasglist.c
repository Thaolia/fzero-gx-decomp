#include "types.h"
#include "rel/main_rel/motasglist.h"
#include "fzgx_endian.h"
#include "fzgx_layout.h"
#include "rel/main_rel/skl_bones.h"

typedef MotaSignal SigData;

extern const f32 lbl_1_rodata_F30;
extern const f32 lbl_1_rodata_F34;
extern const f32 lbl_1_rodata_F38;

MotaTrack *fn_1_41BDC(MotaList *data, s32 index);
MotaKey *fn_1_42044(MotaList *data, s32 track);
MotaKey *fn_1_42254(MotaList *data, s32 track);
void fn_1_42458(SigData *dst, const SigData *src);
extern void fn_1_42E74(MotaSkel *object);
extern void fn_1_46B4(u32 heap, void *ptr, const char *file, int line);

typedef MotaEntry Elem;

typedef struct In {
    u8 unk_00[4];
    u16 unk_04;
    u8 unk_06;
    u8 unk_07;
    u32 unk_08;
    u32 unk_0C;
    u16 unk_10;
    u16 unk_12;
    u32 unk_14;
    u32 unk_18;
    u32 unk_1C;
    u8 unk_20;
    u8 unk_21;
    u16 unk_22;
    u32 unk_24;
} In;

typedef MotaTrack Ent12;

typedef struct Src {
    u16 unk_00;
    u16 unk_02;
    u8 unk_04;
    u8 unk_05;
    u16 unk_06;
    u16 unk_08;
    u16 unk_0A;
    u16 unk_0C;
    u16 unk_0E;
    f32 unk_10;
    f32 unk_14;
    u32 unk_18;
    u32 unk_1C;
    u32 unk_20;
} Src;

typedef struct Ent8 {
    u16 unk_00;
    u16 unk_02;
    u32 unk_04;
} Ent8;

typedef MotaList Out;

struct Pool {
    u32 unk_0;
};

struct SigPtr {
    const SigData *value;
};

extern struct Pool lbl_801A6410;
u8 lbl_1_data_6710[0x10] = {0};
extern void *fn_1_45D0(u32 heap, u32 size, char *file, int line);
extern void OSPanic(const char *file, int line, const char *msg, ...);

/* fzgx:begin fn_1_41518 */
#if !FZGX_RETAIL_LAYOUT
/* Host guard: the .mal header counts are the file's own words and every table they size is read in place, so a
 * damaged or truncated file must not make the copies below run past the block the loader filled (fn_1_12A8A4
 * notes it; fzgx_noted_block_size, 0 = no loader noted it, no guard). Cutting one count alone would leave the
 * other tables pointing past the copies, so a file whose tables do not all fit is read as an empty list.
 * 1 when `count` items of `stride` bytes at `offset` lie inside the block. */
static int mal_fits(size_t block, u32 offset, u32 count, size_t stride) {
    return block == 0 || count == 0 || (offset < block && count <= (block - offset) / stride);
}

/* The copies below exist only on the host and are written at once: fn_1_45D0 reports a full heap and returns NULL (so does
 * a zero-sized request, which is not an error), and the first store would fault at 0 far from the cause (M-105). */
static void *mota_host_check(void *block, u32 size) {
    if (block == NULL && size != 0) {
        OSPanic("motasglist.c", __LINE__, "heap allocation failed (see the line above)");
    }
    return block;
}
#define MOTA_HOST_ALLOC(size, line) mota_host_check(fn_1_45D0(lbl_801A6410.unk_0, (size), "motasglist.c", (line)), (size))
#endif

Out *fn_1_41518(In *p) {
#if FZGX_RETAIL_LAYOUT
    Out *out = (Out *)fn_1_45D0(lbl_801A6410.unk_0, MOTALIST_ALLOC_SIZE, "motasglist.c", 0x63);
    In *arg0 = p;
    struct SigPtr sig;
    s32 i;

    out->unk_00 = arg0->unk_20;
    out->unk_02 = arg0->unk_22 | 4;
    out->unk_0C = (Elem *)fn_1_45D0(lbl_801A6410.unk_0, (arg0->unk_04 * sizeof(MotaEntry) + 31) & ~31, "motasglist.c", 0x67);
    out->unk_10 = arg0->unk_04;
    out->unk_12 = 0;
    out->unk_04 = 0;
    out->unk_01 = arg0->unk_21;
    out->unk_24 = arg0->unk_10;
    out->unk_18 = arg0->unk_18;
    out->unk_26 = arg0->unk_06;
    out->unk_28 = (Ent12 *)fn_1_45D0(lbl_801A6410.unk_0, (arg0->unk_06 * sizeof(MotaTrack) + 31) & ~31, "motasglist.c", 0x70);
    out->unk_14 = (u8 *)arg0 + arg0->unk_1C;
    out->unk_1C = 0;
    out->unk_08 = 0;
    out->unk_34 = 0;
    out->unk_27 = 0;
    out->unk_38 = 0;
    out->unk_3C = 0;
    out->unk_40 = 0;
    out->unk_48 = 0;
    out->unk_4C = 0;
    out->unk_44 = 0;
    out->unk_4A = 0;
    if (out->unk_24 != 0) {
        out->unk_20 = (MotaKey *)((u8 *)arg0 + arg0->unk_14);
    } else {
        out->unk_20 = 0;
    }
    out->unk_2C = (SigData *)fn_1_45D0(lbl_801A6410.unk_0, ((arg0->unk_21 << 4) + 31) & ~31, "motasglist.c", 0x82);
    out->unk_30 = (SigData *)fn_1_45D0(lbl_801A6410.unk_0, ((arg0->unk_21 << 4) + 31) & ~31, "motasglist.c", 0x83);
    sig.value = (const SigData *)lbl_1_data_6710;
    for (i = 0; i < arg0->unk_21; i++) {
        fn_1_42458((SigData *)((u8 *)out->unk_2C + i * 16), sig.value);
        fn_1_42458((SigData *)((u8 *)out->unk_30 + i * 16), sig.value);
    }
    {
        s32 k;
        const Src *s = (const Src *)((u8 *)arg0 + arg0->unk_08);
        MotaKeyTrack *paths = (MotaKeyTrack *)((u8 *)arg0 + arg0->unk_0C);
        const Ent8 *e = (const Ent8 *)((u8 *)arg0 + arg0->unk_24);
        for (i = 0; i < arg0->unk_06; i++) {
            Ent12 *d = &out->unk_28[i];
            d->unk_00 = out->unk_14 + e[i].unk_04;
            d->unk_04 = out->unk_0C + e[i].unk_00;
            d->unk_08 = e[i].unk_02;
            d->unk_0A = 0;
        }
        for (i = 0; i < arg0->unk_04; i++) {
            Elem *d = &out->unk_0C[k = i];
            d->unk_00 = s[k].unk_00;
            d->unk_04 = s[k].unk_04;
            d->unk_05 = s[k].unk_05;
            d->unk_06 = s[k].unk_06;
            d->unk_08 = s[k].unk_08;
            d->unk_0A = s[k].unk_0A;
            d->unk_0C = s[k].unk_0C;
            d->unk_0E = s[k].unk_0E;
            d->unk_14 = s[k].unk_10;
            d->unk_18 = s[k].unk_14;
            d->unk_1C = s[k].unk_1C;
            d->unk_20 = s[k].unk_18;
            d->unk_24 = s[k].unk_20;
            d->unk_10 = 0;
            d->unk_30 = 0;
            d->unk_2C = 0;
            d->unk_28 = paths + k * arg0->unk_21;
        }
    }
    return out;
#else
    Out *out = (Out *)MOTA_HOST_ALLOC(MOTALIST_ALLOC_SIZE, 0x63);
    In *arg0 = p;
    size_t block = fzgx_noted_block_size(arg0);
    /* a block too small for the 0x28-byte header (or a motion file that did not load: p == NULL) is read as an all-zero one */
    static const In no_header;
    const In *h = (p == NULL || (block != 0 && block < sizeof(In))) ? &no_header : arg0;
    u32 nentries = FZGX_BE16_LOAD(&h->unk_04);
    u32 ntracks = h->unk_06;
    u32 nsignals = h->unk_21;
    u32 nkeys = FZGX_BE16_LOAD(&h->unk_10);
    u32 i;
    const Src *s = (const Src *)((u8 *)arg0 + FZGX_BE32_LOAD(&h->unk_08));
    const u8 *paths = (const u8 *)arg0 + FZGX_BE32_LOAD(&h->unk_0C);
    const Ent8 *e = (const Ent8 *)((u8 *)arg0 + FZGX_BE32_LOAD(&h->unk_24));

    if (!mal_fits(block, FZGX_BE32_LOAD(&h->unk_08), nentries, sizeof(Src)) ||
        (nsignals != 0 && !mal_fits(block, FZGX_BE32_LOAD(&h->unk_0C), nentries, nsignals * 4)) ||
        !mal_fits(block, FZGX_BE32_LOAD(&h->unk_24), ntracks, sizeof(Ent8)) ||
        !mal_fits(block, FZGX_BE32_LOAD(&h->unk_14), nkeys, 0x10) ||
        (block != 0 && FZGX_BE32_LOAD(&h->unk_1C) > block)) {
        nentries = ntracks = nsignals = nkeys = 0;
    }

    /* The file is big-endian disc data: every table below is copied into host structures
     * (keys and key tracks too, which retail reads in place); fn_1_41850 frees the copies. */
    out->unk_00 = h->unk_20;
    out->unk_02 = FZGX_BE16_LOAD(&h->unk_22) | 4;
    out->unk_0C = (Elem *)MOTA_HOST_ALLOC((nentries * sizeof(MotaEntry) + 31) & ~31, 0x67);
    out->unk_10 = nentries;
    out->unk_12 = 0;
    out->unk_04 = 0;
    out->unk_01 = nsignals;
    out->unk_24 = nkeys;
    out->unk_18 = FZGX_BE32_LOAD(&h->unk_18);
    out->unk_26 = ntracks;
    out->unk_28 = (Ent12 *)MOTA_HOST_ALLOC((ntracks * sizeof(MotaTrack) + 31) & ~31, 0x70);
    out->unk_14 = (u8 *)arg0 + FZGX_BE32_LOAD(&h->unk_1C);
    out->unk_1C = 0;
    out->unk_08 = 0;
    out->unk_34 = 0;
    out->unk_27 = 0;
    out->unk_38 = 0;
    out->unk_3C = 0;
    out->unk_40 = 0;
    out->unk_48 = 0;
    out->unk_4C = 0;
    out->unk_44 = 0;
    out->unk_4A = 0;
    out->unk_20 = 0;
    if (nkeys != 0) {
        const u8 *kp = (const u8 *)arg0 + FZGX_BE32_LOAD(&h->unk_14);

        out->unk_20 = (MotaKey *)MOTA_HOST_ALLOC((nkeys * sizeof(MotaKey) + 31) & ~31, 0x7c);
        for (i = 0; i < nkeys; i++, kp += 0x10) {
            MotaKey *k = &out->unk_20[i];

            k->unk_00 = FZGX_BE16_LOAD(kp);
            k->frame = FZGX_BE16_LOAD(kp + 2);
            k->unk_04 = FZGX_BE16_LOAD(kp + 4);
            k->type = kp[6];
            k->pad_07 = kp[7];
            k->value = FZGX_BE32_LOAD(kp + 8);
            k->left = FZGX_BE16_LOAD(kp + 12);
            k->right = FZGX_BE16_LOAD(kp + 14);
        }
    }
    out->unk_2C = (SigData *)MOTA_HOST_ALLOC(((nsignals << 4) + 31) & ~31, 0x82);
    out->unk_30 = (SigData *)MOTA_HOST_ALLOC(((nsignals << 4) + 31) & ~31, 0x83);
    for (i = 0; i < nsignals; i++) {
        fn_1_42458(&out->unk_2C[i], (const SigData *)lbl_1_data_6710);
        fn_1_42458(&out->unk_30[i], (const SigData *)lbl_1_data_6710);
    }
    {
        MotaKeyTrack *tracks = NULL;

        if (nentries * nsignals != 0) {
            tracks = (MotaKeyTrack *)MOTA_HOST_ALLOC((nentries * nsignals * sizeof(MotaKeyTrack) + 31) & ~31, 0x8b);
            for (i = 0; i < nentries * nsignals; i++) {
                tracks[i].unk_00 = paths[i * 4];
                tracks[i].count = paths[i * 4 + 1];
                tracks[i].start = FZGX_BE16_LOAD(paths + i * 4 + 2);
            }
        }
        for (i = 0; i < ntracks; i++) {
            Ent12 *d = &out->unk_28[i];
            u32 entry = FZGX_BE16_LOAD(&e[i].unk_00);

            d->unk_00 = out->unk_14 + FZGX_BE32_LOAD(&e[i].unk_04);
            d->unk_04 = out->unk_0C + entry;
            d->unk_08 = FZGX_BE16_LOAD(&e[i].unk_02);
            d->unk_0A = 0;
        }
        for (i = 0; i < nentries; i++) {
            Elem *d = &out->unk_0C[i];

            d->unk_00 = FZGX_BE16_LOAD(&s[i].unk_00);
            d->unk_04 = s[i].unk_04;
            d->unk_05 = s[i].unk_05;
            d->unk_06 = FZGX_BE16_LOAD(&s[i].unk_06);
            d->unk_08 = FZGX_BE16_LOAD(&s[i].unk_08);
            d->unk_0A = FZGX_BE16_LOAD(&s[i].unk_0A);
            d->unk_0C = FZGX_BE16_LOAD(&s[i].unk_0C);
            d->unk_0E = FZGX_BE16_LOAD(&s[i].unk_0E);
            d->unk_14 = FZGX_BE_F32_LOAD(&s[i].unk_10);
            d->unk_18 = FZGX_BE_F32_LOAD(&s[i].unk_14);
            d->unk_1C = FZGX_BE32_LOAD(&s[i].unk_1C);
            d->unk_20 = FZGX_BE32_LOAD(&s[i].unk_18);
            d->unk_24 = FZGX_BE32_LOAD(&s[i].unk_20);
            d->unk_10 = 0;
            d->unk_30 = 0;
            d->unk_2C = 0;
            d->unk_28 = tracks != NULL ? tracks + i * nsignals : NULL;
        }
    }
    return out;
#endif
}
/* fzgx:end fn_1_41518 */

/* fzgx:begin fn_1_41850 */
struct fn_1_41850_Node {
    u8 pad_0[0x28];
    void *unk_28;
    u8 pad_2c[0x4];
    void *next;
};

void fn_1_41850(void *arg0) {
#ifdef __MWERKS__
    /* WARNING: compiler-diff device, not original code */
    void *temp_r4;
    void *temp_r4_2;
    void *temp_r4_3;
    void *temp_r4_4;
    void *temp_r4_5;
    void *temp_r4_6;
    void *temp_r4_7;
    void *temp_r4_8;
    void *temp_r4_9;
    void *temp_r4_10;
    void *temp_r4_11;
    u16 temp_r3;
    s32 var_r28;
    void *temp_r28;
    s32 var_r27;
    void *var_r27_2;

    temp_r3 = *(u16 *)((u8 *)(arg0) + 2);
    if (temp_r3 & 1) {
        if (!(temp_r3 & 4)) {
            var_r27 = 0;
            var_r28 = 0;
            while (var_r27 < (*(u16 *)((u8 *)(arg0) + 16))) {
                temp_r4 = (((struct fn_1_41850_Node *)(*(void **)((u8 *)(arg0) + 12)))[var_r27].unk_28);
                if (temp_r4 != NULL) {
                    fn_1_46B4(lbl_801A6410.unk_0, temp_r4, "motasglist.c", (0x123));
                }
                var_r28 += 0x34;
                var_r27 += 1;
                            }
            temp_r4_2 = (*(void **)((u8 *)(arg0) + 20));
            if (temp_r4_2 != NULL) {
                fn_1_46B4(lbl_801A6410.unk_0, temp_r4_2, "motasglist.c", (0x125));
            }
            temp_r4_3 = (*(void **)((u8 *)(arg0) + 32));
            if (temp_r4_3 != NULL) {
                fn_1_46B4(lbl_801A6410.unk_0, temp_r4_3, "motasglist.c", (0x126));
            }
        }
        fn_1_46B4(lbl_801A6410.unk_0, (*(void **)((u8 *)(arg0) + 12)), "motasglist.c", (0x128));
    } else {
        var_r27_2 = (*(void **)((u8 *)(arg0) + 12));
        while (var_r27_2 != NULL) {
            temp_r4_4 = (*(void **)((u8 *)(var_r27_2) + 40));
            temp_r28 = (*(void **)((u8 *)(var_r27_2) + 48));
            if (temp_r4_4 != NULL) {
                fn_1_46B4(lbl_801A6410.unk_0, temp_r4_4, "motasglist.c", (0x12E));
            }
            fn_1_46B4(lbl_801A6410.unk_0, var_r27_2, "motasglist.c", (0x12F));
            var_r27_2 = temp_r28;
                    }
        temp_r4_5 = (*(void **)((u8 *)(arg0) + 32));
        if (temp_r4_5 != NULL) {
            fn_1_46B4(lbl_801A6410.unk_0, temp_r4_5, "motasglist.c", (0x131));
        }
    }
    temp_r4_6 = (*(void **)((u8 *)(arg0) + 40));
    if (temp_r4_6 != NULL) {
        fn_1_46B4(lbl_801A6410.unk_0, temp_r4_6, "motasglist.c", (0x133));
    }
    temp_r4_7 = (*(void **)((u8 *)(arg0) + 52));
    if (temp_r4_7 != NULL) {
        fn_1_46B4(lbl_801A6410.unk_0, temp_r4_7, "motasglist.c", (0x10B));
    }
    temp_r4_8 = (*(void **)((u8 *)(arg0) + 56));
    if (temp_r4_8 != NULL) {
        fn_1_46B4(lbl_801A6410.unk_0, temp_r4_8, "motasglist.c", (0x10C));
    }
    temp_r4_9 = (*(void **)((u8 *)(arg0) + 44));
    if (temp_r4_9 != NULL) {
        fn_1_46B4(lbl_801A6410.unk_0, temp_r4_9, "motasglist.c", (0x10D));
    }
    temp_r4_10 = (*(void **)((u8 *)(arg0) + 48));
    if (temp_r4_10 != NULL) {
        fn_1_46B4(lbl_801A6410.unk_0, temp_r4_10, "motasglist.c", (0x10E));
    }
    (*(void **)((u8 *)(arg0) + 52)) = NULL;
    (*((u8 *)(arg0) + 39)) = 0;
    (*(void **)((u8 *)(arg0) + 56)) = NULL;
    (*(s32 *)((u8 *)(arg0) + 60)) = 0;
    (*(s32 *)((u8 *)(arg0) + 64)) = 0;
    (*(s16 *)((u8 *)(arg0) + 72)) = 0;
    (*((u8 *)(arg0) + 76)) = 0;
    temp_r4_11 = (*(void **)((u8 *)(arg0) + 8));
    if ((temp_r4_11 != NULL) && !((*(u16 *)((u8 *)(arg0) + 2)) & 2)) {
        fn_1_46B4(lbl_801A6410.unk_0, temp_r4_11, "motasglist.c", (0x137));
    }
    fn_1_46B4(lbl_801A6410.unk_0, arg0, "motasglist.c", (0x138));
#else
    MotaList *list = (MotaList *)arg0;
    void *temp_r4;
    void *temp_r4_2;
    void *temp_r4_3;
    void *temp_r4_4;
    void *temp_r4_5;
    void *temp_r4_6;
    void *temp_r4_7;
    void *temp_r4_8;
    void *temp_r4_9;
    void *temp_r4_10;
    void *temp_r4_11;
    u16 temp_r3;
    s32 var_r28;
    MotaEntry *temp_r28;
    s32 var_r27;
    MotaEntry *var_r27_2;

    temp_r3 = list->unk_02;
    if (temp_r3 & 1) {
        if (!(temp_r3 & 4)) {
            var_r27 = 0;
            var_r28 = 0;
            while (var_r27 < list->unk_10) {
                temp_r4 = list->unk_0C[var_r27].unk_28;
                if (temp_r4 != NULL) {
                    fn_1_46B4(lbl_801A6410.unk_0, temp_r4, "motasglist.c", (0x123));
                }
                var_r28 += 0x34;
                var_r27 += 1;
                            }
            temp_r4_2 = list->unk_14;
            if (temp_r4_2 != NULL) {
                fn_1_46B4(lbl_801A6410.unk_0, temp_r4_2, "motasglist.c", (0x125));
            }
            temp_r4_3 = list->unk_20;
            if (temp_r4_3 != NULL) {
                fn_1_46B4(lbl_801A6410.unk_0, temp_r4_3, "motasglist.c", (0x126));
            }
        }
#if !FZGX_RETAIL_LAYOUT
        else {
            /* flag 4: retail's tracks and keys point into the file; the host built copies */
            if (list->unk_10 != 0 && list->unk_0C[0].unk_28 != NULL) {
                fn_1_46B4(lbl_801A6410.unk_0, list->unk_0C[0].unk_28, "motasglist.c", (0x124));
            }
            if (list->unk_20 != NULL) {
                fn_1_46B4(lbl_801A6410.unk_0, list->unk_20, "motasglist.c", (0x126));
            }
        }
#endif
        fn_1_46B4(lbl_801A6410.unk_0, list->unk_0C, "motasglist.c", (0x128));
    } else {
        var_r27_2 = list->unk_0C;
        while (var_r27_2 != NULL) {
            temp_r4_4 = var_r27_2->unk_28;
            temp_r28 = var_r27_2->unk_30;
            if (temp_r4_4 != NULL) {
                fn_1_46B4(lbl_801A6410.unk_0, temp_r4_4, "motasglist.c", (0x12E));
            }
            fn_1_46B4(lbl_801A6410.unk_0, var_r27_2, "motasglist.c", (0x12F));
            var_r27_2 = temp_r28;
                    }
        temp_r4_5 = list->unk_20;
        if (temp_r4_5 != NULL) {
            fn_1_46B4(lbl_801A6410.unk_0, temp_r4_5, "motasglist.c", (0x131));
        }
    }
    temp_r4_6 = list->unk_28;
    if (temp_r4_6 != NULL) {
        fn_1_46B4(lbl_801A6410.unk_0, temp_r4_6, "motasglist.c", (0x133));
    }
    temp_r4_7 = list->unk_34;
    if (temp_r4_7 != NULL) {
        fn_1_46B4(lbl_801A6410.unk_0, temp_r4_7, "motasglist.c", (0x10B));
    }
    temp_r4_8 = list->unk_38;
    if (temp_r4_8 != NULL) {
        fn_1_46B4(lbl_801A6410.unk_0, temp_r4_8, "motasglist.c", (0x10C));
    }
    temp_r4_9 = list->unk_2C;
    if (temp_r4_9 != NULL) {
        fn_1_46B4(lbl_801A6410.unk_0, temp_r4_9, "motasglist.c", (0x10D));
    }
    temp_r4_10 = list->unk_30;
    if (temp_r4_10 != NULL) {
        fn_1_46B4(lbl_801A6410.unk_0, temp_r4_10, "motasglist.c", (0x10E));
    }
    list->unk_34 = NULL;
    list->unk_27 = 0;
    list->unk_38 = NULL;
    list->unk_3C = NULL;
    list->unk_40 = NULL;
    list->unk_48 = 0;
    list->unk_4C = 0;
    temp_r4_11 = list->unk_08;
    if ((temp_r4_11 != NULL) && !(list->unk_02 & 2)) {
        fn_1_46B4(lbl_801A6410.unk_0, temp_r4_11, "motasglist.c", (0x137));
    }
    fn_1_46B4(lbl_801A6410.unk_0, list, "motasglist.c", (0x138));
#endif
}
/* fzgx:end fn_1_41850 */

/* fzgx:begin fn_1_41B18 */
void *fn_1_41B18(MotaList *obj, s32 track, s32 index) {
    MotaTrack *result;
    MotaEntry *node;
    int i;

    result = fn_1_41BDC(obj, track);
    if ((obj->unk_02 & 1) != 0) {
        return (char *)result->unk_04 + index * sizeof(MotaEntry);
    }

    node = result->unk_04;
    for (i = 0; i < index; i++) {
        node = node->unk_30;
    }
    return node;
}
/* fzgx:end fn_1_41B18 */

/* fzgx:begin fn_1_41BDC */
MotaTrack *fn_1_41BDC(MotaList *data, s32 index) {
    if (index < data->unk_26) {
        return data->unk_28 + index;
    }

    if (data->unk_34 == 0) {
        /* retail returns the list itself when index is past the inline tracks and there is no extension: never a valid track */
        return (MotaTrack *)data;
    }

    return data->unk_34 + (index - data->unk_4C);
}
/* fzgx:end fn_1_41BDC */

/* fzgx:begin fn_1_41C18 */
#include "types.h"
#include "rel/main_rel/motasglist.h"

typedef struct Sig_fn_1_41328_RelocData {
    u32 count;
    u32 values[1];
} Sig_fn_1_41328_RelocData;
/* Prototype-only copy of game_b.c's StringTable (the .mta name table): the offsets stay 32-bit on the host. */
typedef struct Sig_fn_1_41488_Fn41488Data {
    u32 count;
#if FZGX_RETAIL_LAYOUT
    char *strings;
#else
    u32 strings;
#endif
} Sig_fn_1_41488_Fn41488Data;


extern int fn_1_41488(Sig_fn_1_41488_Fn41488Data *, const char *);
extern void fn_1_41328(Sig_fn_1_41328_RelocData *);

void fn_1_41C18(MotaList *arg0, void *arg1) {
    s32 i;
    MotaEntry *entry;
    s32 index;

    arg0->unk_04 = arg1;
    fn_1_41328((Sig_fn_1_41328_RelocData *)arg1);
    if (arg0->unk_02 & 4) {
        for (i = 0; i < arg0->unk_10; i++) {
            entry = &arg0->unk_0C[i];
            index = fn_1_41488((Sig_fn_1_41488_Fn41488Data *)arg1,
                             (const char *)arg0->unk_14 + entry->unk_1C);
            entry->unk_02 = index;
            if (entry->unk_02 == 65535) {
                entry->unk_02 = 0;
            }
        }
    }
}
/* fzgx:end fn_1_41C18 */

/* fzgx:begin fn_1_41CB8 */
static inline void fn_1_41CB8_walk(MotaTrack *entry, int n) {
    MotaEntry *node;
    int j;
    node = entry->unk_04;
    j = 0;
    while (j < n) {
        node = node->unk_30;
        j++;
    }
}


void fn_1_41CB8(MotaList *data) {
    MotaTrack *entry;
    u32 offset;
    int i;
    void *a;
    void *b;
    void *c;
    void *resource;

    fn_1_42E74(data->unk_08);

    if (data->unk_12 < data->unk_26) {
        entry = (MotaTrack *)((u8 *)data->unk_28 + data->unk_12 * (s32)sizeof(MotaTrack));

    } else if (data->unk_34 != 0) {
        entry = (MotaTrack *)((u8 *)data->unk_34 + (data->unk_12 - data->unk_4C) * (s32)sizeof(MotaTrack));
    }

    if ((data->unk_02 & 1) == 0) {
        fn_1_41CB8_walk(entry, entry->unk_0A);
    }

    i = 0;
    offset = 0;
    while (i < data->unk_01) {
        a = fn_1_42044(data, i);
        b = (u8 *)data->unk_2C + offset;
        c = (u8 *)data->unk_30 + offset;
        if (a != 0) {
            resource = fn_1_42254(data, i);
        } else {
            a = lbl_1_data_6710;
            resource = lbl_1_data_6710;
        }
        if (((0) == ((*(u16 *)b & 4)))) {
            fn_1_42458(b, resource);
        }
        fn_1_42458(c, a);
        offset += 16;
        i++;
    }
}
/* fzgx:end fn_1_41CB8 */

/* fzgx:begin fn_1_41E34 */
typedef struct MotasglistResult {
    u16 first;
    u16 second;
    f32 value;
    u16 third;
} MotasglistResult;

void fn_1_41E34(MotaList *data, u32 index, MotasglistResult *result) {
    MotaSignal *entry_a = &data->unk_2C[index];
    MotaSignal *entry_b = &data->unk_30[index];
    f32 delta;
    f32 start;
    f32 end;
    f32 value;

    result->first = entry_a->value8;
    result->second = entry_b->value8;
    delta = (entry_b->value2 - entry_a->value2);
    if (lbl_1_rodata_F34 == delta) {
        delta = lbl_1_rodata_F30;
    }
    result->value = (data->unk_08->anim.position - entry_a->value2) / delta;
    if (result->first == result->second) {
        start = entry_a->value4;
        end = entry_b->value4;
        value = result->value * (end - start);
        result->value = start + value;
        result->value = result->value / lbl_1_rodata_F38;
    }
    result->third = entry_b->value0;
}
/* fzgx:end fn_1_41E34 */

/* fzgx:begin fn_1_41F58 */
typedef u16 (*Fn41F58Callback)(void *arg, void *entry);

void fn_1_41F58(MotaList *data, int type, Fn41F58Callback callback, void *arg) {
    MotaKey *entry;
    int i;

    for (i = 0; i < data->unk_24; i++) {
        entry = data->unk_20 + i;
        if (entry->type == type) {
            entry->value = callback(arg, data->unk_14 + entry->value);
        }
    }

    for (i = 0; i < data->unk_4A; i++) {
        entry = data->unk_3C + i;
        if (entry->type == type) {
            entry->value = callback(arg, data->unk_40 + entry->value);
        }
    }
}
/* fzgx:end fn_1_41F58 */

/* fzgx:begin fn_1_42044 */
static inline MotaEntry *fn_1_42044_node(MotaTrack *entry, u16 flags) {
    MotaEntry *node;
    s32 i;

    if (flags & 1) {
        node = entry->unk_04 + entry->unk_0A;
    } else {
        node = entry->unk_04;
        for (i = 0; i < entry->unk_0A; i++) {
            node = node->unk_30;
        }
    }
    return node;
}

MotaKey *fn_1_42044(MotaList *data, s32 track) {
    u16 index = data->unk_12;
    u8 count = data->unk_26;
    MotaTrack *entry;
    u16 flags;
    MotaEntry *node;
    MotaKeyTrack *t;
    u8 n;
    MotaKey *keys;
    s32 frame;

    if (index < count) {
        entry = &data->unk_28[index];
    } else if (data->unk_34 != NULL) {
        entry = &data->unk_34[index - data->unk_4C];
    }
#ifndef __MWERKS__
    /* retail dereferences an unassigned entry here; the callers already take NULL as "no key" */
    else {
        return NULL;
    }
#endif

    flags = data->unk_02;
    node = fn_1_42044_node(entry, flags);
#ifndef __MWERKS__
    if (node->unk_28 == NULL) {
        return NULL;
    }
#endif

    t = &node->unk_28[track];
    frame = data->unk_08->anim.position;
    if (data->unk_12 >= data->unk_26) {
        keys = data->unk_3C;
    } else {
        keys = data->unk_20;
    }

    n = t->count;
    if (n != 0 || keys != NULL) {
        if (data->unk_02 & 4) {
            MotaKey *k;
            MotaKey *base;
            s32 j;

            if (n == 0) {
                return NULL;
            }
            base = &keys[t->start];
            k = base;
            for (j = 0; j < n; j++) {
                if ((u16)frame < k->frame) {
                    break;
                }
                k++;
            }
            if (j == n) {
                j = 0;
            }
            return &base[j];
        } else {
            u16 start = t->start;
            u16 cur;
            MotaKey *k;
            u16 best = 0xFFFF;

            cur = start;

            do {
                k = &keys[cur];
                if ((u16)frame < k->frame) {
                    best = cur;
                    cur = k->left;
                } else {
                    cur = k->right;
                }
            } while (cur != 0xFFFF);

            if (best == 0xFFFF) {
                best = start;
                while (keys[best].left != 0xFFFF) {
                    best = keys[best].left;
                }
            }
            return &keys[best];
        }
    }
    return NULL;
}
/* fzgx:end fn_1_42044 */

/* fzgx:begin fn_1_42254 */
static inline MotaEntry *fn_1_42254_node(MotaTrack *entry, u16 flags) {
    MotaEntry *node;
    s32 i;

    if (flags & 1) {
        node = entry->unk_04 + entry->unk_0A;
    } else {
        node = entry->unk_04;
        for (i = 0; i < entry->unk_0A; i++) {
            node = node->unk_30;
        }
    }
    return node;
}

MotaKey *fn_1_42254(MotaList *data, s32 track) {
    u16 index = data->unk_12;
    u8 count = data->unk_26;
    MotaTrack *entry;
    u16 flags;
    MotaEntry *node;
    MotaKeyTrack *t;
    u8 n;
    MotaKey *keys;
    s32 frame;

    if (index < count) {
        entry = &data->unk_28[index];
    } else if (data->unk_34 != NULL) {
        entry = &data->unk_34[index - data->unk_4C];
    }
#ifndef __MWERKS__
    /* retail dereferences an unassigned entry here; the callers already take NULL as "no key" */
    else {
        return NULL;
    }
#endif

    flags = data->unk_02;
    node = fn_1_42254_node(entry, flags);
#ifndef __MWERKS__
    if (node->unk_28 == NULL) {
        return NULL;
    }
#endif

    t = &node->unk_28[track];
    frame = data->unk_08->anim.position;
    if (data->unk_12 >= data->unk_26) {
        keys = data->unk_3C;
    } else {
        keys = data->unk_20;
    }

    n = t->count;
    if (n != 0 || keys != NULL) {
        if (data->unk_02 & 4) {
            MotaKey *k;
            MotaKey *base;
            s32 j;

            base = &keys[t->start];
            k = base;
            for (j = 0; j < n; j++) {
                if ((u16)frame < k->frame) {
                    break;
                }
                k++;
            }
            if (j == 0) {
                j = n;
            }
            return &base[j - 1];
        } else {
            u16 start = t->start;
            u16 cur;
            MotaKey *k;
            u16 best = 0xFFFF;

            cur = start;

            do {
                k = &keys[cur];
                if ((u16)frame < k->frame) {
                    best = cur;
                    cur = k->left;
                } else {
                    cur = k->right;
                }
            } while (cur != 0xFFFF);

            if (best == 0xFFFF) {
                best = start;
                while (keys[best].left != 0xFFFF) {
                    best = keys[best].left;
                }
            }
            return &keys[best];
        }
    }
    return NULL;
}
/* fzgx:end fn_1_42254 */

/* fzgx:begin fn_1_42458 */
void fn_1_42458(SigData *dst, const SigData *src) {
    dst->value0 = src->value0;
    dst->value8 = src->value8;
    dst->value2 = src->value2;
    dst->value4 = src->value4;
}
/* fzgx:end fn_1_42458 */
