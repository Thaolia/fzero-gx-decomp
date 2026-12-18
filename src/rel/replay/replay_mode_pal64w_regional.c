#include "types.h"
#include "font_packet_tail.h"
#include "rel/title/title_garage.h"
#include "rel/main_rel/task_pool.h"
#include "rel/main_rel/game_mode.h"
#include "rel/main_rel/game_task.h"
/* replay_mode.c: the replay scene (fze.replay.rel, one translation unit) */
typedef struct GXColor {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} GXColor;
typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3; /* one racer of the replay (12 bytes) */
typedef struct ReplayRacer {
    u8 unk_0;
    u8 unk_1;
    u8 unk_2;
    u8 unk_3;
    u8 unk_4;
    u8 unk_5;
    u8 unk_6[5];
    u8 unk_B;
} ReplayRacer; /* one machine slot of lbl_1_bss_26B80 (5 bytes) */
typedef struct ReplaySlot {
    u8 unk_0;
    u8 unk_1;
    u8 unk_2;
    u8 unk_3;
    u8 unk_4;
} ReplaySlot; /* one ghost buffer (0x81C0 bytes) */
typedef struct ReplayGhost {
    u8 unk_0[4];
    u8 unk_4[0x81BC];
} ReplayGhost;
typedef struct ReplayEntry {
    u32 a : 15;
    u32 c : 3;
    u32 d : 5;
    u32 e : 5;
    u32 pad0 : 4;
    u32 b : 15;
    u32 f : 5;
    u32 g : 5;
    u32 h : 5;
    u32 pad1 : 2;
    Vec3 pos[4];
    Vec3 rot[4];
    Vec3 v68;
    Vec3 v74;
} ReplayEntry;
typedef struct ReplayData {
    u8 pad0[0xA0];
    u16 count;
    u16 padA2;
    u8 rec[(0xFEF0 - 0xA4) / 7][7];
    u16 numEntries;
    u8 padF2[0x5A];
    ReplayEntry entries[1];
} ReplayData;
typedef struct ReplayState {
    u8 pad_0[0x8];
    u32 unk_8;
    u8 pad_C[0xC];
    u8 unk_18;
    u8 pad_19[0x1F];
    u8 unk_38[4];
    u8 unk_3C[4];
    ReplayData *unk_40;
} ReplayState;
typedef struct ReplayRace {
    u8 pad_0[0x8];
    u16 unk_8;
} ReplayRace;
typedef struct SystemCursor {
    u32 unk_0;
    u8 unk_4;
} SystemCursor; /* the menu panel template of lbl_1_rodata_26F8 (0x58 bytes) */
typedef struct PanelTemplate {
    u32 unk_0;
    f32 unk_4;
    f32 unk_8;
    f32 unk_C;
    u8 pad_10[0x20];
    u32 unk_30;
    u8 pad_34[0x24];
    FONT_PACKET_HOST_TAIL
} PanelTemplate;
typedef struct ReplayScene {
    char *name;
    void (*init)(void);
    void (*main)(void);
    void (*disp)(void);
} ReplayScene;
extern ReplayState lbl_1_bss_7EFD8;
extern ReplayRace lbl_1_bss_8B3A0;
extern ReplaySlot lbl_1_bss_26B80[];
extern u32 lbl_801A63C0;
extern uptr lbl_801A63D0;
extern u32 lbl_801A6410;
extern u32 lbl_801A66B4;
extern void (*lbl_1_bss_7167C)(void);
extern void (*lbl_1_bss_71680)(void);
extern void (*lbl_1_bss_71684)(void);
extern void (*lbl_1_bss_71688)(void);
extern void (*lbl_1_bss_7168C)(void);
extern void (*lbl_1_bss_26C60)(void);
#ifdef __MWERKS__
extern u16 lbl_1_bss_96A;
extern s16 lbl_1_bss_968;
extern s16 lbl_1_bss_962;
extern s16 lbl_1_bss_960;
#endif
extern SystemCursor lbl_1_bss_970;
extern void **lbl_1_bss_6EAD0;
extern u32 lbl_1_bss_6EAB4;
extern const PanelTemplate lbl_1_rodata_26F8;
extern u32 fn_1_F453C(void *stream, u32 *pos, u32 bits);
extern ReplayGhost *fn_1_36AD0(void);
extern void fn_1_F47A0(u32);
extern void fn_1_F4794(u16 count);
extern void fn_80008BA8(void *dst, void *src, u32 size);
extern void fn_80008BEC(void *, int, u32);
extern void fn_1_12F10C(void *);
extern void fn_1_3EF8C(int);
extern void fn_1_3ED8C(void *, u8, u8, u8, u8, u8, u32);
extern void fn_1_3EC88(int, void *);
extern void fn_1_3EFF0(void (*)(void *), u8);
extern void fn_1_3FCB0(s32);
extern void fn_1_3FCD4(s32);
extern u32 fn_1_D0790(void);
extern void fn_1_A8F78(void);
extern u32 fn_1_3F038(void);
extern void *fn_1_45D0(int heap, s32 size, const char *file, int line);
extern void fn_1_3CF0(void *, u32);
extern void fn_1_4A00(s32 enabled, u8 mode, void *value);
extern void fn_1_154708(uptr);
extern void fn_1_154CC4(u32);
extern void fn_1_411A4(u32);
extern void fn_1_479F0(s16);
extern void fn_1_A0680(void);
extern void fn_1_A1588(void *, u8);
extern void fn_1_48418(u32);
extern void fn_1_159440(u32, u32);
extern void fn_1_133DBC(s32);
extern u32 fn_1_134AD4(void);
extern void fn_1_4F734(void *);
extern void fn_1_1380F0(char *);
extern void fn_1_13ABA8(u32);
extern uptr fn_1_435C(uptr);
extern void fn_1_407C(void);
extern s32 fn_1_154C84(void);
extern u8 fn_1_154E24(void);
extern int fn_1_4C10(void);
extern void fn_1_3CC4(void);
extern void fn_1_1596DC(u32);
extern u32 fn_1_484CC(u32);
extern void fn_1_A0AA4(void);
extern void fn_1_47A60(s16);
extern void fn_1_412A0(u32);
extern u32 fn_1_154D84(void *);
extern void fn_1_1547FC(void);
extern void fn_1_41A8(void);
extern void fn_1_46B4(int heap, void *ptr, const char *file, int line);
void fn_13_A6C(GameTaskHooks *callbacks);
void fn_13_AFC(void);
void fn_13_B00(void);
void fn_13_B08(void);
void fn_13_B64(void);
void fn_13_B78(void);
void fn_13_B7C(void);
void fn_13_BCC(void);
void fn_13_CDC(void);
void fn_13_E8C(void);
void fn_13_EF0(void);
void fn_13_F00(void);
#ifndef __MWERKS__
void fn_13_0(void); /* host: the MWCC unit calls it unprototyped before its definition */
#endif
void fn_13_FA8(void);

/* PAL (GFZP01) regional fragments of rel/replay/replay_mode.c: the whole USA translation unit, compiled as USA compiles it (the data it defines fixes the section-base
   addressing and the literal pool order), with every function outside the fragment's window (FZGX_LO..FZGX_HI, block indices) placed in .fzgxpool,
   which the link ignores. Blocks that carry a device marker are not copied: their functions are prototypes and fillers restore the literals and strings they leave in .rodata / .data. USA does not build this file. */
#ifndef FZGX_LO
#define FZGX_LO 1
#define FZGX_HI 0
#endif
#define FZGX_IN(i) ((i) >= FZGX_LO && (i) <= FZGX_HI)
#pragma section code_type ".fzgxpool"
#pragma section code_type ".text"
/* .bss objects in retail address order */
uptr lbl_13_bss_0;
u32 lbl_13_bss_4;
ReplayRacer lbl_13_bss_8[4];
u32 lbl_13_bss_38;
u8 lbl_13_bss_3C;
s32 lbl_13_bss_40;
uptr lbl_13_bss_44;
s8 lbl_13_bss_48;
u32 lbl_13_bss_4C;
s32 lbl_13_bss_50;
u8 lbl_13_bss_54[10];
__declspec(section ".fzgxpool") static void fzgx_bss_layout_0(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&lbl_13_bss_0;
    s = *(u8 *)&lbl_13_bss_4;
    s = *(u8 *)&lbl_13_bss_8;
    s = *(u8 *)&lbl_13_bss_38;
    s = *(u8 *)&lbl_13_bss_3C;
    s = *(u8 *)&lbl_13_bss_40;
    s = *(u8 *)&lbl_13_bss_44;
    s = *(u8 *)&lbl_13_bss_48;
    s = *(u8 *)&lbl_13_bss_4C;
    s = *(u8 *)&lbl_13_bss_50;
    s = *(u8 *)&lbl_13_bss_54;
}
#undef FZGX_SC
#if !FZGX_IN(0)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
extern uptr lbl_13_bss_0;
extern u32 lbl_13_bss_4;
extern ReplayRacer lbl_13_bss_8[4];
extern u32 lbl_13_bss_38;
extern u8 lbl_13_bss_3C;
extern s32 lbl_13_bss_40;
extern uptr lbl_13_bss_44;
extern s8 lbl_13_bss_48;
extern u32 lbl_13_bss_4C;
extern s32 lbl_13_bss_50;
extern u8 lbl_13_bss_54[10];
__declspec(section ".fzgxpool") static void fzgx_fill_B_fn_13_0_0(void) {
    volatile f32 s; volatile f64 d; const char *volatile p;  /* fzgx-allow: S2 filler sinks */
    s = 167.0f;
    s = 38.0f;
    s = 90.0f;
}
static const u32 fzgx_fillt_B_fn_13_0_1[1] = {0xFFFFFFFF};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_13_0_1(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_13_0_1; }  /* fzgx-allow: S2 filler keep */
__declspec(section ".fzgxpool") static void fzgx_fill_B_fn_13_0_2(void) {
    volatile f32 s; volatile f64 d; const char *volatile p;  /* fzgx-allow: S2 filler sinks */
    s = 0.0f;
}
static const u32 fzgx_fillt_B_fn_13_0_3[1] = {0x00000000};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_13_0_3(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_13_0_3; }  /* fzgx-allow: S2 filler keep */
static const u32 fzgx_fillt_B_fn_13_0_4[1] = {0x00000000};  /* fzgx-allow: A1 filler: stands for an item the device-marked block leaves out */
__declspec(section ".fzgxpool") static void fzgx_keep_B_fn_13_0_4(void) { const void *volatile cp; cp = fzgx_fillt_B_fn_13_0_4; }  /* fzgx-allow: S2 filler keep */
#undef FZGX_SC
#if !FZGX_IN(1)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
__declspec(section ".fzgxpool")
static inline u32 replay_read(u32 bits) {
    u32 *pos = &lbl_13_bss_4;
    return fn_1_F453C((void *)lbl_13_bss_0, pos, bits);
}
__declspec(section ".fzgxpool")
static inline f32 replay_read_f32(void) {
    u32 raw;
    f32 value;
    raw = replay_read(32);
    fn_80008BA8(&value, &raw, 4);
    return value;
}
#define REPLAY (lbl_1_bss_7EFD8.unk_40)
FZGX_SC
void fn_13_3FC(void) {
    Obj3C30 header;
    s32 i;
    s32 j;

    fn_1_3EF14(&header);
    REPLAY->numEntries = replay_read(8);
    lbl_1_bss_7EFD8.unk_18 = header.unk_8;
    for (i = 0; i < REPLAY->numEntries; i++) {
        REPLAY->entries[i].a = replay_read(14);
        REPLAY->entries[i].b = replay_read(14);
        REPLAY->entries[i].c = replay_read(4);
        REPLAY->entries[i].d = replay_read(5);
        REPLAY->entries[i].e = replay_read(5);
        REPLAY->entries[i].f = replay_read(5);
        REPLAY->entries[i].g = replay_read(5);
        REPLAY->entries[i].h = replay_read(5);
        for (j = 0; j < lbl_1_bss_7EFD8.unk_18; j++) {
            REPLAY->entries[i].pos[j].x = replay_read_f32();
            REPLAY->entries[i].pos[j].y = replay_read_f32();
            REPLAY->entries[i].pos[j].z = replay_read_f32();
            REPLAY->entries[i].rot[j].x = replay_read_f32();
            REPLAY->entries[i].rot[j].y = replay_read_f32();
            REPLAY->entries[i].rot[j].z = replay_read_f32();
        }
        REPLAY->entries[i].v68.x = replay_read_f32();
        REPLAY->entries[i].v68.y = replay_read_f32();
        REPLAY->entries[i].v68.z = replay_read_f32();
        REPLAY->entries[i].v74.x = replay_read_f32();
        REPLAY->entries[i].v74.y = replay_read_f32();
        REPLAY->entries[i].v74.z = replay_read_f32();
    }
    REPLAY->count = replay_read(14);
    for (i = 0; i <= REPLAY->count; i++) {
        REPLAY->rec[i][0] = replay_read(8);
        REPLAY->rec[i][3] = replay_read(8);
        REPLAY->rec[i][4] = replay_read(7);
        REPLAY->rec[i][5] = replay_read(7);
        REPLAY->rec[i][6] = replay_read(8);
        REPLAY->rec[i][1] = replay_read(8);
        REPLAY->rec[i][2] = replay_read(8);
    }
    fn_1_F4794(REPLAY->count);
    REPLAY->count = 0;
}
#undef FZGX_SC
#if !FZGX_IN(2)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
int fn_13_A40(void) {
    return 0;
}
#undef FZGX_SC
#if !FZGX_IN(3)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
s32 fn_13_A48(void) {
    fn_1_D0790();
    return 0;
}
#undef FZGX_SC
#if !FZGX_IN(4)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_13_A6C(GameTaskHooks *callbacks) {
    callbacks->unk_CC = (GameTaskHook)fn_13_A40;
    callbacks->unk_AC = (GameTaskHook)fn_13_A48;
    lbl_13_bss_38 = 0;
}
#undef FZGX_SC
#if !FZGX_IN(5)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void _prolog(void) {
    lbl_1_bss_7167C = fn_13_AFC;
    lbl_1_bss_71680 = fn_13_B00;
    lbl_1_bss_71684 = fn_13_B08;
    lbl_1_bss_96A = 0xA8;
    fn_1_A8F78();
    lbl_13_bss_3C = 0;
}
#undef FZGX_SC
#if !FZGX_IN(6)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_13_AFC(void) {
}
#undef FZGX_SC
#if !FZGX_IN(7)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_13_B00(void) {
}
#undef FZGX_SC
#if !FZGX_IN(8)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void _epilog(void) {
}
#undef FZGX_SC
#if !FZGX_IN(9)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
ReplayScene lbl_13_data_18[3] = {
    {"menu", fn_13_BCC, fn_13_CDC, fn_13_E8C},
    {"watch", fn_13_B64, fn_13_B7C, fn_13_B78},
    {"wait", fn_13_EF0, fn_13_F00, fn_13_FA8},
};
FZGX_SC
void fn_13_B08(void) {
    ReplayScene *scene = lbl_13_data_18;

    scene += lbl_1_bss_962 - 0xA7;
    lbl_1_bss_71688 = scene->main;
    lbl_1_bss_7168C = scene->disp;
    scene->init();
}
#undef FZGX_SC
#if !FZGX_IN(10)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_13_B64(void) {
    lbl_1_bss_26C60 = fn_13_3FC;
}
#undef FZGX_SC
#if !FZGX_IN(11)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_13_B78(void) {
}
#undef FZGX_SC
#if !FZGX_IN(12)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_13_B7C(void) {
    if ((s32)fn_1_3F038() != 0) {
        lbl_13_bss_3C = 1;
        lbl_1_bss_96A = 0xA9;
        lbl_13_bss_40 = 0xA7;
    }
}
#undef FZGX_SC
#if !FZGX_IN(13)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
void menu_panel(void);
__declspec(section ".fzgxpool") static void fzgx_fill_B_fn_13_BCC_0(void) {
    volatile f32 s; volatile f64 d; const char *volatile p;  /* fzgx-allow: S2 filler sinks */
    p = "replay_mode.c";
}
#undef FZGX_SC
#if !FZGX_IN(14)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
char *lbl_13_data_98[6] = {
    "Use \x83\xAD or \x83\xB5 to choose. ",
    "",
    "",
    "",
    "",
    /* "choose an item with <button> or <button>." */
    "\x83\xAD\x82\xA9\x83\xB5\x82\xC5\x8D\x80\x96\xDA\x82\xF0\x91I\x82\xF1\x82\xC5\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B",
};
#undef FZGX_SC
#if !FZGX_IN(15)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_13_E8C(void) {
    fn_1_1596DC(2);
    fn_1_484CC(2);
    fn_1_A0AA4();
    fn_1_47A60(lbl_1_bss_960);
    fn_1_412A0(1);
    lbl_13_bss_4C = fn_1_154D84((void *)lbl_801A63D0);
    fn_1_1547FC();
}
#undef FZGX_SC
#if !FZGX_IN(16)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_13_EF0(void) {
    lbl_13_bss_50 = 3;
}
#undef FZGX_SC
#if !FZGX_IN(17)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_13_F00(void) {
    if (lbl_13_bss_50-- <= 0) {
        if (lbl_1_bss_968 != 1 && lbl_13_bss_40 != 0xA8) {
            fn_13_0();
        }
        if (lbl_13_bss_44 != 0) {
            fn_1_435C(lbl_13_bss_44);
            fn_1_41A8();
            fn_1_46B4(lbl_801A6410, (void *)lbl_13_bss_44, "replay_mode.c", 713);
            lbl_13_bss_44 = 0;
        }
        lbl_1_bss_96A = lbl_13_bss_40;
    }
}
#undef FZGX_SC
#if !FZGX_IN(18)
#define FZGX_SC __declspec(section ".fzgxpool")
#else
#define FZGX_SC
#endif
FZGX_SC
void fn_13_FA8(void) {
}
#undef REPLAY

/* fzgx:begin fn_13_0 */
/* fzgx:end fn_13_0 */

/* fzgx:begin fn_13_3FC */
/* fzgx:end fn_13_3FC */

/* fzgx:begin fn_13_A40 */
/* fzgx:end fn_13_A40 */

/* fzgx:begin fn_13_A48 */
/* fzgx:end fn_13_A48 */

/* fzgx:begin fn_13_A6C */
/* fzgx:end fn_13_A6C */

/* fzgx:begin _prolog */
/* fzgx:end _prolog */

/* fzgx:begin fn_13_AFC */
/* fzgx:end fn_13_AFC */

/* fzgx:begin fn_13_B00 */
/* fzgx:end fn_13_B00 */

/* fzgx:begin _epilog */
/* fzgx:end _epilog */

/* fzgx:begin fn_13_B08 */
/* fzgx:end fn_13_B08 */

/* fzgx:begin fn_13_B64 */
/* fzgx:end fn_13_B64 */

/* fzgx:begin fn_13_B78 */
/* fzgx:end fn_13_B78 */

/* fzgx:begin fn_13_B7C */
/* fzgx:end fn_13_B7C */

/* fzgx:begin fn_13_BCC */
/* fzgx:end fn_13_BCC */

/* fzgx:begin fn_13_CDC */
/* fzgx:end fn_13_CDC */

/* fzgx:begin fn_13_E8C */
/* fzgx:end fn_13_E8C */

/* fzgx:begin fn_13_EF0 */
/* fzgx:end fn_13_EF0 */

/* fzgx:begin fn_13_F00 */
/* fzgx:end fn_13_F00 */

/* fzgx:begin fn_13_FA8 */
/* fzgx:end fn_13_FA8 */
