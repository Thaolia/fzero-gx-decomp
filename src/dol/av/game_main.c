#include "types.h"
#include "rel_module.h"
#include "mmu.h"
#include "mmu_addr.h"
#include "dolphin/gx_wgpipe.h"
#include "dolphin/vi.h"
#include "dol/data/lbl_801A63D0.h"
#include <dolphin/dvd.h>

typedef struct Module {
    u8 pad[0x34];
    void *(*entry)(void);
} Module;

typedef struct GXColor {
    u8 r, g, b, a;
} GXColor;

typedef f32 Mtx44[4][4];

extern u32 lbl_801A66B4;
extern f32 lbl_801A6E40;
extern const f32 lbl_801A6E44;
extern const f32 lbl_801A6E48;
extern const f32 lbl_801A6E4C;
extern const f32 lbl_801A6E50;
extern const f32 lbl_801A6E54;
extern u32 lbl_801A7900[2];
extern uptr lbl_801A66CC;
extern u8 lbl_801A66B0[4];
extern char lbl_801A63C4[8];
extern u8 lbl_801A66AC;
extern char lbl_80095EA0[15];
#if defined(VERSION_GFZJ01) && !defined(__MWERKS__)
/* GFZJ01 names these files "fz.*": with the USA objects the Japanese host asked its disc for "fze.*" */
char lbl_801A63C4[8] = "fz.str";
char lbl_80095EA0[15] = "fz.sample.rel";
#endif
extern u8 lbl_8015B920[];
extern GXColor lbl_801A6E58;
extern GXColor lbl_801A7908;
extern void *lbl_801A6D00;
extern f32 lbl_801A6E5C;
extern f32 lbl_801A6E64;
extern f32 lbl_801A6E68;
extern f32 lbl_801A6E6C;
extern f32 lbl_801A6E90;
extern f32 lbl_801A6E94;

extern u32 OSGetResetCode(void);
extern int __cntlzw(unsigned int value);
extern u32 DVDInit(void);
extern u32 OSGetProgressiveMode(void);
extern u32 OSInit(void);
extern void mathutil_init(void);
extern void fn_800063AC(void);
extern void fn_80006B30(void (*)(void));
extern u32 fn_8006CCC8(void);
extern f32 fn_8006CD40(f32);
extern void fn_80070158(s32 useLC);
extern u32 fn_80070538(void);
extern void fn_80070620(s32);
extern u32 fn_80070774(u32, u32, u32);
extern u32 fn_80070AC0(u32, u32);
extern s32 fn_80006354(DVDFileInfo *, void *, u32, u32);
extern void fn_80006AFC(void);
extern void fn_8006FCB4(void);
extern void fn_8006FF8C(s32);
extern void fn_8007075C(u32);
extern void fn_800721FC(f32, f32, f32, f32);
extern u32 fn_80072BD0(u32);
extern u32 fn_800728A8(s32, s32, s32, s32);
extern void GXSetAlphaCompare(s32, u8, s32, s32, u8);
extern void fn_80037D40(u8, u8);
extern void fn_80007A44(void);
extern void fn_8006CDFC(void *);
extern void fn_8006CE1C(f32);
extern uptr fn_800702E4(u32);
extern u32 fn_800791A4(void);
extern void OSGetSavedRegion(void *, void *);
extern void *memset(void *, int, u32);
extern void *memcpy(void *, const void *, u32);
extern s32 DVDOpen(char *, DVDFileInfo *);
extern void *OSAllocFromArenaHi(u32, u32);
extern void fn_8000DD68(u32);
extern s32 DVDClose(DVDFileInfo *);
extern u32 PADInit(void);
extern void PADSetAnalogMode(u32);
extern void fn_8006B188(void);
extern void *OSGetArenaLo(void);
extern void *OSGetArenaHi(void);
extern void OSSetArenaLo(void *);
extern void OSSetArenaHi(void *);
extern u32 OSGetTick(void);
extern int OSLink(void *newModule, void *bss);
extern s32 OSUnlink(void *);
extern void fn_800793D4(void *, u32, u32);
s32 fn_80005E0C(void);
extern void fn_8006FD1C(void);
extern s32 fn_8006FDEC(void);
extern void fn_8006FEFC(void);
extern void GXInvalidateTexAll(void);
typedef struct _GXTexObj GXTexObj;
extern void GXInitTexObj(GXTexObj *obj, void *image, u16 width, u16 height, u32 format, u32 wrap_s, u32 wrap_t, u8 mipmap);
extern void fn_800723F8(void);
extern void fn_8007245C(u32);
extern void fn_80074788(u32);
extern void fn_80074660(u32);
extern void fn_80073678(u32);
extern void fn_80073898(u32);
extern void fn_80073C6C(s32);
extern void fn_80072EDC(s32, s32);
extern void fn_800745A4(u32, s32, s32, u32, u32, u32);
extern void fn_800734A8(u32, s32, s32, s32);
extern void fn_80072AB0(s32, s32, s32);
extern void fn_80072C24(s32, s32, s32, s32, s32);
extern void fn_80072D64(s32, s32, s32, s32, u8, s32);
extern void fn_80072CC4(s32, s32, s32, s32, s32);
extern void fn_80072E20(s32, s32, s32, s32, u8, s32);
extern void fn_800747D0(u32, u32, s32, s32, u32, s32, s32);
extern void fn_800371F8(s32, GXColor);
extern void fn_80074918(u8, s32, u8);
extern void fn_800377F8(s32, f32, f32, f32, f32, GXColor);
extern void fn_80072864(u32);
extern void lbl_8006D758(void);
extern void GXLoadPosMtxImm(void *, u32);
extern void C_MTXOrtho(Mtx44, f32, f32, f32, f32, f32, f32);
extern void fn_800737E4(Mtx44, s32);
extern void fn_80073778(void *, s32);
extern void fn_8003462C(u32, u32, u32);

void fn_80005660(void);
void fn_80005738(void);
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
extern s32 lbl_801A9B54;
extern u32 OSGetEuRgb60Mode(void);
extern void OSSetEuRgb60Mode(u32 mode);
#endif
void fn_800057CC(void);
void fn_800057F8(void);
void fn_80005858(void);
void fn_800058D8(void);
void fn_8000591C(void);
void fn_80005A08(void);
void fn_80005AD0(GXTexObj *arg0);
void fn_80005B10(void *arg0);

void main(int argc, char **argv) {
    u32 reset_code;
    u32 reset_match;
    u32 *base;
    u32 value;

    reset_code = OSGetResetCode();
    reset_match = (u32)__cntlzw(((u32)1 << 31) - reset_code) >> 5;
    if (reset_match) {
        fn_800057F8();
    }

#ifdef __MWERKS__
    /* Points the PowerPC exception vectors at `rfi`: console set-up only. */
    value = 0x4C000064;
    base = (u32 *)((u32)0x40000000 << 1);
    base[0x200 / 4] = value;
    base[0x300 / 4] = value;
    base[0x400 / 4] = value;
    base[0x600 / 4] = value;
    base[0x700 / 4] = value;
    base[0xC00 / 4] = value;
    base[0xD00 / 4] = value;
    base[0x1000 / 4] = value;
    base[0x1100 / 4] = value;
    base[0x1200 / 4] = value;
    base[0x1300 / 4] = value;
#endif
#if defined(VERSION_GFZJ01)
#ifndef __MWERKS__
    extern u32 OSGetFontEncode(void);   /* host only: MWCC compiles the call without the prototype, as before */
#endif
    /* JP: the language index depends on the font encoding of the console */
    lbl_801A66B4 = (OSGetFontEncode() & 0xFFFF) == 0 ? 0 : 5;
#else
    lbl_801A66B4 = 0;
#endif
    fn_80005660();
    fn_8000591C();
}

void fn_80005660(void) {
    u32 reset_code;
    u32 reset_match;
    u32 v1;

    OSInit();
    DVDInit();
    fn_80006AFC();
    fn_80006B30((void (*)(void))fn_80006354);
    VIInit();
    mathutil_init();
    fn_80070158(1);
    fn_8007075C(1);
    fn_8006FF8C(1);
    fn_80070538();
    fn_800071B8();
    reset_code = OSGetResetCode();
    reset_match = (u32)__cntlzw(((u32)1 << 31) - reset_code) >> 5;
    if (reset_match && OSGetProgressiveMode() != 0) {
        v1 = 1;
        fn_80070620(v1);
    } else {
        v1 = 0;
        fn_80070620(v1);
    }
    fn_80070774(1, 0xC0000, 1);
    fn_8006FCB4();
    fn_8006CCC8();
    fn_8006CD40(lbl_801A6E40);
    fn_80070AC0(32, 1);
    fn_80005738();
    fn_800057CC();
    fn_800058D8();
    fn_800063AC();
    fn_80005A08();
    fn_80005858();
}

#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
/* PAL video mode selection after the EuRGB60 setting was reset (retail fn_80005A1C and its two helpers; fn_800366E8 is the SDK's GXGetYScaleFactor of PAL's build).
 * The render-mode view is the one of avsystem.c. */
typedef struct PalRenderMode {
    u32 unk_0;
    u16 unk_4;
    u16 unk_6;
    u16 unk_8;
    u8 pad_A[0xF];
    u8 unk_19;
    u8 unk_1A[0x18];
    u8 unk_32[0];
} PalRenderMode;

extern PalRenderMode *lbl_801A6CF4;
extern uptr *lbl_801A6D30;
extern u8 lbl_8012AFB8[60];
extern u32 lbl_8012B030[];
extern u32 lbl_8012B06C[];
extern u32 lbl_8012B0A8[];
extern u32 lbl_8012B0E4[];
extern u32 lbl_8019E150[];
extern void GXAdjustForOverscan(void *, void *, u16, u16);
extern u32 GXSetDispCopyYScale(f32);
extern void fn_80035110(void *, u8);
extern u32 fn_80038EEC(f32, f32, f32, f32, f32, f32);
extern void fn_80074188(u32, u32, u32, u32);
extern void fn_8007423C(u32, u32, u32, u32);
extern void fn_800743C4(s32, u32);
extern void fn_80034ECC(u8, u8 *, u32, u8 *);
extern void OSPanic(const char *, int, const char *, ...);

/* the fraction of efb lines per xfb line the copy filter can do: the scale whose resulting height is the xfb height */
static u32 gx_scaled_height(u32 efbHeight, f32 scale) {
    u32 iScale = (u32)(256.0f / scale) & 0x1FF;
    u32 height = ((efbHeight - 1) << 8) / iScale + 1;

    if (iScale > 0x80 && iScale < 0x100) {
        while (!(iScale & 1)) {
            iScale >>= 1;
        }
        if (efbHeight % iScale == 0) {
            height++;
        }
    }
    if (height > 0x400) {
        height = 0x400;
    }
    return height;
}

f32 fn_800366E8(u32 efbHeight, u32 xfbHeight) {
    u32 efb = efbHeight & 0xFFFF;
    u32 xfb = xfbHeight & 0xFFFF;
    u32 cur = xfb;
    u32 height;
    f32 scale;
    f32 prev;

    scale = (f32)cur / (f32)efb;
    height = gx_scaled_height(efb, scale);
    while (height > xfb) {
        cur--;
        scale = (f32)cur / (f32)efb;
        height = gx_scaled_height(efb, scale);
    }
    prev = scale;
    while (height < xfb) {
        cur++;
        prev = scale;
        scale = (f32)cur / (f32)efb;
        height = gx_scaled_height(efb, scale);
    }
    return prev;
}

static void fn_80005BF0(void) {
    GXAdjustForOverscan(lbl_801A6CF4, lbl_8019E150, 0, 0x10);
}

static void fn_80005C24(void) {
    GXAdjustForOverscan(lbl_801A6CF4, lbl_8019E150, 0, 0);
    ((PalRenderMode *)lbl_8019E150)->unk_6 = 0x1C0;
}

void fn_80005A1C(void) {
    switch (VIGetTvFormat()) {
    case 0:
        if (OSGetProgressiveMode() != 0) {
            lbl_801A6CF4 = (PalRenderMode *)lbl_8012B030;
        } else {
            lbl_801A6CF4 = (PalRenderMode *)lbl_8012AFB8;
        }
        fn_80005BF0();
        break;
    case 2:
        lbl_801A6CF4 = (PalRenderMode *)lbl_8012B06C;
        fn_80005BF0();
        break;
    case 1:
    case 5:
        if (OSGetEuRgb60Mode() == 1) {
            lbl_801A6CF4 = (PalRenderMode *)lbl_8012B0E4;
            fn_80005BF0();
        } else {
            lbl_801A6CF4 = (PalRenderMode *)lbl_8012B0A8;
            fn_80005C24();
        }
        break;
    default:
        OSPanic("mainmain.c", 0x19E, "init_system: invalid TV format\n");
        break;
    }
    lbl_801A6CF4 = (PalRenderMode *)lbl_8019E150;
    fn_8007423C(0, 0, lbl_801A6CF4->unk_4, lbl_801A6CF4->unk_6);
    fn_800743C4(lbl_801A6CF4->unk_4, lbl_801A6CF4->unk_8);
    GXSetDispCopyYScale(fn_800366E8(lbl_801A6CF4->unk_6, lbl_801A6CF4->unk_8));
    fn_80035110((void *)lbl_801A6D30[1], 1);
    fn_80035110((void *)lbl_801A6D30[2], 0);
    fn_80035110((void *)lbl_801A6D30[1], 0);
    VIConfigure((const struct _GXRenderModeObj *)lbl_801A6CF4);
    VIWaitForRetrace();
    VIWaitForRetrace();
    VIFlush();
    fn_80038EEC(0.0f, 0.0f, lbl_801A6CF4->unk_4, lbl_801A6CF4->unk_6, 0.0f, 1.0f);
    fn_80074188(0, 0, lbl_801A6CF4->unk_4, lbl_801A6CF4->unk_6);
    fn_80034ECC(lbl_801A6CF4->unk_19, lbl_801A6CF4->unk_1A, 1, lbl_801A6CF4->unk_32);
}
#endif

void fn_80005738(void) {
    u32 value[2];

    value[1] = lbl_801A7900[0];
    fn_800721FC(lbl_801A6E44, lbl_801A6E48, lbl_801A6E4C, lbl_801A6E50);
    fn_80072BD0(1);
    fn_800728A8(1, 4, 5, 0);
    GXSetAlphaCompare(4, 0, 0, 4, 0);
    fn_80037D40(0, 0);
    fn_80007A44();
    value[0] = value[1];
    fn_8006CDFC(&value[0]);
    fn_8006CE1C(lbl_801A6E54);
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
    /* PAL: keeps the console's EuRGB60 setting for the 50 / 60 Hz screen (lbl_801A9B54, defined in main_rel/prog.c), then forces 50 Hz mode and
     * selects the video mode again; fn_80005A1C is PAL-only retail code with no C of its own yet */
    lbl_801A9B54 = OSGetEuRgb60Mode();
    OSSetEuRgb60Mode(0);
    fn_80005A1C();
#endif
}

#ifndef __MWERKS__
extern void OSReport(const char *, ...);
extern uptr lbl_801A6CF0;
extern u32 lbl_801A66C8;
/* one object for this file and its PAL fragment regional/game_main_r2.c, whose fn_800057CC and check are the ones the PAL link keeps */
uptr fzgx_work_block;
static int fzgx_work_block_reported;

/* M-168: the PAL run faulted on a work block pointer that had been overwritten after fn_800057CC stored it; this names the first frame step
 * of main_rel's _prolog after which lbl_801A66CC differs (a source line of _prolog.c), once */
void fzgx_work_block_check(int line) {
    if (fzgx_work_block != 0 && lbl_801A66CC != fzgx_work_block && !fzgx_work_block_reported) {
        fzgx_work_block_reported = 1;
        OSReport("fzgx_work_block_check: lbl_801A66CC (at %p, lbl_801A66C8 at %p) is 0x%llx, fn_800057CC stored %p; first seen after _prolog.c line %d, frame counter %u\n",
                 (void *)&lbl_801A66CC, (void *)&lbl_801A66C8, (unsigned long long)lbl_801A66CC, (void *)fzgx_work_block, line, lbl_801A66C8);
    }
}
#endif

void fn_800057CC(void) {
    uptr t0;
    t0 = fn_800702E4(3);
    lbl_801A66CC = t0;
#ifndef __MWERKS__
    fzgx_work_block = t0;
    /* M-168: the PAL run faulted on a work block pointer that was not a pool address; one line says what this call stored and where the pool and the arena are */
    OSReport("fn_800057CC: work block %p, pool base %p, arena lo %p hi %p\n", (void *)t0, (void *)lbl_801A6CF0, OSGetArenaLo(), OSGetArenaHi());
#endif
    fn_800791A4();
}

void fn_800057F8(void) {
    void *src;
    void *dst;

    OSGetSavedRegion(&src, &dst);
    if (src == 0 || dst == 0) {
        memset(lbl_801A66B0, 0, 4);
    } else {
        memcpy(lbl_801A66B0, src, 4);
    }
}

void fn_80005858(void) {
    DVDFileInfo info;
    void *buffer;
    u32 size;

    if (DVDOpen(lbl_801A63C4, &info)) {
        size = (info.length + 0x1f) & ~0x1f;
        buffer = OSAllocFromArenaHi(size, 0x20);
        if (fn_80006354(&info, buffer, size, 0)) {
            fn_8000DD68(FZGX_MMU_HANDLE(buffer));
        }
        DVDClose(&info);
    }
}

void fn_800058D8(void) {
    if (lbl_801A66AC == 0) {
        PADInit();
        PADSetAnalogMode(3);
        fn_8006B188();
        lbl_801A66AC++;
    }
}

void fn_8000591C(void) {
    u32 total;
    DVDFileInfo file_info;
    void *module;
    u32 module_size;
    void *arena_hi;
    u32 size;
    void *(*entry)(void);

    arena_hi = OSGetArenaHi();
    module_size = ((OSGetTick() & 0x1Fu) + 1) << 5;
    DVDOpen(lbl_80095EA0, &file_info);
    size = (file_info.length + 0x1F) & ~0x1Fu;
    total = size + module_size;
    module = OSAllocFromArenaHi(total, 0x20);
    fn_80006354(&file_info, module, size, 0);
    DVDClose(&file_info);
    OSLink(module, 0);
    entry = FZGX_MODULE_ENTRY(void *(*)(void), module, FZGX_MODULE_PROLOG, ((Module *)module)->entry)();
    OSUnlink(module);
    fn_800793D4(module, total & 0xFF, 0);
    OSSetArenaHi(arena_hi);
    entry();
}

void fn_80005A08(void) {
    s32 var_r31;
    s32 var_r30_2;
    s32 var_r30;
    void *temp_r29;
    void *temp_r28;

    temp_r29 = OSGetArenaLo();
    temp_r28 = OSGetArenaHi();
    fn_80005AD0((GXTexObj *)lbl_8015B920);
    var_r30 = 0;
    do {
        fn_80005E0C();
        var_r30 += 1;
    } while (var_r30 < 0x14);
    var_r30_2 = 0;
    do {
        fn_8006FD1C();
        fn_80005B10(lbl_8015B920);
        fn_80005E0C();
        fn_80005E0C();
        fn_8006FDEC();
        fn_8006FEFC();
        var_r30_2 += 1;
    } while (var_r30_2 < 5);
    var_r31 = 0;
    do {
        fn_80005E0C();
        var_r31 += 1;
    } while (var_r31 < 0x14);
    OSSetArenaLo(temp_r29);
    OSSetArenaHi(temp_r28);
}

void fn_80005AD0(GXTexObj *arg0) {
    GXInitTexObj(arg0, lbl_801A63D0.at_0, 640, 480, 14, 0, 0, 0);
    GXInvalidateTexAll();
}

void fn_80005B10(void *arg0) {
    Mtx44 mtx;
    GXColor color = lbl_801A6E58;
    f32 cx = 320.0f;
    f32 cy = 240.0f;
    f64 l, t, r, b;

    fn_800723F8();
    fn_8007245C(0x2200);
    fn_800723F8();
    fn_80074788(0);
    fn_80074660(1);
    fn_80073678(1);
    fn_80073898(0);
    fn_80073C6C(0);
    fn_80072EDC(0, 0);
    fn_800745A4(0, 1, 4, 60, 0, 125);
    fn_800734A8(0, 0, 0, 255);
    fn_80072AB0(0, 0, 0);
    fn_80072C24(0, 15, 2, 8, 4);
    fn_80072D64(0, 0, 0, 0, 1, 0);
    fn_80072CC4(0, 7, 1, 4, 2);
    fn_80072E20(0, 0, 0, 0, 1, 0);
    fn_800747D0(4, 0, 0, 0, 0, 2, 2);
    fn_800371F8(1, color);
    fn_80074918(1, 1, 1);
    fn_800728A8(1, 4, 5, 0);
    fn_800377F8(0, 0.0f, 100.0f, 0.0f, 100.0f, lbl_801A7908);
    fn_80072864(2);
    lbl_8006D758();
    GXLoadPosMtxImm(lbl_801A6D00, 0);
    C_MTXOrtho(mtx, lbl_801A6E5C, lbl_801A6E64, lbl_801A6E5C, lbl_801A6E68, lbl_801A6E5C, lbl_801A6E6C);
    fn_800737E4(mtx, 1);
    color.r = 255;
    color.g = 255;
    color.b = 255;
    color.a = 255;
    fn_800371F8(1, color);
    color.r = 0;
    color.g = 0;
    color.b = 0;
    color.a = 0;
    fn_800371F8(2, color);
    fn_80073778(arg0, 0);
    fn_8003462C(128, 7, 4);

    l = cx - 320.0;
    r = 320.0 + cx;
    t = cy - 240.0;
    b = 240.0 + cy;

    GX_FIFO_PLAIN_F32(l);
    GX_FIFO_PLAIN_F32(t);
    GX_FIFO_PLAIN_F32(lbl_801A6E90);
    GX_FIFO_PLAIN_F32(lbl_801A6E5C);
    GX_FIFO_PLAIN_F32(lbl_801A6E5C);
    GX_FIFO_PLAIN_F32(r);
    GX_FIFO_PLAIN_F32(t);
    GX_FIFO_PLAIN_F32(lbl_801A6E90);
    GX_FIFO_PLAIN_F32(lbl_801A6E94);
    GX_FIFO_PLAIN_F32(lbl_801A6E5C);
    GX_FIFO_PLAIN_F32(r);
    GX_FIFO_PLAIN_F32(b);
    GX_FIFO_PLAIN_F32(lbl_801A6E90);
    GX_FIFO_PLAIN_F32(lbl_801A6E94);
    GX_FIFO_PLAIN_F32(lbl_801A6E94);
    GX_FIFO_PLAIN_F32(l);
    GX_FIFO_PLAIN_F32(b);
    GX_FIFO_PLAIN_F32(lbl_801A6E90);
    GX_FIFO_PLAIN_F32(lbl_801A6E5C);
    GX_FIFO_PLAIN_F32(lbl_801A6E94);
}

extern u8 lbl_801A66D0[8];

/* The cache/paired-single timing loop is a CodeWarrior asm function in the original
 * (mfibatu and ps_sub in counted loops over a small-data buffer, no compiler frame). */
#ifdef __MWERKS__
asm s32 fn_80005E0C(void) {
    nofralloc
    la r3, lbl_801A66D0(r13)
    li r0, 0x32
    addis r3, r3, 0x4000
    li r4, 0x0
    mtctr r0
L_80005E20:
    mr r0, r3
    li r5, 0xc8
L_80005E28:
    stw r5, 0x0(r3)
    subic. r5, r5, 0x1
    bne L_80005E28
    li r5, 0x76c
L_80005E38:
    add r0, r0, r0
    add r0, r0, r0
    add r0, r0, r0
    add r0, r0, r0
    add r0, r0, r0
    add r0, r0, r0
    add r0, r0, r0
    subic. r5, r5, 0x1
    bne L_80005E38
    li r5, 0x76c
L_80005E60:
    mfibatu r0, 0
    ps_sub f0, f0, f0
    mfibatu r0, 0
    ps_sub f1, f1, f1
    subic. r5, r5, 0x1
    bne- L_80005E60
    mr r0, r3
    li r5, 0xc8
L_80005E80:
    stw r5, 0x0(r3)
    subic. r5, r5, 0x1
    bne L_80005E80
    li r5, 0x76c
L_80005E90:
    add r0, r0, r0
    add r0, r0, r0
    add r0, r0, r0
    add r0, r0, r0
    add r0, r0, r0
    add r0, r0, r0
    add r0, r0, r0
    subic. r5, r5, 0x1
    bne L_80005E90
    li r5, 0x76c
L_80005EB8:
    mfibatu r0, 0
    ps_sub f0, f0, f0
    mfibatu r0, 0
    ps_sub f1, f1, f1
    subic. r5, r5, 0x1
    bne- L_80005EB8
    addi r4, r4, 0x1
    bdnz L_80005E20
    blr
}
#else
/* A timing loop: the only state it leaves is the last word (1) stored to lbl_801A66D0 through its
   uncached mirror. The result (that mirror's address) is never used by the callers. */
s32 fn_80005E0C(void) {
    *(volatile u32 *)lbl_801A66D0 = 1; /* volatile: the asm stores through the uncached mirror */
    return 0;
}
#endif

