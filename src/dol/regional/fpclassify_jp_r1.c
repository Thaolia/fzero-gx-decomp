/* JP (GFZJ01): __fpclassifyd, a function of its own in this build. */
#include "types.h"
#include "fzgx_f64_words.h"

int __fpclassifyd(f64 x) {
    switch (FZGX_F64_HI(x) & 0x7FF00000) {
    case 0x7FF00000: {
        if ((FZGX_F64_HI(x) & 0x000FFFFF) || (FZGX_F64_LO(x) & 0xFFFFFFFF))
            return 1;
        return 2;
    }
    case 0: {
        if ((FZGX_F64_HI(x) & 0x000FFFFF) || (FZGX_F64_LO(x) & 0xFFFFFFFF))
            return 5;
        return 3;
    }
    }
    return 4;
}
