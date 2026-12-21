/* PAL (GFZP01) code-only regional fragments of rel/customize/toolkit.c: the USA blocks of the functions whose PAL retail code is the same; file-scope data
   definitions are extern declarations (the data stays the retail one), symbol names are PAL's. USA does not build this file. */
#include "types.h"
/* a block compiled without this prologue (noprologue) keeps its own caller-side prototypes; the whole file does not */
#define TOOLKIT_C_PROLOGUE
#include "rel/customize/globals.h"
#include "rel/customize/toolkit.h"
#include "rel/customize/editor.h"
#include "font.h"
#include "fzgx_endian.h"
struct fn_3_1A1D8_lbl_1_bss_9F8_0_E20 {
    u8 pad_0[0x10];
    u16 unk_10;
    u8 pad_12[0x2];
};
struct fn_3_1A1D8_lbl_1_bss_9F8 {
    struct fn_3_1A1D8_lbl_1_bss_9F8_0_E20 unk_0[1];
};
typedef struct {
    u8 pad_0[0x8];
    u16 unk_8;
    u8 pad_A[0x6];
    u16 unk_10;
    u16 unk_12;
} PadInput;
#include "fzgx_emb_texel.h"
typedef struct { u32 rgba; } LineColor;
extern u32 lbl_801A6410;
extern void *fn_1_45D0(int heap, s32 size, const char *file, int line);
extern const FontDrawPacket lbl_1_rodata_26F8;
extern void fn_1_49410(void);
extern void fn_1_495B0(u32 value);
extern void fn_1_495C8(u8 value);
extern void fn_1_496FC(f32 value1, f32 value2);
extern void fn_1_4954C(f32 value);
extern void fn_1_49590(f32 value);
extern void fn_1_4955C(f32 value1, f32 value2);
extern void fn_1_50A90(void *arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4);
extern s8 fn_1_A5DC4(void);
extern s32 fn_1_4FC50(const FontDrawPacket *obj, u32 format, u16 width, u16 height, void *pixels);
extern f32 lbl_8006D188(u32);
extern u8 fn_3_19C94(void);
extern u8 *fn_3_14074(void);
extern u32 lbl_3_bss_A1798;
extern s32 lbl_801A66B4[1];
extern uptr fn_3_1402C(u8 index);
extern u32 fn_3_14064(void);
extern void fn_3_146BC(u32 unused);
extern void fn_1_46B4(int heap, void *ptr, const char *file, int line);
extern void fn_3_1ABD8(void *arg0, s16 x1, s16 y1, s16 x2, s16 y2, u32 *value);
extern void fn_3_1B130(void *data, s16 x, s16 y, EmbColor color);
extern EmbTexel fn_3_149AC(u8 *data, s16 x, s16 y);
extern EmbTexel fn_3_19F7C(void *data, s16 x, s16 y);
extern void fn_3_1BA20(void *, s16, s16, s16, s16, s32 *);
extern void fn_3_1BF08(void *data, s16 x1, s16 y1, s16 x2, s16 y2, u32 *color);
extern void fn_3_BD98(void);
extern void fn_3_BEF0(void);
extern void fn_3_BE88(void);
extern void fn_3_156A8(void);
extern PadInput lbl_1_bss_9F8[];
extern void fn_3_15240(u8 *canvas, s16 x0, s16 y0, u16 n, s16 x1, s16 y1);
extern void fn_3_1AB34(void *obj, s16 start, s16 base, u32 *items);
extern u32 fn_3_17820(void);
extern void fn_3_1ADA4(void *canvas, s32 left, s16 top, s16 right, s16 bottom);
extern void fn_3_1AE40(void *arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4);
extern void fn_3_1AEE4(void *data, u32 x1, u32 y1, u32 x2, u32 y2);
extern void fn_3_1B008(void *data, u32 x1, u32 y1, u32 x2, u32 y2);
extern void fn_3_BE10(void);
extern void fn_3_1445C(void);
extern void fn_80008BA8(void *dst, void *src, u32 size);
extern s32 memcmp(uptr arg0, uptr arg1, u32 arg2);
extern void fn_3_141A8(u32 flags);
extern u8 fn_3_1441C(void);
extern u8 fn_3_1443C(void);
extern void fn_3_1B4BC(void *dst, s16 x0, s16 y0, s16 x1, s16 y1, LineColor *color);
extern void fn_3_14E18(u8 *canvas, s16 x0, s16 y0, s16 x1, s16 y1);
extern void fn_3_14794(void *, u32, u32, u32 *);
extern void fn_3_146C0(u8 *canvas, s16 x, s16 y, s16 n, EmbColor *color);
extern void fn_80008BEC(void *dest, int value, u32 size);
extern void fn_3_19CA4(void);
extern void fn_3_19CCC(void);
extern void fn_1_A2D84(u32 arg0);
extern void fn_3_19CB8(void);
extern void fn_3_15620(void);
extern void fn_3_1560C(void);
extern void fn_3_14008(void);
extern uptr fn_3_1401C(void);
extern void fn_3_152BC(u8 *, s16, s16, s16, s16, void *);
extern f32 lbl_8006D118(f32, f32 *);
extern void fn_3_1ACE4(void *data, s32 first_a, s32 second_a, s32 first_b, s32 second_b, u32 *values);
/* The objects this TU defines, in retail order: MWCC places initialised objects in .data in definition order and a
 * string literal where it first appears, so these come before the code. */
struct Fn319D88Object;
struct Fn319DC8Object;
struct Fn319FE0Data;
struct Fn3_1A024Data;
struct fn_3_19D14_CustomizeData;
struct fn_3_19E40_CustomizeData;
struct fn_3_19EB8_CustomizeData;
struct fn_3_19EFC_CustomizeTool;
struct fn_3_19F40_CustomizeObject;
struct fn_3_19F9C_CustomizeTool;
extern void fn_3_19D14(struct fn_3_19D14_CustomizeData *data);
extern void fn_3_19D88(struct Fn319D88Object *object);
extern void fn_3_19F40(struct fn_3_19F40_CustomizeObject *self);
extern void fn_3_19F9C(struct fn_3_19F9C_CustomizeTool *tool);
extern void fn_3_19FE0(struct Fn319FE0Data *data);
extern void fn_3_19EB8(struct fn_3_19EB8_CustomizeData *self);
extern void fn_3_1A1B8(void);
extern void fn_3_1A024(struct Fn3_1A024Data *data);
extern void fn_3_19EFC(struct fn_3_19EFC_CustomizeTool *self);
extern void fn_3_19E40(struct fn_3_19E40_CustomizeData *self);
extern void fn_3_19DC8(struct Fn319DC8Object *object);
extern void fn_3_1A648(void);
extern void fn_3_1A488(void);
extern u32 fn_3_1A1D8(void);
extern void fn_3_1A264(u32 arg0);
extern void fn_3_1A0F4(u8 *arg0);
extern void fn_3_1A068(void);
extern void fn_3_1A2EC(void);
#ifdef __MWERKS__
#define FZGX_DATA_3618_ROWS 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x86U, 0x24U, 0x00U, 0x00U, 0x86U, 0x12U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x86U, 0x28U, 0x00U, 0x00U, 0x86U, 0x16U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U, 0x86U, 0x25U, 0x00U, 0x00U, 0x86U, 0x13U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x04U, 0x00U, 0x00U, 0x00U, 0x00U, 0x86U, 0x20U, 0x00U, 0x00U, 0x86U, 0x0EU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x00U, 0x86U, 0x31U, 0x00U, 0x00U, 0x86U, 0x1DU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x06U, 0x00U, 0x00U, 0x00U, 0x00U, 0x86U, 0x27U, 0x00U, 0x00U, 0x86U, 0x15U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x00U, 0x00U, 0x00U, 0x86U, 0x21U, 0x00U, 0x00U, 0x86U, 0x0FU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x08U, 0x00U, 0x00U, 0x00U, 0x00U, 0x86U, 0x32U, 0x00U, 0x00U, 0x86U, 0x1EU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x09U, 0x00U, 0x00U, 0x00U, 0x00U, 0x86U, 0x2EU, 0x00U, 0x00U, 0x86U, 0x1AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x0AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x86U, 0x2DU, 0x00U, 0x00U, 0x86U, 0x19U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x0BU, 0x00U, 0x00U, 0x00U, 0x00U, 0x86U, 0x2FU, 0x00U, 0x00U, 0x86U, 0x1BU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x0CU, 0x00U, 0x00U, 0x00U, 0x00U, 0x86U, 0x22U, 0x00U, 0x00U, 0x86U, 0x10U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x0DU, 0x00U, 0x00U, 0x00U, 0x00U, 0x86U, 0x33U, 0x00U, 0x00U, 0x86U, 0x1FU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x0EU, 0x00U, 0x00U, 0x00U, 0x00U, 0x86U, 0x2CU, 0x00U, 0x00U, 0x86U, 0x18U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x0FU, 0x00U, 0x00U, 0x00U, 0x00U, 0x86U, 0x26U, 0x00U, 0x00U, 0x86U, 0x14U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x10U, 0x00U, 0x00U, 0x00U, 0x00U, 0x86U, 0x30U, 0x00U, 0x00U, 0x86U, 0x1CU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x11U, 0x00U, 0x00U, 0x00U, 0x00U, 0x86U, 0x23U, 0x00U, 0x00U, 0x86U, 0x11U, 0x00U, 0x00U, 0x00U, 0x00U
#else
/* retail bytes are big-endian; the rows are read through u16/u32 views, so the port stores them natively */
#define FZGX_DATA_3618_ROWS 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x24U, 0x86U, 0x00U, 0x00U, 0x12U, 0x86U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x28U, 0x86U, 0x00U, 0x00U, 0x16U, 0x86U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x25U, 0x86U, 0x00U, 0x00U, 0x13U, 0x86U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x04U, 0x00U, 0x00U, 0x00U, 0x20U, 0x86U, 0x00U, 0x00U, 0x0EU, 0x86U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x31U, 0x86U, 0x00U, 0x00U, 0x1DU, 0x86U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x06U, 0x00U, 0x00U, 0x00U, 0x27U, 0x86U, 0x00U, 0x00U, 0x15U, 0x86U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x00U, 0x00U, 0x21U, 0x86U, 0x00U, 0x00U, 0x0FU, 0x86U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x08U, 0x00U, 0x00U, 0x00U, 0x32U, 0x86U, 0x00U, 0x00U, 0x1EU, 0x86U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x09U, 0x00U, 0x00U, 0x00U, 0x2EU, 0x86U, 0x00U, 0x00U, 0x1AU, 0x86U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x0AU, 0x00U, 0x00U, 0x00U, 0x2DU, 0x86U, 0x00U, 0x00U, 0x19U, 0x86U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x0BU, 0x00U, 0x00U, 0x00U, 0x2FU, 0x86U, 0x00U, 0x00U, 0x1BU, 0x86U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x0CU, 0x00U, 0x00U, 0x00U, 0x22U, 0x86U, 0x00U, 0x00U, 0x10U, 0x86U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x0DU, 0x00U, 0x00U, 0x00U, 0x33U, 0x86U, 0x00U, 0x00U, 0x1FU, 0x86U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x0EU, 0x00U, 0x00U, 0x00U, 0x2CU, 0x86U, 0x00U, 0x00U, 0x18U, 0x86U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x0FU, 0x00U, 0x00U, 0x00U, 0x26U, 0x86U, 0x00U, 0x00U, 0x14U, 0x86U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x10U, 0x00U, 0x00U, 0x00U, 0x30U, 0x86U, 0x00U, 0x00U, 0x1CU, 0x86U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x11U, 0x00U, 0x00U, 0x00U, 0x23U, 0x86U, 0x00U, 0x00U, 0x11U, 0x86U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U
#endif
Obj_3_data_3618 lbl_3_data_3618 = {
    {0x00U, 0x00U, 0x00U, 0x00U},
    0x00008629U,
    0x00008617U,
    0x0000U,
    {FZGX_DATA_3618_ROWS}
};
extern void (*lbl_3_data_3738[18])(void);
u8 fzgx_gap_lbl_3_data_3A3C[72] = {1};  /* stands for the strings / literals the other functions of the TU put here */
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
/* PAL's own text tables (host-only; retail lbl_3_data_6848 and lbl_3_data_6BE8 at +0x18 / +0x8, read by the PAL twin of fn_3_18960 with the same 24-byte
   rows and the language index scaled by 4): the languages in the order English, German, French, Spanish, Italian, Japanese. USA leaves four of the six
   cells empty; the bytes are the PAL retail strings (Latin-1, Shift-JIS for the sixth column). */
char *lbl_3_data_3A3C[18][6] = {
    {"Draw", "Zeichnen", "Dessiner", "Dibujar", "Disegna", "\223_\202\360\225`\202\253\202\334\202\267"},
    {"Erase", "L\366schen", "Effacer", "Borrar", "Cancella", "\223_\202\360\217\301\202\265\202\334\202\267"},
    {"Fill", "Ausf\374llen", "Remplir", "Rellenar", "Riempi", "\202\312\202\350\202\302\202\324\202\265\202\334\202\267"},
    {"Draw a Line", "Linie zeichnen", "Tracer une ligne", "Dibujar una l\355nea", "Disegna una linea", "\220\374\202\360\210\370\202\253\202\334\202\267"},
    {"Draw a Circle", "Kreis zeichnen", "Tracer un cercle", "Dibujar un c\355rculo", "Disegna un cerchio", "\211~\202\360\202\251\202\253\202\334\202\267"},
    {"Draw a Rectangle", "Rechteck zeichnen", "Tracer un rectangle", "Dibujar un rect\341ngulo", "Disegna un rettangolo", "\216l\212p\214`\202\360\202\251\202\253\202\334\202\267"},
    {"Enlarge the Edit Screen", "Entwurfsfenster vergr\366\337ern", "Agrandir l'\351cran de l'\351diteur", "Acercar pantalla", "Zooma sulla finestra di lavoro", "\203G\203f\203B\203b\203g\211\346\226\312\202\360\212g\221\345\202\265\202\334\202\267"},
    {"Draw and Fill a Circle", "Kreis zeichnen und ausf\374llen", "Tracer et remplir un cercle", "Dibujar y rellenar un c\355rculo", "Disegna e Riempi un cerchio", "\211~\202\360\202\251\202\242\202\304\202\312\202\350\202\302\202\324\202\265\202\334\202\267"},
    {"Draw and Fill a Rectangle", "Rechteck zeichnen und ausf\374llen", "Tracer et remplir un rectangle", "Dibujar y rellenar un rect\341ngulo", "Disegna e Riempi un rettangolo", "\216l\212p\214`\202\360\202\251\202\242\202\304\202\312\202\350\202\302\202\324\202\265\202\334\202\267"},
    {"Rotate Emblem", "Abzeichen drehen", "Pivoter l'embl\350me", "Girar el escudo", "Ruota simbolo", "\203G\203\223\203u\203\214\203\200\202\360\211\361\223]\202\265\202\334\202\267"},
    {"Invert Emblem", "Abzeichen umdrehen", "Inverser l'embl\350me", "Invertir escudo", "Rovescia simbolo", "\203G\203\223\203u\203\214\203\200\202\360\224\275\223]\202\265\202\334\202\267"},
    {"Load a Sample", "Beispiel laden", "Charger un embl\350me original", "Cargar una muestra", "Carica un campione", "\203T\203\223\203v\203\213\202\360\203\215\201[\203h\202\265\202\334\202\267"},
    {"Clear Emblem", "Abzeichen l\366schen", "Effacer l'embl\350me", "Borrar escudo", "Cancella simbolo", "\203G\203\223\203u\203\214\203\200\202\360\217\301\202\265\202\334\202\267"},
    {"Undo Operation", "R\374ckg\344ngig machen", "Annuler l'op\351ration", "Deshacer", "Annulla operazione", "\221\200\215\354\202\360\216\346\202\350\217\301\202\265\202\334\202\267"},
    {"Redo Operation", "Neu", "Refaire l'op\351ration", "Rehacer", "Ripeti operazione", "\221\200\215\354\216\346\202\350\217\301\202\265\202\360\226\337\202\265\202\334\202\267"},
    {"Load Emblem", "Abzeichen laden", "Charger un embl\350me", "Cargar escudo", "Carica simbolo", "\203G\203\223\203u\203\214\203\200\202\360\203\215\201[\203h\202\265\202\334\202\267"},
    {"Save Emblem", "Abzeichen speichern", "Sauvegarder l'embl\350me", "Guardar escudo", "Salva simbolo", "\203G\203\223\203u\203\214\203\200\202\360\203Z\201[\203u\202\265\202\334\202\267"},
    {"Close the Editor", "Editor schlie\337en", "Quitter l'\351diteur", "Cerrar el editor", "Esci dall'Editor", "\203G\203f\203B\203^\202\360\217I\227\271\202\265\202\334\202\267"}
};

char *lbl_3_data_3C9C[5][6] = {
    {"Is it OK to quit?", "Editor verlassen?", "Voulez-vous vraiment quitter?", "\277Quieres salir?", "Uscire?", "\217I\227\271\202\265\202\304\202\340\202\346\202\353\202\265\202\242\202\305\202\267\202\251\201H"},
    {"OK to erase the emblem?", "Abzeichen l\366schen?", "Voulez-vous effacer l'embl\350me?", "\277Quieres borrar el escudo?", "Cancellare simbolo?", "\203G\203\223\203u\203\214\203\200\202\360\217\301\202\265\202\304\202\346\202\353\202\265\202\242\202\305\202\267\202\251\201H"},
    {"Load a sample?", "Beispiel laden?", "Voulez-vous charger cet embl\350me?", "\277Quieres cargar una muestra?", "Carica un campione?", "\203T\203\223\203v\203\213\202\360\203\215\201[\203h\202\265\202\334\202\267\202\251\201H"},
    {"YES", "JA", "OUI", "S\315", "S\315", "\202\315\202\242"},
    {"NO", "NEIN", "NON", "NO", "NO", "\202\242\202\242\202\246"}
};
#else
char *lbl_3_data_3A3C[18][6] = {
    {"Draw", "", "", "", "", "\223_\202\360\202\251\202\253\202\334\202\267"},
    {"Erase", "", "", "", "", "\223_\202\360\217\301\202\265\202\334\202\267"},
    {"Fill", "", "", "", "", "\202\312\202\350\202\302\202\324\202\265\202\334\202\267"},
    {"Draw a Line", "", "", "", "", "\220\374\202\360\210\370\202\253\202\334\202\267"},
    {"Draw a Circle", "", "", "", "", "\211~\202\360\202\251\202\253\202\334\202\267"},
    {"Draw a Rectangle", "", "", "", "", "\216l\212p\214`\202\360\202\251\202\253\202\334\202\267"},
    {"Enlarge the Edit Screen", "", "", "", "", "\203G\203f\203B\203b\203g\211\346\226\312\202\360\212g\221\345\202\265\202\334\202\267"},
    {"Draw and Fill a Circle", "", "", "", "", "\211~\202\360\202\251\202\242\202\304\202\312\202\350\202\302\202\324\202\265\202\334\202\267"},
    {"Draw and Fill a Rectangle", "", "", "", "", "\216l\212p\214`\202\360\202\251\202\242\202\304\202\312\202\350\202\302\202\324\202\265\202\334\202\267"},
    {"Rotate Emblem", "", "", "", "", "\203G\203\223\203u\203\214\203\200\202\360\211\361\223]\202\265\202\334\202\267"},
    {"Invert Emblem", "", "", "", "", "\203G\203\223\203u\203\214\203\200\202\360\224\275\223]\202\265\202\334\202\267"},
    {"Load a Sample", "", "", "", "", "\203T\203\223\203v\203\213\202\360\203\215\201[\203h\202\265\202\334\202\267"},
    {"Clear Emblem", "", "", "", "", "\203G\203\223\203u\203\214\203\200\202\360\217\301\202\265\202\334\202\267"},
    {"Undo Operation", "", "", "", "", "\221\200\215\354\202\360\216\346\202\350\217\301\202\265\202\334\202\267"},
    {"Redo Operation", "", "", "", "", "\221\200\215\354\216\346\202\350\217\301\202\265\202\360\226\337\202\265\202\334\202\267"},
    {"Load Emblem", "", "", "", "", "\203G\203\223\203u\203\214\203\200\202\360\203\215\201[\203h\202\265\202\334\202\267"},
    {"Save Emblem", "", "", "", "", "\203G\203\223\203u\203\214\203\200\202\360\203Z\201[\203u\202\265\202\334\202\267"},
    {"Close the Editor", "", "", "", "", "\203G\203f\203B\203^\202\360\217I\227\271\202\265\202\334\202\267"}
};
char *lbl_3_data_3C9C[5][6] = {
    {"Is it OK to quit\077", "", "", "", "", "\217I\227\271\202\265\202\304\202\340\202\346\202\353\202\265\202\242\202\305\202\267\202\251\201H"},
    {"OK to erase the emblem\077", "", "", "", "", "\203G\203\223\203u\203\214\203\200\202\360\217\301\202\265\202\304\202\346\202\353\202\265\202\242\202\305\202\267\202\251\201H"},
    {"Load a sample\077", "", "", "", "", "\203T\203\223\203v\203\213\202\360\203\215\201[\203h\202\265\202\334\202\267\202\251\201H"},
    {"YES", "", "", "", "", "\202\315\202\242"},
    {"NO", "", "", "", "", "\202\242\202\242\202\246"}
};
#endif
extern Obj_3_bss_A2438 lbl_3_bss_A2438;
extern uptr lbl_3_bss_A2454;
extern u8 lbl_3_bss_A2458;
#ifndef __MWERKS__
/* The PAL/JP fragments (toolkit_regional.c) still name retail objects that MWCC lays out inside this unit (a string
 * literal, two rodata images): the host keeps them as the data imports defined them. */
const f32 lbl_3_rodata_740 = 0.0f;
const u32 lbl_3_rodata_744[9] = {
    0x00000000U, 0x00000000U, 0xBF800000U, 0x3FE00000U, 0x00000000U, 0x40000000U, 0xC0000000U, 0xC0800000U, 0x40800000U
};
u8 lbl_3_data_3D14[0x3C] = {
    0x74U, 0x6FU, 0x6FU, 0x6CU, 0x6BU, 0x69U, 0x74U, 0x2EU, 0x63U, 0x00U, 0x00U, 0x00U, 0x25U, 0x73U, 0x0AU, 0x00U, 0x2FU, 0x62U, 0x63U, 0x66U, 0x66U, 0x66U, 0x66U, 0x66U, 0x66U, 0x2FU, 0x00U, 0x00U, 0x2FU, 0x62U, 0x63U, 0x66U, 0x66U, 0x66U, 0x32U, 0x30U, 0x30U, 0x2FU, 0x00U, 0x00U, 0x25U, 0x73U, 0x25U, 0x73U, 0x25U, 0x73U, 0x20U, 0x20U, 0x20U, 0x25U, 0x73U, 0x25U, 0x73U, 0x25U, 0x73U, 0x0AU, 0x00U, 0x00U, 0x00U, 0x00U
};
#endif

static inline void InitCustomizeState(Obj_3_bss_A2438 *p);
void fn_3_1857C(void);
typedef struct {
    u32 flags;
    u8 pad_4[0x18];
    u8 unk_1C;
} EditorObj;
typedef struct {
    u8 unk_0;
    u8 pad_1[0x3];
    u32 unk_4;
    u32 unk_8;
    u8 unk_C;
    u8 unk_D;
    u8 unk_E;
    u8 unk_F;
    u8 unk_10;
} EditorState;
typedef struct {
    u16 unk_0;
    u8 pad_2[0xE];
} MenuEntry;
typedef void (*EditorHandler)(EditorObj *); /* pressed / repeat button words of the current pad slot (0x14-byte rows) */
#define PAD_PRESS() ((&lbl_1_bss_9F8[0].unk_10)[(*((EditorState *)&lbl_3_bss_A2438)).unk_0 * 10])
#define PAD_REPEAT() (lbl_1_bss_9F8[(*((EditorState *)&lbl_3_bss_A2438)).unk_0].unk_12)
#define BIT(word, n) (((word) >> (n)) & 1)
#define ENTRY_IN(e, lo, hi) ((u8)((e) - (lo)) <= (hi) - (lo))
void fn_3_18614(void);
#undef PAD_PRESS
#undef PAD_REPEAT
#undef BIT
#undef ENTRY_IN
#define lbl_801A66B4 (*lbl_801A66B4)
typedef struct { u32 id; u32 image; u32 image2; u16 fade_values[1]; u16 pad; } Tool;
#define fade fade_values[0]
inline int clamp(int v, int max);
inline void fade_set(u16 *value, int updated);
#define fade_add(value, delta) fade_set(value, *(value) + (delta))
typedef struct { char *line[6]; } MessageRow;
void fn_3_18960(u32 arg0);
#undef lbl_801A66B4
#undef fade
#undef fade_add
void fn_3_19C50(void);
u8 fn_3_19C94(void);
void fn_3_19CA4(void);
void fn_3_19CB8(void);
void fn_3_19CCC(void);
u32 fn_3_19CE0(void);
typedef struct fn_3_19D14_CustomizeData {
    u8 _pad08[0x08];
    u32 value_08;
    u8 _pad0c[0x04];
    s16 value_10;
    s16 value_12;
    u8 _pad14[0x0c];
    void *value_20;
} fn_3_19D14_CustomizeData;
void fn_3_19D14(fn_3_19D14_CustomizeData *data);
void fn_3_19D50(void);
typedef struct Fn319D88Object {
    u8 pad_00[0x10];
    s16 value_10;
    s16 value_12;
    u8 pad_14[0x0c];
    void *value_20;
} Fn319D88Object;
void fn_3_19D88(Fn319D88Object *object);
typedef struct Fn319DC8Object {
    u8 pad_00[0x04];
    u32 flags_04;
    u32 value_08;
    u8 pad_0c[0x14];
    void *value_20;
} Fn319DC8Object;
void fn_3_19DC8(Fn319DC8Object *object);
typedef struct fn_3_19E40_CustomizeData {
    u32 unk_00[2];
    u32 unk_08;
    u8 pad_0c[0x14];
    void *unk_20;
} fn_3_19E40_CustomizeData;
void fn_3_19E40(fn_3_19E40_CustomizeData *self);
typedef struct fn_3_19EB8_CustomizeData {
    u32 unk_00[2];
    u32 unk_08;
    s16 unk_0c;
    s16 unk_0e;
    s16 unk_10;
    s16 unk_12;
    u8 unk_14[0x0c];
    void *unk_20;
} fn_3_19EB8_CustomizeData;
void fn_3_19EB8(fn_3_19EB8_CustomizeData *self);
typedef struct fn_3_19EFC_CustomizeTool {
    u8 unk00[8];
    u32 unk08;
    s16 unk0c;
    s16 unk0e;
    s16 unk10;
    s16 unk12;
    u8 unk14[12];
    void *unk20;
} fn_3_19EFC_CustomizeTool;
void fn_3_19EFC(fn_3_19EFC_CustomizeTool *self);
typedef struct fn_3_19F40_CustomizeObject {
    u8 pad08[8];
    u32 value08;
    u8 pad0c[4];
    s16 value10;
    s16 value12;
    u8 pad14[12];
    void *value20;
} fn_3_19F40_CustomizeObject;
void fn_3_19F40(fn_3_19F40_CustomizeObject *self);
EmbTexel fn_3_19F7C(void *data, s16 x, s16 y);
typedef struct fn_3_19F9C_CustomizeTool {
    u8 pad00[8];
    u32 value08;
    s16 value0c;
    s16 value0e;
    s16 value10;
    s16 value12;
    u8 pad14[12];
    void *value20;
} fn_3_19F9C_CustomizeTool;
void fn_3_19F9C(fn_3_19F9C_CustomizeTool *tool);
typedef struct Fn319FE0Data {
    u8 _pad0[0x8];
    s32 value;
    s16 x;
    s16 y;
    s16 z;
    s16 w;
    u8 _pad14[0xC];
    void *target;
} Fn319FE0Data;
void fn_3_19FE0(Fn319FE0Data *data);
typedef struct Fn3_1A024Data {
    u8 pad_00[8];
    u32 value_08;
    s16 value_0c;
    s16 value_0e;
    s16 value_10;
    s16 value_12;
    u8 pad_14[12];
    void *value_20;
} Fn3_1A024Data;
void fn_3_1A024(Fn3_1A024Data *data);
void fn_3_1A068(void);
void fn_3_1A0F4(u8 *arg0);
void fn_3_1A1B8(void);
struct fn_3_1A1D8_lbl_3_bss_A2438 {
    u8 unk_0;
    u8 pad_1[0x3];
    u32 unk_4;
    u8 pad_8[0x6];
    u8 unk_E;
};
u32 fn_3_1A1D8(void);
void fn_3_1A264(u32 arg0);
typedef struct {
    u16 flags;
    u8 pad[18];
} fn_3_1A2EC_CustomizeEntry;
struct fn_3_1A2EC_QView {
    u8 unk_0;
    u8 pad_1[0x3];
    u32 unk_4;
    u32 unk_8;
    u8 pad_C[0x2];
    u8 unk_E;
    u8 pad_F[0x1];
    u8 unk_10;
};
void fn_3_1A2EC(void);
struct fn_3_1A488_lbl_1_bss_9F8_8_E20 {
    u16 unk_0;
    u8 pad_2[0x12];
};
struct fn_3_1A488_lbl_1_bss_9F8 {
    u8 pad_0[0x8];
    struct fn_3_1A488_lbl_1_bss_9F8_8_E20 unk_8[1];
};
void fn_3_1A488(void);
struct fn_3_1A648_lbl_1_bss_9F8_8_E20 {
    u16 unk_0;
    u8 pad_2[0x12];
};
struct fn_3_1A648_lbl_1_bss_9F8 {
    u8 pad_0[0x8];
    struct fn_3_1A648_lbl_1_bss_9F8_8_E20 unk_8[1];
};
void fn_3_1A648(void);
void fn_3_1AB34(void *obj, s16 start, s16 base, u32 *items);
void fn_3_1ABD8(void *arg0, s16 x1, s16 y1, s16 x2, s16 y2, u32 *value);
#include "types.h"
#if defined(__MWERKS__) && !defined(TOOLKIT_C_PROLOGUE)
extern void fn_3_15240(void *, s32, s16, u16, s32, s16);
#endif
void fn_3_1ACE4(void *data, s32 first_a, s32 second_a, s32 first_b, s32 second_b,
                u32 *values);
void fn_3_1ADA4(void *canvas, s32 left, s16 top, s16 right, s16 bottom);
void fn_3_1AE40(void *arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4);
#include "types.h"
#include "rel/customize/globals.h"
#include "rel/customize/toolkit.h"
#include "fzgx_emb_texel.h"
void fn_3_1AEE4(void *data, u32 x1, u32 y1, u32 x2, u32 y2);
#include "types.h"
#include "rel/customize/globals.h"
#include "rel/customize/toolkit.h"
#include "fzgx_emb_texel.h"
void fn_3_1B008(void *data, u32 x1, u32 y1, u32 x2, u32 y2);
void fn_3_1B130(void *data, s16 x, s16 y, EmbColor color);
inline void line_point(void *dst, s16 x, s16 y, LineColor color);
void fn_3_1B4BC(void *dst, s16 x0, s16 y0, s16 x1, s16 y1, LineColor *color);
#ifndef GAME_VEC3_H
#define GAME_VEC3_H
typedef struct Vec3f {
    f32 x, y, z;
} Vec3f;
#endif  // GAME_VEC3_H
typedef struct { u32 value; } DrawColor;
inline void draw(void *obj, s16 start, s16 base, DrawColor *items);
void fn_3_1BA20(void *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s32 *arg5);
void fn_3_1BF08(void *data, s16 x1, s16 y1, s16 x2, s16 y2, u32 *color);
/* .bss objects in retail address order */
#pragma section RX ".fzgxpool"
Obj_3_bss_A2438 lbl_3_bss_A2438;
uptr lbl_3_bss_A2454;
u8 lbl_3_bss_A2458;
__declspec(section ".fzgxpool") static void fzgx_bss_layout_0(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&lbl_3_bss_A2438;
    s = *(u8 *)&lbl_3_bss_A2454;
    s = *(u8 *)&lbl_3_bss_A2458;
}

/* fzgx:begin fn_3_1857C */
static inline void InitCustomizeState(Obj_3_bss_A2438 *p) {
    p->unk_4 = 0x80000000;
    p->unk_C = 2;
    p->unk_12 = 0;
    p->unk_14 = 0;
    p->unk_15 = 0;
    p->unk_D = 0;
    p->unk_E = 0;
    p->unk_F = 0;
    p->unk_10 = 0;
    p->unk_18 = 0;
    p->unk_1A = 0;
}
void fn_3_1857C(void) {
    InitCustomizeState(&lbl_3_bss_A2438);
    lbl_3_bss_A2438.unk_0 = 0;
    lbl_3_bss_A2454 = (uptr)fn_1_45D0(lbl_801A6410, 0x2000, "toolkit.c", 0x8d);
    lbl_3_bss_A2458 = 1;
}
/* fzgx:end fn_3_1857C */

/* fzgx:begin fn_3_19C50 */
void fn_3_19C50(void) {
    fn_1_46B4(lbl_801A6410, (void *)lbl_3_bss_A2454, "toolkit.c", 0x297);
}
/* fzgx:end fn_3_19C50 */

/* fzgx:begin fn_3_1A0F4 */
void fn_3_1A0F4(u8 *arg0) {
    if (lbl_3_bss_A2458 != 0) {
        fn_80008BA8((void *)lbl_3_bss_A2454, *(void **)(arg0 + 0x20), 0x2000);
        fn_3_BE10();
        lbl_3_bss_A2458 = 0;
    } else if ((*(s32 *)&lbl_3_bss_A179C) != 0) {
        fn_3_BEF0();
        lbl_3_bss_A2458 = 1;
        lbl_3_bss_A2438.unk_4 = 0x40000000;
        lbl_3_bss_A2438.unk_E = 0;
        lbl_3_bss_A179C = 0;
        if (memcmp(lbl_3_bss_A2454, *(uptr *)(arg0 + 0x20), 0x2000) != 0) {
            fn_3_1445C();
        }
    } else {
        fn_3_BE88();
    }
}
/* fzgx:end fn_3_1A0F4 */
