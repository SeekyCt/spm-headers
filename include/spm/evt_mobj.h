/*
    Functions used to spawn map objects with the user_func instruction in evt scripts,
    and the functions the objects use internally
*/

#pragma once

#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/mobjdrv.h>

CPP_WRAPPER(spm::evt_mobj)

USING(spm::evtmgr::EvtEntry)
USING(spm::mobjdrv::MobjEntry)

// evt_mobj_sui handles switches, specifically those with a distinctive yellow stand
// clang-format off
enum MobjSuiType
{
    MOBJ_SUI_BLUE,        // Blue Switch
    MOBJ_SUI_RED,         // Red Switch
    MOBJ_SUI_BLUE_BIG,    // Big Blue Switch, requires Thudley to hit
    MOBJ_SUI_RED_BIG,     // Big Red Switch, requires Thudley to hit
    MOBJ_SUI_BLUE_2D,     // 2D-only Blue Switch
    MOBJ_SUI_RED_2D,      // 2D-only Red Switch
    MOBJ_SUI_BLUE_3D,     // 3D-only Blue Switch
    MOBJ_SUI_RED_3D,      // 3D-only Red Switch
    MOBJ_SUI_ZUN,         // Unfinished; red switch with a spinning heart & blue hit effect, disappears on hit
    MOBJ_SUI_RED_NO1,     // Red Switch with a 1 on the side in 3D
    MOBJ_SUI_RED_NO2,     // Red Switch with a 2 on the side in 3D
    MOBJ_SUI_RED_NO3,     // Red Switch with a 3 on the side in 3D
    MOBJ_SUI_RED_NO4,     // Red Switch with a 4 on the side in 3D
    MOBJ_SUI_BLUE_SMALL,  // Very small Blue Switch, player needs similar Z axis to hit
    MOBJ_SUI_RED_SMALL,   // Very small Red Switch, player needs similar Z axis to hit
    MOBJ_SUI_STG3_BLUE,   // 3-3 Switch in the light blue state, toggles to pink on hit
    MOBJ_SUI_STG3_PINK,   // 3-3 Switch in the pink state, toggles to light blue on hit
    MOBJ_SUI_STG3_BLUE_2D // 2D-only Blue Switch, like type 0x04 but with the tile texture
};
// clang-format on

// evt_mobj_blk handles blocks
enum MobjBlkType
{
    MOBJ_BLK_BRICK_BREAKABLE,
    MOBJ_BLK_QUESTION,
    MOBJ_BLK_BRICK_COIN,
    MOBJ_BLK_BRICK_MULTICOIN,
    MOBJ_BLK_USED,
    MOBJ_BLK_LADDER,
    MOBJ_BLK_BREAKABLE_TILE,
    MOBJ_BLK_BRICK_RED,
    MOBJ_BLK_BRICK_2D,
    MOBJ_BLK_BRICK_3D,
    MOBJ_BLK_QUESTION_2D,
    MOBJ_BLK_QUESTION_3D,
    MOBJ_BLK_SWITCH_BLUE_2D,
    MOBJ_BLK_SWITCH_BLUE_3D,
    MOBJ_BLK_SWITCH_RED_2D,
    MOBJ_BLK_SWITCH_RED_3D,
    MOBJ_BLK_FLIP_2D,
    MOBJ_BLK_FLIP_3D,
    MOBJ_BLK_SWITCH_RED_NO1,
    MOBJ_BLK_SWITCH_RED_NO2,
    MOBJ_BLK_SWITCH_RED_NO3,
    MOBJ_BLK_SWITCH_RED_NO4,
    MOBJ_BLK_THROWABLE,
    MOBJ_BLK_COLOUR,
    MOBJ_BLK_SWITCH_RED,
    MOBJ_BLK_SWITCH_BLUE,
    MOBJ_BLK_GRAVITY_VERTICAL,
    MOBJ_BLK_GRAVITY_HORIZONTAL,
    MOBJ_BLK_BLECK_SWITCH_1,
    MOBJ_BLK_BLECK_SWITCH_2,
    MOBJ_BLK_BLECK_SWITCH_3,
    MOBJ_BLK_BLECK_SWITCH_4
};

// evt_mobj_hunmer_blk handles the Yellow Blocks that require Cudge to be broken
enum MobjHunmerBlkType
{
    MOBJ_HUNMER_BLK_SMALL, // Unused
    MOBJ_HUNMER_BLK,
    MOBJ_HUNMER_BLK_STG5, // Big yellow block, front masked like Floro Caverns
    MOBJ_HUNMER_BLK_MACHI // Big yellow block, front masked like a brick in Flipside Outskirts
};

// evt_mobj_thako handles chests
enum MobjThakoType
{
    MOBJ_THAKO,
    MOBJ_THAKO_BIG,
    MOBJ_THAKO_DAN,
    MOBJ_THAKO_DAN_BIG
};

/*
    Saves the game
*/
EVT_DECLARE(mobj_save_blk_sysevt)

// evt_mobj_entry(const char * name, const char * animPoseName)
EVT_DECLARE_USER_FUNC(evt_mobj_entry, 2)

// evt_mobj_delete(const char * name)
EVT_DECLARE_USER_FUNC(evt_mobj_delete, 1)

EVT_UNKNOWN_USER_FUNC(evt_mobj_exec_cancel)

// evt_mobj_hit_onoff(bool on, const char * name)
EVT_DECLARE_USER_FUNC(evt_mobj_hit_onoff, 2)

UNKNOWN_FUNCTION(func_800f3714)

// evt_mobj_get_joint_names(const char * name, const char * a2Name, const char * a3Name)
EVT_DECLARE_USER_FUNC(evt_mobj_get_joint_names, 3)

// evt_mobj_flag_onoff(bool on, bool flag4, const char * name, u32 mask)
EVT_DECLARE_USER_FUNC(evt_mobj_flag_onoff, 4)

UNKNOWN_FUNCTION(func_800f38d8)
UNKNOWN_FUNCTION(func_800f3980)

// evt_mobj_get_position(const char * name, f32& x, f32& y, f32& z)
EVT_DECLARE_USER_FUNC(evt_mobj_get_position, 4)

// evt_mobj_set_position(const char * name, f32 x, f32 y, f32 z)
EVT_DECLARE_USER_FUNC(evt_mobj_set_position, 4)

// evt_mobj_set_scale(const char * name, f32 xScale, f32 yScale, f32 zScale)
EVT_DECLARE_USER_FUNC(evt_mobj_set_scale, 4)

// evt_mobj_set_rotation(const char * name, f32 xRotation, f32 yRotation, f32 zRotation)
EVT_DECLARE_USER_FUNC(evt_mobj_set_rotation, 4)

// evt_mobj_set_anim(const char * mobjName, const char * animName)
EVT_DECLARE_USER_FUNC(evt_mobj_set_anim, 2)

// evt_mobj_wait_animation_end(const char * name, UNUSED)
EVT_DECLARE_USER_FUNC(evt_mobj_wait_animation_end, 2)

UNKNOWN_FUNCTION(evt_mobj_set_interact_script)
UNKNOWN_FUNCTION(evt_mobj_set_item)
UNKNOWN_FUNCTION(func_800f3fa8)
UNKNOWN_FUNCTION(func_800f4018)
EVT_DECLARE_USER_FUNC(evt_mobj_check, 2)
UNKNOWN_FUNCTION(func_800f429c)
s32 mobj_sui(MobjEntry * mobj);
s32 mobj_sui_stg3(MobjEntry * mobj);

// evt_mobj_sui(s32 type, const char * instanceName, f32 x, f32 y, f32 z,
//              EvtScriptCode * hitScript, EvtVar/bool inactive, void * stg3SuiNames)
// stg3SuiNames is an instanceName array exclusively used for sui types 15/16 (Pink/Blue) to toggle
// other switches with types 15/16
EVT_DECLARE_USER_FUNC(evt_mobj_sui, 8)

UNKNOWN_FUNCTION(mobj_jump_kumo)
UNKNOWN_FUNCTION(mobj_big_jump_kumo)
UNKNOWN_FUNCTION(evt_mobj_jump_kumo)
UNKNOWN_FUNCTION(mobj_jumpstand)

// evt_mobj_jumpstand(s32 type, const char * instanceName, f32 x, f32 y, f32 z,
//              EvtScriptCode * interactScript, EvtVar inactive
EVT_DECLARE_USER_FUNC(evt_mobj_jumpstand, 8)

UNKNOWN_FUNCTION(mobj_hunmer_blk)

// evt_mobj_hunmer_blk(s32 type, const char * instanceName, f32 x, f32 y, f32 z,
//              EvtScriptCode * interactScript, EvtVar inactive)
EVT_DECLARE_USER_FUNC(evt_mobj_hunmer_blk, 7)

s32 mobj_zyo(MobjEntry * entry);
UNKNOWN_FUNCTION(func_800f5a48)

// evt_mobj_zyo(const char * name, s32 lockItemId, f32 x, f32 y, f32 z, f32 yRotation,
//              EvtScriptCode * interactScript, EvtScriptCode * openScript, EvtVar inactive)
// The interactScript normally handles window selection logic (although this is NOT hardcoded),
// openScript handles what happens after the lock is opened.
EVT_DECLARE_USER_FUNC(evt_mobj_zyo, 9)

s32 mobj_thako(MobjEntry * entry);

// evt_mobj_thako(s32 type, const char * name, f32 x, f32 y, f32 z, EvtScriptCode * interactScript,
//              EvtScriptCode * openScript, s32 item, EvtVar/bool opened)
EVT_DECLARE_USER_FUNC(evt_mobj_thako, 9)

UNKNOWN_FUNCTION(mobj_kan)

/*
    Spawns a sign mobj

    rotation:
        0 for facing 2d camera
        1 for perpendicular to 2d camera
*/

// evt_mobj_kan(bool rotation, const char * name, f32 x, f32 y, f32 z,
//              EvtScriptCode * interactScript, EvtVar UNUSED)
EVT_DECLARE_USER_FUNC(evt_mobj_kan, 7)

UNKNOWN_FUNCTION(mobj_arrow)

// evt_mobj_arrow(const char * name, f32 x, f32 y, f32 z, UNK arg5)
EVT_DECLARE_USER_FUNC(evt_mobj_arrow, 5)

/*
    Gets the item id for a mobj_blk to drop

    If using a fixed item, returns that
    If using a chance table, returns a random id from that
*/
UNKNOWN_FUNCTION(mobj_blk_decideItem)

s32 mobj_blk(MobjEntry * entry);
s32 mobj_blk_multicoin(MobjEntry * entry);
s32 mobj_blk_breakable(MobjEntry * entry);
s32 mobj_blk_used(MobjEntry * entry);
s32 mobj_blk_ladder(MobjEntry * entry);
s32 mobj_blk_flip(MobjEntry * entry);
s32 mobj_blk_switch(MobjEntry * entry);
s32 mobj_blk_throwable(MobjEntry * entry);
s32 mobj_blk_colour(MobjEntry * entry);
s32 mobj_blk_gravity(MobjEntry * entry);
s32 mobj_blk_bleck_switch(MobjEntry * entry);

/*
    Spawns a block mobj (question, brick & variants)

    types:
        0 = brick block
        1 = question block
        the rest unknown

    6th param can be 2 things:
        s32 itemId
        or
        ChanceEntry * chanceTable
        Format is an array of the following struct, terminated by one with an id of 0
        struct ChanceEntry
        {
            s32 itemId;
            s32 chance;
        }
*/
// evt_mobj_blk(s32 type, char * instanceName, f32 x, f32 y, f32 z,
//              s32 itemId / ChanceEntry * chanceTable, EvtScript * hitScript, bool inactive)
EVT_DECLARE_USER_FUNC(evt_mobj_blk, 8)

UNKNOWN_FUNCTION(mobj_eria_block)

// evt_mobj_eria_block(const char * instanceName, f32 x, f32 y, f32 z,
//              EvtScriptCode * interactScript, bool inactive)
EVT_DECLARE_USER_FUNC(evt_mobj_eria_block, 6)

UNKNOWN_FUNCTION(func_800f97f0)
UNKNOWN_FUNCTION(func_800f9b14)
UNKNOWN_FUNCTION(mobj_fire_block)

// evt_mobj_fire_block(const char * instanceName, f32 x, f32 y, f32 z,
//              s32 numFire, f32 angle, f32 moveDir, UNUSED arg8, bool stationary
// arg8 is technically EvtScriptCode * interactScript, but it's unused and nonfunctional
EVT_DECLARE_USER_FUNC(evt_mobj_fire_block, 9)

UNKNOWN_FUNCTION(mobj_hip_kui)

// evt_mobj_hip_kui(s32 type, const char * instanceName, f32 x, f32 y, f32 z,
//              EvtScriptCode * descendScript, EvtScriptCode * ascendScript, bool state
// type 0 is a medium height post, 1 is tall. state is 1 when ground pounded, else 0
// descendScript activates when ground pounding a post from up --> down; ascendScript activates down
// --> up
EVT_DECLARE_USER_FUNC(evt_mobj_hip_kui, 8)

UNKNOWN_FUNCTION(mobj_kaze)
UNKNOWN_FUNCTION(mobjGetKazePosition)
UNKNOWN_FUNCTION(updateKazePosition)
UNKNOWN_FUNCTION(mobjDeleteKaze)
UNKNOWN_FUNCTION(evt_mobj_kaze)
UNKNOWN_FUNCTION(mobj_save_blk)

/*
    Spawns a save block mobj
*/
// evt_mobj_save_blk(char * instanceName, f32 x, f32 y, f32 z, EvtScriptCode * interactScript)
EVT_DECLARE_USER_FUNC(evt_mobj_save_blk, 5)

CPP_WRAPPER_END()
