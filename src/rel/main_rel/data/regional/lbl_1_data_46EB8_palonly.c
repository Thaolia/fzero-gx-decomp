/* PAL fragment (M-160 pilot): the PAL-only .data run 0x46EB8..0x47B80 of main_rel (strings of the story/shop menus in six languages,
   pointer tables with the retail relocation targets, raw gap objects); PAL retail bytes written as C; data scaffold, not game code.
   Placed by `pal_split` (explicit PAL addresses): the run has no USA counterpart. */
#include "types.h"

typedef struct { u32 v0[5]; u8 *p1[10]; } PalData_lbl_1_data_47A5C;
typedef struct { u32 v0[5]; u8 *p1[10]; u32 v2; } PalData_lbl_1_data_47B40;

extern u8 lbl_1_data_46EB8[160];
extern char lbl_1_data_46F58[8];
extern char lbl_1_data_46F60[12];
extern char lbl_1_data_46F6C[12];
extern char lbl_1_data_46F78[8];
extern char lbl_1_data_46F80[12];
extern char lbl_1_data_46F8C[8];
extern char lbl_1_data_46F94[8];
extern char lbl_1_data_46F9C[12];
extern char lbl_1_data_46FA8[8];
extern char lbl_1_data_46FB0[8];
extern char lbl_1_data_46FB8[8];
extern char lbl_1_data_46FC0[8];
extern char lbl_1_data_46FC8[8];
extern char lbl_1_data_46FD0[12];
extern char lbl_1_data_46FDC[12];
extern char lbl_1_data_46FE8[8];
extern char lbl_1_data_46FF0[4];
extern char lbl_1_data_46FF4[8];
extern char lbl_1_data_46FFC[8];
extern char lbl_1_data_47004[12];
extern char lbl_1_data_47010[36];
extern char lbl_1_data_47034[32];
extern char lbl_1_data_47054[40];
extern char lbl_1_data_4707C[40];
extern char lbl_1_data_470A4[36];
extern char lbl_1_data_470C8[48];
extern char lbl_1_data_470F8[32];
extern char lbl_1_data_47118[36];
extern char lbl_1_data_4713C[44];
extern char lbl_1_data_47168[40];
extern char lbl_1_data_47190[36];
extern char lbl_1_data_471B4[36];
extern char lbl_1_data_471D8[40];
extern char lbl_1_data_47200[44];
extern char lbl_1_data_4722C[44];
extern char lbl_1_data_47258[40];
extern char lbl_1_data_47280[44];
extern char lbl_1_data_472AC[28];
extern char lbl_1_data_472C8[36];
extern char lbl_1_data_472EC[36];
extern char lbl_1_data_47310[40];
extern char lbl_1_data_47338[40];
extern char lbl_1_data_47360[36];
extern char lbl_1_data_47384[32];
extern char lbl_1_data_473A4[40];
extern char lbl_1_data_473CC[44];
extern char lbl_1_data_473F8[36];
extern char lbl_1_data_4741C[40];
extern char lbl_1_data_47444[40];
extern char lbl_1_data_4746C[24];
extern char lbl_1_data_47484[24];
extern char lbl_1_data_4749C[24];
extern char lbl_1_data_474B4[24];
extern char lbl_1_data_474CC[32];
extern char lbl_1_data_474EC[24];
extern char lbl_1_data_47504[24];
extern char lbl_1_data_4751C[32];
extern char lbl_1_data_4753C[32];
extern char lbl_1_data_4755C[36];
extern char lbl_1_data_47580[40];
extern char lbl_1_data_475A8[40];
extern char lbl_1_data_475D0[28];
extern char lbl_1_data_475EC[32];
extern char lbl_1_data_4760C[32];
extern char lbl_1_data_4762C[32];
extern char lbl_1_data_4764C[32];
extern char lbl_1_data_4766C[36];
extern char lbl_1_data_47690[24];
extern char lbl_1_data_476A8[40];
extern char lbl_1_data_476D0[44];
extern char lbl_1_data_476FC[36];
extern char lbl_1_data_47720[40];
extern char lbl_1_data_47748[48];
extern char lbl_1_data_47778[32];
extern char lbl_1_data_47798[40];
extern char lbl_1_data_477C0[48];
extern char lbl_1_data_477F0[44];
extern char lbl_1_data_4781C[32];
extern char lbl_1_data_4783C[40];
extern char lbl_1_data_47864[28];
extern char lbl_1_data_47880[16];
extern char lbl_1_data_47890[16];
extern char lbl_1_data_478A0[16];
extern char lbl_1_data_478B0[12];
extern char lbl_1_data_478BC[12];
extern char lbl_1_data_478C8[16];
extern char lbl_1_data_478D8[16];
extern char lbl_1_data_478E8[28];
extern char lbl_1_data_47904[28];
extern char lbl_1_data_47920[20];
extern char lbl_1_data_47934[20];
extern char lbl_1_data_47948[16];
extern char lbl_1_data_47958[12];
extern char lbl_1_data_47964[16];
extern char lbl_1_data_47974[16];
extern char lbl_1_data_47984[12];
extern u8 lbl_1_data_47990[28];
extern char lbl_1_data_479AC[16];
extern char lbl_1_data_479BC[20];
extern char lbl_1_data_479D0[20];
extern char lbl_1_data_479E4[20];
extern char lbl_1_data_479F8[20];
extern char lbl_1_data_47A0C[20];
extern char lbl_1_data_47A20[20];
extern char lbl_1_data_47A34[20];
extern char lbl_1_data_47A48[20];
extern PalData_lbl_1_data_47A5C lbl_1_data_47A5C;
extern char lbl_1_data_47A98[16];
extern char lbl_1_data_47AA8[20];
extern char lbl_1_data_47ABC[20];
extern char lbl_1_data_47AD0[20];
extern char lbl_1_data_47AE4[20];
extern char lbl_1_data_47AF8[20];
extern char lbl_1_data_47B0C[16];
extern char lbl_1_data_47B1C[16];
extern char lbl_1_data_47B2C[20];
extern PalData_lbl_1_data_47B40 lbl_1_data_47B40;

#pragma explicit_zero_data on
__declspec(section ".data") u8 lbl_1_data_46EB8[160] __attribute__((aligned(8))) = {0x5B, 0x43, 0x61, 0x72, 0x20, 0x20, 0x20, 0x5D, 0x25, 0x73, 0x0A, 0x00, 0x4E, 0x75, 0x6D, 0x20, 0x25, 0x64, 0x0A, 0x00, 0x5B, 0x43, 0x5F, 0x53, 0x68, 0x6F, 0x70, 0x5D, 0x25, 0x73, 0x0A, 0x00, 0x5B, 0x50, 0x61, 0x72, 0x74, 0x73, 0x20, 0x5D, 0x25, 0x73, 0x0A, 0x00, 0x5B, 0x50, 0x5F, 0x53, 0x68, 0x6F, 0x70, 0x5D, 0x25, 0x73, 0x0A, 0x00, 0x5B, 0x43, 0x6F, 0x75, 0x72, 0x73, 0x65, 0x20, 0x20, 0x20, 0x20, 0x5D, 0x25, 0x64, 0x0A, 0x00, 0x5B, 0x43, 0x6F, 0x75, 0x72, 0x73, 0x65, 0x53, 0x68, 0x6F, 0x70, 0x5D, 0x25, 0x64, 0x0A, 0x00, 0x5B, 0x4D, 0x75, 0x73, 0x69, 0x63, 0x20, 0x20, 0x20, 0x20, 0x20, 0x5D, 0x25, 0x64, 0x0A, 0x00, 0x5B, 0x4D, 0x75, 0x73, 0x69, 0x63, 0x20, 0x53, 0x68, 0x6F, 0x70, 0x5D, 0x25, 0x64, 0x0A, 0x00, 0x5B, 0x47, 0x68, 0x6F, 0x73, 0x74, 0x53, 0x68, 0x6F, 0x70, 0x25, 0x32, 0x64, 0x5D, 0x25, 0x64, 0x0A, 0x00, 0x00, 0x00, 0x5B, 0x47, 0x68, 0x6F, 0x73, 0x74, 0x20, 0x20, 0x20, 0x20, 0x25, 0x32, 0x64, 0x5D, 0x25, 0x64, 0x0A, 0x00, 0x00, 0x00};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_46F58[8] __attribute__((aligned(8))) = "Story\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_46F60[12] __attribute__((aligned(8))) = "Aventure\000\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_46F6C[12] __attribute__((aligned(4))) = "Historia\000\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_46F78[8] __attribute__((aligned(8))) = "Storia\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_46F80[12] __attribute__((aligned(8))) = "\203X\203g\201[\203\212\201[\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_46F8C[8] __attribute__((aligned(4))) = "Course\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_46F94[8] __attribute__((aligned(4))) = "Strecke\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_46F9C[12] __attribute__((aligned(4))) = "Circuito\000\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_46FA8[8] __attribute__((aligned(8))) = "Pista\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_46FB0[8] __attribute__((aligned(8))) = "\203R\201[\203X\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_46FB8[8] __attribute__((aligned(8))) = "Ghost\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_46FC0[8] __attribute__((aligned(8))) = "Geist\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_46FC8[8] __attribute__((aligned(8))) = "Fant\364me\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_46FD0[12] __attribute__((aligned(8))) = "Fantasma\000\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_46FDC[12] __attribute__((aligned(4))) = "\203S\201[\203X\203g\000\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_46FE8[8] __attribute__((aligned(8))) = "Sound\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_46FF0[4] __attribute__((aligned(8))) = "Son\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_46FF4[8] __attribute__((aligned(4))) = "Sonido\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_46FFC[8] __attribute__((aligned(4))) = "Musica\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_47004[12] __attribute__((aligned(4))) = "\203T\203E\203\223\203h\000\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_47010[36] __attribute__((aligned(8))) = "Prologue Black Shadow's Disgrace\000\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_47034[32] __attribute__((aligned(4))) = "Prolog Black Shadows Schande\000\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_47054[40] __attribute__((aligned(4))) = "Prologue La disgr\342ce de Black Shadow\000\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4707C[40] __attribute__((aligned(4))) = "Pr\363logo Black Shadow cae en desgracia\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_470A4[36] __attribute__((aligned(4))) = "Prologo La vergogna di Black Shadow\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_470C8[48] __attribute__((aligned(8))) = "\203U\203X\203g\201[\203\212\201[\203I\203u\203L\203\203\203v\203e\203\223\203t\203@\203\213\203R\203\223 \203v\203\215\203\215\201[\203O\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_470F8[32] __attribute__((aligned(8))) = "Chapter 1 Captain Falcon Trains\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_47118[36] __attribute__((aligned(8))) = "Kapitel 1 Captain Falcons Training\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4713C[44] __attribute__((aligned(4))) = "Chapitre 1 L'entra\356nement de Captain Falcon\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_47168[40] __attribute__((aligned(8))) = "Cap\355tulo 1 El Captain Falcon se entrena\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_47190[36] __attribute__((aligned(8))) = "Capitolo 1 Captain Falcon si allena\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_471B4[36] __attribute__((aligned(4))) = "\221\3461\230b \203L\203\203\203v\203e\203\223\203t\203@\203\213\203R\203\223\202\314\223\301\214P\000\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_471D8[40] __attribute__((aligned(8))) = "Chapter 2 Goroh: The Vengeful Samurai\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_47200[44] __attribute__((aligned(8))) = "Kapitel 2 Goroh: Der rachs\374chtige Samurai\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4722C[44] __attribute__((aligned(4))) = "Chapitre 2 Goroh: le samoura\357 vindicatif\000\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_47258[40] __attribute__((aligned(8))) = "Cap\355tulo 2 Goroh: el samurai rencoroso\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_47280[44] __attribute__((aligned(8))) = "Capitolo 2 Goroh: il samurai vendicativo\000\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_472AC[28] __attribute__((aligned(4))) = "\221\3462\230b \225\234\217Q\202\314\203T\203\200\203\211\203C\203S\203\215\201[\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_472C8[36] __attribute__((aligned(8))) = "Chapter 3 High Stakes in Mute City\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_472EC[36] __attribute__((aligned(4))) = "Kapitel 3 Hohe Ziele in Mute City\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_47310[40] __attribute__((aligned(8))) = "Chapitre 3 Rien ne va plus \340 Mute City\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_47338[40] __attribute__((aligned(8))) = "Cap\355tulo 3 Doble o nada en Mute City\000\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_47360[36] __attribute__((aligned(8))) = "Capitolo 3 Posta alta a Mute City\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_47384[32] __attribute__((aligned(4))) = "\221\3463\230b \203~\203\205\201[\203g\203V\203e\203B\202\305\221\345\217\237\225\211!\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_473A4[40] __attribute__((aligned(4))) = "Chapter 4 Challenge of the Bloody Chain\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_473CC[44] __attribute__((aligned(4))) = "Kapitel 4 Herausforderung der Bloody Chain\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_473F8[36] __attribute__((aligned(8))) = "Chapitre 4 Le d\351fi de Bloody Chain\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4741C[40] __attribute__((aligned(4))) = "Cap\355tulo 4 El desaf\355o de Bloody Chain\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_47444[40] __attribute__((aligned(4))) = "Capitolo 4 La sfida dei Bloody Chain\000\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4746C[24] __attribute__((aligned(4))) = "\221\3464\230b \211F\222\210\226\134\221\226\221\260\202\314\222\247\220\355\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_47484[24] __attribute__((aligned(4))) = "Chapter 5 Save Jody!\000\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4749C[24] __attribute__((aligned(4))) = "Kapitel 5 Rette Jody!\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_474B4[24] __attribute__((aligned(4))) = "Chapitre 5 Sauvez Jody!\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_474CC[32] __attribute__((aligned(4))) = "Cap\355tulo 5 Falcon salva a Jody\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_474EC[24] __attribute__((aligned(4))) = "Capitolo 5 Salva Jody!\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_47504[24] __attribute__((aligned(4))) = "\221\3465\230b \203W\203\207\203f\203B\202\360\213~\202\246!\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4751C[32] __attribute__((aligned(4))) = "Chapter 6 Black Shadow's Trap\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4753C[32] __attribute__((aligned(4))) = "Kapitel 6 Black Shadows Falle\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4755C[36] __attribute__((aligned(4))) = "Chapitre 6 Le pi\350ge de Black Shadow\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_47580[40] __attribute__((aligned(8))) = "Cap\355tulo 6 La trampa de Black Shadow\000\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_475A8[40] __attribute__((aligned(8))) = "Capitolo 6 La trappola di Black Shadow\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_475D0[28] __attribute__((aligned(8))) = "\221\3466\230b \203u\203\211\203b\203N\203V\203\203\203h\201[\202\314\343\251\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_475EC[32] __attribute__((aligned(4))) = "Chapter 7 The F-ZERO Grand Prix\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4760C[32] __attribute__((aligned(4))) = "Kapitel 7 Der F-ZERO Grand Prix\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4762C[32] __attribute__((aligned(4))) = "Chapitre 7 Le Grand Prix F-ZERO\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4764C[32] __attribute__((aligned(4))) = "Cap\355tulo 7 El Grand Prix F-ZERO\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4766C[36] __attribute__((aligned(4))) = "Capitolo 7 Il Gran Premio F-ZERO\000\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_47690[24] __attribute__((aligned(8))) = "\221\3467\230b F-ZERO\203O\203\211\203\223\203v\203\212\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_476A8[40] __attribute__((aligned(8))) = "Chapter 8 Secrets of the Champion Belt\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_476D0[44] __attribute__((aligned(8))) = "Kapitel 8 Die Geheimnisse des Siegerg\374rtels\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_476FC[36] __attribute__((aligned(4))) = "Chapitre 8 Le secret des ceintures\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_47720[40] __attribute__((aligned(8))) = "Cap\355tulo 8 El secreto de los cinturones\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_47748[48] __attribute__((aligned(8))) = "Capitolo 8 I segreti della cintura del campione\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_47778[32] __attribute__((aligned(8))) = "\221\3468\230b \203`\203\203\203\223\203s\203I\203\223\203x\203\213\203g\202\314\224\351\226\247\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_47798[40] __attribute__((aligned(8))) = "Chapter 9 Finale: Enter the Creators\000\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_477C0[48] __attribute__((aligned(8))) = "Kapitel 9 Finale: Die Sch\366pfer warten auf dich\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_477F0[44] __attribute__((aligned(8))) = "Chapitre 9 Finale: l'arriv\351e des cr\351ateurs\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4781C[32] __attribute__((aligned(4))) = "Cap\355tulo 9 Final: los Creadores\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4783C[40] __attribute__((aligned(4))) = "Capitolo 9 Finale: arrivano i creatori\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_47864[28] __attribute__((aligned(4))) = "\221\3469\230b \221n\221\242\216\345\202\306\202\314\215\305\217I\214\210\220\355\000\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_47880[16] __attribute__((aligned(8))) = "AX Course %s\000\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_47890[16] __attribute__((aligned(8))) = "AX Strecke %s\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_478A0[16] __attribute__((aligned(8))) = "AX Circuito %s\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_478B0[12] __attribute__((aligned(8))) = "AX Pista %s\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_478BC[12] __attribute__((aligned(4))) = "AX\203R\201[\203X %s\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_478C8[16] __attribute__((aligned(8))) = "Staff Ghost %s\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_478D8[16] __attribute__((aligned(8))) = "Top-Geist %s\000\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_478E8[28] __attribute__((aligned(8))) = "Fant\364me des Cr\351ateurs %s\000\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_47904[28] __attribute__((aligned(4))) = "Nave fantasma del equipo %s\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_47920[20] __attribute__((aligned(8))) = "Staff Fantasma %s\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_47934[20] __attribute__((aligned(4))) = "\203X\203^\203b\203t\203S\201[\203X\203g %s\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_47948[16] __attribute__((aligned(8))) = "Sounds of %s\000\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_47958[12] __attribute__((aligned(8))) = "%s Sound\000\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_47964[16] __attribute__((aligned(4))) = "Musique de %s\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_47974[16] __attribute__((aligned(4))) = "Sonidos de %s\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_47984[12] __attribute__((aligned(4))) = "Suoni di %s\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") u8 lbl_1_data_47990[28] __attribute__((aligned(8))) = {0x25, 0x73, 0x82, 0xCC, 0x83, 0x54, 0x83, 0x45, 0x83, 0x93, 0x83, 0x68, 0x00, 0x00, 0x00, 0x00, 0x06, 0x04, 0x05, 0x02, 0x01, 0x19, 0x14, 0x13, 0x16, 0x15, 0x00, 0x00};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_479AC[16] __attribute__((aligned(4))) = "\202b.\203t\203@\203\213\203R\203\223\201@\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_479BC[20] __attribute__((aligned(4))) = "\203T\203\200\203\211\203C\201@\203S\203\215\201[\000\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_479D0[20] __attribute__((aligned(8))) = "\203s\203R\201@\201@\201@\201@\201@\201@\000\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_479E4[20] __attribute__((aligned(4))) = "\203X\203`\203\205\203\217\201[\203g\201@\201@\000\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_479F8[20] __attribute__((aligned(8))) = "\203W\203\207\203f\203B\201@\201@\201@\201@\000\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_47A0C[20] __attribute__((aligned(4))) = "\203W\203\207\203\223\201@\203^\203i\203J\201@\000\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_47A20[20] __attribute__((aligned(8))) = "\203~\203Z\203X\201@\203A\203\215\201[\201@\000\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_47A34[20] __attribute__((aligned(4))) = "\203X\201[\203p\201[\201@\203A\203\215\201[\000\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_47A48[20] __attribute__((aligned(8))) = "\203j\201[\203\213\203Z\203\223\201@\201@\201@\000\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") PalData_lbl_1_data_47A5C lbl_1_data_47A5C __attribute__((aligned(4))) = {
    {0x8353837D, 0x815B8195, 0x83568349, 0x815B8140, 0x00000000}, // fzgx-allow: A1 Shift-JIS text words, not addresses
    {(u8 *)&lbl_1_data_479AC, (u8 *)&lbl_1_data_479BC, (u8 *)&lbl_1_data_479D0, (u8 *)&lbl_1_data_479E4, (u8 *)&lbl_1_data_479F8, (u8 *)&lbl_1_data_47A0C, (u8 *)&lbl_1_data_47A20, (u8 *)&lbl_1_data_47A34, (u8 *)&lbl_1_data_47A48, (u8 *)&lbl_1_data_47A5C}
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_47A98[16] __attribute__((aligned(8))) = "\202b.\202e\202`\202k\202b\202n\202m\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_47AA8[20] __attribute__((aligned(8))) = "\202f\202n\202q\202n\202g\201@\201@\201@\000\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_47ABC[20] __attribute__((aligned(4))) = "\202o\202h\202b\202n\201@\201@\201@\201@\000\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_47AD0[20] __attribute__((aligned(8))) = "\202r\202s\202d\202v\202`\202q\202s\201@\000\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_47AE4[20] __attribute__((aligned(4))) = "\202i\202n\202c\202x\201@\201@\201@\201@\000\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_47AF8[20] __attribute__((aligned(8))) = "\202s\202`\202m\202`\202j\202`\201@\201@\000\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_47B0C[16] __attribute__((aligned(4))) = "\202l.\202`\202q\202q\202n\202v\201@\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_47B1C[16] __attribute__((aligned(4))) = "\202r.\202`\202q\202q\202n\202v\201@\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_47B2C[20] __attribute__((aligned(4))) = "\202m\202d\202d\202k\202r\202d\202m\201@\000\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") PalData_lbl_1_data_47B40 lbl_1_data_47B40 __attribute__((aligned(8))) = {
    {0x82668195, 0x82728140, 0x81408140, 0x81408140, 0x00000000}, // fzgx-allow: A1 Shift-JIS text words, not addresses
    {(u8 *)&lbl_1_data_47A98, (u8 *)&lbl_1_data_47AA8, (u8 *)&lbl_1_data_47ABC, (u8 *)&lbl_1_data_47AD0, (u8 *)&lbl_1_data_47AE4, (u8 *)&lbl_1_data_47AF8, (u8 *)&lbl_1_data_47B0C, (u8 *)&lbl_1_data_47B1C, (u8 *)&lbl_1_data_47B2C, (u8 *)&lbl_1_data_47B40},
    0x00000000
};
#pragma explicit_zero_data reset

