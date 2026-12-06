/* tools/portable/shaderkeys.py builds and runs this program; it is not part of the game or of the port.
 * shaderkeys harness: loads a GMA (+TPL) with the game's own loaders, draws every model with the game's own
 * avdisp code on top of the decomp's GX library, decodes the FIFO with the port's decoder and prints the
 * TEV/XF specialisation keys the port would compute at each draw. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <setjmp.h>
#include <signal.h>
#include <execinfo.h>

#include "gx_gp.h"
#include "gx_tev.h"
#include "gx_xf.h"
#include "gx_addr.h"
#include "gx_fifo.h"

typedef uint32_t u32; typedef uint8_t u8; typedef int32_t s32;

/* game entry points (decomp) */
extern void *fn_80071678(void *tpl, void *storage);
extern void *fn_80071100(void *gma, void *storage, void *texfile);
extern void fn_80077F8C(void *model);
extern void *GXInit(void *fifo, u32 size);
extern void fn_80070100(void);
extern void fn_80070AC0(u32 count, s32 locked);
extern void fn_800777D4(void);
extern void fn_8003458C(void);
extern void fzgx_platform_gx_write_u8(uint8_t);
extern void fzgx_platform_gx_write_u16(uint16_t);
extern void **fn_8007785C(u32 count, s32 useArena);
extern void fn_80071ED4(float a, float b, s32 type);
extern void fn_80074B40(u8 *c);
extern void fn_80074C74(u8 *c);
extern void fn_80074D78(u32 v);
extern u32 fn_80074D08(u32 v);
extern void GXSetAlphaCompare(s32, u8, s32, s32, u8);
extern void fn_8007001C(void);
extern void *fzgx_platform_mmu_address(uintptr_t va);
extern uintptr_t lbl_801A6D08, lbl_801A6D0C;
extern uint8_t lbl_801A6D38[8];
extern u32 lbl_801A6D94, lbl_801A6D98;
extern void **lbl_801A6DA4;
extern uintptr_t lbl_801A6DA8;

#define ARENA_SIZE (160u << 20)
static uint8_t *arena;
static size_t arena_top;

static void *av_alloc(u32 size)
{
    size_t n = (size + 31) & ~(size_t)31;
    arena_top = (arena_top + 31) & ~(size_t)31;
    if (arena_top + n > ARENA_SIZE) { fprintf(stderr, "arena full\n"); exit(3); }
    void *p = arena + arena_top;
    arena_top += n;
    return p;
}
static void av_free(void *p) { (void)p; }
void *fzgx_h_alloc(size_t n) { return av_alloc((u32)n); }

/* OS and friends: what the GX/AV code asks for outside the port's layers */
void OSReport(const char *f, ...) { (void)f; }
void OSPanic(const char *file, int line, const char *msg, ...) { fprintf(stderr, "OSPanic %s:%d %s\n", file, line, msg); exit(4); }
void *OSGetArenaHi(void) { return arena + ARENA_SIZE; }
void *OSGetArenaLo(void) { return arena + arena_top; }
void OSSetArenaHi(void *p) { (void)p; }
void OSSetArenaLo(void *p) { arena_top = (size_t)((uint8_t *)p - arena); }

/* the port replaces the decomp's OS layer; GX only needs these to be harmless */
u32 OSDisableInterrupts(void) { return 0; }
u32 OSEnableInterrupts(void) { return 0; }
u32 OSRestoreInterrupts(u32 l) { return l; }
void *__OSSetInterruptHandler(s32 i, void *h) { (void)i; return h; }
u32 __OSUnmaskInterrupts(u32 m) { return m; }
u32 __OSMaskInterrupts(u32 m) { return m; }
u32 OSGetConsoleSimulatedMemSize(void) { return 24u << 20; }
u32 OSGetPhysicalMemSize(void) { return 24u << 20; }
u32 OSGetTick(void) { return 0; }
void DCFlushRange(void *p, u32 n) { (void)p; (void)n; }
void DCStoreRange(void *p, u32 n) { (void)p; (void)n; }
void DCInvalidateRange(void *p, u32 n) { (void)p; (void)n; }
void DCFlushRangeNoSync(void *p, u32 n) { (void)p; (void)n; }
u32 ARGetDMAStatus(void) { return 0; }

uint8_t fzgx_platform_locked_cache[0x4000] __attribute__((aligned(32)));
volatile u32 __DIRegs[64], __VIRegs[64], __PIRegs[64], __MEMRegs[64], __SIRegs[64], __EXIRegs[64], __AIRegs[64], __DSPRegs[64], __DVDRegs[64];
u32 __OSBusClock = 162000000u, __OSDeviceCode, __OSTVMode, __OSWirelessPadFixMode;

static fzgx_gp gp;
static fzgx_tev_regs regs;

typedef struct { u32 hash; u32 n; } kk;
static FILE *out;
#ifdef SHADERKEYS_PATHS
#include <unistd.h>
#include <sys/wait.h>
extern int shaderkeys_npaths;
extern void (*shaderkeys_path[])(void);
#endif
static int cur_model = -1, cur_mesh = -1, cur_scen;
static uint64_t seen_t[4096], seen_x[4096];
static int nseen_t, nseen_x;
static unsigned draws, dl_draws, dl_bp_writes, dl_state_changes, decode_calls;

static int seen(uint64_t *tab, int *n, uint64_t h)
{
    for (int i = 0; i < *n; i++) if (tab[i] == h) return 1;
    if (*n < 4096) tab[(*n)++] = h;
    return 0;
}

static void on_draw(void *user, const fzgx_gp *g, unsigned prim, unsigned vat, const fzgx_gp_vertex *v, unsigned count)
{
    (void)user; (void)v;
    fzgx_tev_uniforms tu; fzgx_xf_uniforms xu;
    uint32_t tk[FZGX_TEV_CFG_WORDS], xk[FZGX_XF_KEY_WORDS];
    fzgx_tev_pack(&tu, g->bp, &regs);
    fzgx_xf_pack(&xu, g->xf, g->cp[0x50]);
    fzgx_tev_spec_key(&tu, tk);
    fzgx_xf_spec_key(&xu, xk);
    uint64_t th = fzgx_tev_spec_hash(tk), xh = fzgx_xf_spec_hash(xk);
    unsigned stages = ((g->bp[0] >> 10) & 15) + 1, used = 0;
    for (unsigned s = 0; s < stages; s++) { uint32_t o = (g->bp[0x28 + s / 2] >> ((s & 1) * 12)) & 0xFFF; if ((o >> 6) & 1) used |= 1u << (o & 7); }
    draws++;
    if (g->depth > 0) {
        /* state written by a display list itself: a BP write inside it, or a register serial that moves between two draws of one call */
        static uint32_t last_pos = ~0u, last_addr, last_serial, last_call;
        dl_draws++;
        if (g->dl_pos == last_pos && g->dl_address == last_addr && decode_calls == last_call && g->state_serial != last_serial) dl_state_changes++;
        last_pos = g->dl_pos; last_addr = g->dl_address; last_serial = g->state_serial; last_call = decode_calls;
    }
    if (!seen(seen_t, &nseen_t, th)) { fprintf(out, "T %016llx", (unsigned long long)th); for (int i = 0; i < 96; i++) fprintf(out, " %x", tk[i]); fputc('\n', out); }
    if (!seen(seen_x, &nseen_x, xh)) { fprintf(out, "X %016llx", (unsigned long long)xh); for (int i = 0; i < 26; i++) fprintf(out, " %x", xk[i]); fputc('\n', out); }
    {   /* one D line per (scenario, model, mesh, keys): a mesh draws hundreds of strips with the same state */
        static uint64_t dseen[1u << 20];
        uint64_t k = th * 0x9E3779B97F4A7C15ull ^ xh * 0xC2B2AE3D27D4EB4Full ^ ((uint64_t)(unsigned)cur_scen << 40) ^ ((uint64_t)(unsigned)cur_model << 20) ^ (uint64_t)(unsigned)cur_mesh;
        if (!k) k = 1;
        unsigned i = (unsigned)(k >> 44) & ((1u << 20) - 1);
        while (dseen[i] && dseen[i] != k) i = (i + 1) & ((1u << 20) - 1);
        if (dseen[i] == k) return;
        dseen[i] = k;
    }
    fprintf(out, "D %d %d %d %016llx %016llx %u %x %u\n", cur_scen, cur_model, cur_mesh, (unsigned long long)th, (unsigned long long)xh, prim, used, count);
}

static void on_bp(void *user, fzgx_gp *g, unsigned reg, uint32_t value)
{
    (void)user;
    if (g->depth > 0) dl_bp_writes++;
    fzgx_tev_regs_bp(&regs, reg, value);
}

static void decode(void)
{
    size_t len;
    const uint8_t *d = fzgx_gx_fifo_data(&len);
    if (!len) return;
    uint8_t *copy = malloc(len);
    memcpy(copy, d, len);
    decode_calls++;
    size_t used = fzgx_gp_run(&gp, copy, len);
    free(copy);
    fzgx_gx_fifo_consume(used);
    if (gp.error) {
        fprintf(out, "E %d %x model %d mesh %d\n", gp.error, gp.error_detail, cur_model, cur_mesh);
        gp.error = 0; gp.depth = 0;
        fzgx_gx_fifo_consume(len - used);
    }
}

void fzgx_gx_game_flush(void) { decode(); }
void fzgx_gx_game_abort(void) { size_t l; fzgx_gx_fifo_data(&l); fzgx_gx_fifo_consume(l); }

/* per-mesh attribution: the wrapped functions run one mesh each */
extern void *__real_fn_800789D8(void *a, void *b, uintptr_t c);
void *__wrap_fn_800789D8(void *a, void *b, uintptr_t c)
{
    cur_mesh++;
    void *r = __real_fn_800789D8(a, b, c);
    decode();
    return r;
}
extern void *__real_fn_80078360(void *a, void *b, void *c, void *d, void *e);
void *__wrap_fn_80078360(void *a, void *b, void *c, void *d, void *e)
{
    cur_mesh++;
    void *r = __real_fn_80078360(a, b, c, d, e);
    decode();
    return r;
}

static sigjmp_buf jb;
static int bt_on = 1;
static void on_sig(int s) {
    if (bt_on) { void *bt[40]; int n = backtrace(bt, 40); backtrace_symbols_fd(bt, n, 2); }
    siglongjmp(jb, s);
}

static uint8_t *readfile(const char *path, size_t *n)
{
    FILE *f = fopen(path, "rb");
    if (!f) return NULL;
    fseek(f, 0, SEEK_END); long sz = ftell(f); fseek(f, 0, SEEK_SET);
    uint8_t *b = av_alloc((u32)sz + 64);
    b = (uint8_t *)(((uintptr_t)b + 31) & ~(uintptr_t)31);
    if (fread(b, 1, (size_t)sz, f) != (size_t)sz) { fclose(f); return NULL; }
    fclose(f);
    *n = (size_t)sz;
    return b;
}


struct am_entry { u32 a, b; };
struct am_out { u32 n; u32 base; struct am_entry *ents; u32 c, d; uintptr_t e; };
extern void *lbl_801A6D00_arr[2] __asm__("lbl_801A6D00");

#ifdef SHADERKEYS_PATHS
/* one triangle drawn in the current state: the generated path code calls it where a group of state calls ends */
void shaderkeys_draw(void)
{
    decode();
    fn_8003458C();
    decode();
    unsigned vs = fzgx_gp_vertex_size(&gp, 0);
    fzgx_platform_gx_write_u8(0x90);
    fzgx_platform_gx_write_u16(3);
    for (unsigned v = 0; v < 3 * vs; v++) fzgx_platform_gx_write_u8(0);
    decode();
}
#endif

int main(int argc, char **argv)
{
    int paths_mode = argc >= 3 && !strcmp(argv[1], "-paths");
    if (argc < 4 && !paths_mode) { fprintf(stderr, "usage: harness gma tpl|- out [scenario...] | harness -paths out\n"); return 2; }
    arena = aligned_alloc(32, ARENA_SIZE);
    memset(arena, 0, ARENA_SIZE >> 4);
    fzgx_gx_addr_set_arena(arena, ARENA_SIZE);
    arena_top = 4096;
    lbl_801A6D0C = (uintptr_t)av_alloc;
    lbl_801A6D08 = (uintptr_t)av_free;
    out = fopen(paths_mode ? argv[2] : argv[3], "w");
    if (!out) return 2;
    signal(SIGSEGV, on_sig); signal(SIGBUS, on_sig); signal(SIGFPE, on_sig); signal(SIGABRT, on_sig);
    int sig = sigsetjmp(jb, 1);
    if (sig) { fprintf(out, "C %d model %d mesh %d\n", sig, cur_model, cur_mesh); fclose(out); return 5; }
    lbl_801A6D00_arr[0] = av_alloc(1024);
    *(void **)lbl_801A6D38 = av_alloc(256);
    void *fifo = av_alloc(0x40000);
    GXInit(fifo, 0x40000);
    fzgx_gp_init(&gp);
    gp.resolve = fzgx_gx_addr_resolve;
    gp.draw = on_draw;
    gp.bp_written = on_bp;
    fn_80070AC0(64, 0);
    {   /* the model matrix table skinning reads: every entry the identity */
        float *id = av_alloc(48);
        id[0] = id[5] = id[10] = 1.0f;
        void **tab = av_alloc(4096 * sizeof(void *));
        for (int i = 0; i < 4096; i++) tab[i] = id;
        lbl_801A6DA4 = tab;
        lbl_801A6DA8 = (uintptr_t)av_alloc(0x30 * 256);
    }
    fn_80070100();
    fn_8007001C();
    fn_800777D4(); /* the display library's own start state; it also installs the game's loader hooks */
    lbl_801A6D0C = (uintptr_t)av_alloc;
    lbl_801A6D08 = (uintptr_t)av_free;
    fn_8007785C(256, 0);
    decode();
#ifdef SHADERKEYS_PATHS
    if (paths_mode) {
        for (int i = 0; i < shaderkeys_npaths; i++) {
            fflush(out);
            pid_t pid = fork();
            if (pid == 0) {
                cur_scen = -1; cur_model = i; cur_mesh = 0;
                signal(SIGALRM, on_sig); alarm(20);
                int sg = sigsetjmp(jb, 1);
                if (sg) { fprintf(out, "C %d path %d\n", sg, i); fflush(out); _exit(5); }
                shaderkeys_path[i]();
                fflush(out);
                _exit(0);
            }
            int st; waitpid(pid, &st, 0);
            if (!WIFEXITED(st) || WEXITSTATUS(st)) { fprintf(out, "C %d path %d\n", st, i); fflush(out); }
        }
        fprintf(out, "Z %u %u %u %u\n", draws, dl_draws, dl_bp_writes, dl_state_changes);
        fclose(out);
        return 0;
    }
#endif
    size_t n;
    uint8_t *gma = readfile(argv[1], &n);
    if (!gma) { fprintf(out, "F gma\n"); return 2; }
    void *tex = NULL;
    uint8_t *tpl = NULL;
    if (strcmp(argv[2], "-")) tpl = readfile(argv[2], &n);
    if (!tpl) {
        /* no texture file of its own: a table of 8x8 RGB5A3 entries, enough for any index */
        enum { N = 2048 };
        tpl = av_alloc(4 + 16 * N + 64);
        tpl = (uint8_t *)(((uintptr_t)tpl + 31) & ~(uintptr_t)31);
        tpl[2] = N >> 8; tpl[3] = N & 255;
        for (int i = 0; i < N; i++) {
            uint8_t *e = tpl + 4 + 16 * i;
            e[3] = 5; e[6] = 0x40; e[9] = 8; e[11] = 8; e[12] = 0xFF; e[13] = 0xFF;
        }
    }
    tex = fn_80071678(tpl, NULL);
    struct am_out *m = fn_80071100(gma, NULL, tex);
    decode();
    fprintf(out, "M %u\n", m->n);
    int nscen = argc - 4;
    for (int sc = 0; sc < (nscen > 0 ? nscen : 1); sc++) {
        const char *spec = nscen > 0 ? argv[4 + sc] : "";
        int fog = 0, mul = 0, add = 0, p = 0, alpha = 63;
        unsigned light = 1;
        for (const char *c = spec; *c;) {
            char k = *c++;
            unsigned v = 0;
            while ((*c >= '0' && *c <= '9') || (*c >= 'a' && *c <= 'f')) { v = v * 16 + (unsigned)(*c <= '9' ? *c - '0' : *c - 'a' + 10); c++; }
            if (k == 'F') fog = (int)v; else if (k == 'M') mul = (int)v; else if (k == 'A') add = (int)v;
            else if (k == 'P') p = (int)v; else if (k == 'L') light = v; else if (k == 'C') alpha = (int)v;
        }
        fn_80071ED4(0.0f, 0.0f, 0);
        if (fog) fn_80071ED4(10.0f, 5000.0f, fog);
        { u8 w[4] = {0xFF, 0xFF, 0xFF, 0xFF}, g[4] = {0x80, 0x80, 0x80, 0xFF}; fn_80074B40(mul ? g : w); }
        { u8 z[4] = {0, 0, 0, 0}, g[4] = {8, 8, 8, 0}; fn_80074C74(add ? g : z); }
        fn_80074D78(p ? 0 : 1);
        fn_80074D08(light);
        /* BP alpha compare as the game's frame setup writes it: C<n> = comp0 | comp1 << 3 */
        GXSetAlphaCompare(alpha & 7, 0, 0, (alpha >> 3) & 7, 0);
        decode();
        cur_scen = sc;
        for (u32 i = 0; i < m->n; i++) {
            if (!m->ents[i].a) continue;
            void *model = fzgx_platform_mmu_address(m->ents[i].a);
            cur_model = (int)i; cur_mesh = -1;
            fn_80077F8C(model);
            decode();
            fprintf(out, "N %d %u %d\n", sc, i, cur_mesh + 1);
        }
    }
    fprintf(out, "Z %u %u %u %u\n", draws, dl_draws, dl_bp_writes, dl_state_changes);
    fclose(out);
    return 0;
}

#include <stdio.h>
void shaderkeys_stub(const char *n) { fprintf(stderr, "stub called: %s\n", n); }

/* vertex skinning only computes positions: the state a mesh sets does not depend on it */
void __wrap_fn_80078C28(void *m) { (void)m; }
