#pragma once

#include <common.h>
#include <wii/gx/GXTypes.h>

CPP_WRAPPER(wii::gx)

void GXDrawSphere(u32 stacks, u32 sectors);
UNKNOWN_FUNCTION(GXDrawCubeFace)
UNKNOWN_FUNCTION(GXDrawCube)

CPP_WRAPPER_END()
