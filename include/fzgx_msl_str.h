#ifndef FZGX_MSL_STR_H
#define FZGX_MSL_STR_H

/* A NULL `%s` argument: MSL's printf (src/dol/printf.c) prints it as an empty string, which the game
   relies on (rob.c looks up a part name that may not exist and skips the result when the formatted
   path is just ".skl" / ".mta"). The host's libc prints "(null)", so the path no longer matches that
   test and the game opens "(null).skl". Call sites wrap such an argument. */
#ifdef __MWERKS__ /* the original argument, unchanged: not a device */
#define FZGX_MSL_STR(p) (p)
#else
static inline const char *fzgx_msl_str(const char *p) { return p ? p : ""; }
#define FZGX_MSL_STR(p) fzgx_msl_str(p)
#endif

#endif
