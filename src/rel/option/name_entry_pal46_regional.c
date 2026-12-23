/* PAL (GFZP01) code-only regional fragments of rel/option/name_entry.c: the USA blocks of the functions whose PAL retail code is the same; file-scope data
   definitions are extern declarations (the data stays the retail one), symbol names are PAL's. USA does not build this file. */
#include "types.h"
#include "rel/main_rel/game_mode.h"
#include "layout_check.h"
/* The name-entry screen of the option menu: the character pages, the letter tasks, the input and the draw task. */
typedef struct FontDrawPacket FontDrawPacket;
typedef struct FontVertex {
    f32 x, y, z;
} FontVertex; /* Packed RGBA transfers coexist with channel-level color operations. */
union fn_4_Color { u32 word; u8 channels[4]; };
struct FontDrawPacket {
    u32 image;
    f32 x, y, z;
    f32 scale_x, scale_y;
    f32 u0, v0, u1, v1;
    s16 rotation_z, rotation_y;
    f32 alpha;
    u32 flags;
    f32 depth;
    union fn_4_Color color, color_add;
    u32 format;
    u16 width, height;
    void *pixels;
    FontDrawPacket *secondary;
    void (*vertex_callback)(FontDrawPacket *packet, FontVertex *vertices);
    u32 unk_54;
}; /* lbl_4_bss_5680: the name-entry work area */
typedef struct {
    u32 unk_0; /* 11 loads, 6 stores */
    uptr unk_4; /* 1 loads, 1 stores */
    uptr unk_8; /* 4 loads, 1 stores */
    u8 unk_C; /* 8 loads, 1 stores */
    u8 unk_D; /* 5 loads, 4 stores */
    u8 unk_E; /* 10 loads, 3 stores */
    u8 unk_F; /* 3 loads, 12 stores */
    u8 unk_10; /* 1 loads, 0 stores */
    u8 unk_11; /* 2 loads, 1 stores */
    u16 unk_12; /* 3 loads, 3 stores */
    u8 unk_14; /* 2 loads, 2 stores */
    u8 unk_15; /* 2 loads, 2 stores */
    u8 unk_16; /* 2 loads, 2 stores */
    u8 unk_17; /* 2 loads, 2 stores */
    u32 unk_18; /* 1 loads, 1 stores */
    u32 unk_1C; /* 1 loads, 1 stores */
    u32 unk_20; /* 3 loads, 2 stores */
    u8 pad_24[0x4];
    u8 name[0xE]; /* the name: two bytes for each character */
    u8 unk_36; /* 2 loads, 1 stores */
    u8 unk_37; /* 0 loads, 1 stores */
    u8 pad_38[0x2];
    u8 unk_3A; /* 2 loads, 2 stores */
    u8 unk_3B; /* 5 loads, 2 stores */
    uptr unk_3C; /* 4 loads, 2 stores */
} Obj_4_bss_5680_Target;
#define NAME_ENTRY_NAME LAYOUT_OFFSETOF(Obj_4_bss_5680_Target, name)
/* One page of the character table: the cursor, the character count, up to three character rows and the page name. */
typedef struct {
    u16 cursor;
    u16 count;
    const char *rows[3];
    const char *label;
} NameEntryPage;
#ifdef __MWERKS__
extern s16 lbl_1_bss_960;
#endif
extern s32 lbl_801A66B4;
extern u32 lbl_801A66A0;
extern u32 lbl_801A6410;
extern u8 lbl_1_rodata_26F8[];
extern u32 lbl_1_bss_9F8[20];
extern u8 lbl_1_bss_A48[];
extern uptr lbl_1_data_418D4[];
extern void *fn_1_45D0(u32, u32, const char *, u32);
extern void fn_1_46B4(int heap, void *ptr, const char *file, int line);
extern s32 fn_1_3F8C(char *, void *, void *, u32);
extern void fn_1_435C(uptr);
extern u32 fn_1_426C(u32);
extern uptr fn_1_4060(void);
extern void fn_1_411A4(u32);
extern void fn_1_412A0(u32);
extern void fn_1_47F74(s32);
extern void fn_1_48140(u32);
extern u32 fn_1_A8F78(void);
extern void fn_1_A2D84(u32);
extern s32 fn_1_14CEB8(u8 *);
extern u32 fn_1_134AD4(void);
extern void fn_1_133DBC(s32 arg0);
extern void fn_1_1380F0(void *);
extern u32 fn_1_13ABA8(u32);
extern int fn_1_4F734(FontDrawPacket *);
extern void fn_1_49410(void);
extern void fn_1_494DC(s16);
extern void fn_1_495C8(u8);
extern void fn_1_496FC(f32, f32);
extern void fn_1_4955C(f32, f32);
extern void fn_1_495A0(f32);
extern void fn_1_4954C(f32);
extern void fn_1_4966C(f32, f32);
extern void fn_1_49590(f32);
extern void fn_1_495B0(u32);
extern void fn_1_4A0D8(const char *);
extern f32 lbl_8006D188(s16);
extern void fn_800793D4(void *, s32, u32);
extern char *strcpy(char *, const char *);
extern u8 *strstr(u8 *, const u8 *);
extern char *strncat(char *, const char *, size_t);
extern void *memset(void *, int, size_t);
extern char *strncpy(char *, const char *, size_t);
extern char *strcat(char *, const char *);
extern s32 strncmp(const char *, const char *, size_t);
extern int sprintf(char *, const char *, ...);
extern size_t strlen(const char *);
extern int __abs(int);
const char lbl_4_rodata_410[] = "\211p\220\224";
const char lbl_4_rodata_418[] =
    "\202`\202a\202b\202c\202d\202e\202f\202g\202h\202i\202j\202k\202l\202m\202n\202o\202p\202q\202r"
    "\202s\202t\202u\202v\202w\202x\202y\202\201\202\202\202\203\202\204\202\205\202\206\202\207\202"
    "\210\202\211\202\212\202\213\202\214\202\215\202\216\202\217\202\220\202\221\202\222\202\223\202"
    "\224\202\225\202\226\202\227\202\230\202\231\202\232\202O\202P\202Q\202R\202S\202T\202U\202V\202"
    "W\202X\201\347\201\350";
const char lbl_4_rodata_49C[] =
    "\202\201\202\202\202\203\202\204\202\205\202\206\202\207\202\210\202\211\202\212\202\213\202\214"
    "\202\215\202\216\202\217\202\220\202\221\202\222\202\223\202\224\202\225\202\226\202\227\202\230"
    "\202\231\202\232\202`\202a\202b\202c\202d\202e\202f\202g\202h\202i\202j\202k\202l\202m\202n\202o"
    "\202p\202q\202r\202s\202t\202u\202v\202w\202x\202y\201@\201@\201@\201@\201@\201@\201@\201@\201@"
    "\201@\201@\201@";
const char lbl_4_rodata_520[] = "\213L\215\206";
const char lbl_4_rodata_528[] =
    "\201A\201B\201L\201M\201E\201C\201D\201F\201G\201H\201I\201{\201|\201^\201\201\201\203\201\204"
    "\201O\201Q\201`\201b\201u\201v\201i\201j\201o\201p\201m\201n\201\217\201\220\201\223\201\224\201"
    "\225\201\226\201\227\201\347\201\350";
const char lbl_4_rodata_578[] = "\202\320\202\347\202\252\202\310";
const char lbl_4_rodata_584[] =
    "\202\240\202\242\202\244\202\246\202\250\202\251\202\253\202\255\202\257\202\261\202\263\202\265"
    "\202\267\202\271\202\273\202\275\202\277\202\302\202\304\202\306\202\310\202\311\202\312\202\313"
    "\202\314\202\315\202\320\202\323\202\326\202\331\202\334\202\335\202\336\202\337\202\340\202\342"
    "\202\344\202\346\202\347\202\350\202\351\202\352\202\353\202\355\202\356\202\357\202\360\202\361"
    "\202\252\202\254\202\256\202\260\202\262\202\264\202\266\202\270\202\272\202\274\202\276\202\300"
    "\202\303\202\305\202\307\202\316\202\321\202\324\202\327\202\332\202\317\202\322\202\325\202\330"
    "\202\333\202\237\202\241\202\243\202\245\202\247\202\301\202\341\202\343\202\345\202\354\201\347"
    "\201\350";
const char lbl_4_rodata_630[] =
    "\202\237\202\241\202\243\202\245\202\247\202\252\202\254\202\256\202\260\202\262\202\264\202\266"
    "\202\270\202\272\202\274\202\276\202\300\202\301\202\305\202\307\201@\201@\201@\201@\201@\202"
    "\316\202\321\202\324\202\327\202\332\201@\201@\201@\201@\201@\202\341\202\343\202\345\201@\201@"
    "\201@\201@\201@\202\354\201@\201@\201@\201@\202\251\202\253\202\255\202\257\202\261\202\263\202"
    "\265\202\267\202\271\202\273\202\275\202\277\202\302\202\304\202\306\202\317\202\322\202\325\202"
    "\330\202\333\202\315\202\320\202\323\202\326\202\331\202\240\202\242\202\244\202\246\202\250\202"
    "\302\202\342\202\344\202\346\202\355\201@\201@";
const char lbl_4_rodata_6DC[] =
    "\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\202\303"
    "\201@\201@\201@\201@\201@\201@\201@\202\317\202\322\202\325\202\330\202\333\201@\201@\201@\201@"
    "\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@"
    "\201@\201@\201@\201@\201@\201@\201@\202\301\201@\201@\202\315\202\320\202\323\202\326\202\331"
    "\202\316\202\321\202\324\202\327\202\332\201@\201@\201@\201@\201@\202\303\201@\201@\201@\201@"
    "\201@\201@";
const char lbl_4_rodata_788[] = "\203J\203^\203J\203i";
const char lbl_4_rodata_794[] =
    "\203A\203C\203E\203G\203I\203J\203L\203N\203P\203R\203T\203V\203X\203Z\203\134\203^\203`\203c"
    "\203e\203g\203i\203j\203k\203l\203m\203n\203q\203t\202\326\203z\203}\203~\203\200\203\201\203"
    "\202\203\204\203\206\203\210\203\211\203\212\203\213\203\214\203\215\203\217\203\220\203\221\203"
    "\222\203\223\203\224\203K\203M\203O\203Q\203S\203U\203W\203Y\203[\203]\203_\203a\203d\203f\203h"
    "\203o\203r\203u\202\327\203{\203p\203s\203v\202\330\203|\203@\203B\203D\203F\203H\203\225\203"
    "\226\203b\203\203\203\205\203\207\203\216\201\347\201\350";
const char lbl_4_rodata_848[] =
    "\203@\203B\203D\203F\203H\203K\203M\203O\203Q\203S\203U\203W\203Y\203[\203]\203_\203a\203b\203f"
    "\203h\201@\201@\201@\201@\201@\203o\203r\203u\202\327\203{\201@\201@\201@\201@\201@\203\203\203"
    "\205\203\207\201@\201@\201@\201@\201@\203\216\201@\201@\201@\201@\203E\203J\203L\203N\203P\203R"
    "\203T\203V\203X\203Z\203\134\203^\203`\203c\203e\203g\203p\203s\203v\202\330\203|\203n\203q\203t"
    "\202\326\203z\203A\203C\203E\203G\203I\203J\203P\203c\203\204\203\206\203\210\203\217\201@\201@";
const char lbl_4_rodata_8FC[] =
    "\201@\201@\203\224\201@\201@\203\225\201@\201@\203\226\201@\201@\201@\201@\201@\201@\201@\201@"
    "\203d\201@\201@\201@\201@\201@\201@\201@\203p\203s\203v\202\330\203|\201@\201@\201@\201@\201@"
    "\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\203D\203\225\201@\201@\203\226"
    "\201@\201@\201@\201@\201@\201@\201@\201@\203b\201@\201@\203n\203q\203t\202\326\203z\203o\203r"
    "\203u\202\327\203{\201@\201@\203\224\201@\201@\203K\203Q\203d\201@\201@\201@\201@\201@\201@";
const char lbl_4_rodata_9B0[] = "Capital Letters";
const char lbl_4_rodata_9C0[] =
    "\202`\202a\202b\202c\202d\202e\202f\202g\202h\202i\202j\202k\202l\202m\202n\202o\202p\202q\202r"
    "\202s\202t\202u\202v\202w\202x\202y\201\347\201\350";
const char lbl_4_rodata_9FC[] = "Small Letters";
const char lbl_4_rodata_A0C[] =
    "\202\201\202\202\202\203\202\204\202\205\202\206\202\207\202\210\202\211\202\212\202\213\202\214"
    "\202\215\202\216\202\217\202\220\202\221\202\222\202\223\202\224\202\225\202\226\202\227\202\230"
    "\202\231\202\232\201\347\201\350";
const char lbl_4_rodata_A48[] = "Signs";
const char lbl_4_rodata_A50[] =
    "\201C\201D\201H\201I\201{\201|\201^\201_\201\201\201\203\201\204\201F\201G\201L\201M\201O\201Q"
    "\201b\201i\201j\201m\201n\201o\201p\201\220\201\223\201\224\201\225\201\226\201\227\201\347\201"
    "\350";
const char lbl_4_rodata_A94[] = "Numbers";
const char lbl_4_rodata_A9C[] = "\202O\202P\202Q\202R\202S\202T\202U\202V\202W\202X\201\347\201\350"; /* The character pages of the Japanese version: letters and digits, symbols, hiragana, katakana. */
NameEntryPage lbl_4_data_2F78[4] = {
    {0, 0x40, {lbl_4_rodata_418, lbl_4_rodata_49C, NULL}, lbl_4_rodata_410},
    {0, 0x26, {lbl_4_rodata_528, NULL, NULL}, lbl_4_rodata_520},
    {0, 0x55, {lbl_4_rodata_584, lbl_4_rodata_630, lbl_4_rodata_6DC}, lbl_4_rodata_578},
    {0, 0x58, {lbl_4_rodata_794, lbl_4_rodata_848, lbl_4_rodata_8FC}, lbl_4_rodata_788},
}; /* The character pages of the other versions: capital letters, small letters, signs, numbers. */
NameEntryPage lbl_4_data_2FC8[4] = {
    {0, 0x1C, {lbl_4_rodata_9C0, NULL, NULL}, lbl_4_rodata_9B0},
    {0, 0x1C, {lbl_4_rodata_A0C, NULL, NULL}, lbl_4_rodata_9FC},
    {0, 0x20, {lbl_4_rodata_A50, NULL, NULL}, lbl_4_rodata_A48},
    {0, 0x0C, {lbl_4_rodata_A9C, NULL, NULL}, lbl_4_rodata_A94},
};
extern Obj_4_bss_5680_Target *lbl_4_bss_5680;
extern u8 lbl_4_bss_5684;
extern u8 lbl_4_bss_5685;

#pragma pack(1)
struct fn_8_D630_obj {
    u8 unk_0;
    u8 unk_1;
    u8 unk_2;
    u8 unk_3;
    u16 unk_4;
    u16 unk_6;
    u16 unk_8;
    u16 unk_A;
    u8 unk_C;
    u32 unk_D;
};
#pragma pack()
inline s32 fn_4_ADF4_sign(s32 x);
typedef struct Sig_fn_800081C8_Color { u8 r, g, b, a; } Sig_fn_800081C8_Color;
#ifdef __MWERKS__
extern u32 fn_800081C8(Sig_fn_800081C8_Color, Sig_fn_800081C8_Color, f32);
#define NE_COLOR_WORD(c) (c)
#else
extern Sig_fn_800081C8_Color fn_800081C8(Sig_fn_800081C8_Color, Sig_fn_800081C8_Color, f32);
inline u32 ne_color_word(Sig_fn_800081C8_Color c);
#define NE_COLOR_WORD(c) ne_color_word(c)
#endif
extern uptr lbl_801A63D0; /* The glyph size of each column of the name line. */
f32 name_entry_glyph_size(s32 index);
typedef struct { u8 r, g, b, a; } MenuColor;
void fn_4_BC04(void);
union fn_4_C768_Clr { u8 channels[4]; u32 w; };
typedef union Word8 {
u32 w;
f32 f;
} Word8;
typedef struct Node {
u8 unk_0;
u8 pad_1[3];
u16 unk_4;
Word8 unk_8;
s8 unk_c;
u8 pad_d[0x5];
u16 unk_12;
u8 pad_14[0x4];
u32 unk_18;
u32 unk_1c;
u8 pad_20[0x1b];
u8 unk_3b;
u32 unk_3c;
} Node; /* Creates the letter object for one character of the name. */
inline void name_entry_add_letter(u8 index, const u8 *ch, MenuColor color); /* Gives an empty name the default name and creates its letter objects. */
void name_entry_set_default_name(void);
void fn_4_D1A8(uptr arg0, uptr arg1, u8 arg2);
s32 fn_4_D420(void);
void fn_4_D760(void);
void fn_4_D848(uptr arg0);
void fn_4_D878(void);
/* .bss objects in retail address order */
#pragma section RX ".fzgxpool"
Obj_4_bss_5680_Target *lbl_4_bss_5680 = NULL;
u8 lbl_4_bss_5684;
u8 lbl_4_bss_5685;
__declspec(section ".fzgxpool") static void fzgx_bss_layout_0(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&lbl_4_bss_5684;
    s = *(u8 *)&lbl_4_bss_5685;
}

/* fzgx:begin fn_4_D760 */
#ifdef VERSION_GFZJ01 /* the USA block (no device in it); Japanese line number */
// Initialize the option name-entry state and dispatch the next menu resources.
void fn_4_D760(void) {
    lbl_4_bss_5684 = 1;
    fn_1_435C(lbl_4_bss_5680->unk_4);
    fn_1_426C(lbl_4_bss_5680->unk_18);
    fn_1_A8F78();
    fn_1_48140(143);

    if (lbl_1_bss_960 != 1) {
        if (lbl_1_bss_960 != 3) {
            fn_1_412A0(1);
            fn_1_48140(154);
        }
        fn_1_48140(158);
    }

    fn_1_435C(lbl_4_bss_5680->unk_8);
    fn_1_426C(lbl_4_bss_5680->unk_1C);
    fn_1_46B4(lbl_801A6410, (void *)lbl_4_bss_5680, "name_entry.c", 1376);
    lbl_4_bss_5680 = 0;
}
#endif
/* fzgx:end fn_4_D760 */

/* fzgx:begin fn_4_D848 */
void fn_4_D848(uptr arg0) {
    strcpy((char *)arg0, (const char *)lbl_4_bss_5680->name);
}
/* fzgx:end fn_4_D848 */

/* fzgx:begin fn_4_D878 */
void fn_4_D878(void) {
    lbl_4_bss_5685 = 1;
}
/* fzgx:end fn_4_D878 */
