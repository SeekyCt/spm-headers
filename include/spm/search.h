#pragma once

#include <common.h>
#include <spm/npcdrv.h>

CPP_WRAPPER(spm::search)

USING(spm::npcdrv::NPCEntry)

typedef struct
{
    u8 unknown_0x000[0x034 - 0x000]; ///< [0x000]
    const char * message; ///< [0x034]
    char msgBuf[32]; ///< [0x038]
    u8 unknown_0x058[0x4a8 - 0x058]; ///< [0x058]
} SearchWork;
SIZE_ASSERT(SearchWork, 0x4a8)

DECOMP_STATIC(SearchWork * search_wp)

const char *searchGetNpcMsg(NPCEntry *npc);

CPP_WRAPPER_END()
