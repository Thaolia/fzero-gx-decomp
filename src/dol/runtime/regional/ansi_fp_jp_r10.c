/* JP (GFZJ01) copy of dol/runtime/ansi_fp.c (__rounddec): the JP runtime is built at optimisation level 0. */
#include "types.h"
#include "msl/decimal.h"

int __must_round(const decimal *d, int digits);
void __dorounddecup(decimal *d, int digits);

void __rounddec(decimal *d, int digits) {
    int round_direction;

    if (digits <= 0 || digits >= d->sig.length) {
        return;
    }
    round_direction = __must_round(d, digits);
    d->sig.length = digits;
    if (round_direction >= 0) {
        __dorounddecup(d, digits);
    }
}
