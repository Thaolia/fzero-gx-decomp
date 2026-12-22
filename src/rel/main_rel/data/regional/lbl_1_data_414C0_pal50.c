/* PAL fragment (r810 round 5 lot 50): USA data units rebuilt at the PAL addresses (delta by segment); alignments lowered to the PAL address. */
#include "types.h"
/* PAL: 4 byte(s) of the retail object before the run, so the section starts 8-aligned (data scaffold, not game code) */
#pragma explicit_zero_data on
__declspec(section ".data") char fzgx_gap_4A5F8[4] __attribute__((aligned(8))) = {0x25, 0x73, 0x2E, 0x00};
#pragma explicit_zero_data reset


extern char lbl_1_data_414C0[24];
#if defined(VERSION_GFZP01) && !defined(__MWERKS__)
/* Host only. PAL's text table lbl_1_data_414D8 (PAL .data 0x4A688, 0x1F8 bytes) has 21 rows of six language cells (English, German, French, Spanish, Italian,
   Japanese); the USA member (weak under PAL) has 20 rows and the placeholder 4122C in the four European cells of most rows, so id 20 (DRAW_CASE_PAL(4, 20, ...) of
   fn_1_13ABA8) read the object that follows the member. The cells are PAL's: the USA-named objects are the same text in both versions (bytes compared with the
   USA member), the objects named by their PAL address do not exist in USA and are defined here at their retail text. */
extern char lbl_1_data_4120C[];
extern char lbl_1_data_4122C[];
extern char lbl_1_data_41230[];
extern char lbl_1_data_41274[];
extern char lbl_1_data_41294[];
extern char lbl_1_data_412B8[];
extern char lbl_1_data_41340[];
extern char lbl_1_data_41348[];
extern char lbl_1_data_41350[];
extern char lbl_1_data_41358[];
extern char lbl_1_data_41364[];
extern char lbl_1_data_41374[];
extern char lbl_1_data_41388[];
extern char lbl_1_data_41390[];
extern char lbl_1_data_4139C[];
extern char lbl_1_data_413A4[];
extern char lbl_1_data_413B0[];
extern char lbl_1_data_413C0[];
extern char lbl_1_data_413D0[];
extern char lbl_1_data_413E0[];
extern char lbl_1_data_413EC[];
extern char lbl_1_data_413F8[];
extern char lbl_1_data_41400[];
extern char lbl_1_data_41408[];
extern char lbl_1_data_41410[];
extern char lbl_1_data_41418[];
extern char lbl_1_data_41420[];
extern char lbl_1_data_41428[];
extern char lbl_1_data_41430[];
extern char lbl_1_data_41438[];
extern char lbl_1_data_41448[];
extern char lbl_1_data_41458[];
extern char lbl_1_data_41468[];
extern char lbl_1_data_41484[];
extern char lbl_1_data_4148C[];
extern char lbl_1_data_4149C[];
extern char lbl_1_data_414A8[];
static char fzgx_pal_414D8_49FAC[] = "Dr\374cke \203\255 nach rechts oder links, um die Einstellung des Gleiters zu w\344hlen.";  /* PAL 0x49fac */
static char fzgx_pal_414D8_49FFC[] = "Utilisez le Stick directionnel pour la mise au point de la machine.";  /* PAL 0x49ffc */
static char fzgx_pal_414D8_4A040[] = "Mueve el Stick de Control a derecha o izquierda para seleccionar la configuraci\363n de la nave.";  /* PAL 0x4a040 */
static char fzgx_pal_414D8_4A0A0[] = "Muovi il Control Stick a sinistra e a destra per  scegliere le impostazioni vettura.";  /* PAL 0x4a0a0 */
static char fzgx_pal_414D8_4A0F8[] = "\203R\203\223\203g\203\215\201[\203\213\203X\203e\203B\203b\203N\202\314\215\266\211E\202\305\201A\203}\203V\203\223\202\360\203Z\203b\203e\203B\203\223\203O\202\265\202\304\202\255\202\276\202\263\202\242\201B";  /* PAL 0x4a0f8 */
static char fzgx_pal_414D8_4A144[] = " O.K.";  /* PAL 0x4a144 */
static char fzgx_pal_414D8_4A14C[] = " Confirmer";  /* PAL 0x4a14c */
static char fzgx_pal_414D8_4A158[] = " Confirmar";  /* PAL 0x4a158 */
static char fzgx_pal_414D8_4A164[] = " Conferma";  /* PAL 0x4a164 */
static char fzgx_pal_414D8_4A180[] = " Abbruch";  /* PAL 0x4a180 */
static char fzgx_pal_414D8_4A18C[] = " Annuler";  /* PAL 0x4a18c */
static char fzgx_pal_414D8_4A198[] = " Cancelar";  /* PAL 0x4a198 */
static char fzgx_pal_414D8_4A1A4[] = " Esci";  /* PAL 0x4a1a4 */
static char fzgx_pal_414D8_4A1C8[] = " Farbe \344ndern";  /* PAL 0x4a1c8 */
static char fzgx_pal_414D8_4A1D8[] = " Changer de couleur";  /* PAL 0x4a1d8 */
static char fzgx_pal_414D8_4A1EC[] = " Cambiar color";  /* PAL 0x4a1ec */
static char fzgx_pal_414D8_4A1FC[] = " Cambia colore";  /* PAL 0x4a1fc */
static char fzgx_pal_414D8_4A214[] = " Return";  /* PAL 0x4a214 */
static char fzgx_pal_414D8_4A21C[] = " Zur\374ck";  /* PAL 0x4a21c */
static char fzgx_pal_414D8_4A224[] = " Retour";  /* PAL 0x4a224 */
static char fzgx_pal_414D8_4A22C[] = " Volver";  /* PAL 0x4a22c */
static char fzgx_pal_414D8_4A234[] = " Indietro";  /* PAL 0x4a234 */
static char fzgx_pal_414D8_4A254[] = " L\366schen ";  /* PAL 0x4a254 */
static char fzgx_pal_414D8_4A260[] = " Effacer ";  /* PAL 0x4a260 */
static char fzgx_pal_414D8_4A26C[] = " Borrar ";  /* PAL 0x4a26c */
static char fzgx_pal_414D8_4A278[] = " Cancella ";  /* PAL 0x4a278 */
static char fzgx_pal_414D8_4A298[] = " Geist laden";  /* PAL 0x4a298 */
static char fzgx_pal_414D8_4A2A8[] = " Charger un fant\364me";  /* PAL 0x4a2a8 */
static char fzgx_pal_414D8_4A2BC[] = " Cargar fantasmas";  /* PAL 0x4a2bc */
static char fzgx_pal_414D8_4A2D0[] = " Fantasma";  /* PAL 0x4a2d0 */
static char fzgx_pal_414D8_4A2FC[] = " W\344hle Geist!";  /* PAL 0x4a2fc */
static char fzgx_pal_414D8_4A30C[] = " S\351lection du fant\364me";  /* PAL 0x4a30c */
static char fzgx_pal_414D8_4A324[] = " Elegir fantasma";  /* PAL 0x4a324 */
static char fzgx_pal_414D8_4A338[] = " Seleziona";  /* PAL 0x4a338 */
static char fzgx_pal_414D8_4A374[] = " Drehen";  /* PAL 0x4a374 */
static char fzgx_pal_414D8_4A37C[] = " Pivoter";  /* PAL 0x4a37c */
static char fzgx_pal_414D8_4A388[] = " Girar";  /* PAL 0x4a388 */
static char fzgx_pal_414D8_4A390[] = " Ruota";  /* PAL 0x4a390 */
static char fzgx_pal_414D8_4A3A8[] = " Umdrehen";  /* PAL 0x4a3a8 */
static char fzgx_pal_414D8_4A3B4[] = " Inverser";  /* PAL 0x4a3b4 */
static char fzgx_pal_414D8_4A3C0[] = " Invertir";  /* PAL 0x4a3c0 */
static char fzgx_pal_414D8_4A3CC[] = " Rovescia";  /* PAL 0x4a3cc */
static char fzgx_pal_414D8_4A3E8[] = " Hilfe";  /* PAL 0x4a3e8 */
static char fzgx_pal_414D8_4A3F0[] = " Aide";  /* PAL 0x4a3f0 */
static char fzgx_pal_414D8_4A3F8[] = " Ayuda";  /* PAL 0x4a3f8 */
static char fzgx_pal_414D8_4A400[] = " Aiuto";  /* PAL 0x4a400 */
static char fzgx_pal_414D8_4A418[] = " Speichern";  /* PAL 0x4a418 */
static char fzgx_pal_414D8_4A424[] = " Sauvegarder";  /* PAL 0x4a424 */
static char fzgx_pal_414D8_4A434[] = " Guardar";  /* PAL 0x4a434 */
static char fzgx_pal_414D8_4A440[] = " Salva";  /* PAL 0x4a440 */
static char fzgx_pal_414D8_4A460[] = " Fuhrpark laden";  /* PAL 0x4a460 */
static char fzgx_pal_414D8_4A470[] = " Charger le garage";  /* PAL 0x4a470 */
static char fzgx_pal_414D8_4A484[] = " Cargar garaje";  /* PAL 0x4a484 */
static char fzgx_pal_414D8_4A494[] = " Carica Garage";  /* PAL 0x4a494 */
static char fzgx_pal_414D8_4A4D4[] = " Peel off ";  /* PAL 0x4a4d4 */
static char fzgx_pal_414D8_4A4E0[] = " Abziehen";  /* PAL 0x4a4e0 */
static char fzgx_pal_414D8_4A4EC[] = " Enlever";  /* PAL 0x4a4ec */
static char fzgx_pal_414D8_4A4F8[] = " Quitar";  /* PAL 0x4a4f8 */
static char fzgx_pal_414D8_4A500[] = " Rimuovi";  /* PAL 0x4a500 */
static char fzgx_pal_414D8_4A524[] = " Schwierigkeitsgrad:";  /* PAL 0x4a524 */
static char fzgx_pal_414D8_4A53C[] = " Difficult\351:";  /* PAL 0x4a53c */
static char fzgx_pal_414D8_4A54C[] = " Dificultad:";  /* PAL 0x4a54c */
static char fzgx_pal_414D8_4A55C[] = " Difficolt\340:";  /* PAL 0x4a55c */
static char fzgx_pal_414D8_4A590[] = "Die n\344chste Strecke ist %s.";  /* PAL 0x4a590 */
static char fzgx_pal_414D8_4A5AC[] = "Prochaine course: %s.";  /* PAL 0x4a5ac */
static char fzgx_pal_414D8_4A5C4[] = "El siguiente circuito es %s.";  /* PAL 0x4a5c4 */
static char fzgx_pal_414D8_4A5E4[] = "La prossima pista \350 %s.";  /* PAL 0x4a5e4 */
static char fzgx_pal_414D8_4A614[] = " Save changes";  /* PAL 0x4a614 */
static char fzgx_pal_414D8_4A624[] = " \304nderungen speichern";  /* PAL 0x4a624 */
static char fzgx_pal_414D8_4A63C[] = " Sauvegarder les changements";  /* PAL 0x4a63c */
static char fzgx_pal_414D8_4A65C[] = " Guardar cambios";  /* PAL 0x4a65c */
static char fzgx_pal_414D8_4A670[] = " Salva i cambiamenti";  /* PAL 0x4a670 */
extern const char *fzgx_pal_414D8[21][6] __asm__("lbl_1_data_414D8");
const char *fzgx_pal_414D8[21][6] __attribute__((aligned(8))) = {
    { lbl_1_data_4120C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_41230 },
    { lbl_1_data_41274, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_41294 },
    { lbl_1_data_412B8, fzgx_pal_414D8_49FAC, fzgx_pal_414D8_49FFC, fzgx_pal_414D8_4A040, fzgx_pal_414D8_4A0A0, fzgx_pal_414D8_4A0F8 },
    { lbl_1_data_41340, fzgx_pal_414D8_4A144, fzgx_pal_414D8_4A14C, fzgx_pal_414D8_4A158, fzgx_pal_414D8_4A164, lbl_1_data_41348 },
    { lbl_1_data_41350, fzgx_pal_414D8_4A180, fzgx_pal_414D8_4A18C, fzgx_pal_414D8_4A198, fzgx_pal_414D8_4A1A4, lbl_1_data_41358 },
    { lbl_1_data_41364, fzgx_pal_414D8_4A1C8, fzgx_pal_414D8_4A1D8, fzgx_pal_414D8_4A1EC, fzgx_pal_414D8_4A1FC, lbl_1_data_41374 },
    { fzgx_pal_414D8_4A214, fzgx_pal_414D8_4A21C, fzgx_pal_414D8_4A224, fzgx_pal_414D8_4A22C, fzgx_pal_414D8_4A234, lbl_1_data_41388 },
    { lbl_1_data_41390, fzgx_pal_414D8_4A254, fzgx_pal_414D8_4A260, fzgx_pal_414D8_4A26C, fzgx_pal_414D8_4A278, lbl_1_data_4139C },
    { lbl_1_data_413A4, fzgx_pal_414D8_4A298, fzgx_pal_414D8_4A2A8, fzgx_pal_414D8_4A2BC, fzgx_pal_414D8_4A2D0, lbl_1_data_413B0 },
    { lbl_1_data_413C0, fzgx_pal_414D8_4A2FC, fzgx_pal_414D8_4A30C, fzgx_pal_414D8_4A324, fzgx_pal_414D8_4A338, lbl_1_data_413D0 },
    { lbl_1_data_413E0, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_413EC },
    { lbl_1_data_413F8, fzgx_pal_414D8_4A374, fzgx_pal_414D8_4A37C, fzgx_pal_414D8_4A388, fzgx_pal_414D8_4A390, lbl_1_data_41400 },
    { lbl_1_data_41408, fzgx_pal_414D8_4A3A8, fzgx_pal_414D8_4A3B4, fzgx_pal_414D8_4A3C0, fzgx_pal_414D8_4A3CC, lbl_1_data_41410 },
    { lbl_1_data_41418, fzgx_pal_414D8_4A3E8, fzgx_pal_414D8_4A3F0, fzgx_pal_414D8_4A3F8, fzgx_pal_414D8_4A400, lbl_1_data_41420 },
    { lbl_1_data_41428, fzgx_pal_414D8_4A418, fzgx_pal_414D8_4A424, fzgx_pal_414D8_4A434, fzgx_pal_414D8_4A440, lbl_1_data_41430 },
    { lbl_1_data_41438, fzgx_pal_414D8_4A460, fzgx_pal_414D8_4A470, fzgx_pal_414D8_4A484, fzgx_pal_414D8_4A494, lbl_1_data_41448 },
    { lbl_1_data_41458, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_41468 },
    { fzgx_pal_414D8_4A4D4, fzgx_pal_414D8_4A4E0, fzgx_pal_414D8_4A4EC, fzgx_pal_414D8_4A4F8, fzgx_pal_414D8_4A500, lbl_1_data_41484 },
    { lbl_1_data_4148C, fzgx_pal_414D8_4A524, fzgx_pal_414D8_4A53C, fzgx_pal_414D8_4A54C, fzgx_pal_414D8_4A55C, lbl_1_data_4149C },
    { lbl_1_data_414A8, fzgx_pal_414D8_4A590, fzgx_pal_414D8_4A5AC, fzgx_pal_414D8_4A5C4, fzgx_pal_414D8_4A5E4, lbl_1_data_414C0 },
    { fzgx_pal_414D8_4A614, fzgx_pal_414D8_4A624, fzgx_pal_414D8_4A63C, fzgx_pal_414D8_4A65C, fzgx_pal_414D8_4A670, lbl_1_data_4122C }
};
#endif



#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_414C0[24] __attribute__((aligned(4))) = "\216\237\202\314\203R\201[\203X\202\315%s\202\305\202\267\201B\000\000\000";
#pragma explicit_zero_data reset

