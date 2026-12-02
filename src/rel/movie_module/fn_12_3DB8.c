#include "types.h"
#include "sofdec/sfx.h"
#include "sofdec/sj.h"
#include "fzgx_run.h"

/* --- rel/movie_module/fn_12_3DB8.c --- */
extern const f32 lbl_12_rodata_570;

void fn_12_3DB8(SFXZObject *object, u32 near_z, u32 far_z, u32 *table) {
    s32 i;
    s32 j;
    u8 *ccir_table;
    u32 *z_table;
    z_table = table + 0x100;
    ccir_table = (u8 *)(z_table + 0x100);
    { s32 index_0;
for (index_0 = 0; index_0 <= 15; index_0++) {
        ccir_table[index_0] = 0;
    }
i = index_0;
}
    for (j = 16; j <= 235; j++) {
        ccir_table[j] = (u8)(lbl_12_rodata_570 * (f32)(j - 16));
    }
    { s32 index_1;
for (index_1 = 236; index_1 <= 255; index_1++) {
        ccir_table[index_1] = 255;
    }
i = index_1;
}
    if (far_z == 0x80000000U) {
        far_z = 0x7FFFFFFF;
    }
    if (near_z == 0x80000000U) {
        near_z = 0x7FFFFFFF;
    }
    { s32 index_2;
for (index_2 = 0; index_2 < 9; index_2++) {
        z_table[index_2] = 0;
    }
i = index_2;
}
    for (i = 9; i < 17; i++) {
        z_table[i] = near_z;
    }
    if (near_z == far_z) {
        for (i = 17; i < 224; i++) {
            z_table[i] = near_z;
        }
    } else {
        for (i = 17; i < 224; i++) {
            z_table[i] = near_z + (i - 17) * ((far_z - near_z) / 207);
        }
    }
    { s32 index_6;
for (index_6 = 224; index_6 < 240; index_6++) {
        z_table[index_6] = far_z;
    }
i = index_6;
}
    { s32 index_7;
for (index_7 = 240; index_7 < 256; index_7++) {
        z_table[index_7] = 0x7FFFFFFF;
    }
i = index_7;
}
    { s32 index_8;
for (index_8 = 0; index_8 <= 255; index_8++) {
        table[index_8] = z_table[((ccir_table)[index_8])];
    }
i = index_8;
}
}

/* --- rel/movie_module/sfxzmv_MakeOrgZ32TblByDirect.c --- */
/* --- rel/movie_module/sfxzmv_MakeOrgZ32TblByDirect.c --- */
/* --- rel/movie_module/sfxzmv_MakeOrgZ32TblByDirect.c --- */
void sfxzmv_MakeOrgZ32TblByDirect(SFXZObject *object, u32 near_z, u32 far_z, u32 *table) {
    s32 i;
    if (far_z == 0x80000000U) {
        far_z = 0x7FFFFFFF;
    }
    if (near_z == 0x80000000U) {
        near_z = 0x7FFFFFFF;
    }
    for (i = 0; i < 9; i++) {
        table[i] = 0;
    }
    for (i = 9; i < 17; i++) {
        table[i] = near_z;
    }
    if (near_z == far_z) {
        for (i = 17; i < 224; i++) {
            table[i] = near_z;
        }
    } else {
        for (i = 17; i < 224; i++) {
            table[i] = near_z + (i - 17) * ((far_z - near_z) / 207);
        }
    }
    for (i = 224; i < 240; i++) {
        table[i] = far_z;
    }
    for (i = 240; i < 256; i++) {
        table[i] = 0x7FFFFFFF;
    }
}

/* --- rel/movie_module/fn_12_47C8.c --- */
extern const f32 lbl_12_rodata_4E8;
extern const char lbl_12_rodata_548[8];
extern const f64 lbl_12_rodata_578[3];
extern unsigned char *SJ_SearchTag(const SJCK *source, const char *tag, const char *terminator, SJCK *result);

void fn_12_47C8(SFXZObject *movie, u8 *source, u32 size) {
    const char *base = (const char *)&lbl_12_rodata_4E8;
    SJCK output;
    SJCK input;

    movie->tag_info_set = 1;
    movie->tag_data = source;
    movie->tag_size = size;
    if (movie->tag_data == 0) {
        movie->header_info_set = 1;
        movie->header_data = 0;
        movie->header_size = 0;
        movie->frame_info_set = 1;
        movie->frame_data = 0;
        movie->frame_size = 0;
    } else {
        input.data = movie->tag_data;
        input.len = movie->tag_size;
        SJ_SearchTag(&input, FZGX_RUN_ADDR(base + 0x98, (const char *)lbl_12_rodata_578 + 8), FZGX_RUN_ADDR(base + 0x60, lbl_12_rodata_548), &output);
        movie->header_info_set = 1;
        movie->header_data = output.data;
        movie->header_size = output.len;
        SJ_SearchTag(&input, FZGX_RUN_ADDR(base + 0xa0, (const char *)lbl_12_rodata_578 + 0x10), FZGX_RUN_ADDR(base + 0x60, lbl_12_rodata_548), &output);
        movie->frame_info_set = 1;
        movie->frame_data = output.data;
        movie->frame_size = output.len;
    }
}

/* --- rel/movie_module/fn_12_48A0.c --- */
extern SFXZPool lbl_12_bss_568;

void fn_12_48A0(SFXZObject *value) {
    if (value != 0) {
        value->active = 0;
        lbl_12_bss_568.count--;
    }
}

/* --- rel/movie_module/fn_12_48C4.c --- */
SFXZObject *fn_12_48C4(void) {
    s32 count;
    SFXZObject *entry;
    SFXZObject *result;

    count = lbl_12_bss_568.max_objects;
    entry = lbl_12_bss_568.objects;
    for (; count > 0; count--) {
        if (entry->active == 0) {
            result = entry;
            goto found; // early hit on a free slot; must skip the clear below
        }
        entry++;
    }
    result = 0;
found:
    if (result != 0) {
        result->near_clip = lbl_12_rodata_4E8;
        result->far_clip = lbl_12_rodata_4E8;
        lbl_12_bss_568.count++;
        result->active = 1;
    }
    return result;
}

/* --- rel/movie_module/fn_12_4934.c --- */
// fn_12_4934: empty in retail (single blr).
void fn_12_4934(void) {
}

/* --- rel/movie_module/fn_12_4938.c --- */
extern void *memset(void *dest, int value, size_t size);

void fn_12_4938(void) {
    memset(&lbl_12_bss_568, 0, sizeof(SFXZPool) - sizeof(u32));
    lbl_12_bss_568.max_objects = 8;
    lbl_12_bss_568.zmode = 0;
}
