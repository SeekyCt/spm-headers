#pragma once

#include <common.h>
#include <spm/effdrv.h>

CPP_WRAPPER(spm::eff_pansy_kirakira)

USING(spm::effdrv::EffEntry)

/// @ingroup eff_entry_func
EffEntry * effPansyKirakiraEntry(s32 variant);

CPP_WRAPPER_END()
