/* JP (GFZJ01): the sqrt wrapper (fn_80087BF0), a function of its own in this build. Apart from __fpclassifyd:
 * the port leaves that one's file out of its link, and fn_8008596C and fn_80086008 need this one. */
double fn_800878BC(double x);

double fn_80087BF0(double x) {
    return fn_800878BC(x);
}
