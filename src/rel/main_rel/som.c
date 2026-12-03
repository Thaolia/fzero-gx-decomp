#include "types.h"
#include "dolphin/os/OSThread.h"
extern int sprintf(char *, const char *, ...);
#include "rel/main_rel/globals.h"
#include "rel/main_rel/som.h"
#include "rel/main_rel/loadfile.h"

extern u32 lbl_1_bss_3BBC;
#ifndef __MWERKS__
/* The real objects behind the MWCC section views below (lbl_1_bss_3B28, lbl_1_bss_3B2C, lbl_1_bss_3B30). */
#define lbl_1_data_5184 _lc_lbl_1_data_5184
#include "rel/main_rel/live_camera.h"
#undef lbl_1_data_5184
#endif
extern void fn_1_465D0(char *, int);

extern void OSPanic(const void *, int, const void *, ...);

/* fzgx:begin fn_1_1304C */
#ifndef __MWERKS__
#include "fzgx_endian.h"
#endif
typedef void (*SomCallback)(u32);

typedef struct SomSource {
    char path[0x80];
    u8 *dst;
    SomCallback callback;
} SomSource;

extern void *fn_1_45D0(int heap, s32 size, const char *file, int line);
extern void fn_1_46B4(int heap, void *ptr, const char *file, int line);
extern u8 fn_1_1361C(LoadFile *file, void *buffers);
extern void fn_80008BA8(void *dst, void *src, u32 size);
extern volatile int lbl_801A6410[1];  /* fzgx-allow: S2 volatile keeps the verified access order */
extern volatile u32 lbl_1_data_5184;  /* fzgx-allow: S2 volatile keeps the verified access order */
#ifdef __MWERKS__
extern u8 lbl_1_bss_1800[];
#endif

#ifdef __MWERKS__
#define SOM_FAIL 0
#else
/* Both callers read the result right away (retail would fault on 0): a failed load reports a
 * decoded size of 0 through a valid address instead. */
static u32 fn_1_1304C_zero;
#define SOM_FAIL (fn_1_1304C_zero = 0, &fn_1_1304C_zero)
#endif

#ifndef __MWERKS__
extern void fn_8000659C(void);
extern void fn_1_3308(void);
extern void fn_1_D3214(void);
extern void VIWaitForRetrace(void);

/* fn_1_1361C keeps one read in flight ahead of the decoder, into the buffer it just finished. The
 * decoder can stop before that read completes; retail's disc was slow enough that the caller never
 * freed a buffer under it, the host's io thread lands it in whatever heap 2 handed out since. */
static void fn_1_1304C_drain(void) {
    while (lbl_1_bss_3BBC == 0) {
        fn_8000659C();
        fn_1_3308();
        fn_1_D3214();
        VIWaitForRetrace();
    }
}
#endif

/* LZSS decoder: 4 KB ring buffer, 12-bit offsets, 4-bit lengths (threshold 2). */
u32 *fn_1_1304C(SomSource *source, LoadFile *image) {
    u32 size;
    void *buffers[2];
    u32 header[2];
    LoadFile file;
    u8 window[0x1000 + 0x12 - 1];
    int offset;
    int r;
    u32 pos;
    u8 *out;
    u32 flags;
    u8 *dst;
    u32 end;
    SomCallback callback;
    int len;
    int k;
    long i;
    u8 c;

    dst = source->dst;
    callback = source->callback;
#ifdef __MWERKS__
    /* WARNING: compiler-diff device, not original code: lbl_1_bss_3B28, lbl_1_bss_3B2C and
     * lbl_1_bss_3B30's byte at 0x88 addressed from lbl_1_bss_1800, the TU's .bss base */
    *(u32 *)(lbl_1_bss_1800 + 0x2328) = 0;
    *(u32 *)(lbl_1_bss_1800 + 0x232c) = 0;
    lbl_1_bss_1800[0x23b8] = 0;
#else
    lbl_1_bss_3B28 = 0;
    lbl_1_bss_3B2C = 0;
    lbl_1_bss_3B30.unk_88 = 0;
    lbl_1_bss_3BBC = 1;
#endif
    if (image != 0) {
        fn_80008BA8(&file, image, sizeof(LoadFile));
    } else if (fn_1_45730(source->path, &file) == 0) {
        return SOM_FAIL;
    }

    buffers[0] = fn_1_45D0(lbl_801A6410[0], lbl_1_data_5184, (const char *)&lbl_1_data_5188, 0x243);
    buffers[1] = fn_1_45D0(lbl_801A6410[0], lbl_1_data_5184, (const char *)&lbl_1_data_5188, 0x244);
#ifndef __MWERKS__
    /* fn_1_45D0 returns NULL when heap 2 is out of memory; retail streams into it regardless. */
    if (buffers[0] == NULL || buffers[1] == NULL) {
        if (buffers[0] != NULL) {
            fn_1_46B4(lbl_801A6410[0], buffers[0], (const char *)&lbl_1_data_5188, 0x278);
        }
        if (buffers[1] != NULL) {
            fn_1_46B4(lbl_801A6410[0], buffers[1], (const char *)&lbl_1_data_5188, 0x277);
        }
        fn_1_45850(&file);
        return SOM_FAIL;
    }
#endif

    header[0] = fn_1_1361C(&file, buffers) << 24;
    header[0] |= fn_1_1361C(&file, buffers) << 16;
    header[0] |= fn_1_1361C(&file, buffers) << 8;
    header[0] |= fn_1_1361C(&file, buffers);
    header[1] = fn_1_1361C(&file, buffers) << 24;
    header[1] |= fn_1_1361C(&file, buffers) << 16;
    header[1] |= fn_1_1361C(&file, buffers) << 8;
    header[1] |= fn_1_1361C(&file, buffers);
#ifndef __MWERKS__
    /* header[] was assembled high byte first, which the console stores in stream order; store it the
     * same way here so __lwbrx reads the stream's little-endian words. */
    FZGX_BE32_STORE(&header[0], header[0]);
    FZGX_BE32_STORE(&header[1], header[1]);
#endif

    end = __lwbrx(header, 0) + 8;
    size = __lwbrx(header, 4);
    if (end == 0 || size == 0) {
#ifndef __MWERKS__
        /* retail leaks the file and both buffers here; heap 2 is small enough to notice */
        fn_1_1304C_drain();
        fn_1_45850(&file);
        fn_1_46B4(lbl_801A6410[0], buffers[1], (const char *)&lbl_1_data_5188, 0x277);
        fn_1_46B4(lbl_801A6410[0], buffers[0], (const char *)&lbl_1_data_5188, 0x278);
#endif
        return SOM_FAIL;
    }

    out = dst;
    pos = 8;
    for (i = 0; i < 0xfee; i++) {
        window[i] = 0;
    }
    r = 0xfee;
    flags = 0;
    for (;;) {
        flags >>= 1;
        if ((flags & 0x100) == 0) {
            if (pos >= end) {
                break;
            }
            flags = fn_1_1361C(&file, buffers) | 0xff00;
            pos++;
        }
        if (flags & 1) {
            if (pos >= end) {
                break;
            }
            c = fn_1_1361C(&file, buffers);
            *out++ = c;
            pos++;
            window[r] = c;
            r++;
            r &= 0xfff;
        } else {
            if (pos >= end) {
                break;
            }
            offset = fn_1_1361C(&file, buffers);
            if (pos + 1 >= end) {
                break;
            }
            len = fn_1_1361C(&file, buffers);
            pos += 2;
            offset |= (len & 0xf0) << 4;
            len = (len & 0xf) + 2;
            for (k = 0; k <= len; k++) {
                c = window[(offset + k) & 0xfff];
                *out++ = c;
                window[r] = c;
                r++;
                r &= 0xfff;
            }
        }
    }

#ifndef __MWERKS__
    fn_1_1304C_drain();
#endif
    fn_1_45850(&file);
    fn_1_46B4(lbl_801A6410[0], buffers[1], (const char *)&lbl_1_data_5188, 0x277);
    fn_1_46B4(lbl_801A6410[0], buffers[0], (const char *)&lbl_1_data_5188, 0x278);
    if (callback != 0) {
        callback(size);
    }
#ifdef __MWERKS__
    return &size;
#else
    /* Retail returns the address of the dead local `size` and the caller reads it right after; a
     * host compiler treats that address as invalid, so outside MWCC the value outlives the call. */
    {
        static u32 fn_1_1304C_size;
        fn_1_1304C_size = size;
        return &fn_1_1304C_size;
    }
#endif
}
/* fzgx:end fn_1_1304C */

/* fzgx:begin fn_1_1350C */
#define lbl_1_data_5184 _lc_lbl_1_data_5184
#ifdef __MWERKS__
#define lbl_1_bss_1800 _lc_lbl_1_bss_1800
#endif
#include "rel/main_rel/live_camera.h"
#undef lbl_1_data_5184
#undef lbl_1_bss_1800

extern u32 fn_80008E30(u32);
extern u8 lbl_1_bss_17B4[12];
extern void strcpy(Obj_1_bss_3B30 *, void *);
extern u8 lbl_1_bss_1810[8984];
extern void fn_8000659C(void);

extern void fn_1_6DD0(u8);
extern u32 *fn_1_1289C(u32 *);
extern s32 fn_1_4C10(void);
extern s32 fn_1_40BB4(void);
extern s32 fn_1_F2F34(void);
extern u32 fn_1_F45A4(void);
extern u32 fn_1_F4594(void);
extern f32 lbl_1_bss_1160[403];
extern void fn_1_5370(s32, s16);
extern const f64 lbl_1_rodata_548[2];
extern u32 lbl_801A63C0;
extern void fn_1_8636C(s16, void *);
extern void fn_1_862A8(s16, void *);
extern void lbl_8006DC6C(void *);
extern void lbl_8006E1B0(void *, void *);
extern s32 lbl_8006D24C(f32, f32);

u8 fn_1_1350C(LoadFile *arg0, u8 *arg1) {
    s32 size;
    u8 result;
    if (lbl_1_bss_3B28 == 0) {
        size = lbl_1_data_5180;
        /* volatile: the shared streaming state is read in program order, not CSEd or hoisted */
        if (*(volatile u32 *)&lbl_1_bss_3B2C + *(volatile u32 *)&lbl_1_data_5180 > fn_1_45B2C(arg0)) {
            size = (fn_1_45B2C(arg0) - lbl_1_bss_3B2C + 0x1F) & ~0x1F;
        }
        if (size > 0) {
            fn_1_458A0(arg0, arg1, size, lbl_1_bss_3B2C);
        }
        /* volatile: the two global words are accumulated in the order retail loads them */
        *(volatile u32 *)&lbl_1_bss_3B2C += *(volatile u32 *)&lbl_1_data_5180;
    }
    /* volatile: the index counter is a live shared object, read and advanced as written */
    result = arg1[*(volatile u32 *)&lbl_1_bss_3B28];
    /* volatile: the index counter is a live shared object, read and advanced as written */
    (lbl_1_bss_3B28)++;
    /* volatile: the index counter is a live shared object, read and advanced as written */
    if (*(volatile u32 *)&lbl_1_bss_3B28 >= *(volatile u32 *)&lbl_1_data_5180) {
        lbl_1_bss_3B28 = 0;
    }
    return result;
}
/* fzgx:end fn_1_1350C */

/* fzgx:begin fn_1_1361C */
extern void fn_1_1383C(uptr request);
extern void DCInvalidateRange(void *addr, u32 len);
extern void fn_8000659C(void);
extern void fn_1_3308(void);
extern void fn_1_D3214(void);
extern void VIWaitForRetrace(void);

extern volatile u32 lbl_1_data_5184;  // volatile: retail reloads it on every access

#ifdef __MWERKS__
/* WARNING: compiler-diff device, not original code: lbl_1_bss_3B28, lbl_1_bss_3B2C, lbl_1_bss_3B30
 * + 0x88 and lbl_1_bss_3BBC addressed from lbl_1_bss_1800, the TU's .bss base */
typedef struct {
    u8 _0[0x2328];
    volatile u32 w2328;   // 0x2328  read cursor (active buffer)
    volatile u32 w232c;   // 0x232c  write offset
    u8 _pad1[0x23b8 - 0x232c - 4];
    volatile u8 b23b8;    // 0x23b8  buffer toggle
    u8 _pad2[3];
    volatile s32 w23bc;   // 0x23bc  DMA-ready flag
} SomRing;
#define SOM_READ_POS (s->w2328)
#define SOM_WRITE_POS (s->w232c)
#define SOM_BUFFER (s->b23b8)
#define SOM_DMA_READY (s->w23bc)
#else
#define SOM_READ_POS (*(volatile u32 *)&lbl_1_bss_3B28)  /* fzgx-allow: S2 SomRing's volatile fields */
#define SOM_WRITE_POS (*(volatile u32 *)&lbl_1_bss_3B2C)  /* fzgx-allow: S2 SomRing's volatile fields */
#define SOM_BUFFER (*(volatile u8 *)&lbl_1_bss_3B30.unk_88)  /* fzgx-allow: S2 SomRing's volatile fields */
#define SOM_DMA_READY (*(volatile s32 *)&lbl_1_bss_3BBC)  /* fzgx-allow: S2 set by the DMA callback fn_1_1383C */
#endif


u8 fn_1_1361C(LoadFile *a, void *b_ptr) {
    uptr *b = (uptr *)b_ptr;
#ifdef __MWERKS__
    SomRing *s = (SomRing *)lbl_1_bss_1800;
#endif
    int n;

    if (SOM_WRITE_POS == 0) {
        n = lbl_1_data_5184;
        SOM_BUFFER = 0;
        if (SOM_WRITE_POS + lbl_1_data_5184 > fn_1_45B2C(a)) {
            n = ((fn_1_45B2C(a) - SOM_WRITE_POS) + 0x1f) & ~0x1f;
        }
        if (n > 0) {
            DCInvalidateRange((void *)b[SOM_BUFFER], lbl_1_data_5184);
            SOM_DMA_READY = 0;
            fn_1_45964(a, (void *)b[SOM_BUFFER], n, SOM_WRITE_POS, fn_1_1383C);
        }
        SOM_WRITE_POS += lbl_1_data_5184;
        SOM_BUFFER = 1 - SOM_BUFFER;
    }

    if (SOM_READ_POS == 0) {
        n = lbl_1_data_5184;
        if (SOM_WRITE_POS + lbl_1_data_5184 > fn_1_45B2C(a)) {
            n = ((fn_1_45B2C(a) - SOM_WRITE_POS) + 0x1f) & ~0x1f;
        }
        while (SOM_DMA_READY == 0) {
            fn_8000659C();
            fn_1_3308();
            fn_1_D3214();
            VIWaitForRetrace();
        }
        if (n > 0) {
            DCInvalidateRange((void *)b[SOM_BUFFER], lbl_1_data_5184);
            SOM_DMA_READY = 0;
            fn_1_45964(a, (void *)b[SOM_BUFFER], n, SOM_WRITE_POS, fn_1_1383C);
        }
        SOM_WRITE_POS += lbl_1_data_5184;
        SOM_BUFFER = 1 - SOM_BUFFER;
    }

    {
        u8 *buf = (u8 *)b[SOM_BUFFER];
        u8 ret = buf[SOM_READ_POS];
        SOM_READ_POS = SOM_READ_POS + 1;
        if (SOM_READ_POS >= lbl_1_data_5184) SOM_READ_POS = 0;
        return ret;
    }
}
/* fzgx:end fn_1_1361C */

/* fzgx:begin fn_1_1383C */
void fn_1_1383C(uptr request) {
    lbl_1_bss_3BBC = 1;
}
/* fzgx:end fn_1_1383C */
