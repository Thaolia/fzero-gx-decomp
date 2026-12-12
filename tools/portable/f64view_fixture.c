/* Fixture of f64view_audit.py (outside src/: never compiled by the build). Every `POS` line gives a high row, every `NEG` shape none, `LOW` a low row.
 *   python3 tools/portable/f64view_audit.py --no-triage --all --scope f64view_fixture.c tools/portable/f64view_fixture.c
 * and compare the rows (`rank class function member`) with tools/portable/f64view_expected.txt. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;

#define FZGX_F64_HI(x) (*(1 + (int *)&(x)))

/* the pool: f32 / f64 members in retail order (host layout equal on both ABIs: no pointer) */
const struct {
    f32 a;            /* 0x00 */
    f32 pad;          /* 0x04 */
    f64 d[3];         /* 0x08, 0x10, 0x18: d[0] = 1.0 (hi 0x3FF00000, lo 0) */
    f32 pair[4];      /* 0x20: 1.0, 2.0, 3.0, 4.0 */
    u64 big;          /* 0x30 */
    u16 h[4];         /* 0x38 */
    f64 same;         /* 0x40: 0.0, both halves equal */
} pool = {1.0f, 0.0f, {1.0, 8589936766.25, 5.7646086925404078e+18}, {1.0f, 2.0f, 3.0f, 4.0f}, 0x1122334455667788ULL, {1, 2, 3, 4}, 0.0};

typedef struct { u8 pad[0x10]; f32 x; f32 y; f32 z; f32 w; } View10;     /* f32 view at +0x10 (the bytes of d[2]) */

extern void use_f(f32 v);
extern void use_u(u32 v);
extern void use_d(f64 v);
static void callee(const u8 *p) { use_f(*(f32 *)(p + 0x14)); }               /* POS callee pool d[1] (the parameter resolves to `pool` through via_call) */

void split_cast(void) { use_f(((View10 *)&pool)->x); }                       /* POS split_cast pool d[1] */
void split_raw(void) { use_f(*(f32 *)((u8 *)&pool + 0x1C)); }                /* POS split_raw pool d[2] */
void split_alias(void) { const View10 *v = (const View10 *)&pool; use_f(v->y); }   /* POS split_alias pool d[2] */
void split_u32(void) { use_u(*(u32 *)((u8 *)&pool + 0x30)); }                /* POS split_u32 pool big */
void via_call(void) { callee((const u8 *)&pool); }                           /* POS callee pool d[1] */
void join_f64(void) { use_d(*(f64 *)&pool.pair[2]); }                        /* POS join_f64 pool pair[2]+pair[3] */
void join_u32(void) { use_u(*(u32 *)&pool.h[0]); }                           /* POS join_u32 pool h[0]+h[1] */

void ok_same(void) { use_f(pool.a); use_d(pool.d[1]); use_f(pool.pair[1]); }                    /* NEG typed members read as themselves */
void ok_exact(void) { use_d(*(f64 *)((u8 *)&pool + 8)); use_f(*(f32 *)&pool); }              /* NEG a f64 at a f64, a f32 at a f32 */
void ok_equal(void) { use_f(*(f32 *)((u8 *)&pool + 0x44)); }                                   /* LOW: equal halves, rank low (--all) */
void ok_host_safe(void) { use_u(FZGX_F64_HI(pool.d[1])); }                                      /* NEG the host-correct helper */
void ok_copy(u32 *dst) { dst[0] = *(u32 *)&pool.h[0]; }                                        /* LOW a copy: the bytes move unchanged */

struct Rec { void *p; f64 d; };
struct Rec rec = {0, 1.0};
void ok_layout(void) { use_f(*(f32 *)((u8 *)&rec + 0x10)); }                                   /* NEG the pointer moves the offsets (lp64 audits) */

union U { f64 d; u32 w[2]; } un = {1.0};
void ok_union(void) { use_u(*(u32 *)&un); }                                                     /* NEG a union overlays on purpose */
