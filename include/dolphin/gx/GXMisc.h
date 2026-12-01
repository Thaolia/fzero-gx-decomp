#ifndef DOLPHIN_GX_GXMISC_H
#define DOLPHIN_GX_GXMISC_H
/* GX draw-sync and draw-done callbacks (SDK GXMisc). */
#include <types.h>

typedef void (*GXDrawSyncCallback)(u16 token);
typedef void (*GXDrawDoneCallback)(void);

/* GXSetDrawSyncCallback */
GXDrawSyncCallback fn_80034378(GXDrawSyncCallback callback);
/* GXSetDrawDoneCallback */
GXDrawDoneCallback fn_80034444(GXDrawDoneCallback callback);

#endif
