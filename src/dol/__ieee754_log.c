
#include "types.h"
#include "fzgx_f64_words.h"
#include "fzgx_ppcfp_fma64.h"

extern int lbl_801A6DE0;

static const double ln2_hi = 6.93147180369123816490e-01;

static const double ln2_lo = 1.90821492927058770002e-10;

static const double two54 = 1.80143985094819840000e+16;

static const double Lg1 = 6.666666666666735130e-01;

static const double Lg2 = 3.999999999940941908e-01;

static const double Lg3 = 2.857142874366239149e-01;

static const double Lg4 = 2.222219843214978396e-01;

static const double Lg5 = 1.818357216161805012e-01;

static const double Lg6 = 1.531383769920937332e-01;

static const double Lg7 = 1.479819860511658591e-01;

double lbl_801A6DF0 __attribute__((aligned(8)));

double __ieee754_log(double x) {
    double hfsq;
    double f;
    double s;
    double z;
    double R;
    double w;
    double t1;
    double t2;
    double dk;
    int k;
    int hx;
    int i;
    int j;
    unsigned int lx;
    hx = FZGX_F64_HI(x);
    lx = FZGX_F64_LO(x);
    k = 0;
    if (hx < 0x00100000) {
        if (((hx & 0x7fffffff) | lx) == 0)
            return -two54 / lbl_801A6DF0;
        if (hx < 0) {
            lbl_801A6DE0 = 33;
            return (x - x) / lbl_801A6DF0;
        }
        k -= 54;
        x *= two54;
        hx = FZGX_F64_HI(x);
    }
    if (hx >= 0x7ff00000)
        return x + x;
    k += (hx >> 20) - 1023;
    hx &= 0x000fffff;
    i = (hx + 0x95f64) & 0x100000;
    FZGX_F64_HI(x) = hx | (i ^ 0x3ff00000);
    k += i >> 20;
    f = x - 1.0;
    if ((0x000fffff & (2 + hx)) < 3) {
        if (f == lbl_801A6DF0) {
            if (k == 0)
                return lbl_801A6DF0;
            dk = (double)k;
            return FZGX_DMUL_ADD(dk, ln2_hi, FZGX_DMUL(dk, ln2_lo));
        }
        R = f * f * FZGX_DNMSUB(0.33333333333333333, f, 0.5);
        if (k == 0)
            return f - R;
        dk = (double)k;
        return FZGX_DMUL_SUB(dk, ln2_hi, (FZGX_DNMSUB(dk, ln2_lo, R) - f));
    }
    s = f / (2.0 + f);
    dk = (double)k;
    z = s * s;
    i = hx - 0x6147a;
    w = z * z;
    j = 0x6b851 - hx;
    t1 = FZGX_DMUL(w, FZGX_DADD_MUL(Lg2, w, FZGX_DADD_MUL(Lg4, w, Lg6)));
    t2 = FZGX_DMUL(z, FZGX_DADD_MUL(Lg1, w, FZGX_DADD_MUL(Lg3, w, FZGX_DADD_MUL(Lg5, w, Lg7))));
    i |= j;
    R = t2 + t1;
    if (i > 0) {
        hfsq = 0.5 * f * f;
        if (k == 0)
            return f - FZGX_DNMSUB(s, hfsq + R, hfsq);
        return FZGX_DMUL_SUB(dk, ln2_hi, ((hfsq - FZGX_DMUL_ADD(s, hfsq + R, FZGX_DMUL(dk, ln2_lo))) - f));
    }
    if (k == 0)
        return FZGX_DNMSUB(s, f - R, f);
    return FZGX_DMUL_SUB(dk, ln2_hi, (FZGX_DMUL_SUB(s, f - R, FZGX_DMUL(dk, ln2_lo)) - f));
}
