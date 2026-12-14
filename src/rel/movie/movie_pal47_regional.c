/* PAL (GFZP01) code-only regional fragments of rel/movie/movie.c: the USA blocks of the functions whose PAL retail code is the same; file-scope data
   definitions are extern declarations (the data stays the retail one), symbol names are PAL's. USA does not build this file. */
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
/* .data */
extern u16 lbl_5_data_0[10];

void _prolog(void);
void fn_5_200(void);
void fn_5_220(void);
void _epilog(void);
extern MovieTask lbl_5_data_40[4];
extern MovieMenuEntry lbl_5_data_F0[63];
void fn_5_320(void);
void fn_5_37C(void);
static inline u16 padWord(u16 *field, s32 port);
void fn_5_4C8(void);
void fn_5_684(void);
void fn_5_6E8(void);
#define CUR_ID (lbl_5_data_F0[lbl_1_bss_970.unk_4].id)
void fn_5_7A0(void);
void fn_5_13B0(void);

void fn_5_169C(void);
void fn_5_20FC(void);
s16 fn_5_2C54(u8 *text, s8 start, s8 count);
#define TEMPLATE lbl_1_rodata_26F8
#define FIFO_Z 0.00010000000474974513f
void fn_5_3BF8(void);
void fn_5_3C44(void);
void fn_5_3E54(s8 index);
u32 fn_5_3E74(MovieSubtitle *subtitle);
void fn_5_3F94(void);
void fn_5_3FF0(void);

/* fzgx:begin fn_5_200 */
void fn_5_200(void) {
    if ((s32)lbl_1_bss_970.unk_0 > 0) {
        lbl_1_bss_970.unk_0 -= 1;
    }
}
/* fzgx:end fn_5_200 */

/* fzgx:begin fn_5_320 */
void fn_5_320(void) {
    MovieTask *task;

    task = lbl_5_data_40;
    task += lbl_1_bss_962 - 129;
    lbl_1_bss_71688 = (uptr)task->main;
    lbl_1_bss_7168C = (uptr)task->disp;
    task->init();
}
/* fzgx:end fn_5_320 */

/* fzgx:begin fn_5_684 */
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
/* fzgx:end fn_5_684 */

/* fzgx:begin fn_5_13B0 */
void fn_5_13B0(void) {
    if (sMode != -2) {
        fn_5_3C44();
    }
    fn_1_48140(154);
    fn_1_48140(155);
    fn_1_48140(147);
    fn_1_412A0(1);
}
/* fzgx:end fn_5_13B0 */

/* fzgx:begin fn_5_2C54 */
s16 fn_5_2C54(u8 *text, s8 start, s8 count) {
    s16 value = 0;
    s8 i;

    for (i = 0; i < count; i++) {
        value *= 10;
        value += text[start + i] - '0';
    }
    return value;
}
/* fzgx:end fn_5_2C54 */

/* fzgx:begin fn_5_3E54 */
void fn_5_3E54(s8 index) {
    sSubtitleText = sSubtitleFiles[index];
}
/* fzgx:end fn_5_3E54 */

/* fzgx:begin fn_5_3E74 */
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
/* fzgx:end fn_5_3E74 */

/* fzgx:begin fn_5_3F94 */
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
/* fzgx:end fn_5_3F94 */
