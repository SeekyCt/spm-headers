#pragma once

#include <common.h>

CPP_WRAPPER(wii::gx)

typedef void (*GXDrawDoneCallback)();
typedef void (*GXDrawSyncCallback)(u16 token);

void GXSetMisc(Unk32 token, Unk32 val);
void GXFlush();
void GXResetWriteGatherPipe();

UNKNOWN_FUNCTION(__GXAbort)
void GXAbortFrame();

void GXSetDrawSync(u16 token);
u16 GXReadDrawSync();

void GXDrawDone();
void GXPixModeSync();

UNKNOWN_FUNCTION(GXTexModeSync)
UNKNOWN_FUNCTION(GXPokeAlphaMode)
UNKNOWN_FUNCTION(GXPokeAlphaRead)
UNKNOWN_FUNCTION(GXPokeAlphaUpdate)
UNKNOWN_FUNCTION(GXPokeBlendMode)
UNKNOWN_FUNCTION(GXPokeColorUpdate)
UNKNOWN_FUNCTION(GXPokeDstAlpha)
UNKNOWN_FUNCTION(GXPokeDither)
UNKNOWN_FUNCTION(GXPokeZMode)
GXDrawSyncCallback GXSetDrawSyncCallback(GXDrawSyncCallback);
UNKNOWN_FUNCTION(GXTokenInterruptHandler)
GXDrawDoneCallback GXSetDrawDoneCallback(GXDrawDoneCallback);
UNKNOWN_FUNCTION(GXFinishInterruptHandler)
UNKNOWN_FUNCTION(__GXPEInit)

CPP_WRAPPER_END()
