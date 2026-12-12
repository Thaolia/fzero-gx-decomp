#include "types.h"
#include "sofdec/sfd_movie.h"
#include "sofdec/sfh_handle.h"

typedef struct MovieBuffer {
    u8 data[0x894];
} MovieBuffer;

typedef struct MovieData {
    u8 pad_00[0x0c];
    MovieBuffer buffer;
} MovieData;

typedef struct MovieSlotInfo {
s32 unk_00; s32 unk_04; s32 unk_08; s32 unk_0c;
s32 unk_10; s32 unk_14; s32 unk_18; s32 unk_1c;
s32 unk_20; s32 unk_24; s32 unk_28; s32 unk_2c;
s32 unk_30; s32 unk_34; s32 unk_38; s32 unk_3c;
s32 unk_40; s32 unk_44; s32 unk_48; s32 unk_4c;
s32 unk_50; s32 unk_54; s32 unk_58; s32 unk_5c;
s32 unk_60; s32 unk_64; s32 unk_68; s32 unk_6c;
s32 unk_70; s32 unk_74; s32 unk_78; s32 unk_7c;
s32 unk_80; s32 unk_84; s32 unk_88; s32 unk_8c;
} MovieSlotInfo;

typedef struct fn_12_245C4_MovieModule {
    u8 pad_00[0x78];
    MovieBuffer buffer;
    u8 pad_90c[1];
} fn_12_245C4_MovieModule;

typedef struct fn_12_24670_MovieModule {
    u8 pad_00[0x78];
    MovieBuffer buffer;
    u8 pad_90c[1];
} fn_12_24670_MovieModule;

typedef struct fn_12_24570_MovieModule {
    u32 unk_00;
    u8 pad_04[8];
    u32 unk_0c;
    u8 pad_10[0x80];
    u32 unk_90;
    u8 unk_94[1];
} fn_12_24570_MovieModule;
extern int fn_12_32EAC(void *, s32 *);
extern int fn_12_328CC(void *, s32 *, s32 *);
extern int fn_12_323B0(void *, s32 *);
extern int fn_12_32834(void *, s32 *);
extern int fn_12_327AC(void *, s32 *);
extern int fn_12_32714(void *, s32 *);
extern int fn_12_3267C(void *, s32 *);
extern int fn_12_325F4(void *, s32 *);
extern int fn_12_3256C(void *, s32 *);
extern int fn_12_324E4(void *, s32 *);
extern int fn_12_3245C(void *, s32 *);
extern int fn_12_32318(void *, s32 *);
extern int fn_12_32280(void *, s32 *);
extern int fn_12_321E8(void *, s32 *);
extern int fn_12_32DBC(void *, u8, s32 *);
extern int fn_12_320A0(void *, u8, s32 *);
extern int fn_12_31F44(void *, u8, s32 *);
extern int fn_12_31DFC(void *, u8, s32 *);
extern int fn_12_31CA4(void *, u8, s32 *);
extern int fn_12_31B5C(void *, u8, s32 *);
extern int fn_12_319EC(void *, u8, s32 *);
extern int fn_12_31860(void *, u8, s32 *, s32 *);
extern int fn_12_316A8(void *, u8, s32 *);
extern int fn_12_32A70(void *, u8, s32 *);
extern int fn_12_31528(void *, u8, s32 *);
extern int fn_12_313A8(void *, u8, s32 *);
extern int fn_12_31224(void *, u8, s32 *);
extern int fn_12_310A0(void *, u8, s32 *);
extern int fn_12_30F20(void *, u8, s32 *);
extern int fn_12_30D8C(void *, u8, s32 *);
extern int fn_12_30BF8(void *, u8, s32 *);
extern void *fn_12_3310C(const void *, u32);
extern void fn_12_23F5C(void *arg0, MovieSlotInfo *arg1);
extern void fn_12_330E0(void *);
extern int fn_12_24E94(fn_12_245C4_MovieModule *self);
extern void fn_12_24570(fn_12_24570_MovieModule *self);
extern void *fn_12_57F0(void *dst, const void *src, u32 size);
extern int fn_12_24670(fn_12_24670_MovieModule *self, void *arg, int size);
extern void fn_12_33178(void);
extern u8 lbl_12_bss_7A50[SFH_HANDLE_TABLE_SIZE];
extern void fn_12_331A8(s32, u8 *);

/* fzgx:begin fn_12_23F00 */
typedef struct MovieSub {
    u8 pad_00[0x14];
    s32 unk_14;
    void *unk_18;
} MovieSub;

typedef struct fn_12_23F00_MovieModule {
    u8 pad_00[0x78];
    s32 unk_78;
    u8 pad_7c[0x58];
    u8 unk_d4[1];
} fn_12_23F00_MovieModule;

void *fn_12_23F00(fn_12_23F00_MovieModule *self) {
    void *base = (u8 *)self + 0xd4;

    if (self->unk_78 == 0) {
        return (void *)-1;
    }
    if (((MovieSub *)base)->unk_14 != 0) {
        return ((MovieSub *)base)->unk_18;
    }
    return (void *)-1;
}
/* fzgx:end fn_12_23F00 */
