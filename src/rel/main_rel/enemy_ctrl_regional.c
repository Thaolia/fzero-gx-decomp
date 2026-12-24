/* Previously matched Japan/PAL units of enemy_ctrl.c, retained until that TU matches those releases as one unit. */

/* fzgx:begin fn_1_C40A0 noprologue */
#ifdef __MWERKS__   /* r900: retail JP == USA for this function; the port takes the audited USA text */
#include "types.h"
#include "rel/main_rel/globals.h"
#ifndef __MWERKS__
#include "rel/main_rel/game_mode.h"     /* host: lbl_1_bss_960 is a member of game_mode_state */
#endif

extern u32 lbl_1_data_3D230;

/* memcard.c's .rodata (retail lbl_1_rodata_5168 onwards) is addressed from one
 * section base, so its tables are defined here in retail order. */
typedef struct {
    u8 unk_0;
    u8 unk_1;
    u8 unk_2;
    u8 unk_3;
    u8 unk_4;
    u8 unk_5;
    u8 unk_6;
    u8 unk_7;
} MemcardRodataA;

typedef struct {
    u8 unk_0;
    u8 unk_1;
    u8 unk_2;
    u8 unk_3;
    u32 unk_4;
    u32 unk_8;
} MemcardRodataB;

#define FLAGS(x) (x)

#ifdef __MWERKS__
static const MemcardRodataA fn_1_C40A0__fzgx_pool_lbl_1_rodata_5168_a[8] = {
    { 0x62, 0x55, 0x2D, 0x46, 0x64, 0x64, 0x0A, 0x00 },
    { 0x64, 0x5A, 0x32, 0x50, 0x6E, 0x6E, 0x14, 0x05 },
    { 0x66, 0x5E, 0x3C, 0x5A, 0x7D, 0x7D, 0x23, 0x14 },
    { 0x67, 0x60, 0x46, 0x64, 0x87, 0x87, 0x37, 0x1E },
    { 0x64, 0x64, 0x64, 0x64, 0x64, 0x64, 0x64, 0x64 },
    { 0x66, 0x5F, 0x32, 0x50, 0x82, 0x82, 0x1E, 0x0A },
    { 0x69, 0x64, 0x41, 0x5A, 0x8C, 0x8C, 0x28, 0x14 },
    { 0x6C, 0x66, 0x4B, 0x64, 0x96, 0x96, 0x32, 0x28 },
};
#else
extern const u8 lbl_1_rodata_5168[];
#define fn_1_C40A0__fzgx_pool_lbl_1_rodata_5168_a ((const MemcardRodataA *)lbl_1_rodata_5168)
#endif

#ifdef __MWERKS__
static const MemcardRodataB fn_1_C40A0__fzgx_pool_lbl_1_rodata_5168_b[41] = {
    { 0x02, 0x4B, 0x46, 0x4B, 0x00196400, FLAGS(0x80000000) },
    { 0x01, 0x50, 0x5A, 0x4B, 0x001E6400, FLAGS(0x80000000) },
    { 0x02, 0x46, 0x64, 0x50, 0x001E6400, FLAGS(0x80000000) },
    { 0x03, 0x50, 0x5F, 0x55, 0x14196400, FLAGS(0x80000000) },
    { 0x00, 0x55, 0x5A, 0x5A, 0x50196400, FLAGS(0x20000000) },
    { 0x01, 0x64, 0x55, 0x5F, 0x500A6400, FLAGS(0x80000000) },
    { 0x00, 0x64, 0x64, 0x64, 0x00196400, FLAGS(0x40000000) },
    { 0x03, 0x46, 0x5A, 0x5F, 0x001E6400, FLAGS(0x80000000) },
    { 0x02, 0x5A, 0x5A, 0x5F, 0x00146400, FLAGS(0x20000000) },
    { 0x03, 0x4B, 0x55, 0x50, 0x001E6400, FLAGS(0x80000000) },
    { 0x01, 0x50, 0x50, 0x46, 0x001E6400, FLAGS(0x80000000) },
    { 0x03, 0x5A, 0x5F, 0x4B, 0x001E6400, FLAGS(0x80000000) },
    { 0x01, 0x46, 0x64, 0x50, 0x00196400, FLAGS(0x80000000) },
    { 0x02, 0x50, 0x5F, 0x55, 0x001E6400, FLAGS(0x80000000) },
    { 0x01, 0x4B, 0x5A, 0x5A, 0x14236400, FLAGS(0x80000000) },
    { 0x00, 0x64, 0x55, 0x5F, 0x001E6400, FLAGS(0x80000000) },
    { 0x02, 0x5A, 0x64, 0x5A, 0x001E6400, FLAGS(0x80000000) },
    { 0x03, 0x4B, 0x50, 0x5F, 0x001E6400, FLAGS(0x10000000) },
    { 0x00, 0x50, 0x50, 0x5A, 0x00196400, FLAGS(0x80000000) },
    { 0x02, 0x4B, 0x55, 0x50, 0x001E6400, FLAGS(0x80000000) },
    { 0x00, 0x5A, 0x5F, 0x4B, 0x001E6400, FLAGS(0x80000000) },
    { 0x03, 0x64, 0x64, 0x46, 0x00146400, FLAGS(0x80000000) },
    { 0x02, 0x46, 0x50, 0x50, 0x001E6400, FLAGS(0x80000000) },
    { 0x00, 0x50, 0x5F, 0x55, 0x321E6400, FLAGS(0x80000000) },
    { 0x01, 0x4B, 0x5A, 0x5A, 0x501E6400, FLAGS(0x80000000) },
    { 0x01, 0x5A, 0x55, 0x5F, 0x001E6400, FLAGS(0x80000000) },
    { 0x02, 0x50, 0x50, 0x5A, 0x001E6400, FLAGS(0x80000000) },
    { 0x02, 0x46, 0x50, 0x5F, 0x001E6400, FLAGS(0x80000000) },
    { 0x03, 0x50, 0x50, 0x5A, 0x001E6400, FLAGS(0x80000000) },
    { 0x00, 0x50, 0x46, 0x5F, 0x500F6400, FLAGS(0x40000000) },
    { 0x00, 0x64, 0x64, 0x50, 0x500F6400, FLAGS(0x40000000) },
    { 0x00, 0x64, 0x64, 0x5A, 0x50146400, FLAGS(0x80000000) },
    { 0x01, 0x46, 0x64, 0x50, 0x001E6400, FLAGS(0x80000000) },
    { 0x00, 0x50, 0x55, 0x55, 0x001E6400, FLAGS(0x80000000) },
    { 0x03, 0x4B, 0x5A, 0x5A, 0x001E6400, FLAGS(0x80000000) },
    { 0x00, 0x64, 0x5F, 0x5F, 0x001E6400, FLAGS(0x80000000) },
    { 0x01, 0x50, 0x50, 0x5A, 0x001E6400, FLAGS(0x80000000) },
    { 0x01, 0x46, 0x5A, 0x5F, 0x001E6400, FLAGS(0x80000000) },
    { 0x03, 0x50, 0x50, 0x5A, 0x001E6400, FLAGS(0x80000000) },
    { 0x00, 0x4B, 0x55, 0x50, 0x001E6400, FLAGS(0x80000000) },
    { 0x02, 0x5F, 0x64, 0x5F, 0x001E6400, FLAGS(0x80000000) },
};
#else
extern const u8 lbl_1_rodata_51A8[];
#define fn_1_C40A0__fzgx_pool_lbl_1_rodata_5168_b ((const MemcardRodataB *)lbl_1_rodata_51A8)
#endif

/* retail .rodata 0x5394..0x57F8: float tables used by other memcard.c functions */
#ifdef __MWERKS__
static const u32 fn_1_C40A0__fzgx_pool_lbl_1_rodata_5394_tail[281] = {
    0x44E10000, 0x44ED8000, 0x452F0000, 0x454BC000, 0x45674000, 0x456D8000, 0x45834000, 0x4585C000,
    0x4592E000, 0x45A8C000, 0x45BB8000, 0x45F96000, 0xBF800000, 0xBF800000,
    0x44110000, 0x44480000, 0x45098000, 0x45354000, 0x457A0000, 0x458CA000, 0x45B54000, 0x45D16000,
    0x45FA0000, 0x4607F000, 0x464E4000, 0x4668D000, 0x466D8000, 0x46716800, 0xBF800000, 0xBF800000,
    0x45B22000, 0x45CB2000, 0x4636D000, 0x46403000, 0xBF800000, 0xBF800000,
    0x459DD000, 0x45A0F000, 0x45B54000, 0x45B86000, 0xBF800000, 0xBF800000,
    0x3F800000, 0x43C80000, 0x45674000, 0x45992000, 0x45D16000, 0x45F0A000, 0x46002000, 0x4607F000,
    0x460CA000, 0x46115000, 0x467D2000, 0x468A4800, 0xBF800000, 0xBF800000,
    0x44ED8000, 0x45322000, 0x4625A000, 0x46354000, 0x4644E000, 0x46610000, 0xBF800000, 0xBF800000,
    0x3F800000, 0x44278000, 0x45C1C000, 0x45CB2000, 0x45DAC000, 0x45E42000, 0x45F3C000, 0x45FD2000,
    0x46435000, 0x465DE000, 0x46610000, 0x466E4800, 0xBF800000, 0xBF800000,
    0x44BB8000, 0x44ED8000, 0x452F0000, 0x454E4000, 0x45A28000, 0x45AD7000, 0x45D16000, 0x45D48000,
    0xBF800000, 0xBF800000,
    0x42480000, 0x43FA0000, 0x46787000, 0x46866000, 0xBF800000, 0xBF800000,
    0x45610000, 0x4573C000, 0xBF800000, 0xBF800000,
    0x464E9000, 0x4654F800, 0xBF800000, 0xBF800000,
    0x43DC0000, 0x444A8000, 0x44D70000, 0x4507A000, 0x45412000, 0x45D39000, 0x460B1000, 0x4628C000,
    0x4639C800, 0x4642D800, 0x46816000, 0x46834000, 0x46898000, 0x468FC000, 0xBF800000, 0xBF800000,
    0x432F0000, 0x43D70000, 0x45A28000, 0x45A8C000, 0x461DD000, 0x4620F000, 0x46487800, 0x466A6000,
    0x46802000, 0x4681B000, 0x469E9800, 0x46A02800, 0xBF800000, 0xBF800000,
    0x44048000, 0x444D4000, 0x450FC000, 0x451C4000, 0x454DA000, 0x455AC000, 0x45A2D000, 0x45AA5000,
    0x45A2D000, 0x45AD7000, 0x45B86000, 0x45BF9000, 0x45CF3000, 0x45D66000, 0x45F0F000, 0x45F5F000,
    0x45FDC000, 0x46034000, 0x46075000, 0x460A4800, 0x4616A000, 0x46199800, 0x46200000, 0x4622F800,
    0x46296000, 0x462C5800, 0x4644E000, 0x465AC000, 0x466D8000, 0x46775800, 0xBF800000, 0xBF800000,
    0x44BB8000, 0x44D48000, 0xBF800000, 0xBF800000,
    0x43A00000, 0x44F78000, 0x45098000, 0x45462000, 0x45778000, 0x45816000, 0x458DE000, 0x45AE6000,
    0x45D2A000, 0x45D7A000, 0x45E6F000, 0x4605E800, 0x46315800, 0x46412000, 0x4661C800, 0x466EC000,
    0x468C3C00, 0x468DA400, 0xBF800000, 0xBF800000,
    0x45802000, 0x45857000, 0x459F6000, 0x45A28000, 0x45B54000, 0x45BB8000, 0x45D61000, 0x45D93000,
    0x4601B000, 0x4604A800, 0x460B1000, 0x460CA000, 0x46115000, 0x4612E000, 0x46234800, 0x46255000,
    0x462BB800, 0x462DC000, 0x46383800, 0x4639C800, 0xBF800000, 0xBF800000,
    0x44688000, 0x44960000, 0x45610000, 0x45CE4000, 0x46002000, 0x46115000, 0x4636D000, 0x463B8000,
    0x4694D400, 0x469D0800, 0xBF800000, 0xBF800000,
    0x43480000, 0x43FA0000, 0x45DAC000, 0x45E10000, 0xBF800000, 0xBF800000,
    0x3C23D70A, 0x42480000, 0x45EA6000, 0x45FA0000, 0x460B1000, 0x46160000, 0x46593000, 0x465C5000,
    0x46642000, 0x466A6000, 0xBF800000, 0xBF800000,
    0x44960000, 0x44E74000, 0x455AC000, 0x457A0000, 0x45C80000, 0x45DE8000, 0x45F0A000, 0x45FD2000,
    0x4612E000, 0x46250000, 0x463D1000, 0x46435000, 0x46499000, 0x46548000, 0x466A6000, 0x466F1000,
    0xBF800000, 0xBF800000,
    0x45898000, 0x4592E000, 0x45E42000, 0x45F0A000, 0x46034000, 0x4604D000, 0x46034000, 0x4604D000,
    0x463D1000, 0x4644E000, 0x46629000, 0x46723000, 0x46898000, 0x468D6800, 0x46A28000, 0x46A4D800,
    0xBF800000, 0xBF800000,
    0x00000000, 0x00000000, 0x00000000, 0x46FFFE00, 0x00000000,
};
#endif

#ifdef __MWERKS__
/* Pool primer: fixes the first-use order of the TU's shared double literals. */
#pragma section RX ".fzgxpool"
__declspec(section ".fzgxpool") f64 fzgx_pool_primer_0(f64 x) { return x * 0.01; }
__declspec(section ".fzgxpool") f64 fzgx_pool_primer_1(u32 x) { return (f64)x; }
__declspec(section ".fzgxpool") void fzgx_pool_primer_2(f64 *out)
{
    out[0] = 0.00390625;
    out[1] = -1.0;
    out[2] = 1.0;
    out[3] = 0.5;
}
__declspec(section ".fzgxpool") f64 fzgx_pool_primer_3(s32 x) { return (f64)x; }
__declspec(section ".fzgxpool") u32 fzgx_pool_primer_4(s32 i) { return fn_1_C40A0__fzgx_pool_lbl_1_rodata_5394_tail[i]; }
#endif

#ifndef FZGX_TYPEDEF_CpuLevel
#define FZGX_TYPEDEF_CpuLevel
typedef struct {
    u8 unk_0;
    u8 unk_1;
    u8 unk_2;
    u8 unk_3;
    f32 unk_4;
    f32 unk_8;
    f32 unk_C;
    f32 unk_10;
    f32 unk_14;
    f32 unk_18;
    f32 unk_1C;
    f32 unk_20;
} CpuLevel;
#endif
#ifndef FZGX_TYPEDEF_CpuPairs
#define FZGX_TYPEDEF_CpuPairs
typedef struct {
    u32 unk_0[30];
    u32 unk_78[30];
    u32 unk_F0[30];
    u32 unk_168[30];
    u8 unk_1E0[30];
    u8 unk_1FE[30];
} CpuPairs;
#endif

extern CpuLevel lbl_1_bss_7AC64;
extern CpuPairs *lbl_1_bss_7AC50;

#ifndef FZGX_TYPEDEF_CpuBlock
#define FZGX_TYPEDEF_CpuBlock
typedef struct {
    u32 flags;
    f32 steer;
    f32 unk_8;
    f32 throttle;
    f32 unk_10;
    f32 unk_14;
    f32 target;
    f32 lateral;
    f32 prev_lateral;
    f32 unk_24;
    u8 state;
    u8 next_state;
    u8 rival;
    u8 zone;
    u8 state_timer;
    u8 unk_2D;
    u8 unk_2E;
    u8 timer;
    u8 blink;
    u8 lane;
    u8 pad_32;
    u8 unk_33;
    u8 unk_34;
    u8 spin_timer;
    u8 zone_type;
    u8 start_delay;
    u8 param;
    u8 cooldown;
    u8 unk_3A;
    u8 pad_3B;
    u32 unk_3C;
    u8 pad_40[4];
    f32 last_pos;
} CpuBlock;
#endif
#include "fzgx_layout.h"
#ifndef FZGX_TYPEDEF_Machine
#define FZGX_TYPEDEF_Machine
typedef struct {
    u32 flags;
    s16 id;
    u8 pad_6[0x16];
    f32 unk_1C;
    u8 pad_20[0x5C];
    f32 pos[3];
    u8 pad_88[0x64];
    f32 mtx[3][4];
    u8 pad_11C[0x60];
    f32 unk_17C;
    u8 pad_180[4];
    f32 speed;
    u8 pad_188[2];
    u8 unk_18A;
    u8 pad_18B[0x31];
    f32 unk_1BC[3];
    u8 pad_1C8[0x2BC];
    CpuBlock *ai;
#if FZGX_RETAIL_LAYOUT
    u8 pad_488[0x620 - 0x488];
#else
    u8 pad_490[0x640 - 0x490]; /* CarBody's size when pointers are 8 bytes */
#endif
} Machine;
#endif

extern u32 fn_1_F47AC(void);
extern u8 fn_1_86624(void);
extern u32 fn_800793D4(u8 *, u32, u32);

void fn_1_C40A0(Machine *racer)
{
    CpuBlock *sub;
    s32 offset;
    u32 i;
    u8 kind;
    s32 count;

    lbl_1_data_3D230 = fn_1_F47AC();
    fn_800793D4((u8 *)lbl_1_bss_7AC50, 0, 0x21C);
    if (lbl_1_bss_960 == 9) {
        return;
    }
    count = (s8)fn_1_86624();
    offset = lbl_1_bss_7AC64.unk_1 % 4;
    for (i = 0; i < count; i++) {
        if (racer->flags & 0x04000000) {
            sub = racer->ai;
            if ((((u32 *)fn_1_C40A0__fzgx_pool_lbl_1_rodata_5168_b)[sub->param * 3 + 2] >> 30) & 1) {
                sub->lane = *((const u8 *)fn_1_C40A0__fzgx_pool_lbl_1_rodata_5168_b + sub->param * sizeof(MemcardRodataB));
            } else {
                sub->lane = (offset + *((const u8 *)fn_1_C40A0__fzgx_pool_lbl_1_rodata_5168_b + sub->param * sizeof(MemcardRodataB))) & 3;
            }
        }
        racer++;
    }
    switch (lbl_1_bss_7AC64.unk_1) {
    case 1:
        kind = lbl_1_bss_7AC64.unk_0;
        if (kind == 2 || kind == 3) {
            lbl_1_bss_7AC64.unk_1C = 1.2 * (0.01 * fn_1_C40A0__fzgx_pool_lbl_1_rodata_5168_a[kind].unk_6);
            lbl_1_bss_7AC64.unk_4 = 1.1 * (0.01 * fn_1_C40A0__fzgx_pool_lbl_1_rodata_5168_a[lbl_1_bss_7AC64.unk_0].unk_0);
            lbl_1_bss_7AC64.unk_8 = 1.05 * (0.01 * fn_1_C40A0__fzgx_pool_lbl_1_rodata_5168_a[lbl_1_bss_7AC64.unk_0].unk_1);
            lbl_1_bss_7AC64.unk_C = 1.025 * (0.01 * fn_1_C40A0__fzgx_pool_lbl_1_rodata_5168_a[lbl_1_bss_7AC64.unk_0].unk_2);
        }
        break;
    case 0x10:
        kind = lbl_1_bss_7AC64.unk_0;
        if (kind == 2 || kind == 3) {
            lbl_1_bss_7AC64.unk_1C = 1.1 * (0.01 * fn_1_C40A0__fzgx_pool_lbl_1_rodata_5168_a[kind].unk_6);
        }
        break;
    }
}
#undef FLAGS
#endif
/* fzgx:end fn_1_C40A0 */
