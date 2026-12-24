#include "types.h"
#include "version.h"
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
char lbl_1_data_1DCF0[4] = "NON";
/* .data 0x1dcf4 size 0xc */
char lbl_1_data_1DCF4[12] = "MASTER RECV";
/* .data 0x1dd00 size 0xc */
char lbl_1_data_1DD00[12] = "MASTER SEND";
/* .data 0x1dd0c size 0xb */
char lbl_1_data_1DD0C[11] = "SLAVE SEND";
/* .data 0x1dd18 size 0xb */
char lbl_1_data_1DD18[11] = "SLAVE RECV";
/* .data 0x1dd24 size 0x5 */
char lbl_1_data_1DD24[5] = "INIT";
/* .data 0x1dd2c size 0x5 */
char lbl_1_data_1DD2C[5] = "TEST";
/* .data 0x1dd34 size 0x8 */
char lbl_1_data_1DD34[8] = "TESTEND";
/* .data 0x1dd3c size 0x6 */
char lbl_1_data_1DD3C[6] = "SETUP";
/* .data 0x1dd44 size 0xb */
char lbl_1_data_1DD44[11] = "SETUP_DONE";
/* .data 0x1dd50 size 0xe */
char lbl_1_data_1DD50[14] = "SETUP_COUNTER";
/* .data 0x1dd60 size 0xf */
char lbl_1_data_1DD60[15] = "SETUP_CNT_DONE";
/* .data 0x1dd70 size 0x7 */
char lbl_1_data_1DD70[7] = "UNLINK";
/* .data 0x1dd78 size 0x5 */
char lbl_1_data_1DD78[5] = "COIN";
/* .data 0x1dd80 size 0xb */
char lbl_1_data_1DD80[11] = "ENTRY_WAIT";
/* .data 0x1dd8c size 0xb */
char lbl_1_data_1DD8C[11] = "CHALLENGER";
/* .data 0x1dd98 size 0xe */
char lbl_1_data_1DD98[14] = "CHALLENGER_OK";
/* .data 0x1dda8 size 0x6 */
char lbl_1_data_1DDA8[6] = "ENTRY";
/* .data 0x1ddb0 size 0x9 */
char lbl_1_data_1DDB0[9] = "ENTRY_OK";
/* .data 0x1ddbc size 0xc */
char lbl_1_data_1DDBC[12] = "SINGLECHECK";
/* .data 0x1ddc8 size 0xf */
char lbl_1_data_1DDC8[15] = "SINGLECHECK_OK";
/* .data 0x1ddd8 size 0x7 */
char lbl_1_data_1DDD8[7] = "COURSE";
/* .data 0x1dde0 size 0xa */
char lbl_1_data_1DDE0[10] = "COURSE_OK";
/* .data 0x1ddec size 0xc */
char lbl_1_data_1DDEC[12] = "COURSE_DATA";
/* .data 0x1ddf8 size 0xf */
char lbl_1_data_1DDF8[15] = "COURSE_DATA_OK";
/* .data 0x1de08 size 0x8 */
char lbl_1_data_1DE08[8] = "MACHINE";
/* .data 0x1de10 size 0xb */
char lbl_1_data_1DE10[11] = "MACHINE_OK";
/* .data 0x1de1c size 0x7 */
char lbl_1_data_1DE1C[7] = "CONFIG";
/* .data 0x1de24 size 0xa */
char lbl_1_data_1DE24[10] = "CONFIG_OK";
/* .data 0x1de30 size 0xe */
char lbl_1_data_1DE30[14] = "COUNTERADJUST";
/* .data 0x1de40 size 0x9 */
char lbl_1_data_1DE40[9] = "LINKWAIT";
/* .data 0x1de4c size 0xb */
char lbl_1_data_1DE4C[11] = "LINKWAITOK";
/* .data 0x1de58 size 0x8 */
char lbl_1_data_1DE58[8] = "LINKSEL";
/* .data 0x1de60 size 0x12 */
char lbl_1_data_1DE60[18] = "LINKDELIVERYSTART";
/* .data 0x1de74 size 0xd */
char lbl_1_data_1DE74[13] = "LINKDELIVERY";
/* .data 0x1de84 size 0xf */
char lbl_1_data_1DE84[15] = "LINKDELIVERYOK";
/* .data 0x1de94 size 0xa */
char lbl_1_data_1DE94[10] = "LINKSELOK";
/* .data 0x1dea0 size 0xb */
char lbl_1_data_1DEA0[11] = "COURSEVIEW";
/* .data 0x1deac size 0xe */
char lbl_1_data_1DEAC[14] = "COURSEVIEW_OK";
/* .data 0x1debc size 0x8 */
char lbl_1_data_1DEBC[8] = "LINKREQ";
/* .data 0x1dec4 size 0xc */
char lbl_1_data_1DEC4[12] = "LINKSTANDBY";
/* .data 0x1ded0 size 0x7 */
char lbl_1_data_1DED0[7] = "LINKOK";
/* .data 0x1ded8 size 0x5 */
char lbl_1_data_1DED8[5] = "LINK";
/* .data 0x1dee0 size 0x6 */
char lbl_1_data_1DEE0[6] = "PAUSE";
/* .data 0x1dee8 size 0x6 */
char lbl_1_data_1DEE8[6] = "ERROR";
/* .data 0x1def0 size 0xb4 */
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
};
/* .data 0x1dfa4 size 0xc */
Obj_1_data_1DFA4 lbl_1_data_1DFA4 = {
    0.0f,
    0x00000000U,
    -1,
    {0x00U, 0x00U}
};
/* .data 0x1dfb0 size 0x508 */
Obj_1_data_1DFB0 lbl_1_data_1DFB0 = {
    30.0f,
    {FZGX_BE_BYTES(0xC4U, 0xAEU, 0xB0U, 0x00U), FZGX_BE_BYTES(0x45U, 0x3FU, 0x9CU, 0xCDU), FZGX_BE_BYTES(0x45U, 0x26U, 0x47U, 0xD7U), FZGX_BE_BYTES(0xBEU, 0x2DU, 0x0EU, 0x56U), FZGX_BE_BYTES(0x42U, 0x03U, 0xA1U, 0xCBU), FZGX_BE_BYTES(0x44U, 0x56U, 0x2BU, 0x12U), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0xC4U, 0xB5U, 0xA3U, 0x33U), FZGX_BE_BYTES(0x45U, 0x3FU, 0x9CU, 0xCDU), FZGX_BE_BYTES(0x45U, 0x23U, 0x96U, 0x3DU), FZGX_BE_BYTES(0xC2U, 0x5FU, 0x37U, 0x4CU), FZGX_BE_BYTES(0x42U, 0x03U, 0xA1U, 0xCBU), FZGX_BE_BYTES(0x44U, 0x4BU, 0x64U, 0xCDU), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0xC4U, 0xAEU, 0xB0U, 0x00U), FZGX_BE_BYTES(0x45U, 0x3FU, 0x9CU, 0xCDU), FZGX_BE_BYTES(0x45U, 0x26U, 0x47U, 0xD7U), FZGX_BE_BYTES(0xBEU, 0x2DU, 0x0EU, 0x56U), FZGX_BE_BYTES(0x42U, 0x03U, 0xA1U, 0xCBU), FZGX_BE_BYTES(0x44U, 0x56U, 0x2BU, 0x12U), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0xC4U, 0xE7U, 0x49U, 0x9AU), FZGX_BE_BYTES(0x45U, 0x26U, 0x55U, 0x9AU), FZGX_BE_BYTES(0x45U, 0x4EU, 0xD9U, 0x71U), FZGX_BE_BYTES(0x42U, 0xC9U, 0x6BU, 0x02U), FZGX_BE_BYTES(0xC3U, 0xD3U, 0xE6U, 0x66U), FZGX_BE_BYTES(0x43U, 0xADU, 0x55U, 0x81U), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0xC4U, 0xAEU, 0xB0U, 0x00U), FZGX_BE_BYTES(0x45U, 0x3FU, 0x9CU, 0xCDU), FZGX_BE_BYTES(0x45U, 0x26U, 0x47U, 0xD7U), FZGX_BE_BYTES(0xBEU, 0x2DU, 0x0EU, 0x56U), FZGX_BE_BYTES(0x42U, 0x03U, 0xA1U, 0xCBU), FZGX_BE_BYTES(0x44U, 0x56U, 0x2BU, 0x12U), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0x45U, 0x1BU, 0xF2U, 0x8FU), FZGX_BE_BYTES(0x45U, 0x48U, 0x12U, 0x3DU), FZGX_BE_BYTES(0x45U, 0x16U, 0xFAU, 0xE1U), FZGX_BE_BYTES(0xC3U, 0x45U, 0x70U, 0xA4U), FZGX_BE_BYTES(0x43U, 0x3CU, 0xAFU, 0xDFU), FZGX_BE_BYTES(0x42U, 0x76U, 0xA8U, 0xF6U), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0xC4U, 0xAEU, 0xB0U, 0x00U), FZGX_BE_BYTES(0x45U, 0x3FU, 0x9CU, 0xCDU), FZGX_BE_BYTES(0x45U, 0x26U, 0x47U, 0xD7U), FZGX_BE_BYTES(0xBEU, 0x2DU, 0x0EU, 0x56U), FZGX_BE_BYTES(0x42U, 0x03U, 0xA1U, 0xCBU), FZGX_BE_BYTES(0x44U, 0x56U, 0x2BU, 0x12U), FZGX_BE_BYTES(0x42U, 0x24U, 0x00U, 0x00U), FZGX_BE_BYTES(0xC4U, 0x6CU, 0x6AU, 0xE1U), FZGX_BE_BYTES(0x45U, 0xAAU, 0x83U, 0x5CU), FZGX_BE_BYTES(0x45U, 0x32U, 0x15U, 0x9AU), FZGX_BE_BYTES(0x44U, 0x1EU, 0x65U, 0xF4U), FZGX_BE_BYTES(0xC3U, 0x08U, 0x3AU, 0xE1U), FZGX_BE_BYTES(0x44U, 0x39U, 0xAEU, 0x25U), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0xC4U, 0xDFU, 0xC0U, 0x00U), FZGX_BE_BYTES(0x44U, 0xFCU, 0xBBU, 0x85U), FZGX_BE_BYTES(0xC5U, 0x25U, 0xFCU, 0xCDU), FZGX_BE_BYTES(0x44U, 0x10U, 0xC5U, 0xD3U), FZGX_BE_BYTES(0xC1U, 0xC5U, 0x26U, 0xE9U), FZGX_BE_BYTES(0xC3U, 0xEBU, 0xACU, 0xCDU), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0x44U, 0x84U, 0x67U, 0x5CU), FZGX_BE_BYTES(0x46U, 0x0FU, 0xD2U, 0x85U), FZGX_BE_BYTES(0x44U, 0x80U, 0x94U, 0xCDU), FZGX_BE_BYTES(0x44U, 0x4FU, 0xA3U, 0xC7U), FZGX_BE_BYTES(0x41U, 0xBBU, 0x62U, 0x4EU), FZGX_BE_BYTES(0x44U, 0x5AU, 0xBDU, 0xB2U), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0x44U, 0x09U, 0xDDU, 0x71U), FZGX_BE_BYTES(0x45U, 0x83U, 0x6DU, 0x85U), FZGX_BE_BYTES(0x45U, 0x2FU, 0xAFU, 0x0AU), FZGX_BE_BYTES(0x44U, 0x7CU, 0xAEU, 0xB8U), FZGX_BE_BYTES(0xC3U, 0x41U, 0x3AU, 0xE1U), FZGX_BE_BYTES(0x43U, 0x74U, 0xB4U, 0x7BU), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0xC4U, 0x78U, 0x6BU, 0x85U), FZGX_BE_BYTES(0x45U, 0x4AU, 0xEDU, 0x48U), FZGX_BE_BYTES(0x44U, 0xF9U, 0x78U, 0xF6U), FZGX_BE_BYTES(0x43U, 0xAEU, 0x25U, 0xC3U), FZGX_BE_BYTES(0xC2U, 0xF9U, 0xA3U, 0xD7U), FZGX_BE_BYTES(0x43U, 0xFCU, 0xC3U, 0x75U), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0xC4U, 0xAEU, 0xB0U, 0x00U), FZGX_BE_BYTES(0x45U, 0x3FU, 0x9CU, 0xCDU), FZGX_BE_BYTES(0x45U, 0x26U, 0x47U, 0xD7U), FZGX_BE_BYTES(0xBEU, 0x2DU, 0x0EU, 0x56U), FZGX_BE_BYTES(0x42U, 0x03U, 0xA1U, 0xCBU), FZGX_BE_BYTES(0x44U, 0x56U, 0x2BU, 0x12U), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0x41U, 0xCDU, 0xCCU, 0xCDU), FZGX_BE_BYTES(0x45U, 0x7CU, 0x0CU, 0x00U), FZGX_BE_BYTES(0x45U, 0xB0U, 0xECU, 0x7BU), FZGX_BE_BYTES(0x44U, 0x78U, 0xF7U, 0x4CU), FZGX_BE_BYTES(0xC3U, 0x55U, 0x26U, 0x66U), FZGX_BE_BYTES(0x44U, 0x63U, 0xADU, 0x3FU), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0x44U, 0x77U, 0x2CU, 0x9CU), FZGX_BE_BYTES(0x45U, 0x63U, 0xBFU, 0xAEU), FZGX_BE_BYTES(0x44U, 0xE4U, 0x96U, 0x66U), FZGX_BE_BYTES(0x44U, 0x14U, 0x9FU, 0x7DU), FZGX_BE_BYTES(0x42U, 0x9AU, 0x67U, 0xF0U), FZGX_BE_BYTES(0x44U, 0x30U, 0xECU, 0x29U), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0x44U, 0xEEU, 0x28U, 0x52U), FZGX_BE_BYTES(0x45U, 0x8FU, 0x66U, 0x14U), FZGX_BE_BYTES(0x45U, 0xAEU, 0xB7U, 0x1FU), FZGX_BE_BYTES(0x44U, 0x51U, 0x31U, 0x06U), FZGX_BE_BYTES(0xC3U, 0x0EU, 0x38U, 0x52U), FZGX_BE_BYTES(0x44U, 0x93U, 0x10U, 0x00U), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0x45U, 0x28U, 0x4BU, 0x5CU), FZGX_BE_BYTES(0x45U, 0x47U, 0x9BU, 0x5CU), FZGX_BE_BYTES(0x45U, 0x30U, 0x01U, 0x1FU), FZGX_BE_BYTES(0xC3U, 0xE5U, 0x55U, 0xC3U), FZGX_BE_BYTES(0x43U, 0xCEU, 0xFEU, 0x35U), FZGX_BE_BYTES(0x43U, 0x41U, 0x61U, 0x89U), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0xC5U, 0x4EU, 0x16U, 0x66U), FZGX_BE_BYTES(0x45U, 0xF9U, 0x62U, 0xCDU), FZGX_BE_BYTES(0x45U, 0x28U, 0x26U, 0xB8U), FZGX_BE_BYTES(0xC4U, 0xDBU, 0x33U, 0x33U), FZGX_BE_BYTES(0x43U, 0x26U, 0xE1U, 0x06U), FZGX_BE_BYTES(0x43U, 0x6FU, 0xABU, 0x02U), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0xC4U, 0xAEU, 0xB0U, 0x00U), FZGX_BE_BYTES(0x45U, 0x3FU, 0x9CU, 0xCDU), FZGX_BE_BYTES(0x45U, 0x26U, 0x47U, 0xD7U), FZGX_BE_BYTES(0xBEU, 0x2DU, 0x0EU, 0x56U), FZGX_BE_BYTES(0x42U, 0x03U, 0xA1U, 0xCBU), FZGX_BE_BYTES(0x44U, 0x56U, 0x2BU, 0x12U), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0xC4U, 0xAEU, 0xB0U, 0x00U), FZGX_BE_BYTES(0x45U, 0x3FU, 0x9CU, 0xCDU), FZGX_BE_BYTES(0x45U, 0x26U, 0x47U, 0xD7U), FZGX_BE_BYTES(0xBEU, 0x2DU, 0x0EU, 0x56U), FZGX_BE_BYTES(0x42U, 0x03U, 0xA1U, 0xCBU), FZGX_BE_BYTES(0x44U, 0x56U, 0x2BU, 0x12U), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0xC4U, 0xAEU, 0xB0U, 0x00U), FZGX_BE_BYTES(0x45U, 0x3FU, 0x9CU, 0xCDU), FZGX_BE_BYTES(0x45U, 0x26U, 0x47U, 0xD7U), FZGX_BE_BYTES(0xBEU, 0x2DU, 0x0EU, 0x56U), FZGX_BE_BYTES(0x42U, 0x03U, 0xA1U, 0xCBU), FZGX_BE_BYTES(0x44U, 0x56U, 0x2BU, 0x12U), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0x45U, 0xDCU, 0x87U, 0x85U), FZGX_BE_BYTES(0x44U, 0xE0U, 0x0DU, 0x71U), FZGX_BE_BYTES(0xC5U, 0xE9U, 0xF1U, 0x9AU), FZGX_BE_BYTES(0x45U, 0x12U, 0x8BU, 0x85U), FZGX_BE_BYTES(0xC4U, 0xBFU, 0x93U, 0x33U), FZGX_BE_BYTES(0x43U, 0x2CU, 0x1EU, 0x77U), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0xC4U, 0xAEU, 0xB0U, 0x00U), FZGX_BE_BYTES(0x45U, 0x3FU, 0x9CU, 0xCDU), FZGX_BE_BYTES(0x45U, 0x26U, 0x47U, 0xD7U), FZGX_BE_BYTES(0xBEU, 0x2DU, 0x0EU, 0x56U), FZGX_BE_BYTES(0x42U, 0x03U, 0xA1U, 0xCBU), FZGX_BE_BYTES(0x44U, 0x56U, 0x2BU, 0x12U), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0xC4U, 0xAEU, 0xB0U, 0x00U), FZGX_BE_BYTES(0x45U, 0x3FU, 0x9CU, 0xCDU), FZGX_BE_BYTES(0x45U, 0x26U, 0x47U, 0xD7U), FZGX_BE_BYTES(0xBEU, 0x2DU, 0x0EU, 0x56U), FZGX_BE_BYTES(0x42U, 0x03U, 0xA1U, 0xCBU), FZGX_BE_BYTES(0x44U, 0x56U, 0x2BU, 0x12U), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0x45U, 0x50U, 0xA2U, 0x8FU), FZGX_BE_BYTES(0x46U, 0x5CU, 0xADU, 0x9AU), FZGX_BE_BYTES(0x44U, 0x7EU, 0x03U, 0xD7U), FZGX_BE_BYTES(0x44U, 0x81U, 0x43U, 0xD7U), FZGX_BE_BYTES(0x43U, 0x9FU, 0xE2U, 0x2DU), FZGX_BE_BYTES(0xC5U, 0x05U, 0xABU, 0x33U), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0x44U, 0xAEU, 0x7EU, 0xB8U), FZGX_BE_BYTES(0x45U, 0xD5U, 0x59U, 0x85U), FZGX_BE_BYTES(0xC2U, 0xCDU, 0x1EU, 0xB8U), FZGX_BE_BYTES(0x44U, 0xAEU, 0x7EU, 0xB8U), FZGX_BE_BYTES(0xC2U, 0x31U, 0x46U, 0xA8U), FZGX_BE_BYTES(0xC2U, 0xCDU, 0x1EU, 0xB8U), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0xC3U, 0x66U, 0x68U, 0xF6U), FZGX_BE_BYTES(0x45U, 0xA9U, 0xE4U, 0xA4U), FZGX_BE_BYTES(0x44U, 0xC8U, 0x25U, 0x1FU), FZGX_BE_BYTES(0xC4U, 0x08U, 0x6AU, 0x3DU), FZGX_BE_BYTES(0xC2U, 0xACU, 0xAEU, 0x98U), FZGX_BE_BYTES(0x44U, 0x3FU, 0xE0U, 0xA4U), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0x45U, 0x48U, 0x9DU, 0xECU), FZGX_BE_BYTES(0x45U, 0xE7U, 0xB5U, 0xD7U), FZGX_BE_BYTES(0x45U, 0x7EU, 0xA3U, 0x5CU), FZGX_BE_BYTES(0x42U, 0x4BU, 0x61U, 0x48U), FZGX_BE_BYTES(0xC4U, 0x20U, 0x83U, 0x33U), FZGX_BE_BYTES(0x44U, 0xA1U, 0x35U, 0x1FU), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0xC3U, 0x23U, 0xB5U, 0xC3U), FZGX_BE_BYTES(0x45U, 0x56U, 0xCBU, 0x85U), FZGX_BE_BYTES(0xC4U, 0x46U, 0x5EU, 0xB8U), FZGX_BE_BYTES(0x43U, 0xF2U, 0x4DU, 0xD3U), FZGX_BE_BYTES(0x42U, 0xC6U, 0xE8U, 0xF6U), FZGX_BE_BYTES(0x43U, 0x82U, 0x16U, 0xC9U), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0x45U, 0x10U, 0x1DU, 0xC3U), FZGX_BE_BYTES(0x45U, 0x53U, 0x9FU, 0x33U), FZGX_BE_BYTES(0xC5U, 0x14U, 0x98U, 0x00U), FZGX_BE_BYTES(0xC4U, 0x7EU, 0x20U, 0x00U), FZGX_BE_BYTES(0xC4U, 0x04U, 0x05U, 0x1FU), FZGX_BE_BYTES(0xC3U, 0x1CU, 0xD7U, 0x0AU), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0xC4U, 0xAEU, 0xB0U, 0x00U), FZGX_BE_BYTES(0x45U, 0x3FU, 0x9CU, 0xCDU), FZGX_BE_BYTES(0x45U, 0x26U, 0x47U, 0xD7U), FZGX_BE_BYTES(0xBEU, 0x2DU, 0x0EU, 0x56U), FZGX_BE_BYTES(0x42U, 0x03U, 0xA1U, 0xCBU), FZGX_BE_BYTES(0x44U, 0x56U, 0x2BU, 0x12U), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0x44U, 0x46U, 0xD1U, 0x89U), FZGX_BE_BYTES(0x45U, 0x82U, 0xE0U, 0x14U), FZGX_BE_BYTES(0x44U, 0x4EU, 0xAFU, 0x6DU), FZGX_BE_BYTES(0x43U, 0x00U, 0x77U, 0x8DU), FZGX_BE_BYTES(0xC1U, 0xD5U, 0x56U, 0x04U), FZGX_BE_BYTES(0x42U, 0xC6U, 0x94U, 0x7BU), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0xC4U, 0x8CU, 0x56U, 0x66U), FZGX_BE_BYTES(0x45U, 0x11U, 0x82U, 0x3DU), FZGX_BE_BYTES(0x45U, 0x8DU, 0xCDU, 0xAEU), FZGX_BE_BYTES(0x42U, 0xDCU, 0xCBU, 0xC7U), FZGX_BE_BYTES(0x42U, 0xD1U, 0x29U, 0xFCU), FZGX_BE_BYTES(0x43U, 0xFFU, 0x7FU, 0x7DU), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0xC4U, 0xB2U, 0x20U, 0x00U), FZGX_BE_BYTES(0x45U, 0xBEU, 0xE8U, 0xA4U), FZGX_BE_BYTES(0x45U, 0x31U, 0xF5U, 0x71U), FZGX_BE_BYTES(0x43U, 0x5AU, 0x49U, 0x37U), FZGX_BE_BYTES(0xC0U, 0xFBU, 0x33U, 0x33U), FZGX_BE_BYTES(0x44U, 0x19U, 0x0AU, 0x1DU), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0xC4U, 0xECU, 0xC6U, 0x66U), FZGX_BE_BYTES(0x45U, 0xCAU, 0xABU, 0xAEU), FZGX_BE_BYTES(0x45U, 0xA9U, 0xA9U, 0x48U), FZGX_BE_BYTES(0x43U, 0x4BU, 0xD6U, 0x46U), FZGX_BE_BYTES(0x42U, 0xE9U, 0x99U, 0x9AU), FZGX_BE_BYTES(0x44U, 0x52U, 0x28U, 0x00U), FZGX_BE_BYTES(0x42U, 0x48U, 0x00U, 0x00U), FZGX_BE_BYTES(0xC3U, 0x24U, 0x0FU, 0x5CU), FZGX_BE_BYTES(0x45U, 0x5FU, 0xB9U, 0x9AU), FZGX_BE_BYTES(0x44U, 0xDFU, 0x8FU, 0x0AU), FZGX_BE_BYTES(0x44U, 0x3DU, 0xDDU, 0x2FU), FZGX_BE_BYTES(0xC2U, 0xAEU, 0xCCU, 0x4AU), FZGX_BE_BYTES(0x43U, 0x6BU, 0xABU, 0x44U), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0x43U, 0xD6U, 0xE0U, 0x00U), FZGX_BE_BYTES(0x45U, 0x92U, 0x4DU, 0x9AU), FZGX_BE_BYTES(0x44U, 0x2BU, 0x53U, 0x33U), FZGX_BE_BYTES(0xC3U, 0xBDU, 0x4CU, 0xCDU), FZGX_BE_BYTES(0x43U, 0x65U, 0xADU, 0xD3U), FZGX_BE_BYTES(0xC2U, 0x5CU, 0x06U, 0x25U), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0x43U, 0xD6U, 0xE0U, 0x00U), FZGX_BE_BYTES(0x45U, 0x92U, 0x4DU, 0x9AU), FZGX_BE_BYTES(0x44U, 0x2BU, 0x53U, 0x33U), FZGX_BE_BYTES(0xC3U, 0xBDU, 0x4CU, 0xCDU), FZGX_BE_BYTES(0x43U, 0x65U, 0xADU, 0xD3U), FZGX_BE_BYTES(0xC2U, 0x5CU, 0x06U, 0x25U), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0xC4U, 0x85U, 0x59U, 0x9AU), FZGX_BE_BYTES(0x46U, 0x5FU, 0x59U, 0x33U), FZGX_BE_BYTES(0xC5U, 0x7DU, 0xF3U, 0x33U), FZGX_BE_BYTES(0xC4U, 0x94U, 0x76U, 0x66U), FZGX_BE_BYTES(0xC2U, 0x8AU, 0xE5U, 0x60U), FZGX_BE_BYTES(0xC5U, 0x81U, 0x67U, 0x33U), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0x44U, 0x07U, 0xD0U, 0xA4U), FZGX_BE_BYTES(0x45U, 0xCAU, 0x09U, 0x1FU), FZGX_BE_BYTES(0x44U, 0x12U, 0xD7U, 0xCFU), FZGX_BE_BYTES(0x43U, 0xFBU, 0xC6U, 0x25U), FZGX_BE_BYTES(0xC2U, 0xC1U, 0x56U, 0x87U), FZGX_BE_BYTES(0x44U, 0x05U, 0xC8U, 0x83U), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0x45U, 0x81U, 0x71U, 0x1FU), FZGX_BE_BYTES(0x46U, 0x83U, 0x0DU, 0x9AU), FZGX_BE_BYTES(0xC5U, 0x3AU, 0x13U, 0x33U), FZGX_BE_BYTES(0x45U, 0x81U, 0x71U, 0x1FU), FZGX_BE_BYTES(0x43U, 0x0CU, 0xD4U, 0x7BU), FZGX_BE_BYTES(0xC5U, 0x3AU, 0x13U, 0x33U), FZGX_BE_BYTES(0x42U, 0x70U, 0x00U, 0x00U), FZGX_BE_BYTES(0x43U, 0xA3U, 0x48U, 0x31U), FZGX_BE_BYTES(0x46U, 0x87U, 0x89U, 0x9AU), FZGX_BE_BYTES(0xC5U, 0xBBU, 0x43U, 0x33U), FZGX_BE_BYTES(0x43U, 0xA3U, 0x48U, 0x31U), FZGX_BE_BYTES(0xC1U, 0x20U, 0x00U, 0x00U), FZGX_BE_BYTES(0xC5U, 0xBBU, 0x43U, 0x33U), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0x44U, 0x91U, 0x02U, 0x3DU), FZGX_BE_BYTES(0x46U, 0x60U, 0xA1U, 0x33U), FZGX_BE_BYTES(0xC5U, 0x4CU, 0xE9U, 0x9AU), FZGX_BE_BYTES(0x44U, 0x91U, 0x02U, 0x3DU), FZGX_BE_BYTES(0x43U, 0xF1U, 0x72U, 0xF2U), FZGX_BE_BYTES(0xC5U, 0x4CU, 0xE9U, 0x9AU), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0x43U, 0x19U, 0x3BU, 0xA6U), FZGX_BE_BYTES(0x45U, 0x71U, 0xB4U, 0x00U), FZGX_BE_BYTES(0x45U, 0x63U, 0x73U, 0x85U), FZGX_BE_BYTES(0x44U, 0x15U, 0xF2U, 0x7FU), FZGX_BE_BYTES(0xC3U, 0x16U, 0x70U, 0xA4U), FZGX_BE_BYTES(0x44U, 0x67U, 0xC4U, 0xDDU), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0x45U, 0x2EU, 0x5AU, 0xE1U), FZGX_BE_BYTES(0x45U, 0x6CU, 0xEDU, 0x9AU), FZGX_BE_BYTES(0x44U, 0xB3U, 0xF0U, 0x52U), FZGX_BE_BYTES(0x44U, 0x93U, 0xC5U, 0x71U), FZGX_BE_BYTES(0xC3U, 0x65U, 0x02U, 0x8FU), FZGX_BE_BYTES(0xC3U, 0x4FU, 0xBAU, 0xE1U), FZGX_BE_BYTES(0x41U, 0xF0U, 0x00U, 0x00U), FZGX_BE_BYTES(0x45U, 0x27U, 0xDEU, 0x8FU), FZGX_BE_BYTES(0x45U, 0x5FU, 0xCCU, 0x00U), FZGX_BE_BYTES(0xC5U, 0x1AU, 0x91U, 0x9AU), FZGX_BE_BYTES(0x44U, 0x58U, 0x16U, 0x14U), FZGX_BE_BYTES(0xC1U, 0xC2U, 0x39U, 0x58U), FZGX_BE_BYTES(0xC4U, 0x40U, 0xD0U, 0xA4U)}
};
/* dtk sees one 0x20-byte object here, retail reaches lbl_1_bss_6D601 as a byte at the section base + 1 (no object address in between):
 * separate objects. 6D602 and 6D604 are never accessed; they only fill the 0x20 bytes (an u8[0x1E] would be aligned to 4 and move the rest). */
u8 lbl_1_bss_6D600;
u8 lbl_1_bss_6D601;
u16 lbl_1_bss_6D602;
u32 lbl_1_bss_6D604[7];
CHECK_OFFSET(ScreenFadeState, prev, 0x60);
CHECK_OFFSET(ScreenFadeState, next, 0xC0);
CHECK_OFFSET(ScreenFadeState, preset, 0x120);
CHECK_OFFSET(ScreenFadeState, idle, 0x138);
CHECK_SIZE(ScreenFadeState, 0x150);
#ifdef __MWERKS__
ScreenFx lbl_1_bss_6D620[4];
ScreenFx lbl_1_bss_6D680[4];
ScreenFx lbl_1_bss_6D6E0[4];
ScreenFx lbl_1_bss_6D740;
ScreenFx lbl_1_bss_6D758;
#else
/* outside MWCC the five retail objects 6D620..6D758 are one block: fn_1_789E8 and fn_1_79948 walk them off one base */
ScreenFadeState screen_fade __attribute__((aligned(32)));
#define lbl_1_bss_6D620 (screen_fade.cur)
#define lbl_1_bss_6D680 (screen_fade.prev)
#define lbl_1_bss_6D6E0 (screen_fade.next)
#define lbl_1_bss_6D740 (screen_fade.preset)
#define lbl_1_bss_6D758 (screen_fade.idle)
#endif
uptr lbl_1_bss_6D770;
uptr lbl_1_bss_6D774;
void *lbl_1_bss_6D778;
f32 lbl_1_bss_6D77C[4];
f32 lbl_1_bss_6D78C[3];
s32 lbl_1_bss_6D798;
u32 lbl_1_bss_6D79C;
u32 lbl_1_bss_6D7A0;

/* WARNING: compiler-diff device, not original code: .bss order: retail has lbl_1_bss_6D600 first, MWCC puts uninitialised objects in first-use order.
 * Never called: the link strips it (strip_allow.txt). Only the order of the accesses is known, not a body. */
static void screen_effect_b_bss_order(void) {
    *(u8 *)&lbl_1_bss_6D600 = 0;
    *(u8 *)&lbl_1_bss_6D601 = 0;
    *(u8 *)&lbl_1_bss_6D602 = 0;
    *(u8 *)&lbl_1_bss_6D604 = 0;
    *(u8 *)&lbl_1_bss_6D620 = 0;
    *(u8 *)&lbl_1_bss_6D680 = 0;
    *(u8 *)&lbl_1_bss_6D6E0 = 0;
    *(u8 *)&lbl_1_bss_6D740 = 0;
    *(u8 *)&lbl_1_bss_6D758 = 0;
    *(u8 *)&lbl_1_bss_6D770 = 0;
    *(u8 *)&lbl_1_bss_6D774 = 0;
    *(u8 *)&lbl_1_bss_6D778 = 0;
    *(u8 *)&lbl_1_bss_6D77C = 0;
    *(u8 *)&lbl_1_bss_6D78C = 0;
    *(u8 *)&lbl_1_bss_6D798 = 0;
    *(u8 *)&lbl_1_bss_6D79C = 0;
    *(u8 *)&lbl_1_bss_6D7A0 = 0;
}

/* fzgx:begin fn_1_789AC noprologue */
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/screen_effect.h"

extern void fn_1_79810(void);
extern void fn_1_79948(void);
extern void fn_1_791B0(void);
extern void fn_1_9A1E8(void);

void fn_1_789AC(void) {
    fn_1_79810();
    fn_1_79948();
    fn_1_791B0();
    fn_1_9A1E8();
    lbl_1_data_1DFA4.unk_4 = 0;
}
/* fzgx:end fn_1_789AC */

/* fzgx:begin fn_1_789E8 */
/* begin game/main_rel/car_types.h (deltawave784/fzgx, CC0) */
#ifndef GAME_MAIN_REL_CAR_TYPES_H
#define GAME_MAIN_REL_CAR_TYPES_H

// Types (and the externs that name them) of car.c, hoisted out of its prologue so that
// a block can compile standalone and under the prologue. Hand-owned (librarian).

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
} RawVec3;

/* begin game/vec3.h (deltawave784/fzgx, CC0) */
#ifndef GAME_VEC3_H
#define GAME_VEC3_H

// Three-float vector shared by the main_rel type headers (camera, car, font, ghost,
// live_camera each carried an identical private copy); Vec3f likewise (car, screen_effect,
// stcoli). Hand-owned (librarian).

#endif  // GAME_VEC3_H

/* end game/vec3.h */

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

typedef struct Fn196A68Object Fn196A68Object;

/* game/vec3.h: inlined above */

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

extern void fn_1_41F58(Fn1967A8Resource *arg0, s32 arg1, void (*arg2)(void), void *arg3);
/* retail takes (obj, idx, mask, mask2) (fn_1_8F198 passes all four); non-prototype until fn_1_8F45C passes its own four through */

#endif  // GAME_MAIN_REL_CAR_TYPES_H

/* end game/main_rel/car_types.h */
/* game/vec3.h: inlined above */

/* Colour/intensity key of one fade channel. */
typedef struct {
    s8 unk_0;
    f32 unk_4;
    f32 unk_8;
    u8 unk_C;
    u8 unk_D;
    u8 unk_E;
    s8 unk_F;
    s32 unk_10;
} ScreenFadeKey;

/* A key plus the preset it is heading to, interpolated over 32 frames. */
typedef struct ScreenFadeChannel {
    ScreenFadeKey key;
    struct ScreenFadeChannel *src;
} ScreenFadeChannel;

/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */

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

/* fzgx:begin fn_1_78EBC */
void fn_1_78EBC(void) {
    Obj_1_bss_3BE0_Target **v0;
    u8 *v13;
    u32 v4;
    uptr v3;
    ColiObject *v1;
    u32 v11;
    ColiModelEntry **v10;
    ColiEffectPlace *v18;
    Obj_1_data_2A7E0 *v2;
    uptr v14;
    struct { u32 value; } v19;
    f32 v6,v16,v20;
    if(lbl_1_data_1DFA4.unk_8 != -1) {
        v0=&lbl_1_bss_3BE0;
        if(*v0) {
            v1=COLI_HDR->objects;
            v3=(uptr)lbl_1_bss_3BE4;
            v2=&lbl_1_data_2A7E0;
            v4=0;
            while(v4 < (*v0)->unk_18) {
                if(v4==0) lbl_8006DCA4();
                else lbl_8006DFE8((void *)(v3+44));
                fn_80072558();
                v10=v1->unk_E0;
                v11=0;
                while(v11 < (u32)v1->count_E0) {
                    v14=fn_1_7A648((EffectManager *)*v10);
                    if(v14) {
                        if(v1->unk_110[0].first || v1->unk_110[0].second || v1->unk_110[1].first || v1->unk_110[1].second) {
                            v20=0.016666668f;
{
    s32 v12;
                            v13=(u8 *)v1; v12=0;
                            do {
                                f32 *v15=*(f32 **)(v13+LAYOUT_OFFSETOF(ColiObject, unk_110));
                                if(v15) {
                                    v16=v20*v2->unk_1C;
                                    fn_1_5616C(v12,v15[0]*v16,v15[1]*v16);
                                }
                                v12++; v13+=sizeof(void *);
                            }while(v12<4);
}
                            fn_1_556F8((Sig_fn_1_556F8_Fn1_556F8Object *)v14);
                            fn_1_56018(0);
                        } else fn_1_556F8((Sig_fn_1_556F8_Fn1_556F8Object *)v14);
                    }
                    v11++; v10++;
                }
                v18=((ColiHeader *)*v0)->objects[v4].unk_D8;
                lbl_8006DAEC();
                v19.value=0;
                while(v19.value < (u32)((ColiHeader *)*v0)->objects[v4].count_D8) {
                    lbl_8006DBE4();
                    lbl_8006E0A4(&v18->pos);
                    mathutil_mtxA_rotate_z(v18->rz);
                    mathutil_mtxA_rotate_y(v18->ry);
                    mathutil_mtxA_rotate_x(v18->rx);
                    lbl_8006E13C(&v18->scale);
                    v6=v18->scale.x>v18->scale.y?v18->scale.x:v18->scale.y;
                    v20=v18->scale.z>v6?v18->scale.z:v6;
                    fn_1_55FC4(v20);
                    {uptr v8=fn_1_79C88((EffectManager *)v18->effect,0,0,v20);
                    if(v8) fn_1_5575C((Sig_fn_1_5575C_Fn1_5575CObject *)v8);}
                    v19.value++; v18++;
                }
                lbl_8006DC20();
                v4++; v3+=160; v1++;
            }
        }
    }
}
/* fzgx:end fn_1_78EBC */

/* fzgx:begin fn_1_79100 */
// Release the active screen-effect resources and reset the effect state.
void fn_1_79100(void) {
    fn_1_9A864();

    if (!fn_1_7B074()) {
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
    }

    fn_1_14CB4();
    fn_1_FA84();
    lbl_1_data_1DFA4.unk_8 = -1;
}
/* fzgx:end fn_1_79100 */

/* fzgx:begin fn_1_791B0 */
/* a model table entry (fn_80078DA8): two 32-bit handles, the model and its name */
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

#pragma opt_common_subs off
void fn_1_791B0(void) {
    struct { s32 value; } i;
    ScreenEffectTable *table;

    lbl_1_bss_6D778 = 0;
    if (lbl_1_data_1DFA4.unk_8 < 0) {
        return;
    }

    table = (ScreenEffectTable *)lbl_1_bss_6D774;
    if (table == 0) {
        return;
    }

    for (i.value = 0; i.value < table->count; i.value++) {
        if (SCREEN_EFFECT_ENTRY_NAME(((ScreenEffectEntry *)(table->entries))[i.value])[0] == 'C' &&
            SCREEN_EFFECT_ENTRY_NAME(((ScreenEffectEntry *)(table->entries))[i.value])[3] == '_' &&
            SCREEN_EFFECT_ENTRY_NAME(((ScreenEffectEntry *)(table->entries))[i.value])[4] == 'M' &&
            SCREEN_EFFECT_ENTRY_NAME(((ScreenEffectEntry *)(table->entries))[i.value])[5] == 'A' &&
            SCREEN_EFFECT_ENTRY_NAME(((ScreenEffectEntry *)(table->entries))[i.value])[6] == 'P' &&
            SCREEN_EFFECT_ENTRY_NAME(((ScreenEffectEntry *)(table->entries))[i.value])[7] == '\0') {
            lbl_1_bss_6D778 = (void *)FZGX_MMU_ADDR(((ScreenEffectEntry *)(table->entries))[i.value].unk_0);
            return;
        }
    }
}
#pragma opt_common_subs reset
/* fzgx:end fn_1_791B0 */

/* fzgx:begin fn_1_7926C */

typedef struct fn_1_7926C_Entry {
    f32 unk_0;
    f32 unk_4[3];
    f32 unk_10[3];
} fn_1_7926C_Entry;

static const u32 fn_1_7926C_color[1] = {0xFFFFFFFF};
/* the map model is loaded file data: its texture count (+0x18) is big-endian and its texture object array (+0x24) is a
   32-bit handle written by fn_80078F0C */
#define fn_1_7926C_tex_count() FZGX_BE16_LOAD((u8 *)lbl_1_bss_6D778 + 0x18)
#define fn_1_7926C_tex_base() ((u8 *)FZGX_MMU_ADDR(*(u32 *)((u8 *)lbl_1_bss_6D778 + 0x24)))

void fn_1_7926C(s32 arg0) {
    f32 fzgx_live;
    FontDrawPacket packet;
    FontDrawPacket packet2;
    u32 texture;
    u32 texture2;
    u32 format;
    u32 unused14;
    u32 unused10;
    u16 width;
    u16 height;
    u8 flag;
    fn_1_7926C_Entry *entry;
    f32 x;
    f32 y;
    f32 w;
    f32 h;
    f32 dx;
    f32 dy;
    s32 idx;

    fn_80038EEC(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    fn_80074188(0, 0, 640, 480);
    fn_1_4E638(0);

    if (arg0 != 0) {
        packet = lbl_1_rodata_26F8;
        packet.image = 0x9458;
        packet.x = 320.0f;
        packet.y = 240.0f;
        packet.z += 0.03f;
        packet.alpha = 0.75f;
        fn_1_4F734(&packet);
    }

    if (fn_1_7926C_tex_count() > 1) {
        fn_80036070((const Sig_fn_80036070_Fn80036070Data *)(fn_1_7926C_tex_base() + 0x20),
                    &texture2, &width, &height, &format, &unused14, &unused10, &flag);
        texture2 += 0x80000000;
        packet2 = lbl_1_rodata_26F8;
        packet2.x = 0.0f;
        packet2.y = 0.0f;
        packet2.z += 0.02f;
        packet2.flags |= 0x800000;
        packet2.format = format;
        packet2.width = width;
        packet2.height = height;
        packet2.pixels = (void *)FZGX_MMU_ADDR(texture2);
    }

    fn_80036070((const Sig_fn_80036070_Fn80036070Data *)fn_1_7926C_tex_base(),
                &texture, &width, &height, &format, &unused14, &unused10, &flag);
    texture += 0x80000000;
    packet = lbl_1_rodata_26F8;

    if (arg0 != 0) {
        packet.scale_x = 1.5f;
        packet.scale_y = 1.5f;
        x = 480.0f;
        y = 360.0f + (128.0f * (0.5f * packet.scale_x));
    } else {
        packet.scale_x = 1.0f;
        packet.scale_y = 1.0f;
        x = (640.0f - (128.0f * (0.5f * packet.scale_x))) - 8.0f;
        y = 408.0f;
    }

    w = width;
    h = height;
    dx = (0.5f * w) * packet.scale_x;
    dy = h * packet.scale_y;
    x -= dx;
    y -= dy;
    packet.x = x;
    packet.y = y;
    packet.z += 0.02f;
    packet.flags |= 0x800000;
    packet.format = format;
    packet.width = width;
    packet.height = height;
    packet.pixels = (void *)FZGX_MMU_ADDR(texture);
    *(u32 *)packet.color = fn_1_7926C_color[0];

    if (fn_1_7926C_tex_count() > 1) {
        fn_1_51914(&packet2);
        fn_1_51990(&packet);
    }
    fn_1_4F734(&packet);

    idx = lbl_1_data_1DFA4.unk_8;
    idx = ((u32)idx < 46) ? idx : 0;
    entry = &((fn_1_7926C_Entry *)&lbl_1_data_1DFB0)[idx];
    fn_8006F120((Vec3 *)entry->unk_4, (Vec3 *)entry->unk_10);
    fn_8006F774(width * packet.scale_x, height * packet.scale_y);
    fzgx_live = entry->unk_0;
    fn_1_D07E0(fzgx_live, x, y);
    fn_8006F774(640.0f, 480.0f);
}
#undef fn_1_7926C_color
#undef fn_1_7926C_tex_count
#undef fn_1_7926C_tex_base
/* fzgx:end fn_1_7926C */

/* fzgx:begin fn_1_79654 */
void fn_1_79654(void) {
    f32 mtx[3][4];
    f32 proj[6];
    f32 vp[7];
    u32 a;
    u32 b;
    u32 c;
    u32 d;
    u8 mode;
    u32 i;
    s8 state;
    struct { s32 value; } flag;

    if ((lbl_1_bss_960 == 2 || lbl_1_bss_960 == 9) && lbl_1_bss_6D778 != 0) {
        mode = 0;
        state = camera_get_state();
        if (state == 0) {
            if ((((u32 *)&lbl_1_data_3D544)[0] >> 23) & 1) {
                mode = 1;
            }
        } else if (state == 7 || (state == 6 && fn_1_5348() == 4)) {
            for (i = 0; i < fn_1_58C4(); i++) {
                if ((((u32 *)&lbl_1_data_3D544)[i] >> 23) & 1) {
                    mode = fn_1_58C4();
                }
            }
        }
        if (mode == 1 || (u8)(mode - 3) <= 1) {
            lbl_8006DD14(((Cam_801A6D00 *)lbl_801A6D00)->mtx, mtx);
            fn_80038F10(proj);
            GXGetScissor(&a, &b, &c, &d);
            GXGetProjectionv(vp);
            fn_1_550A8();
            flag.value = 1;
            if (!((u8)(mode - 3) <= 1)) {
                flag.value = 0;
            }
            fn_1_7926C(flag.value);
            fn_1_550E0();
            fn_80072270(vp);
            fn_80074188(a, b, c, d);
            fn_80038EEC(proj[0], proj[1], proj[2], proj[3], proj[4], proj[5]);
            lbl_8006DD14(mtx, ((Cam_801A6D00 *)lbl_801A6D00)->mtx);
        }
    }
}
/* fzgx:end fn_1_79654 */

/* fzgx:begin fn_1_79810 */
void fn_1_79810(void) {
    u32 source_flags;
    Obj_1_bss_3BE4_Target *dst;
    ColiObject *src;
    s32 i;

    i = 0;
    dst = lbl_1_bss_3BE4;
#ifndef __MWERKS__
    if (lbl_1_bss_3BE0 == NULL) {  /* host only: no course collision data (stcoli.c fn_1_14CB4); retail reads low memory and sees no objects */
        return;
    }
#endif
    src = COLI_HDR->objects;
    while (i < (s32)lbl_1_bss_3BE0->unk_18) {
        source_flags = dst->unk_9C;
        fn_80008BEC(dst, 0, 0xa0);
        dst->unk_9C = source_flags;
        dst->unk_8 = src->x;
        dst->unk_C = src->y;
        dst->unk_10 = src->z;
        dst->unk_14 = src->x - src->ox;
        dst->unk_18 = src->y - src->oy;
        dst->unk_1C = src->z - src->oz;
        dst->unk_20 = src->rx;
        dst->unk_22 = src->ry;
        dst->unk_24 = src->rz;
        dst->unk_26 = src->rx;
        dst->unk_28 = src->ry;
        dst->unk_2A = src->rz;
        lbl_8006D758();
        lbl_8006DB74((u8 *)dst + 0x2c);
        lbl_8006E0C8(&src->ox);
        lbl_8006DB74((u8 *)dst + 0x5c);
        if (src->extra != 0) {
            dst->unk_98 = src->extra->unk_C;
        }
        source_flags = src->flags;
        dst->unk_0 |= source_flags;
        i++;
        src++;
        dst = (Obj_1_bss_3BE4_Target *)((u8 *)dst + 0xa0);
    }
}
/* fzgx:end fn_1_79810 */

/* fzgx:begin fn_1_79948 */

/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */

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

/* fzgx:begin fn_1_79C88 */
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

static inline f32 fn_1_79C88_operand(f32 left, f32 right) { return left * right; }
sptr fn_1_79C88(EffectManager *manager, u32 *out, s32 reverse, f32 value) {
    void * fzgx_live;
    EffectData *data;
    EffectNode *node;
    EffectResult result;
    f32 phase;
    f32 limit;
    f32 inv;
    f32 factor;
    f32 tmp;
    s32 index;
    s32 i;

#ifndef __MWERKS__
    if (manager == NULL) {
        return 0; /* a model entry with offset 0: NULL on the host, the file header on retail */
    }
#endif
    node = (EffectNode *)manager->nodes;
    data = (EffectData *)node->resource;
    if (((0) == data)) {
        return 0;
    }

    lbl_8006E1B0(GCMF_CENTER((u8 *)data), &result);
    phase = -result.angle;
    limit = -((GlobalData *)lbl_801A6D00)->value;
    if ((manager->flags & 2) != 0) {
        if (limit < 1.1920929e-07f) {
            index = 0;
        } else {
            index = 0;
            while (index < manager->count) {
                if (limit < node->threshold) {
                    break;
                }
                index++;
                node++;
            }
        }
    } else {
        if (phase < 1.1920929e-07f) {
            index = 0;
        } else {
            tmp = 2.0f * GCMF_RADIUS((u8 *)data);
            value = tmp * value;
            factor = phase * fn_1_A71AC();
            inv = 240.0f;
            index = 0;
            while (index < manager->count) {
                if (value > fn_1_79C88_operand((node->threshold / inv), factor)) {
                    break;
                }
                index++;
                node++;
            }
        }
    }

    if (node->resource != 0 && index < manager->count) {
        if (reverse != 0) {
            for (i = index; i < manager->count; i++) {
                if (node->resource == 0) {
                    break;
                }
                node++;
            }
            node--;
        }
        if (out != 0) {
            *out = node->type;
        }
        fzgx_live = node->resource;
        return (sptr)fzgx_live;
    }
    if (out != 0) {
        *out = 0;
    }
    return 0;
}
/* fzgx:end fn_1_79C88 */

/* fzgx:begin fn_1_79E54 */
typedef BurnerFxFrame fn_1_79E54_EffectEntry;
void *fn_1_79E54(Sig_fn_1_7A67C_EffectTable *arg0, u32 *outId, f32 *outF, s32 advance, f32 scale) { s32 n31;
s32 n30;
Sig_fn_1_7A67C_EffectTable *tbl;
EffectObj *obj;
fn_1_79E54_EffectEntry *e;
s32 i;
s32 has1;
s32 has40;
s32 count;
f32 result;
f32 depth;
f32 dist;
f32 blend;
f32 factor;
f32 t;
f32 k;
f32 prevTime;
fn_1_79E54_EffectEntry *p;
Fn183D28Vec3 pos;
blend = scale;
*outF = 1.0f;
e = (fn_1_79E54_EffectEntry *)arg0->entries;
obj = (EffectObj *)e->unk_8;
if (obj == ((void *)0) ) {
return ((void *)0) ;
}
tbl = arg0;
count = tbl->count;
has40 = tbl->flags & 0x40;
has1 = tbl->flags & 1;
n30 = has40 ? count - 2 : count;
n31 = has1 ? n30 - 1 : n30;
if (tbl->flags & 0x80) {
result = 0.0f;
} else {
result = lbl_1_data_4;
}
lbl_8006E1B0((Fn183D28Vec3 *)GCMF_CENTER((u8 *)obj), &pos);
depth = -pos.z;
dist = -lbl_801A6D00->unk_2C;
if (tbl->flags & 2) {
if (dist < 1.1920929e-07f) {
i = 0;
} else {
for (i = 0; i < tbl->count; i++, e++) {
if (dist < e->time) {
if (has1) {
result = dist;
p = (fn_1_79E54_EffectEntry *)tbl->entries + n30 - 1;
prevTime = p[-1].time;
*outF = (t = (dist - prevTime) / (p->time - prevTime)) < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
}
if (has40) {
if (!(tbl->flags & 0x80)) {
factor = 2.0f * GCMF_RADIUS((u8 *)obj);
blend = factor * blend;
result = 240.0f * blend / (depth * fn_1_A71AC());
} else if (!has1) {
result = dist;
}
}
break;
}
}
}
} else {
if (depth < 1.1920929e-07f) {
i = 0;
} else {
f32 factorB = 2.0f * GCMF_RADIUS((u8 *)obj);
blend = factorB * blend;
k = depth * fn_1_A71AC();
for (i = 0; i < n31; i++, e++) {
t = e->time / 240.0f;
if (blend > t * k) {
if (has1) {
result = 240.0f * blend / k;
p = (fn_1_79E54_EffectEntry *)tbl->entries + n30 - 1;
prevTime = p[-1].time;
*outF = (t = (result - prevTime) / (p->time - prevTime)) < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
}
if (has40) {
if (tbl->flags & 0x80) {
result = dist;
} else if (!has1) {
result = 240.0f * blend / k;
}
}
break;
}
}
}
}
if (e->unk_8 != ((void *)0) && i < n31) {
if (advance && i != n31 - 1) {
    s32 j;
    for (j = i; j < n31 - 1; j++) {
        e++;
        if (!e->unk_8) {
            e--;
            break;
        }
    }
}
if (has40) {
struct { f32 low; f32 high; } bounds;
f32 endTime;
if (*outF >= (bounds.high = 1.0f)) {
p = (fn_1_79E54_EffectEntry *)tbl->entries + count - 1;
endTime = p->time;
bounds.low = 0.0f;
*outF = (t = (endTime - result) / (endTime - p[-1].time)) < bounds.low ? bounds.low : t > bounds.high ? bounds.high : t;
}
}
if (*outF > 0.0f) {
if (outId != ((void *)0) ) {
*outId = e->id;
}
return e->unk_8;
}
}
if (outId != ((void *)0) ) {
*outId = 0;
}
return ((void *)0) ;
}
/* fzgx:end fn_1_79E54 */

/* fzgx:begin fn_1_7A240 */
typedef BurnerFxFrame fn_1_7A240_EffectEntry;
#if !FZGX_RETAIL_LAYOUT
/* The table the caller passes as arg3 is one of the data units' (BurnerFxEntry, narrow third word):
   read it as stage frames through a copy (its tables hold one or two elements). */
static Sig_fn_1_7A67C_EffectTable *fn_1_7A240_data_table(const Sig_fn_1_7A67C_EffectTable *src, Sig_fn_1_7A67C_EffectTable *dst, BurnerFxFrame *frames) {
    const BurnerFxEntry *in = (const BurnerFxEntry *)src->entries;
    s32 n = src->count < 8 ? src->count : 8;
    s32 k;
    for (k = 0; k < n; k++) {
        frames[k].id = in[k].id;
        frames[k].unk_4 = in[k].unk_4;
        frames[k].unk_8 = BURNER_FX_SLOT_PTR(in[k].unk_8);
        frames[k].time = in[k].time;
    }
    dst->flags = src->flags;
    dst->count = n;
    dst->entries = frames;
    return dst;
}
#endif
void *fn_1_7A240(Sig_fn_1_7A67C_EffectTable *arg0, u32 *outId, f32 *outF, Sig_fn_1_7A67C_EffectTable *arg3, f32 scale) { s32 n31;
s32 n30;
Sig_fn_1_7A67C_EffectTable *tbl;
EffectObj *obj;
fn_1_7A240_EffectEntry *e;
s32 i;
s32 has1;
s32 has40;
s32 count;
f32 result;
f32 depth;
f32 dist;
f32 factor;
f32 t;
f32 k;
f32 prevTime;
fn_1_7A240_EffectEntry *p;
Fn183D28Vec3 pos;
#if !FZGX_RETAIL_LAYOUT
Sig_fn_1_7A67C_EffectTable hostTable;
BurnerFxFrame hostFrames[8];
#endif
*outF = 1.0f;
obj = (EffectObj *)((fn_1_7A240_EffectEntry *)arg0->entries)->unk_8;
if (obj == ((void *)0) ) {
return ((void *)0) ;
}
if (arg3 != ((void *)0) ) {
tbl = arg3;
} else {
tbl = arg0;
}
#if !FZGX_RETAIL_LAYOUT
if (arg3 != ((void *)0) ) tbl = fn_1_7A240_data_table(arg3, &hostTable, hostFrames);
#endif
count = tbl->count;
has40 = tbl->flags & 0x40;
e = (fn_1_7A240_EffectEntry *)tbl->entries;
has1 = tbl->flags & 1;
n30 = has40 ? count - 2 : count;
n31 = has1 ? n30 - 1 : n30;
if (tbl->flags & 0x80) {
result = 0.0f;
} else {
result = lbl_1_data_4;
}
lbl_8006E1B0((Fn183D28Vec3 *)GCMF_CENTER((u8 *)obj), &pos);
depth = -pos.z;
if (arg0->flags & 2) {
dist = -lbl_801A6D00->unk_2C;
} else {
dist = depth;
}
if (arg3 != ((void *)0) ) {
dist -= GCMF_RADIUS((u8 *)obj);
}
if (tbl->flags & 2) {
if (dist < 1.1920929e-07f) {
i = 0;
} else {
for (i = 0; i < tbl->count; i++, e++) {
if (dist < e->time) {
if (has1) {
result = dist;
p = (fn_1_7A240_EffectEntry *)tbl->entries + n30 - 1;
prevTime = p[-1].time;
*outF = (t = (dist - prevTime) / (p->time - prevTime)) < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
}
if (has40) {
if (!(tbl->flags & 0x80)) {
factor = 2.0f * GCMF_RADIUS((u8 *)obj);
scale = factor * scale;
result = 240.0f * scale / (depth * fn_1_A71AC());
} else if (!has1) {
result = dist;
}
}
break;
}
}
}
} else {
if (depth < 1.1920929e-07f) {
i = 0;
} else {
f32 factorB = 2.0f * GCMF_RADIUS((u8 *)obj);
f32 scaled = factorB * scale;
k = depth * fn_1_A71AC();
for (i = 0; i < n31; i++, e++) {
t = e->time / 240.0f;
if (scaled > t * k) {
if (has1) {
result = 240.0f * scaled / k;
p = (fn_1_7A240_EffectEntry *)tbl->entries + n30 - 1;
prevTime = p[-1].time;
*outF = (t = (result - prevTime) / (p->time - prevTime)) < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
}
if (has40) {
if (tbl->flags & 0x80) {
result = dist;
} else if (!has1) {
result = 240.0f * scaled / k;
}
}
break;
}
}
}
}
if (e->unk_8 != ((void *)0) && i < n31) {
if (arg3 != ((void *)0) ) {
obj = fn_1_7A67C( (EffectTable *)(Sig_fn_1_7A67C_EffectTable *)(arg0));
}
if (has40) {
struct { f32 low; f32 high; } bounds;
f32 endTime;
if (*outF >= (bounds.high = 1.0f)) {
p = (fn_1_7A240_EffectEntry *)tbl->entries + count - 1;
endTime = p->time;
bounds.low = 0.0f;
*outF = (t = (endTime - result) / (endTime - p[-1].time)) < bounds.low ? bounds.low : t > bounds.high ? bounds.high : t;
}
}
if (*outF > 0.0f && obj != ((void *)0) ) {
if (outId != ((void *)0) ) {
*outId = e->id;
}
return obj;
}
}
if (outId != ((void *)0) ) {
*outId = 0;
}
return ((void *)0) ;
}
/* fzgx:end fn_1_7A240 */

/* fzgx:begin fn_1_7A648 */
sptr fn_1_7A648(EffectManager *manager) {
    return fn_1_79C88(manager, 0, 0, 1.0f);
}
/* fzgx:end fn_1_7A648 */

/* fzgx:begin fn_1_7A67C */
typedef BurnerFxFrame fn_1_7A67C_EffectEntry;

void *fn_1_7A67C(EffectTable *table) {
    s32 index;
    fn_1_7A67C_EffectEntry *entry;

    index = table->count - 1;
    if ((table->flags & 1) != 0) {
        index--;
    }
    if ((table->flags & 0x40) != 0) {
        index -= 2;
    }
    entry = (fn_1_7A67C_EffectEntry *)table->entries;
    entry += index;
    return entry->unk_8;
}
/* fzgx:end fn_1_7A67C */

/* fzgx:begin fn_1_7A6B4 */
typedef struct fn_1_7A6B4_Curve {
    u32 count;
    void *keys;
} fn_1_7A6B4_Curve;

typedef struct fn_1_7A6B4_Anim {
    fn_1_7A6B4_Curve rot[3];
    fn_1_7A6B4_Curve pos[3];
} fn_1_7A6B4_Anim;

void fn_1_7A6B4(void) {
    Obj_1_bss_3BE0_Target **manager;
    Obj_1_bss_3BE4_Target *dst;
    ColiObject *src;
    s32 i;
    fn_1_7A6B4_Anim *anim;
    f32 t;
    f32 len;

    manager = &lbl_1_bss_3BE0;
    dst = lbl_1_bss_3BE4;
    i = 0;
#ifndef __MWERKS__
    if (lbl_1_bss_3BE0 == NULL) {  /* host only: no course collision data (stcoli.c fn_1_14CB4); retail reads low memory and sees no objects */
        return;
    }
#endif
    src = COLI_HDR->objects;
    while (i < (s32)(*manager)->unk_18) {
        anim = (fn_1_7A6B4_Anim *)src->anim;
        if (anim != 0) {
            t = lbl_1_data_1DFA4.unk_0;
            if (!(src->animFlags & 1)) {
                len = src->unk_10C - src->unk_108;
                t -= (len * fpscr_floor(t / len));
                t += src->unk_108;
            }
            t /= 60.0f;
            if (anim->rot[0].keys != 0) {
                dst->unk_26 = dst->unk_20;
                dst->unk_20 = 182.04445f * fn_1_9E14C(anim->rot[0].count, anim->rot[0].keys, t);
            }
            if (anim->rot[1].keys != 0) {
                dst->unk_28 = dst->unk_22;
                dst->unk_22 = 182.04445f * fn_1_9E14C(anim->rot[1].count, anim->rot[1].keys, t);
            }
            if (anim->rot[2].keys != 0) {
                dst->unk_2A = dst->unk_24;
                dst->unk_24 = 182.04445f * fn_1_9E14C(anim->rot[2].count, anim->rot[2].keys, t);
            }
            if (anim->pos[0].keys != 0) {
                dst->unk_14 = dst->unk_8 - src->ox;
                dst->unk_8 = fn_1_9E14C(anim->pos[0].count, anim->pos[0].keys, t);
            }
            if (anim->pos[1].keys != 0) {
                dst->unk_18 = dst->unk_C - src->oy;
                dst->unk_C = fn_1_9E14C(anim->pos[1].count, anim->pos[1].keys, t);
            }
            if (anim->pos[2].keys != 0) {
                dst->unk_1C = dst->unk_10 - src->oz;
                dst->unk_10 = fn_1_9E14C(anim->pos[2].count, anim->pos[2].keys, t);
            }
            lbl_8006D7DC(&dst->unk_8);
            mathutil_mtxA_rotate_z(dst->unk_24);
            mathutil_mtxA_rotate_y(dst->unk_22);
            mathutil_mtxA_rotate_x(dst->unk_20 - src->rx);
            mathutil_mtxA_rotate_y(-src->ry);
            mathutil_mtxA_rotate_z(-src->rz);
            lbl_8006E0C8(src);
            lbl_8006DB74((u8 *)dst + 0x2c);
            lbl_8006D7DC(&dst->unk_14);
            mathutil_mtxA_rotate_z(dst->unk_2A);
            mathutil_mtxA_rotate_y(dst->unk_28);
            mathutil_mtxA_rotate_x(dst->unk_26 - src->rx);
            mathutil_mtxA_rotate_y(-src->ry);
            mathutil_mtxA_rotate_z(-src->rz);
            lbl_8006E0C8(src);
            lbl_8006DB74((u8 *)dst + 0x5c);
        }
        i++;
        dst++;
        src++;
    }
}
/* fzgx:end fn_1_7A6B4 */

/* fzgx:begin fn_1_7A9B8 */
typedef struct {
    u8 pad_0[0x2c];
    u8 reset_data[0x60];
    u8 load_data[0x14];
} fn_1_7A9B8_ScreenEffectEntry;

// Resets the active screen-effect entries and releases each attached resource.
void fn_1_7A9B8(void) {
    fn_1_7A9B8_ScreenEffectEntry *entry;
    ColiObject *effect;
    s32 i;

    i = 0;
    entry = (fn_1_7A9B8_ScreenEffectEntry *)lbl_1_bss_3BE4;
#ifndef __MWERKS__
    if (lbl_1_bss_3BE0 == NULL) {  /* host only: no course collision data (stcoli.c fn_1_14CB4); retail reads low memory and sees no objects */
        return;
    }
#endif
    effect = COLI_HDR->objects;
    while (i < (s32)lbl_1_bss_3BE0->unk_18) {
        if (effect->extra != 0) {
            lbl_8006DBAC(&entry->reset_data);
            lbl_8006E1B0(effect->extra, &entry->load_data);
        }
        i++;
        entry++;
        effect++;
    }
}
/* fzgx:end fn_1_7A9B8 */

/* fzgx:begin fn_1_7AA50 */

typedef struct fn_1_7AA50_Curve {
    u32 count;
    fn_1_7AA50_Key *keys;
} fn_1_7AA50_Curve;

void fn_1_7AA50(f32 time) {
    fn_1_7AA50_Curve *c;
    f32 hi;
    f32 lo;
    f32 t;
    f32 len;

    c = (fn_1_7AA50_Curve *)lbl_1_bss_3BE0->unk_80;
#ifndef __MWERKS__
    /* A curve with no key (count 0; why a stage has one is not established, M-163) makes `count - 1` 0xFFFFFFFF: PPC32 wraps it to keys[-1],
       LP64 reads 16 GiB past keys. No key, no update of the effect state. */
    if (c[0].count == 0 || c[1].count == 0 || c[2].count == 0 || c[3].count == 0 || c[4].count == 0) {
        /* Detector (M-163): one line, the first time the guard is taken, so a console log says whether it ever is. */
        static int fn_1_7AA50_guard_reported;

        if (!fn_1_7AA50_guard_reported) {
            extern void OSReport(const char *format, ...);

            fn_1_7AA50_guard_reported = 1;
            OSReport("fn_1_7AA50: curve with no key (counts %u %u %u %u %u, first empty %d), effect state not updated\n", (unsigned)c[0].count,
                     (unsigned)c[1].count, (unsigned)c[2].count, (unsigned)c[3].count, (unsigned)c[4].count,
                     c[0].count == 0 ? 0 : c[1].count == 0 ? 1 : c[2].count == 0 ? 2 : c[3].count == 0 ? 3 : 4);
        }
        return;
    }
#endif
    lo = lbl_1_data_4;
    hi = 0.0f;
    if (lo > c[0].keys[0].time) {
        lo = c[0].keys[0].time;
    }
    if (hi < c[0].keys[c[0].count - 1].time) {
        hi = c[0].keys[c[0].count - 1].time;
    }
    if (lo > c[1].keys[0].time) {
        lo = c[1].keys[0].time;
    }
    if (hi < c[1].keys[c[1].count - 1].time) {
        hi = c[1].keys[c[1].count - 1].time;
    }
    if (lo > c[2].keys[0].time) {
        lo = c[2].keys[0].time;
    }
    if (hi < c[2].keys[c[2].count - 1].time) {
        hi = c[2].keys[c[2].count - 1].time;
    }
    if (lo > c[3].keys[0].time) {
        lo = c[3].keys[0].time;
    }
    if (hi < c[3].keys[c[3].count - 1].time) {
        hi = c[3].keys[c[3].count - 1].time;
    }
    if (lo > c[4].keys[0].time) {
        lo = c[4].keys[0].time;
    }
    if (hi < c[4].keys[c[4].count - 1].time) {
        hi = c[4].keys[c[4].count - 1].time;
    }
    lo *= 60.0f;
    hi *= 60.0f;
    t = time - lo;
    len = hi - lo;
    t -= (len * fpscr_floor(t / len));
    t += lo;
    t /= 60.0f;
    lbl_1_bss_6D758.unk_4 = fn_1_9E14C(c[0].count, c[0].keys, t);
    lbl_1_bss_6D758.unk_8 = fn_1_9E14C(c[1].count, c[1].keys, t);
    lbl_1_bss_6D758.unk_C = 255.0f * fn_1_9E14C(c[2].count, c[2].keys, t);
    lbl_1_bss_6D758.unk_D = 255.0f * fn_1_9E14C(c[3].count, c[3].keys, t);
    lbl_1_bss_6D758.unk_E = 255.0f * fn_1_9E14C(c[4].count, c[4].keys, t);
}
/* fzgx:end fn_1_7AA50 */

/* fzgx:begin fn_1_7ACDC noprologue */
/* Defined here, as a plain static, on purpose: retail creates the zero image of `sum` (.rodata 0x3338) and the string "GRID" (.data)
 * before fn_1_7ACDC's LoadArgs image and format strings, and its 1.0f, 0.0f and int-to-float literals earlier (fn_1_789E8, fn_1_7926C).
 * A `static inline` or a definition before fn_1_789AC moves them. -inline auto expands it in fn_1_7B2E8 (the out-of-line copy is stripped). */
/* averages the bounding-sphere centres of every model whose name does not contain "GRID" and keeps the largest
 * radius; as its own inline function its locals take the register order retail has */
/* the models are big-endian file data: the sphere centre (+8) is read through a host copy, consumed by psvec_add
   before the next one */
#ifdef __MWERKS__
#define fn_1_7B2E8_CENTER(m) ((m)->unk_8)
#else
static f32 fn_1_7B2E8_center_copy[3];
static inline f32 *fn_1_7B2E8_center(fn_1_7B2E8_Model *m) {
    fn_1_7B2E8_center_copy[0] = FZGX_BE_F32_LOAD(&m->unk_8[0]);
    fn_1_7B2E8_center_copy[1] = FZGX_BE_F32_LOAD(&m->unk_8[1]);
    fn_1_7B2E8_center_copy[2] = FZGX_BE_F32_LOAD(&m->unk_8[2]);
    return fn_1_7B2E8_center_copy;
}
#define fn_1_7B2E8_CENTER(m) fn_1_7B2E8_center(m)
#endif
#define fn_1_7B2E8_list ((fn_1_7B2E8_List *)lbl_1_bss_6D774)
static void fn_1_7B2E8_bounds(void) {
    f32 sum[3] = {0.0f, 0.0f, 0.0f};
    s32 off;
    s32 i;
    s32 count;
    f32 scale;
    f32 radius;  /* never initialised in retail either: the first compare reads f31 as it is */
    fn_1_7B2E8_Model *model;

    count = 0;
#ifndef __MWERKS__
    radius = 0.0f;  /* the retail register is unset: the radii are positive, so 0 starts the maximum */
#endif
    for (i = 0, off = 0; i < fn_1_7B2E8_list->unk_0; off += 8, i++) {
        model = (fn_1_7B2E8_Model *)FZGX_MMU_ADDR(*(u32 *)((u8 *)fn_1_7B2E8_list->unk_8 + off));
        if (strstr((char *)FZGX_MMU_ADDR(*(u32 *)((u8 *)fn_1_7B2E8_list->unk_8 + off + 4)), "GRID") == NULL) {
            radius = FZGX_BE_F32_LOAD(&model->unk_14) > radius ? FZGX_BE_F32_LOAD(&model->unk_14) : radius;
            count++;
            psvec_add(sum, fn_1_7B2E8_CENTER(model), sum);
        }
    }
    scale = 1.0f / count;
    psvec_scale(sum, scale, lbl_1_bss_6D77C);
    lbl_1_bss_6D77C[3] = radius;
    lbl_1_bss_6D78C[0] = radius;
    lbl_1_bss_6D78C[1] = 0.0f;
    lbl_1_bss_6D78C[2] = radius;
}
#include "dolphin/types.h"
#include "types.h"
#include "rel/main_rel/globals.h"
#include "game/vec3.h"
#include "rel/main_rel/coli_course.h"

#ifndef REL_MAIN_REL_SCREEN_EFFECT_H
#define REL_MAIN_REL_SCREEN_EFFECT_H

// Generated by `fzgx headers --module main_rel --tu screen_effect.c`: globals of screen_effect.c (referenced by its
// functions or living in its .data block), layouts recovered from every access in the module.

// lbl_1_bss_6C8EC: .bss size 0x860, 10 refs from screen_effect.c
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

// lbl_1_data_1DFA4: .data size 0xC, 10 refs from screen_effect.c (own data block)

// lbl_1_data_1D960: .data size 0x58, 9 refs from screen_effect.c
typedef struct {
    u8 pad_0[0x4];
    u32 unk_4;  // 1 loads, 0 stores
    u8 pad_8[0x50];
} Obj_1_data_1D960;
extern Obj_1_data_1D960 lbl_1_data_1D960;

// lbl_1_bss_6D600: .bss size 0x20, 6 refs from screen_effect.c
typedef struct {
    u8 unk_0;  // 1 loads, 0 stores
    u8 unk_1;  // 2 loads, 1 stores
    u8 pad_2[0x1E];
} Obj_1_bss_6D600;
/* Non-owning section view; the original member objects keep their definitions. */

// lbl_1_data_1DAC0: .data size 0x44, 6 refs from screen_effect.c (own data block)
extern u8 lbl_1_data_1DAC0[0x44];

// lbl_1_data_1DCF0: .data size 0x4, 5 refs from screen_effect.c (own data block)

// lbl_1_bss_3BE4: .bss size 0x4, 0 refs from screen_effect.c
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
extern Obj_1_bss_3BE4_Target *lbl_1_bss_3BE4;  // array of 0xA0-byte records

// lbl_1_bss_6D7A8: .bss size 0x18, 5 refs from screen_effect.c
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

// lbl_1_data_1D9B8: .data size 0x108, 5 refs from screen_effect.c
typedef struct {
    u8 pad_0[0x5];
    u8 unk_5;  // 3 loads, 0 stores
    u8 pad_6[0x102];
} Obj_1_data_1D9B8;
extern Obj_1_data_1D9B8 lbl_1_data_1D9B8;

// lbl_1_bss_6D14C: .bss size 0x5C, 5 refs from screen_effect.c
typedef struct {
    u8 unk_0;  // 2 loads, 3 stores
    u8 pad_1[0x5B];
} Obj_1_bss_6D14C;
extern Obj_1_bss_6D14C lbl_1_bss_6D14C;

// lbl_1_bss_6D774: .bss size 0x4, 4 refs from screen_effect.c

// lbl_1_data_4: .data size 0x4, 3 refs from screen_effect.c
extern f32 lbl_1_data_4;

// lbl_1_bss_6D778: .bss size 0x30, 3 refs from screen_effect.c

// lbl_1_bss_6C8D8: .bss size 0x4, 3 refs from screen_effect.c
extern u32 lbl_1_bss_6C8D8;

// lbl_1_bss_6C8E4: .bss size 0x4, 2 refs from screen_effect.c
extern u32 lbl_1_bss_6C8E4;

// lbl_1_bss_6C8E8: .bss size 0x4, 2 refs from screen_effect.c
extern u32 lbl_1_bss_6C8E8;

// lbl_1_data_1E558: .data size 0x34, 2 refs from screen_effect.c (own data block)
extern u8 lbl_1_data_1E558[0x34];

// lbl_1_data_1DB9C: .data size 0x24, 2 refs from screen_effect.c (own data block)
extern u8 lbl_1_data_1DB9C[0x24];

// lbl_1_bss_6D770: .bss size 0x4, 2 refs from screen_effect.c

// jumptable_1_data_1DBC0: .data size 0x94, 1 refs from screen_effect.c (own data block)
extern u8 jumptable_1_data_1DBC0[0x94];

// lbl_1_data_1DFB0: .data size 0x508, 1 refs from screen_effect.c (own data block)
typedef struct {
    f32 unk_0;  // 1 loads, 0 stores
    u8 pad_4[0x504];
} Obj_1_data_1DFB0;
extern Obj_1_data_1DFB0 lbl_1_data_1DFB0;

// lbl_1_data_1E5C0: .data size 0x34, 1 refs from screen_effect.c (own data block)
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

// lbl_1_data_1E4B8: .data size 0xA0, 1 refs from screen_effect.c (own data block)
extern u8 lbl_1_data_1E4B8[0xA0];

// jumptable_1_data_1DB04: .data size 0x98, 1 refs from screen_effect.c (own data block)
extern u8 jumptable_1_data_1DB04[0x98];

// lbl_1_data_1DC80: .data size 0x48, 1 refs from screen_effect.c (own data block)
extern u8 lbl_1_data_1DC80[0x48];

// jumptable_1_data_1DCC8: .data size 0x28, 1 refs from screen_effect.c (own data block)
extern u8 jumptable_1_data_1DCC8[0x28];

#endif  // REL_MAIN_REL_SCREEN_EFFECT_H

#ifndef SCREEN_EFFECT_B_C_PROLOGUE
/* The model-list table fn_1_1384C walks (Fn1_1384C_List **, ended by a null entry): every field is one entry, so d is
 * pointer-wide too, or its walk reads d and the padding after it as one pointer. */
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

#pragma opt_common_subs off
#pragma opt_propagation off
/* Every object is named: retail defines lbl_1_bss_6D600/6D601, 6D770, 6D774, 6D778, 6D798 and 6D79C as separate objects, and
 * a view of one of them over the rest (a struct at lbl_1_bss_6D600 running to 0x19C) makes MWCC schedule the accesses differently. */
#define fn_1_7ACDC_loaded() lbl_1_bss_6D601
#define fn_1_7ACDC_textures() (*(void **)&lbl_1_bss_6D770)
#define fn_1_7ACDC_maps() (*(MapList **)&lbl_1_bss_6D774)
#define fn_1_7ACDC_map() (*(void **)&lbl_1_bss_6D778)
/* data is the model's 32-bit handle in the loaded file; elsewhere the map head is a host pointer */
#define fn_1_7ACDC_name(n) ((const u8 *)FZGX_MMU_ADDR(n))
#define fn_1_7ACDC_set_map(v) (fn_1_7ACDC_map() = (void *)FZGX_MMU_ADDR(v))
#define fn_1_7ACDC_texture_size() lbl_1_bss_6D798
#define fn_1_7ACDC_map_size() lbl_1_bss_6D79C
static inline void fn_1_7ACDC_find_map(MapList *maps) {
    s32 off;
    s32 i;
    for (i = 0, off = 0; i < maps->count; off += sizeof(struct MapEntry), i++) {
        const u8 *name = fn_1_7ACDC_name(((struct MapEntry *)((u8 *)maps->entries + off))->name);
        if (name[0] == 'C' && name[3] == '_' && name[4] == 'M' &&
            name[5] == 'A' && name[6] == 'P' && name[7] == 0) {
            fn_1_7ACDC_set_map(maps->entries[i].data);
            return;
        }
    }
}
void fn_1_7ACDC(u32 course)
{
    s32 i;
    Obj_1_bss_3BE4_Target *dest;
    CourseState *control = (CourseState *)&lbl_1_data_1DFA4;
    Obj_1_bss_3BE0_Target **manager = &lbl_1_bss_3BE0;
    MapList *maps;
    u32 previous_course;
    u32 saved;
    LoadArgs args = {0, 0, 0, 0};
    char texture_file[32];
    char file[32];
    char * lab_t0;
    void * lab_t0_;
    MapList * tmp_call11;
    void * lab_t1;
    previous_course = control->course;
{
    u32 course_local = course;
    if (previous_course != course_local) {
        fn_1_9A864();
        if (!fn_1_7B074()) {
            if (fn_1_7ACDC_textures() || fn_1_7ACDC_maps()) {
                fn_8006FDEC();
            }
            if (fn_1_7ACDC_textures()) {
                lab_t0_ = fn_1_7ACDC_textures();
                fn_80071718(lab_t0_);
                fn_1_7ACDC_textures() = 0;
            }
            if (fn_1_7ACDC_maps()) {
                fn_800711A8(fn_1_7ACDC_maps());
                fn_1_7ACDC_maps() = 0;
            }
        }
        fn_1_14CB4();
        fn_1_FA84();
        control->course = -1;
        if (!fn_1_7B074()) {
            sprintf((lab_t0 = texture_file), "%sst%02d.tpl.lz", "stage/", course_local);
            sprintf((file), "%sst%02d.gma.lz", "stage/", course_local);
            lab_t1 = fn_1_D3A4C(texture_file);
            fn_1_7ACDC_textures() = lab_t1;
            fn_1_7ACDC_texture_size() = fn_80077D40(lab_t1);
            tmp_call11 = fn_1_D3768(file, fn_1_7ACDC_textures());
            fn_1_7ACDC_maps() = tmp_call11;
            fn_1_7ACDC_map_size() = fn_80077BD4(tmp_call11);
        }
        fn_1_13B98(course_local, 1);
        fn_1_F6A8();
    }
    if (!fn_1_7ACDC_loaded()) {
        fn_1_9AABC(course_local);
    }
    args.a = (uptr)&fn_1_7ACDC_maps();
    args.b = (uptr)&lbl_1_bss_38460[2];
    if (!fn_1_7ACDC_loaded()) {
        args.c = (uptr)&lbl_1_bss_384B4;
    }
    fn_1_1384C(&args);
    manager = &lbl_1_bss_3BE0;
    i = 0;
    control->course = course_local;
}
{
    Obj_1_bss_3BE4_Target **dest_base = &lbl_1_bss_3BE4;
    ColiObject *source;
    fn_1_7ACDC_loaded() = i;
#ifndef __MWERKS__
    if (COLI_HDR == NULL) {  /* host only: no course collision data (a stage that reuses a screen-effect set without a fn_1_13B98 load); retail reads low memory and sees no objects */
        goto fn_1_7ACDC_no_objects;
    }
#endif
    source = COLI_HDR->objects;
    dest = *dest_base;
    for (; i < (s32)(*manager)->unk_18; i++, source++, dest++) {
        saved = dest->unk_9C;
        fn_80008BEC(dest, 0, 0xA0);
        dest->unk_9C = saved;
        dest->unk_8 = source->x;
        dest->unk_C = source->y;
        dest->unk_10 = source->z;
        dest->unk_14 = source->x - source->ox;
        dest->unk_18 = source->y - source->oy;
        dest->unk_1C = source->z - source->oz;
        dest->unk_20 = source->rx;
        dest->unk_22 = source->ry;
        dest->unk_24 = source->rz;
        dest->unk_26 = source->rx;
        dest->unk_28 = source->ry;
        dest->unk_2A = source->rz;
        lbl_8006D758();
        lbl_8006DB74(dest->pad_2C);
        lbl_8006E0C8(&source->ox);
        lbl_8006DB74(dest->pad_2C + 0x30);
        if (source->extra) {
            dest->unk_98 = source->extra->unk_C;
        }
        dest->unk_0 |= source->flags;
}
    }
#ifndef __MWERKS__
fn_1_7ACDC_no_objects:
#endif
    fn_1_79948();
    fn_1_7ACDC_map() = 0;
    if (control->course >= 0 && (maps = fn_1_7ACDC_maps()) != 0) {
        fn_1_7ACDC_find_map(maps);
    }
    fn_1_9A1E8();
    lbl_1_data_1DFA4.unk_4 = 0;
}
#pragma opt_common_subs reset
#pragma opt_propagation reset
/* fzgx:end fn_1_7ACDC */

/* fzgx:begin fn_1_7B054 */
// Return the current screen effect value.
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

/* fzgx:begin fn_1_7B084 */
void fn_1_7B084(int object, int value) {
    char text_a[32];
    char text_b[32];

    sprintf(text_a, "%sst%02d.tpl.lz", "stage/", object);
    sprintf(text_b, "%sst%02d.gma.lz", "stage/", object);
    if (value == 0) {
        fn_1_465D0(text_a, 1);
        fn_1_465D0(text_b, 1);
        fn_1_14D5C(object, 0);
    } else {
        fn_1_465D0(text_a, 2);
        fn_1_465D0(text_b, 2);
        fn_1_14D5C(object, 1);
    }
    fn_1_46EA8(value);
    fn_1_12620(object);
    sprintf(text_a, "enemy_line/line%02d.bin", object);
    fn_1_465D0(text_a, 1);
    fn_1_46EA8(0);
}
/* fzgx:end fn_1_7B084 */

/* fzgx:begin fn_1_7B184 */
void fn_1_7B184(s32 arg) {
    char buf_48[0x20];
    char buf_28[0x20];
    char buf_08[0x20];

    sprintf(buf_48, "%sst%02d.tpl.lz", "stage/", arg);
    sprintf(buf_28, "%sst%02d.gma.lz", "stage/", arg);
    sprintf(buf_08, "stage/COLI_COURSE%02d.lz", arg);

    fn_1_46DC4((sptr)buf_48);
    fn_1_46DC4((sptr)buf_28);
    fn_1_46DC4((sptr)buf_08);
}
/* fzgx:end fn_1_7B184 */

/* fzgx:begin fn_1_7B218 */
void fn_1_7B218(s32 enabled) {
    char text_a[0x20];
    char text_b[0x20];
    s32 i;
    s16 index;

    i = 0;
    do {
        index = (s16)fn_1_12EF24(lbl_1_bss_8B3A0.unk_8C, i);
        if (index >= 0) {
            sprintf(text_a, "%sselst%02d.tpl.lz", "stage/", index);
            sprintf(text_b, "%sselst%02d.gma.lz", "stage/", index);
            if (enabled == 0) {
                fn_1_465D0(text_a, 1);
                fn_1_465D0(text_b, 1);
            } else {
                fn_1_465D0(text_a, 2);
                fn_1_465D0(text_b, 2);
            }
        }
        i++;
    } while (i < 6);
}
/* fzgx:end fn_1_7B218 */

/* fzgx:begin fn_1_7B2E8 */
typedef struct {
    f32 unk_0;
    u32 unk_4;
    s16 unk_8;
} fn_1_7B2E8_State;

/* the retail TU's .bss objects this function uses, at their retail offsets, so MWCC addresses them off one
 * section base; the fzgx_pool_gap_ object spans the retail objects in between, which this function does not touch.
 * The .bss, .rodata and .data primers below must come in that order: it sets which section base MWCC keeps in
 * which saved register. */


/* the retail TU's .data objects this function uses, at their retail offsets, so MWCC addresses them and the
 * string literals after them off one section base; the gaps span retail objects this function does not touch */

void fn_1_7B2E8(u32 course) {
    char text_a[0x20];
    char text_b[0x20];

    if (lbl_1_data_1DFA4.unk_8 != course) {
        fn_1_7B4C0();
        sprintf(text_a, "%sselst%02d.tpl.lz", "stage/", course);
        sprintf(text_b, "%sselst%02d.gma.lz", "stage/", course);
        lbl_1_bss_6D770 = (uptr)fn_1_D38C4(text_a);
        lbl_1_bss_6D774 = (uptr)fn_1_D35D4(text_b, (void *)lbl_1_bss_6D770);
    }
    if (lbl_1_bss_6D770 != 0 && lbl_1_bss_6D774 != 0) {
        fn_1_7B2E8_bounds();
    }
    lbl_1_data_1DFA4.unk_8 = course;
}
/* fzgx:end fn_1_7B2E8 */

/* fzgx:begin fn_1_7B4C0 */
char lbl_1_data_1E544[] = "FC";
char lbl_1_data_1E548[] = "ROAD_MDL_NOCOLI";

// Releases active screen effects and resets the effect state.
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

/* fzgx:begin fn_1_7B558 */
typedef struct fn_1_7B558_List {
    u32 count;
    u32 pad_4;
    struct {
        u32 model; /* 32-bit handle, see FZGX_MMU_ADDR */
        u32 name;  /* 32-bit handle */
    } *entries;
} fn_1_7B558_List;

/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */

typedef struct fn_1_7B558_Camera {
    u8 pad_0[0xD4];
    fn_1_7B558_Vec3 dir;
} fn_1_7B558_Camera;

extern struct { fn_1_7B558_Camera *cam; } lbl_801A66CC;

/* Plain static helper expanded by -inline auto (the out-of-line copy is stripped): retail pools 63.0f and the four colour literals before
 * 427.0f, the first literal of fn_1_7B558's own text, which only a function defined above it does. */
static void fn_1_7B558_models(sptr arg1) {
    struct { s32 value; s32 offset; } i;
    f32 alpha;
    void *model;
    /* Not read by any code. Kept as in the retail data order: retail's .rodata holds the image of this initialised local (16 zero bytes, then
     * the colour 0x00403AFF) after the LoadArgs image and before 63.0f, which puts its owner in a function defined above fn_1_7B558. */
    struct { f32 unk_0[4]; u8 r, g, b, a; } unread_image = {{0.0f, 0.0f, 0.0f, 0.0f}, 0x00, 0x40, 0x3A, 0xFF};
    alpha = 1.0f;
    if (lbl_1_data_1DFA4.unk_8 != -1) {
        if (arg1 == 0) {
            alpha = (lbl_1_bss_6D7A0 & 0x3F) / 63.0f;
        }
        mathutil_mtxA_rotate_y((s16)(lbl_1_bss_6D7A0 + 0x4000));
        lbl_8006E0B4(-lbl_1_bss_6D77C[0], -lbl_1_bss_6D77C[1], -lbl_1_bss_6D77C[2]);
        fn_1_55FF0(alpha);
        fn_80072558();
        for (i.value = 0, i.offset = 0; i.value < ((fn_1_7B558_List *)lbl_1_bss_6D774)->count; i.offset += 8, i.value++) {
            model = (void *)FZGX_MMU_ADDR(*(u32 *)((u8 *)((fn_1_7B558_List *)lbl_1_bss_6D774)->entries + i.offset));
            if (lbl_1_bss_960 == 5) {
                if (strstr((char *)FZGX_MMU_ADDR(*(u32 *)((u8 *)((fn_1_7B558_List *)lbl_1_bss_6D774)->entries + i.offset + 4)), "GRID") == 0) {
                    fn_1_5621C(0.9960784316062927f, 0.800000011920929f, 0.9411764740943909f, 0.8999999761581421f);
                    fn_1_556B8(model);
                    fn_1_5621C(1.0f, 1.0f, 1.0f, 1.0f);
                }
            } else {
                fn_1_556B8(model);
            }
        }
    }
}

void fn_1_7B558(s32 arg0, sptr arg1, u32 x, u32 y, u32 w, u32 h, f32 scale) {
    f32 mtx[3][4];
    f32 viewport[6];
    fn_1_7B558_Vec3 at;
    fn_1_7B558_Vec3 eye;
    u32 sx;
    u32 sy;
    u32 sw;
    u32 sh;
    s32 angle;
    f32 radius;
    f32 fov;
    f32 dist;
    void *model;

#if VERSION != VERSION_JPN /* GFZJ01 has no wide-screen squeeze here */
    if (fn_1_A5DC4() != 0) {
        x = __cvt_fp2unsigned(320.0f - (320.0f * (320.0f - x)) / 427.0f);
        w = __cvt_fp2unsigned((640.0f * w) / 854.0f);
    }
#endif
    if (lbl_1_bss_6D770 == 0 || lbl_1_bss_6D774 == 0) {
        return;
    }
    if (arg1 != 0) {
        lbl_1_bss_6D7A0 = (lbl_801A66A0 & 0x1FF) << 7;
    } else if ((lbl_1_bss_6D7A0 & 0x3F) == 0) {
        lbl_1_bss_6D7A0 = 1;
    } else if ((lbl_1_bss_6D7A0 & 0x3F) < 63) {
        lbl_1_bss_6D7A0 = lbl_1_bss_6D7A0 + 1;
    }
    lbl_8006DD14(((Cam_801A6D00 *)lbl_801A6D00)->mtx, mtx);
    fn_80038F10(viewport);
    GXGetScissor(&sx, &sy, &sw, &sh);
    fn_1_A71CC();
    fn_1_550A8();
    angle = (s16)lbl_1_bss_6D7A0 + 0x4000;
    eye.x = 0.0f;
    eye.y = lbl_8006D188((8192.0f + FZGX_FMULS(4096.0f, lbl_8006D188(angle))));
    eye.z = lbl_8006D188((16384.0f + (8192.0f + FZGX_FMULS(4096.0f, lbl_8006D188(angle)))));
    radius = lbl_1_bss_6D77C[3];
    at.x = 0.0f;
    at.y = 0.0f;
    at.z = 0.0f;
    fn_1_A7024(55.0f, 1.2f, 0.1f, 90000.0f);
    fn_80038EEC(x, y, w, h, 0.0f, 1.0f);
    fn_80074188(x, y, w, h);
    fov = 5006.22216796875f;
    dist = (scale * radius) / lbl_8006D21C(fov);
    psvec_sub(&eye, &at, &lbl_801A66CC.cam->dir);
    lbl_8006D668(&lbl_801A66CC.cam->dir);
    psvec_scale_add(&at, &lbl_801A66CC.cam->dir, dist, &eye);
    fn_8006F120((Vec3 *)&eye, (Vec3 *)&at);
    lbl_8006DCDC();
    if (arg0 != 0) {
        fn_1_F7870(&lbl_1_data_1E5C0);
    }
    fn_1_7B558_models(arg1);
    fn_1_550E0();
    fn_1_A722C();
    fn_80074188(sx, sy, sw, sh);
    fn_80038EEC(viewport[0], viewport[1], viewport[2], viewport[3], viewport[4], viewport[5]);
    lbl_8006DD14(mtx, ((Cam_801A6D00 *)lbl_801A6D00)->mtx);
}
/* fzgx:end fn_1_7B558 */
