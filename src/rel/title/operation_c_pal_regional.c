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

/* PAL's retail code reads the name-entry strings as lbl_8_data_A1E8 + 0x210 and beyond (USA: + 0xA0): PAL's A1E8 block is 0x210 bytes, the
   option tables of the western languages follow the first two. The host has no object that long, so each range is its own object:
   0x210..0x250 is lbl_8_data_A288 (file name, the Japanese characters, the fixed-letter task name), 0x250..0x2D0 the five western prompts (not read
   through this macro: fn_8_EFA4 indexes them by language), 0x2D0..0x2E8 is lbl_8_data_A2C8 and 0x2E8.. is the PAL-only raw run
   fzgx_gap_8_13B80 (the two default names, then the task names). USA's lbl_8_data_A2E0 does not exist in PAL. */
#ifdef __MWERKS__
#define NAME_ENTRY_TEXT(base, off) ((u8 *)(base) + (off))
#else
extern u8 lbl_8_data_A288[0x40];
extern u8 lbl_8_data_A2C8[0x18];
extern u8 fzgx_gap_8_13B80[84];
#define NAME_ENTRY_TEXT(base, off) \
    ((u8 *)((off) < 0x250 ? lbl_8_data_A288 + ((off) - 0x210) \
          : (off) < 0x2E8 ? lbl_8_data_A2C8 + ((off) - 0x2D0) \
                          : fzgx_gap_8_13B80 + ((off) - 0x2E8)))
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

/* fzgx:begin fn_8_DD64 */
/* lbl_4_bss_5680: .bss size 0x4, referenced by 8 functions, shape {'object': 112, 'pointer': 28} */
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
} fn_8_DD64_Obj_4_bss_5680_Target;



/* lbl_4_data_2F78: .data size 0xA0, referenced by 5 functions, shape {} */
extern u8 lbl_8_data_A1E8[0xA0];

/* lbl_4_bss_5684: .bss size 0x1, referenced by 3 functions, shape {'object': 3} */
extern u8 lbl_8_bss_554;

struct fn_8_DD64_lbl_801A63D0 {
uptr unk_0;
};
struct fn_8_DD64_lbl_8_rodata_408 {
u8 pad_0[0x6F0];
f64 unk_6F0;
f64 unk_6F8;
f32 unk_700;
f32 unk_704;
f32 unk_708;
u32 unk_70C;
u32 unk_710;
u32 unk_714;
u32 unk_718;
u32 unk_71C;
u32 unk_720;
f32 unk_724;
f32 unk_728;
u8 pad_72C[0x4];
f64 unk_730;
f64 unk_738;
f32 unk_740;
u8 pad_744[0x4];
f64 unk_748;
f32 unk_750;
f32 unk_754;
};
extern char * strncat(char *, const char *, size_t);
extern char * strcat(char *, const char *);
extern char * strncpy(char *, const char *, size_t);
extern int sprintf(char *, const char *, ...);
extern size_t strlen(const char *);
extern struct fn_8_DD64_lbl_801A63D0 lbl_801A63D0;


typedef struct Sig_fn_800081C8_Color Sig_fn_800081C8_Color;
extern Sig_fn_800081C8_Color fn_800081C8(Sig_fn_800081C8_Color, Sig_fn_800081C8_Color, f32);


extern u8 * strstr(u8 *, const u8 *);






extern void fn_1_494DC(s16);
extern void fn_1_4954C(f32);
extern void fn_1_4955C(f32, f32);
extern void fn_1_495C8(u8);
extern void fn_1_4966C(f32, f32);
extern void fn_1_496FC(f32, f32);
struct Sig_fn_800081C8_Color { u8 r, g, b, a; };
/* fn_1_49514 reads the color through a pointer; this caller hands it a copy */
static inline void fn_8_DD64_set_color(Sig_fn_800081C8_Color color) {
    fn_1_49514(FONT_COLOR_BYTES_AT((u32 *)&color));
}
#pragma opt_common_subs off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
extern int __abs(int);
#pragma force_active on
static const u32 fn_8_DD64__fzgx_pool_table_0[] = {2305855636u,0u,2187362913u,2187493987u,2187625061u,2187756135u,2187887209u,2188018283u,2188149357u,2188280431u,2188411505u,2188542579u,2188673653u,2188804727u,2188935801u,2189525634u,2189656708u,2189787782u,2189918856u,2190049930u,2190181004u,2190312078u,2190443152u,2190574226u,2190705300u,2190836374u,2190967448u,2191098522u,2186248784u,2186379858u,2186510932u,2186642006u,2186773080u,2179432936u,0u,2189525634u,2189656708u,2189787782u,2189918856u,2190049930u,2190181004u,2190312078u,2190443152u,2190574226u,2190705300u,2190836374u,2190967448u,2191098522u,2187362913u,2187493987u,2187625061u,2187756135u,2187887209u,2188018283u,2188149357u,2188280431u,2188411505u,2188542579u,2188673653u,2188804727u,2188935801u,2168488256u,2168488256u,2168488256u,2168488256u,2168488256u,2168488256u,0u,2337049990u,0u,2168553794u,2169274701u,2168815939u,2168750406u,2168947016u,2169078139u,2172420446u,2172748163u,2172944719u,2169602400u,2170716533u,2172027241u,2171240815u,2171634029u,2171502991u,2173731219u,2173993365u,2174124439u,2179432936u,0u,2194703079u,2192212680u,0u,2191557282u,2191819430u,2192081577u,2192278189u,2192540337u,2192802485u,2193064633u,2193326781u,2193588930u,2193916614u,2194178761u,2194309835u,2194440909u,2194703059u,2195096281u,2195489501u,2195620575u,2195751650u,2196013798u,2196210408u,2196341482u,2196472557u,2196669167u,2196800241u,2192212652u,2192474800u,2192736948u,2192999096u,2193261244u,2193523392u,2193851077u,2194113230u,2194768596u,2195161818u,2194637522u,2195030744u,2195423903u,2191622819u,2191884967u,2193720033u,2195948261u,2196537831u,2179465216u,2191491745u,2191753893u,2192016042u,2192343726u,2192605874u,2192868022u,2193130170u,2193392318u,2193654465u,2193982151u,2168488256u,2168488256u,2168488654u,2194768596u,2195161818u,2168488256u,2168488256u,2168488673u,2195948261u,2168488256u,2168488256u,2168488684u,2168488256u,2168488256u,2192147115u,2192409263u,2192671411u,2192933559u,2193195707u,2193457855u,2193785540u,2194047695u,2194834133u,2195227355u,2194506448u,2194899670u,2195292832u,2191688356u,2191950504u,2193785570u,2196013798u,2196603200u,2168455168u,2168488256u,2168488256u,2168488256u,2168488256u,2168488256u,2168488256u,2168488256u,2168488256u,2168488643u,2168488256u,2168488256u,2168488256u,2168488655u,2194834133u,2195227355u,2168488256u,2168488256u,2168488256u,2168488256u,2168488256u,2168488256u,2168488256u,2168488256u,2168488256u,2168488256u,2168488256u,2168488256u,2168488256u,2168488256u,2168488256u,2193719616u,2168488653u,2194703059u,2195096281u,2194571985u,2194965207u,2195358016u,2168488256u,2168488256u,2193850688u,2168488256u,2168488256u,2168455168u,2202698590u,2202698601u,0u,2202108739u,2202370887u,2202633034u,2202829646u,2203091794u,2203353942u,2203616090u,2203878238u,2204140387u,2204468071u,2204730218u,2204861292u,2204992366u,2205254516u,2195096442u,2206040958u,2206237569u,2206368644u,2206630792u,2206827402u,2206958476u,2207089551u,2207286161u,2207417235u,2207548235u,2202895183u,2203157331u,2203419479u,2203681627u,2203943775u,2204205924u,2204533608u,2205123442u,2205516503u,2205909872u,2205385590u,2195227516u,2202043202u,2202305350u,2202567573u,2207679330u,2206434181u,2206696334u,2179432936u,0u,2202043202u,2202305350u,2202567499u,2202895183u,2203157331u,2203419479u,2203681627u,2203943775u,2204205922u,2204533608u,2168488256u,2168488256u,2168488815u,2205320053u,2195161979u,2168488256u,2168488256u,2168488835u,2206565255u,2168488256u,2168488256u,2168488846u,2168488256u,2168488256u,2202370890u,2202829646u,2203091794u,2203353942u,2203616090u,2203878238u,2204140387u,2204468071u,2205188979u,2205582040u,2205975406u,2205254516u,2195096442u,2202108739u,2202370887u,2202633034u,2203091811u,2206499718u,2206761871u,2168488256u,0u,2168488256u,2207547712u,2168488853u,2168488256u,2207678784u,2168488256u,2168488256u,2168488256u,2168488804u,2168488256u,2168488256u,2168488256u,2168488816u,2205385590u,2195227516u,2168488256u,2168488256u,2168488256u,2168488256u,2168488256u,2168488256u,2168488256u,2168488256u,2168488256u,2202305429u,2168488256u,2207678784u,2168488256u,2168488256u,2168488256u,2168488802u,2168488256u,2205057905u,2205450966u,2205844335u,2205320053u,2195161979u,2168488256u,2207547712u,2168488779u,2203157348u,2168488256u,2168488256u,2168488256u,0u,1130459241u,1952541728u,1281717364u,1701999360u,2187362913u,2187493987u,2187625061u,2187756135u,2187887209u,2188018283u,2188149357u,2188280431u,2188411505u,2188542579u,2188673653u,2188804727u,2188935801u,2179432936u,0u,1399677292u,1814056037u,1953785202u,1929379840u,2189525634u,2189656708u,2189787782u,2189918856u,2190049930u,2190181004u,2190312078u,2190443152u,2190574226u,2190705300u,2190836374u,2190967448u,2191098522u,2179432936u,0u,1399416686u,1929379840u,2168684868u,2169012553u,2172354940u,2170454367u,2172748163u,2172944710u,2168947020u,2169340239u,2169602402u,2171175274u,2171437422u,2171568496u,2173731219u,2173993365u,2174124439u,2179432936u,0u,1316318562u,1701999360u,2186248784u,2186379858u,2186510932u,2186642006u,2186773080u,2179432936u,0u,1070260551u,2920577761u,1073392298u,2863311531u,1071644672u,0u,1111490560u,1048576000u,1072693248u,0u,1040522936u,0u,1073217536u,0u,1073741824u,0u,1070945621u,1031798784u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u};
#pragma force_active reset
#pragma push
#pragma section code_type ".fzgxpool"
static f64 fzgx_signed_double(s32 value) { return (f64)value; }
static f64 fzgx_unsigned_double(u32 value) { return (f64)value; }
static f32 fzgx_glyph_size(s32 index) {
switch(index) {
case 0:return 32.0f;
case 1:return 24.0f;
default:return 18.0f;
}
}
#pragma force_active reset
#pragma pop
void fn_8_DD64(uptr arg0) {
u8 *p_lbl_8_data_A1E8;
struct fn_8_DD64_lbl_8_rodata_408 *p_lbl_8_rodata_408;
u8 *p_lbl_1_rodata_26F8;
uptr v0;
sptr v1;
sptr v2;
sptr state_value;
s32 cursor_next;
sptr v3;
uptr v4;
f32 v5;
f64 v6;
f32 v7;
const NameEntryOption *v8;
uptr v9;
sptr v10;
uptr v12;
uptr v13;
uptr v14;
sptr v15;
f32 v16;
u16 v17;
f64 v18;
uptr v19;
u8 * v20;
uptr v21;
uptr v22;
f64 v23;
f32 v24;
f64 v25;
f32 v26;
f32 v27;
struct { u32 a[sizeof(FontDrawPacket) / 4]; } loc_18;
Sig_fn_800081C8_Color loc_14;
Sig_fn_800081C8_Color loc_10;
Sig_fn_800081C8_Color loc_C;
u32 loc_8;
uptr lab_t0;
uptr lab_t1;
p_lbl_8_data_A1E8 = (*(u8 (*)[])&lbl_8_data_A1E8);
p_lbl_8_rodata_408 = &(*(struct fn_8_DD64_lbl_8_rodata_408 *)&lbl_8_rodata_408);
fn_800793D4((u8 *)lbl_801A63D0.unk_0, 0, 1024);
v0 = lbl_801A63D0.unk_0;
if ((*(u8 *)&lbl_8_bss_554) != 0) {
v2 = (sptr)(arg0);
v1 = (uptr)&(*(u32 *)&lbl_801A6410);
v3 = (uptr)NAME_ENTRY_TEXT(p_lbl_8_data_A1E8, 0x210);
v1 = *(u32 *)((u8 *)v1);
v4 = 566;
fn_1_46B4(v1, (void *)v2, (const char *)v3, v4);
v1 = fn_1_4060();
} else {
fn_1_49410();
v1 = 42;
fn_1_494DC(v1);
v1 = 9;
fn_1_495C8(v1);
fn_1_4966C(12.0f, 0.0f);
v1 = (*(fn_8_DD64_Obj_4_bss_5680_Target * *)&lbl_8_bss_550)->unk_3C;
v8 = (const NameEntryOption *)v1 + *(u8 *)arg0;
v19 = v8->cleared;
v3 = (v19 - 10);
v1 = (v19 + 11);
if (v3 >= 0 && (sptr)(v19 + 11) <= (sptr)v8->code) {
v2 = (sptr)((uptr)v8->text[0]);
v1 = v0;
v9 = (v3 << 1);
v3 = 42;
{ sptr __reg_value_v2 = (v2 + v9); v2 = __reg_value_v2; }
v1 = (uptr)strncpy((char *)v1, (const char *)v2, v3);
} else if (v19 < 10) {
v10 = v19 - 10;
v10 = v8->code + v10;
if (v10 < 0) {
v2 = (sptr)((uptr)v8->text[0]);
v1 = v0;
{ sptr __reg_value_v2 = (v2 + (v19 << 1)); v2 = __reg_value_v2; }
lab_t0 = v1;
lab_t1 = v2;
v1 = (uptr)strcpy((char *)lab_t0, (const char *)lab_t1);
{ sptr __reg_value_v2 = (uptr)v8->text[0]; v2 = __reg_value_v2; }
v1 = v0;
v1 = (uptr)strcat((char *)v1, (const char *)v2);
{ sptr __reg_value_v2 = (uptr)v8->text[0]; v2 = __reg_value_v2; }
v1 = v0;
v3 = ((v10 + 10) << 1);
v1 = (uptr)strncat((char *)v1, (const char *)v2, v3);
} else {
v2 = (sptr)((uptr)v8->text[0]);
v1 = v0;
{ sptr __reg_value_v2 = (v2 + (v10 << 1)); v2 = __reg_value_v2; }
lab_t0 = v1;
lab_t1 = v2;
v1 = (uptr)strcpy((char *)lab_t0, (const char *)lab_t1);
v1 = v8->cleared;
v10 = (v1 + 11);
if ((sptr)v10 > (sptr)v8->code) {
v2 = (sptr)((uptr)v8->text[0]);
v1 = v0;
v1 = (uptr)strcat((char *)v1, (const char *)v2);
v1 = v0;
{ sptr __reg_value_v2 = (uptr)v8->text[0]; v2 = __reg_value_v2; }
v3 = ((v10 - v8->code) << 1);
v1 = (uptr)strncat((char *)v1, (const char *)v2, v3);
} else {
v2 = (sptr)((uptr)v8->text[0]);
v1 = v0;
v3 = (v10 << 1);
v1 = (uptr)strncat((char *)v1, (const char *)v2, v3);
}
}
} else {
v2 = (sptr)((uptr)v8->text[0]);
v1 = v0;
{ sptr __reg_value_v2 = (v2 + (v3 << 1)); v2 = __reg_value_v2; }
lab_t0 = v1;
lab_t1 = v2;
v1 = (uptr)strcpy((char *)lab_t0, (const char *)lab_t1);
{ sptr __reg_value_v2 = v8->cleared; v2 = __reg_value_v2; }
v1 = v0;
v3 = v8->code;
v12 = (v2 + 11);
{ sptr __reg_value_v2 = (uptr)v8->text[0]; v2 = __reg_value_v2; }
v3 = ((v12 - v3) << 1);
v1 = (uptr)strncat((char *)v1, (const char *)v2, v3);
}
v2 = (sptr)(*(u8 *)((u8 *)arg0));
v1 = (uptr)(*(fn_8_DD64_Obj_4_bss_5680_Target * *)&lbl_8_bss_550);
if ((uptr)v2 == ((fn_8_DD64_Obj_4_bss_5680_Target *)v1)->unk_D) {
uptr b14;
v2 = (sptr)((v0 + 6));
v1 = (uptr)&lbl_801A63D0;
v3 = 14;
v1 = *(uptr *)((u8 *)v1);
v10 = (v1 + 44);
b14 = (v1 + 88);
v1 = v10;
v1 = (uptr)strncpy((char *)v1, (const char *)v2, v3);
v1 = b14;
{ sptr __reg_value_v2 = (v0 + 22); v2 = __reg_value_v2; }
v3 = 14;
v1 = (uptr)strncpy((char *)v1, (const char *)v2, v3);
v1 = v0;
v3 = v10;
v4 = b14;
{ sptr __reg_value_v2 = (uptr)NAME_ENTRY_TEXT(p_lbl_8_data_A1E8, 0x228); v2 = __reg_value_v2; }
v1 = sprintf((char *)v1, (const char *)(uptr)v2, v3, v4);
}
v1 = (uptr)(*(fn_8_DD64_Obj_4_bss_5680_Target * *)&lbl_8_bss_550);
v1 = ((fn_8_DD64_Obj_4_bss_5680_Target *)v1)->unk_D;
v1 = (*(u8 *)((u8 *)arg0) - v1);
if (v1 < 0) {
v1 += 4;
}
switch (v1) {
case 0:
v15 = 178;
v16 = fzgx_glyph_size(0);
{ Sig_fn_800081C8_Color color0 = {255, 255, 255, 0}; loc_14 = color0; }
break;
case 1:
v15 = 276;
v16 = fzgx_glyph_size(1);
{ Sig_fn_800081C8_Color color1 = {0, 255, 255, 0}; loc_14 = color1; }
break;
case 2:
v15 = 313;
v16 = fzgx_glyph_size(2);
{ Sig_fn_800081C8_Color color2 = {0, 255, 255, 0}; loc_14 = color2; }
break;
case 3:
v15 = 84;
v16 = fzgx_glyph_size(1);
{ Sig_fn_800081C8_Color color3 = {0, 255, 255, 0}; loc_14 = color3; }
}
state_value = *(u16 *)((u8 *)arg0 + 4);
v3 = v15 - state_value;
v6 = 0.2 * fzgx_signed_double(v3);
if ((sptr)v6 != 0) {
*(u16 *)((u8 *)arg0 + 4) = (sptr)((f64)(uptr)state_value + v6);
} else {
if (v3 < 0) {
v1 = -1;
} else {
v1 = v3 > 0;
}
*(u16 *)((u8 *)arg0 + 4) += v1;
}
v7 = *(f32 *)((u8 *)arg0 + 8);
v6 = 0.2;
*(f32 *)((u8 *)arg0 + 8) = v7 + v6 * (v16 - v7);
v1 = *(u8 *)((u8 *)arg0 + 2);
v13 = v8->cleared;
state_value = v1 + 1;
if (state_value == (sptr)v13 || --v1 > (sptr)v13) {
*(u8 *)((u8 *)arg0 + 1) = 36;
} else if (v1 == (sptr)v13 || state_value < (sptr)v13) {
*(s8 *)((u8 *)arg0 + 1) = -36;
}
v2 = (s8)*(u8 *)((u8 *)arg0 + 1);
v3 = -v2;
v6 = 0.2 * fzgx_signed_double(v3);
if ((sptr)v6 != 0) {
*(u8 *)((u8 *)arg0 + 1) = (sptr)((f64)v2 + v6);
} else {
if (v3 < 0) {
v1 = -1;
} else {
v1 = v3 > 0;
}
*(u8 *)((u8 *)arg0 + 1) += v1;
}
v1 = v0;
v2 = (uptr)NAME_ENTRY_TEXT(p_lbl_8_data_A1E8, 0x234);
*(u8 *)((u8 *)arg0 + 2) = v8->cleared;
v1 = (uptr)strstr((u8 *)v1, (const u8 *)v2);
p_lbl_1_rodata_26F8 = (*(u8 (*)[])&lbl_1_rodata_26F8);
v15 = 0x10000 - 28914;
v20 = (u8 *)v1;
v24 = 10.1f;
v25 = 24.0;
while (v20 != 0) {
v1 = strlen((const char *)v0);
state_value = v20 - (u8 *)v0;
v3 = v1 - 1;
v1 = (uptr)state_value >> 31;
v1 = v1 + state_value;
state_value = (uptr)v3 >> 2;
v1 >>= 1;
v3 = (uptr)&loc_18 - 4;
v2 = v1 - state_value;
state_value = (uptr)p_lbl_1_rodata_26F8 - 4;
for (v21 = sizeof(loc_18) / 8; v21 != 0; v21--) {
v1 = *(u32 *)((u8 *)state_value + 4);
v22 = *(u32 *)((u8 *)state_value + 8);
state_value += 8;
*(u32 *)((u8 *)v3 + 4) = v1;
*(u32 *)((u8 *)v3 + 8) = v22;
v3 += 8;
}
loc_18.a[0] = v15;
v3 = *(u8 *)((u8 *)arg0 + 1);
v1 = (s8)v3;
v26 = (f32)(sptr)v2 * *(f32 *)((u8 *)arg0 + 8);
v5 = (f32)(v1 + 320);
*(f32 *)((u8 *)&loc_18 + 4) = v5 + v26;
if (__abs((sptr)v2) > 0) {
v3 = 1;
if ((sptr)v2 < 0) v3 = -1;
state_value = (sptr)v2 >> 31;
v1 = state_value ^ (sptr)v2;
v1 -= state_value;
v6 = 12.0;
v7 = *(f32 *)((u8 *)&loc_18 + 4);
*(f32 *)((u8 *)&loc_18 + 4) = v7 + v6 * (v3 * v1);
}
*(f32 *)((u8 *)&loc_18 + 8) = (f32)(uptr)*(u16 *)((u8 *)arg0 + 4);
*(f32 *)((u8 *)&loc_18 + 12) = v24;
loc_18.a[12] = 10;
v5 = 1.0f;
v27 = *(f32 *)((u8 *)arg0 + 8) / v25;
*(f32 *)((u8 *)&loc_18 + 20) = v27;
*(f32 *)((u8 *)&loc_18 + 16) = v27;
{
Sig_fn_800081C8_Color black = {0, 0, 0, 255};
Sig_fn_800081C8_Color white = {255, 255, 255, 255};
loc_10 = black;
loc_C = white;
*(Sig_fn_800081C8_Color *)&loc_18.a[14] = fn_800081C8(loc_10, loc_C, v5);
}
fn_1_4F734((FontDrawPacket *)&loc_18);
v20 = strstr(v20 + 2, NAME_ENTRY_TEXT(p_lbl_8_data_A1E8, 0x234));
}
v2 = (s8)*(u8 *)((u8 *)arg0 + 1);
v2 += 320;
v5 = (f32)v2;
v6 = (f32)(uptr)*(u16 *)((u8 *)arg0 + 4);
fn_1_496FC(v5, v6);
v18 = *(f32 *)((u8 *)arg0 + 8) / 24.0;
fn_1_4955C(v18, v18);
{
fn_8_DD64_set_color(loc_14);
}
fn_1_4954C(10.0f);
fn_1_4A0D8((const char *)v0);
}
}
#pragma opt_loop_invariants reset
#pragma opt_lifetimes reset
#pragma opt_common_subs reset
/* fzgx:end fn_8_DD64 */

/* fzgx:begin fn_8_E440 */
/* lbl_10_bss_55CD8: .bss size 0x4, 5 refs from sel.c */
typedef struct {
u32 unk_0; /* 12 loads, 7 stores */
uptr unk_4; /* 1 loads, 1 stores */
uptr unk_8; /* 5 loads, 1 stores */
u8 unk_C; /* 8 loads, 1 stores */
u8 unk_D; /* 5 loads, 4 stores */
u8 unk_E; /* 10 loads, 4 stores */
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
} Obj_10_bss_55CD8_Target;





extern u8 lbl_8_bss_555;
extern char *strncpy(char *, const char *, size_t);
extern s32 strncmp(const char *, const char *, size_t);

extern const f64 lbl_8_rodata_B68;
extern const u32 lbl_8_rodata_B60;


extern u8 lbl_1_bss_A48[];


extern void fn_1_A2D84(u32);
typedef struct { u8 r, g, b, a; } MenuColor;
typedef struct {
u16 cur;
u16 max;
u8 *p4;
u8 *p8;
u8 *pC;
u32 pad;
} MenuEntry;
#pragma opt_common_subs off
void fn_8_E440(void) {
u8 *p;
void *rp;
u8 *q;
u32 cnt;
s32 flA;
s32 flB;
s32 flC;
u8 buf[2];
s32 i;
u16 *repeat;
u16 *held;
Obj_10_bss_55CD8_Target *state;
u8 *t8;
MenuEntry *e;
s32 inputIndex;
Obj_10_bss_55CD8_Target *active;
Obj_10_bss_55CD8_Target **inputRef;
s32 prev;
u8 *alternate;
MenuColor v68;
p = (*(u8 (*)[0xA0])&lbl_8_data_A1E8);
flA = 0;
flB = 0;
flC = 0;
if ((*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_0 >> 31) {
if (lbl_8_bss_555 == 0) {
goto end; /* matches retail's single early-exit block */
}
}
state = (*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550);
e = (MenuEntry *)state->unk_3C + state->unk_D;
t8 = (*(u8 (*)[])&lbl_1_bss_9F8) + 8;
if ((((u16 *)t8)[state->unk_C * 10] >> 12) & 1) {
if (e->cur == e->max - 1) {
(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_0 |= 0x20000000;
fn_1_A2D84(0xA9010F00);
} else {
MenuEntry *z;
(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_F = 0;
z = (MenuEntry *)(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_3C;
for (i = 0; i < (*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_3B; i++) {
z->cur = z->max - 1;
z++;
}
fn_1_A2D84(0xA9010F00);
}
} else if (((((u16 *)t8)[state->unk_C * 10] >> 8) & 1) && lbl_8_bss_555 == 0) {
s32 cur = e->cur;
if (cur == e->max - 1) {
(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_0 |= 0x20000000;
fn_1_A2D84(0xA9010F00);
} else {
cnt = (u8)(state->unk_E);
flA = 1;
if (cnt == 7 && state->unk_36 != 0) {
flB = 1;
}
{
switch (state->unk_F) {
case 0: q = e->p4 + cur * 2; break;
case 1: q = e->p8 + cur * 2; break;
case 2: q = e->pC + cur * 2; break;
}
}
strncpy((char *)buf, (char *)q, 2);
if (strncmp((char *)q, (char *)NAME_ENTRY_TEXT(p, 0x224), 2) == 0) {
strncpy((char *)((u8 *)(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550) + (*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_E * 2 + NAME_ENTRY_NAME), (char *)NAME_ENTRY_TEXT(p, 0x220), 2);
} else {
strncpy((char *)((u8 *)(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550) + (*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_E * 2 + NAME_ENTRY_NAME), (char *)q, 2);
}
{
Obj_10_bss_55CD8_Target **advanceRef = &(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550);
Obj_10_bss_55CD8_Target *advance = *advanceRef;
if (advance->unk_E < 7) {
advance->unk_E = advance->unk_E + 1;
} else {
MenuEntry *z;
s32 j;
z = (MenuEntry *)advance->unk_3C;
for (j = 0; j < (*advanceRef)->unk_3B; j++) {
z->cur = z->max - 1;
z++;
}
}
}
(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_F = 0;
}
} else if (((((u16 *)t8) [(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_C * 10] >> 9) & 1) && lbl_8_bss_555 == 0) {
u32 pos;
state = (*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550);
pos = state->unk_E;
flB = pos != 0;
if (pos == 7 && state->unk_36 != 0) {
(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_36 = 0;
(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_37 = 0;
} else {
if (pos != 0) {
state->unk_E = state->unk_E - 1;
}
for (i = (*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_E; i <= 7; i++) {
if (i < 7) {
u8 *shift = (u8 *)(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550) + i * 2;
shift[NAME_ENTRY_NAME] = shift[NAME_ENTRY_NAME + 2];
shift = (u8 *)(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550) + i * 2;
shift[NAME_ENTRY_NAME + 1] = shift[NAME_ENTRY_NAME + 3];
} else {
*((u8 *)(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550) + i * 2 + NAME_ENTRY_NAME) = 0;
*((u8 *)(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550) + i * 2 + NAME_ENTRY_NAME + 1) = 0;
}
}
}
(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_F = 0;
cnt = (u8)((*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_E);
} else {
held = (u16 *)((*(u8 (*)[])&lbl_1_bss_9F8) + 0x10);
if (((held[(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_C * 10] >> 3) & 1) || (((repeat = (u16 *)((*(u8 (*)[])&lbl_1_bss_9F8) + 0x12), repeat[(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_C * 10]) >> 3) & 1)) {
if ((*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_D == 0) {
(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_D = (*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_3B - 1;
} else {
(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_D = (*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_D - 1;
}
(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_F = 0;
} else if (((held[(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_C * 10] >> 2) & 1) || ((repeat[(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_C * 10] >> 2) & 1)) {
if ((*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_D == (*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_3B - 1) {
(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_D = 0;
} else {
(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_D = (*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_D + 1;
}
(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_F = 0;
} else if ((held[(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_C * 10] & 1) || (repeat[(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_C * 10] & 1) || ((repeat[(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_C * 10] >> 8) & 1)) {
if (e->cur == 0) {
e->cur = e->max - 1;
} else {
e->cur = e->cur - 1;
}
(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_F = 0;
} else if (((held[(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_C * 10] >> 1) & 1) || ((repeat[(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_C * 10] >> 1) & 1) || ((repeat[(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_C * 10] >> 9) & 1)) {
if (e->cur == e->max - 1) {
e->cur = 0;
} else {
e->cur = e->cur + 1;
}
(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_F = 0;
} else if ((((u16 *)t8)[(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_C * 10] >> 11) & 1) {
flC = 1;
(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_F = (*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_F + 1;
if ((*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_F > 2) {
(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_F = 0;
} else if ((*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_F == 1) {
alternate = e->p8;
if (alternate == 0) {
flC = 0;
(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_F = 0;
} else if (strncmp((char *)(alternate + e->cur * 2), (char *)NAME_ENTRY_TEXT(p, 0x220), 2) == 0) {
flC = 0;
(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_F = 0;
}
} else if ((*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_F == 2) {
alternate = e->pC;
if (alternate == 0) {
(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_F = 0;
} else if (strncmp((char *)(alternate + e->cur * 2), (char *)NAME_ENTRY_TEXT(p, 0x220), 2) == 0) {
(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_F = 0;
}
}
}
}
{
Obj_10_bss_55CD8_Target **ref = &(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550);
/* Observe the shared state pointer independently before this update stage. */
Obj_10_bss_55CD8_Target *before = *(Obj_10_bss_55CD8_Target **)ref;
Obj_10_bss_55CD8_Target *after;
s32 prev;
prev = *(s8 *)&before->unk_10;
before->unk_10 = ((s8 *)lbl_1_bss_A48)[before->unk_C << 4] >> 2;
after = *ref;
if (*(s8 *)&after->unk_10 == 0) {
u8 t = lbl_1_bss_A48[after->unk_C << 4];
if ((s8)t > 0) {
after->unk_10 = 1;
} else if ((s8)t < 0) {
*(s8 *)&after->unk_10 = -1;
} else {
*(s8 *)&after->unk_10 = prev < 0 ? -1 : 1;
}
}
}
{
Obj_10_bss_55CD8_Target **smoothRef = &(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550);
/* Observe the shared state pointer again for the animation update. */
Obj_10_bss_55CD8_Target *phase = *(Obj_10_bss_55CD8_Target **)smoothRef;
u32 old12;
s32 x;
f64 d;
Obj_10_bss_55CD8_Target *smooth;
phase->unk_11 = phase->unk_11 - phase->unk_10;
smooth = *smoothRef;
old12 = smooth->unk_12;
x = smooth->unk_E * 56 + 98 - old12;
d = lbl_8_rodata_B68 * (f64)x;
if ((s32)d != 0) {
smooth->unk_12 = (s32)((f64)old12 + d);
} else {
s32 step;
if (x < 0) {
step = -1;
} else {
step = x > 0;
}
smooth->unk_12 += step;
}
}
if ((*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_14 != 0) {
(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_14 = (*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_14 - 1;
}
if ((*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_15 != 0) {
(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_15 = (*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_15 - 1;
}
if ((*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_16 != 0) {
(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_16 = (*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_16 - 1;
}
if ((*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_17 != 0) {
(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_17 = (*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_17 - 1;
}
q = (*(u8 (*)[])&lbl_1_bss_9F8) + 0x10;
if (((*(u16 *)(q + (*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_C * 20) >> 3) & 1) || ((*(u16 *)((uptr)((*(u8 (*)[])&lbl_1_bss_9F8) + 0x12) + (*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_C * 20) >> 3) & 1)) {
(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_14 = 8;
}
if (((*(u16 *)(q + (*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_C * 20) >> 2) & 1) || ((*(u16 *)((uptr)((*(u8 (*)[])&lbl_1_bss_9F8) + 0x12) + (*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_C * 20) >> 2) & 1)) {
(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_15 = 8;
}
if ((*(u16 *)(q + (*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_C * 20) & 1) || ((repeat = (u16 *)((*(u8 (*)[])&lbl_1_bss_9F8) + 0x12), repeat[(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_C * 10]) & 1) ||
((repeat[(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_C * 10] >> 8) & 1)) {
(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_16 = 8;
}
if (((*(u16 *)(q + (*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_C * 20) >> 1) & 1) || (((repeat = (u16 *)((*(u8 (*)[])&lbl_1_bss_9F8) + 0x12), repeat[(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_C * 10]) >> 1) & 1) ||
((repeat[(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_C * 10] >> 9) & 1)) {
(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_17 = 8;
}
if (flA != 0) {
v68 = *(const MenuColor *)&lbl_8_rodata_B60;
rp = fn_1_45D0 (*(u32 *)&(*(u32 *)&lbl_801A6410), 0x12, (const char *)NAME_ENTRY_TEXT(p, 0x210), 0x138);
*(u16 *)((u8 *)rp + 8) = (u16)((u32)(cnt & 0xFF) * 56 + 0x7e);
*(u16 *)((u8 *)rp + 10) = 0x17a;
*(u8 *)((u8 *)rp + 0) = 1;
*(u8 *)((u8 *)rp + 1) = 0x18;
*(u16 *)((u8 *)rp + 4) = 0x140;
*(u16 *)((u8 *)rp + 6) = 0xb2;
*(u8 *)((u8 *)rp + 2) = buf[0];
*(u8 *)((u8 *)rp + 3) = buf[1];
*(MenuColor *)((u8 *)rp + 0xd) = v68;
*(u8 *)((u8 *)rp + 0xc) = cnt;
fn_1_435C((*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_8);
fn_1_3F8C((char *)NAME_ENTRY_TEXT(p, 0x238), (void *)fn_8_D630, (void *)rp, 0xb);
}
if (flB != 0) {
(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_20 |= ((u32)0x80000000 >> cnt);
}
if (flA != 0) {
(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_3A = 12;
}
if (flA != 0) {
fn_1_A2D84(0xA9010F00);
}
if (flB != 0) {
fn_1_A2D84(0xA9010200);
}
if (flC != 0) {
fn_1_A2D84(0xA9010000);
}
if (((*(u16 *)(q + (*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_C * 20) >> 3) & 1) || (((repeat = (u16 *)((*(u8 (*)[])&lbl_1_bss_9F8) + 0x12), repeat[(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_C * 10]) >> 3) & 1) ||
((*(u16 *)(q + (*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_C * 20) >> 2) & 1) || ((repeat[(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_C * 10] >> 2) & 1)) {
fn_1_A2D84(0xA9010000);
}
if ((*(u16 *)(q + (*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_C * 20) & 1) || ((repeat = (u16 *)((*(u8 (*)[])&lbl_1_bss_9F8) + 0x12), repeat[(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_C * 10]) & 1) || ((repeat[(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_C * 10] >> 8) & 1) ||
((*(u16 *)(q + (*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_C * 20) >> 1) & 1) || ((repeat[(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_C * 10] >> 1) & 1) || ((repeat[(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_C * 10] >> 9) & 1)) {
fn_1_A2D84(0xA9010000);
}
if (lbl_8_bss_555 != 0) {
fn_1_A2D84(0xA9010200);
(*(Obj_10_bss_55CD8_Target * *)&lbl_8_bss_550)->unk_0 &= ~0x80000000u;
}
lbl_8_bss_555 = 0;
end:
return;
}
#pragma opt_common_subs reset
/* fzgx:end fn_8_E440 */
