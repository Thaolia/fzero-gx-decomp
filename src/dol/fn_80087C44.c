#include "types.h"
#include "fzgx_f64_words.h"
#include "fzgx_ppcfp_fma64.h"


/* --- dol/fn_80087C44.c --- */
static const double one = 1.00000000000000000000e+00;

static const double pio4 = 7.85398163397448278999e-01;

static const double pio4lo = 3.06161699786838301793e-17;

/* fdlibm lbl_800955E0[]: the kernel_tan polynomial coefficients (13 doubles). */
extern const double lbl_800955E0[];

static inline double fabs(double x) {
    return __fabs(x);
}

double fn_80087C44(double x, double y, int iy) {
    double z;
    double r;
    double v;
    double w;
    double s;
    int ix;
    int hx;
    hx = FZGX_F64_HI(x);
    ix = hx & 0x7fffffff;
    if (ix < 0x3e300000) {
        if ((int)x == 0) {
            if (((ix | FZGX_F64_LO(x)) | (iy + 1)) == 0)
                return one / fabs(x);
            else
                return (iy == 1) ? x : -one / x;
        }
    }
    if (ix >= 0x3FE59428) {
        if (hx < 0) {
            x = -x;
            y = -y;
        }
        z = pio4 - x;
        w = pio4lo - y;
        x = z + w;
        y = 0.0;
    }
    z = x * x;
    w = z * z;
    r = FZGX_DADD_MUL(lbl_800955E0[1], w, FZGX_DADD_MUL(lbl_800955E0[3], w, FZGX_DADD_MUL(lbl_800955E0[5], w, FZGX_DADD_MUL(lbl_800955E0[7], w, FZGX_DADD_MUL(lbl_800955E0[9], w, lbl_800955E0[11])))));
    v = FZGX_DMUL(z, FZGX_DADD_MUL(lbl_800955E0[2], w, FZGX_DADD_MUL(lbl_800955E0[4], w, FZGX_DADD_MUL(lbl_800955E0[6], w, FZGX_DADD_MUL(lbl_800955E0[8], w, FZGX_DADD_MUL(lbl_800955E0[10], w, lbl_800955E0[12]))))));
    s = z * x;
    r = FZGX_DADD_MUL(y, z, FZGX_DMUL_ADD(s, r + v, y));
    r = FZGX_DADD_MUL(r, lbl_800955E0[0], s);
    w = x + r;
    if (ix >= 0x3FE59428) {
        v = (double)iy;
        return (double)(1 - ((hx >> 30) & 2)) * FZGX_DNMSUB(2.0, x - (w * w / (w + v) - r), v);
    }
    if (iy == 1)
        return w;
    else {
        double a;
        double t;
        z = w;
        FZGX_F64_LO(z) = 0;
        v = r - (z - x);
        t = a = -1.0 / w;
        FZGX_F64_LO(t) = 0;
        s = FZGX_DADD_MUL(1.0, t, z);
        return FZGX_DADD_MUL(t, a, FZGX_DADD_MUL(s, t, v));
    }
}
