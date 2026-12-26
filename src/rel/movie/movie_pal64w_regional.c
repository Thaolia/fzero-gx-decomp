#include "types.h"
#include "rel/main_rel/task_pool.h"
#include "font.h"
#include "dolphin/gx.h"
#include "dolphin/arq.h"
#include "rel/main_rel/loadfile.h"
#include "rel/main_rel/game_mode.h"
#include "rel/movie/movie_frame.h"
/* main_rel and DOL interfaces used by the movie module */
typedef struct GXTexObj { u32 dummy[8]; } GXTexObj;
typedef struct GXColor { u8 r, g, b, a; } GXColor;
typedef struct GXColorS10 { s16 r, g, b, a; } GXColorS10;
typedef struct MoviePlayer MoviePlayer;
/* The player's first word points at lbl_12_data_D38 (MwsPlayerInterfaceTable: three reserved slots,
 * then pointer-sized function slots): the unused slots are pointers so the hooks sit where the table
 * puts them on LP64 (0x28.. instead of 0x14..). */
typedef struct MoviePlayerVtbl {
    void *pad_0[5];
    void (*stop)(MoviePlayer *);                /* 0x14 */
    void (*start)(MoviePlayer *, void *);       /* 0x18 */
    void (*close)(MoviePlayer *);               /* 0x1C */
    s32 (*getState)(MoviePlayer *);             /* 0x20 */
    void *pad_24;
    void (*setPause)(MoviePlayer *, s32);       /* 0x28 */
    void (*setVolume)(MoviePlayer *, s32);      /* 0x2C */
} MoviePlayerVtbl;
struct MoviePlayer {
    MoviePlayerVtbl *vtbl;
};
typedef struct MovieFrame {
    u32 valid;
    u8 pad_4[0x18];
    s32 rate;
    u8 pad_20[0x10];
    s32 frame;
    u8 pad_34[0x18];
    MOVIE_FRAME_TAIL
} MovieFrame;
#if !FZGX_RETAIL_LAYOUT
_Static_assert(__builtin_offsetof(MovieFrame, tail) == MOVIE_FRAME_TAIL_OFFSET, "frame pointers where mwsfdfrm.c puts them");
#endif
typedef struct MovieCommand {
    s16 type;
    s16 arg;
    s16 duration;
} MovieCommand;
typedef struct MovieInit {
    f32 rate;
    u32 unk_4;
    u32 unk_8;
    u32 unk_C;
    u8 pad_10[0x10];
} MovieInit;
typedef struct MovieConfig {
    u32 unk_0;
    u32 unk_4;
    u32 unk_8;
    u32 unk_C;
    u32 unk_10;
    u32 unk_14;
    void *unk_18;
    u32 unk_1C;
    u32 unk_20;
    u8 pad_24[0xC];
} MovieConfig;
typedef struct MovieSubtitle {
    s32 start;
    s32 length;
    s32 size;
    s32 line;
    u8 text[0x100];
} MovieSubtitle;
typedef struct MovieTask {
    char name[0x20];
    void (*init)(void);
    void (*main)(void);
    void (*disp)(void);
} MovieTask;
typedef struct MovieMenuEntry {
    u8 x;
    u8 y;
    s16 id;
    char name[0x40];
} MovieMenuEntry;
typedef struct MovieDisplay {
    s8 unk_0;
    s8 unk_1;
    s8 unk_2;
    s8 unk_3;
    s16 width;
    s16 height;
    s16 x;
    s16 y;
    f32 scaleX;
    f32 scaleY;
    s8 unk_14;
    u8 pad_15[1];
    s8 unk_16;
    s8 unk_17;
    s16 unk_18;
    u8 pad_1A[2];
    u32 unk_1C;
} MovieDisplay; /* one pad's button words: held, trigger and repeat */
typedef struct PadInput {
    u16 unk_0;
    u16 unk_2;
    u8 pad_4[4];
    u16 unk_8;
    u16 unk_A;
    u8 pad_C[4];
    u16 unk_10;
    u16 unk_12;
} PadInput;
typedef struct SystemCursor {
    u32 unk_0;
    u8 unk_4;
} SystemCursor;
typedef struct AdxHandleHolder {
    void **unk_0;
} AdxHandleHolder;
extern u32 lbl_801A6410;
extern u32 lbl_801A66B4;
#ifdef __MWERKS__
extern s16 lbl_1_bss_962;
extern s16 lbl_1_bss_964;
extern s16 lbl_1_bss_968;
extern s16 lbl_1_bss_96A;
#endif
extern SystemCursor lbl_1_bss_970;
extern char lbl_1_bss_198[][64];
extern MovieDisplay lbl_1_bss_58;
extern PadInput lbl_1_bss_9F8[];
extern PadInput lbl_1_bss_D58;
extern AdxHandleHolder lbl_1_bss_6EAD0;
extern u32 lbl_1_bss_6EAB4;
extern uptr lbl_1_bss_7167C;
extern uptr lbl_1_bss_71680;
extern uptr lbl_1_bss_71684;
extern uptr lbl_1_bss_71688;
extern uptr lbl_1_bss_7168C;
extern u32 lbl_1_bss_8B614[2];
extern char *lbl_1_data_370[];
extern void (*lbl_1_bss_194)(MovieInit *);
extern u32 (*lbl_1_bss_18C)(MovieConfig *);
extern MoviePlayer *(*lbl_1_bss_188)(MovieConfig *);
extern void (*lbl_1_bss_190)(void);
extern void (*lbl_1_bss_184)(MoviePlayer *, MovieFrame *);
extern void (*lbl_1_bss_E4)(MoviePlayer *, MovieFrame *, void *, void *);
extern void (*lbl_1_bss_180)(MoviePlayer *);
extern s32 (*lbl_1_bss_170)(MoviePlayer *);
extern FontDrawPacket lbl_1_rodata_26F8;
extern void fn_1_12B4(void);
extern void fn_1_12FC(void);
extern void fn_1_1300(void);
extern void *fn_1_45D0(u32, u32, const char *, s32);
extern void *fn_1_4630(u32, u32, const char *, s32);
extern void fn_1_46B4(u32, void *, const char *, s32);
extern void fn_1_3CF0(void *, u32);
extern void fn_1_3CC4(void);
extern void fn_1_407C(void);
extern uptr fn_1_435C(uptr);
extern void fn_1_41A8(void);
extern void fn_1_3C78(void);
extern s32 fn_1_3F8C(char *, void *, void *, u32);
extern void fn_1_4A00(s32, u8, void *);
extern int fn_1_4C10(void);
extern void fn_1_157940(void);
extern s32 fn_1_157920(void);
extern s32 fn_1_157930(void);
extern f32 fn_1_1577D0(u32, u32, f32);
extern void fn_1_157820(void);
extern void fn_1_1578C4(void);
extern void fn_1_479F0(s16);
extern void fn_1_47A60(u32);
extern void fn_1_47F74(s32);
extern void fn_1_48140(s32);
extern void fn_1_411A4(u32);
extern void fn_1_412A0(u32);
extern void fn_1_A0680(void);
extern void fn_1_A0AA4(void);
extern void fn_1_A5AA0(const char *, void *);
extern void fn_1_A5C98(void *);
extern s32 fn_1_A5DC4(void);
extern u32 fn_1_FA638(void);
extern void fn_1_FA650(void);
extern void fn_1_49410(void);
#include "font_color.h"
extern void fn_1_4955C(f32, f32);
extern void fn_1_49590(f32);
extern void fn_1_495B0(u32);
extern void fn_1_495C8(u8);
extern void fn_1_495FC(void);
extern void fn_1_4965C(u8);
extern void fn_1_496FC(f32, f32);
extern u32 fn_1_4AEC0(u32);
extern u32 fn_1_4AEE8(u32);
extern void fn_1_A1588(void *, u8);
extern void fn_1_A2A70(u32, s32);
extern u32 fn_1_13ABA8(u32);
extern void fn_1_133DBC(s32);
extern void fn_1_134AD4(void);
extern void fn_1_1380F0(const char *);
extern void fn_1_52070(u32);
extern void fn_1_52088(void);
extern void fn_1_520A0(void);
extern void fn_1_520CC(void);
extern s32 fn_1_4E724(FontDrawPacket *);
extern s32 fn_1_4E92C(FontDrawPacket *, u32, s16, s16, void *);
extern u8 fn_1_40ED4(void);
extern void ADXT_Stop(void *);
extern void ADXT_Pause(void *, s32);
extern void DCInvalidateRange(void *, u32);
extern void DCFlushRangeNoSync(void *, u32);
extern void GXInvalidateTexAll(void);
extern u32 GXGetTexBufferSize(u16, u16, u32, u8, u8);
extern void GXInitTexObj(GXTexObj *, void *, u16, u16, u32, u32, u32, u8);
extern void GXInitTexObjLOD(GXTexObj *, u32, u32, f32, f32, f32, u8, u8, u32);
extern u32 VIGetNextField(void);
extern void VIWaitForRetrace(void);
extern void OSPanic(const char *, int, const char *, ...);
extern int sprintf(char *, const char *, ...);
extern int strncmp(const char *, const char *, u32);
extern char *strchr(const char *, int);
extern char *strcpy(char *, const char *);
extern int strcmp(const char *, const char *);
extern s32 sscanf(const char *, const char *, ...);
extern void fn_80008BEC(void *, int, u32);
extern uptr fn_800068F4(void (*)(void));
extern uptr fn_80006904(void (*)(void));
extern void fn_8006CE1C(f32);
extern f32 fn_8006CD40(f32);
extern void fn_8006CD50(void);
extern void fn_80070704(s32);
extern void fn_80036058(GXTexObj *, void *);
extern void fn_80074660(u32);
extern void fn_800745A4(u32, s32, s32, u32, u32, u32);
extern void fn_80073678(u32);
extern void fn_80073C6C(s32);
extern void fn_800734A8(u32, s32, s32, s32);
extern void fn_80072C24(s32, s32, s32, s32, s32);
extern void fn_80072D64(s32, s32, s32, s32, u8, s32);
extern void fn_80072CC4(s32, s32, s32, s32, s32);
extern void fn_80072E20(s32, s32, s32, s32, u8, s32);
extern void fn_800735C8(s32, s32);
extern void fn_80073620(s32, s32);
extern void fn_80072AB0(s32, s32, s32);
extern void fn_800729B0(s32, s32, s32, s32, s32);
extern void fn_80074788(u32);
extern void fn_80073898(u32);
extern void fn_80074918(u8, s32, u8);
extern void fn_800728A8(s32, s32, s32, s32);
extern void fn_80073778(GXTexObj *, s32);
extern void fn_800724C8(void);
extern void fn_8007245C(u32);
extern void fn_8007264C(u32, s32, s32, s32, u8);
extern void fn_80072864(u32);
extern void fn_8003462C(u32, u32, u32);
extern void fn_80072808(void);
void fn_5_200(void);
void fn_5_220(void);
void fn_5_320(void);
void fn_5_37C(void);
void fn_5_4C8(void);
void fn_5_684(void);
void fn_5_6E8(void);
void fn_5_7A0(void);
void fn_5_13B0(void);
void fn_5_1404(MovieMenuEntry *menu);
void fn_5_169C(void);
void fn_5_20FC(void);
s16 fn_5_2C54(u8 *text, s8 start, s8 count);
void fn_5_2E00(void);
void fn_5_3BF8(void);
void fn_5_3C44(void);
void fn_5_3E54(s8 index);
u32 fn_5_3E74(MovieSubtitle *subtitle);
void fn_5_3F94(void);
void fn_5_3FF0(void); /* .bss: the player state block, then the module variables in first-use order */
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
/* PAL host: movie.c defines this state once; this file, movie_pal47_regional.c and the movie.c blocks that PAL has no
 * C for all read and write the same objects. */
extern MoviePlayer *sPlayer; /* 0x00 */
extern s32 sBgmId; /* 0x04 */
extern s32 sBgmWait; /* 0x08 */
extern s32 sBgmFade; /* 0x0C */
extern s8 sBgmMode; /* 0x10 */
extern s8 sBgmSync; /* 0x11 */
extern u8 sBufIndex; /* 0x12 */
extern s8 sLineCount; /* 0x13 */
extern s8 sCmdIndex; /* 0x14 */
extern s32 sTimer; /* 0x18 */
extern u8 sAdvance; /* 0x1C */
extern void (*sPrevMain)(void); /* 0x20 */
extern void (*sPrevDisp)(void); /* 0x24 */
extern uptr sHeap0; /* 0x28 */
extern uptr sHeap1; /* 0x2C */
extern uptr sHeap2; /* 0x30 */
extern uptr sHeap3; /* 0x34 */
/* fn_1_A5AA0 stores two pointers here: 16 bytes on LP64, 8 on PowerPC. */
extern void *sRelInfo[2]; /* 0x38 */
extern s8 sMode; /* 0x40 */
extern s8 sPauseReq; /* 0x41 */
extern void *sWork; /* 0x44 */
extern u8 sDeflicker; /* 0x48 */
extern s16 sWidth; /* 0x4A */
extern s16 sHeight; /* 0x4C */
extern s16 sPosX; /* 0x4E */
extern s16 sPosY; /* 0x50 */
extern f32 sScaleX; /* 0x54 */
extern f32 sScaleY; /* 0x58 */
extern s8 sKind; /* 0x5C */
extern s8 sLanguage; /* 0x5D */
extern s8 sFurigana; /* 0x5E */
extern s8 sBackground; /* 0x5F */
extern s8 sSkipMask; /* 0x60 */
extern s8 sLogo; /* 0x61 */
extern s8 sPadPort; /* 0x62 */
extern s16 sVolume; /* 0x64 */
extern s8 sSubtitles; /* 0x66 */
extern s8 sFadeMode; /* 0x67 */
extern f32 sFade; /* 0x68 */
extern f32 sFadeStep; /* 0x6C */
extern u32 sTexSizeY; /* 0x70 */
extern u32 sTexSizeUV; /* 0x74 */
extern void *sPlaneY[2]; /* 0x78 */
extern void *sPlaneUV[2]; /* 0x80 */
extern GXTexObj sTexY; /* 0x88 */
extern GXTexObj sTexUV; /* 0xA8 */
extern u32 sCaptureSize; /* 0xC8 */
extern void *sCapture; /* 0xCC */
extern MovieFrame sFrame; /* 0xD0 */
extern MovieCommand sCommands[100]; /* 0x11C */
extern char sMovieFiles[30][64]; /* 0x374 */
extern char *sSubtitleFiles[30]; /* 0xAF4 */
extern s32 sStaffRoll; /* 0xB6C */
extern ARQRequest sArq; /* 0xB70 */
extern char *sSubtitleText; /* 0xB90 */
extern u8 lbl_5_bss_B94[0x24]; /* 0xB94 */
extern s8 sRefresh50; /* PAL-only state byte, defined in movie.c */
extern u32 OSGetEuRgb60Mode(void);
extern void fn_1_4E4C8(const u8 *src, u8 *dst); /* PAL-only `\ddd` unescape copy, defined in main_rel font.c */
#else
static MoviePlayer *sPlayer = NULL; /* 0x00 */
static s32 sBgmId = 0; /* 0x04 */
static s32 sBgmWait = 0; /* 0x08 */
static s32 sBgmFade = 0; /* 0x0C */
static s8 sBgmMode = 0; /* 0x10 */
static s8 sBgmSync = 0; /* 0x11 */
static u8 sBufIndex = 0; /* 0x12 */
static s8 sLineCount = 0; /* 0x13 */
static s8 sCmdIndex = 0; /* 0x14 */
static s32 sTimer = 0; /* 0x18 */
static u8 sAdvance = 0; /* 0x1C */
static void (*sPrevMain)(void) = NULL; /* 0x20 */
static void (*sPrevDisp)(void) = NULL; /* 0x24 */
static uptr sHeap0 = 0; /* 0x28 */
static uptr sHeap1 = 0; /* 0x2C */
static uptr sHeap2 = 0; /* 0x30 */
static uptr sHeap3 = 0; /* 0x34 */
/* fn_1_A5AA0 stores two pointers here: 16 bytes on LP64, 8 on PowerPC. */
static void *sRelInfo[2]; /* 0x38 */
static s8 sMode; /* 0x40 */
static s8 sPauseReq; /* 0x41 */
static void *sWork; /* 0x44 */
static u8 sDeflicker; /* 0x48 */
static s16 sWidth; /* 0x4A */
static s16 sHeight; /* 0x4C */
static s16 sPosX; /* 0x4E */
static s16 sPosY; /* 0x50 */
static f32 sScaleX; /* 0x54 */
static f32 sScaleY; /* 0x58 */
static s8 sKind; /* 0x5C */
static s8 sLanguage; /* 0x5D */
static s8 sFurigana; /* 0x5E */
static s8 sBackground; /* 0x5F */
static s8 sSkipMask; /* 0x60 */
static s8 sLogo; /* 0x61 */
static s8 sPadPort; /* 0x62 */
static s16 sVolume; /* 0x64 */
static s8 sSubtitles; /* 0x66 */
static s8 sFadeMode; /* 0x67 */
static f32 sFade; /* 0x68 */
static f32 sFadeStep; /* 0x6C */
static u32 sTexSizeY; /* 0x70 */
static u32 sTexSizeUV; /* 0x74 */
static void *sPlaneY[2]; /* 0x78 */
static void *sPlaneUV[2]; /* 0x80 */
static GXTexObj sTexY; /* 0x88 */
static GXTexObj sTexUV; /* 0xA8 */
static u32 sCaptureSize; /* 0xC8 */
static void *sCapture; /* 0xCC */
static MovieFrame sFrame; /* 0xD0 */
static MovieCommand sCommands[100]; /* 0x11C */
static char sMovieFiles[30][64]; /* 0x374 */
static char *sSubtitleFiles[30]; /* 0xAF4 */
static s32 sStaffRoll; /* 0xB6C */
static ARQRequest sArq; /* 0xB70 */
static char *sSubtitleText; /* 0xB90 */
static u8 lbl_5_bss_B94[0x24]; /* 0xB94 */
#endif
/* .data */
u16 lbl_5_data_0[10] = { 0x2E4, 0x19A, 0x1F4, 0x1FE, 0x2DA, 0x140, 0x280, 0x3CA, 0x2D0, 0x000 };

/* PAL (GFZP01) regional fragments of rel/movie/movie.c: the whole USA translation unit, compiled as USA compiles it (the data it defines fixes the section-base
   addressing and the literal pool order), with every function outside the fragment's window (FZGX_LO..FZGX_HI, block indices) placed in .fzgxpool,
   which the link ignores. Blocks that carry a device marker are not copied: their functions are prototypes and fillers restore the literals and strings they leave in .rodata / .data. USA does not build this file. */
#ifndef FZGX_LO
#define FZGX_LO 1
#define FZGX_HI 0
#endif
#define FZGX_IN(i) ((i) >= FZGX_LO && (i) <= FZGX_HI)
#pragma section code_type ".fzgxpool"
#pragma section code_type ".text"
#undef FZGX_SC
#if !FZGX_IN(0)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void _prolog(void) {
    uptr heap;

    sHeap0 = (uptr)fn_1_45D0(lbl_801A6410, TASK_POOL_SIZE(2), "movie.c", 0xFE);
    sHeap1 = (uptr)fn_1_45D0(lbl_801A6410, TASK_POOL_SIZE(2), "movie.c", 0xFF);
    fn_1_3CF0((void *)sHeap0, 2);
    fn_1_3CF0((void *)sHeap1, 2);
    sHeap2 = (uptr)fn_1_45D0(lbl_801A6410, TASK_POOL_SIZE(2), "movie.c", 0x102);
    heap = (uptr)fn_1_45D0(lbl_801A6410, TASK_POOL_SIZE(2), "movie.c", 0x103);
    sHeap3 = heap;
    fn_1_3CF0((void *)sHeap2, 2);
    fn_1_3CF0((void *)sHeap3, 2);
    fn_1_157940();
    if (lbl_1_bss_964 != 9) {
        fn_1_479F0(8);
    }
    lbl_1_bss_970.unk_0 = 0;
    lbl_1_bss_970.unk_4 = 0;
    if (strcmp(lbl_1_bss_198[0], "TESTMODE") != 0) { lbl_1_bss_96A = 0x83; } else { lbl_1_bss_96A = 0x82; }
    lbl_1_bss_7167C = (uptr)fn_5_200;
    lbl_1_bss_71680 = (uptr)fn_5_220;
    lbl_1_bss_71684 = (uptr)fn_5_320;
#ifdef VERSION_GFZJ01
    fn_1_A5AA0("fz.movie_module.rel", sRelInfo);
#else
    fn_1_A5AA0("fzp.movie_module.rel", sRelInfo);
#endif
    if (lbl_1_bss_964 != 0xF) {
        fn_8006CE1C(0.0f);
    } else {
        fn_1_4A00(1, 0xF, (void *)sHeap1);
        lbl_1_bss_8B614[1] |= 0x20000000;
    }
    sPlayer = 0;
    sPrevMain = (void (*)(void))fn_800068F4(fn_5_3F94);
    sPrevDisp = (void (*)(void))fn_80006904(fn_5_3FF0);
    fn_1_A0680();
}
#undef FZGX_SC
#if !FZGX_IN(1)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_5_200(void) {
    if ((s32)lbl_1_bss_970.unk_0 > 0) {
        lbl_1_bss_970.unk_0 -= 1;
    }
}
#undef FZGX_SC
#if !FZGX_IN(2)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_5_220(void) {
    fn_1_435C(sHeap0);
    fn_1_407C();
    fn_1_435C(sHeap2);
    fn_1_407C();
    fn_1_3CC4();
    fn_1_435C(sHeap1);
    fn_1_407C();
    fn_1_435C(sHeap3);
    fn_1_407C();
}
#undef FZGX_SC
#if !FZGX_IN(3)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void _epilog(void) {
    fn_8006CE1C(0.0f);
    fn_1_3C78();
    fn_1_157940();
    fn_1_435C(sHeap0);
    fn_1_41A8();
    fn_1_435C(sHeap1);
    fn_1_41A8();
    fn_1_435C(sHeap2);
    fn_1_41A8();
    fn_1_435C(sHeap3);
    fn_1_41A8();
    fn_1_A0AA4();
    fn_1_47A60(8);
    fn_800068F4(sPrevMain);
    fn_80006904(sPrevDisp);
    sPrevMain = 0;
    sPrevDisp = 0;
    fn_1_A5C98(sRelInfo);
}
MovieTask lbl_5_data_40[4] = {
    { "SMD_MOVIE_TOP", fn_1_12B4, fn_1_12FC, fn_1_1300 },
    { "SMD_MOVIE_TEST", fn_5_6E8, fn_5_7A0, fn_5_13B0 },
    { "SMD_MOVIE_MPEG", fn_5_37C, fn_5_4C8, fn_5_684 },
    { "SMD_MOVIE_BOTTOM", fn_1_12B4, fn_1_12FC, fn_1_1300 },
};
MovieMenuEntry lbl_5_data_F0[63] = {
    {2, 0, 3, "\x81" "E\x83v\x83\x8D\x83\x8D\x81[\x83O"},
    {2, 1, 4, "\x81" "E\x83V\x83i\x83\x8A\x83I\x81@\x82PA"},
    {2, 2, 5, "\x81" "E\x83V\x83i\x83\x8A\x83I\x81@\x82PB"},
    {2, 3, 6, "\x81" "E\x83V\x83i\x83\x8A\x83I\x81@\x82QA"},
    {2, 4, 7, "\x81" "E\x83V\x83i\x83\x8A\x83I\x81@\x82QB"},
    {2, 5, 8, "\x81" "E\x83V\x83i\x83\x8A\x83I\x81@\x82RA"},
    {2, 6, 9, "\x81" "E\x83V\x83i\x83\x8A\x83I\x81@\x82RB"},
    {2, 7, 10, "\x81" "E\x83V\x83i\x83\x8A\x83I\x81@\x82SA"},
    {2, 8, 11, "\x81" "E\x83V\x83i\x83\x8A\x83I\x81@\x82SB"},
    {2, 9, 12, "\x81" "E\x83V\x83i\x83\x8A\x83I\x81@\x82TA"},
    {2, 10, 13, "\x81" "E\x83V\x83i\x83\x8A\x83I\x81@\x82TB"},
    {2, 11, 14, "\x81" "E\x83V\x83i\x83\x8A\x83I\x81@\x82UA"},
    {2, 12, 15, "\x81" "E\x83V\x83i\x83\x8A\x83I\x81@\x82UB"},
    {2, 13, 16, "\x81" "E\x83V\x83i\x83\x8A\x83I\x81@\x82VA"},
    {2, 14, 17, "\x81" "E\x83V\x83i\x83\x8A\x83I\x81@\x82VB"},
    {2, 15, 18, "\x81" "E\x83V\x83i\x83\x8A\x83I\x81@\x82WA"},
    {2, 16, 19, "\x81" "E\x83V\x83i\x83\x8A\x83I\x81@\x82WB"},
    {2, 17, 20, "\x81" "E\x83V\x83i\x83\x8A\x83I\x81@\x82XA"},
    {2, 18, 21, "\x81" "E\x83V\x83i\x83\x8A\x83I\x81@\x82XB"},
    {2, 19, 30, "\x81" "E\x83G\x83\x93\x83" "f\x83" "B\x83\x93\x83O"},
    {2, 20, 31, "\x81" "E\x83L\x83\x83\x83v\x83`\x83\x83\x81[\x83" "e\x83X\x83g"},
    {14, 0, 40, "\x81" "EE)\x83" "f\x83X\x83{\x81[\x83\x93"},
    {14, 1, 41, "\x81" "EE)\x83}\x83" "C\x83" "e\x83" "B\x81[\x83K\x83[\x83\x8B"},
    {14, 2, 42, "\x81" "EE)\x83W\x83\x87\x83" "f\x83" "B\x81[\x83T\x83}\x81["},
    {14, 3, 43, "\x81" "EE)\x83h\x83N\x83^\x81[\x83X\x83`\x83\x85\x83\x8F\x81[\x83g"},
    {14, 4, 44, "\x81" "EE)\x83o\x83o"},
    {14, 5, 45, "\x81" "EE)\x83T\x83\x80\x83\x89\x83" "C\x83S\x83\x8D\x81["},
    {14, 6, 46, "\x81" "EE)\x83s\x83R"},
    {14, 7, 47, "\x81" "EE)\x83L\x83\x83\x83v\x83" "e\x83\x93\x83t\x83@\x83\x8B\x83R\x83\x93"},
    {14, 8, 48, "\x81" "EE)\x83I\x83N\x83g\x83}\x83\x93"},
    {14, 9, 49, "\x81" "EE)Mr.EAD"},
    {14, 10, 50, "\x81" "EE)\x83W\x83" "F\x81[\x83\x80\x83X\x83}\x83N\x83\x89\x83" "E\x83h"},
    {14, 11, 51, "\x81" "EE)\x83r\x83\x8A\x81["},
    {14, 12, 52, "\x81" "EE)\x83P\x83" "C\x83g\x83" "A\x83\x8C\x83\x93"},
    {14, 13, 53, "\x81" "EE)\x83]\x81[\x83_"},
    {14, 14, 54, "\x81" "EE)\x83W\x83\x83\x83" "b\x83N\x83\x8C\x83r\x83\x93"},
    {14, 15, 55, "\x81" "EE)\x83o\x83" "C\x83I\x83\x8C\x83" "b\x83N\x83X"},
    {14, 16, 56, "\x81" "EE)\x83U\x81" "E\x83X\x83J\x83\x8B"},
    {14, 17, 57, "\x81" "EE)\x83" "A\x83\x93\x83g\x83j\x83I\x83K\x83X\x83^\x81["},
    {14, 18, 58, "\x81" "EE)\x83r\x81[\x83X\x83g\x83}\x83\x93"},
    {14, 19, 59, "\x81" "EE)\x83\x8C\x83I\x83\x93"},
    {14, 20, 60, "\x81" "EE)\x83X\x81[\x83p\x81[\x83" "A\x83\x8D\x81["},
    {30, 0, 61, "\x81" "EE)\x83~\x83Z\x83X\x83" "A\x83\x8D\x81["},
    {30, 1, 62, "\x81" "EE)\x83S\x83}\x81[\x81\x95\x83V\x83I\x81["},
    {30, 2, 63, "\x81" "EE)\x83V\x83\x8B\x83o\x81[\x83j\x81[\x83\x8B\x83Z\x83\x93"},
    {30, 3, 64, "\x81" "EE)\x83}\x83" "C\x83P\x83\x8B\x83`\x83" "F\x81[\x83\x93"},
    {30, 4, 65, "\x81" "EE)\x83u\x83\x89\x83" "b\x83h\x83t\x83@\x83\x8B\x83R\x83\x93"},
    {30, 5, 66, "\x81" "EE)\x83W\x83\x87\x83\x93\x83^\x83i\x83J"},
    {30, 6, 67, "\x81" "EE)\x83h\x83\x89\x83N"},
    {30, 7, 68, "\x81" "EE)\x83\x8D\x83W\x83\x83\x81[\x83o\x83X\x83^\x81["},
    {30, 8, 69, "\x81" "EE)\x83h\x83N\x83^\x81[\x83N\x83\x89\x83" "b\x83V\x83\x85"},
    {30, 9, 70, "\x81" "EE)\x83u\x83\x89\x83" "b\x83N\x83V\x83\x83\x83h\x81["},
    {30, 10, 71, "\x81" "EE)\x83h\x83\x93\x83W\x81[\x83j\x81["},
    {30, 11, 72, "\x81" "EE)\x83" "f\x83W\x83{\x81[\x83" "C"},
    {30, 12, 73, "\x81" "EE)\x83_\x83" "C\x83T\x83\x93\x83Q\x83\x93"},
    {30, 13, 74, "\x81" "EE)\x83X\x83y\x81[\x83h"},
    {30, 14, 75, "\x81" "EE)\x83_\x83" "C\x83S\x83\x8D\x81["},
    {30, 15, 76, "\x81" "EE)\x83v\x83\x8A\x83\x93\x83V\x83" "A\x83\x89\x83\x82\x81[\x83h"},
    {30, 16, 77, "\x81" "EE)\x83\x8A\x83\x8A\x81[\x83t\x83\x89\x83" "C\x83\x84\x81["},
    {30, 17, 78, "\x81" "EE)PJ"},
    {30, 18, 79, "\x81" "EE)QQQ"},
    {30, 19, 80, "\x81" "EE)\x83t\x83" "F\x83j\x83" "b\x83N\x83X"},
    {0, 0, -1, ""},
};
#undef FZGX_SC
#if !FZGX_IN(4)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_5_320(void) {
    MovieTask *task;

    task = lbl_5_data_40;
    task += lbl_1_bss_962 - 129;
    lbl_1_bss_71688 = (uptr)task->main;
    lbl_1_bss_7168C = (uptr)task->disp;
    task->init();
}
#undef FZGX_SC
#if !FZGX_IN(5)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_5_37C(void) {

    sMode = 0;
    sPauseReq = 0;
    sWork = 0;
    sDeflicker = 1;
    sWidth = lbl_1_bss_58.width;
    sHeight = lbl_1_bss_58.height;
    sPosX = lbl_1_bss_58.x;
    sPosY = lbl_1_bss_58.y;
    sScaleX = lbl_1_bss_58.scaleX;
    sScaleY = lbl_1_bss_58.scaleY;
    sKind = lbl_1_bss_58.unk_3;
    sLanguage = lbl_1_bss_58.unk_0;
    sFurigana = lbl_1_bss_58.unk_1;
    sBackground = lbl_1_bss_58.unk_2;
    sSkipMask = lbl_1_bss_58.unk_14;
    sLogo = lbl_1_bss_58.unk_16;
    sPadPort = lbl_1_bss_58.unk_17;
    sVolume = lbl_1_bss_58.unk_18;
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
    sRefresh50 = OSGetEuRgb60Mode() != 1; /* PAL retail 0x428-0x444: the 50 Hz flag the menu line shows */
#endif
    if (sBackground) {
        fn_1_47F74(0x9a);
        fn_1_47F74(0x9b);
        fn_1_47F74(0x93);
        fn_1_411A4(1);
    }
    if (sLogo) {
        fn_1_47F74(1);
    }
    sSubtitles = sLanguage == 0 ? (s8)fn_1_FA638() : 1;
    lbl_1_bss_58.unk_1C = 0;
    if (sKind == 2) {
        lbl_1_bss_970.unk_0 = 1;
    }
    fn_5_169C();
}
#undef FZGX_SC
#if !FZGX_IN(6)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
__declspec(section ".fzgxpool")
static inline u16 padWord(u16 *field, s32 port) {
    port *= sizeof(PadInput) / sizeof(u16);
    field += port;
    return *field;
}
FZGX_SC
void fn_5_4C8(void) {
    u32 flags;
    s32 a;
    s32 b;
    s32 y;
    s32 x;

    if (sMode == 1 || sMode == 0) {
        flags = 0;
        if (sFadeMode == 1) {
            x = 0;
            y = 0;
            b = 0;
            a = 0;
        } else if (!(sPadPort < 0 || sPadPort >= 4)) {
            u16 buttons = padWord(&lbl_1_bss_9F8->unk_8, sPadPort);
            a = (buttons >> 8) & 1;
            b = (buttons >> 9) & 1;
            x = (buttons >> 4) & 1;
            y = (buttons >> 12) & 1;
        } else {
            u16 buttons = lbl_1_bss_9F8[0].unk_8;
            a = (buttons >> 8) & 1;
            b = (buttons >> 9) & 1;
            x = (buttons >> 4) & 1;
            y = (buttons >> 12) & 1;
        }
        if ((sSkipMask & 1) && a != 0) {
            flags |= 1;
        } else if ((sSkipMask & 2) && b != 0) {
            flags |= 2;
        } else if ((sSkipMask & 4) && y != 0) {
            flags |= 4;
        }
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
        if (sLanguage != 0) {
            x = 0; /* PAL retail fn_5_4E4: X toggles the subtitles only while the movie language is 0 */
        }
#endif
        if (x != 0) {
            sSubtitles = !sSubtitles;
            fn_1_FA650();
        }
        if (flags != 0) {
            fn_5_3C44();
            lbl_1_bss_58.unk_1C = flags;
        }
    } else if (sMode == -1) {
        if (lbl_1_bss_964 == 15) {
            sMode = 2;
            fn_1_4A00(0, 15, (void *)sHeap1);
        } else {
            fn_5_3C44();
        }
    } else if (sMode == 2) {
        if (fn_1_4C10() == 0) {
            fn_5_3C44();
        }
    } else if (sMode != 0) {
        lbl_1_bss_968 = lbl_1_bss_964;
    }
}
#undef FZGX_SC
#if !FZGX_IN(7)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_5_684(void) {
    if (sBackground != 0) {
        fn_1_48140(154);
        fn_1_48140(155);
        fn_1_48140(147);
        fn_1_412A0(1);
    }
    if (sLogo != 0) {
        fn_1_48140(1);
    }
}
#undef FZGX_SC
#if !FZGX_IN(8)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_5_6E8(void) {
    f32 one;

    one = 1.0f;
    sMode = -2;
    sPauseReq = 0;
    sWork = 0;
    sLanguage = lbl_801A66B4;
    sFurigana = 1;
    sPosX = 0;
    sPosY = 0;
    sScaleX = one;
    sScaleY = one;
    sDeflicker = 1;
    sBackground = 0;
    sVolume = -1;
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
    sRefresh50 = OSGetEuRgb60Mode() != 1; /* PAL fn_5_710 0x770-0x794 stores this where USA sets sSubtitles = 1 */
#else
    sSubtitles = 1;
#endif
    lbl_1_bss_970.unk_4 = 0;
    fn_1_47F74(154);
    fn_1_47F74(155);
    fn_1_47F74(147);
    fn_1_411A4(1);
    fn_8006CE1C(0.0f);
}
#undef FZGX_SC
#if !FZGX_IN(9)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
#define CUR_ID (lbl_5_data_F0[lbl_1_bss_970.unk_4].id)
FZGX_SC
void fn_5_7A0(void) {
    s32 delta;
    s8 v;
    MoviePlayer *player;

    if (sMode == 1) {
        if (sPauseReq != 0) {
            sPauseReq = 0;
            player = sPlayer;
#ifndef __MWERKS__
            if (player != 0)  /* host only: no player after a failed create */
#endif
            player->vtbl->setPause(player, 0);
        }
    } else if (sMode == -1) {
        fn_5_3C44();
    } else if (fn_1_157920() == 0 && sMode == -2) {
        delta = 0;
        if (__rlwinm(lbl_1_bss_D58.unk_8, 28, 31, 31)) {
            sLanguage++;
            v = sLanguage;
            sLanguage = (v > 5) ? -1 : v;
        }
        fn_5_1404(lbl_5_data_F0);
        if (__rlwinm(lbl_1_bss_D58.unk_10, 29, 31, 31) || __rlwinm(lbl_1_bss_D58.unk_12, 29, 31, 31)) {
            delta = -1;
        } else if (__rlwinm(lbl_1_bss_D58.unk_10, 30, 31, 31) || __rlwinm(lbl_1_bss_D58.unk_12, 30, 31, 31)) {
            delta = 1;
        }
        if (!__rlwinm(lbl_1_bss_D58.unk_2, 23, 31, 31)) {
            if (__rlwinm(lbl_1_bss_D58.unk_10, 31, 31, 31) || __rlwinm(lbl_1_bss_D58.unk_12, 31, 31, 31)) {
                delta += 21;
            } else if (__rlwinm(lbl_1_bss_D58.unk_10, 0, 31, 31) || __rlwinm(lbl_1_bss_D58.unk_12, 0, 31, 31)) {
                delta -= 21;
            }
        }
        if (delta != 0) {
            lbl_1_bss_970.unk_4 = (lbl_1_bss_970.unk_4 + (u32)delta + 62) % 62;
        }
    }

    if (sMode != -2 && __rlwinm(lbl_1_bss_D58.unk_8, 23, 31, 31)) {
        fn_1_157940();
        ADXT_Stop(*lbl_1_bss_6EAD0.unk_0);
        fn_5_3C44();
    }

    if (__rlwinm(lbl_1_bss_D58.unk_8, 22, 31, 31)) {
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
        sRefresh50 = !sRefresh50; /* PAL fn_5_7E4 0x9E0: the X button flips the 50 Hz flag, no deflicker call */
#else
        sDeflicker = 1 - sDeflicker;
        fn_80070704(sDeflicker);
#endif
    }
    if (__rlwinm(lbl_1_bss_D58.unk_8, 21, 31, 31)) {
        sFurigana = 1 - sFurigana;
    }
    if (__rlwinm(lbl_1_bss_D58.unk_A, 24, 31, 31)) {
        sBackground = 1 - sBackground;
    }

    if (__rlwinm(lbl_1_bss_D58.unk_2, 24, 31, 31)) {
        if (__rlwinm(lbl_1_bss_D58.unk_10, 29, 31, 31) || __rlwinm(lbl_1_bss_D58.unk_12, 29, 31, 31)) {
            sScaleX += 0.1f;
            sScaleY += 0.1f;
        } else if (__rlwinm(lbl_1_bss_D58.unk_10, 30, 31, 31) || __rlwinm(lbl_1_bss_D58.unk_12, 30, 31, 31)) {
            sScaleX -= 0.1f;
            sScaleY -= 0.1f;
        }
    }

    if (__rlwinm(lbl_1_bss_D58.unk_2, 23, 31, 31)) {
        if (__rlwinm(lbl_1_bss_D58.unk_10, 29, 31, 31) || __rlwinm(lbl_1_bss_D58.unk_12, 29, 31, 31)) {
            sPosY -= 8.0f;
        } else if (__rlwinm(lbl_1_bss_D58.unk_10, 30, 31, 31) || __rlwinm(lbl_1_bss_D58.unk_12, 30, 31, 31)) {
            sPosY += 8.0f;
        }
        if (__rlwinm(lbl_1_bss_D58.unk_10, 31, 31, 31) || __rlwinm(lbl_1_bss_D58.unk_12, 31, 31, 31)) {
            sPosX += 8.0f;
        } else if (__rlwinm(lbl_1_bss_D58.unk_10, 0, 31, 31) || __rlwinm(lbl_1_bss_D58.unk_12, 0, 31, 31)) {
            sPosX -= 8.0f;
        }
    }

    if (__rlwinm(lbl_1_bss_D58.unk_8, 24, 31, 31)) {
        if (sMode != -2) {
            fn_5_3C44();
        }
        switch (CUR_ID) {
        case 3: strcpy(lbl_1_bss_198[0], "movie/story00"); goto single; /* fzgx-allow: S1 cases 3-21 share the single-movie tail */
        case 4: strcpy(lbl_1_bss_198[0], "movie/story01A"); goto single; /* fzgx-allow: S1 cases 3-21 share the single-movie tail */
        case 5: strcpy(lbl_1_bss_198[0], "movie/story01B"); goto single; /* fzgx-allow: S1 cases 3-21 share the single-movie tail */
        case 6: strcpy(lbl_1_bss_198[0], "movie/story02A"); goto single; /* fzgx-allow: S1 cases 3-21 share the single-movie tail */
        case 7: strcpy(lbl_1_bss_198[0], "movie/story02B"); goto single; /* fzgx-allow: S1 cases 3-21 share the single-movie tail */
        case 8: strcpy(lbl_1_bss_198[0], "movie/story03A"); goto single; /* fzgx-allow: S1 cases 3-21 share the single-movie tail */
        case 9: strcpy(lbl_1_bss_198[0], "movie/story03B"); goto single; /* fzgx-allow: S1 cases 3-21 share the single-movie tail */
        case 10: strcpy(lbl_1_bss_198[0], "movie/story04A"); goto single; /* fzgx-allow: S1 cases 3-21 share the single-movie tail */
        case 11: strcpy(lbl_1_bss_198[0], "movie/story04B"); goto single; /* fzgx-allow: S1 cases 3-21 share the single-movie tail */
        case 12: strcpy(lbl_1_bss_198[0], "movie/story05A"); goto single; /* fzgx-allow: S1 cases 3-21 share the single-movie tail */
        case 13: strcpy(lbl_1_bss_198[0], "movie/story05B"); goto single; /* fzgx-allow: S1 cases 3-21 share the single-movie tail */
        case 14: strcpy(lbl_1_bss_198[0], "movie/story06A"); goto single; /* fzgx-allow: S1 cases 3-21 share the single-movie tail */
        case 15: strcpy(lbl_1_bss_198[0], "movie/story06B"); goto single; /* fzgx-allow: S1 cases 3-21 share the single-movie tail */
        case 16: strcpy(lbl_1_bss_198[0], "movie/story07A"); goto single; /* fzgx-allow: S1 cases 3-21 share the single-movie tail */
        case 17: strcpy(lbl_1_bss_198[0], "movie/story07B"); goto single; /* fzgx-allow: S1 cases 3-21 share the single-movie tail */
        case 18: strcpy(lbl_1_bss_198[0], "movie/story08A"); goto single; /* fzgx-allow: S1 cases 3-21 share the single-movie tail */
        case 19: strcpy(lbl_1_bss_198[0], "movie/story08B"); goto single; /* fzgx-allow: S1 cases 3-21 share the single-movie tail */
        case 20: strcpy(lbl_1_bss_198[0], "movie/story09A"); goto single; /* fzgx-allow: S1 cases 3-21 share the single-movie tail */
        case 21:
            strcpy(lbl_1_bss_198[0], "movie/story09B");
        single:
            strcpy(lbl_1_bss_198[1], "end");
            sKind = 0;
            sVolume = -1;
            sScaleX = 1.0f;
            sScaleY = 1.0f;
            sWidth = 0x280;
            sHeight = 0x150;
            sPosX = 0;
            sPosY = 0;
            sDeflicker = 1;
            break;
        case 30:
            strcpy(lbl_1_bss_198[0], "MAXON");
            strcpy(lbl_1_bss_198[1], "BGMED");
            strcpy(lbl_1_bss_198[2], "movie/story09B");
            strcpy(lbl_1_bss_198[3], "STRL");
            strcpy(lbl_1_bss_198[4], "MAXOFF");
            strcpy(lbl_1_bss_198[5], "WAIT_0100");
            strcpy(lbl_1_bss_198[6], "CUT0010");
            strcpy(lbl_1_bss_198[7], "movie/story01B");
            strcpy(lbl_1_bss_198[8], "CUT0140");
            strcpy(lbl_1_bss_198[9], "movie/story02B");
            strcpy(lbl_1_bss_198[10], "CUT0010");
            strcpy(lbl_1_bss_198[11], "movie/story03B");
            strcpy(lbl_1_bss_198[12], "CUT0065");
            strcpy(lbl_1_bss_198[13], "movie/story04B");
            strcpy(lbl_1_bss_198[14], "CUT0070");
            strcpy(lbl_1_bss_198[15], "movie/story05B");
            strcpy(lbl_1_bss_198[16], "CUT0080");
            strcpy(lbl_1_bss_198[17], "movie/story06B");
            strcpy(lbl_1_bss_198[18], "CUT1190");
            strcpy(lbl_1_bss_198[19], "movie/story07B");
            strcpy(lbl_1_bss_198[20], "CUT0000");
            strcpy(lbl_1_bss_198[21], "movie/story08B");
            strcpy(lbl_1_bss_198[22], "BGMOU_0500_0500");
            strcpy(lbl_1_bss_198[23], "WAIT_1200");
            strcpy(lbl_1_bss_198[24], "end");
            sKind = 2;
            lbl_1_bss_970.unk_0 = 1;
            sWidth = 0x280;
            lbl_1_bss_58.width = 0x280;
            sHeight = 0x150;
            lbl_1_bss_58.height = 0x150;
            sScaleX = 0.5f;
            lbl_1_bss_58.scaleX = 0.5f;
            sScaleY = 0.5f;
            lbl_1_bss_58.scaleY = 0.5f;
            sPosX = 0x88;
            lbl_1_bss_58.x = 0x88;
            sPosY = 0;
            lbl_1_bss_58.y = 0;
            sLanguage = -1;
            sFurigana = 0;
            sDeflicker = 1;
            sVolume = 0;
            break;
        case 31:
            strcpy(lbl_1_bss_198[0], "STRL");
            strcpy(lbl_1_bss_198[1], "CAP01_0900");
            strcpy(lbl_1_bss_198[2], "CAP02_0900");
            strcpy(lbl_1_bss_198[3], "CAP03_0900");
            strcpy(lbl_1_bss_198[4], "CAP04_0900");
            strcpy(lbl_1_bss_198[5], "CAP05_0900");
            strcpy(lbl_1_bss_198[6], "CAP06_0900");
            strcpy(lbl_1_bss_198[7], "end");
            sWidth = 0x140;
            sHeight = 0xF0;
            if (sBackground != 0) {
                sPosX = 0;
            } else {
                sPosX = 0x88;
            }
            sVolume = -1;
            sScaleX = 1.0f;
            sScaleY = 1.0f;
            sKind = 1;
            sPosY = 0;
            sDeflicker = 1;
            break;
        case 40: case 41: case 42: case 43: case 44: case 45: case 46: case 47:
        case 48: case 49: case 50: case 51: case 52: case 53: case 54: case 55:
        case 56: case 57: case 58: case 59: case 60: case 61: case 62: case 63:
        case 64: case 65: case 66: case 67: case 68: case 69: case 70: case 71:
        case 72: case 73: case 74: case 75: case 76: case 77: case 78: case 79:
        case 80:
            strcpy(lbl_1_bss_198[0], "STRL");
            strcpy(lbl_1_bss_198[1], "WAIT_0200");
            sprintf(lbl_1_bss_198[2], "BMP%02d_0300", CUR_ID - 40);
            strcpy(lbl_1_bss_198[3], "BGMINM0120_0240");
            sprintf(lbl_1_bss_198[4], "movie/ending/%s", lbl_1_data_370[CUR_ID - 40]);
            strcpy(lbl_1_bss_198[5], "WAIT_0200");
            strcpy(lbl_1_bss_198[6], "CAP01_0900");
            strcpy(lbl_1_bss_198[7], "WAIT_0200");
            strcpy(lbl_1_bss_198[8], "CAP02_0900");
            strcpy(lbl_1_bss_198[9], "WAIT_0200");
            strcpy(lbl_1_bss_198[10], "CAP03_0900");
            strcpy(lbl_1_bss_198[11], "WAIT_0200");
            strcpy(lbl_1_bss_198[12], "CAP04_0900");
            strcpy(lbl_1_bss_198[13], "WAIT_0200");
            strcpy(lbl_1_bss_198[14], "CAP05_0900");
            strcpy(lbl_1_bss_198[15], "WAIT_0200");
            strcpy(lbl_1_bss_198[16], "CAP06_0900");
            strcpy(lbl_1_bss_198[17], "STRLWAIT");
            strcpy(lbl_1_bss_198[18], "BGMOU_0200_0500");
            strcpy(lbl_1_bss_198[19], "WAIT_0600");
            strcpy(lbl_1_bss_198[20], "end");
            sWidth = 0x140;
            sHeight = 0xF0;
            if (sBackground != 0) {
                sPosX = 0;
            } else {
                sPosX = 0x88;
            }
            sVolume = -1;
            sScaleX = 1.0f;
            sScaleY = 1.0f;
            sKind = 1;
            sPosY = 0;
            sDeflicker = 1;
            break;
        }
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
        sSubtitles = sLanguage == 0 ? (s8)fn_1_FA638() : 1; /* PAL fn_5_7E4 inserts the subtitle default of fn_5_37C here */
#endif
        fn_5_169C();
    }

    if (__rlwinm(lbl_1_bss_D58.unk_8, 20, 31, 31) && !__rlwinm(lbl_1_bss_D58.unk_2, 23, 31, 31)) {
        lbl_1_bss_968 = 10;
    }
}
#undef FZGX_SC
#if !FZGX_IN(10)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_5_13B0(void) {
    if (sMode != -2) {
        fn_5_3C44();
    }
    fn_1_48140(154);
    fn_1_48140(155);
    fn_1_48140(147);
    fn_1_412A0(1);
}
#undef FZGX_SC
#if !FZGX_IN(11)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
#ifdef VERSION_GFZJ01 /* fn_5_1404: the USA block (no device in it) */
FZGX_SC
void fn_5_1404(MovieMenuEntry *menu) {
    MovieMenuEntry *entry;
    s32 i;
    f32 x;
    f32 y;

    fn_1_49410();
    fn_1_4955C(0.5f, 0.5f);
    {
        GXColor color = {0x80, 0xFF, 0x80, 0xFF};
        fn_1_49514(FONT_COLOR_BYTES_AT(&color));
    }
    for (entry = menu, i = 0; entry->id != -1; entry++, i++) {
        x = entry->x * 12 + 50;
        y = entry->y * 12 + 50;
        fn_1_496FC(x, y);
        fn_1_4AE0C("%s", entry->name);
        if (i == lbl_1_bss_970.unk_4) {
            fn_1_496FC(x - 12.0f - 4.0f, y);
            {
                GXColor color = {0xFF, 0x00, 0x00, 0xFF};
                fn_1_49514(FONT_COLOR_BYTES_AT(&color));
            }
            fn_1_4A0D8("\x81\x84");
            {
                GXColor color = {0x80, 0xFF, 0x80, 0xFF};
                fn_1_49514(FONT_COLOR_BYTES_AT(&color));
            }
        }
    }
    {
        GXColor color = {0xFF, 0xFF, 0x80, 0xFF};
        fn_1_49514(FONT_COLOR_BYTES_AT(&color));
    }
    fn_1_496FC(80.0f, 360.0f);
    fn_1_4955C(0.6f, 0.6f);
    fn_1_4965C(2);
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
    /* PAL shows the refresh rate here instead of the deflicker switch (retail reads the byte at bss 0x66, strings at data 0x1570 / 0x1578) */
    fn_1_4AE0C("\x83\x8C\x81[\x83g\x81@\x81@\x81@ : %-5s   ( CHANGE:X )\n", sRefresh50 ? "50.00" : "59.94");
#else
    fn_1_4AE0C("\x83" "f\x83t\x83\x8A\x83" "b\x83J\x81[ : %-3s     ( CHANGE:X )\n", sDeflicker ? "ON" : "OFF");
#endif
    fn_1_4AE0C("\x83X\x83P\x81[\x83\x8B   : %3.1f     ( CHANGE:L\x83g\x83\x8A\x83K\x81[+\x83p\x83" "b\x83hUD )\n", sScaleX);
    fn_1_4AE0C("\x83|\x83W\x83V\x83\x87\x83\x93  : %3d,%3d ( CHANGE:R\x83g\x83\x8A\x83K\x81[+\x83p\x83" "b\x83h )\n", sPosX, sPosY);
    fn_1_4AE0C("\x82\xB0\x82\xF1\x82\xB2    : %8s( CHANGE:Z )\n",
               sLanguage == 5 ? "JAPANESE" :
               sLanguage == 0 ? "ENGLISH " :
               sLanguage == 1 ? "GERMAN  " :
               sLanguage == 2 ? "FRENCH  " :
               sLanguage == 3 ? "SPANISH " :
               sLanguage == 4 ? "ITALIAN " : "");
    fn_1_4AE0C("\x82\xD3\x82\xE8\x82\xAA\x82\xC8   : %-3s     ( CHANGE:Y )\n", sFurigana ? "ON" : "OFF");
    fn_1_4AE0C("\x94w\x8Ci     : %-3s     ( CHANGE:L )\n", sBackground ? "ON" : "OFF");
}
#define MOVIE_LINE(usa, pal) usa   /* the PAL arm below defines it; the Japanese arm keeps the USA line numbers */
#else
__declspec(section ".fzgxpool") static void fzgx_fill_B_fn_5_1404_0(void) {
    volatile f32 s; volatile f64 d; const char *volatile p;  /* fzgx-allow: S2 filler sinks */
    p = "%s";
    p = "\201\204";
    p = "\203f\203t\203\212\203b\203J\201[ : %-3s     ( CHANGE:X )\n";
    p = "ON";
    p = "OFF";
    p = "\203X\203P\201[\203\213   : %3.1f     ( CHANGE:L\203g\203\212\203K\201[+\203p\203b\203hUD )\n";
    p = "\203|\203W\203V\203\207\203\223  : %3d,%3d ( CHANGE:R\203g\203\212\203K\201[+\203p\203b\203h )\n";
    p = "JAPANESE";
    p = "ENGLISH ";
    p = "GERMAN  ";
    p = "FRENCH  ";
    p = "SPANISH ";
    p = "ITALIAN ";
    p = "";
    p = "\202\260\202\361\202\262    : %8s( CHANGE:Z )\n";
    p = "\202\323\202\350\202\252\202\310   : %-3s     ( CHANGE:Y )\n";
    p = "\224w\214i     : %-3s     ( CHANGE:L )\n";
    s = -2.3464327e-38f;
    s = -1.7014636e+38f;
}
static const u32 fzgx_fillt_B_fn_5_1404_1[1] = {0x80FF80FF};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_5_1404_1(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_5_1404_1; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_5_1404_2[1] = {0xFFFF80FF};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_5_1404_2(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_5_1404_2; }  /* fzgx-allow: S2 filler keep */
__declspec(section ".fzgxpool") static void fzgx_fill_B_fn_5_1404_3(void) {
    volatile f32 s; volatile f64 d; const char *volatile p;  /* fzgx-allow: S2 filler sinks */
    s = 12.0f;
    s = 4.0f;
    s = 80.0f;
    s = 360.0f;
    s = 0.6f;
}
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
/* the source line that the heap-tag and OSPanic calls of fn_5_169C carry (PAL fn_5_1700 li 1103, 1104, 1118, 1146, 1257, 1258): a diagnostic only */
#define MOVIE_LINE(usa, pal) pal
#else
#define MOVIE_LINE(usa, pal) usa
#endif
#endif
#undef FZGX_SC
#if !FZGX_IN(12)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_5_169C(void) {
    MovieCommand *command;
    s16 pending;
    s8 i;
    u32 size;
    LoadFile result;
    MovieConfig config;
    MovieInit init;
    char path[32];

    pending = 0;
    GXInvalidateTexAll();
    sFadeMode = 0;
    sFade = 1.0f;
    sFadeStep = 0.0f;
    sTexSizeY = (GXGetTexBufferSize(sWidth, sHeight, 1, 0, 0) + 31) & ~31;
    sTexSizeUV = (GXGetTexBufferSize(sWidth / 2, sHeight / 2, 3, 0, 0) + 31) & ~31;
    for (i = 0; i < 2; i++) {
        sPlaneY[i] = fn_1_45D0(lbl_801A6410, sTexSizeY, "movie.c", MOVIE_LINE(0x432, 0x44F));
        sPlaneUV[i] = fn_1_45D0(lbl_801A6410, sTexSizeUV, "movie.c", MOVIE_LINE(0x433, 0x450));
        DCInvalidateRange(sPlaneY[i], sTexSizeY);
        DCInvalidateRange(sPlaneUV[i], sTexSizeUV);
        fn_80008BEC(sPlaneY[i], 0, sTexSizeY);
        fn_80008BEC(sPlaneUV[i], 0x80, sTexSizeUV);
    }
    GXInitTexObj(&sTexY, sPlaneY[0], sWidth, sHeight, 1, 0, 0, 0);
    GXInitTexObj(&sTexUV, sPlaneUV[0], sWidth / 2, sHeight / 2, 3, 0, 0, 0);
    GXInitTexObjLOD(&sTexY, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    GXInitTexObjLOD(&sTexUV, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    if (lbl_1_bss_964 != 15) {
        sCaptureSize = (GXGetTexBufferSize(320, 224, 1, 0, 0) + 31) & ~31;
        sCapture = fn_1_45D0(lbl_801A6410, sCaptureSize, "movie.c", MOVIE_LINE(0x441, 0x45E));
        DCInvalidateRange(sCapture, sCaptureSize);
    } else {
        sCapture = 0;
    }
    fn_80008BEC(&init, 0, 0x20);
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
    init.rate = sRefresh50 ? 50.0f : 59.94f; /* PAL fn_5_1700 0x288-0x29C: the 50 Hz flag picks rodata 0x4C (50.0) or 0x48 (59.94) */
#else
    init.rate = 59.94f;
#endif
    init.unk_4 = 1;
    init.unk_8 = 1;
    init.unk_C = 0;
    lbl_1_bss_194(&init);
    fn_80008BEC(&config, 0, sizeof(config));
    config.unk_20 = 0;
    config.unk_0 = 1;
    config.unk_4 = 0xC00000;
    config.unk_8 = 640;
    config.unk_C = 448;
    config.unk_10 = 3;
    config.unk_14 = 4;
    config.unk_1C = lbl_1_bss_18C(&config);
    config.unk_18 = fn_1_45D0(lbl_801A6410, config.unk_1C, "movie.c", MOVIE_LINE(0x459, 0x47A));
    sPlayer = lbl_1_bss_188(&config);
    sWork = config.unk_18;
    fn_80008BEC(&sFrame, 0, sizeof(sFrame));
    sLineCount = 0;
    command = sCommands;
    while (strcmp(lbl_1_bss_198[sLineCount], "end") != 0) {
        char language[2] = "";
        command->type = 0;
        if (strncmp(lbl_1_bss_198[sLineCount], "CUT", 3) == 0) {
            pending = fn_5_2C54((u8 *)lbl_1_bss_198[sLineCount], 3, 4);
            command->type = 0;
            command->arg = 0;
            command->duration = 0;
        } else if (strncmp(lbl_1_bss_198[sLineCount], "STRLWAIT", 8) == 0) {
            command->type = 11;
            command->arg = 0;
            command->duration = 0;
        } else if (strncmp(lbl_1_bss_198[sLineCount], "STRL", 4) == 0) {
            command->type = 10;
            command->arg = 0;
            command->duration = 0;
        } else if (strncmp(lbl_1_bss_198[sLineCount], "MAX", 3) == 0) {
            if (strncmp(lbl_1_bss_198[sLineCount], "MAXON", 5) == 0) {
                command->type = 9;
                command->arg = 1;
                command->duration = 0;
            } else {
                command->type = 9;
                command->arg = 0;
                command->duration = 0;
            }
        } else if (strncmp(lbl_1_bss_198[sLineCount], "WAIT_", 5) == 0) {
            command->type = 1;
            command->arg = 0;
            command->duration = fn_5_2C54((u8 *)lbl_1_bss_198[sLineCount], 5, 4);
        } else if (strncmp(lbl_1_bss_198[sLineCount], "BMP", 3) == 0) {
            command->type = 3;
            command->arg = fn_5_2C54((u8 *)lbl_1_bss_198[sLineCount], 3, 2);
            command->duration = fn_5_2C54((u8 *)lbl_1_bss_198[sLineCount], 6, 4);
        } else if (strncmp(lbl_1_bss_198[sLineCount], "CAP", 3) == 0) {
            command->type = 4;
            command->arg = fn_5_2C54((u8 *)lbl_1_bss_198[sLineCount], 3, 2) - 1;
            command->duration = fn_5_2C54((u8 *)lbl_1_bss_198[sLineCount], 6, 4);
        } else if (strncmp(lbl_1_bss_198[sLineCount], "BGM", 3) == 0) {
            if (strncmp(lbl_1_bss_198[sLineCount], "BGMED", 5) == 0) {
                command->type = 5;
                command->arg = 0;
                command->duration = 0;
            } else {
                if (strncmp(lbl_1_bss_198[sLineCount], "BGMINM", 6) == 0) {
                    command->type = 7;
                } else if (strncmp(lbl_1_bss_198[sLineCount], "BGMIN", 5) == 0) {
                    command->type = 6;
                } else if (strncmp(lbl_1_bss_198[sLineCount], "BGMOU", 5) == 0) {
                    command->type = 8;
                }
                command->arg = fn_5_2C54((u8 *)lbl_1_bss_198[sLineCount], 6, 4);
                command->duration = fn_5_2C54((u8 *)lbl_1_bss_198[sLineCount], 11, 4);
            }
        } else {
            sprintf(sMovieFiles[sLineCount], "%s.sfd", lbl_1_bss_198[sLineCount]);
            command->type = 2;
            command->arg = 0;
            command->duration = pending;
            pending = 0;
            if (sLanguage != -1) {
                switch (sLanguage) {
                case 0: language[0] = 'e'; break;
                case 1: language[0] = 'g'; break;
                case 2: language[0] = 'f'; break;
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
                case 3: language[0] = 's'; break; /* PAL fn_5_1700 0x1FAC: the fifth language (Spanish) */
#endif
                case 4: language[0] = 'i'; break;
                default: language[0] = 0; break;
                }
                sprintf(path, "%s%s.txt", lbl_1_bss_198[sLineCount], language);
                if (fn_1_45730(path, &result) == 0) {
                    sSubtitleFiles[sLineCount] = NULL;
                } else {
                    size = (fn_1_45B2C(&result) + 31) & ~31;
                    if (sSubtitleFiles[sLineCount] != NULL) {
                        OSPanic("movie.c", MOVIE_LINE(0x4C7, 0x4E9), "QA");
                    }
                    sSubtitleFiles[sLineCount] = fn_1_4630(lbl_801A6410, size, "movie.c", MOVIE_LINE(0x4C8, 0x4EA));
                    fn_1_458A0(&result, sSubtitleFiles[sLineCount], size, 0);
                }
            }
        }
        command++;
        sLineCount++;
    }
    command->type = 12;
    command->arg = 0;
    command->duration = 0;
    if (VIGetNextField() != 0) {
        VIWaitForRetrace();
    }
    fn_1_435C(sHeap2);
    fn_1_3F8C("movie_mpeg_play_main", (void *)fn_5_20FC, 0, 1);
    fn_1_435C(sHeap3);
    fn_1_3F8C("movie_mpeg_play_disp", (void *)fn_5_2E00, 0, 1);
    fn_80070704(sDeflicker);
    sFadeMode = 0;
    sFade = 1.0f;
    sFadeStep = 0.0f;
    sStaffRoll = 0;
    sCmdIndex = -1;
    sAdvance = 1;
    sMode = 0;
}
#undef FZGX_SC
#if !FZGX_IN(13)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_5_20FC(void) {
    u16 maxDuration;
    MovieCommand *command;
    u32 aram;
    MovieSubtitle subtitle;
    u16 duration;
    f32 frameScale;
    f32 textY;
    s16 start, end;
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
    u8 text[0x100]; /* PAL fn_5_2184 frame +0x100: the decoded subtitle line (r1 + 8) */
#endif

    maxDuration = 0;

#ifndef __MWERKS__
    /* host only: the player was not created (lbl_1_bss_188 returned 0, e.g. the SFD handle could not be made). Nothing can be
     * played: end the movie the way the "end" command (type 12) does, once; fn_5_7A0 then runs the usual cleanup. */
    if (sPlayer == 0) {
        if (sMode == 0) {
            sMode = -1;
            lbl_1_bss_970.unk_0 = 1;
        }
        return;
    }
#endif

    if (sAdvance != 0) {
        sCmdIndex++;
        if (sCmdIndex >= 30) {
            sCmdIndex = 29;
            sCommands[29].type = 12;
        }
        command = &sCommands[sCmdIndex];
        switch (command->type) {
        case 11:
            sAdvance = 0;
            break;
        case 10:
            if (sStaffRoll == 0) {
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
                fn_1_1577D0(0, 0, OSGetEuRgb60Mode() == 1 ? 0.79f : 0.86f); /* PAL fn_5_2184 0xD4-0xE8: rodata 0x50 at 60 Hz, 0x54 otherwise (read from the mode, not sRefresh50) */
#else
                fn_1_1577D0(0, 0, 0.75f);
#endif
                fn_1_435C(sHeap0);
                fn_1_3F8C("StaffRollMain", (void *)fn_1_157820, 0, 2);
                fn_1_435C(sHeap1);
                fn_1_3F8C("StaffRollDisp", (void *)fn_1_1578C4, 0, 2);
                sStaffRoll = 1;
            }
            break;
        case 9:
            if (command->arg != 0) {
                sWidth = 640;
                sHeight = 336;
                sPosX = 0;
                sPosY = 0;
                sScaleX = 1.0f;
                sScaleY = 1.0f;
            } else {
                sWidth = lbl_1_bss_58.width;
                sHeight = lbl_1_bss_58.height;
                sPosX = lbl_1_bss_58.x;
                sPosY = lbl_1_bss_58.y;
                sScaleX = lbl_1_bss_58.scaleX;
                sScaleY = lbl_1_bss_58.scaleY;
            }
            break;
        case 1:
            sTimer = command->duration;
            sAdvance = 0;
            break;
        case 2:
            sPlayer->vtbl->start(sPlayer, sMovieFiles[sCmdIndex]);
            sFadeMode = 1;
            sFade = 0.0f;
            sFadeStep = 0.016666668f;
            sMode = 1;
            sAdvance = 0;
            break;
        case 3:
            sFadeMode = 1;
            sFade = 0.0f;
            sFadeStep = 0.016666668f;
            sTimer = command->duration;
            sAdvance = 0;
            break;
        case 4:
            sFadeMode = 1;
            sFade = 0.0f;
            sFadeStep = 0.016666668f;
            sTimer = command->duration;
            sAdvance = 0;
            aram = 0xF24000;
            aram += command->arg * sCaptureSize;
            DCInvalidateRange(sCapture, sCaptureSize);
            ARQPostRequest(&sArq, 0, 1, 1, aram, (uptr)sCapture, sCaptureSize, 0);
            GXInvalidateTexAll();
            break;
        case 5:
            sBgmId = 49;
            sBgmSync = 1;
            sBgmMode = 4;
            fn_1_A1588(*lbl_1_bss_6EAD0.unk_0, 49);
            ADXT_Pause(*lbl_1_bss_6EAD0.unk_0, 1);
            sBgmWait = 0;
            break;
        case 7:
            sBgmId = 40;
            sBgmSync = 1;
            sBgmMode = 2;
            sBgmWait = command->arg;
            sBgmFade = command->duration;
            break;
        case 6:
            sBgmId = 40;
            sBgmSync = 0;
            sBgmMode = 1;
            sBgmWait = command->arg;
            sBgmFade = command->duration;
            break;
        case 8:
            sBgmSync = 0;
            sBgmMode = 3;
            sBgmWait = command->arg;
            sBgmFade = command->duration;
            break;
        case 12:
            sMode = -1;
            lbl_1_bss_970.unk_0 = 1;
            break;
        }
    } else {
        command = &sCommands[sCmdIndex];
    }
    switch (command->type) {
    case 11:
        if (fn_1_157930() != 0) {
            sAdvance = 1;
        }
        break;
    case 1:
        if (sTimer > 0) {
            sTimer--;
        } else {
            sAdvance = 1;
        }
        break;
    case 3:
        if (sTimer == 60) {
            sFadeMode = 2;
            sFade = 1.0f;
            sFadeStep = 0.016666668f;
        }
        if (sTimer > 0) {
            sTimer--;
        } else {
            sAdvance = 1;
        }
        break;
    case 4:
        if (sTimer == 60) {
            sFadeMode = 2;
            sFade = 1.0f;
            sFadeStep = 0.016666668f;
        }
        if (sTimer > 0) {
            sTimer--;
        } else {
            sAdvance = 1;
        }
        break;
    case 2:
        lbl_1_bss_184(sPlayer, &sFrame);
        fn_5_3E54(sCmdIndex);
        frameScale = 30000.0f / sFrame.rate;
        while (sSubtitleText != 0) {
            fn_5_3E74(&subtitle);
            start = subtitle.start * frameScale;
            end = frameScale * (subtitle.start + subtitle.length);
            duration = end - start;
            if (start > sFrame.frame || sFrame.frame >= end) {
                continue;
            }
            textY = ((s8)fn_1_A5DC4() ? 360 : 334);
            maxDuration = duration > maxDuration ? duration : maxDuration;
            if (!sSubtitles) {
                continue;
            }
            fn_1_49410();
            fn_1_495FC();
            fn_1_495B0(0x80000000);
            if (sLanguage == 5) {
                fn_1_4965C(4);
            } else {
                fn_1_4965C(2);
                fn_1_4955C(subtitle.size / 32.0f, subtitle.size / 24.0f);
            }
            fn_1_495C8(1);
            fn_1_49590(0.5f);
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
            /* PAL fn_5_2184 0x660-0x6FC: no furigana switches (fn_1_4AEE8 / fn_1_4AEC0 are not called); the line is decoded first */
            fn_1_4E4C8(subtitle.text, text);
            fn_1_496FC(320.0f, textY + ((subtitle.size + 14) * subtitle.line));
            fn_1_4AE0C("%s", text);
            fn_1_496FC(321.0f, textY + ((subtitle.size + 14) * subtitle.line));
            fn_1_4AE0C("%s", text);
#else
            fn_1_4AEE8(sFurigana);
            fn_1_4AEC0(1);
            fn_1_496FC(320.0f, textY + ((subtitle.size + 14) * subtitle.line));
            fn_1_4AE0C("%s", subtitle.text);
            fn_1_496FC(321.0f, textY + ((subtitle.size + 14) * subtitle.line));
            fn_1_4AE0C("%s", subtitle.text);
            fn_1_4AEC0(0);
#endif
        }
        if (sFrame.valid != 0) {
            GXInvalidateTexAll();
            fn_80036058(&sTexY, sPlaneY[sBufIndex]);
            fn_80036058(&sTexUV, sPlaneUV[sBufIndex]);
            lbl_1_bss_E4(sPlayer, &sFrame, sPlaneY[sBufIndex], sPlaneUV[sBufIndex]);
            DCFlushRangeNoSync(sPlaneY[sBufIndex], sTexSizeY);
            DCFlushRangeNoSync(sPlaneUV[sBufIndex], sTexSizeUV);
            sBufIndex++;
            if (sBufIndex >= 2) {
                sBufIndex = 0;
            }
            lbl_1_bss_180(sPlayer);
            if (sFrame.frame >= lbl_1_bss_170(sPlayer) - command->duration - 30 && !sFadeMode) {
                sFadeMode = 2;
                sFade = 1.0f;
                sFadeStep = 0.016666668f;
            }
        }
        break;
    }
    if (sBgmMode != 0 && (!sBgmSync || sPlayer->vtbl->getState(sPlayer) == 2)) {
        if (sBgmMode == 2) {
            if (sFrame.frame >= lbl_1_bss_170(sPlayer) - sBgmWait / 2) {
                lbl_1_bss_6EAB4 |= 1;
                fn_1_A2A70(1, sBgmFade);
                fn_1_A1588(*lbl_1_bss_6EAD0.unk_0, (u8)sBgmId);
                sBgmMode = 0;
            }
        } else if (sBgmWait > 0) {
            sBgmWait--;
        } else if (sBgmWait == 0) {
            switch (sBgmMode) {
            case 1:
                lbl_1_bss_6EAB4 |= 1;
                fn_1_A2A70(1, sBgmFade);
                fn_1_A1588(*lbl_1_bss_6EAD0.unk_0, (u8)sBgmId);
                break;
            case 3:
                lbl_1_bss_6EAB4 |= 4;
                fn_1_A2A70(4, sBgmFade);
                break;
            case 4:
                ADXT_Pause(*lbl_1_bss_6EAD0.unk_0, 0);
                break;
            }
            sBgmMode = 0;
        }
    }
    switch (sFadeMode) {
    case 1:
        if (sFade + sFadeStep < 1.0f) {
            if (command->type != 2 || sPlayer->vtbl->getState(sPlayer) == 2) {
                sFade += sFadeStep;
            }
        } else {
            sFade = 1.0f;
            sFadeMode = 0;
        }
        if (sVolume == -1 && sMode == 1) {
            sPlayer->vtbl->setVolume(sPlayer, 0);
        } else {
            sPlayer->vtbl->setVolume(sPlayer, sVolume - 999);
        }
        break;
    case 2:
        if (sFade - sFadeStep > 0.0f) {
            sFade -= sFadeStep;
        } else {
            sFade = 0.0f;
            sFadeMode = 0;
            if (sMode == 1) {
                fn_5_3BF8();
            }
            sAdvance = 1;
        }
        if (sVolume == -1 && sMode == 1) {
            sPlayer->vtbl->setVolume(sPlayer, (s32)(500.0f * sFade) - 499);
        } else {
            sPlayer->vtbl->setVolume(sPlayer, sVolume - 999);
        }
        break;
    }
}
#undef FZGX_SC
#if !FZGX_IN(14)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
s16 fn_5_2C54(u8 *text, s8 start, s8 count) {
    s16 value = 0;
    s8 i;

    for (i = 0; i < count; i++) {
        value *= 10;
        value += text[start + i] - '0';
    }
    return value;
}
#undef FZGX_SC
#if !FZGX_IN(15)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
#define TEMPLATE lbl_1_rodata_26F8
#define FIFO_Z 0.00010000000474974513f
__declspec(section ".fzgxpool") static void fzgx_fill_B_fn_5_2E00_0(void) {
    volatile f32 s; volatile f64 d; const char *volatile p;  /* fzgx-allow: S2 filler sinks */
    p = "Now Playing a Movie. ";
}
static const u32 fzgx_fillt_B_fn_5_2E00_1[1] = {0x000000FF};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_5_2E00_1(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_5_2E00_1; }  /* fzgx-allow: S2 filler keep */
__declspec(section ".fzgxpool") static void fzgx_fill_B_fn_5_2E00_2(void) {
    volatile f32 s; volatile f64 d; const char *volatile p;  /* fzgx-allow: S2 filler sinks */
    d = -2.984454166554603e+306;
    s = 1.522926e+23f;
    s = -6.4916504e-27f;
    s = -8390095.0f;
    s = 2.3418052e-38f;
}
static const u32 fzgx_fillt_B_fn_5_2E00_3[1] = {0x00000000};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_5_2E00_3(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_5_2E00_3; }  /* fzgx-allow: S2 filler keep */
__declspec(section ".fzgxpool") static void fzgx_fill_B_fn_5_2E00_4(void) {
    volatile f32 s; volatile f64 d; const char *volatile p;  /* fzgx-allow: S2 filler sinks */
    s = 167.0f;
    s = 38.0f;
    s = 90.0f;
    s = 16.0f;
    s = 464.0f;
    s = 0.01f;
    s = 616.0f;
    s = 424.0f;
    s = 2.0f;
    s = 3.0f;
    s = 640.0f;
    s = 480.0f;
    s = 0.125f;
    s = 240.0f;
    s = 224.0f;
    s = 0.000100000005f;
    s = 0.10001f;
}
#undef FZGX_SC
#if !FZGX_IN(16)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_5_3BF8(void) {
#ifndef __MWERKS__
    if (sPlayer != 0)  /* host only: no player after a failed create */
#endif
    sPlayer->vtbl->close(sPlayer);
    sMode = 0;
    sPauseReq = 0;
}
#undef FZGX_SC
#if !FZGX_IN(17)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_5_3C44(void) {
    MoviePlayer *player;
    u8 i;
    s8 n;

    if (sMode == 1) {
        player = sPlayer;
#ifndef __MWERKS__
        if (player != 0)  /* host only: no player after a failed create */
#endif
        player->vtbl->close(player);
        sMode = 0;
        sPauseReq = 0;
    }
    player = sPlayer;
#ifndef __MWERKS__
    if (player != 0)  /* host only: no player after a failed create */
#endif
    player->vtbl->stop(player);
    lbl_1_bss_190();
    sPlayer = 0;
#ifdef VERSION_GFZJ01
    fn_1_46B4(lbl_801A6410, sWork, "movie.c", 1911);
#else
    fn_1_46B4(lbl_801A6410, sWork, "movie.c", 1945);
#endif
    sWork = 0;
    sSubtitleText = 0;

    while ((n = sLineCount) >= 0) {
        if (sSubtitleFiles[n] != 0) {
#ifdef VERSION_GFZJ01
            fn_1_46B4(lbl_801A6410, sSubtitleFiles[n], "movie.c", 1917);
#else
            fn_1_46B4(lbl_801A6410, sSubtitleFiles[n], "movie.c", 1951);
#endif
        }
        sSubtitleFiles[sLineCount] = 0;
        sLineCount--;
    }

    for (i = 0; i < 2; i++) {
        if (sPlaneY[i] != 0) {
#ifdef VERSION_GFZJ01
            fn_1_46B4(lbl_801A6410, sPlaneY[i], "movie.c", 1923);
#else
            fn_1_46B4(lbl_801A6410, sPlaneY[i], "movie.c", 1957);
#endif
            sPlaneY[i] = 0;
        }
        if (sPlaneUV[i] != 0) {
#ifdef VERSION_GFZJ01
            fn_1_46B4(lbl_801A6410, sPlaneUV[i], "movie.c", 1924);
#else
            fn_1_46B4(lbl_801A6410, sPlaneUV[i], "movie.c", 1958);
#endif
            sPlaneUV[i] = 0;
        }
    }
    if (sCapture != 0) {
#ifdef VERSION_GFZJ01
        fn_1_46B4(lbl_801A6410, sCapture, "movie.c", 1926);
#else
        fn_1_46B4(lbl_801A6410, sCapture, "movie.c", 1960);
#endif
        sCapture = 0;
    }
    fn_1_157940();
    fn_1_435C(sHeap0);
    fn_1_41A8();
    fn_1_435C(sHeap1);
    fn_1_41A8();
    fn_1_435C(sHeap2);
    fn_1_41A8();
    fn_1_435C(sHeap3);
    fn_1_41A8();
    fn_80070704(1);
    sMode = -2;
}
#undef FZGX_SC
#if !FZGX_IN(18)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_5_3E54(s8 index) {
    sSubtitleText = sSubtitleFiles[index];
}
#undef FZGX_SC
#if !FZGX_IN(19)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
u32 fn_5_3E74(MovieSubtitle *subtitle) {
    u32 count;
    s32 bracket;
    s16 i;
    u8 c;

    count = 0;
    bracket = 0;
    sscanf(sSubtitleText, "%d,%d,%d,%d,%255c", &subtitle->start, &subtitle->length,
                &subtitle->size, &subtitle->line, subtitle->text);
    if (subtitle->start == -1) {
        sSubtitleText = 0;
    } else {
        i = 0;
        while ((c = subtitle->text[i]) != '*' && i < 255) {
            if (c == '[') {
                bracket = 1;
            } else if (c == ']') {
                bracket = 0;
            }
            i++;
            if (bracket == 0) {
                count++;
            }
        }
        subtitle->text[i] = 0;
        sSubtitleText = strchr(sSubtitleText, '\n') + 1;
    }
    if (sLanguage == 5) {
        count = (count >> 1) & 0x7f;
    }
    return count;
}
#undef FZGX_SC
#if !FZGX_IN(20)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_5_3F94(void) {
    MoviePlayer *player;

    if (sPrevMain != 0) {
        sPrevMain();
    }
    player = sPlayer;
    if (player != 0) {
        player->vtbl->setPause(player, 1);
    }
}
#undef FZGX_SC
#if !FZGX_IN(21)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_5_3FF0(void) {
    MoviePlayer *player;

    if (sPrevMain != 0) {
        sPrevDisp();
    }
    player = sPlayer;
    if (player != 0) {
        player->vtbl->setPause(player, 0);
    }
}

/* fzgx:begin _prolog */
/* fzgx:end _prolog */

/* fzgx:begin fn_5_200 */
/* fzgx:end fn_5_200 */

/* fzgx:begin fn_5_220 */
/* fzgx:end fn_5_220 */

/* fzgx:begin _epilog */
/* fzgx:end _epilog */

/* fzgx:begin fn_5_320 */
/* fzgx:end fn_5_320 */

/* fzgx:begin fn_5_37C */
/* fzgx:end fn_5_37C */

/* fzgx:begin fn_5_4C8 */
/* fzgx:end fn_5_4C8 */

/* fzgx:begin fn_5_684 */
/* fzgx:end fn_5_684 */

/* fzgx:begin fn_5_6E8 */
/* fzgx:end fn_5_6E8 */

/* fzgx:begin fn_5_7A0 */
/* fzgx:end fn_5_7A0 */

/* fzgx:begin fn_5_13B0 */
/* fzgx:end fn_5_13B0 */

/* fzgx:begin fn_5_1404 */
/* fzgx:end fn_5_1404 */

/* fzgx:begin fn_5_169C */
/* fzgx:end fn_5_169C */

/* fzgx:begin fn_5_20FC */
/* fzgx:end fn_5_20FC */

/* fzgx:begin fn_5_2C54 */
/* fzgx:end fn_5_2C54 */

/* fzgx:begin fn_5_2E00 */
/* fzgx:end fn_5_2E00 */

/* fzgx:begin fn_5_3BF8 */
/* fzgx:end fn_5_3BF8 */

/* fzgx:begin fn_5_3C44 */
/* fzgx:end fn_5_3C44 */

/* fzgx:begin fn_5_3E54 */
/* fzgx:end fn_5_3E54 */

/* fzgx:begin fn_5_3E74 */
/* fzgx:end fn_5_3E74 */

/* fzgx:begin fn_5_3F94 */
/* fzgx:end fn_5_3F94 */

/* fzgx:begin fn_5_3FF0 */
/* fzgx:end fn_5_3FF0 */
