/* PAL (GFZP01) sub-range fragment of dol/av/game_main.c: the USA source without the functions PAL compiles differently or that need a device (fn_80005738, fn_800057CC, fn_800057F8, fn_80005858, fn_800058D8, fn_8000591C, fn_80005A08, fn_80005AD0, fn_80005B10, fn_80005E0C). USA does not build this file. */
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
    lbl_801A66B4 = 0;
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

void fn_80005738(void);

void fn_800057CC(void);

void fn_800057F8(void);

void fn_80005858(void);

void fn_800058D8(void);

void fn_8000591C(void);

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

