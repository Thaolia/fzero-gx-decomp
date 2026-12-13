/* PAL (GFZP01) regional fragments of rel/title/operation_c.c: the USA blocks with the values the PAL retail object carries (data layout offsets,
   source line numbers of assert calls, symbol names of PAL's own data). USA does not build this file. */
#include "types.h"
#include "rel/title/globals.h"
#include "rel/title/operation.h"
#include "font.h"
extern u16 lbl_1_bss_9F8[];
extern u8 lbl_1_rodata_26F8[sizeof(FontDrawPacket)];
extern u32 lbl_801A6410;
extern s32 lbl_801A66B4;
extern const u8 lbl_8_rodata_408[0x8];
extern u32 lbl_8_rodata_C24;
extern u32 lbl_8_rodata_C28;
extern s32 fn_1_14CEB8(u8 *name);
struct fn_8_D630_obj;
extern void fn_8_D630(struct fn_8_D630_obj *arg0);
extern void fn_8_DD64(uptr arg0);
extern void fn_8_E440(void);
extern void fn_8_EFA4(void);
extern void fn_1_49410(void);
#include "font_color.h"
#include "fzgx_interior.h"
#include "layout_check.h"
#include "rel/title/name_entry_option.h"
/* The head of the name-entry work object (lbl_8_bss_550), enough to place its name: the object's own
 * typedefs repeat per block and some blocks have none. */
typedef struct {
    u32 unk_0;
    uptr unk_4;
    uptr unk_8;
    u8 pad_C[0xC];
    u32 unk_18;
    u32 unk_1C;
    u32 unk_20;
    u8 pad_24[0x4];
    u8 name[0xE];
} NameEntryHead;
#define NAME_ENTRY_NAME LAYOUT_OFFSETOF(NameEntryHead, name)

/* Retail reads the name-entry strings as lbl_8_data_A1E8 + 0xA0 and beyond, which is lbl_8_data_A288
   (the option table is 0xA0 bytes there, larger elsewhere). */
#ifdef __MWERKS__
#define NAME_ENTRY_TEXT(base, off) ((u8 *)(base) + (off))
#else
extern u8 lbl_8_data_A288[0x40];
extern u8 lbl_8_data_A2C8[0x18];
extern u8 lbl_8_data_A2E0[0x70];
#define NAME_ENTRY_TEXT(base, off) \
    ((u8 *)((off) < 0xE0 ? lbl_8_data_A288 + ((off) - 0xA0) \
          : (off) < 0xF8 ? lbl_8_data_A2C8 + ((off) - 0xE0) \
                         : lbl_8_data_A2E0 + ((off) - 0xF8)))
#endif
extern uptr fn_1_4060(void);
extern uptr fn_1_435C(uptr value);
extern void *fn_1_45D0(int heap, s32 size, const char *file, int line);
extern void fn_1_46B4(int heap, void *ptr, const char *file, int line);
extern s32 fn_1_3F8C(char *name, void *func, void *arg, u32 priority);
extern void fn_800793D4(u8 *arg0, u32 arg1, u32 arg2);
extern char *strcpy(char *dst, const char *src);

/* fzgx:begin fn_8_FC5C */
#include "rel/title/operation.h"

extern void fn_1_A2D84(u32);
struct fn_8_FC5C_lbl_801A6410 {
    u32 unk_0;
};
typedef struct {
    u8 unk_0;
    u8 unk_1;
    u8 unk_2;
    u8 unk_3;
    u16 unk_4;
    u16 unk_6;
    u16 unk_8;
    u16 unk_A;
    u8 unk_C;
    u8 pad_D[0x3];
    u32 unk_10;
} Entry_4_D420;
typedef struct { u32 v; } Word;

#pragma opt_loop_invariants off
#pragma opt_lifetimes off
s32 fn_8_FC5C(void) {
    s32 bit;
    u8 *src;
    s32 i;
    struct { u8 value; } k;
    struct { s32 value; } n;
    s32 res;
    u8 *src2;
    u8 *data;
    Entry_4_D420 *t;
    Word c;
    Word c2;

    res = 0;
    data = lbl_8_data_A1E8;
    if ((lbl_8_bss_550->unk_0 >> 30) & 1) {
        c = *(Word *)&lbl_8_rodata_C28;
        fn_1_435C(lbl_8_bss_550->unk_8);
        n.value = 0;
        i = 0;
        while (src = (u8 *)lbl_8_bss_550 + NAME_ENTRY_NAME + i, src[0] != 0) {
            t = (Entry_4_D420 *)fn_1_45D0((*(struct fn_8_FC5C_lbl_801A6410 *)&lbl_801A6410).unk_0, 0x12, (const char *)NAME_ENTRY_TEXT(data, 0x210), 0x138);
            t->unk_8 = (u8)n.value * 0x38 + 0x7E;
            t->unk_A = 0x17A;
            t->unk_0 = 2;
            t->unk_1 = 0;
            t->unk_4 = t->unk_8;
            t->unk_6 = t->unk_A;
            t->unk_2 = src[0];
            t->unk_3 = src[1];
            *(u32 *)((u8 *)t + 0xD) = c.v;
            t->unk_C = n.value;
            fn_1_3F8C((char *)NAME_ENTRY_TEXT(data, 0x238), (void *)fn_8_D630, t, 0xB);
            i += 2;
            n.value += 1;
        }
        c2.v = lbl_8_bss_550->unk_0;
        /* Retail reloads the target pointer after reading its flags. */
        (*(Obj_8_bss_550_Target * *)&lbl_8_bss_550)->unk_0 = c2.v & ~0x40000000;
    }
    if (lbl_8_bss_550->unk_0 >> 31) {
        return 1;
    }
    if (((lbl_8_bss_550->unk_0 >> 29) & 1) || ((lbl_8_bss_550->unk_0 >> 28) & 1)) {
        fn_1_A2D84(0xA9010100);
        lbl_8_bss_550->unk_0 &= ~0x20000000;
        lbl_8_bss_550->unk_0 &= ~0x10000000;
        lbl_8_bss_550->unk_0 |= 0x80000000;
        if (fn_1_14CEB8((u8 *)lbl_8_bss_550 + NAME_ENTRY_NAME) != 0) {
            bit = 0;
            lbl_8_bss_550->unk_0 |= 0x40000000;
            while (((u8 *)lbl_8_bss_550)[NAME_ENTRY_NAME + bit * 2] != 0) {
                lbl_8_bss_550->unk_20 |= 0x80000000 >> bit;
                bit++;
            }
        }
        if (((u8 *)lbl_8_bss_550)[NAME_ENTRY_NAME] == 0) {
            if (lbl_801A66B4 == 5) {
                strcpy((char *)lbl_8_bss_550 + NAME_ENTRY_NAME, (const char *)NAME_ENTRY_TEXT(data, 0x2e8));
            } else {
                strcpy((char *)lbl_8_bss_550 + NAME_ENTRY_NAME, (const char *)NAME_ENTRY_TEXT(data, 0x2f4));
            }
            c2 = *(Word *)&lbl_8_rodata_C24;
            fn_1_435C(lbl_8_bss_550->unk_8);
            n.value = 0;
            while (src2 = (u8 *)lbl_8_bss_550 + NAME_ENTRY_NAME + n.value * 2, src2[0] != 0) {
                k.value = n.value;
                t = (Entry_4_D420 *)fn_1_45D0((*(struct fn_8_FC5C_lbl_801A6410 *)&lbl_801A6410).unk_0, 0x12, (const char *)NAME_ENTRY_TEXT(data, 0x210), 0x138);
                t->unk_8 = k.value * 0x38 + 0x7E;
                t->unk_A = 0x17A;
                t->unk_0 = 2;
                t->unk_1 = 0;
                t->unk_4 = t->unk_8;
                t->unk_6 = t->unk_A;
                t->unk_2 = src2[0];
                t->unk_3 = src2[1];
                *(u32 *)((u8 *)t + 0xD) = c2.v;
                t->unk_C = k.value;
                fn_1_3F8C((char *)NAME_ENTRY_TEXT(data, 0x238), (void *)fn_8_D630, t, 0xB);
                n.value += 1;
            }
            lbl_8_bss_550->unk_E = n.value;
        }
        res = 1;
    }
    return res;
}
#pragma opt_lifetimes reset

#pragma opt_loop_invariants reset
/* fzgx:end fn_8_FC5C */
