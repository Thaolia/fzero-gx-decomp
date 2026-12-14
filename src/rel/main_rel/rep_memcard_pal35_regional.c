/* PAL (GFZP01) code-only regional fragments of rel/main_rel/rep_memcard.c: the USA blocks of the functions whose PAL retail code is the same. The TU's data is a static section
   scaffold (its objects in retail order; tentative .bss objects get a first-access primer in .fzgxpool; fzgx_gap_* objects stand for the strings and literals the
   other functions of the TU put between them), so that MWCC addresses it off one base register per section as in the whole TU. poolfix retargets the base and
   every scaffold object to the PAL retail symbol and empties the data sections: the data stays the retail one. Symbol names are PAL's. USA does not build this file. */
#include "types.h"
#include "layout_check.h"
#include "rel/main_rel/game_mode.h"
/* replay data loaded from or saved to the memory card, 0x4C bytes */
typedef struct {
    u32 unk_0;
    u8 unk_4;
    u8 pad_5[0x3];
    uptr unk_8;
    u32 unk_C;
    u32 unk_10;
    s8 unk_14;
    u8 pad_15[0x37];
} RepMemcardReplay;
typedef struct {
    u8 unk_0;
    u8 unk_1;
} RepMemcardChar; /* message text state, 0x130 bytes */
typedef struct {
    u32 unk_0;
    u32 unk_4;
    u32 unk_8;
    uptr unk_C;
    RepMemcardChar *unk_10;
    u32 unk_14;
    u32 unk_18;
    u32 unk_1C;
    u32 unk_20;
    u32 unk_24;
    f32 unk_28;
    f32 unk_2C;
    u32 unk_30;
    u8 unk_34;
    u8 unk_35;
    u8 pad_36[0xFA];
} RepMemcardText;
typedef struct {
    u8 pad_0[0x134];
    RepMemcardChar *unk_134;
} RepMemcardSource;
extern int lbl_801A6410;
#ifdef __MWERKS__
extern s16 lbl_1_bss_960;
#endif
extern void *memset(void *dest, int value, u32 size);
extern s32 atoi(u8 *text);
extern void fn_80008BA8(void *dest, void *src, u32 size);
extern f64 fn_80083E84(u8 *text);
extern s32 fn_1_3F8C(char *name, void *func, void *arg, u32 priority);
extern void fn_1_426C(s32 id);
extern void fn_1_435C(uptr arg0);
extern void *fn_1_4630(int heap, s32 size, const char *file, int line);
extern void fn_1_46B4(int heap, void *ptr, const char *file, int line);
extern void fn_1_48418(s32 arg0);
extern void fn_1_484CC(s32 arg0);
extern void fn_1_4955C(f32 x, f32 y);
extern void fn_1_495FC(void);
extern void fn_1_49614(void);
extern void fn_1_4966C(f32 x, f32 y);
extern void fn_1_496FC(f32 x, f32 y);
extern void fn_1_4AF64(void *text, ...);
extern f32 fn_1_4B090(void *text);
extern s32 fn_1_4B16C(void *text);
extern void fn_1_A8EB0(s32 x, s32 y);
extern u8 fn_1_B7C00(void);
extern void fn_1_B9BE0(void);
extern void fn_1_B9C0C(void);
extern void fn_1_B9DE8(RepMemcardReplay *replay);
extern s32 fn_1_BA144(RepMemcardReplay *replay);
extern void fn_1_BC310(RepMemcardReplay *replay);
extern void fn_1_C1394(RepMemcardReplay *replay);
extern s32 fn_1_FA638(void);
extern void fn_1_159440(s32 arg0, s32 arg1);
extern void fn_1_1596DC(s32 arg0);
void fn_1_154798(void);
void fn_1_1548A8(void);
void fn_1_154930(void);
void fn_1_1549B8(void);
void fn_1_154A08(void);
void fn_1_154BE4(void);
void fn_1_154F1C(void);
void fn_1_154FA8(void);
void fn_1_155120(void);
u8 *fn_1_15530C(u8 *text); /* state handlers and their names */
extern void (*lbl_1_data_49A18[5])(void);
u8 fzgx_gap_lbl_1_data_49A94[20] = {1};  /* stands for the strings / literals the other functions of the TU put here */
char *lbl_1_data_49A94[5] = {"REP_MEMCARD_INIT", "REP_MEMCARD_WAIT", "REP_MEMCARD_ACTION_INIT", "REP_MEMCARD_ACTION",
                             "REP_MEMCARD_FINISH"};
s32 lbl_1_data_49AA8 = -1; /* event id */
s32 lbl_1_data_49AAC = -1; /* previous state */
s32 lbl_1_data_49AB0 = -1; /* current state */
s32 lbl_1_data_49AB4 = -1; /* next state */
extern void *lbl_1_bss_8ED90; /* saved replay data */
extern u32 lbl_1_bss_8ED94; /* its size */
extern void *lbl_1_bss_8ED98;
extern uptr lbl_1_bss_8ED9C;
extern u8 lbl_1_bss_8EDA0;
extern RepMemcardReplay lbl_1_bss_8EDA4;
extern RepMemcardText lbl_1_bss_8EDF0;

void fn_1_154708(uptr arg0);
void fn_1_154798(void);
void fn_1_1547FC(void);
void fn_1_1548A8(void);
void fn_1_154930(void);


void fn_1_154BE4(void);
s32 fn_1_154C84(void);
void fn_1_154CC4(s32 state);
void fn_1_154CD0(void *data, u32 size);
u32 fn_1_154D84(void *dest);
u8 fn_1_154E24(void);
void *fn_1_154E34(u32 *size);
void fn_1_154E4C(void);
void fn_1_154ED0(RepMemcardSource *src);
void fn_1_154F1C(void);
void fn_1_154F74(u32 x, u32 y);
void fn_1_154F88(f32 value);
void fn_1_154F98(u32 value);
void fn_1_154FA8(void);
void fn_1_154FC0(void);
void fn_1_154FD8(void);
void fn_1_155120(void);
u8 *fn_1_15530C(u8 *text);
/* .bss objects in retail address order */
#pragma section RX ".fzgxpool"
void *lbl_1_bss_8ED90 = 0;
u32 lbl_1_bss_8ED94 = 0;
void *lbl_1_bss_8ED98 = 0;
uptr lbl_1_bss_8ED9C = 0;
u8 lbl_1_bss_8EDA0 = 0;
RepMemcardReplay lbl_1_bss_8EDA4;
RepMemcardText lbl_1_bss_8EDF0;
__declspec(section ".fzgxpool") static void fzgx_bss_layout_0(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&lbl_1_bss_8EDA4;
    s = *(u8 *)&lbl_1_bss_8EDF0;
}

/* fzgx:begin fn_1_154708 */
void fn_1_154708(uptr arg0) {
    lbl_1_bss_8ED9C = arg0;
    lbl_1_data_49AA8 = -1;
    fn_1_435C(arg0);
    lbl_1_data_49AA8 = fn_1_3F8C("RepMemcardEvent", (void *)fn_1_154798, 0, 18);
    lbl_1_data_49AAC = -1;
    lbl_1_data_49AB0 = -1;
    lbl_1_data_49AB4 = -1;
    lbl_1_bss_8EDA0 = 0;
    lbl_1_bss_8ED98 = 0;
    lbl_1_bss_8ED90 = 0;
    lbl_1_bss_8ED94 = 0;
    fn_1_B9BE0();
}
/* fzgx:end fn_1_154708 */
