#include "types.h"
#include "sofdec/sfx_handle.h"

/* --- rel/movie_module/fn_12_68C.c --- */
void fn_12_68C(SFXFrameInfo *arg0, u32 arg1) {
    s32 v0;
    u32 v1;
    s32 v2;
    v0 = ((s32)(((u32)arg1 >> 31) + arg1) >> 1);
    v1 = (v0 << 1);
    arg0->y.height = v1;
    v2 = ((s32)(((v0 >> 30) & 0x1) + v1) >> 1);
    arg0->cb.height = v2;
    arg0->cr.height = v2;
}

/* --- rel/movie_module/fn_12_6B8.c --- */
void fn_12_6B8(SFXFrameInfo *arg0, u32 arg1) {
    s32 v0;
    s32 v2;
    uptr t8;
    uptr t4;
    s32 tc;
    s32 t18;
    s32 t1c;
    uptr t14;
    s32 t28;
    s32 t2c;
    uptr t24;
    t8 = arg0->y.width;
    t4 = (uptr)arg0->y.pixels;
    tc = arg0->y.height;
    v0 = ((s32)(((u32)arg1 >> 31) + arg1) >> 1);
{
    s32 v1;
    v1 = (v0 << 1);
    arg0->y.pixels = (void *)(t4 + v1 * t8);
    arg0->y.height = tc - v1;
    v2 = ((s32)(((v0 >> 30) & 0x1) + v1) >> 1);
}
    t18 = arg0->cb.width;
    t1c = arg0->cb.height;
    t14 = (uptr)arg0->cb.pixels;
    arg0->cb.pixels = (void *)(t14 + v2 * t18);
    arg0->cb.height = t1c - v2;
    t28 = arg0->cr.width;
    t2c = arg0->cr.height;
    t24 = (uptr)arg0->cr.pixels;
    arg0->cr.pixels = (void *)(t24 + v2 * t28);
    arg0->cr.height = t2c - v2;
}

/* --- rel/movie_module/fn_12_738.c --- */
int fn_12_738(SfxHandle *movie) {
    return movie->unk_64;
}

/* --- rel/movie_module/fn_12_740.c --- */
int fn_12_740(SfxHandle *self) {
    return self->unk_60;
}

/* --- rel/movie_module/fn_12_748.c --- */
int fn_12_748(SfxHandle *self) {
    return self->unk_30;
}

/* --- rel/movie_module/fn_12_750.c --- */
void fn_12_750(SfxHandle *self, u32 value) {
    self->unk_30 = value;
}

/* --- rel/movie_module/fn_12_758.c --- */
extern void fn_12_34A8(void *self, u32 *value_c, u32 *value_10, u32 *value_8);

void fn_12_758(SfxHandle *self, u32 *value_c, u32 *value_10, u32 *value_8) {
    fn_12_34A8(self->alpha, value_c, value_10, value_8);
}

/* --- rel/movie_module/fn_12_77C.c --- */
extern void fn_12_34C4(void *self, u32 value4, u32 value5, u32 value8);

void fn_12_77C(SfxHandle *self, u32 value4, u32 value5, u32 value8) {
    fn_12_34C4(self->alpha, value4, value5, value8);
}

/* --- rel/movie_module/fn_12_7A0.c --- */
extern void fn_12_365C(const void *movie, f32 *out0, f32 *out1);

void fn_12_7A0(SfxHandle *self, f32 *out0, f32 *out1) {
    fn_12_365C(self->zobject, out0, out1);
}

/* --- rel/movie_module/fn_12_7C4.c --- */
extern void fn_12_3670(void *movie, f32 farg0, f32 farg1);

void fn_12_7C4(SfxHandle *self, f32 farg0, f32 farg1) {
    fn_12_3670(self->zobject, farg0, farg1);
}

/* --- rel/movie_module/fn_12_7E8.c --- */
struct fn_12_7E8_Arg0 {
    u8 pad_0[0x10];
    u32 unk_10;
    u32 unk_14;
    u32 unk_18;
};
struct fn_12_7E8_Arg1 {
    u32 unk_0;
};
struct fn_12_7E8_Arg2 {
    u32 unk_0;
};

uptr fn_12_7E8(struct fn_12_7E8_Arg0 *arg0, struct fn_12_7E8_Arg1 *arg1, struct fn_12_7E8_Arg2 *arg2) {
    if ((s32)arg0->unk_10 != 1) {
    arg1->unk_0 = 0;
    arg2->unk_0 = 0;
    return (uptr)arg0;
    }
    arg1->unk_0 = arg0->unk_14;
    arg2->unk_0 = arg0->unk_18;
}

/* --- rel/movie_module/fn_12_818.c --- */
/* --- rel/movie_module/fn_12_818.c --- */
extern char lbl_12_rodata_58[8];
extern char lbl_12_rodata_50[5];

typedef struct Sig_SJ_SearchTag_SJCK {
    unsigned char *data;
    int len;
} Sig_SJ_SearchTag_SJCK;

extern unsigned char *SJ_SearchTag(const Sig_SJ_SearchTag_SJCK *needle, const char *name, const char *tag, Sig_SJ_SearchTag_SJCK *out);
extern void fn_12_47C8(SFXZObject *movie, u8 *source, u32 size);

void fn_12_818(SfxHandle *self, uptr arg1, u32 arg2) {
    SFXZObject *value = self->zobject;
    Sig_SJ_SearchTag_SJCK tag;
    Sig_SJ_SearchTag_SJCK out;

    self->tag_src = (u8 *)arg1;
    self->tag_src_size = arg2;
    tag.data = (unsigned char *)arg1;
    tag.len = arg2;
    if (SJ_SearchTag(&tag, lbl_12_rodata_50, lbl_12_rodata_58, &out) == 0) {
        fn_12_47C8(value, 0, 0);
    } else {
        fn_12_47C8(value, out.data, (u32)out.len);
    }
    self->tag_state = 1;
}

/* --- rel/movie_module/fn_12_8B4.c --- */
typedef struct Fn12_8B4Data {
    u8 unk_00[8];
    s32 value_08;
    s32 value_0C;
} Fn12_8B4Data;

void fn_12_8B4(Fn12_8B4Data *data, s32 *value_08, s32 *value_0C) {
    *value_08 = data->value_08;
    *value_0C = data->value_0C;
}

/* --- rel/movie_module/fn_12_8C8.c --- */
typedef struct Fn12_8C8 {
    u8 _pad08[8];
    u32 field_08;
    u32 field_0c;
} Fn12_8C8;

void fn_12_8C8(Fn12_8C8 *self, u32 value_08, u32 value_0c) {
    self->field_08 = value_08;
    self->field_0c = value_0c;
}

/* --- rel/movie_module/fn_12_8D4.c --- */
typedef struct Fn12_8D4 {
    u32 unk0;
    u32 unk4;
} Fn12_8D4;

u32 fn_12_8D4(Fn12_8D4 *self) {
    return self->unk4;
}

/* --- rel/movie_module/fn_12_8DC.c --- */
typedef struct MovieModule_u5 {
    u8 unk0[4];
    s32 value;
} MovieModule_u5;

void fn_12_8DC(MovieModule_u5* module, s32 value) {
    module->value = value;
}
