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

void (*lbl_3_data_3738[18])(void) = {
    (void (*)(void))fn_3_19D14,
    (void (*)(void))fn_3_19D88,
    (void (*)(void))fn_3_19F40,
    (void (*)(void))fn_3_19F9C,
    (void (*)(void))fn_3_19FE0,
    (void (*)(void))fn_3_19EB8,
    (void (*)(void))fn_3_1A1B8,
    (void (*)(void))fn_3_1A024,
    (void (*)(void))fn_3_19EFC,
    (void (*)(void))fn_3_19E40,
    (void (*)(void))fn_3_19DC8,
    (void (*)(void))fn_3_1A648,
    (void (*)(void))fn_3_1A488,
    (void (*)(void))fn_3_1A1D8,
    (void (*)(void))fn_3_1A264,
    (void (*)(void))fn_3_1A0F4,
    (void (*)(void))fn_3_1A068,
    (void (*)(void))fn_3_1A2EC
};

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

Obj_3_bss_A2438 lbl_3_bss_A2438;
uptr lbl_3_bss_A2454;
u8 lbl_3_bss_A2458;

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
    lbl_3_bss_A2454 = (uptr)fn_1_45D0(lbl_801A6410, 0x2000, "toolkit.c", 0x8C);
    lbl_3_bss_A2458 = 1;
}
/* fzgx:end fn_3_1857C */

/* fzgx:begin fn_3_18614 */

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

typedef void (*EditorHandler)(EditorObj *);

/* pressed / repeat button words of the current pad slot (0x14-byte rows) */
#define PAD_PRESS() ((&lbl_1_bss_9F8[0].unk_10)[(*((EditorState *)&lbl_3_bss_A2438)).unk_0 * 10])
#define PAD_REPEAT() (lbl_1_bss_9F8[(*((EditorState *)&lbl_3_bss_A2438)).unk_0].unk_12)
#define BIT(word, n) (((word) >> (n)) & 1)

/* entry is within [lo, hi] (unsigned byte range test) */
#define ENTRY_IN(e, lo, hi) ((u8)((e) - (lo)) <= (hi) - (lo))

#pragma opt_propagation off

void fn_3_18614(void) {
    EditorObj *obj;
    EditorState *st;
    s32 mode;
    u8 entry;
    u16 buttons;
    u16 *trig;

    obj = (EditorObj *)fn_3_14074();
    mode = fn_3_19C94();
    obj->unk_1C = mode;
    if ((*((EditorState *)&lbl_3_bss_A2438)).unk_4 & 0x20000000) {
        return;
    }
    switch (mode) {
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
        (((EditorHandler *)&lbl_3_data_3738))[mode](obj);
        return;
    default:
        break;
    }

    trig = &lbl_1_bss_9F8[0].unk_8;
    buttons = trig[(*((EditorState *)&lbl_3_bss_A2438)).unk_0 * 10];
    if (BIT(buttons, 8)) {
        fn_1_A2D84(0xA9150400);
        entry = (((MenuEntry *)&lbl_3_data_3618))[(*((EditorState *)&lbl_3_bss_A2438)).unk_F].unk_0;
        (*((EditorState *)&lbl_3_bss_A2438)).unk_E = entry;
        if (entry == 6) {
            (((EditorHandler *)&lbl_3_data_3738))[(*((EditorState *)&lbl_3_bss_A2438)).unk_F](obj);
            return;
        }
        if (ENTRY_IN(entry, 11, 12) || ENTRY_IN(entry, 14, 17) || entry == 13) {
            return;
        }
        if (entry == 0 || entry == 1) {
            fn_3_19CB8();
            fn_3_15620();
        } else {
            fn_3_19CB8();
            fn_3_1560C();
        }
    } else if (BIT(buttons, 9)) {
        fn_1_A2D84(0xA9150500);
        fn_3_19CCC();
        (*((EditorState *)&lbl_3_bss_A2438)).unk_8 |= 0x40000000;
        obj->flags |= 0x10000000;
        (*((EditorState *)&lbl_3_bss_A2438)).unk_10 = 0;
        (*((EditorState *)&lbl_3_bss_A2438)).unk_E = 0x11;
        return;
    }

    if ((PAD_PRESS() & 1) || (PAD_REPEAT() & 1)) {
        if ((*((EditorState *)&lbl_3_bss_A2438)).unk_F % 3 != 0) {
            (*((EditorState *)&lbl_3_bss_A2438)).unk_F--;
            fn_1_A2D84(0xA9150600);
        }
    }
    if (BIT(PAD_PRESS(), 1) || BIT(PAD_REPEAT(), 1)) {
        st = &(*((EditorState *)&lbl_3_bss_A2438));
        if (st->unk_F % 3 < 2) {
            fn_1_A2D84(0xA9150600);
            st->unk_F++;
        }
    }
    if (BIT(PAD_PRESS(), 3) || BIT(PAD_REPEAT(), 3)) {
        st = &(*((EditorState *)&lbl_3_bss_A2438));
        if (st->unk_F - 3 >= 0) {
            fn_1_A2D84(0xA9150600);
            st->unk_F -= 3;
        }
    }
    if (BIT(PAD_PRESS(), 2) || BIT(PAD_REPEAT(), 2)) {
        st = &(*((EditorState *)&lbl_3_bss_A2438));
        if (st->unk_F + 3 < 18) {
            fn_1_A2D84(0xA9150600);
            st->unk_F += 3;
        }
    }
}

#pragma opt_propagation reset
#undef PAD_PRESS
#undef PAD_REPEAT
#undef BIT
#undef ENTRY_IN
/* fzgx:end fn_3_18614 */

/* fzgx:begin fn_3_18960 */

#define lbl_801A66B4 (*lbl_801A66B4)
typedef struct { u32 id; u32 image; u32 image2; u16 fade_values[1]; u16 pad; } Tool;
#define fade fade_values[0]
static inline int clamp(int v, int max) { return v < 0 ? 0 : v > max ? max : v; }
static inline void fade_set(u16 *value, int updated) { *value = clamp(updated, 40); }
#define fade_add(value, delta) fade_set(value, *(value) + (delta))
typedef struct { char *line[6]; } MessageRow;
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
/* PAL only (retail fn_3_1C364, no USA twin): the YES / NO button line of the prompts. PAL puts it below the question (y 260.0f,
   unless the language argument is 5) and takes the scale from its caller; the strings are read with the global language, as in USA. */
void fn_3_1C364(Obj_3_bss_A2438 *state, f32 scale_x, f32 scale_y, s32 language) {
    if (language != 5) fn_1_496FC(320.0f, 260.0f);
    fn_1_495C8(9);
    fn_1_4955C(scale_x, scale_y);
    fn_1_4AE0C((char *)"%s%s%s   %s%s%s\n",
        state->unk_10 ? (char *)"/bcfff200/" : (char *)"/bcffffff/",
        (char *)lbl_3_data_3C9C[3][lbl_801A66B4],
        (char *)"/bcffffff/",
        state->unk_10 ? (char *)"/bcffffff/" : (char *)"/bcfff200/",
        (char *)lbl_3_data_3C9C[4][lbl_801A66B4],
        (char *)"/bcffffff/");
}
#endif
void fn_3_18960(u32 arg0) {

Obj_3_bss_A2438 *state;
u8 i, j;
s16 xoff, yoff;
int y0, y1, x0, x1;
Tool *tool;
int x, y;
u16 *fadePtr;
int fullindex;
u8 index;
uptr image;
f32 pulse;
FontDrawPacket p;
if (lbl_3_bss_A2438.unk_4 & 0x20000000)
lbl_3_bss_A2438.unk_16 = clamp(lbl_3_bss_A2438.unk_16 - 1, 10);
else
lbl_3_bss_A2438.unk_16 = clamp(lbl_3_bss_A2438.unk_16 + 1, 10);
p = lbl_1_rodata_26F8 ;
p.image = 0x863e; p.x = 24.0f; p.y = 86.0f; p.z = 100.0f; p.flags = 5; fn_1_4F734(&p) ;
for (i = 0; i < 6; i++) {
p = lbl_1_rodata_26F8 ;
p.image = 0x8608; p.x = 24.0f; p.y = (i * 46 + 113);
p.z = 100.0f; p.flags = 5; fn_1_4F734(&p) ;
}
p = lbl_1_rodata_26F8 ;
p.image = 0x863f; p.x = 24.0f; p.y = 385.0f; p.z = 100.0f; p.flags = 5; fn_1_4F734(&p) ;
p = lbl_1_rodata_26F8 ;
p.image = 0x863b; p.x = 170.0f; p.y = 104.0f; p.z = 100.0f; p.flags = 5; fn_1_4F734(&p) ;
p = lbl_1_rodata_26F8 ;
p.image = 0x860c; p.x = 40.0f; p.y = 96.0f; p.z = 90.0f; p.flags = 5; fn_1_4F734(&p) ;
state = &lbl_3_bss_A2438;
xoff = (state->unk_F % 3) * 48;
p = lbl_1_rodata_26F8 ;
yoff = (state->unk_F / 3) * 46;
p.image = 0x8604;
p.x = xoff + 19; p.y = yoff + 104;
p.alpha = 0.5f + lbl_3_bss_A2438.unk_16 / 20.0f;
p.z = 90.0f; p.flags = 5; fn_1_4F734(&p) ;
p.x = xoff + 51; p.y = yoff + 104; p.z = 90.0f; p.flags = 0x80005; fn_1_4F734(&p) ;
p.x = xoff + 19; p.y = yoff + 136; p.z = 90.0f; p.flags = 0x100005; fn_1_4F734(&p) ;
p.x = xoff + 51; p.y = yoff + 136; p.z = 90.0f; p.flags |= 0x80000; fn_1_4F734(&p) ;
{
u8 i, j;
for (i = 0; i < 6; i++) {
for (j = 0; j < 3; j++) {
fullindex = j + i * 3;
index = fullindex;
p = lbl_1_rodata_26F8 ;
tool = (Tool *)((((u8 (*)[16])((u32 *)&lbl_3_data_3618))[index]));
x = j * 48 + 49; y = i * 46 + 134;
p.image = tool->image; p.x = x; p.y = y; p.z = 60.0f;
if (state->unk_F == index) fade_add(&((Tool *)((u32 *)&lbl_3_data_3618))[index].fade, 4);
else fade_add(&((Tool *)((u32 *)&lbl_3_data_3618))[index].fade, -1);
fadePtr = &((Tool *)((u32 *)&lbl_3_data_3618))[index].fade;
p.alpha = 0.5f + (f32)*fadePtr / 80.0f;
((u8 *)&p.color)[0] = 255; ((u8 *)&p.color)[1] = 255; ((u8 *)&p.color)[2] = 255; ((u8 *)&p.color)[3] = 255;
p.flags = 10; fn_1_4F734(&p) ;
p = lbl_1_rodata_26F8 ;
p.image = tool->image2; p.x = x; p.y = y; p.z = 80.0f;
if ((s16)arg0 > 15) {
if (state->unk_F == index) *fadePtr = clamp(*fadePtr + 4,40);
else *fadePtr = clamp(*fadePtr - 1,40);
p.alpha = 0.5f + (f32)*fadePtr / 80.0f;
} else {
if (state->unk_F == fullindex) p.alpha = (s16)arg0 / 15.0f;
else p.alpha = (s16)arg0 / 30.0f;
}
((u8 *)&p.color)[0] = 0; ((u8 *)&p.color)[1] = 255; ((u8 *)&p.color)[2] = 255; ((u8 *)&p.color)[3] = 255; p.flags = 10; fn_1_4F734(&p) ;
}
}
}
fn_1_49410(); fn_1_495B0(0x80000000); fn_1_495C8(1);
fn_1_496FC(320.0f,372.0f);
if (fn_3_19C94() == 16 || fn_3_19C94() == 15 || fn_3_19C94() == 11 || (__rlwnm(*(u32 *)fn_3_14074(), 7, 31, 31)))
fn_1_4954C(30.0f);
else fn_1_4954C(0.1f);
if (lbl_801A66B4 != 5) {
fn_1_49590(0.5f); fn_1_4955C(0.6f,0.6f); fn_1_496FC(320.0f,375.0f);
} else fn_1_4955C(0.75f,0.75f);
fn_1_4AE0C("%s\n" , ((MessageRow *)&lbl_3_data_3A3C)[state->unk_F].line[lbl_801A66B4] );
if (fn_3_19C94() == 17) {
p = lbl_1_rodata_26F8 ;
p.image = 12; p.x = 320.0f; p.y = 248.0f; p.z = 20.0f; p.alpha = 1.0f; p.flags = 10;
fn_1_50A90(&p,7,7,360,68);
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
fn_1_49410(); fn_1_4955C(0.8f,0.8f);
if (lbl_801A66B4 == 4) fn_1_496FC(330.0f,240.0f); else fn_1_496FC(320.0f,240.0f);
#else
fn_1_49410(); fn_1_4955C(0.8f,0.8f); fn_1_496FC(320.0f,240.0f);
#endif
fn_1_495C8(9); fn_1_495B0(0x80000000);
if (lbl_801A66B4 != 5) fn_1_49590(0.5f);
fn_1_4AE0C("%s\n" , ((MessageRow *)lbl_3_data_3C9C)[0].line[lbl_801A66B4] );
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
fn_3_1C364(&lbl_3_bss_A2438, 0.8f, 0.8f, lbl_801A66B4);
#else
fn_1_4AE0C((char *)"%s%s%s   %s%s%s\n",
lbl_3_bss_A2438.unk_10 ? (char *)"/bcfff200/" : (char *)"/bcffffff/",
(char *)lbl_3_data_3C9C[3][lbl_801A66B4],
(char *)"/bcffffff/",
lbl_3_bss_A2438.unk_10 ? (char *)"/bcffffff/" : (char *)"/bcfff200/",
(char *)lbl_3_data_3C9C[4][lbl_801A66B4],
(char *)"/bcffffff/");
#endif
}
if (fn_3_19C94() == 12) {
p = lbl_1_rodata_26F8 ;
p.image = 12; p.x = 320.0f; p.y = 248.0f; p.z = 20.0f; p.alpha = 1.0f; p.flags = 10;
fn_1_50A90(&p,7,7,400,68);
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
fn_1_49410(); fn_1_4955C(0.8f,0.8f); fn_1_496FC(320.0f,240.0f); fn_1_495C8(9); fn_1_495B0(0x80000000);
if (lbl_801A66B4 != 5) fn_1_49590(0.5f);
#else
fn_1_49410(); fn_1_4955C(0.8f,0.8f); fn_1_496FC(320.0f,240.0f); fn_1_495B0(0x80000000);
if (lbl_801A66B4 != 5) fn_1_49590(0.5f);
fn_1_495C8(9);
#endif
fn_1_4AE0C("%s\n" , (char *)lbl_3_data_3C9C[1][lbl_801A66B4] );
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
fn_3_1C364(&lbl_3_bss_A2438, 0.8f, 0.8f, lbl_801A66B4);
#else
fn_1_4AE0C((char *)"%s%s%s   %s%s%s\n",
lbl_3_bss_A2438.unk_10 ? (char *)"/bcfff200/" : (char *)"/bcffffff/",
(char *)lbl_3_data_3C9C[3][lbl_801A66B4],
(char *)"/bcffffff/",
lbl_3_bss_A2438.unk_10 ? (char *)"/bcffffff/" : (char *)"/bcfff200/",
(char *)lbl_3_data_3C9C[4][lbl_801A66B4],
(char *)"/bcffffff/");
#endif
}
if (fn_3_19C94() == 15 || fn_3_19C94() == 16) {
if (lbl_3_bss_A2458 || *(s32 *)&lbl_3_bss_A179C) lbl_3_bss_A1798 = 0;
else lbl_3_bss_A1798 = 1;
} else lbl_3_bss_A1798 = 0;
if (fn_3_19C94() == 11) {
p = lbl_1_rodata_26F8 ;
p.image = 12; p.x = 320.0f; p.y = 240.0f; p.z = 25.0f; p.flags = 10;
fn_1_50A90(&p,7,7,429,340);
{
Obj_3_bss_A2438 *state2 = &lbl_3_bss_A2438;
s16 yoff, xoff;
int x0, x1, y0, y1;
for (i = 0; i < 4; i++) {
for (j = 0; j < 5; j++) {
image = fn_3_1402C((state2 ->unk_12 + i * 5 + j));
if (image) {
p = lbl_1_rodata_26F8 ;
p.x = j * 75 + 139; p.y = i * 72 + 100; (*(f32 *)((u8 *)&p + 0x14)) = 1.02f;
if ((s8)fn_1_A5DC4()) (*(f32 *)((u8 *)&p + 0x10)) = 1.01f; else (*(f32 *)((u8 *)&p + 0x10)) = 1.02f;
p.z = 20.0f; p.flags = 5;
fn_1_4FC50(&p,5,64,64,(void *)image);
}
}
}
yoff = lbl_3_bss_A2438.unk_15 * 72;
p = lbl_1_rodata_26F8 ;
xoff = lbl_3_bss_A2438.unk_14;
xoff *= 75;
p.image = 0x8604; p.x = xoff + 125; p.y = yoff + 86; p.z = 20.0f; p.flags = 5; fn_1_4F734(&p) ;
p.x = xoff + 188; p.y = yoff + 86; p.z = 20.0f; p.flags = 0x80005; fn_1_4F734(&p) ;
p.x = xoff + 125; p.y = yoff + 151; p.z = 20.0f; p.flags = 0x100005; fn_1_4F734(&p) ;
p.x = xoff + 188; p.y = yoff + 151; p.z = 20.0f; p.flags |= 0x80000; fn_1_4F734(&p) ;
if (state2 ->unk_12 - 5 >= 0) {
pulse = 0.4f * lbl_8006D188((s32)(32768.0f * (lbl_3_bss_A2438.unk_18 / 10.0f)));
p = lbl_1_rodata_26F8 ;
p.scale_y = p.scale_x = 1.0f + pulse; p.alpha = 1.0f - pulse;
p.image = 0x8901; p.x = 320.0f; p.y = 81.0f; p.z = 20.0f; (*(s16 *)((u8 *)&p + 0x28)) = -16384; p.flags = 10; fn_1_4F734(&p) ;
if (lbl_3_bss_A2438.unk_18 < 10) lbl_3_bss_A2438.unk_18++;
}
if (state2 ->unk_12 + 20 < (u8)fn_3_14064()) {
pulse = 0.4f * lbl_8006D188((s32)(32768.0f * (lbl_3_bss_A2438.unk_1A / 10.0f)));
p = lbl_1_rodata_26F8 ;
p.scale_y = p.scale_x = 1.0f + pulse; p.alpha = 1.0f - pulse;
p.image = 0x8901; p.x = 320.0f; p.y = 399.0f; p.z = 20.0f; (*(s16 *)((u8 *)&p + 0x28)) = 16384; p.flags = 10; fn_1_4F734(&p) ;
if (lbl_3_bss_A2438.unk_1A < 10) lbl_3_bss_A2438.unk_1A++;
}
if ((__rlwnm(lbl_3_bss_A2438.unk_8, 32 - (30), 31, 31))) {
p = lbl_1_rodata_26F8 ;
p.image = 12; p.x = 320.0f; p.y = 248.0f; p.z = 18.0f; p.alpha = 1.0f; p.flags = 10;
fn_1_50A90(&p,7,7,360,68);
fn_1_49410(); fn_1_4955C(0.8f,0.8f); fn_1_496FC(320.0f,240.0f); fn_1_4954C(12.0f);
fn_1_495C8(9); fn_1_495B0(0x80000000);
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
if (lbl_801A66B4 != 5) {
fn_1_49590(0.5f);
if (lbl_801A66B4 == 2) { fn_1_496FC(320.0f,232.0f); fn_1_4955C(0.65f,0.65f); }
}
#else
if (lbl_801A66B4 != 5) fn_1_49590(0.5f);
#endif
fn_1_4AE0C("%s\n" ,(char *)lbl_3_data_3C9C[2][lbl_801A66B4] );
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
fn_3_1C364(&lbl_3_bss_A2438, 0.8f, 0.8f, lbl_801A66B4);
#else
fn_1_4AE0C((char *)"%s%s%s   %s%s%s\n",
lbl_3_bss_A2438.unk_10 ? (char *)"/bcfff200/" : (char *)"/bcffffff/",
(char *)lbl_3_data_3C9C[3][lbl_801A66B4],
(char *)"/bcffffff/",
lbl_3_bss_A2438.unk_10 ? (char *)"/bcffffff/" : (char *)"/bcfff200/",
(char *)lbl_3_data_3C9C[4][lbl_801A66B4],
(char *)"/bcffffff/");
#endif
}
}
}
if (fn_3_19C94() == 13 || fn_3_19C94() == 14) fn_3_146BC(arg0);
}
#undef lbl_801A66B4
#undef fade
#undef fade_add
/* fzgx:end fn_3_18960 */

/* fzgx:begin fn_3_19C50 */
void fn_3_19C50(void) {
    fn_1_46B4(lbl_801A6410, (void *)lbl_3_bss_A2454, "toolkit.c", 0x294);
}
/* fzgx:end fn_3_19C50 */

/* fzgx:begin fn_3_19C94 */
u8 fn_3_19C94(void) {
    return ((u8 *)&lbl_3_bss_A2438)[0xe];
}
/* fzgx:end fn_3_19C94 */

/* fzgx:begin fn_3_19CA4 */
void fn_3_19CA4(void) {
    *(u32 *)((*(u8 (*)[28])&lbl_3_bss_A2438) + 4) = (u32)-2147483648;
}
/* fzgx:end fn_3_19CA4 */

/* fzgx:begin fn_3_19CB8 */
void fn_3_19CB8(void) {
    *(u32 *)((*(u8 (*)[28])&lbl_3_bss_A2438) + 4) = 0x20000000;
}
/* fzgx:end fn_3_19CB8 */

/* fzgx:begin fn_3_19CCC */
void fn_3_19CCC(void) {
    *(u32 *)((*(u8 (*)[28])&lbl_3_bss_A2438) + 4) = 0x40000000;
}
/* fzgx:end fn_3_19CCC */

/* fzgx:begin fn_3_19CE0 */
u32 fn_3_19CE0(void) {
    u32 v0;
    s32 v1;

    v1 = 0;
    v0 = *(u32 *)((*(u8 (*)[28])&lbl_3_bss_A2438) + 4);
    if (v0 == 0x80000000 || v0 == 0x40000000) {
        v1 = 1;
    }
    return (v1 & 0xFF);
}
/* fzgx:end fn_3_19CE0 */

/* fzgx:begin fn_3_19D14 */
typedef struct fn_3_19D14_CustomizeData {
    u8 _pad08[0x08];
    u32 value_08;
    u8 _pad0c[0x04];
    s16 value_10;
    s16 value_12;
    u8 _pad14[0x0c];
    void *value_20;
} fn_3_19D14_CustomizeData;

void fn_3_19D14(fn_3_19D14_CustomizeData *data) {
    u32 value = data->value_08;
    fn_3_1AB34(data->value_20, data->value_10, data->value_12, &value);
}
/* fzgx:end fn_3_19D14 */

/* fzgx:begin fn_3_19D50 */
void fn_3_19D50(void) {
    (*(u8 (*)[28])&lbl_3_bss_A2438)[12] = ((*(u8 (*)[28])&lbl_3_bss_A2438)[12] + 1) % 5;
}
/* fzgx:end fn_3_19D50 */

/* fzgx:begin fn_3_19D88 */
typedef struct Fn319D88Object {
    u8 pad_00[0x10];
    s16 value_10;
    s16 value_12;
    u8 pad_14[0x0c];
    void *value_20;
} Fn319D88Object;

void fn_3_19D88(Fn319D88Object *object) {
    u32 value[1] = {0};
    fn_3_1AB34(object->value_20, object->value_10, object->value_12,
               value);
}
/* fzgx:end fn_3_19D88 */

/* fzgx:begin fn_3_19DC8 */
typedef struct Fn319DC8Object {
    u8 pad_00[0x04];
    u32 flags_04;
    u32 value_08;
    u8 pad_0c[0x14];
    void *value_20;
} Fn319DC8Object;

void fn_3_19DC8(Fn319DC8Object *object) {
    object->value_08 = fn_3_17820();
    if (object->flags_04 & 0xc0000000u) {
        fn_3_1ADA4(object->value_20, 0, 0, 64, 64);
    } else if (object->flags_04 & 0x30000000u) {
        fn_3_1AE40(object->value_20, 0, 0, 64, 64);
    }
}
/* fzgx:end fn_3_19DC8 */

/* fzgx:begin fn_3_19E40 */
typedef struct fn_3_19E40_CustomizeData {
    u32 unk_00[2];
    u32 unk_08;
    u8 pad_0c[0x14];
    void *unk_20;
} fn_3_19E40_CustomizeData;

void fn_3_19E40(fn_3_19E40_CustomizeData *self) {
    self->unk_08 = fn_3_17820();
    if (self->unk_00[1] & 0x20000000) {
        fn_3_1AEE4(self->unk_20, 0, 0, 0x40, 0x40);
    } else if (self->unk_00[1] & 0x10000000) {
        fn_3_1B008(self->unk_20, 0, 0, 0x40, 0x40);
    }
}
/* fzgx:end fn_3_19E40 */

/* fzgx:begin fn_3_19EB8 */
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

void fn_3_19EB8(fn_3_19EB8_CustomizeData *self) {
    u32 local = self->unk_08;
    fn_3_1ABD8(self->unk_20, self->unk_0c, self->unk_0e, self->unk_10, self->unk_12, &local);
}
/* fzgx:end fn_3_19EB8 */

/* fzgx:begin fn_3_19EFC */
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

void fn_3_19EFC(fn_3_19EFC_CustomizeTool *self) {
    u32 value = self->unk08;
    fn_3_1ACE4(self->unk20, self->unk0c, self->unk0e, self->unk10, self->unk12, &value);
}
/* fzgx:end fn_3_19EFC */

/* fzgx:begin fn_3_19F40 */
typedef struct fn_3_19F40_CustomizeObject {
    u8 pad08[8];
    u32 value08;
    u8 pad0c[4];
    s16 value10;
    s16 value12;
    u8 pad14[12];
    void *value20;
} fn_3_19F40_CustomizeObject;

void fn_3_19F40(fn_3_19F40_CustomizeObject *self) {
    fn_3_1B130(self->value20, self->value10, self->value12, *(EmbColor *)&self->value08);
}
/* fzgx:end fn_3_19F40 */

/* fzgx:begin fn_3_19F7C */
EmbTexel fn_3_19F7C(void *data, s16 x, s16 y) {
    return fn_3_149AC(data, x, y);
}
/* fzgx:end fn_3_19F7C */

/* fzgx:begin fn_3_19F9C */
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

void fn_3_19F9C(fn_3_19F9C_CustomizeTool *tool) {
    u32 value;

    value = tool->value08;
    fn_3_1B4BC(tool->value20, tool->value0c, tool->value0e,
               tool->value10, tool->value12, (LineColor *)&value);
}
/* fzgx:end fn_3_19F9C */

/* fzgx:begin fn_3_19FE0 */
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

void fn_3_19FE0(Fn319FE0Data *data) {
    s32 value = data->value;
    fn_3_1BA20(data->target, data->x, data->y, data->z, data->w, &value);
}
/* fzgx:end fn_3_19FE0 */

/* fzgx:begin fn_3_1A024 */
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

void fn_3_1A024(Fn3_1A024Data *data) {
    u32 value = data->value_08;
    fn_3_1BF08(data->value_20, data->value_0c, data->value_0e,
               data->value_10, data->value_12, &value);
}
/* fzgx:end fn_3_1A024 */

/* fzgx:begin fn_3_1A068 */
void fn_3_1A068(void) {
    if (lbl_3_bss_A2458 != 0) {
        fn_3_BD98();
        lbl_3_bss_A2458 = 0;
    } else if ((*(s32 *)&lbl_3_bss_A179C) != 0) {
        fn_3_BEF0();
        lbl_3_bss_A2458 = 1;
        *(u32 *)&(*(u8 (*)[28])&lbl_3_bss_A2438)[4] = 0x40000000;
        (*(u8 (*)[28])&lbl_3_bss_A2438)[0xE] = 0;
        lbl_3_bss_A179C = 0;
    } else {
        fn_3_BE88();
    }
}
/* fzgx:end fn_3_1A068 */

/* fzgx:begin fn_3_1A0F4 */

/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */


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

/* fzgx:begin fn_3_1A1B8 */
void fn_3_1A1B8(void) {
    fn_3_156A8();
}
/* fzgx:end fn_3_1A1B8 */

/* fzgx:begin fn_3_1A1D8 */
struct fn_3_1A1D8_lbl_3_bss_A2438 {
    u8 unk_0;
    u8 pad_1[0x3];
    u32 unk_4;
    u8 pad_8[0x6];
    u8 unk_E;
};
u32 fn_3_1A1D8(void) {
    uptr v0;
    u32 t0;
    if (((lbl_1_bss_9F8[(*(struct fn_3_1A1D8_lbl_3_bss_A2438 *)&lbl_3_bss_A2438).unk_0].unk_10 >> 8) & 0x1) != 0) {
    t0 = fn_3_1441C();
    v0 = t0;
    if ((t0 & 0xFF) == 0) {
    v0 = 0x80000000;
    fn_3_141A8(v0);
    }
    }
    v0 = (uptr)&lbl_1_bss_9F8;
    v0 = (uptr)(v0 + ((*(struct fn_3_1A1D8_lbl_3_bss_A2438 *)&lbl_3_bss_A2438).unk_0 * 20));
    if (((*(u16 *)(v0 + 8) >> 9) & 0x1) != 0) {
    v0 = 0x40000000;
    (*(struct fn_3_1A1D8_lbl_3_bss_A2438 *)&lbl_3_bss_A2438).unk_4 = v0;
    (*(struct fn_3_1A1D8_lbl_3_bss_A2438 *)&lbl_3_bss_A2438).unk_E = 0;
    }
    return v0;
}
/* fzgx:end fn_3_1A1D8 */

/* fzgx:begin fn_3_1A264 */
void fn_3_1A264(u32 arg0) {
    u32 v0;
    u32 v1;
    u32 t0;
    if (((lbl_1_bss_9F8[lbl_3_bss_A2438.unk_0].unk_10 >> 8) & 0x1) != 0) {
    t0 = fn_3_1443C();
    v0 = t0;
    if ((t0 & 0xFF) == 0) {
    v0 = 0x40000000;
    fn_3_141A8(v0);
    }
    }
    v1 = arg0;
    if (((lbl_1_bss_9F8[lbl_3_bss_A2438.unk_0].unk_10 >> 9) & 0x1) != 0) {
    v1 = 0x40000000;
    lbl_3_bss_A2438.unk_4 = v1;
    lbl_3_bss_A2438.unk_E = 0;
    }
}
/* fzgx:end fn_3_1A264 */

/* fzgx:begin fn_3_1A2EC */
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

void fn_3_1A2EC(void) {
    fn_3_1A2EC_CustomizeEntry *entries;
    fn_3_1A2EC_CustomizeEntry *entries_alt;
    u8 index;
    u32 flags;
    struct fn_3_1A2EC_QView *st;

    entries = (fn_3_1A2EC_CustomizeEntry *)((*(u8 (*)[])&(*((struct fn_3_1A1D8_lbl_1_bss_9F8 *)&lbl_1_bss_9F8))) + 0x10);
    index = (*(u8 (*)[28])&lbl_3_bss_A2438)[0];
    if ((entries[index].flags & 1) == 0) {
        if ((*(u16 *)((*(u8 (*)[])&(*((struct fn_3_1A1D8_lbl_1_bss_9F8 *)&lbl_1_bss_9F8))) + 0x12 + index * 20) & 1) == 0) {
            goto after_enable; /* Keep the verified branch to after_enable. */
        }
    }

    if ((*(u8 (*)[28])&lbl_3_bss_A2438)[0x10] == 0) {
        fn_1_A2D84(0xA9010000);
    }
    (*(u8 (*)[28])&lbl_3_bss_A2438)[0x10] = 1;

after_enable:
    index = (*(u8 (*)[28])&lbl_3_bss_A2438)[0];
    flags = (entries[index].flags);
    if (((flags >> 1) & 1) == 0 &&
        (((*(u16 *)((*(u8 (*)[])&(*((struct fn_3_1A1D8_lbl_1_bss_9F8 *)&lbl_1_bss_9F8))) + 0x12 + index * 20) >> 1) & 1) == 0)) {
        goto after_disable; /* Keep the verified branch to after_disable. */
    }

    if ((*(u8 (*)[28])&lbl_3_bss_A2438)[0x10] != 0) {
        fn_1_A2D84(0xA9010000);
    }
    (*(u8 (*)[28])&lbl_3_bss_A2438)[0x10] = 0;

after_disable:
    entries_alt = (fn_3_1A2EC_CustomizeEntry *)((*(u8 (*)[])&(*((struct fn_3_1A1D8_lbl_1_bss_9F8 *)&lbl_1_bss_9F8))) + 8);
    index = (*(u8 (*)[28])&lbl_3_bss_A2438)[0];
    flags = (entries_alt[index].flags);
    if (((flags >> 8) & 1) != 0 && (*(u8 (*)[28])&lbl_3_bss_A2438)[0x10] != 0) {
        fn_1_A2D84(0xA9150400);
        *(u32 *)&(*(u8 (*)[28])&lbl_3_bss_A2438)[4] = 0x40000000;
        (*(u8 (*)[28])&lbl_3_bss_A2438)[0xE] = 0;
        fn_3_14008();
        (*(u8 (*)[28])&lbl_3_bss_A2438)[0x10] = 0;
    }

    st = (struct fn_3_1A2EC_QView *)(*(u8 (*)[28])&lbl_3_bss_A2438);
    flags = (u16)(entries_alt[st->unk_0].flags);
    if (((flags >> 9) & 1) != 0 ||
        (st->unk_10 == 0 && ((flags >> 8) & 1) != 0)) {
        fn_1_A2D84(0xA9150500);
        *(u32 *)&(*(u8 (*)[28])&lbl_3_bss_A2438)[4] = 0x40000000;
        (*(u8 (*)[28])&lbl_3_bss_A2438)[0xE] = 0;
        *(u32 *)&(*(u8 (*)[28])&lbl_3_bss_A2438)[8] &= 0xBFFFFFFF;
    }
}
/* fzgx:end fn_3_1A2EC */

/* fzgx:begin fn_3_1A488 */
struct fn_3_1A488_lbl_1_bss_9F8_8_E20 {
    u16 unk_0;
    u8 pad_2[0x12];
};
struct fn_3_1A488_lbl_1_bss_9F8 {
    u8 pad_0[0x8];
    struct fn_3_1A488_lbl_1_bss_9F8_8_E20 unk_8[1];
};

void fn_3_1A488(void) {
    struct fn_3_1A488_lbl_1_bss_9F8_8_E20 *entries;
    s32 v1;
    u16 v0;
    u32 v2;
    uptr t3;
    entries = (struct fn_3_1A488_lbl_1_bss_9F8_8_E20 *)((u8 *)&(*(struct fn_3_1A488_lbl_1_bss_9F8 *)&(*((struct fn_3_1A1D8_lbl_1_bss_9F8 *)&lbl_1_bss_9F8))) + 16);
    v0 = lbl_3_bss_A2438.unk_0;
    if ((entries[v0].unk_0 & 1) != 0 ||
        (((1) & (*(u16 *)((u8 *)&(*(struct fn_3_1A488_lbl_1_bss_9F8 *)&(*((struct fn_3_1A1D8_lbl_1_bss_9F8 *)&lbl_1_bss_9F8))) + v0 * 20 + 18)))) != 0) {
        Obj_3_bss_A2438 *st = &lbl_3_bss_A2438;
        if (st->unk_10 == 0) {
            fn_1_A2D84(0xA9010000);
        }
        st->unk_10 = 1;
    }
    v1 = lbl_3_bss_A2438.unk_0;
    if (((entries[v1].unk_0 >> 1) & 1) != 0 ||
        ((*(u16 *)((u8 *)&(*(struct fn_3_1A488_lbl_1_bss_9F8 *)&(*((struct fn_3_1A1D8_lbl_1_bss_9F8 *)&lbl_1_bss_9F8))) + v1 * 20 + 18) >> 1) & 1) != 0) {
        Obj_3_bss_A2438 *st = &lbl_3_bss_A2438;
        if (st->unk_10 != 0) {
            fn_1_A2D84(0xA9010000);
        }
        st->unk_10 = 0;
    }
    entries = (struct fn_3_1A488_lbl_1_bss_9F8_8_E20 *)((u8 *)&(*(struct fn_3_1A488_lbl_1_bss_9F8 *)&(*((struct fn_3_1A1D8_lbl_1_bss_9F8 *)&lbl_1_bss_9F8))) + 8);
    {
        Obj_3_bss_A2438 *st = &lbl_3_bss_A2438;
        if (((st->unk_0[entries].unk_0 >> 8) & 1) != 0 &&
            st->unk_10 != 0) {
            struct { u32 v; } zero = {0};
            struct { u32 v; } loc_8;
            fn_1_A2D84(0xA9150400);
            lbl_3_bss_A2438.unk_4 = 0x40000000;
            lbl_3_bss_A2438.unk_E = 0;
            loc_8.v = zero.v;
            t3 = fn_3_1401C();
            fn_3_152BC((u8 *)t3, 0, 0, 64, 64, &loc_8);
            st->unk_10 = 0;
            fn_3_1445C();
        }
    }
    {
        Obj_3_bss_A2438 *st = &lbl_3_bss_A2438;
        v2 = (u16)((st->unk_0)[entries]).unk_0;
        if (((v2 >> 9) & 1) != 0 ||
            (st->unk_10 == 0 && ((v2 >> 8) & 1) != 0)) {
            fn_1_A2D84(0xA9150500);
            lbl_3_bss_A2438.unk_4 = 0x40000000;
            lbl_3_bss_A2438.unk_E = 0;
        }
    }
}
/* fzgx:end fn_3_1A488 */

/* fzgx:begin fn_3_1A648 */
struct fn_3_1A648_lbl_1_bss_9F8_8_E20 {
    u16 unk_0;
    u8 pad_2[0x12];
};

struct fn_3_1A648_lbl_1_bss_9F8 {
    u8 pad_0[0x8];
    struct fn_3_1A648_lbl_1_bss_9F8_8_E20 unk_8[1];
};

void fn_3_1A648(void) {
    struct fn_3_1A648_lbl_1_bss_9F8_8_E20 *entries;
    u32 t3;
    uptr t4;
    struct fn_3_1A648_lbl_1_bss_9F8_8_E20 *entries_2;
    uptr t5;

    entries = (struct fn_3_1A648_lbl_1_bss_9F8_8_E20 *)((u8 *)&(*(struct fn_3_1A648_lbl_1_bss_9F8 *)&(*((struct fn_3_1A1D8_lbl_1_bss_9F8 *)&lbl_1_bss_9F8))) + 0x10);

    if ((entries[lbl_3_bss_A2438.unk_0].unk_0 & 1) != 0 ||
        (*(u16 *)((u8 *)&(*(struct fn_3_1A648_lbl_1_bss_9F8 *)&(*((struct fn_3_1A1D8_lbl_1_bss_9F8 *)&lbl_1_bss_9F8))) + lbl_3_bss_A2438.unk_0 * 0x14 + 0x12) & 1) != 0) {
        if (__rlwnm(lbl_3_bss_A2438.unk_8, 2, 31, 31)) {
            if (lbl_3_bss_A2438.unk_10 == 0) {
                fn_1_A2D84(0xA9010000);
            }
            lbl_3_bss_A2438.unk_10 = 1;
        } else if (lbl_3_bss_A2438.unk_14 != 0) {
            fn_1_A2D84(0xA9150600);
            lbl_3_bss_A2438.unk_14--;
        }
    }

    if (((entries[lbl_3_bss_A2438.unk_0].unk_0 >> 1) & 1) != 0 ||
        ((*(u16 *)((u8 *)&(*(struct fn_3_1A648_lbl_1_bss_9F8 *)&(*((struct fn_3_1A1D8_lbl_1_bss_9F8 *)&lbl_1_bss_9F8))) + lbl_3_bss_A2438.unk_0 * 0x14 + 0x12) >> 1) & 1) != 0) {
        if (__rlwnm(lbl_3_bss_A2438.unk_8, 2, 31, 31)) {
            if (lbl_3_bss_A2438.unk_10 != 0) {
                fn_1_A2D84(0xA9010000);
            }
            lbl_3_bss_A2438.unk_10 = 0;
        } else if (lbl_3_bss_A2438.unk_14 < 4) {
            t3 = ((u8)fn_3_14064());
            if (((1) + (((lbl_3_bss_A2438.unk_14) + ((lbl_3_bss_A2438.unk_15 * 5) + lbl_3_bss_A2438.unk_12)))) < (s32)(t3 & 0xFF)) {
                fn_1_A2D84(0xA9150600);
                lbl_3_bss_A2438.unk_14++;
            }
        }
    }

    if (((entries[lbl_3_bss_A2438.unk_0].unk_0 >> 3) & 1) != 0 ||
        ((*(u16 *)((u8 *)&(*(struct fn_3_1A648_lbl_1_bss_9F8 *)&(*((struct fn_3_1A1D8_lbl_1_bss_9F8 *)&lbl_1_bss_9F8))) + lbl_3_bss_A2438.unk_0 * 0x14 + 0x12) >> 3) & 1) != 0) {
        if (!__rlwnm(lbl_3_bss_A2438.unk_8, 2, 31, 31)) {
            if (lbl_3_bss_A2438.unk_15 != 0) {
                fn_1_A2D84(0xA9150600);
                lbl_3_bss_A2438.unk_15--;
            } else if (lbl_3_bss_A2438.unk_12 - 5 >= 0) {
                fn_1_A2D84(0xA9150600);
                lbl_3_bss_A2438.unk_1A = 10;
                lbl_3_bss_A2438.unk_18 = 0;
                lbl_3_bss_A2438.unk_12 = lbl_3_bss_A2438.unk_12 - 5;
            }
        }
    }

    if (((entries[lbl_3_bss_A2438.unk_0].unk_0 >> 2) & 1) != 0 ||
        ((*(u16 *)((u8 *)&(*(struct fn_3_1A648_lbl_1_bss_9F8 *)&(*((struct fn_3_1A1D8_lbl_1_bss_9F8 *)&lbl_1_bss_9F8))) + lbl_3_bss_A2438.unk_0 * 0x14 + 0x12) >> 2) & 1) != 0) {
        if (!__rlwnm(lbl_3_bss_A2438.unk_8, 2, 31, 31)) {
            t3 = ((u8)fn_3_14064());
            if (lbl_3_bss_A2438.unk_12 + 20 < (s32)(t3 & 0xFF)) {
                if (lbl_3_bss_A2438.unk_15 < 3) {
                    fn_1_A2D84(0xA9150600);
                    lbl_3_bss_A2438.unk_15++;
                } else {
                    fn_1_A2D84(0xA9150600);
                    lbl_3_bss_A2438.unk_18 = 10;
                    lbl_3_bss_A2438.unk_1A = 0;
                    lbl_3_bss_A2438.unk_12 = lbl_3_bss_A2438.unk_12 + 5;
                    t3 = ((u8)fn_3_14064());
                    if ((((lbl_3_bss_A2438.unk_14) + (lbl_3_bss_A2438.unk_15 * 5)) +
                            lbl_3_bss_A2438.unk_12) >= (s32)(t3 & 0xFF)) {
                        lbl_3_bss_A2438.unk_15--;
                    }
                }
            } else if (lbl_3_bss_A2438.unk_15 < 3) {
                t3 = ((u8)fn_3_14064());
                if (((lbl_3_bss_A2438.unk_12) + (((lbl_3_bss_A2438.unk_15 + 1) * 5) +
                        lbl_3_bss_A2438.unk_14)) < (s32)(t3 & 0xFF)) {
                    fn_1_A2D84(0xA9150600);
                    lbl_3_bss_A2438.unk_15++;
                }
            }
        }
    }

    entries_2 = (struct fn_3_1A648_lbl_1_bss_9F8_8_E20 *)((u8 *)&(*(struct fn_3_1A648_lbl_1_bss_9F8 *)&(*((struct fn_3_1A1D8_lbl_1_bss_9F8 *)&lbl_1_bss_9F8))) + 8);

    if (((entries_2[lbl_3_bss_A2438.unk_0].unk_0 >> 8) & 1) != 0) {
        t4 = fn_3_1401C();
        t5 = fn_3_1402C(((((lbl_3_bss_A2438.unk_12) + lbl_3_bss_A2438.unk_14) +
                              (lbl_3_bss_A2438.unk_15 * 5))));
        if (!__rlwnm(lbl_3_bss_A2438.unk_8, 2, 31, 31)) {
            lbl_3_bss_A2438.unk_8 = lbl_3_bss_A2438.unk_8 | 0x40000000;
        } else if (lbl_3_bss_A2438.unk_10 != 0) {
            if (t5 != 0) {
                fn_80008BA8( (void *)(uptr)(t4), (void *)(uptr)(t5), 0x2000);
            } else {
                fn_80008BEC((void *)t4, 0, 1);
            }
            lbl_3_bss_A2438.unk_8 = lbl_3_bss_A2438.unk_8 & ~0x40000000;
            lbl_3_bss_A2438.unk_4 = 0x40000000;
            lbl_3_bss_A2438.unk_E = 0;
            lbl_3_bss_A2438.unk_10 = 0;
            fn_3_1445C();
            fn_1_A2D84(0xA9150400);
        } else {
            lbl_3_bss_A2438.unk_8 = lbl_3_bss_A2438.unk_8 & ~0x40000000;
            lbl_3_bss_A2438.unk_10 = 0;
        }
    }

    if (((entries_2[lbl_3_bss_A2438.unk_0].unk_0 >> 9) & 1) != 0) {
        if (__rlwnm(lbl_3_bss_A2438.unk_8, 2, 31, 31)) {
            lbl_3_bss_A2438.unk_8 = lbl_3_bss_A2438.unk_8 & ~0x40000000;
            lbl_3_bss_A2438.unk_10 = 0;
        } else {
            lbl_3_bss_A2438.unk_10 = 0;
            fn_1_A2D84(0xA9150500);
            lbl_3_bss_A2438.unk_4 = 0x40000000;
            lbl_3_bss_A2438.unk_E = 0;
        }
    }
}
/* fzgx:end fn_3_1A648 */

/* fzgx:begin fn_3_1AB34 */
void fn_3_1AB34(void *obj, s16 start, s16 base, u32 *items) {
    s32 x;
    s16 width;
    s32 y;
    s32 half;
    s16 i;
    u16 size;
    u32 item;

    size = (*(u8 (*)[28])&lbl_3_bss_A2438)[0xc] * 2 + 1;
    half = size >> 1;
    i = -half;
    x = base + i;
    y = start - half;
    width = size;

    while (i <= half) {
        item = *items;
        fn_3_146C0(obj, y, x, width, (EmbColor *)&item);
        x++;
        i++;
    }
}
/* fzgx:end fn_3_1AB34 */

/* fzgx:begin fn_3_1ABD8 */
void fn_3_1ABD8(void *arg0, s16 x1, s16 y1, s16 x2, s16 y2, u32 *value) {
    u32 result1;
    u32 result2;
    u32 result3;
    u32 result4;

    if (x1 > x2) {
        s16 temp = x1;
        x1 = x2;
        x2 = temp;
    }

    if (y1 > y2) {
        s16 temp = y1;
        y1 = y2;
        y2 = temp;
    }

    result1 = *value;
    fn_3_1B4BC(arg0, x1, y1, x2, y1, (LineColor *)(u32 *)(&result1));
    result2 = *value;
    fn_3_1B4BC(arg0, x1, y2, x2, y2, (LineColor *)(u32 *)(&result2));
    result3 = *value;
    fn_3_1B4BC(arg0, x1, y1, x1, y2, (LineColor *)(u32 *)(&result3));
    result4 = *value;
    fn_3_1B4BC(arg0, x2, y1, x2, y2, (LineColor *)(u32 *)(&result4));
}
/* fzgx:end fn_3_1ABD8 */

/* fzgx:begin fn_3_1ACE4 noprologue */
#include "types.h"

/* Retail passes s32 arguments to fn_3_1B4BC (defined later in this file with s16 parameters) and
   to fn_3_15240's first and fourth coordinates without narrowing them to s16: no s16 prototype was
   in scope.  fn_3_1B4BC is therefore called undeclared, as the original was; fn_3_15240 keeps a
   caller-side prototype because fn_3_1ADA4 still narrows its other coordinates. */
#if defined(__MWERKS__) && !defined(TOOLKIT_C_PROLOGUE)
extern void fn_3_15240(void *, s32, s16, u16, s32, s16);
#endif

void fn_3_1ACE4(void *data, s32 first_a, s32 second_a, s32 first_b, s32 second_b,
                u32 *values) {
    /* The collapsed TU declares fn_3_1B4BC with s16 parameters; this call is undeclared, as in the block compiled alone
       (block scope: the prologue's prototype stays for the others). */
#if defined(__MWERKS__) && defined(TOOLKIT_C_PROLOGUE)
    extern void fn_3_1B4BC();
#endif
    s16 current;
    s16 limit;
    s16 count;
    u32 value;

    if ((s16)first_a > (s16)first_b) {
        s32 temp = first_a;
        first_a = first_b;
        first_b = temp;
    }
    if ((s16)second_a > (s16)second_b) {
        s32 temp = second_a;
        second_a = second_b;
        second_b = temp;
    }

    current = second_a;
    count = 0;
    limit = (second_b - current);
    while (count <= limit) {
        value = *values;
        fn_3_1B4BC(data, first_a, current, first_b, current, (void *)&value);
        current++;
        count++;
    }
}
/* fzgx:end fn_3_1ACE4 */

/* fzgx:begin fn_3_1ADA4 noprologue */
/* Flips the rectangle vertically by swapping row pairs from the outside in. */
void fn_3_1ADA4(void *canvas, s32 left, s16 top, s16 right, s16 bottom) {
    /* The caller-side prototype fn_3_1ACE4's block declares when compiled alone (block scope in the collapsed TU). */
#if defined(__MWERKS__) && defined(TOOLKIT_C_PROLOGUE)
    extern void fn_3_15240(void *, s32, s16, u16, s32, s16);
#endif
    s32 i;
    s16 half;

    half = (bottom - top) / 2;
    for (i = 0; (s16)i < half; i++) {
        fn_3_15240(canvas, left, top + i, right - (s16)left, left, bottom - i - 1);
    }
}
/* fzgx:end fn_3_1ADA4 */

/* fzgx:begin fn_3_1AE40 noprologue */
void fn_3_1AE40(void *arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    /* Caller-side spelling that sets this block's argument extension (block scope: the prologue's prototype stays for the others). */
#ifdef __MWERKS__
    extern void fn_3_14E18(void *, u32, u32, s16, u32);
#endif
    s16 v1;
    u32 v0;
    u32 v3;
    u32 v4;
    s16 v2;

    v0 = (s16)arg3 - (s16)arg1;
    v1 = arg4;
    v2 = ((s32)(((u32)v0 >> 31) + v0) >> 1);
    v3 = arg2;
    while ((s16)v3 < v1) {
        v4 = arg1;
        while ((s16)v4 < v2) {
            fn_3_14E18(arg0, v4, v3, ((v0 - v4) - 1), v3);
            v4++;
        }
        v3++;
    }
}
/* fzgx:end fn_3_1AE40 */

/* fzgx:begin fn_3_1AEE4 noprologue */
#include "types.h"
#include "rel/customize/globals.h"
#include "rel/customize/toolkit.h"

#include "fzgx_emb_texel.h"

void fn_3_1AEE4(void *data, u32 x1, u32 y1, u32 x2, u32 y2) {
    /* Caller-side spelling that sets this block's argument extension (block scope: the prologue's prototypes stay for the others). */
#ifdef __MWERKS__
    extern EmbColor fn_3_149AC(void *, u32, u32);
    extern void fn_3_14794(void *, u32, s16, u32 *);
#endif
    s16 width;
    s16 height;
    u32 copy_x;
    u32 copy_y;
    void *temp;
    s32 last;
    s16 end = y2;
    u32 y = y1;
    u32 x;
    EmbColor value1;
    EmbColor value2;

    last = end - 1;

    for (; (s16)y < end; y++) {
        for (x = x1; (s16)x < (s16)x2; x++) {
            value1 = EMB_TEXEL(fn_3_149AC(data, x, y));
            fn_3_14794((void *)lbl_3_bss_A2454, y, (last - x), (u32 *)&value1);
        }
    }
    temp = (void *)lbl_3_bss_A2454;
    height = end - y1;
    width = x2 - x1;
    if (data != 0) {
        for (copy_y = 0; (s16)copy_y < height; copy_y++) {
            for (copy_x = 0; (s16)copy_x < width; copy_x++) {
                value2 = EMB_TEXEL(fn_3_149AC(temp, copy_x, copy_y));
                {
                    extern void fn_3_14794(void *, u32, u32, u32 *);
                    fn_3_14794(data, copy_x, copy_y, (u32 *)&value2);
                }
            }
        }
    }
}
/* fzgx:end fn_3_1AEE4 */

/* fzgx:begin fn_3_1B008 noprologue */
#include "types.h"
#include "rel/customize/globals.h"
#include "rel/customize/toolkit.h"

#include "fzgx_emb_texel.h"

void fn_3_1B008(void *data, u32 x1, u32 y1, u32 x2, u32 y2) {
    /* Caller-side spelling that sets this block's argument extension (block scope: the prologue's prototypes stay for the others). */
#ifdef __MWERKS__
    extern EmbColor fn_3_149AC(void *, u32, u32);
    extern void fn_3_14794(void *, s16, u32, u32 *);
#endif
    u32 copy_y;
    s16 width;
    s16 height;
    u32 copy_x;
    uptr buffer;
    EmbColor value;
    EmbColor copy_value;
    s32 destination_x;
    s16 right = x2;
    u32 y;
    u32 x;
    void *target = data;
    u32 first_x = x1;

    for (y = y1; (s16)y < (s16)y2; y++) {
        destination_x = right - 1 - (s16)y;
        for (x = first_x; (s16)x < right; x++) {
            value = EMB_TEXEL(fn_3_149AC(data, x, y));
            fn_3_14794((void *)lbl_3_bss_A2454, destination_x, x, (u32 *)&value);
        }
    }
    buffer = lbl_3_bss_A2454;
    height = y2 - y1;
    width = right - x1;
    if (data != 0) {
        for (copy_y = 0; (s16)copy_y < height; copy_y++) {
            for (copy_x = 0; (s16)copy_x < width; copy_x++) {
                copy_value = EMB_TEXEL(fn_3_149AC((void *)buffer, copy_x, copy_y));
                {
                    extern void fn_3_14794(void *, u32, u32, u32 *);
                    fn_3_14794(target, copy_x, copy_y, (u32 *)&copy_value);
                }
            }
        }
    }
}
/* fzgx:end fn_3_1B008 */

/* fzgx:begin fn_3_1B130 */
/* Scanline flood fill of the region whose colour equals the pixel at (x, y). */
void fn_3_1B130(void *data, s16 x, s16 y, EmbColor color) {
    s16 queue_x[0x1000];
    s16 queue_y[0x1000];
    EmbColor pixel;
    EmbColor target;
    EmbColor fill;
    s16 left;
    s16 right;
    s16 head = 0;
    s16 tail = 1;

    target = EMB_TEXEL(fn_3_149AC(data, x, y));
    fn_80008BEC(queue_x, 0xff, 0x2000);
    fn_80008BEC(queue_y, 0xff, 0x2000);
    queue_x[0] = x;
    queue_y[0] = y;
    if ((target.r >> 3) == (color.r >> 3) && (target.g >> 3) == (color.g >> 3) &&
        (target.b >> 3) == (color.b >> 3) && target.a == color.a) {
        return;
    }

    while (head != tail) {
        for (x = queue_x[head]; x >= 0; x--) {
            pixel = EMB_TEXEL(fn_3_149AC(data, x, queue_y[head]));
            if (pixel.r != target.r || pixel.g != target.g || pixel.b != target.b ||
                pixel.a != target.a) {
                left = x + 1;
                break;
            }
        }
        if (x == -1) {
            left = 1;
        }
        for (x = queue_x[head] + 1; x < 0x3f; x++) {
            pixel = EMB_TEXEL(fn_3_149AC(data, x, queue_y[head]));
            if (pixel.r != target.r || pixel.g != target.g || pixel.b != target.b ||
                pixel.a != target.a) {
                right = x;
                break;
            }
        }
        if (x == 0x3f) {
            right = 0x3f;
        }
        fill = color;
        fn_3_146C0(data, left, queue_y[head], right - left, &fill);

        for (x = left, y = right; x < y; x++) {
            s32 ny = queue_y[head] - 1;
            if (ny < 1) {
                break;
            }
            pixel = EMB_TEXEL(fn_3_149AC(data, x, ny));
            if (pixel.r == target.r && pixel.g == target.g && pixel.b == target.b &&
                pixel.a == target.a) {
                queue_x[tail] = x;
                queue_y[tail] = queue_y[head] - 1;
                tail = (tail + 1) % 0x1000;
            }
        }
        for (x = left, y = right; x < y; x++) {
            s32 ny = queue_y[head] + 1;
            if (ny >= 0x3f) {
                break;
            }
            pixel = EMB_TEXEL(fn_3_149AC(data, x, ny));
            if (pixel.r == target.r && pixel.g == target.g && pixel.b == target.b &&
                pixel.a == target.a) {
                queue_x[tail] = x;
                queue_y[tail] = queue_y[head] + 1;
                tail = (tail + 1) % 0x1000;
            }
        }
        head = (head + 1) % 0x1000;
    }
}
/* fzgx:end fn_3_1B130 */

/* fzgx:begin fn_3_1B4BC */
static inline void line_point(void *dst, s16 x, s16 y, LineColor color) {
    s16 i;
    s32 radius;
    u16 width;
    width = lbl_3_bss_A2438.unk_C * 2 + 1;
    radius = width;
    radius = radius >> 1;
    for (i = -radius; i <= radius; i++) {
        LineColor c = color;
        fn_3_146C0(dst, x - radius, y + i, width, (EmbColor *)&c.rgba);
    }
}

void fn_3_1B4BC(void *dst, s16 x0, s16 y0, s16 x1, s16 y1, LineColor *color) {
    s16 start;
    s16 hi;
    s16 tmp;
    s16 lo;
    f32 slope;
    f32 error;
    if (x1 == x0) {
        if (y1 > y0) { start = y0; hi = y1; }
        else { start = y1; hi = y0; }
        for (lo = start; lo <= hi; lo++) line_point(dst, x0, lo, *color);
    } else if (y1 == y0) {
        if (x1 > x0) { start = x0; hi = x1; }
        else { start = x1; hi = x0; }
        for (lo = start; lo <= hi; lo++) line_point(dst, lo, y0, *color);
    } else {
        slope = (f32)(y1 - y0) / (x1 - x0);
        error = 0.0f;
        line_point(dst, x0, y0, *color);
        if (slope < 0.0f) {
            if (x0 > x1) { tmp = x0; x0 = x1; x1 = tmp; y0 = y1; }
            while (x0 < x1) {
                if (slope > -1.0f) line_point(dst, x0, y0, *color);
                error -= slope;
                x0++;
                while (error > 0.5) {
                    error -= 1.0f;
                    y0--;
                    line_point(dst, x0, y0, *color);
                }
            }
        } else {
            if (x0 > x1) { tmp = x0; x0 = x1; x1 = tmp; }
            if (y0 > y1) y0 = y1;
            while (x0 < x1) {
                if (slope < 1.0f) line_point(dst, x0, y0, *color);
                error += slope;
                x0++;
                while (error > 0.5) {
                    error -= 1.0f;
                    y0++;
                    line_point(dst, x0, y0, *color);
                }
            }
        }
    }
}
/* fzgx:end fn_3_1B4BC */

/* fzgx:begin fn_3_1BA20 */
/* begin game/vec3.h (deltawave784/fzgx, CC0) */
#ifndef GAME_VEC3_H
#define GAME_VEC3_H

// Three-float vector shared by the main_rel type headers (camera, car, font, ghost,
// live_camera each carried an identical private copy); Vec3f likewise (car, screen_effect,
// stcoli). Hand-owned (librarian).

typedef struct Vec3f {
    f32 x, y, z;
} Vec3f;

#endif  // GAME_VEC3_H

/* end game/vec3.h */


typedef struct { u32 value; } DrawColor;
static inline void draw(void *obj, s16 start, s16 base, DrawColor *items) {
    s32 half;
    s32 y;
    s16 width;
    s32 x;
    s16 i;
    u16 size;
    u32 item;

    size = lbl_3_bss_A2438.unk_C * 2 + 1;
    half = size >> 1;
    i = -half;
    x = base + i;
    y = start - half;
    width = size;
    while (i <= half) {
        item = items->value;
        fn_3_146C0(obj, y, x, width, (EmbColor *)&item);
        x++;
        i++;
    }
}

#pragma opt_propagation off
void fn_3_1BA20(void *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s32 *arg5) {
    s32 v7, v1, v4, v3, v5;
    s16 v10;
    f32 loc_28;
    f32 t0;
    s16 v24, v22;
    s32 v21, v20, v19, v18;
    s16 v27, v28, v36, v44;
    s32 v26, v35, v43, v51;
    u16 v25, v34, v42, v50;
    s16 v32, v39, v47, v55;
    s32 v31, v40, v48, v54;
    u32 v23, v33, v41, v49;
    DrawColor loc_14, loc_10, loc_C, loc_8;
    f32 v59, v62, v68;

    v1 = arg3 - arg1;
    v4 = arg4 - arg2;
    v10 = __abs(v1) > __abs(v4) ? __abs(v1) : __abs(v4);
    t0 = lbl_8006D118(1.0f, &loc_28);
    v21 = (v10 * t0);
    v19 = (2.0f + (1.0f + ((-2.0f * loc_28) * v10)));
    v18 = (1.0f + (2.0f + ((-4.0f * loc_28) * v10)));
    v20 = 0;
    while ((s16)v21 >= 0) {
        v22 = v20;
        v24 = v21;
        loc_14 = *(DrawColor *)arg5;
        draw(arg0, arg1 + v24, arg2 + v22, &loc_14);
        loc_10 = *(DrawColor *)arg5;
        draw(arg0, arg1 - v24, arg2 + v22, &loc_10);
        loc_C = *(DrawColor *)arg5;
        draw(arg0, arg1 + v24, arg2 - v22, &loc_C);
        loc_8 = *(DrawColor *)arg5;
        draw(arg0, arg1 - v24, arg2 - v22, &loc_8);
        if ((s16)v19 < 0) {
            v20++;
            v19 = ((s16)v19 + (2.0f + (4.0f * (s16)v20)));
            v18 = ((s16)v18 + (4.0f * (s16)v20));
        } else if ((s16)v18 >= 0) {
            v21--;
            v19 = ((s16)v19 - (4.0f * (s16)v21));
            v18 = ((s16)v18 - ((4.0f * (s16)v21) - 2.0f));
        } else {
            v20++;
            v21--;
            v19 = ((s16)v19 + (2.0f + ((4.0f * (s16)v20) - (4.0f * (s16)v21))));
            v18 = ((s16)v18 + (2.0f + ((4.0f * (s16)v20) - (4.0f * (s16)v21))));
        }
    }
}
/* fzgx:end fn_3_1BA20 */

/* fzgx:begin fn_3_1BF08 */

void fn_3_1BF08(void *data, s16 x1, s16 y1, s16 x2, s16 y2, u32 *color) {
s32 dx = x2 - x1;
s32 dy = y2 - y1;
s16 radius;
f32 scale;
f32 step;
f32 k;
s16 x;
s16 y;
s16 d1;
s16 d2;
u32 c0;
u32 c1;
radius = __abs(dx) > __abs(dy) ? __abs(dx) : __abs(dy);
k = ((f32)lbl_8006D118(1.0f, (f32 *)(f32 *)(&scale)));
x = radius * k;
d1 = 2.0f + (1.0f + (f32)((f32)(-2.0f * scale) * radius));
d2 = 1.0f + (2.0f + (f32)((f32)(-4.0f * scale) * radius));
y = 0;
while (x >= 0) {
c0 = *color;
fn_3_1B4BC(data, x1 - x, y1 - y, x1 + x, y1 - y, (LineColor *)(u32 *)(&c0));
c1 = *color;
fn_3_1B4BC(data, x1 - x, y1 + y, x1 + x, y1 + y, (LineColor *)(u32 *)(&c1));
if (d1 < 0) {
y++;
d1 = d1 + (2.0f + 4.0f * y);
d2 = d2 + 4.0f * y;
} else if (d2 >= 0) {
x--;
d1 = d1 - 4.0f * x;
d2 = d2 - (4.0f * x - 2.0f);
} else {
y++;
x--;
d1 = d1 + (2.0f + ((f32)(4.0f * y) - (f32)(4.0f * x)));
d2 = d2 + (2.0f + ((f32)(4.0f * y) - (f32)(4.0f * x)));
}
}
}
/* fzgx:end fn_3_1BF08 */
