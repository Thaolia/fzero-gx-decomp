/* PAL (GFZP01) data fragment of dol/av/avdisp_tail.c (lot 66): the two diagnostic-string objects lbl_8015AD38 and lbl_8015AD48 of the unit. PAL holds the
 * same 0x120 bytes at +0x2A00 (cmp of the retail DOLs). The marker line of avdisp_tail.c (AVDISP_DIAG) belongs to its functions, it is not copied.
 * USA does not build this file. */
#include "types.h"
#include "dol/avdisp_diagnostics.h"

char lbl_8015AD38[14] __attribute__((aligned(8))) = "Invalid Model";
AvDispDiagnostics lbl_8015AD48 __attribute__((aligned(8))) = {
    "Warning: not effective model.\n",
    "Warning: not skinning model.\n",
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 3, 3, 1, 1, 2, 2, 2, 2, 2, 2, 2, 2},
    "Error <%s>\n",
    "avdisp.c",
    "not enough texobj memory.",
    "Warning: texture init : model <%s> use texno <%d> in tpl invalid.\n"
};
