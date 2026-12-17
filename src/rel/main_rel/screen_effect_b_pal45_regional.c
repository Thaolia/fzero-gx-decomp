/* PAL (GFZP01) code-only regional fragments of rel/main_rel/screen_effect_b.c: the USA blocks of the functions whose PAL retail code is the same; file-scope data
   definitions are extern declarations (the data stays the retail one), symbol names are PAL's. USA does not build this file. */
#include "types.h"
#include "fzgx_layout.h"
#include "rel/main_rel/rob_object.h"
#include "mmu_addr.h"
#include "fzgx_endian.h"
#include "gcmf_be.h"
#include "dolphin/types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/screen_effect.h"
#include "rel/main_rel/car.h"
#include "dolphin/hw_regs.h"
#include "psvec.h"
#include "fzgx_ppcfp.h"
#include "font.h"
#include "fpscr.h"
#include "rel/main_rel/game_mode.h"
#include "rel/main_rel/screen_fade.h"
#include "layout_check.h"
#include "game/vec3.h"
#include "rel/main_rel/coli_course.h"
#include "rel/main_rel/burner_fx_entry.h"
/* noprologue blocks are also compiled alone; compiled with this prologue they use its declarations */
#define SCREEN_EFFECT_B_C_PROLOGUE
typedef struct {
u32 flags;
s32 count;
void *entries;
} Sig_fn_1_7A67C_EffectTable;
struct fn_1_7A240_lbl_1_rodata_3278 {
u8 pad_0[0x54];
f32 unk_54;
u8 pad_58[0x18];
f32 unk_70;
u8 pad_74[0xC];
f32 unk_80;
u8 pad_84[0x28];
f32 unk_AC;
f32 unk_B0;
};
typedef struct {
u8 pad_0[0x8];
u8 unk_8[0xC];
f32 unk_14;
} EffectObj;
typedef struct {
u8 pad_0[0x2C];
f32 unk_2C;
} CameraLike;
typedef struct {
f32 x;
f32 y;
f32 z;
} Fn183D28Vec3;
typedef struct { u8 r, g, b, a; } fzgx_pool_Color;
typedef struct {
    u32 x;
    u32 y;
    u32 z;
} Triple;
typedef struct {
    u32 flags;
    s32 count;
    void *nodes;
} EffectManager;
typedef struct { u8 unk_00[8]; u32 unk_08,unk_0C,unk_10; f32 unk_14; } Sig_fn_1_556F8_Fn1_556F8Object;
typedef Sig_fn_1_556F8_Fn1_556F8Object Sig_fn_1_5575C_Fn1_5575CObject;
typedef struct Sig_fn_80036070_Fn80036070Data {
    u32 flags;
    u8 pad_04[4];
    u32 dimensions;
    u32 scaled_value;
    u8 pad_10[4];
    u32 value_14;
    u8 pad_18[7];
    u8 enabled;
} Sig_fn_80036070_Fn80036070Data;
typedef struct fn_1_7B558_Vec3 {
    f32 x;
    f32 y;
    f32 z;
} fn_1_7B558_Vec3;
typedef struct {
    u8 unk00[0x2c];
    f32 value;
} GlobalData;
typedef struct {
    u8 pad[0x30];
    f32 mtx[3][4];
} Cam_801A6D00;
typedef struct {
    u32 flags;
    s32 count;
    void *entries;
} EffectTable;
typedef struct fn_1_7AA50_Key {
    u32 unk_0;
    f32 time;
    u8 pad_8[0xC];
} fn_1_7AA50_Key;
/* The model-list table fn_1_1384C walks (Fn1_1384C_List **, ended by a null entry): every field is one entry, so d is
 * pointer-wide too, or its walk reads d and the padding after it as one pointer. */
typedef struct {
    sptr a;
    uptr b;
    uptr c;
    uptr d;
} LoadArgs;
typedef char LoadArgs_has_no_padding[(sizeof(LoadArgs) == 4 * sizeof(uptr)) ? 1 : -1];
typedef struct MapEntry {
    s32 data;
    u32 name;
} MapEntry;
typedef struct {
    s32 count;
    u32 pad4;
    struct MapEntry *entries;
} MapList;
typedef struct {
    u8 pad_0[0x8];
    f32 unk_8[3];
    f32 unk_14;
} fn_1_7B2E8_Model;
typedef struct {
    s32 unk_0;
    u32 unk_4;
    struct {
        u32 unk_0; /* 32-bit handle of the model, see FZGX_MMU_ADDR */
        u32 unk_4; /* 32-bit handle of the name */
    } *unk_8;
} fn_1_7B2E8_List;
extern sptr fn_1_79C88(EffectManager *manager, u32 *out, s32 reverse, f32 value);
extern u32 fn_1_56018(s32 enable);
extern sptr fn_1_7A648(EffectManager *manager);
extern u32 lbl_8006DAEC(void);
extern u32 lbl_8006DBE4(void);
extern u32 lbl_8006DCA4(void);
extern void mathutil_mtxA_rotate_x(s16 angle);
extern void mathutil_mtxA_rotate_y(s16 angle);
extern void fn_1_556F8(Sig_fn_1_556F8_Fn1_556F8Object *);
extern void fn_1_5575C(Sig_fn_1_5575C_Fn1_5575CObject *);
extern void fn_1_55FC4(f32 scale);
extern void fn_1_5616C(s32 index, f32 x, f32 y);
extern void fn_80072558(void);
extern void lbl_8006DC20(void);
extern void lbl_8006DFE8(void *mtx);
extern void lbl_8006E0A4(const void *translation);
extern void lbl_8006E13C(void *);
extern void mathutil_mtxA_rotate_z(s16 angle);
extern void fn_1_4E638(s32 arg);
extern s32 fn_8006FDEC(void);
extern void fn_1_79810(void);
extern void fn_1_79948(void);
extern void fn_1_791B0(void);
extern void fn_1_9A1E8(void);
extern void fn_1_9A864(void);
extern u8 fn_1_7B074(void);
extern void fn_80071718(void *);
extern void fn_800711A8(void *);
extern void fn_1_14CB4(void);
extern void fn_1_FA84(void);
extern void lbl_8006DBAC(void *arg0);
extern void lbl_8006E1B0(void *arg0, void *arg1);
extern int sprintf(char *s, const char *format, ...);
extern s32 fn_1_465D0(char *path, s32 arg1);
extern void fn_1_14D5C(int arg0, int arg1);
extern void fn_1_46EA8(u32 value);
extern void fn_1_12620(s32 arg0);
extern s32 fn_1_46DC4(sptr value);
extern FontDrawPacket lbl_1_rodata_26F8;
extern void fn_1_51914(const FontDrawPacket *src);
extern void fn_1_51990(void *obj);
extern void fn_1_D07E0(f32 arg0, f32 arg1, f32 arg2);
extern void fn_80038EEC(f32 left, f32 top, f32 width, f32 height, f32 near_z, f32 far_z);
extern u32 fn_80074188(u32 arg0, u32 arg1, u32 arg2, u32 arg3);
extern void fn_80036070(const Sig_fn_80036070_Fn80036070Data *, u32 *, u16 *, u16 *, u32 *, u32 *, u32 *, u8 *);
extern void fn_8006F120(Vec3 *arg0, Vec3 *arg1);
extern f32 fn_8006F774(f32 arg0, f32 arg1);
extern CameraLike *lbl_801A6D00;
extern s8 camera_get_state(void);
extern u8 fn_1_5348(void);
extern s32 fn_1_58C4(void);
extern void fn_1_550A8(void);
extern void fn_1_7926C(s32);
extern void fn_1_550E0(void);
extern void lbl_8006DD14(void *, void *);
extern void fn_80038F10(f32* out);
extern void GXGetScissor(u32 *left, u32 *top, u32 *width, u32 *height);
extern void GXGetProjectionv(f32* out);
extern void fn_80072270(f32 *);
extern void fn_80008BEC(void *dest, int value, u32 size);
extern void lbl_8006D758(void);
extern void lbl_8006DB74(void *);
extern void lbl_8006E0C8(void *);
extern void fn_1_7AA50(f32 time);
extern void fn_1_7E8F4(void);
#ifdef __MWERKS__
extern void fzgx_pool_sink_p(void *);
extern void fzgx_pool_sink_f(f32);
#endif
extern f32 fn_1_9E14C(s32 count, void *keys, f32 t);
extern void lbl_8006D7DC(void *);
extern uptr lbl_1_bss_38460[7];
extern u8 lbl_1_bss_384B4;
extern void *fn_1_D3A4C(void *name);
extern void *fn_1_D3768(void *name, void *user);
extern u32 fn_80077D40(void *textures);
extern u32 fn_80077BD4(void *maps);
extern void fn_1_13B98(s32 course, s32 initModels);
extern void fn_1_F6A8(void);
extern void fn_1_9AABC(int mode);
extern void fn_1_1384C(void *);
extern s16 fn_1_12EF24(s16 row, s16 column);
extern void fzgx_touch(const void *);
extern void fn_1_7B4C0(void);
extern void *fn_1_D38C4(void *name);
extern void *fn_1_D35D4(void *name, void *user);
extern char *strstr(const char *str, const char *needle);
extern u32 lbl_801A66A0;
extern s8 fn_1_A5DC4(void);
extern u32 __cvt_fp2unsigned(f64);
extern void fn_1_A71CC(void);
extern f32 lbl_8006D188(s16);
extern void fn_1_A7024(f32 fovy, f32 aspect, f32 near, f32 far);
extern f32 lbl_8006D21C(s32);
extern f32 lbl_8006D668(void *);
extern void lbl_8006DCDC(void);
extern void fn_1_F7870(void *value);
extern void lbl_8006E0B4(f32, f32, f32);
extern void fn_1_55FF0(f32 scale);
extern void fn_1_5621C(f32 r, f32 g, f32 b, f32 a);
extern void fn_1_556B8(void *value);
extern void fn_1_A722C(void);
extern s16 fn_1_6B48(s32 index);
extern s32 fn_1_6F84(void);
extern u32 fn_1_1FB80(void *pos, u32 mask);
extern void fn_1_7A6B4(void);
extern void fn_1_681C(u32 index, u32 *output);
extern void fn_1_7A9B8(void);
extern void fn_1_862D4(int index, Vec3 *out);
extern f32 fn_1_A71AC(void);
extern void *fn_1_7A67C(EffectTable *table);
typedef struct ScreenFxEntry {
    s8 key;
    s8 type;
    u8 pad_2[2];
    f32 unk_4;
    f32 unk_8;
    u8 unk_C;
    u8 unk_D;
    u8 unk_E;
    u8 pad_F;
} ScreenFxEntry;
/* The objects of this TU, in retail order. MWCC lays zero initialised objects out in definition order
 * (uninitialised ones follow their first use), so every scalar carries `= 0`. */
static const ScreenFxEntry lbl_1_rodata_3278[5] = {
    { 4, 5, { 0, 0 }, -200.0f, 1000.0f, 0x00, 0x6E, 0x96, 0 },
    { 8, 5, { 0, 0 }, -200.0f, 2000.0f, 0x0A, 0x0A, 0x28, 0 },
    { 7, 4, { 0, 0 }, 0.0f, 3000.0f, 0x17, 0x1A, 0x1D, 0 },
    { 12, 2, { 0, 0 }, 0.0f, 820.0f, 0x6E, 0x78, 0x79, 0 },
    { -1, 4, { 0, 0 }, 0.0f, 100.0f, 0, 0, 0, 0 },
};
#if defined(__MWERKS__) || (defined(__BYTE_ORDER__) && __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__)
#define FZGX_BE_BYTES(a, b, c, d) a, b, c, d
#else
#define FZGX_BE_BYTES(a, b, c, d) d, c, b, a
#endif
#include "rel/main_rel/data/lbl_1_data_1DEF0.h"
/* .data 0x1dcf0 size 0x4 */
char lbl_1_data_1DCF0[4] = "NON"; /* .data 0x1dcf4 size 0xc */
char lbl_1_data_1DCF4[12] = "MASTER RECV"; /* .data 0x1dd00 size 0xc */
char lbl_1_data_1DD00[12] = "MASTER SEND"; /* .data 0x1dd0c size 0xb */
char lbl_1_data_1DD0C[11] = "SLAVE SEND"; /* .data 0x1dd18 size 0xb */
char lbl_1_data_1DD18[11] = "SLAVE RECV"; /* .data 0x1dd24 size 0x5 */
char lbl_1_data_1DD24[5] = "INIT"; /* .data 0x1dd2c size 0x5 */
char lbl_1_data_1DD2C[5] = "TEST"; /* .data 0x1dd34 size 0x8 */
char lbl_1_data_1DD34[8] = "TESTEND"; /* .data 0x1dd3c size 0x6 */
char lbl_1_data_1DD3C[6] = "SETUP"; /* .data 0x1dd44 size 0xb */
char lbl_1_data_1DD44[11] = "SETUP_DONE"; /* .data 0x1dd50 size 0xe */
char lbl_1_data_1DD50[14] = "SETUP_COUNTER"; /* .data 0x1dd60 size 0xf */
char lbl_1_data_1DD60[15] = "SETUP_CNT_DONE"; /* .data 0x1dd70 size 0x7 */
char lbl_1_data_1DD70[7] = "UNLINK"; /* .data 0x1dd78 size 0x5 */
char lbl_1_data_1DD78[5] = "COIN"; /* .data 0x1dd80 size 0xb */
char lbl_1_data_1DD80[11] = "ENTRY_WAIT"; /* .data 0x1dd8c size 0xb */
char lbl_1_data_1DD8C[11] = "CHALLENGER"; /* .data 0x1dd98 size 0xe */
char lbl_1_data_1DD98[14] = "CHALLENGER_OK"; /* .data 0x1dda8 size 0x6 */
char lbl_1_data_1DDA8[6] = "ENTRY"; /* .data 0x1ddb0 size 0x9 */
char lbl_1_data_1DDB0[9] = "ENTRY_OK"; /* .data 0x1ddbc size 0xc */
char lbl_1_data_1DDBC[12] = "SINGLECHECK"; /* .data 0x1ddc8 size 0xf */
char lbl_1_data_1DDC8[15] = "SINGLECHECK_OK"; /* .data 0x1ddd8 size 0x7 */
char lbl_1_data_1DDD8[7] = "COURSE"; /* .data 0x1dde0 size 0xa */
char lbl_1_data_1DDE0[10] = "COURSE_OK"; /* .data 0x1ddec size 0xc */
char lbl_1_data_1DDEC[12] = "COURSE_DATA"; /* .data 0x1ddf8 size 0xf */
char lbl_1_data_1DDF8[15] = "COURSE_DATA_OK"; /* .data 0x1de08 size 0x8 */
char lbl_1_data_1DE08[8] = "MACHINE"; /* .data 0x1de10 size 0xb */
char lbl_1_data_1DE10[11] = "MACHINE_OK"; /* .data 0x1de1c size 0x7 */
char lbl_1_data_1DE1C[7] = "CONFIG"; /* .data 0x1de24 size 0xa */
char lbl_1_data_1DE24[10] = "CONFIG_OK"; /* .data 0x1de30 size 0xe */
char lbl_1_data_1DE30[14] = "COUNTERADJUST"; /* .data 0x1de40 size 0x9 */
char lbl_1_data_1DE40[9] = "LINKWAIT"; /* .data 0x1de4c size 0xb */
char lbl_1_data_1DE4C[11] = "LINKWAITOK"; /* .data 0x1de58 size 0x8 */
char lbl_1_data_1DE58[8] = "LINKSEL"; /* .data 0x1de60 size 0x12 */
char lbl_1_data_1DE60[18] = "LINKDELIVERYSTART"; /* .data 0x1de74 size 0xd */
char lbl_1_data_1DE74[13] = "LINKDELIVERY"; /* .data 0x1de84 size 0xf */
char lbl_1_data_1DE84[15] = "LINKDELIVERYOK"; /* .data 0x1de94 size 0xa */
char lbl_1_data_1DE94[10] = "LINKSELOK"; /* .data 0x1dea0 size 0xb */
char lbl_1_data_1DEA0[11] = "COURSEVIEW"; /* .data 0x1deac size 0xe */
char lbl_1_data_1DEAC[14] = "COURSEVIEW_OK"; /* .data 0x1debc size 0x8 */
char lbl_1_data_1DEBC[8] = "LINKREQ"; /* .data 0x1dec4 size 0xc */
char lbl_1_data_1DEC4[12] = "LINKSTANDBY"; /* .data 0x1ded0 size 0x7 */
char lbl_1_data_1DED0[7] = "LINKOK"; /* .data 0x1ded8 size 0x5 */
char lbl_1_data_1DED8[5] = "LINK"; /* .data 0x1dee0 size 0x6 */
char lbl_1_data_1DEE0[6] = "PAUSE"; /* .data 0x1dee8 size 0x6 */
char lbl_1_data_1DEE8[6] = "ERROR"; /* .data 0x1def0 size 0xb4 */
Data_lbl_1_data_1DEF0 lbl_1_data_1DEF0 = {
    (u8 *)&lbl_1_data_1DCF0,
    (u8 *)&lbl_1_data_1DCF4,
    (u8 *)&lbl_1_data_1DD00,
    (u8 *)&lbl_1_data_1DD0C,
    (u8 *)&lbl_1_data_1DD18,
    (u8 *)&lbl_1_data_1DD24,
    (u8 *)&lbl_1_data_1DD2C,
    (u8 *)&lbl_1_data_1DD34,
    (u8 *)&lbl_1_data_1DD3C,
    (u8 *)&lbl_1_data_1DD44,
    (u8 *)&lbl_1_data_1DD50,
    (u8 *)&lbl_1_data_1DD60,
    (u8 *)&lbl_1_data_1DD70,
    (u8 *)&lbl_1_data_1DD78,
    (u8 *)&lbl_1_data_1DD80,
    (u8 *)&lbl_1_data_1DD8C,
    (u8 *)&lbl_1_data_1DD98,
    (u8 *)&lbl_1_data_1DDA8,
    (u8 *)&lbl_1_data_1DDB0,
    (u8 *)&lbl_1_data_1DDBC,
    (u8 *)&lbl_1_data_1DDC8,
    (u8 *)&lbl_1_data_1DDD8,
    (u8 *)&lbl_1_data_1DDE0,
    (u8 *)&lbl_1_data_1DDEC,
    (u8 *)&lbl_1_data_1DDF8,
    (u8 *)&lbl_1_data_1DE08,
    (u8 *)&lbl_1_data_1DE10,
    (u8 *)&lbl_1_data_1DE1C,
    (u8 *)&lbl_1_data_1DE24,
    (u8 *)&lbl_1_data_1DE30,
    (u8 *)&lbl_1_data_1DE40,
    (u8 *)&lbl_1_data_1DE4C,
    (u8 *)&lbl_1_data_1DE58,
    (u8 *)&lbl_1_data_1DE60,
    (u8 *)&lbl_1_data_1DE74,
    (u8 *)&lbl_1_data_1DE84,
    (u8 *)&lbl_1_data_1DE94,
    (u8 *)&lbl_1_data_1DEA0,
    (u8 *)&lbl_1_data_1DEAC,
    (u8 *)&lbl_1_data_1DEBC,
    (u8 *)&lbl_1_data_1DEC4,
    (u8 *)&lbl_1_data_1DED0,
    (u8 *)&lbl_1_data_1DED8,
    (u8 *)&lbl_1_data_1DEE0,
    (u8 *)&lbl_1_data_1DEE8
}; /* .data 0x1dfa4 size 0xc */
Obj_1_data_1DFA4 lbl_1_data_1DFA4 = {
    0.0f,
    0x00000000U,
    -1,
    {0x00U, 0x00U}
}; /* .data 0x1dfb0 size 0x508 */
Obj_1_data_1DFB0 lbl_1_data_1DFB0 = {
    30.0f,
    {FZGX_BE_BYTES(0xC4U, 0xAEU, 0xB0U, 0x00U), FZGX_BE_BYTES(0x45U, 0x3FU, 0x9CU, 0xCDU), FZGX_BE_BYTES(0x45U, 0x26U, 0x47U, 0xD7U), FZGX_BE_BYTES(0xBEU, 0x2DU, 0x0EU, 0x56U), FZGX_BE_BYTES(0x42U, 0x03U, 0xA1U, 0xCBU), FZGX_BE_BYTES(0x44U, 0x56U, 0x2BU, 0x12U), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0xC4U, 0xB5U, 0xA3U, 0x33U), FZGX_BE_BYTES(0x45U, 0x3FU, 0x9CU, 0xCDU), FZGX_BE_BYTES(0x45U, 0x23U, 0x96U, 0x3DU), FZGX_BE_BYTES(0xC2U, 0x5FU, 0x37U, 0x4CU), FZGX_BE_BYTES(0x42U, 0x03U, 0xA1U, 0xCBU), FZGX_BE_BYTES(0x44U, 0x4BU, 0x64U, 0xCDU), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0xC4U, 0xAEU, 0xB0U, 0x00U), FZGX_BE_BYTES(0x45U, 0x3FU, 0x9CU, 0xCDU), FZGX_BE_BYTES(0x45U, 0x26U, 0x47U, 0xD7U), FZGX_BE_BYTES(0xBEU, 0x2DU, 0x0EU, 0x56U), FZGX_BE_BYTES(0x42U, 0x03U, 0xA1U, 0xCBU), FZGX_BE_BYTES(0x44U, 0x56U, 0x2BU, 0x12U), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0xC4U, 0xE7U, 0x49U, 0x9AU), FZGX_BE_BYTES(0x45U, 0x26U, 0x55U, 0x9AU), FZGX_BE_BYTES(0x45U, 0x4EU, 0xD9U, 0x71U), FZGX_BE_BYTES(0x42U, 0xC9U, 0x6BU, 0x02U), FZGX_BE_BYTES(0xC3U, 0xD3U, 0xE6U, 0x66U), FZGX_BE_BYTES(0x43U, 0xADU, 0x55U, 0x81U), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0xC4U, 0xAEU, 0xB0U, 0x00U), FZGX_BE_BYTES(0x45U, 0x3FU, 0x9CU, 0xCDU), FZGX_BE_BYTES(0x45U, 0x26U, 0x47U, 0xD7U), FZGX_BE_BYTES(0xBEU, 0x2DU, 0x0EU, 0x56U), FZGX_BE_BYTES(0x42U, 0x03U, 0xA1U, 0xCBU), FZGX_BE_BYTES(0x44U, 0x56U, 0x2BU, 0x12U), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0x45U, 0x1BU, 0xF2U, 0x8FU), FZGX_BE_BYTES(0x45U, 0x48U, 0x12U, 0x3DU), FZGX_BE_BYTES(0x45U, 0x16U, 0xFAU, 0xE1U), FZGX_BE_BYTES(0xC3U, 0x45U, 0x70U, 0xA4U), FZGX_BE_BYTES(0x43U, 0x3CU, 0xAFU, 0xDFU), FZGX_BE_BYTES(0x42U, 0x76U, 0xA8U, 0xF6U), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0xC4U, 0xAEU, 0xB0U, 0x00U), FZGX_BE_BYTES(0x45U, 0x3FU, 0x9CU, 0xCDU), FZGX_BE_BYTES(0x45U, 0x26U, 0x47U, 0xD7U), FZGX_BE_BYTES(0xBEU, 0x2DU, 0x0EU, 0x56U), FZGX_BE_BYTES(0x42U, 0x03U, 0xA1U, 0xCBU), FZGX_BE_BYTES(0x44U, 0x56U, 0x2BU, 0x12U), FZGX_BE_BYTES(0x42U, 0x24U, 0x00U, 0x00U), FZGX_BE_BYTES(0xC4U, 0x6CU, 0x6AU, 0xE1U), FZGX_BE_BYTES(0x45U, 0xAAU, 0x83U, 0x5CU), FZGX_BE_BYTES(0x45U, 0x32U, 0x15U, 0x9AU), FZGX_BE_BYTES(0x44U, 0x1EU, 0x65U, 0xF4U), FZGX_BE_BYTES(0xC3U, 0x08U, 0x3AU, 0xE1U), FZGX_BE_BYTES(0x44U, 0x39U, 0xAEU, 0x25U), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0xC4U, 0xDFU, 0xC0U, 0x00U), FZGX_BE_BYTES(0x44U, 0xFCU, 0xBBU, 0x85U), FZGX_BE_BYTES(0xC5U, 0x25U, 0xFCU, 0xCDU), FZGX_BE_BYTES(0x44U, 0x10U, 0xC5U, 0xD3U), FZGX_BE_BYTES(0xC1U, 0xC5U, 0x26U, 0xE9U), FZGX_BE_BYTES(0xC3U, 0xEBU, 0xACU, 0xCDU), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0x44U, 0x84U, 0x67U, 0x5CU), FZGX_BE_BYTES(0x46U, 0x0FU, 0xD2U, 0x85U), FZGX_BE_BYTES(0x44U, 0x80U, 0x94U, 0xCDU), FZGX_BE_BYTES(0x44U, 0x4FU, 0xA3U, 0xC7U), FZGX_BE_BYTES(0x41U, 0xBBU, 0x62U, 0x4EU), FZGX_BE_BYTES(0x44U, 0x5AU, 0xBDU, 0xB2U), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0x44U, 0x09U, 0xDDU, 0x71U), FZGX_BE_BYTES(0x45U, 0x83U, 0x6DU, 0x85U), FZGX_BE_BYTES(0x45U, 0x2FU, 0xAFU, 0x0AU), FZGX_BE_BYTES(0x44U, 0x7CU, 0xAEU, 0xB8U), FZGX_BE_BYTES(0xC3U, 0x41U, 0x3AU, 0xE1U), FZGX_BE_BYTES(0x43U, 0x74U, 0xB4U, 0x7BU), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0xC4U, 0x78U, 0x6BU, 0x85U), FZGX_BE_BYTES(0x45U, 0x4AU, 0xEDU, 0x48U), FZGX_BE_BYTES(0x44U, 0xF9U, 0x78U, 0xF6U), FZGX_BE_BYTES(0x43U, 0xAEU, 0x25U, 0xC3U), FZGX_BE_BYTES(0xC2U, 0xF9U, 0xA3U, 0xD7U), FZGX_BE_BYTES(0x43U, 0xFCU, 0xC3U, 0x75U), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0xC4U, 0xAEU, 0xB0U, 0x00U), FZGX_BE_BYTES(0x45U, 0x3FU, 0x9CU, 0xCDU), FZGX_BE_BYTES(0x45U, 0x26U, 0x47U, 0xD7U), FZGX_BE_BYTES(0xBEU, 0x2DU, 0x0EU, 0x56U), FZGX_BE_BYTES(0x42U, 0x03U, 0xA1U, 0xCBU), FZGX_BE_BYTES(0x44U, 0x56U, 0x2BU, 0x12U), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0x41U, 0xCDU, 0xCCU, 0xCDU), FZGX_BE_BYTES(0x45U, 0x7CU, 0x0CU, 0x00U), FZGX_BE_BYTES(0x45U, 0xB0U, 0xECU, 0x7BU), FZGX_BE_BYTES(0x44U, 0x78U, 0xF7U, 0x4CU), FZGX_BE_BYTES(0xC3U, 0x55U, 0x26U, 0x66U), FZGX_BE_BYTES(0x44U, 0x63U, 0xADU, 0x3FU), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0x44U, 0x77U, 0x2CU, 0x9CU), FZGX_BE_BYTES(0x45U, 0x63U, 0xBFU, 0xAEU), FZGX_BE_BYTES(0x44U, 0xE4U, 0x96U, 0x66U), FZGX_BE_BYTES(0x44U, 0x14U, 0x9FU, 0x7DU), FZGX_BE_BYTES(0x42U, 0x9AU, 0x67U, 0xF0U), FZGX_BE_BYTES(0x44U, 0x30U, 0xECU, 0x29U), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0x44U, 0xEEU, 0x28U, 0x52U), FZGX_BE_BYTES(0x45U, 0x8FU, 0x66U, 0x14U), FZGX_BE_BYTES(0x45U, 0xAEU, 0xB7U, 0x1FU), FZGX_BE_BYTES(0x44U, 0x51U, 0x31U, 0x06U), FZGX_BE_BYTES(0xC3U, 0x0EU, 0x38U, 0x52U), FZGX_BE_BYTES(0x44U, 0x93U, 0x10U, 0x00U), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0x45U, 0x28U, 0x4BU, 0x5CU), FZGX_BE_BYTES(0x45U, 0x47U, 0x9BU, 0x5CU), FZGX_BE_BYTES(0x45U, 0x30U, 0x01U, 0x1FU), FZGX_BE_BYTES(0xC3U, 0xE5U, 0x55U, 0xC3U), FZGX_BE_BYTES(0x43U, 0xCEU, 0xFEU, 0x35U), FZGX_BE_BYTES(0x43U, 0x41U, 0x61U, 0x89U), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0xC5U, 0x4EU, 0x16U, 0x66U), FZGX_BE_BYTES(0x45U, 0xF9U, 0x62U, 0xCDU), FZGX_BE_BYTES(0x45U, 0x28U, 0x26U, 0xB8U), FZGX_BE_BYTES(0xC4U, 0xDBU, 0x33U, 0x33U), FZGX_BE_BYTES(0x43U, 0x26U, 0xE1U, 0x06U), FZGX_BE_BYTES(0x43U, 0x6FU, 0xABU, 0x02U), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0xC4U, 0xAEU, 0xB0U, 0x00U), FZGX_BE_BYTES(0x45U, 0x3FU, 0x9CU, 0xCDU), FZGX_BE_BYTES(0x45U, 0x26U, 0x47U, 0xD7U), FZGX_BE_BYTES(0xBEU, 0x2DU, 0x0EU, 0x56U), FZGX_BE_BYTES(0x42U, 0x03U, 0xA1U, 0xCBU), FZGX_BE_BYTES(0x44U, 0x56U, 0x2BU, 0x12U), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0xC4U, 0xAEU, 0xB0U, 0x00U), FZGX_BE_BYTES(0x45U, 0x3FU, 0x9CU, 0xCDU), FZGX_BE_BYTES(0x45U, 0x26U, 0x47U, 0xD7U), FZGX_BE_BYTES(0xBEU, 0x2DU, 0x0EU, 0x56U), FZGX_BE_BYTES(0x42U, 0x03U, 0xA1U, 0xCBU), FZGX_BE_BYTES(0x44U, 0x56U, 0x2BU, 0x12U), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0xC4U, 0xAEU, 0xB0U, 0x00U), FZGX_BE_BYTES(0x45U, 0x3FU, 0x9CU, 0xCDU), FZGX_BE_BYTES(0x45U, 0x26U, 0x47U, 0xD7U), FZGX_BE_BYTES(0xBEU, 0x2DU, 0x0EU, 0x56U), FZGX_BE_BYTES(0x42U, 0x03U, 0xA1U, 0xCBU), FZGX_BE_BYTES(0x44U, 0x56U, 0x2BU, 0x12U), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0x45U, 0xDCU, 0x87U, 0x85U), FZGX_BE_BYTES(0x44U, 0xE0U, 0x0DU, 0x71U), FZGX_BE_BYTES(0xC5U, 0xE9U, 0xF1U, 0x9AU), FZGX_BE_BYTES(0x45U, 0x12U, 0x8BU, 0x85U), FZGX_BE_BYTES(0xC4U, 0xBFU, 0x93U, 0x33U), FZGX_BE_BYTES(0x43U, 0x2CU, 0x1EU, 0x77U), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0xC4U, 0xAEU, 0xB0U, 0x00U), FZGX_BE_BYTES(0x45U, 0x3FU, 0x9CU, 0xCDU), FZGX_BE_BYTES(0x45U, 0x26U, 0x47U, 0xD7U), FZGX_BE_BYTES(0xBEU, 0x2DU, 0x0EU, 0x56U), FZGX_BE_BYTES(0x42U, 0x03U, 0xA1U, 0xCBU), FZGX_BE_BYTES(0x44U, 0x56U, 0x2BU, 0x12U), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0xC4U, 0xAEU, 0xB0U, 0x00U), FZGX_BE_BYTES(0x45U, 0x3FU, 0x9CU, 0xCDU), FZGX_BE_BYTES(0x45U, 0x26U, 0x47U, 0xD7U), FZGX_BE_BYTES(0xBEU, 0x2DU, 0x0EU, 0x56U), FZGX_BE_BYTES(0x42U, 0x03U, 0xA1U, 0xCBU), FZGX_BE_BYTES(0x44U, 0x56U, 0x2BU, 0x12U), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0x45U, 0x50U, 0xA2U, 0x8FU), FZGX_BE_BYTES(0x46U, 0x5CU, 0xADU, 0x9AU), FZGX_BE_BYTES(0x44U, 0x7EU, 0x03U, 0xD7U), FZGX_BE_BYTES(0x44U, 0x81U, 0x43U, 0xD7U), FZGX_BE_BYTES(0x43U, 0x9FU, 0xE2U, 0x2DU), FZGX_BE_BYTES(0xC5U, 0x05U, 0xABU, 0x33U), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0x44U, 0xAEU, 0x7EU, 0xB8U), FZGX_BE_BYTES(0x45U, 0xD5U, 0x59U, 0x85U), FZGX_BE_BYTES(0xC2U, 0xCDU, 0x1EU, 0xB8U), FZGX_BE_BYTES(0x44U, 0xAEU, 0x7EU, 0xB8U), FZGX_BE_BYTES(0xC2U, 0x31U, 0x46U, 0xA8U), FZGX_BE_BYTES(0xC2U, 0xCDU, 0x1EU, 0xB8U), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0xC3U, 0x66U, 0x68U, 0xF6U), FZGX_BE_BYTES(0x45U, 0xA9U, 0xE4U, 0xA4U), FZGX_BE_BYTES(0x44U, 0xC8U, 0x25U, 0x1FU), FZGX_BE_BYTES(0xC4U, 0x08U, 0x6AU, 0x3DU), FZGX_BE_BYTES(0xC2U, 0xACU, 0xAEU, 0x98U), FZGX_BE_BYTES(0x44U, 0x3FU, 0xE0U, 0xA4U), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0x45U, 0x48U, 0x9DU, 0xECU), FZGX_BE_BYTES(0x45U, 0xE7U, 0xB5U, 0xD7U), FZGX_BE_BYTES(0x45U, 0x7EU, 0xA3U, 0x5CU), FZGX_BE_BYTES(0x42U, 0x4BU, 0x61U, 0x48U), FZGX_BE_BYTES(0xC4U, 0x20U, 0x83U, 0x33U), FZGX_BE_BYTES(0x44U, 0xA1U, 0x35U, 0x1FU), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0xC3U, 0x23U, 0xB5U, 0xC3U), FZGX_BE_BYTES(0x45U, 0x56U, 0xCBU, 0x85U), FZGX_BE_BYTES(0xC4U, 0x46U, 0x5EU, 0xB8U), FZGX_BE_BYTES(0x43U, 0xF2U, 0x4DU, 0xD3U), FZGX_BE_BYTES(0x42U, 0xC6U, 0xE8U, 0xF6U), FZGX_BE_BYTES(0x43U, 0x82U, 0x16U, 0xC9U), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0x45U, 0x10U, 0x1DU, 0xC3U), FZGX_BE_BYTES(0x45U, 0x53U, 0x9FU, 0x33U), FZGX_BE_BYTES(0xC5U, 0x14U, 0x98U, 0x00U), FZGX_BE_BYTES(0xC4U, 0x7EU, 0x20U, 0x00U), FZGX_BE_BYTES(0xC4U, 0x04U, 0x05U, 0x1FU), FZGX_BE_BYTES(0xC3U, 0x1CU, 0xD7U, 0x0AU), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0xC4U, 0xAEU, 0xB0U, 0x00U), FZGX_BE_BYTES(0x45U, 0x3FU, 0x9CU, 0xCDU), FZGX_BE_BYTES(0x45U, 0x26U, 0x47U, 0xD7U), FZGX_BE_BYTES(0xBEU, 0x2DU, 0x0EU, 0x56U), FZGX_BE_BYTES(0x42U, 0x03U, 0xA1U, 0xCBU), FZGX_BE_BYTES(0x44U, 0x56U, 0x2BU, 0x12U), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0x44U, 0x46U, 0xD1U, 0x89U), FZGX_BE_BYTES(0x45U, 0x82U, 0xE0U, 0x14U), FZGX_BE_BYTES(0x44U, 0x4EU, 0xAFU, 0x6DU), FZGX_BE_BYTES(0x43U, 0x00U, 0x77U, 0x8DU), FZGX_BE_BYTES(0xC1U, 0xD5U, 0x56U, 0x04U), FZGX_BE_BYTES(0x42U, 0xC6U, 0x94U, 0x7BU), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0xC4U, 0x8CU, 0x56U, 0x66U), FZGX_BE_BYTES(0x45U, 0x11U, 0x82U, 0x3DU), FZGX_BE_BYTES(0x45U, 0x8DU, 0xCDU, 0xAEU), FZGX_BE_BYTES(0x42U, 0xDCU, 0xCBU, 0xC7U), FZGX_BE_BYTES(0x42U, 0xD1U, 0x29U, 0xFCU), FZGX_BE_BYTES(0x43U, 0xFFU, 0x7FU, 0x7DU), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0xC4U, 0xB2U, 0x20U, 0x00U), FZGX_BE_BYTES(0x45U, 0xBEU, 0xE8U, 0xA4U), FZGX_BE_BYTES(0x45U, 0x31U, 0xF5U, 0x71U), FZGX_BE_BYTES(0x43U, 0x5AU, 0x49U, 0x37U), FZGX_BE_BYTES(0xC0U, 0xFBU, 0x33U, 0x33U), FZGX_BE_BYTES(0x44U, 0x19U, 0x0AU, 0x1DU), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0xC4U, 0xECU, 0xC6U, 0x66U), FZGX_BE_BYTES(0x45U, 0xCAU, 0xABU, 0xAEU), FZGX_BE_BYTES(0x45U, 0xA9U, 0xA9U, 0x48U), FZGX_BE_BYTES(0x43U, 0x4BU, 0xD6U, 0x46U), FZGX_BE_BYTES(0x42U, 0xE9U, 0x99U, 0x9AU), FZGX_BE_BYTES(0x44U, 0x52U, 0x28U, 0x00U), FZGX_BE_BYTES(0x42U, 0x48U, 0x00U, 0x00U), FZGX_BE_BYTES(0xC3U, 0x24U, 0x0FU, 0x5CU), FZGX_BE_BYTES(0x45U, 0x5FU, 0xB9U, 0x9AU), FZGX_BE_BYTES(0x44U, 0xDFU, 0x8FU, 0x0AU), FZGX_BE_BYTES(0x44U, 0x3DU, 0xDDU, 0x2FU), FZGX_BE_BYTES(0xC2U, 0xAEU, 0xCCU, 0x4AU), FZGX_BE_BYTES(0x43U, 0x6BU, 0xABU, 0x44U), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0x43U, 0xD6U, 0xE0U, 0x00U), FZGX_BE_BYTES(0x45U, 0x92U, 0x4DU, 0x9AU), FZGX_BE_BYTES(0x44U, 0x2BU, 0x53U, 0x33U), FZGX_BE_BYTES(0xC3U, 0xBDU, 0x4CU, 0xCDU), FZGX_BE_BYTES(0x43U, 0x65U, 0xADU, 0xD3U), FZGX_BE_BYTES(0xC2U, 0x5CU, 0x06U, 0x25U), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0x43U, 0xD6U, 0xE0U, 0x00U), FZGX_BE_BYTES(0x45U, 0x92U, 0x4DU, 0x9AU), FZGX_BE_BYTES(0x44U, 0x2BU, 0x53U, 0x33U), FZGX_BE_BYTES(0xC3U, 0xBDU, 0x4CU, 0xCDU), FZGX_BE_BYTES(0x43U, 0x65U, 0xADU, 0xD3U), FZGX_BE_BYTES(0xC2U, 0x5CU, 0x06U, 0x25U), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0xC4U, 0x85U, 0x59U, 0x9AU), FZGX_BE_BYTES(0x46U, 0x5FU, 0x59U, 0x33U), FZGX_BE_BYTES(0xC5U, 0x7DU, 0xF3U, 0x33U), FZGX_BE_BYTES(0xC4U, 0x94U, 0x76U, 0x66U), FZGX_BE_BYTES(0xC2U, 0x8AU, 0xE5U, 0x60U), FZGX_BE_BYTES(0xC5U, 0x81U, 0x67U, 0x33U), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0x44U, 0x07U, 0xD0U, 0xA4U), FZGX_BE_BYTES(0x45U, 0xCAU, 0x09U, 0x1FU), FZGX_BE_BYTES(0x44U, 0x12U, 0xD7U, 0xCFU), FZGX_BE_BYTES(0x43U, 0xFBU, 0xC6U, 0x25U), FZGX_BE_BYTES(0xC2U, 0xC1U, 0x56U, 0x87U), FZGX_BE_BYTES(0x44U, 0x05U, 0xC8U, 0x83U), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0x45U, 0x81U, 0x71U, 0x1FU), FZGX_BE_BYTES(0x46U, 0x83U, 0x0DU, 0x9AU), FZGX_BE_BYTES(0xC5U, 0x3AU, 0x13U, 0x33U), FZGX_BE_BYTES(0x45U, 0x81U, 0x71U, 0x1FU), FZGX_BE_BYTES(0x43U, 0x0CU, 0xD4U, 0x7BU), FZGX_BE_BYTES(0xC5U, 0x3AU, 0x13U, 0x33U), FZGX_BE_BYTES(0x42U, 0x70U, 0x00U, 0x00U), FZGX_BE_BYTES(0x43U, 0xA3U, 0x48U, 0x31U), FZGX_BE_BYTES(0x46U, 0x87U, 0x89U, 0x9AU), FZGX_BE_BYTES(0xC5U, 0xBBU, 0x43U, 0x33U), FZGX_BE_BYTES(0x43U, 0xA3U, 0x48U, 0x31U), FZGX_BE_BYTES(0xC1U, 0x20U, 0x00U, 0x00U), FZGX_BE_BYTES(0xC5U, 0xBBU, 0x43U, 0x33U), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0x44U, 0x91U, 0x02U, 0x3DU), FZGX_BE_BYTES(0x46U, 0x60U, 0xA1U, 0x33U), FZGX_BE_BYTES(0xC5U, 0x4CU, 0xE9U, 0x9AU), FZGX_BE_BYTES(0x44U, 0x91U, 0x02U, 0x3DU), FZGX_BE_BYTES(0x43U, 0xF1U, 0x72U, 0xF2U), FZGX_BE_BYTES(0xC5U, 0x4CU, 0xE9U, 0x9AU), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0x43U, 0x19U, 0x3BU, 0xA6U), FZGX_BE_BYTES(0x45U, 0x71U, 0xB4U, 0x00U), FZGX_BE_BYTES(0x45U, 0x63U, 0x73U, 0x85U), FZGX_BE_BYTES(0x44U, 0x15U, 0xF2U, 0x7FU), FZGX_BE_BYTES(0xC3U, 0x16U, 0x70U, 0xA4U), FZGX_BE_BYTES(0x44U, 0x67U, 0xC4U, 0xDDU), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0x45U, 0x2EU, 0x5AU, 0xE1U), FZGX_BE_BYTES(0x45U, 0x6CU, 0xEDU, 0x9AU), FZGX_BE_BYTES(0x44U, 0xB3U, 0xF0U, 0x52U), FZGX_BE_BYTES(0x44U, 0x93U, 0xC5U, 0x71U), FZGX_BE_BYTES(0xC3U, 0x65U, 0x02U, 0x8FU), FZGX_BE_BYTES(0xC3U, 0x4FU, 0xBAU, 0xE1U), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0x45U, 0x27U, 0xDEU, 0x8FU), FZGX_BE_BYTES(0x45U, 0x5FU, 0xCCU, 0x00U), FZGX_BE_BYTES(0xC5U, 0x1AU, 0x91U, 0x9AU), FZGX_BE_BYTES(0x44U, 0x58U, 0x16U, 0x14U), FZGX_BE_BYTES(0xC1U, 0xC2U, 0x39U, 0x58U), FZGX_BE_BYTES(0xC4U, 0x40U, 0xD0U, 0xA4U)}
};
/* dtk sees one 0x20-byte object here, retail reaches lbl_1_bss_6D601 as a byte at the section base + 1 (no object address in between):
 * separate objects. 6D602 and 6D604 are never accessed; they only fill the 0x20 bytes (an u8[0x1E] would be aligned to 4 and move the rest). */
extern u8 lbl_1_bss_6D600;
extern u8 lbl_1_bss_6D601;
extern u16 lbl_1_bss_6D602;
extern u32 lbl_1_bss_6D604[7];
CHECK_OFFSET(ScreenFadeState, prev, 0x60);
CHECK_OFFSET(ScreenFadeState, next, 0xC0);
CHECK_OFFSET(ScreenFadeState, preset, 0x120);
CHECK_OFFSET(ScreenFadeState, idle, 0x138);
CHECK_SIZE(ScreenFadeState, 0x150);
#ifdef __MWERKS__
extern ScreenFx lbl_1_bss_6D620[4];
extern ScreenFx lbl_1_bss_6D680[4];
extern ScreenFx lbl_1_bss_6D6E0[4];
extern ScreenFx lbl_1_bss_6D740;
extern ScreenFx lbl_1_bss_6D758;
#else
/* outside MWCC the five retail objects 6D620..6D758 are one block: fn_1_789E8 and fn_1_79948 walk them off one base */
ScreenFadeState screen_fade __attribute__((aligned(32)));
#define lbl_1_bss_6D620 (screen_fade.cur)
#define lbl_1_bss_6D680 (screen_fade.prev)
#define lbl_1_bss_6D6E0 (screen_fade.next)
#define lbl_1_bss_6D740 (screen_fade.preset)
#define lbl_1_bss_6D758 (screen_fade.idle)
#endif
extern uptr lbl_1_bss_6D770;
extern uptr lbl_1_bss_6D774;
extern void *lbl_1_bss_6D778;
extern f32 lbl_1_bss_6D77C[4];
extern f32 lbl_1_bss_6D78C[3];
extern s32 lbl_1_bss_6D798;
extern u32 lbl_1_bss_6D79C;
extern u32 lbl_1_bss_6D7A0;

#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/screen_effect.h"
extern void fn_1_79810(void);
extern void fn_1_79948(void);
extern void fn_1_791B0(void);
extern void fn_1_9A1E8(void);
void fn_1_789AC(void);
#ifndef GAME_MAIN_REL_CAR_TYPES_H
#define GAME_MAIN_REL_CAR_TYPES_H
typedef struct {
    u8 pad0[0x24];
    void *field_24;
} EventData;
typedef struct {
    u8 pad0[0x8];
    EventData *field_8;
    void *field_c;
} EventObject;
struct fn_1_7F954_lbl_801A6410 {
    u32 unk_0;
};
struct fn_1_7FA04_lbl_801A6410 {
    u32 unk_0;
};
typedef struct {
    u8 pad0[0x40];
    void *value;
} ResourceHolder;
typedef struct {
    u32 x;
    u32 y;
    u32 z;
} RawVec3; /* begin game/vec3.h (deltawave784/fzgx, CC0) */
#ifndef GAME_VEC3_H
#define GAME_VEC3_H
#endif  // GAME_VEC3_H
typedef struct {
    u8 _pad_000[0x7c];
    Vec3 field_07c;
    u8 _pad_088[0xc4];
    Vec3 field_14c;
} Fn184644Object;
typedef struct Fn195158Object Fn195158Object;
struct TargetObj {
    char pad[0x60];
    char field_0x60[0xc];
    f32 field_0x6c;
    char pad2[0xc];
    f32 field_0x7c;
};
typedef struct {
    u32 entries[41];
} FnTable;
typedef struct {
    u8 pad_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_c;
    s32 field_10;
    s32 field_14;
} Fn1_8F45C_Object;
typedef struct Fn195158Data Fn195158Data;
typedef struct {
    u8 pad0[0x12];
    u16 field_12;
    u8 pad14[0x12];
    u8 field_26;
    void *field_28;
    u8 pad2c[8];
    void *field_34;
    u8 pad38[0x14];
    u8 field_4c;
} Node;
typedef struct {
    u8 pad0[0x24];
    void *field_24;
    f32 field_28;
    f32 field_2c;
} OutData;
typedef struct {
    u8 pad0[0x1c];
    Node *field_1c;
    u8 pad20[0x128];
    u16 field_148;
    u8 pad14a[6];
    OutData *field_150;
    void *field_154;
} Owner;
typedef struct Fn1967A8Resource Fn1967A8Resource;
typedef struct Fn196968Object Fn196968Object;
typedef struct Fn1969E8Owner Fn1969E8Owner;
typedef struct Fn196BC0Object Fn196BC0Object;
typedef struct Fn196A68Object Fn196A68Object; /* game/vec3.h: inlined above */
typedef struct {
    u8 pad_0[0x400];
    u8 mtx[0x70];
    u8 mtx2[0x30];
} CamObj;
typedef struct {
    u8 pad_0[0x118];
    u32 unk_118;
    u32 unk_11C;
    u8 pad_120[0x20];
    s32 unk_140;
    f32 unk_144;
    f32 unk_148;
    f32 unk_14C;
    f32 unk_150;
} CarSound;
typedef struct {
    u32 flags;
    u8 pad_4[0x498];
    CarSound *sound;
} fn_1_85F90_Car;
extern void fn_1_41F58(Fn1967A8Resource *arg0, s32 arg1, void (*arg2)(void), void *arg3); /* retail takes (obj, idx, mask, mask2) (fn_1_8F198 passes all four); non-prototype until fn_1_8F45C passes its own four through */
#endif  // GAME_MAIN_REL_CAR_TYPES_H
typedef struct {
    s8 unk_0;
    f32 unk_4;
    f32 unk_8;
    u8 unk_C;
    u8 unk_D;
    u8 unk_E;
    s8 unk_F;
    s32 unk_10;
} ScreenFadeKey; /* A key plus the preset it is heading to, interpolated over 32 frames. */
typedef struct ScreenFadeChannel {
    ScreenFadeKey key;
    struct ScreenFadeChannel *src;
} ScreenFadeChannel; /* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
static inline int fade_more(u32 channel, s32 *arg);
void fn_1_789E8(void);
void fn_1_78EBC(void);
void fn_1_79100(void);
typedef struct {
    u32 unk_0;
    u32 unk_4;
} ScreenEffectEntry;
#define SCREEN_EFFECT_ENTRY_NAME(e) ((const u8 *)FZGX_MMU_ADDR((e).unk_4))
typedef struct {
    s32 count;
    u8 pad_4[0x4];
    ScreenEffectEntry *entries;
} ScreenEffectTable;
void fn_1_791B0(void);
typedef struct fn_1_7926C_Entry {
    f32 unk_0;
    f32 unk_4[3];
    f32 unk_10[3];
} fn_1_7926C_Entry;
const u8 fzgx_gap_fn_1_7926C_color[28] = {1};  /* stands for the strings / literals the other functions of the TU put here */
static const u32 fn_1_7926C_color[1] = {0xFFFFFFFF};
#define fn_1_7926C_tex_count() FZGX_BE16_LOAD((u8 *)lbl_1_bss_6D778 + 0x18)
#define fn_1_7926C_tex_base() ((u8 *)FZGX_MMU_ADDR(*(u32 *)((u8 *)lbl_1_bss_6D778 + 0x24)))
void fn_1_7926C(s32 arg0);
#undef fn_1_7926C_color
#undef fn_1_7926C_tex_count
#undef fn_1_7926C_tex_base
void fn_1_79654(void);
void fn_1_79810(void);
static inline void fx_reset(ScreenFx *e);
static inline void fx_lookup(ScreenFx *e, s32 key);
void fn_1_79948(void);
typedef struct {
    u32 type;
    BurnerFxName unk04;
    void *resource;
    f32 threshold;
} EffectNode;
typedef struct {
    u8 unk00[0x14];
    f32 scale;
} EffectData;
typedef struct {
    u8 unk00[0x8];
    f32 angle;
} EffectResult;
inline f32 fn_1_79C88_operand(f32 left, f32 right);
sptr fn_1_79C88(EffectManager *manager, u32 *out, s32 reverse, f32 value);
typedef BurnerFxFrame fn_1_79E54_EffectEntry;
void *fn_1_79E54(Sig_fn_1_7A67C_EffectTable *arg0, u32 *outId, f32 *outF, s32 advance, f32 scale);
typedef BurnerFxFrame fn_1_7A240_EffectEntry;
#if !FZGX_RETAIL_LAYOUT
Sig_fn_1_7A67C_EffectTable *fn_1_7A240_data_table(const Sig_fn_1_7A67C_EffectTable *src, Sig_fn_1_7A67C_EffectTable *dst, BurnerFxFrame *frames);
#endif
void *fn_1_7A240(Sig_fn_1_7A67C_EffectTable *arg0, u32 *outId, f32 *outF, Sig_fn_1_7A67C_EffectTable *arg3, f32 scale);
sptr fn_1_7A648(EffectManager *manager);
typedef BurnerFxFrame fn_1_7A67C_EffectEntry;
void *fn_1_7A67C(EffectTable *table);
typedef struct fn_1_7A6B4_Curve {
    u32 count;
    void *keys;
} fn_1_7A6B4_Curve;
typedef struct fn_1_7A6B4_Anim {
    fn_1_7A6B4_Curve rot[3];
    fn_1_7A6B4_Curve pos[3];
} fn_1_7A6B4_Anim;
void fn_1_7A6B4(void);
typedef struct {
    u8 pad_0[0x2c];
    u8 reset_data[0x60];
    u8 load_data[0x14];
} fn_1_7A9B8_ScreenEffectEntry;
void fn_1_7A9B8(void);
typedef struct fn_1_7AA50_Curve {
    u32 count;
    fn_1_7AA50_Key *keys;
} fn_1_7AA50_Curve;
void fn_1_7AA50(f32 time);
#ifdef __MWERKS__
#define fn_1_7B2E8_CENTER(m) ((m)->unk_8)
#else
static f32 fn_1_7B2E8_center_copy[3];
inline f32 *fn_1_7B2E8_center(fn_1_7B2E8_Model *m);
#define fn_1_7B2E8_CENTER(m) fn_1_7B2E8_center(m)
#endif
#define fn_1_7B2E8_list ((fn_1_7B2E8_List *)lbl_1_bss_6D774)
void fn_1_7B2E8_bounds(void);
#include "dolphin/types.h"
#include "types.h"
#include "rel/main_rel/globals.h"
#include "game/vec3.h"
#include "rel/main_rel/coli_course.h"
#ifndef REL_MAIN_REL_SCREEN_EFFECT_H
#define REL_MAIN_REL_SCREEN_EFFECT_H
typedef struct {
    u8 pad_0[0xA0];
    u32 unk_A0;  // 1 loads, 0 stores
    u8 pad_A4[0x10];
    u32 unk_B4;  // 1 loads, 0 stores
    u8 pad_B8[0x24];
    u32 unk_DC;  // 9 loads, 1 stores
    u32 unk_E0;  // 3 loads, 1 stores
    u8 pad_E4[0x20];
    u32 unk_104;  // 1 loads, 1 stores
    u8 unk_108;  // 1 loads, 1 stores
    u8 pad_109[0x757];
} Obj_1_bss_6C8EC;
extern Obj_1_bss_6C8EC lbl_1_bss_6C8EC;
typedef struct {
    u8 pad_0[0x4];
    u32 unk_4;  // 1 loads, 0 stores
    u8 pad_8[0x50];
} Obj_1_data_1D960;
extern Obj_1_data_1D960 lbl_1_data_1D960;
typedef struct {
    u8 unk_0;  // 1 loads, 0 stores
    u8 unk_1;  // 2 loads, 1 stores
    u8 pad_2[0x1E];
} Obj_1_bss_6D600; /* Non-owning section view; the original member objects keep their definitions. */
extern u8 lbl_1_data_1DAC0[0x44];
#ifndef FZGX_TYPEDEF_Obj_1_bss_3BE4_Target
#define FZGX_TYPEDEF_Obj_1_bss_3BE4_Target
typedef struct {
    u32 unk_0;  // 3 loads, 3 stores
    u8 pad_4[0x4];
    f32 unk_8;  // 1 loads, 4 stores
    f32 unk_C;  // 1 loads, 4 stores
    f32 unk_10;  // 1 loads, 4 stores
    f32 unk_14;  // 0 loads, 4 stores
    f32 unk_18;  // 0 loads, 4 stores
    f32 unk_1C;  // 0 loads, 4 stores
    s16 unk_20;  // 2 loads, 4 stores
    s16 unk_22;  // 2 loads, 4 stores
    s16 unk_24;  // 2 loads, 4 stores
    s16 unk_26;  // 1 loads, 4 stores
    s16 unk_28;  // 1 loads, 4 stores
    s16 unk_2A;  // 1 loads, 4 stores
    u8 pad_2C[0x6C];
    f32 unk_98;  // 0 loads, 3 stores
    u32 unk_9C;  // 3 loads, 3 stores
} Obj_1_bss_3BE4_Target;
#endif
extern Obj_1_bss_3BE4_Target *lbl_1_bss_3BE4;
typedef struct {
    u16 unk_0;  // 1 loads, 1 stores
    u16 unk_2;  // 1 loads, 1 stores
    u16 unk_4;  // 1 loads, 1 stores
    u8 pad_6[0x2];
    u32 unk_8;  // 3 loads, 1 stores
    u32 unk_C;  // 3 loads, 1 stores
    u32 unk_10;  // 2 loads, 1 stores
    u16 unk_14;  // 4 loads, 3 stores
    u16 unk_16;  // 5 loads, 4 stores
} Obj_1_bss_6D7A8;
extern Obj_1_bss_6D7A8 lbl_1_bss_6D7A8;
typedef struct {
    u8 pad_0[0x5];
    u8 unk_5;  // 3 loads, 0 stores
    u8 pad_6[0x102];
} Obj_1_data_1D9B8;
extern Obj_1_data_1D9B8 lbl_1_data_1D9B8;
typedef struct {
    u8 unk_0;  // 2 loads, 3 stores
    u8 pad_1[0x5B];
} Obj_1_bss_6D14C;
extern Obj_1_bss_6D14C lbl_1_bss_6D14C;
extern f32 lbl_1_data_4;
extern u32 lbl_1_bss_6C8D8;
extern u32 lbl_1_bss_6C8E4;
extern u32 lbl_1_bss_6C8E8;
extern u8 lbl_1_data_1E558[0x34];
extern u8 lbl_1_data_1DB9C[0x24];
extern u8 jumptable_1_data_1DBC0[0x94];
typedef struct {
    f32 unk_0;  // 1 loads, 0 stores
    u8 pad_4[0x504];
} Obj_1_data_1DFB0;
extern Obj_1_data_1DFB0 lbl_1_data_1DFB0;
typedef struct {
    u32 unk_0;  // 1 loads, 0 stores
    u32 unk_4;  // 1 loads, 0 stores
    u32 unk_8;  // 1 loads, 0 stores
    u32 unk_C;  // 1 loads, 0 stores
    u32 unk_10;  // 1 loads, 0 stores
    u32 unk_14;  // 1 loads, 0 stores
    u32 unk_18;  // 1 loads, 0 stores
    u32 unk_1C;  // 1 loads, 0 stores
    u32 unk_20;  // 1 loads, 0 stores
    u32 unk_24;  // 1 loads, 0 stores
    u32 unk_28;  // 1 loads, 0 stores
    u32 unk_2C;  // 1 loads, 0 stores
    u32 unk_30;  // 1 loads, 0 stores
} Obj_1_data_1E5C0;
extern Obj_1_data_1E5C0 lbl_1_data_1E5C0;
extern u8 lbl_1_data_1E4B8[0xA0];
extern u8 jumptable_1_data_1DB04[0x98];
extern u8 lbl_1_data_1DC80[0x48];
extern u8 jumptable_1_data_1DCC8[0x28];
#endif  // REL_MAIN_REL_SCREEN_EFFECT_H
#ifndef SCREEN_EFFECT_B_C_PROLOGUE
typedef struct {
    sptr a;
    uptr b;
    uptr c;
    uptr d;
} LoadArgs;
typedef char LoadArgs_has_no_padding[(sizeof(LoadArgs) == 4 * sizeof(uptr)) ? 1 : -1];
#endif
typedef struct {
    u32 unk_0;
    u32 busy;
    s16 course;
    u8 pad_A[2];
} CourseState;
#ifndef SCREEN_EFFECT_B_C_PROLOGUE
typedef struct {
    s32 count;
    u32 pad4;
    struct MapEntry *entries;
} MapList;
typedef struct MapEntry {
    s32 data;
    u32 name;
} MapEntry;
#endif
extern uptr lbl_1_bss_38460[7];
extern u8 lbl_1_bss_384B4;
extern void fn_1_9A864(void);
extern u8 fn_1_7B074(void);
#ifndef SCREEN_EFFECT_B_C_PROLOGUE
extern void fn_8006FDEC(void);
#endif
extern void fn_80071718(void *);
extern void fn_800711A8(void *);
extern void fn_1_14CB4(void);
extern void fn_1_FA84(void);
extern int sprintf(char *, const char *, ...);
extern void *fn_1_D3A4C(void *);
#ifndef SCREEN_EFFECT_B_C_PROLOGUE
extern MapList *fn_1_D3768(void *, void *);
#endif
extern u32 fn_80077D40(void *textures);
extern u32 fn_80077BD4(void *maps);
#ifndef SCREEN_EFFECT_B_C_PROLOGUE
extern void fn_1_13B98(u32, u32);
#endif
extern void fn_1_F6A8(void);
#ifndef SCREEN_EFFECT_B_C_PROLOGUE
extern void fn_1_9AABC(u32);
#endif
extern void fn_1_1384C(void *);
extern void fn_80008BEC(void *, int, u32);
extern void lbl_8006D758(void);
extern void lbl_8006DB74(void *);
extern void lbl_8006E0C8(void *);
extern void fn_1_79948(void);
extern void fn_1_9A1E8(void);
#define fn_1_7ACDC_loaded() lbl_1_bss_6D601
#define fn_1_7ACDC_textures() (*(void **)&lbl_1_bss_6D770)
#define fn_1_7ACDC_maps() (*(MapList **)&lbl_1_bss_6D774)
#define fn_1_7ACDC_map() (*(void **)&lbl_1_bss_6D778)
#define fn_1_7ACDC_name(n) ((const u8 *)FZGX_MMU_ADDR(n))
#define fn_1_7ACDC_set_map(v) (fn_1_7ACDC_map() = (void *)FZGX_MMU_ADDR(v))
#define fn_1_7ACDC_texture_size() lbl_1_bss_6D798
#define fn_1_7ACDC_map_size() lbl_1_bss_6D79C
inline void fn_1_7ACDC_find_map(MapList *maps);
void fn_1_7ACDC(u32 course);
s16 fn_1_7B054(void);
uptr fn_1_7B064(void);
u8 fn_1_7B074(void);
void fn_1_7B084(int object, int value);
void fn_1_7B184(s32 arg);
void fn_1_7B218(s32 enabled);
typedef struct {
    f32 unk_0;
    u32 unk_4;
    s16 unk_8;
} fn_1_7B2E8_State;
void fn_1_7B2E8(u32 course);
u8 fzgx_gap_lbl_1_data_1E544[140] = {1};  /* stands for the strings / literals the other functions of the TU put here */
char lbl_1_data_1E544[] = "FC";
char lbl_1_data_1E548[] = "ROAD_MDL_NOCOLI";
void fn_1_7B4C0(void);
typedef struct fn_1_7B558_List {
    u32 count;
    u32 pad_4;
    struct {
        u32 model; /* 32-bit handle, see FZGX_MMU_ADDR */
        u32 name;  /* 32-bit handle */
    } *entries;
} fn_1_7B558_List; /* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
typedef struct fn_1_7B558_Camera {
    u8 pad_0[0xD4];
    fn_1_7B558_Vec3 dir;
} fn_1_7B558_Camera;
extern struct { fn_1_7B558_Camera *cam; } lbl_801A66CC;
void fn_1_7B558_models(sptr arg1);
void fn_1_7B558(s32 arg0, sptr arg1, u32 x, u32 y, u32 w, u32 h, f32 scale);
/* .bss objects in retail address order */
#pragma section RX ".fzgxpool"
u8 lbl_1_bss_6D600;
u8 lbl_1_bss_6D601;
u16 lbl_1_bss_6D602;
u32 lbl_1_bss_6D604[7];
#ifdef __MWERKS__ /* host: screen_fade (above) is the storage of these five */
ScreenFx lbl_1_bss_6D620[4];
ScreenFx lbl_1_bss_6D680[4];
ScreenFx lbl_1_bss_6D6E0[4];
ScreenFx lbl_1_bss_6D740;
ScreenFx lbl_1_bss_6D758;
#endif
uptr lbl_1_bss_6D770;
uptr lbl_1_bss_6D774;
void *lbl_1_bss_6D778;
f32 lbl_1_bss_6D77C[4];
f32 lbl_1_bss_6D78C[3];
s32 lbl_1_bss_6D798;
u32 lbl_1_bss_6D79C;
u32 lbl_1_bss_6D7A0;
__declspec(section ".fzgxpool") static void fzgx_bss_layout_0(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&lbl_1_bss_6D600;
    s = *(u8 *)&lbl_1_bss_6D601;
    s = *(u8 *)&lbl_1_bss_6D602;
    s = *(u8 *)&lbl_1_bss_6D604;
    s = *(u8 *)&lbl_1_bss_6D620;
    s = *(u8 *)&lbl_1_bss_6D680;
    s = *(u8 *)&lbl_1_bss_6D6E0;
    s = *(u8 *)&lbl_1_bss_6D740;
    s = *(u8 *)&lbl_1_bss_6D758;
    s = *(u8 *)&lbl_1_bss_6D770;
    s = *(u8 *)&lbl_1_bss_6D774;
    s = *(u8 *)&lbl_1_bss_6D778;
    s = *(u8 *)&lbl_1_bss_6D77C;
    s = *(u8 *)&lbl_1_bss_6D78C;
    s = *(u8 *)&lbl_1_bss_6D798;
    s = *(u8 *)&lbl_1_bss_6D79C;
    s = *(u8 *)&lbl_1_bss_6D7A0;
}

extern void fzgx_pool_sink(const void *, f32);
extern void fzgx_pool_sink_d(const void *, f64);
/* fzgx:begin fn_1_789E8 */
#ifndef GAME_MAIN_REL_CAR_TYPES_H
#define GAME_MAIN_REL_CAR_TYPES_H
#ifndef GAME_VEC3_H
#define GAME_VEC3_H
#endif  // GAME_VEC3_H
#endif  // GAME_MAIN_REL_CAR_TYPES_H
#pragma push
static inline int fade_more(u32 channel, s32 *arg) {
    u32 count = fn_1_58C4();
    *arg = channel;
    return channel < count;
}
#pragma pop
void fn_1_789E8(void) {
    ScreenFadeChannel *cur;
    ScreenFadeChannel *prev;
    ScreenFadeChannel *next;
    u32 i;
    s32 idx;
    ScreenFadeChannel *src;
    f32 t;
    f32 s;
    Vec3f pos;

    if (lbl_1_data_1DFA4.unk_8 != -1) {
        lbl_1_data_1DFA4.unk_0 = (s32)lbl_1_data_1DFA4.unk_4;
        fn_1_7A6B4();
        fn_1_7A9B8();
        if (lbl_1_bss_3BE0 != NULL) {
            if (lbl_1_bss_3BE0->unk_80 != 0) {
                fn_1_7AA50(lbl_1_data_1DFA4.unk_0);
            }
            cur = (ScreenFadeChannel *)lbl_1_bss_6D620;
            prev = (ScreenFadeChannel *)lbl_1_bss_6D680;
            next = (ScreenFadeChannel *)lbl_1_bss_6D6E0;
            for (i = 0; fade_more(i, &idx); cur++, prev++, next++, i++) {
                idx = fn_1_6B48(idx);
                if (idx >= 0) {
                    if (fn_1_6F84() != 0) {
                        fn_1_681C((u8)i, (u32 *)&pos);
                    } else {
                        fn_1_862D4(idx, (Vec3 *)((Triple *)&pos));
                    }
                    if (fn_1_1FB80( (void *)(Vec3f *)(&pos), 0x4000) & 0x4000) {
                        src = (ScreenFadeChannel *)&lbl_1_bss_6D740;
                    } else {
                        src = (ScreenFadeChannel *)&lbl_1_bss_6D758;
                    }
                } else {
                    src = (ScreenFadeChannel *)&lbl_1_bss_6D758;
                }
                if (src != cur->src) {
                    prev->key = cur->key;
                    prev->src = cur->src;
                    *cur = *src;
                    *next = *src;
                    if (prev->key.unk_F == 0) {
                        prev->key.unk_0 = next->key.unk_0;
                        prev->key.unk_4 = next->key.unk_8;
                        prev->key.unk_8 = next->key.unk_8 + (next->key.unk_8 - next->key.unk_4);
                        prev->key.unk_C = next->key.unk_C;
                        prev->key.unk_D = next->key.unk_D;
                        prev->key.unk_E = next->key.unk_E;
                    }
                    if (next->key.unk_F == 0) {
                        next->key.unk_0 = prev->key.unk_0;
                        cur->key.unk_F = prev->key.unk_F;
                        next->key.unk_4 = prev->key.unk_8;
                        next->key.unk_8 = prev->key.unk_8 + (prev->key.unk_8 - prev->key.unk_4);
                        next->key.unk_C = prev->key.unk_C;
                        next->key.unk_D = prev->key.unk_D;
                        next->key.unk_E = prev->key.unk_E;
                    }
                    cur->src = src;
                    cur->key.unk_10 = (next->key.unk_0 == prev->key.unk_0) ? 0 : 32;
                }
                if (next->key.unk_F != 0) {
                    *next = *src;
                }
                src = cur->src;
                if (cur->key.unk_10 < 32) {
                    cur->key.unk_10++;
                } else {
                    cur->key.unk_F = src->key.unk_F;
                }
                t = cur->key.unk_10 / 32.0f;
                s = 1.0f - t;
                if (prev->key.unk_4 != next->key.unk_4) {
                    cur->key.unk_4 = (s * prev->key.unk_4) + (t * next->key.unk_4);
                } else {
                    cur->key.unk_4 = next->key.unk_4;
                }
                if (prev->key.unk_8 != next->key.unk_8) {
                    cur->key.unk_8 = (s * prev->key.unk_8) + (t * next->key.unk_8);
                } else {
                    cur->key.unk_8 = next->key.unk_8;
                }
                if (prev->key.unk_C != next->key.unk_C) {
                    cur->key.unk_C = (s * prev->key.unk_C) + (t * next->key.unk_C);
                } else {
                    cur->key.unk_C = next->key.unk_C;
                }
                if (prev->key.unk_D != next->key.unk_D) {
                    cur->key.unk_D = (s * prev->key.unk_D) + (t * next->key.unk_D);
                } else {
                    cur->key.unk_D = next->key.unk_D;
                }
                if (prev->key.unk_E != next->key.unk_E) {
                    cur->key.unk_E = (s * prev->key.unk_E) + (t * next->key.unk_E);
                } else {
                    cur->key.unk_E = next->key.unk_E;
                }
            }
        }
        lbl_1_data_1DFA4.unk_4++;
    }
}
/* fzgx:end fn_1_789E8 */

/* fzgx:begin fn_1_79948 */
/* fzgx-primer begin: literals of the functions above this run, in retail order (lot 45) */
#pragma section RX ".fzgxpool"
__declspec(section ".fzgxpool") static void fzgx_pool_prime_fn_1_79948_0(void) {
    fzgx_pool_sink(0, 0.0f);
    fzgx_pool_sink(0, 640.0f);
    fzgx_pool_sink(0, 480.0f);
    fzgx_pool_sink(0, 320.0f);
    fzgx_pool_sink(0, 240.0f);
    fzgx_pool_sink(0, 0.0299999993f);
    fzgx_pool_sink(0, 0.75f);
    fzgx_pool_sink(0, 0.0199999996f);
    fzgx_pool_sink(0, 1.5f);
    fzgx_pool_sink(0, 360.0f);
    fzgx_pool_sink(0, 128.0f);
    fzgx_pool_sink(0, 0.5f);
    fzgx_pool_sink(0, 8.0f);
    fzgx_pool_sink(0, 408.0f);
}
#pragma section RX ".text"
/* fzgx-primer end */
static inline void fx_reset(ScreenFx *e) {
    e->active = 0;
    e->type = 5;
    e->unk_4 = 0.0f;
    e->unk_8 = 100.0f;
    e->unk_C = 0;
    e->unk_D = 0;
    e->unk_E = 0;
}
static inline void fx_lookup(ScreenFx *e, s32 key) {
    const ScreenFxEntry *ent;

    fx_reset(e);
    for (ent = lbl_1_rodata_3278; ent->key != -1; ent++) {
        if (ent->key == lbl_1_data_2A7E0.unk_0) {
            e->active = 1;
            e->type = ent->type;
            e->unk_4 = ent->unk_4;
            e->unk_8 = ent->unk_8;
            e->unk_C = ent->unk_C;
            e->unk_D = ent->unk_D;
            e->unk_E = ent->unk_E;
        }
    }
}
void fn_1_79948(void) {
    ScreenFx *e;
    const ScreenFxEntry *ent;
    s32 i;

    if (lbl_1_bss_3BE0 != NULL && lbl_1_bss_3BE0->unk_80 != 0) {
        lbl_1_bss_6D758.active = 1;
        lbl_1_bss_6D758.type = lbl_1_bss_3BE0->unk_84 != 0 ? *(s8 *)lbl_1_bss_3BE0->unk_84 : 4;
        fn_1_7AA50(0.0f);
    } else {
        fx_reset(&lbl_1_bss_6D758);
    }

    e = &lbl_1_bss_6D740;
    fx_reset(e);
    for (ent = lbl_1_rodata_3278; ent->key != -1; ent++) {
        if (ent->key == lbl_1_data_2A7E0.unk_0) {
            e->active = 1;
            lbl_1_bss_6D740.type = ent->type;
            e->unk_4 = ent->unk_4;
            e->unk_8 = ent->unk_8;
            e->unk_C = ent->unk_C;
            e->unk_D = ent->unk_D;
            e->unk_E = ent->unk_E;
        }
    }

    for (i = 0; i < 4; i++) {
        lbl_1_bss_6D620[i] = lbl_1_bss_6D758;
        lbl_1_bss_6D620[i].unk_14 = &lbl_1_bss_6D758;
        lbl_1_bss_6D620[i].unk_10 = 0x20;
        lbl_1_bss_6D680[i] = lbl_1_bss_6D620[i];
        lbl_1_bss_6D6E0[i] = lbl_1_bss_6D620[i];
    }
    fn_1_7E8F4();
}
/* fzgx:end fn_1_79948 */

/* fzgx:begin fn_1_7B054 */
s16 fn_1_7B054(void) {
    return lbl_1_data_1DFA4.unk_8;
}
/* fzgx:end fn_1_7B054 */

/* fzgx:begin fn_1_7B064 */
uptr fn_1_7B064(void) {
    return lbl_1_bss_6D774;
}
/* fzgx:end fn_1_7B064 */

/* fzgx:begin fn_1_7B074 */
u8 fn_1_7B074(void) {
    return lbl_1_bss_6D600;
}
/* fzgx:end fn_1_7B074 */

/* fzgx:begin fn_1_7B4C0 */
void fn_1_7B4C0(void) {
    if (lbl_1_bss_6D770 != 0 || lbl_1_bss_6D774 != 0) {
        fn_8006FDEC();
    }

    if (lbl_1_bss_6D770 != 0) {
        fn_80071718((void *)lbl_1_bss_6D770);
        lbl_1_bss_6D770 = 0;
    }

    if (lbl_1_bss_6D774 != 0) {
        fn_800711A8((void *)lbl_1_bss_6D774);
        lbl_1_bss_6D774 = 0;
    }

    lbl_1_data_1DFA4.unk_8 = -1;
}
/* fzgx:end fn_1_7B4C0 */
