/* PAL (GFZP01) sub-range fragment of dol/av/game_main.c: the USA source without the functions PAL compiles differently or that need a device (main, fn_80005660, fn_80005738, fn_80005A08, fn_80005AD0, fn_80005B10, fn_80005E0C). USA does not build this file. */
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
void fn_800057CC(void);
void fn_800057F8(void);
void fn_80005858(void);
void fn_800058D8(void);
void fn_8000591C(void);
void fn_80005A08(void);
void fn_80005AD0(GXTexObj *arg0);
void fn_80005B10(void *arg0);

void main(int argc, char **argv);

void fn_80005660(void);

void fn_80005738(void);

#ifndef __MWERKS__
extern void OSReport(const char *, ...);
extern uptr lbl_801A6CF0;
extern u32 lbl_801A66C8;
extern uptr fzgx_work_block; /* defined in dol/av/game_main.c, which would store it too if GCC inlined its own fn_800057CC */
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

void fn_80005A08(void);

void fn_80005AD0(GXTexObj *arg0);

void fn_80005B10(void *arg0);

extern u8 lbl_801A66D0[8];

/* The cache/paired-single timing loop is a CodeWarrior asm function in the original
 * (mfibatu and ps_sub in counted loops over a small-data buffer, no compiler frame). */
#ifdef __MWERKS__
s32 fn_80005E0C(void);
#else
/* A timing loop: the only state it leaves is the last word (1) stored to lbl_801A66D0 through its
   uncached mirror. The result (that mirror's address) is never used by the callers. */
s32 fn_80005E0C(void) {
    *(volatile u32 *)lbl_801A66D0 = 1; /* volatile: the asm stores through the uncached mirror */
    return 0;
}
#endif

