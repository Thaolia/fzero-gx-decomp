#include "types.h"
#include "dolphin/gx_wgpipe.h"
#include "dolphin/os/OSArena.h"
#include "dolphin/hw_regs.h"
#include "dolphin/dvd.h"

struct Mtx44Struct {
    f32 unk_0;
    u8 pad_4[0x4];
    f32 unk_8;
    f32 unk_C;
    u8 pad_10[0x4];
    f32 unk_14;
    f32 unk_18;
    f32 unk_1C;
    u8 pad_20[0x8];
    f32 unk_28;
    f32 unk_2C;
    u8 pad_30[0x10];
};

typedef struct {
    void *image;
    u16 code;
    u16 width;
} FontGlyph;

typedef struct {
    u32 dummy[8];
} GXTexObj;

typedef struct OSFontHeader {
    u16 fontType; u16 firstChar; u16 lastChar; u16 invalChar;
    u16 ascent; u16 descent; u16 width; u16 leading;
    u16 cellWidth; u16 cellHeight; u32 sheetSize;
    u16 sheetFormat; u16 sheetColumn; u16 sheetRow; u16 sheetWidth;
    u16 sheetHeight; u16 widthTable; u32 sheetImage; u32 sheetFullSize;
    u8 c0; u8 c1; u8 c2; u8 c3;
} OSFontHeader;

typedef struct StringGroup {
    u8 **lines;
    s32 numStrings;
} StringGroup;

typedef struct {
    u16 unk00;
    u8 unk02[7];
    s8 unk09;
} Rec8;

typedef struct {
    u16 unk00;
    u8 unk02[8];
    s8 unk0A;
} RecC;

extern u32 lbl_801A6E98;
extern uptr lbl_801A6D00[2];
extern const f32 lbl_801A6E9C;
extern const f32 lbl_801A6EA0;
extern const f32 lbl_801A6EA4;
extern const f32 lbl_801A6EA8;
extern s16 lbl_801A66EC;
extern FontGlyph lbl_8015B940[128];
extern u8 lbl_801A66DB;
extern u32 lbl_801A66F0;
extern StringGroup *lbl_801A66F4;
extern s32 (*lbl_801A66DC)(void);
extern void (*lbl_801A66E0)(void);
extern void (*lbl_801A66E4)(void);
extern void (*lbl_801A66E8)(void);
extern u8 lbl_801A66D8;
extern char lbl_801A63F0[4];
extern char lbl_801A63F4[4];
extern u8 *lbl_80121F1C[];
extern u8 lbl_80121F84[];
extern u8 *lbl_80121FC8[];
extern u8 lbl_80121FDC[];
extern u8 lbl_80121FF4[];
extern u8 lbl_80122014[];
extern u8 *lbl_801A63D8[];
extern u8 *lbl_801A63E0[];
extern u8 lbl_801A63E8[];
extern u8 *lbl_801A63EC[];
extern u8 lbl_801A66D9;
extern u8 lbl_801A66DA;
extern const f64 lbl_801A6EF8;
extern u32 lbl_8015BD40[];
extern char lbl_801A63F8[2];
extern uptr lbl_801A6708[2];

extern void GXLoadPosMtxImm(const f32 (*)[4], u32);
#ifdef __MWERKS__
/* WARNING: compiler-diff device, not original code: GXSetTevColor (fn_800371F8) takes its colour by value; declaring that renumbers this unit's @N literals (pool map) */
extern u32 fn_800371F8(u32, void *);
#else
typedef struct GameMainColor { u8 r, g, b, a; } GameMainColor;
extern void fn_800371F8(s32, GameMainColor);
#endif
extern void fn_80071ED4(f32, f32, s32);
extern u32 fn_80072CC4(u32, u32, u32, u32, u32);
extern void fn_80072D64(s32, s32, s32, s32, u8, s32);
extern u32 fn_80072EDC(u32, u32);
extern u32 fn_800734A8(u32, u32, u32, u32);
extern void C_MTXOrtho(void *, f32, f32, f32, f32, f32, f32);
extern void fn_8007245C(u32);
extern void fn_80072864(u32);
extern void fn_800728A8(s32, s32, s32, s32);
extern void fn_80072AB0(s32, s32, s32);
extern void fn_80072C24(s32, s32, s32, s32, s32);
extern void fn_80072E20(s32, s32, s32, s32, u8, s32);
extern void fn_80073678(u32);
extern void fn_800737E4(struct Mtx44Struct *, s32);
extern void fn_80073C6C(s32);
extern void fn_800745A4(u32, s32, s32, u32, u32, u32);
extern void fn_80074660(u32);
extern void fn_80074788(u32);
extern void fn_800747D0(u32, u32, u32, u32, u32, u32, u32);
extern void fn_80074918(u8, s32, u8);
extern void lbl_8006D758(void);
extern void GXInitTexObj(GXTexObj *, void *, u16, u16, s32, s32, s32, u8);
extern void GXInvalidateTexAll(void);
extern void fn_80073778(GXTexObj *, s32);
extern void fn_8003462C(s32, s32, u16);
extern BOOL DVDReadAsyncPrio(DVDFileInfo *fileInfo, void *addr, s32 length, s32 offset, DVDCallback callback, s32 prio);
extern u32 OSGetFontEncode(void);
extern u32 fn_8000CEBC(OSFontHeader *, void *);
extern char *fn_8000D1F0(char *, void *, s32, s32, s32 *);
extern void DCStoreRange(void *, u32);
extern s32 DVDGetDriveStatus(void);
extern int strcmp(const char *, const char *);
extern void fn_80007B68(void);
extern s32 fn_8006FDEC(void);
extern void fn_8006FEFC(void);
extern void fn_8006FD1C(void);
extern s32 fn_8000F5F0(void);
extern void PADRead(void *);
extern void fn_8006B470(void *);
#include "dol/av_callbacks.h"
extern void VIWaitForRetrace(void);
extern void OSResetSystem(int, u32, int);
extern void VISetBlack(u32);
extern char *strcpy(char *, const char *);
extern void fn_80006B4C(DVDFileInfo *, void *, s32, s32);

s32 fn_80006334(u8 *arg0);
void fn_8000659C(void);
void fn_80006914(void (*arg0)(void));
void fn_8000691C(void);
void fn_80006AEC(s32 (*arg0)(void));
void fn_80006B30(void (*func)(void));

#if defined(VERSION_GFZJ01)
/* JP: the message texts and tables are Japanese; the retail objects stay linked */
extern u8 *lbl_80122030[5];
extern char lbl_80122044[23];
#ifdef __MWERKS__
extern StringGroup lbl_8012205C[6];
extern StringGroup lbl_80121888[6];
#else
/* host: the English and Japanese disc-error texts of the GFZJ01 main.dol (which the decomp links as binary) */
static u8 jp_disc_line_0[] = "The Disc Cover is open.";
static u8 jp_disc_line_1[] = "If you continue to play the game, please close the Disc Cover.";
static u8 jp_disc_line_2[] = "Please insert";
static u8 jp_disc_line_3[] = "the F-ZERO GX Game Disc.";
static u8 jp_disc_line_4[] = "The Game Disc could not be read.";
static u8 jp_disc_line_5[] = "";
static u8 jp_disc_line_6[] = "Please read";
static u8 jp_disc_line_7[] = "the Nintendo GameCube Instruction Booklet";
static u8 jp_disc_line_8[] = "for more information.";
static u8 jp_disc_line_9[] = "An error has occurred.";
static u8 jp_disc_line_10[] = "Press the POWER Button to turn off";
static u8 jp_disc_line_11[] = "the Nintendo GameCube.";
static u8 jp_disc_line_12[] = "Follow the instructions in the Instruction Booklet.";
static u8 jp_disc_line_13[] = "Now reading Game Disc.";
static u8 jp_disc_line_14[] = "\203f\203B\203X\203N\203J\203o\201[\202\252\212J\202\242\202\304\202\242\202\334\202\267\201B";
static u8 jp_disc_line_15[] = "\203Q\201[\203\200\202\360\221\261\202\257\202\351\217\352\215\207\202\315\201A";
static u8 jp_disc_line_16[] = "\203f\203B\203X\203N\203J\203o\201[\202\360\225\302\202\337\202\304\202\255\202\276\202\263\202\242\201B";
static u8 jp_disc_line_17[] = "\202e\201|\202y\202d\202q\202n\201@\202f\202w\202\314";
static u8 jp_disc_line_18[] = "\203f\203B\203X\203N\202\360\203Z\203b\203g\202\265\202\304\202\255\202\276\202\263\202\242\201B";
static u8 jp_disc_line_19[] = "\203f\203B\203X\203N\202\360\223\307\202\337\202\334\202\271\202\361\202\305\202\265\202\275\201B";
static u8 jp_disc_line_20[] = "\202\255\202\355\202\265\202\255\202\315\201A\226{\221\314\202\314\216\346\210\265\220\340\226\276\217\221\202\360";
static u8 jp_disc_line_21[] = "\202\250\223\307\202\335\202\255\202\276\202\263\202\242\201B";
static u8 jp_disc_line_22[] = "\203G\203\211\201[\202\252\224\255\220\266\202\265\202\334\202\265\202\275\201B";
static u8 jp_disc_line_23[] = "\226{\221\314\202\314\203p\203\217\201[\203{\203^\203\223\202\360\211\237\202\265\202\304\223d\214\271\202\360\202n\202e\202e\202\311\202\265\201A";
static u8 jp_disc_line_24[] = "\226{\221\314\202\314\216\346\210\265\220\340\226\276\217\221\202\314\216w\216\246\202\311\217]\202\301\202\304\202\255\202\276\202\263\202\242\201B";
static u8 jp_disc_line_25[] = "\203f\203B\203X\203N\202\360\223\307\202\361\202\305\202\242\202\334\202\267\201B";
static u8 *jp_disc_en_0[2] = {jp_disc_line_0, jp_disc_line_1};
static u8 *jp_disc_en_1[2] = {jp_disc_line_2, jp_disc_line_3};
static u8 *jp_disc_en_2[2] = {jp_disc_line_2, jp_disc_line_3};
static u8 *jp_disc_en_3[5] = {jp_disc_line_4, jp_disc_line_5, jp_disc_line_6, jp_disc_line_7, jp_disc_line_8};
static u8 *jp_disc_en_4[6] = {jp_disc_line_9, jp_disc_line_5, jp_disc_line_10, jp_disc_line_11, jp_disc_line_5, jp_disc_line_12};
static u8 *jp_disc_en_5[1] = {jp_disc_line_13};
StringGroup lbl_8012205C[6] = {
    {jp_disc_en_0, 2},
    {jp_disc_en_1, 2},
    {jp_disc_en_2, 2},
    {jp_disc_en_3, 5},
    {jp_disc_en_4, 6},
    {jp_disc_en_5, 1},
};
static u8 *jp_disc_ja_0[3] = {jp_disc_line_14, jp_disc_line_15, jp_disc_line_16};
static u8 *jp_disc_ja_1[2] = {jp_disc_line_17, jp_disc_line_18};
static u8 *jp_disc_ja_2[2] = {jp_disc_line_17, jp_disc_line_18};
static u8 *jp_disc_ja_3[4] = {jp_disc_line_19, jp_disc_line_5, jp_disc_line_20, jp_disc_line_21};
static u8 *jp_disc_ja_4[4] = {jp_disc_line_22, jp_disc_line_5, jp_disc_line_23, jp_disc_line_24};
static u8 *jp_disc_ja_5[1] = {jp_disc_line_25};
StringGroup lbl_80121888[6] = {
    {jp_disc_ja_0, 3},
    {jp_disc_ja_1, 2},
    {jp_disc_ja_2, 2},
    {jp_disc_ja_3, 4},
    {jp_disc_ja_4, 4},
    {jp_disc_ja_5, 1},
};
#endif
#define SPACE_WIDTH 12.0
#else
u8 *lbl_80122030[5] = {
    lbl_80121FDC, lbl_801A63E8, lbl_80121FF4, lbl_80121F84, lbl_80122014,
};

char lbl_80122044[23] = "Reading the Game Disc.";

StringGroup lbl_8012205C[6] = {
    {lbl_80121F1C, 3},
    {lbl_801A63D8, 2},
    {lbl_801A63E0, 2},
    {lbl_80121FC8, 5},
    {lbl_80122030, 5},
    {lbl_801A63EC, 1},
};
#define SPACE_WIDTH 8.0
#endif

#define FIFO_F32(v) GX_FIFO_LITERAL_F32(v)

static inline FontGlyph *find_glyph(s32 code) {
    FontGlyph *glyph = lbl_8015B940;
    s32 i;

    for (i = 0; i < lbl_801A66EC; i++, glyph++) {
        if (glyph->code == code) {
            return glyph;
        }
    }
    return NULL;
}

void fn_80005EDC(void) {
    u32 color = lbl_801A6E98;
#ifdef __MWERKS__
    u32 buf0;
    u32 buf1;
    u32 buf2;
#endif
    struct Mtx44Struct mtx;

    fn_8007245C(8704);
    fn_80074788(0);
    fn_80074660(1);
    fn_80073678(1);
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
#ifdef __MWERKS__
    buf0 = color;
    fn_800371F8(1, &buf0);
#else
    fn_800371F8(1, *(GameMainColor *)&color);
#endif
    fn_80074918(1, 7, 0);
    fn_800728A8(1, 4, 5, 0);
    fn_80071ED4(lbl_801A6E9C, lbl_801A6EA0, 0);
    fn_80072864(2);
    lbl_8006D758();
    GXLoadPosMtxImm((const f32 (*)[4])lbl_801A6D00[0], 0);
    C_MTXOrtho(&mtx, lbl_801A6E9C, lbl_801A6EA4, lbl_801A6E9C, lbl_801A6EA8, lbl_801A6E9C, lbl_801A6EA0);
    fn_800737E4(&mtx, 1);
    ((u8 *)&color)[0] = 255;
    ((u8 *)&color)[1] = 255;
    ((u8 *)&color)[2] = 255;
    ((u8 *)&color)[3] = 255;
#ifdef __MWERKS__
    buf1 = color;
    fn_800371F8(1, &buf1);
#else
    fn_800371F8(1, *(GameMainColor *)&color);
#endif
    ((u8 *)&color)[0] = 0;
    ((u8 *)&color)[1] = 0;
    ((u8 *)&color)[2] = 0;
    ((u8 *)&color)[3] = 0;
#ifdef __MWERKS__
    buf2 = color;
    fn_800371F8(2, &buf2);
#else
    fn_800371F8(2, *(GameMainColor *)&color);
#endif
}

void fn_800060D8(f32 x, f32 y, f32 z, u8 *str) {
    GXTexObj obj;
    FontGlyph *glyph;
    u32 code;
    f32 nz;
    f32 y2;
    f32 x2;

    nz = -z;
    while (*str != 0) {
        if (fn_80006334(str)) {
            code = *(u16 *)str;
            str += 2;
        } else {
            code = *str;
            str += 1;
        }
        if (code == 0x20) {
            x += SPACE_WIDTH;
            continue;
        }
        glyph = find_glyph(code);
        if (glyph == NULL) {
            continue;
        }
        GXInitTexObj(&obj, glyph->image, 24, 24, 0, 0, 0, 0);
        GXInvalidateTexAll();
        fn_80073778(&obj, 0);
        y2 = 24.0 + y;
        x2 = x + glyph->width;
        fn_8003462C(0x80, 7, 4);
        FIFO_F32(x);
        FIFO_F32(y);
        FIFO_F32(nz);
        FIFO_F32(0.0f);
        FIFO_F32(0.0f);
        FIFO_F32(x2);
        FIFO_F32(y);
        FIFO_F32(nz);
        FIFO_F32(glyph->width / 24.0);
        FIFO_F32(0.0f);
        FIFO_F32(x2);
        FIFO_F32(y2);
        FIFO_F32(nz);
        FIFO_F32(glyph->width / 24.0);
        FIFO_F32(1.0f);
        FIFO_F32(x);
        FIFO_F32(y2);
        FIFO_F32(nz);
        FIFO_F32(0.0f);
        FIFO_F32(1.0f);
        x += glyph->width;
    }
}

s32 fn_80006334(u8 *arg0) {
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
    /* PAL: a byte is the first of a two-byte character only for the Japanese font encoding; the Latin-1 bytes above 0x7F are single glyphs */
    return (OSGetFontEncode() & 0xFFFF) == 1 && (*arg0 & 0x80) ? 1 : 0;
#else
    return ((*arg0 >> 7) & 0x1);
#endif
}

void fn_80006340(s32 result, DVDFileInfo *fileInfo) {
    if (result == -1) { return; }
    lbl_801A66DB = 0;
}

u32 fn_80006354(DVDFileInfo *fileInfo, void *addr, u32 length, u32 offset) {
    lbl_801A66DB = 1;
    DVDReadAsyncPrio(fileInfo, addr, length, offset, fn_80006340, 2);
    while ((s8)lbl_801A66DB != 0) {
        fn_8000659C();
    }
    return fileInfo->length;
}

#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
/* PAL's disc messages: five languages (OSGetLanguage order: English, German, French, Spanish, Italian) of six groups, one per message
 * (cover open, no disc, wrong disc, read error, fatal error, reading), the text is Latin-1 */
static u8 *pal_disc_en_0[] = {
    (u8 *)"The Disc Cover is open.",
    (u8 *)"If you want to continue the game,",
    (u8 *)"please close the Disc Cover.",
};
static u8 *pal_disc_en_1[] = {
    (u8 *)"Please insert",
    (u8 *)"the F-ZERO GX Game Disc.",
};
static u8 *pal_disc_en_2[] = {
    (u8 *)"Please insert",
    (u8 *)"the F-ZERO GX Game Disc.",
};
static u8 *pal_disc_en_3[] = {
    (u8 *)"The Game Disc could not be read.",
    (u8 *)"",
    (u8 *)"Please read",
    (u8 *)"the Nintendo GameCube Instruction Booklet",
    (u8 *)"for more information.",
};
static u8 *pal_disc_en_4[] = {
    (u8 *)"An error has occurred.",
    (u8 *)"",
    (u8 *)"Turn the power off and refer to",
    (u8 *)"the Nintendo GameCube Instruction Booklet",
    (u8 *)"for further instructions.",
};
static u8 *pal_disc_en_5[] = {
    (u8 *)"Reading the Game Disc...",
};
static u8 *pal_disc_de_0[] = {
    (u8 *)"Der Disc-Deckel ist ge\366ffnet.",
    (u8 *)"Bitte den Disc-Deckel schlie\337en,",
    (u8 *)"um mit dem Spiel fortzufahren.",
};
static u8 *pal_disc_de_1[] = {
    (u8 *)"Bitte lege die",
    (u8 *)"F-ZERO GX Game Disc ein.",
};
static u8 *pal_disc_de_2[] = {
    (u8 *)"Bitte lege die",
    (u8 *)"F-ZERO GX Game Disc ein.",
};
static u8 *pal_disc_de_3[] = {
    (u8 *)"Die Game Disc kann nicht gelesen werden.",
    (u8 *)"",
    (u8 *)"Bitte lesen Sie die Bedienungsanleitung, um",
    (u8 *)"weitere Informationen zu erhalten.",
};
static u8 *pal_disc_de_4[] = {
    (u8 *)"Ein Fehler ist aufgetreten.",
    (u8 *)"Bitte schalten Sie den Nintendo GameCube aus",
    (u8 *)"und lesen Sie die Bedienungsanleitung,",
    (u8 *)"um weitere Informationen zu erhalten.",
};
static u8 *pal_disc_de_5[] = {
    (u8 *)"Game Disc wird gelesen...",
};
static u8 *pal_disc_fr_0[] = {
    (u8 *)"Le couvercle est ouvert.",
    (u8 *)"Pour continuer \340 jouer,",
    (u8 *)"veuillez fermer le couvercle.",
};
static u8 *pal_disc_fr_1[] = {
    (u8 *)"Veuillez ins\351rer le disque F-ZERO GX.",
};
static u8 *pal_disc_fr_2[] = {
    (u8 *)"Veuillez ins\351rer le disque F-ZERO GX.",
};
static u8 *pal_disc_fr_3[] = {
    (u8 *)"La lecture du disque a \351chou\351.",
    (u8 *)"",
    (u8 *)"Veuillez vous r\351f\351rer au manuel",
    (u8 *)"d'instructions Nintendo GameCube",
    (u8 *)"pour de plus amples informations.",
};
static u8 *pal_disc_fr_4[] = {
    (u8 *)"Une erreur est survenue.",
    (u8 *)"Eteignez la console et r\351f\351rez-vous",
    (u8 *)"au manuel d'instructions Nintendo GameCube",
    (u8 *)"pour de plus amples informations.",
};
static u8 *pal_disc_fr_5[] = {
    (u8 *)"Lecture du disque en cours...",
};
static u8 *pal_disc_es_0[] = {
    (u8 *)"La tapa est\341 abierta.",
    (u8 *)"Si quieres seguir jugando,",
    (u8 *)"debes cerrar la tapa.",
};
static u8 *pal_disc_es_1[] = {
    (u8 *)"Coloca el disco de F-ZERO GX.",
};
static u8 *pal_disc_es_2[] = {
    (u8 *)"Coloca el disco de F-ZERO GX.",
};
static u8 *pal_disc_es_3[] = {
    (u8 *)"No se puede leer el disco.",
    (u8 *)"",
    (u8 *)"Consulta el manual de instrucciones",
    (u8 *)"de Nintendo GameCube para",
    (u8 *)"obtener m\341s informaci\363n.",
};
static u8 *pal_disc_es_4[] = {
    (u8 *)"Se ha producido un error.",
    (u8 *)"Apaga la consola y consulta",
    (u8 *)"el manual de instrucciones de Nintendo GameCube",
    (u8 *)"para obtener m\341s informaci\363n.",
};
static u8 *pal_disc_es_5[] = {
    (u8 *)"Leyendo el disco...",
};
static u8 *pal_disc_it_0[] = {
    (u8 *)"Il coperchio del disco \350 aperto.",
    (u8 *)"Per continuare a giocare chiudi",
    (u8 *)"il coperchio del disco.",
};
static u8 *pal_disc_it_1[] = {
    (u8 *)"Inserisci il disco di gioco F-ZERO GX.",
};
static u8 *pal_disc_it_2[] = {
    (u8 *)"Inserisci il disco di gioco F-ZERO GX.",
};
static u8 *pal_disc_it_3[] = {
    (u8 *)"Impossibile leggere il disco di gioco.",
    (u8 *)"",
    (u8 *)"Per ulteriori indicazioni consulta",
    (u8 *)"il manuale di istruzioni",
    (u8 *)"del Nintendo GameCube.",
};
static u8 *pal_disc_it_4[] = {
    (u8 *)"Si \350 verificato un errore.",
    (u8 *)"Spegni e consulta il manuale",
    (u8 *)"di istruzioni del Nintendo GameCube",
    (u8 *)"per ulteriori indicazioni.",
};
static u8 *pal_disc_it_5[] = {
    (u8 *)"Lettura del disco di gioco in corso\205",
};

static StringGroup pal_disc_messages[5][6] = {
    {
        {pal_disc_en_0, 3},
        {pal_disc_en_1, 2},
        {pal_disc_en_2, 2},
        {pal_disc_en_3, 5},
        {pal_disc_en_4, 5},
        {pal_disc_en_5, 1},
    },
    {
        {pal_disc_de_0, 3},
        {pal_disc_de_1, 2},
        {pal_disc_de_2, 2},
        {pal_disc_de_3, 4},
        {pal_disc_de_4, 4},
        {pal_disc_de_5, 1},
    },
    {
        {pal_disc_fr_0, 3},
        {pal_disc_fr_1, 1},
        {pal_disc_fr_2, 1},
        {pal_disc_fr_3, 5},
        {pal_disc_fr_4, 4},
        {pal_disc_fr_5, 1},
    },
    {
        {pal_disc_es_0, 3},
        {pal_disc_es_1, 1},
        {pal_disc_es_2, 1},
        {pal_disc_es_3, 5},
        {pal_disc_es_4, 4},
        {pal_disc_es_5, 1},
    },
    {
        {pal_disc_it_0, 3},
        {pal_disc_it_1, 1},
        {pal_disc_it_2, 1},
        {pal_disc_it_3, 5},
        {pal_disc_it_4, 4},
        {pal_disc_it_5, 1},
    },
};

/* PAL-only (retail fn_8000613C): preloads the glyphs of every text of the five languages, with the Latin font (no Japanese branch) */
void fn_8000613C(void) {
    void *arena;
    void *font;
    void *temp;
    s32 language;
    s32 groupIndex;
    s32 stringIndex;
    s32 i;
    s32 count;
    u32 code;
    u32 width;
    StringGroup *group;
    u8 **strings;
    u8 *text;
    u8 *start;
    FontGlyph *glyph;

    arena = OSGetArenaHi();
    font = OSAllocFromArenaHi(0x10120, 32);
    temp = OSAllocFromArenaHi(0x3000, 32);
    fn_8000CEBC((OSFontHeader *)font, temp);
    for (language = 0; language <= 4; language++) {
        lbl_801A66F4 = pal_disc_messages[language];
        lbl_801A66F0 = 6;
        group = lbl_801A66F4;
        for (groupIndex = 0; groupIndex < (s32)lbl_801A66F0; groupIndex++, group++) {
            strings = group->lines;
            for (stringIndex = 0; stringIndex < group->numStrings; stringIndex++, strings++) {
                text = *strings;
                count = lbl_801A66EC;
                while (*text != 0) {
                    start = text;
                    if (fn_80006334(text)) {
                        code = *(u16 *)text;
                        text += 2;
                    } else {
                        code = *text;
                        text += 1;
                    }
                    if (code == 32) {
                        continue;
                    }
                    for (i = 0; i < count; i++) {
                        if (lbl_8015B940[i].code == code) {
                            break;
                        }
                    }
                    if (i < count) {
                        continue;
                    }
                    glyph = &lbl_8015B940[i];
                    glyph->code = code;
                    glyph->image = OSAllocFromArenaLo(0x120, 32);
#ifndef __MWERKS__
                    __builtin_memset(glyph->image, 0, 0x120); /* fn_8000D1F0 ORs the glyph into the block */
#endif
                    fn_8000D1F0((char *)start, glyph->image, 0, 6, (s32 *)&width);
                    DCStoreRange(glyph->image, 0x120);
                    count++;
                    glyph->width = width;
                }
                lbl_801A66EC = count;
            }
        }
    }
    OSSetArenaHi(arena);
}

void fn_800063AC(void) {
    lbl_801A66F0 = 6;
    lbl_801A66F4 = pal_disc_messages[0];
    fn_8000613C();
    fn_80006914(fn_8000691C);
    fn_80006AEC(0);
}
#else
void fn_800063AC(void) {
    /* WARNING: compiler-diff device, not original code: locals struct with #define aliases is a carrier: plain locals give 27 instructions of diff in fn_800063AC and 2 in fn_8000659C (with or without opt_propagation) */
    struct {
        void *arena;
        s32 stringIndex;
        u8 **strings;
        s32 groupIndex;
        StringGroup *group;
        void *font;
        u8 *start;
        FontGlyph *glyph;
        s32 count;
        u8 *text;
    } locals;
#define arena locals.arena
#define stringIndex locals.stringIndex
#define strings locals.strings
#define groupIndex locals.groupIndex
#define group locals.group
#define font locals.font
#define start locals.start
#define glyph locals.glyph
#define count locals.count
#define text locals.text
    u32 width;
    s32 i;
    u32 code;
    void *temp;
    arena = 0;
    stringIndex = 0;
    strings = 0;
    groupIndex = 0;
    group = 0;
    font = 0;
    start = 0;
    glyph = 0;
    count = 0;
    text = 0;
    if ((OSGetFontEncode() & 0xFFFF) == 1) {
#if defined(VERSION_GFZJ01)
        lbl_801A66F4 = lbl_80121888; /* JP: the Japanese message table */
#else
        lbl_801A66F4 = lbl_8012205C;
#endif
        lbl_801A66F0 = 6;
    } else {
        lbl_801A66F4 = lbl_8012205C;
        lbl_801A66F0 = 6;
    }
    arena = OSGetArenaHi();
    if ((OSGetFontEncode() & 0xFFFF) == 1) {
        font = OSAllocFromArenaHi(0x90EE4, 32);
        temp = OSAllocFromArenaHi(0x4D000, 32);
    } else {
        font = OSAllocFromArenaHi(0x10120, 32);
        temp = OSAllocFromArenaHi(0x3000, 32);
    }
    fn_8000CEBC((OSFontHeader *)font, temp);
    group = lbl_801A66F4;
    for (groupIndex = 0; groupIndex < (s32)lbl_801A66F0; groupIndex++, group++) {
        strings = group->lines;
        for (stringIndex = 0; stringIndex < group->numStrings; stringIndex++, strings++) {
            text = *strings;
            count = lbl_801A66EC;
            while ((code = *text) != 0) {
                start = text;
                if (code & 0x80) {
                    code = *(u16 *)text;
                    text += 2;
                } else {
                    text++;
                }
                if (code == 32) continue;
                { FontGlyph *base = lbl_8015B940; glyph = base; }
                for (i = 0; i < count; i++, glyph++) {
                    if (glyph->code == code) break;
                }
                if (i < count) continue;
                glyph->code = code;
                glyph->image = OSAllocFromArenaLo(0x120, 32);
#ifndef __MWERKS__
                __builtin_memset(glyph->image, 0, 0x120); /* fn_8000D1F0 ORs the glyph into the block */
#endif
                fn_8000D1F0((char *)start, glyph->image, 0, 6, (s32 *)&width);
                DCStoreRange(glyph->image, 0x120);
                glyph->width = width;
                count++;
            }
            lbl_801A66EC = count;
        }
    }
    OSSetArenaHi(arena);
    fn_80006914(fn_8000691C);
    fn_80006AEC(0);
#undef arena
#undef stringIndex
#undef strings
#undef groupIndex
#undef group
#undef font
#undef start
#undef glyph
#undef count
#undef text
}
#endif

/* WARNING: compiler-diff device, not original code: without fp_contract off fn_8000659C differs by 44 instructions (the double text-layout arithmetic fuses to fmadd/fnmsub) */
#pragma fp_contract off
static inline u32 is_wide(u8 *str) {
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
    return (OSGetFontEncode() & 0xFFFF) == 1 && ((*str >> 7) & 1);
#else
    return (*str >> 7) & 1;
#endif
}

static inline s32 get_text_width(u8 *str) {
    s32 width = 0;
    u32 code;
    FontGlyph *glyph;

    while (*str != 0) {
        if (strcmp((char *)str, lbl_801A63F0) == 0) {
            break;
        }
        if (strcmp((char *)str, lbl_801A63F4) == 0) {
            break;
        }
        if (is_wide(str)) {
            code = *(u16 *)str;
            str += 2;
        } else {
            code = *str;
            str += 1;
        }
        if (code == 0x20) {
            width += SPACE_WIDTH;
            continue;
        }
        glyph = find_glyph(code);
        if (glyph != NULL) {
            width += glyph->width;
        }
    }
    return width;
}

#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
extern u32 lbl_801A66B4;

/* PAL-only (retail fn_800067B0): the message is picked from the table of the game language (lbl_801A66B4, set by the language screen) */
void fn_800067B0(s32 msg) {
    StringGroup *group;
    s32 i;

    fn_80007B68();
    if ((s32)lbl_801A66B4 >= 0 && (s32)lbl_801A66B4 <= 4) {
        lbl_801A66F4 = pal_disc_messages[lbl_801A66B4];
        lbl_801A66F0 = 6;
    }
    if (msg >= 0) {
        fn_80005EDC();
        group = &lbl_801A66F4[msg];
        for (i = 0; i < group->numStrings; i++) {
            fn_800060D8(320.0 - 0.5 * get_text_width(group->lines[i]),
                        240.0 - 0.5 * (24.0 * group->numStrings) + 24.0 * i,
                        10.0f, group->lines[i]);
        }
    }
    fn_8006FDEC();
    fn_8006FEFC();
    fn_8006FD1C();
}
#define show_message fn_800067B0
#else
static inline void show_message(s32 msg) {
    StringGroup *group;
    s32 i;

    fn_80007B68();
    if (msg >= 0) {
        fn_80005EDC();
        group = &lbl_801A66F4[msg];
        for (i = 0; i < group->numStrings; i++) {
            fn_800060D8(320.0 - 0.5 * get_text_width(group->lines[i]),
                        240.0 - 0.5 * (24.0 * group->numStrings) + 24.0 * i,
                        10.0f, group->lines[i]);
        }
    }
    fn_8006FDEC();
    fn_8006FEFC();
    fn_8006FD1C();
}
#endif

static inline BOOL is_done(s32 status, s32 shown) {
    if (status == 0) {
        return TRUE;
    }
    if (!shown && status == 1) {
        return TRUE;
    }
    return FALSE;
}

void fn_8000659C(void) {
    s32 status;
    s32 shown;
    s32 msg;

    if (lbl_801A66DC != NULL && lbl_801A66DC() != 0) {
        return;
    }
    msg = -1;
    shown = 0;
    do {
        status = DVDGetDriveStatus();
        if (status != -1) {
#if !defined(VERSION_GFZJ01)
            lbl_801A66D8 = 1;
#endif
            lbl_801A66E0();
#if !defined(VERSION_GFZJ01)
            lbl_801A66D8 = 0;
#endif
        }
        switch (status) {
        case 4:
            msg = 1;
            break;
        case 5:
            msg = 0;
            break;
        case 6:
            msg = 2;
            break;
        case 11:
            msg = 3;
            break;
        case -1:
            msg = 4;
            break;
        default:
            if (shown) {
                msg = 5;
            }
            break;
        case 0:
            msg = -1;
            break;
        }
        if (msg >= 0) {
            if (!shown) {
                if (lbl_801A66E8 != NULL) {
                    lbl_801A66E8();
                }
                shown = 1;
            }
            show_message(msg);
        }
    } while (!is_done(status, shown));
    if (shown && lbl_801A66E4 != NULL) {
        lbl_801A66E4();
    }
}
#pragma fp_contract reset

void (*fn_800068F4(void (*value)(void)))(void) {
    void (*old_value)(void) = lbl_801A66E8;
    lbl_801A66E8 = value;
    return old_value;
}

void (*fn_80006904(void (*arg0)(void)))(void) {
    void (*v0)(void) = lbl_801A66E4;
    lbl_801A66E4 = arg0;
    return v0;
}

void fn_80006914(void (*arg0)(void)) {
    lbl_801A66E0 = arg0;
}

void fn_8000691C(void) {
    RecC sp30[4];
    Rec8 sp8[4];
    RecC *p;
    u32 j;
    u32 i;
    u32 n;
    f64 d;

    PADRead(sp30);
    fn_8006B470(sp8);

    p = sp30;
    for (j = 0; j < 4; j++) {
        if (sp8[j].unk09 != -1) {
            p[j].unk00 = sp8[j].unk00;
            p[j].unk0A = 0;
        }
    }
    for (j = 0; j < 4; j++) {
        if (p[j].unk0A == -3) {
            p[j].unk00 = 0;
        }
    }

    if (lbl_801A66DA == 1 && fn_8000F5F0() == 0) {
        lbl_801A66D9 = 255;
    }
    if (fn_8000F5F0() != 0) {
        lbl_801A66DA = 1;
    }

    d = lbl_801A66D9;
    if (d > lbl_801A6EF8) {
        VIWaitForRetrace();
        VISetBlack(1);
        fn_8006FFCC(0);
        fn_8006FDEC();
        fn_8006FEFC();
        OSResetSystem(0, 0, 0);
    }

    n = 0;
    for (i = 4; i != 0; i--) {
        if ((p->unk00 & 0x1600) == 0x1600) {
            lbl_801A66D9++;
            break;
        }
        p++;
        n++;
    }
    if (n == 4) {
        lbl_801A66D9 = 0;
    }
}

void fn_80006AEC(s32 (*arg0)(void)) {
    lbl_801A66DC = arg0;
}

#if !defined(VERSION_GFZJ01)
u8 fn_80006AF4(void) {
    return lbl_801A66D8;
}
#elif !defined(__MWERKS__)
/* JP host: the retail JP executable has no fn_80006AF4, but reset.c (no JP C: the port links the USA object) calls it. The flag it
 * returns is never written in the JP code (the two stores of fn_8000659C are compiled out), so there is nothing to read. */
u8 fn_80006AF4(void) {
    return 0;
}
#endif

void fn_80006AFC(void) {
    strcpy((char *)lbl_8015BD40, lbl_801A63F8);
    fn_80006B30(0);
}

void fn_80006B30(void (*func)(void)) {
    lbl_801A6708[0] = (uptr)(func != 0 ? func : (void (*)(void))fn_80006B4C);
}
