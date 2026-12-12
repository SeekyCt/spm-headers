/*
    seqdrv functions control the main loops of the game. One sequence is active at
    a time: its init function runs first, then its main function is ran every
    frame, and its exit function runs when changing to another sequence.
*/

#pragma once

#include <common.h>
#include <spm/seqdef.h>

CPP_WRAPPER(spm::seqdrv)

USING(spm::seqdef::SeqFunc)

enum SeqdrvSeq
{
    SEQ_LOGO,
    SEQ_TITLE,
    SEQ_GAME,
    SEQ_MAPCHANGE,
    SEQ_GAMEOVER,
    SEQ_LOAD
};

typedef struct _SeqWork
{
    s32 seq;  ///< [0x00] enum above, or -1 if none
    s32 stage;  ///< [0x04] number used by the seq_ functions to track their progress
    const char * p0;  ///< [0x08] parameter for seq function, only used in MapChange (map name)
    const char * p1;  ///< [0x0C] parameter for seq function, only used in MapChange (door name)
    u8 unknown_0x10[0x20 - 0x10]; ///< [0x10]
    SeqFunc * afterFunc;  ///< [0x20] ran after every call to the main SeqFunc if not null
} SeqWork;
SIZE_ASSERT(SeqWork, 0x24)

DECOMP_STATIC(SeqWork seqWork)

/*
    Initialises data used by seqdrv functions
*/
void seqInit_SPMARIO();

/*
    Calls all init, main & exit functions based on now_seq & next_seq
*/
void seqMain();

/*
    Sets the current sequence and its prameters
*/
void seqSetSeq(s32 seqNum, const char * p0, const char * p1);

/*
    Returns now_seq or 0 if equal to -1
*/
s32 seqGetSeq();

CPP_WRAPPER_END()
