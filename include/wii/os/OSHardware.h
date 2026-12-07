#pragma once

#include <common.h>
#include <wii/os/OSContext.h>

CPP_WRAPPER(wii::os)

USING(wii::os::OSContext)

#define DI_DMA_MMADDR 5

extern volatile u32 FIXED_ADDR(DI_HW_REGS[], 0xcd006000);

extern volatile OSContext * FIXED_ADDR(OS_CURRENT_FPU_CONTEXT, 0x800000d8);

CPP_WRAPPER_END()
