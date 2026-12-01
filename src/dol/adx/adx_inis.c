#include "types.h"

typedef struct SJCK {
    unsigned char *data;
    int len;
} SJCK;

typedef struct SJ SJ;
typedef struct SJInterface SJInterface;
typedef void (*SJErrorCallback)(void *object, int error);

struct SJInterface {
    void *reserved[3];
    void (*destroy)(SJ *sj);
    const void *(*get_uuid)(SJ *sj);
    void (*reset)(SJ *sj);
    void (*get_chunk)(SJ *sj, int channel, int max_size, SJCK *chunk);
    void (*unget_chunk)(SJ *sj, int channel, SJCK *chunk);
    void (*put_chunk)(SJ *sj, int channel, SJCK *chunk);
    int (*get_num_data)(SJ *sj, int channel);
    int (*is_get_chunk)(SJ *sj, int channel, int size, int *available);
    void (*entry_error_func)(SJ *sj, SJErrorCallback callback, void *object);
};

struct SJ {
    const SJInterface *interface;
};

typedef struct AdxSjdHandle AdxSjdHandle;
typedef struct ADXStream ADXStream;
typedef struct AXRNAHandle AXRNAHandle;
typedef struct LSCObject LSCObject;
typedef struct ADX_AMP ADX_AMP;

#include "adx/adxt.h"

typedef int (*SVMServerFunction)(void *object);
typedef void (*AdxErrorCallback)(void *object, const char *message);

struct adx_inisBss {
    union {
#ifdef __MWERKS__
        unsigned char padding_extent[3096];
#else
        unsigned char padding_extent[16];
#endif
        struct {
            int adxt_init_cnt;
        } view_sdk_adxt_init_cnt;
        struct {
            unsigned char padding_sdk_adxt_svr_main_id[8];
            int adxt_svr_main_id;
        } view_sdk_adxt_svr_main_id;
        struct {
            unsigned char padding_sdk_adxt_svr_fs_id[12];
            int adxt_svr_fs_id;
        } view_sdk_adxt_svr_fs_id;
#ifdef __MWERKS__
        struct {
            unsigned char padding_sdk_adxt_vsync_cnt[16];
            int adxt_vsync_cnt;
        } view_sdk_adxt_vsync_cnt;
        struct {
            unsigned char padding_sdk_cri_verstr_ptr[20];
            const char *cri_verstr_ptr;
        } view_sdk_cri_verstr_ptr;
        struct {
            unsigned char padding_sdk_adxt_obj[20];
            ADXTHandle adxt_obj[16];
        } view_sdk_adxt_obj;
#endif
    } fields;
};
extern struct adx_inisBss lbl_80178CA8;
#ifndef __MWERKS__
/* WARNING: compiler-diff device, not original code. Under MWCC the view spans lbl_80178CA8,
 * lbl_80178CB8 and the handle table lbl_80178CBC, so fn_800411F4 addresses them off one base as
 * retail does; elsewhere they are separate objects and the view covers lbl_80178CA8 only. */
extern s32 lbl_80178CB8;
extern ADXTHandle lbl_80178CBC[16];
#endif

extern void fn_80058630(void);
extern void fn_80058B54(void);
extern void fn_800592E0(int server_type, int id);
extern void ADXF_CloseAll(void);
extern void fn_8004EF68(void);
extern void ADXF_Finish(void);
extern void fn_8004B79C(void);
extern void fn_80057378(void);
extern void fn_80046738(void);
extern void fn_80046718(void);
extern void fn_800424B8(void);
extern void fn_80047578(void);
extern void fn_80057CC4(void);
extern void fn_8005870C(void);

extern void fn_80058680(void);
extern void fn_80058BFC(void);
extern int fn_80059428(int server_type, SVMServerFunction function, void *object);
extern void fn_8005912C(int server_type, int id, SVMServerFunction function, void *object);
extern void *memset(void *destination, int value, unsigned long size);
extern void fn_80046758(void);
extern void fn_80058754(void);
extern u32 fn_80057D0C(void);
extern void fn_800475C0(void);
extern void fn_8004B7A0(void);
extern void fn_800424E8(void);
extern void ADXF_Init(void);
extern void fn_8004EF88(void);
extern void fn_8005741C(void);
extern void fn_8004EF48(AdxErrorCallback callback, void *object);
extern void fn_800566BC(AdxErrorCallback callback, void *object);
extern int fn_8004E580(void);
extern int lbl_8012B6E8;
extern const f64 lbl_80090010;
extern u32 fn_80047608(void);
extern u32 fn_8004BDD8(void);
extern u32 fn_80056C64(void);
extern u32 fn_800474E4(const char *, const char *);

int fn_80041330(void *object);
int fn_80041354(void *object);
int fn_80041378(void *object);
int fn_800413A4(void *object);
void fn_800413C8(void *object, const char *message);
void fn_800413EC(void *object, const char *message);

void ADXT_Finish(void) {
    struct adx_inisBss *bss = &lbl_80178CA8;

    (bss->fields.view_sdk_adxt_init_cnt.adxt_init_cnt)--;
    if (bss->fields.view_sdk_adxt_init_cnt.adxt_init_cnt == 0) {
        fn_8004EF68();
        ADXF_Finish();
        fn_8004B79C();
        fn_80057378();
        fn_80046738();
        fn_800592E0(2, 1);
        fn_800592E0(4, bss->fields.view_sdk_adxt_svr_fs_id.adxt_svr_fs_id);
        fn_800592E0(5, bss->fields.view_sdk_adxt_svr_main_id.adxt_svr_main_id);
        fn_80058B54();
        fn_800424B8();
        fn_80047578();
        fn_80057CC4();
        fn_80058630();
        fn_8005870C();
        fn_80046718();
    }
}

void fn_800411F4(void) {
    struct adx_inisBss *bss = &lbl_80178CA8;

    *(volatile u32 *)&lbl_80090010; /* The SDK probes the pooled version word. */
    if (bss->fields.view_sdk_adxt_init_cnt.adxt_init_cnt == 0) {
        fn_80046758();
        fn_80046738();
        fn_80058754();
        fn_80058680();
        fn_80057D0C();
        fn_800475C0();
        fn_8004B7A0();
        fn_800424E8();
        ADXF_Init();
        fn_8004EF88();
        fn_8005741C();
        fn_80058BFC();
        fn_8004EF48(fn_800413EC, 0);
        fn_800566BC(fn_800413C8, 0);
#ifdef __MWERKS__
        memset(bss->fields.view_sdk_adxt_obj.adxt_obj, 0,
               sizeof(bss->fields.view_sdk_adxt_obj.adxt_obj));
#else
        memset(lbl_80178CBC, 0, sizeof(lbl_80178CBC));
#endif
        if (fn_8004E580() == 1 && lbl_8012B6E8 == 1) {
            fn_8005912C(2, 1, fn_80041354, 0);
            bss->fields.view_sdk_adxt_svr_fs_id.adxt_svr_fs_id = fn_80059428(4, fn_80041330, 0);
            bss->fields.view_sdk_adxt_svr_main_id.adxt_svr_main_id =
                fn_80059428(5, fn_800413A4, 0);
        } else {
            bss->fields.view_sdk_adxt_svr_main_id.adxt_svr_main_id =
                fn_80059428(5, fn_80041378, 0);
        }
#ifdef __MWERKS__
        bss->fields.view_sdk_adxt_vsync_cnt.adxt_vsync_cnt = 0;
#else
        lbl_80178CB8 = 0;
#endif

        fn_80046718();
    }
    (bss->fields.view_sdk_adxt_init_cnt.adxt_init_cnt)++;
}

int fn_80041330(void *object) {
    fn_80047608();
    return 0;
}

int fn_80041354(void *object) {
    fn_8004BDD8();
    return 0;
}

int fn_80041378(void *object) {
    fn_8004BDD8();
    fn_80047608();
    fn_80056C64();
    return 0;
}

int fn_800413A4(void *object) {
    fn_80056C64();
    return 0;
}

void fn_800413C8(void *object, const char *message) {
    fn_800474E4(message, message);
}

void fn_800413EC(void *object, const char *message) {
    fn_800474E4(message, message);
}
