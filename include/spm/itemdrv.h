/*
    itemdrv handles in-world items
*/

#pragma once

#include <common.h>
#include <spm/camdrv.h>
#include <spm/effdrv.h>
#include <spm/evtmgr.h>
#include <spm/filemgr.h>
#include <spm/hitdrv.h>
#include <spm/icondrv.h>
#include <spm/memory.h>
#include <spm/winmgr.h>
#include <wii/mtx.h>

CPP_WRAPPER(spm::mobjdrv)

struct _MobjEntry;

CPP_WRAPPER_END()

CPP_WRAPPER(spm::itemdrv)

USING(spm::camdrv::CameraId)
USING(spm::effdrv::EffEntry)
USING(spm::evtmgr::EvtScriptCode)
USING(spm::evtmgr::EvtVar)
USING(spm::filemgr::FileEntry)
USING(spm::hitdrv::HitCheckQuery)
USING(spm::hitdrv::HitObj)
USING(spm::icondrv::IconEntry)
USING(spm::memory::SmartAllocation)
USING(spm::mobjdrv::_MobjEntry)
USING(spm::winmgr::WinmgrEntry)
USING(spm::winmgr::WinmgrSelect)
USING(wii::mtx::Vec2)
USING(wii::mtx::Vec3)

#define ITEM_NAME_MAX 12

enum ItemFlag : u32
{
/* 0x00 */ ITEM_FLAG_ACTIVE, /* Slot used  */
/* 0x01 */ ITEM_FLAG_UNCOLLECTABLE,
/* 0x02 */ ITEM_FLAG_DISPLAY_ANIMPOSE_COLLECTED, /* Changes animpose camid to backdrop when pouch item collected */
/* 0x03 */ ITEM_FLAG_COLLECT,
/* 0x04 */ ITEM_FLAG_BLK_STAY_STILL, /* Will not move & only spin after spawning from a block (e.g. Happy Flower) */
/* 0x05 */ ITEM_FLAG_SPAWNED_2D, /* Movement tends toward X axis (Not meaningful for some action types) */
/* 0x06 */ ITEM_FLAG_SPAWNED_3D, /* ^ but Z axis */
/* 0x07 */ ITEM_FLAG_BACKGROUND,
/* 0x08 */ ITEM_FLAG_FLICKER,
/* 0x09 */ ITEM_FLAG_PERISHABLE, /* Can perish based on item->perishTime */
/* 0x0A */ ITEM_FLAG_LOW_PRIO, /* Can be despawned to free itementry space if there's an overflow */
/* 0x0B */ ITEM_FLAG_INVISIBLE,
/* 0x0C */ ITEM_FLAG_SPIN,
/* 0x0D */ ITEM_FLAG_ASCENDING_FROM_BLK,
/* 0x0E */ ITEM_FLAG_HAPPY_COIN,
/* 0x0F */ ITEM_FLAG_NO_XP_GAIN,
/* 0x10 */ ITEM_FLAG_BLK_REVERSE_MOVE_DIR, /* Never assigned, trig flag */
/* 0x11 */ ITEM_FLAG_LEAP_UNCOLLECTABLE, /* Clears when a leaping pouchitem bounces on a floor or ceiling */
/* 0x12 */ ITEM_FLAG_CAUGHT, /* Caught by Thoreau */
/* 0x13 */ ITEM_FLAG_DISABLE_CATCH, /* Prevents an item from being grabbed by Thoreau */
/* 0x14 */ ITEM_FLAG_DISABLE_3D,
/* 0x15 */ ITEM_FLAG_DISABLE_2D,
/* 0x16 */ ITEM_FLAG_HIT_WATER_SURFACE, /* Slows down falling speed */
/* 0x17 */ ITEM_FLAG_FREEZE, /* Stops animating entirely, becomes uncollectable */
/* 0x18 */ ITEM_FLAG_DISABLE_SHADOW,
/* 0x19 */ ITEM_FLAG_PAUSE_PHYSICS, /* Can still animate, but physics will not update */
/* 0x1A */ ITEM_FLAG_SHOP_DISPLAY, /* Disables catch, collection, and searching */
/* 0x1B */ ITEM_FLAG_SEARCH_HIGHLIGHT, /* Controls red pulse effect when an item is highlighted with Tippi */
/* 0x1C */ ITEM_FLAG_GRAV_DOWN,
/* 0x1D */ ITEM_FLAG_GRAV_UP,
/* 0x1E */ ITEM_FLAG_GRAV_LEFT,
/* 0x1F */ ITEM_FLAG_GRAV_RIGHT
};

enum ItemAction : u16
{
/* 0x0 */ ITEM_ACTION_NULL,
/* 0x1 */ ITEM_ACTION_FALL,
/* 0x2 */ ITEM_ACTION_BLK_COIN_LEAP,
/* 0x3 */ ITEM_ACTION_BLK_ITEM_MOVE,
/* 0x4 */ ITEM_ACTION_MEGA_STAR_LEAP,
/* 0x5 */ ITEM_ACTION_ITEM_LEAP,
/* 0x6 */ ITEM_ACTION_GOLD_BAR_TOSS,
/* 0x7 */ ITEM_ACTION_DELETE,
/* 0x8 */ ITEM_ACTION_POUCH_ITEM_GET,
/* 0x9 */ ITEM_ACTION_ITEM_GET,
/* 0xA */ ITEM_ACTION_CAUGHT,
/* 0xB */ ITEM_ACTION_DROP_FROM_CATCH,
/* 0xC */ ITEM_ACTION_SPACE_ITEM_TOSS
};

typedef struct
{
/* 0x00 */ u32 flags; // bitflags, see ItemFlag enum
/* 0x04 */ char name[ITEM_NAME_MAX];
/* 0x10 */ s16 type;
/* 0x12 */ s16 behaviour;
/* 0x14 */ Vec3 position;
/* 0x20 */ f32 scale;
/* 0x24 */ IconEntry * icon;
/* 0x28 */ s32 animPoseId;
/* 0x2C */ EvtVar switchNumber;
/* 0x30 */ EvtScriptCode * pickupScript;
/* 0x34 */ s16 action; // see ItemAction enum
/* 0x36 */ s16 actionState;
/* 0x38 */ f32 spawnBlkYPos;
/* 0x3C */ f32 moveAngle;
/* 0x40 */ f32 moveAngle2;
/* 0x44 */ Vec2 moveSpeed;
/* 0x4C */ f32 moveSpeedBounceDecay;
/* 0x50 */ u64 time_0x50;
/* 0x58 */ u64 time_0x58;
/* 0x60 */ u64 time_0x60;
/* 0x68 */ u64 time_0x68;
/* 0x70 */ u64 perishTimer;
/* 0x78 */ Unk unknown_0x78;
/* 0x7C */ u32 flagsBackup;
/* 0x80 */ s32 coinSwId;
/* 0x84 */ u8 numLeapSfxPlayed;
} ItemEntry;
SIZE_ASSERT(ItemEntry, 0x88)

typedef struct
{
/* 0x00 */ bool active;
/* 0x01 */ bool isBigCoin;
/* 0x02 */ u8 pad_0x02[2];
/* 0x04 */ Vec3 position;
/* 0x10 */ f32 fallSpeed;
/* 0x14 */ EffEntry * eff; // sparkle effect
/* 0x18 */ ItemEntry * item; // the coin itself
} HappyCoinEntry;
SIZE_ASSERT(HappyCoinEntry, 0x1c)

typedef struct
{
/* 0x00 */ bool active;
/* 0x01 */ u8 pad_0x01[3];
/* 0x04 */ SmartAllocation * entries; // data is HappyCoinEntry * entries[num]
/* 0x08 */ s32 num;
/* 0x0C */ s32 flowerAnimPoseId; // animpose id for the happy flower element on a happy coin
/* 0x10 */ u64 time;
} CoinRainWork;
SIZE_ASSERT(CoinRainWork, 0x18)

typedef struct
{
/* 0x00 */ s32 num; // 0x100
/* 0x04 */ ItemEntry * entries; // array of num
/* 0x08 */ EffEntry * itemGetEff;
/* 0x0C */ WinmgrSelect * invFullSelect;
/* 0x10 */ s32 winmgrEntryId; // multipurpose
/* 0x14 */ u8 unknown_0x14[0x20 - 0x14]; // all unused vars?
/* 0x20 */ char marioPrevPoseName[64]; // updated when an item is collected, but never actually used
/* 0x60 */ s32 msgBoxPausewinId;
/* 0x64 */ s32 tutorialMsgWindowId;
/* 0x68 */ CoinRainWork coinRain;
} ItemWork;
SIZE_ASSERT(ItemWork, 0x80)

DECOMP_STATIC(ItemWork itemdrv_work)
DECOMP_STATIC(ItemWork * itemdrv_wp)

/*
    Returns a pointer to the ItemWork instance
*/
ItemWork * itemGetWork();

/*
    Initialise data used by item functions
*/
void itemInit();
void itemReInit();

/*
    Disp callback for items using an animpose id instead of an icon entry
*/
void itemAnimPoseDisp(CameraId camId, ItemEntry * entry);

/*
    Handles the effect on the player and sound effects of picking up a non-pouch item
*/
void itemCollectEffect(Vec3 * position, s32 type);

/*
    Pauses/unpauses physics updates for all items
*/
void itemPausePhysics();
void itemUnpausePhysics();

/*
    Updates item behavior every frame
*/
void itemMain();

/*
    Spawns an item
    Switch number is the script variable (usually GSWF) indicating if it's already been collected
*/
ItemEntry * itemEntry(const char * name, s32 type, s32 behaviour, f32 x, f32 y, f32 z,
                      EvtScriptCode * pickupScript, EvtVar switchNumber);

/*
    Despawns an item
*/
void itemDelete(const char * name);

/*
    Gets an ItemEntry by name
*/
ItemEntry * itemNameToPtr(const char * name);

/*
    Plays the "leap" sound effect when an item hits the ground
*/
void itemPlayLeapSfx(ItemEntry * entry);

/*
    Handles simple falling physics for items in action type ITEM_ACTION_FALL
*/
void itemFall(ItemEntry * entry);

/*
    Handles physics for multiple complex action types
*/
void itemLeap(ItemEntry * entry);

/*
    Handles an item spawning and rising from inside a block
    Also handles simple moving physics for item types such as Mushrooms and Fast/Slow Flowers
*/
void itemSpawnBlkItem(ItemEntry * entry);

/*
    Handles physics for when an item is dropped or thrown from a full inventory in space (4-1/4-3)
*/
void itemLeapSpace(ItemEntry * entry);

/*
    Displays the text shown when a pouch item is obtained
    dispFunc callback for the WinmgrEntry used in itemCollectPouchItem
*/
void itemGetDisp(WinmgrEntry * window);

/*
    Handles pickup behavior for pouch items
*/
s32 itemCollectPouchItem(ItemEntry * entry);

/*
    Handles most of the pickup behaviour for non-inventory items (deletion, xp, switchNumber etc)
    Calls itemCollectEffect for the rest
*/
s32 itemCollect(s32 entryId, ItemEntry * entry);

/*
    Returns true if the item with the provided name exists & is in action id ITEM_ACTION_POUCH_ITEM_GET
*/
bool itemCheckCollected(const char * name);

/*
    Converts an item type name to the id for that item type
    Type names are the name field from items.txt with the following prefixes
        - ITEM_ID_USE_ for items with ids in the range 65-119 (inclusive)
        - ITEM_ID_COOK_ for items with ids in the range 120-215 (inclusive)
        - ITEM_ID_CARD_ for items with ids in the range 282-537 (inclusive)
    (Items that don't fall within any of these ranges can not be used)
*/
s32 itemTypeNameToId(const char * typeName);

/*
    Returns true if an interacted hitobj should cause an item to register collision detection
    Used as a callback for various item collision check functions
*/
bool itemCheckValidCollision(HitCheckQuery * hcp, HitObj * hitObj);

/*
    Checks for certain collision interactions
*/
HitObj * itemCheckWall(ItemEntry * entry, f32 * x, f32 * y, f32 * z, f32 * moveAngleOut, f32 p6, f32 p7, f32 moveAngleIn);
HitObj * itemCheckFloor(ItemEntry * entry, f32 * x, f32 * y, f32 * z, f32 p5);
HitObj * itemCheckCeiling(ItemEntry * entry, f32 * x, f32 * y, f32 * z, f32 p5);

/*
    Normalizes an item's position about a detected nearby ceiling's position
    Prevents items tossed from a full inventory from being thrown through a ceiling
*/
HitObj * itemCheckNearbyCeiling(ItemEntry * item);

/*
    Extremely buggy; implementation is effectively completely unused in retail
*/
void itemBlkGiveContainingItem(_MobjEntry * mobj);

/*
    Checks if any valid items in the world are interacting with Thoreau in his grab state
*/
ItemEntry * itemCheckCaught(f32 * distance, f32 x, f32 y, f32 z, f32 sclX, f32 sclY);

/*
    Sets up an item to be caught by Thoreau
*/
void itemCatch(ItemEntry * entry);

/*
    Collects an item after grabbing it with Thoreau
*/
void itemCollectFromCatch(ItemEntry * entry);

/*
    Drops an item after grabbing it with Thoreau
    Achieved by bouncing on an enemy after grabbing an item
*/
void itemDropFromCatch(ItemEntry * entry);

/*
    Sets the current animation of an item
    Only works for item entries with an animPoseId
*/
void itemSetAnim(const char * itemName, const char * animName);

/*
    Gets the gravity rotation of an item in degrees
*/
f32 itemGetGravRotation(ItemEntry * entry);

/*
    Checks for the existence of any items in the world with the specified item type
*/
bool itemCheckForType(s32 type);

/*
    Sets position, fall speed, and sparkle effects for a coin rain Happy Coin
*/
void itemActivateHappyCoin(s32 entryId, HappyCoinEntry * entry);

/*
    Initiates Happy Flower coin rain
*/
void itemCoinRainInit();

/*
    Disables coin rain
*/
void itemDisableCoinRain();

/*
    Disp callback for the flower element on a Happy Coin
*/
void itemCoinRainDisp(CameraId camId, Unk param_2);

/*
    Updates coin rain state & happy coin entries
*/
void itemCoinRainMain();

/*
    Removes a happy coin's flower element when collected
*/
void itemDeleteHappyCoinEff(ItemEntry * entry);

CPP_WRAPPER_END()
