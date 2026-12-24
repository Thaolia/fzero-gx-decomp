/* The Japanese result captions of winning (GFZJ01 fn_15_5460 and fn_15_5730). The Japanese build has one language:
 * the cup and the class are part of fixed literals, where the other builds format them from per-language tables. */
#include "types.h"
#include "font.h"

extern const FontDrawPacket lbl_1_rodata_26F8;
extern u8 lbl_15_bss_35;
extern void fn_1_49410(void);
extern void fn_1_494DC(s16);
extern void fn_1_4955C(f32, f32);
extern void fn_1_49590(f32);
extern void fn_1_495A0(f32);
extern void fn_1_495B0(u32);
extern void fn_1_495C8(u8);
extern void fn_1_496FC(f32, f32);
extern void fn_1_52070(u32);
extern void fn_1_520A0(void);
extern void fn_1_520CC(void);
extern void fn_1_141360(u8, s32, s32, s32, f32, f32);

#ifdef __MWERKS__
/* retail .data up to the captions, so that the literals stand at their retail offsets; MWCC takes the data base into
 * r31 (the rodata base into r30), as retail does, only when the gap is at least three referenced objects */
u8 winning_jp_data_0[0x1A4] = {1};
u8 winning_jp_data_1[0x200] = {1};
u8 winning_jp_data_2[0x8E0 - 0x3A4] = {1};
#endif

/* retail .rodata 0x0-0x1BB ahead of the constants of these two functions, so that theirs stand at their offsets */
#ifdef __MWERKS__
#pragma section code_type ".fzgxpool"
/* the .data objects are referenced ahead of the .rodata words: retail .data order */
__declspec(section ".fzgxpool") static void result_captions_data_prime(void) { volatile u8 s; s = winning_jp_data_0[0]; s = winning_jp_data_1[0]; s = winning_jp_data_2[0]; }  /* fzgx-allow: S2 layout primer sink */
__declspec(section ".fzgxpool") static void result_captions_prime_0(void) { volatile f32 s; s = 0.0f; }  /* fzgx-allow: S2 pool primer sink */
static const u32 result_captions_rodata_4[] = {0x00FF00FF, 0x808080FF, 0xFFFFFFFF, 0xC3ACEF3B, 0x43FC728F, 0x44241408, 0xC3AD35A2, 0x43FE58B4, 0x44243FBE, 0x00000000, 0x3F800000, 0x00000000, 0xC3ACEF3B, 0x43FC728F, 0x44241408, 0xC3AD35A2, 0x43FE58B4, 0x44243FBE, 0x00000000, 0x3F800000, 0x00000000, 0x43480000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void result_captions_keep_4(void) { const u32 *volatile cp; cp = result_captions_rodata_4; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void result_captions_prime_5C(void) { volatile f32 s; s = 1.0f; }  /* fzgx-allow: S2 pool primer sink */
static const u32 result_captions_rodata_60[] = {0xFFC800FF, 0x41F00000, 0x3F847AE1, 0x47AE147B, 0x40000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void result_captions_keep_60(void) { const u32 *volatile cp; cp = result_captions_rodata_60; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void result_captions_prime_74(void) { volatile f32 s; s = 320.0f; }  /* fzgx-allow: S2 pool primer sink */
static const u32 result_captions_rodata_78[] = {0x43700000, 0x41A00000, 0x41200000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void result_captions_keep_78(void) { const u32 *volatile cp; cp = result_captions_rodata_78; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void result_captions_prime_84(void) { volatile f32 s; s = 0.5f; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void result_captions_prime_88(void) { volatile f32 s; s = 3.0f; }  /* fzgx-allow: S2 pool primer sink */
static const u32 result_captions_rodata_8C[] = {0x3D23D70A, 0x43300000, 0x80000000, 0x00000000, 0x00000000, 0x43480000, 0x3F19999A, 0x000000FF, 0x404040FF, 0x404088FF, 0xAAAAAAFF, 0xFF0000FF, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void result_captions_keep_8C(void) { const u32 *volatile cp; cp = result_captions_rodata_8C; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void result_captions_prime_C8(void) { volatile f32 s; s = 1.5f; }  /* fzgx-allow: S2 pool primer sink */
static const u32 result_captions_rodata_CC[] = {0xBF666666, 0x00330034, 0x00350036, 0x00000000, 0x3F800000, 0x00000000, 0xBFC00000, 0xC0100000, 0xC0000000, 0x3E4CCCCD, 0xBE4CCCCD, 0xC00CCCCD, 0x41100000, 0x3F851EB8, 0x447A0000, 0x40800000, 0x40A00000, 0xC0800000, 0x425C0000, 0x00FF00FF, 0x808080FF, 0xFFFFFFFF, 0x42200000, 0x00FFFFFF, 0xFFFFFFFF, 0x44070000, 0x42700000, 0x436A0000, 0x41300000, 0x430E0000, 0x43940000, 0x43A20000, 0x3F4CCCCD, 0x446B0000, 0x42CE0000, 0x3FB851EC, 0x43200000, 0x43530000, 0x3F570A3D, 0x430D0000, 0x43340000, 0x41D80000, 0x43600000, 0x42EA0000, 0x41B80000, 0x3FA66666, 0x00000000, 0x40740000, 0x00000000, 0x437A0000, 0x3FC7AE14, 0x3ECCCCCD, 0xFFFFFFFF, 0x00000000, 0x3FD9999A, 0x00000000, 0x00000000, 0x3F99999A, 0x00000000, 0x40C00000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void result_captions_keep_CC(void) { const u32 *volatile cp; cp = result_captions_rodata_CC; }  /* fzgx-allow: S2 pool primer sink */
#pragma section code_type ".text"
#endif

void fn_15_5460(f32 alpha) {
    FontDrawPacket packet;
    f32 offset;

    if (lbl_15_bss_35) {
        offset = -22.0f;
    } else {
        offset = 0.0f;
    }
    fn_1_520A0();
    fn_1_52070(320);
    packet = lbl_1_rodata_26F8;
    packet.image = 0xA105;
    packet.x = 320.0f;
    packet.y = 238.0f + offset;
    packet.z = 3.0f;
    packet.scale_x = 1.0f;
    packet.scale_y = 1.0f;
    packet.alpha = alpha;
    packet.flags = 10;
    fn_1_4F734(&packet);
    fn_1_141360(4, packet.x, packet.y, 2, 1.0f, alpha);
    fn_1_520CC();
    fn_1_49410();
    fn_1_494DC(6);
    fn_1_495B0(0xC0000000U);
    fn_1_495C8(1);
    fn_1_49590(0.5f);
    fn_1_4955C(1.4f, 1.4f);
    fn_1_496FC(320.0f, 146.0f + offset);
    fn_1_495A0(alpha);
    fn_1_4A0D8("CONGRATULATIONS!!\n");
    offset = 303.0f + offset;
    fn_1_496FC(320.0f, offset);
    fn_1_4955C(1.2f, 1.2f);
    fn_1_4A0D8("YOU GOT\n");
    fn_1_496FC(320.0f, offset);
    fn_1_4955C(1.2f, 1.2f);
    if (lbl_15_bss_35) {
        fn_1_496FC(320.0f, 308.0f);
        fn_1_4955C(1.5f, 1.5f);
        fn_1_4A0D8("DIAMOND CUP!!");
        fn_1_496FC(320.0f, 340.0f);
        fn_1_4955C(1.5f, 1.5f);
        fn_1_4A0D8("MASTER CLASS!!");
    } else {
        fn_1_496FC(320.0f, 330.0f);
        fn_1_4955C(1.5f, 1.5f);
        fn_1_4A0D8("DIAMOND CUP!!\n");
    }
}

void fn_15_5730(f32 alpha) {
    fn_1_49410();
    fn_1_494DC(6);
    fn_1_495B0(0xC0000000U);
    fn_1_495C8(1);
    fn_1_49590(0.5f);
    fn_1_4955C(1.4f, 1.4f);
    fn_1_496FC(320.0f, 185.0f);
    fn_1_495A0(alpha);
    fn_1_4A0D8("CONGRATULATIONS!!\n");
    fn_1_496FC(320.0f, 242.0f);
    fn_1_4955C(1.2f, 1.2f);
    fn_1_4A0D8("YOU GOT\n");
    fn_1_496FC(320.0f, 270.0f);
    fn_1_4955C(1.5f, 1.5f);
    fn_1_4A0D8("MASTER CLASS!!\n");
}
