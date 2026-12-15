/*
    npcdrv handles the spawning, updating and deleting of NPCs ('actors') in the game
    NPCS include enemies, friendly characters and some projectiles, but not players or MOBJ
*/

#pragma once

#include <common.h>
#include <spm/evtmgr.h>
#include <spm/hitdrv.h>
#include <spm/setup_data.h>
#include <wii/mtx.h>

CPP_WRAPPER(spm::npcdrv)

USING(spm::evtmgr::EvtScriptCode)
USING(spm::hitdrv::HitObj)
USING(spm::setup_data::MiscSetupDataV6)
USING(wii::mtx::Vec3)

#define NPCTRIBE_MAX 535
#define NPCTEMPLATE_MAX 435

enum NPCTribeId
{
    NPC_GOOMBA = 0, ///< [0x0]
    NPC_FLIP_GOOMBA = 1, ///< [0x1]
    NPC_DARK_GOOMBA = 2, ///< [0x2]
    NPC_GLOOMBA = 3, ///< [0x3]
    NPC_SPIKED_GOOMBA = 4, ///< [0x4]
    NPC_UNUSED_SPIKED_GOOMBA = 5, ///< [0x5]
    NPC_DARK_SPIKED_GOOMBA = 6, ///< [0x6]
    NPC_PARAGOOMBA = 7, ///< [0x7]
    NPC_DARK_PARAGOOMBA = 8, ///< [0x8]
    NPC_HEADBONK_GOOMBA = 9, ///< [0x9]
    NPC_DARK_HEADBONK_GOOMBA = 10, ///< [0xa]
    NPC_KOOPA_TROOPA = 11, ///< [0xb]
    NPC_KOOPA_TROOPA_STG3 = 12, ///< [0xc]
    NPC_KOOPA_TROOPA_NO_BOUNCE = 13, ///< [0xd]
    NPC_RED_KOOPA = 14, ///< [0xe]
    NPC_FLIP_RED_KOOPA = 15, ///< [0xf]
    NPC_DARK_KOOPA = 16, ///< [0x10]
    NPC_MEGA_KOOPA = 17, ///< [0x11]
    NPC_KOOPATROL = 18, ///< [0x12]
    NPC_DARK_KOOPATROL = 19, ///< [0x13]
    NPC_PARATROOPA = 20, ///< [0x14]
    NPC_PARATROOPA_STG3 = 21, ///< [0x15]
    NPC_RED_PARATROOPA = 22, ///< [0x16]
    NPC_FLIP_RED_PARATROOPA = 23, ///< [0x17]
    NPC_DARK_PARATROOPA = 24, ///< [0x18]
    NPC_BUZZY_BEETLE = 25, ///< [0x19]
    NPC_CEILING_BUZZY_BEETLE = 26, ///< [0x1a]
    NPC_SPIKE_TOP = 27, ///< [0x1b]
    NPC_CEILING_SPIKE_TOP = 28, ///< [0x1c]
    NPC_DARK_SPIKE_TOP = 29, ///< [0x1d]
    NPC_PARABUZZY = 30, ///< [0x1e]
    NPC_SPIKY_PARABUZZY = 31, ///< [0x1f]
    NPC_STONE_BUZZY = 32, ///< [0x20]
    NPC_DARK_STONE_BUZZY = 33, ///< [0x21]
    NPC_LAKITU = 34, ///< [0x22]
    NPC_FLIP_LAKITU = 35, ///< [0x23]
    NPC_SPINY = 36, ///< [0x24]
    NPC_FLIP_SPINY = 37, ///< [0x25]
    NPC_DARK_SPINY = 38, ///< [0x26]
    NPC_DRY_BONES = 39, ///< [0x27]
    NPC_DRY_BONES_PROJ = 40, ///< [0x28]
    NPC_DULL_BONES = 41, ///< [0x29]
    NPC_DULL_BONES_PROJ = 42, ///< [0x2a]
    NPC_DARK_DULL_BONES = 43, ///< [0x2b]
    NPC_DARK_DULL_BONES_PROJ = 44, ///< [0x2c]
    NPC_HAMMER_BRO = 45, ///< [0x2d]
    NPC_HAMMER_BRO_PROJ = 46, ///< [0x2e]
    NPC_FLIP_HAMMER_BRO = 47, ///< [0x2f]
    NPC_FLIP_HAMMER_BRO_PROJ = 48, ///< [0x30]
    NPC_DARK_HAMMER_BRO = 49, ///< [0x31]
    NPC_DARK_HAMMER_BRO_PROJ = 50, ///< [0x32]
    NPC_BOOMERANG_BRO = 51, ///< [0x33]
    NPC_BOOMERANG_BRO_PROJ = 52, ///< [0x34]
    NPC_FLIP_BOOMERANG_BRO = 53, ///< [0x35]
    NPC_FLIP_BOOMERANG_BRO_PROJ = 54, ///< [0x36]
    NPC_DARK_BOOMERANG_BRO = 55, ///< [0x37]
    NPC_DARK_BOOMERANG_BRO_PROJ = 56, ///< [0x38]
    NPC_FIRE_BRO = 57, ///< [0x39]
    NPC_FIRE_BRO_PROJ = 58, ///< [0x3a]
    NPC_FLIP_FIRE_BRO = 59, ///< [0x3b]
    NPC_FLIP_FIRE_BRO_PROJ = 60, ///< [0x3c]
    NPC_DARK_FIRE_BRO = 61, ///< [0x3d]
    NPC_DARK_FIRE_BRO_PROJ = 62, ///< [0x3e]
    NPC_MAGIKOOPA = 63, ///< [0x3f]
    NPC_BROOM_MAGIKOOPA = 64, ///< [0x40]
    NPC_MAGIKOOPA_PROJ = 65, ///< [0x41]
    NPC_DARK_MAGIKOOPA = 66, ///< [0x42]
    NPC_DARK_BROOM_MAGIKOOPA = 67, ///< [0x43]
    NPC_DARK_MAGIKOOPA_PROJ = 68, ///< [0x44]
    NPC_KOOPA_STRIKER = 69, ///< [0x45]
    NPC_KOOPA_STRIKER_PROJ = 70, ///< [0x46]
    NPC_TOOPA_STRIKER = 71, ///< [0x47]
    NPC_TOOPA_STRIKER_PROJ = 72, ///< [0x48]
    NPC_SOOPA_STRIKER = 73, ///< [0x49]
    NPC_SOOPA_STRIKER_PROJ = 74, ///< [0x4a]
    NPC_DARK_STRIKER = 75, ///< [0x4b]
    NPC_DARK_STRIKER_PROJ = 76, ///< [0x4c]
    NPC_PIRANHA_PLANT = 77, ///< [0x4d]
    NPC_POISON_PIRANHA = 78, ///< [0x4e]
    NPC_POISON_PIRANHA_BREATH = 79, ///< [0x4f]
    NPC_FROST_PIRANHA = 80, ///< [0x50]
    NPC_FROST_PIRANHA_BREATH = 81, ///< [0x51]
    NPC_BULLET_BILL = 82, ///< [0x52]
    NPC_BILL_BLASTER = 83, ///< [0x53]
    NPC_BOO = 84, ///< [0x54]
    NPC_DARK_BOO = 85, ///< [0x55]
    NPC_DARK_DARK_BOO = 86, ///< [0x56]
    NPC_ATOMIC_BOO = 87, ///< [0x57]
    NPC_GREEN_CHEEP_CHEEP = 88, ///< [0x58]
    NPC_RED_CHEEP_CHEEP = 89, ///< [0x59]
    NPC_FLIP_GREEN_CHEEP_CHEEP = 90, ///< [0x5a]
    NPC_BLOOPER = 91, ///< [0x5b]
    NPC_FLIP_BLOOPER = 92, ///< [0x5c]
    NPC_BITTACUDA = 93, ///< [0x5d]
    NPC_CLUBBA = 94, ///< [0x5e]
    NPC_DARK_CLUBBA = 95, ///< [0x5f]
    NPC_FUZZY = 96, ///< [0x60]
    NPC_PINK_FUZZY = 97, ///< [0x61]
    NPC_DARK_FUZZY = 98, ///< [0x62]
    NPC_BALD_CLEFT = 99, ///< [0x63]
    NPC_MOON_CLEFT = 100, ///< [0x64]
    NPC_DARK_CLEFT = 101, ///< [0x65]
    NPC_POKEY = 102, ///< [0x66]
    NPC_POKEY_PROJ = 103, ///< [0x67]
    NPC_POISON_POKEY = 104, ///< [0x68]
    NPC_POISON_POKEY_PROJ = 105, ///< [0x69]
    NPC_DARK_POKEY = 106, ///< [0x6a]
    NPC_DARK_POKEY_PROJ = 107, ///< [0x6b]
    NPC_SWOOPER = 108, ///< [0x6c]
    NPC_RUFF_PUFF = 109, ///< [0x6d]
    NPC_RUFF_PUFF_PROJ = 110, ///< [0x6e]
    NPC_DARK_RUFF_PUFF = 111, ///< [0x6f]
    NPC_DARK_RUFF_PUFF_PROJ = 112, ///< [0x70]
    NPC_SPANIA = 113, ///< [0x71]
    NPC_DARK_SPANIA = 114, ///< [0x72]
    NPC_CRAZEE_DAYZEE = 115, ///< [0x73]
    NPC_CRAZEE_DAYZEE_PROJ = 116, ///< [0x74]
    NPC_AMAZY_DAYZEE = 117, ///< [0x75]
    NPC_AMAZY_DAYZEE_PROJ = 118, ///< [0x76]
    NPC_DARK_DAYZEE = 119, ///< [0x77]
    NPC_DARK_DAYZEE_PROJ = 120, ///< [0x78]
    NPC_LAVA_BUBBLE = 121, ///< [0x79]
    NPC_CHAIN_CHOMP = 122, ///< [0x7a]
    NPC_RED_CHOMP = 123, ///< [0x7b]
    NPC_DARK_CHOMP = 124, ///< [0x7c]
    NPC_SQUIGLET = 125, ///< [0x7d]
    NPC_SQUIG = 126, ///< [0x7e]
    NPC_SQUIG_PROJ = 127, ///< [0x7f]
    NPC_SQUOG = 128, ///< [0x80]
    NPC_SQUOG_PROJ = 129, ///< [0x81]
    NPC_SQUOINKER = 130, ///< [0x82]
    NPC_SQUOINKER_PROJ = 131, ///< [0x83]
    NPC_DARK_SQUIGLET = 132, ///< [0x84]
    NPC_DARK_SQUIGLET_PROJ = 133, ///< [0x85]
    NPC_SPROING_OING = 134, ///< [0x86]
    NPC_MINI_SPROING = 135, ///< [0x87]
    NPC_BOING_OING = 136, ///< [0x88]
    NPC_MINI_BOING = 137, ///< [0x89]
    NPC_ZOING_OING = 138, ///< [0x8a]
    NPC_MINI_ZOING = 139, ///< [0x8b]
    NPC_DARK_SPROING_OING = 140, ///< [0x8c]
    NPC_DARK_MINI_SPROING = 141, ///< [0x8d]
    NPC_BOOMBOXER = 142, ///< [0x8e]
    NPC_BOOMBOXER_PROJ = 143, ///< [0x8f]
    NPC_BEEPBOXER = 144, ///< [0x90]
    NPC_BEEPBOXER_PROJ = 145, ///< [0x91]
    NPC_BLASTBOXER = 146, ///< [0x92]
    NPC_BLASTBOXER_PROJ = 147, ///< [0x93]
    NPC_DARK_BOOMBOXER = 148, ///< [0x94]
    NPC_DARK_BOOMBOXER_PROJ = 149, ///< [0x95]
    NPC_MISTER_I = 150, ///< [0x96]
    NPC_MISTER_I_PROJ = 151, ///< [0x97]
    NPC_RED_I = 152, ///< [0x98]
    NPC_RED_I_PROJ = 153, ///< [0x99]
    NPC_DARK_I = 154, ///< [0x9a]
    NPC_DARK_I_PROJ = 155, ///< [0x9b]
    NPC_SHLURP = 156, ///< [0x9c]
    NPC_SHLORP = 157, ///< [0x9d]
    NPC_DARK_SHLURP = 158, ///< [0x9e]
    NPC_GROWMEBA = 159, ///< [0x9f]
    NPC_BLOMEBA = 160, ///< [0xa0]
    NPC_CHROMEBA = 161, ///< [0xa1]
    NPC_DARK_GROWMEBA = 162, ///< [0xa2]
    NPC_TILEOID_G = 163, ///< [0xa3]
    NPC_TILEOID_B = 164, ///< [0xa4]
    NPC_TILEOID_R = 165, ///< [0xa5]
    NPC_TILEOID_Y = 166, ///< [0xa6]
    NPC_DARK_TILEOID = 167, ///< [0xa7]
    NPC_JAWBUS = 168, ///< [0xa8]
    NPC_RAWBUS = 169, ///< [0xa9]
    NPC_GAWBUS = 170, ///< [0xaa]
    NPC_DARK_JAWBUS = 171, ///< [0xab]
    NPC_BIGMEOW = 172, ///< [0xac]
    NPC_PATROLMEOW = 173, ///< [0xad]
    NPC_AIRMEOW = 174, ///< [0xae]
    NPC_SURPRISEMEOW = 175, ///< [0xaf]
    NPC_MEOWBOMB_FRANCIS = 176, ///< [0xb0]
    NPC_MEOWBOMB_SURPRISEMEOW = 177, ///< [0xb1]
    NPC_JELLIEN = 178, ///< [0xb2]
    NPC_FOTON = 179, ///< [0xb3]
    NPC_FOTON_PROJ = 180, ///< [0xb4]
    NPC_WARPID = 181, ///< [0xb5]
    NPC_EELIGON = 182, ///< [0xb6]
    NPC_EELIGON_SEG = 183, ///< [0xb7]
    NPC_HOOLIGON = 184, ///< [0xb8]
    NPC_HOOLIGON_SEG = 185, ///< [0xb9]
    NPC_DARK_EELIGON = 186, ///< [0xba]
    NPC_DARK_EELIGON_SEG = 187, ///< [0xbb]
    NPC_LONGATOR = 188, ///< [0xbc]
    NPC_LONGADILE = 189, ///< [0xbd]
    NPC_DARK_LONGATOR = 190, ///< [0xbe]
    NPC_CHOPPA = 191, ///< [0xbf]
    NPC_COPTA = 192, ///< [0xc0]
    NPC_DARK_CHOPPA = 193, ///< [0xc1]
    NPC_BARRIBAD = 194, ///< [0xc2]
    NPC_BARRIBAD_PROJ = 195, ///< [0xc3]
    NPC_SOBARRIBAD = 196, ///< [0xc4]
    NPC_SOBARRIBAD_PROJ = 197, ///< [0xc5]
    NPC_DARK_BARRIBAD = 198, ///< [0xc6]
    NPC_DARK_BARRIBAD_PROJ = 199, ///< [0xc7]
    NPC_PIGARITHM = 200, ///< [0xc8]
    NPC_HOGARITHM = 201, ///< [0xc9]
    NPC_DARK_PIGARITHM = 202, ///< [0xca]
    NPC_FLORO_CRAGNIEN_TRIANGLE = 203, ///< [0xcb]
    NPC_FLORO_CRAGNIEN_CIRCLE = 204, ///< [0xcc]
    NPC_FLORO_SAPIEN_YELLOW = 205, ///< [0xcd]
    NPC_FLORO_SAPIEN_YELLOW_HEAD = 206, ///< [0xce]
    NPC_FLORO_SAPIEN_PURPLE = 207, ///< [0xcf]
    NPC_FLORO_SAPIEN_PURPLE_HEAD = 208, ///< [0xd0]
    NPC_FLORO_SAPIEN_RED = 209, ///< [0xd1]
    NPC_FLORO_SAPIEN_RED_HEAD = 210, ///< [0xd2]
    NPC_NINJOE = 211, ///< [0xd3]
    NPC_NINJOE_SHURIKEN = 212, ///< [0xd4]
    NPC_NINJOE_BOMB = 213, ///< [0xd5]
    NPC_NINJOHN = 214, ///< [0xd6]
    NPC_NINJOHN_SHURIKEN = 215, ///< [0xd7]
    NPC_NINJOHN_BOMB = 216, ///< [0xd8]
    NPC_NINJERRY = 217, ///< [0xd9]
    NPC_NINJERRY_SHURIKEN = 218, ///< [0xda]
    NPC_NINJERRY_BOMB = 219, ///< [0xdb]
    NPC_DARK_NINJOE = 220, ///< [0xdc]
    NPC_DARK_NINJOE_SHURIKEN = 221, ///< [0xdd]
    NPC_DARK_NINJOE_BOMB = 222, ///< [0xde]
    NPC_SKELLOBIT = 223, ///< [0xdf]
    NPC_FLIP_SKELLOBIT = 224, ///< [0xe0]
    NPC_DARK_SKELLOBIT = 225, ///< [0xe1]
    NPC_SPIKY_SKELLOBIT = 226, ///< [0xe2]
    NPC_FLIP_SPIKY_SKELLOBIT = 227, ///< [0xe3]
    NPC_DARK_SPIKY_SKELLOBIT = 228, ///< [0xe4]
    NPC_SKELLOBOMBER_HEAD = 229, ///< [0xe5]
    NPC_FLIP_SKELLOBOMBER_HEAD = 230, ///< [0xe6]
    NPC_SKELLOBOMBER_HEAD_PROJ = 231, ///< [0xe7]
    NPC_SKELLOBOMBER_WITH_SKELLOBAIT = 232, ///< [0xe8]
    NPC_FLIP_SKELLOBOMBER_WITH_SKELLOBAIT = 233, ///< [0xe9]
    NPC_SKELLOBAIT = 234, ///< [0xea]
    NPC_SPIKY_SKELLOBAIT = 235, ///< [0xeb]
    NPC_SKELLOBAIT_BREATH = 236, ///< [0xec]
    NPC_MAGIBLOT_B = 237, ///< [0xed]
    NPC_MAGIBLOT_B_PROJ = 238, ///< [0xee]
    NPC_MAGIBLOT_R = 239, ///< [0xef]
    NPC_MAGIBLOT_R_RPOJ = 240, ///< [0xf0]
    NPC_MAGIBLOT_Y = 241, ///< [0xf1]
    NPC_MAGIBLOT_Y_PROJ = 242, ///< [0xf2]
    NPC_DARK_MAGIBLOT = 243, ///< [0xf3]
    NPC_DARK_MAGIBLOT_PROJ = 244, ///< [0xf4]
    NPC_CURSYA = 245, ///< [0xf5]
    NPC_BACK_CURSYA = 246, ///< [0xf6]
    NPC_TECH_CURSYA = 247, ///< [0xf7]
    NPC_HEAVY_CURSYA = 248, ///< [0xf8]
    NPC_REVERSYA_CURSYA = 249, ///< [0xf9]
    NPC_DARK_CURSYA = 250, ///< [0xfa]
    NPC_DARK_TECH_CURSYA = 251, ///< [0xfb]
    NPC_DARK_HEAVY_CURSYA = 252, ///< [0xfc]
    NPC_DARK_REVERSYA_CURSYA = 253, ///< [0xfd]
    NPC_MEGABITE = 254, ///< [0xfe]
    NPC_GIGABITE = 255, ///< [0xff]
    NPC_DARK_MEGABITE = 256, ///< [0x100]
    NPC_MUTH = 257, ///< [0x101]
    NPC_MEGA_MUTH = 258, ///< [0x102]
    NPC_DARK_MUTH = 259, ///< [0x103]
    NPC_GNIP_HOWL = 260, ///< [0x104]
    NPC_GNAW_GROWL = 261, ///< [0x105]
    NPC_UNDERHAND_TYPE1 = 262, ///< [0x106]
    NPC_UNDERHAND_TYPE2 = 263, ///< [0x107]
    NPC_UNDERHAND_TYPE3 = 264, ///< [0x108]
    NPC_THWOMP = 265, ///< [0x109]
    NPC_SPINY_TROMP = 266, ///< [0x10a]
    NPC_SPIKY_TROMP = 267, ///< [0x10b]
    NPC_ZOMBIE_SHROOM = 268, ///< [0x10c]
    NPC_GHOUL_SHROOM = 269, ///< [0x10d]
    NPC_OCHUNKS_STG1 = 270, ///< [0x10e]
    NPC_OCHUNKS_STG5_2 = 271, ///< [0x10f]
    NPC_OCHUNKS_STG5_4 = 272, ///< [0x110]
    NPC_OCHUNKS_STG8 = 273, ///< [0x111]
    NPC_OCHUNKS_STG5_BLOCK_SMALL = 274, ///< [0x112]
    NPC_OCHUNKS_STG5_BLOCK_MEDIUM = 275, ///< [0x113]
    NPC_OCHUNKS_STG5_BLOCK_LARGE = 276, ///< [0x114]
    NPC_OCHUNKS_STG8_BLOCK_SMALL = 277, ///< [0x115]
    NPC_OCHUNKS_STG8_BLOCK_MEDIUM = 278, ///< [0x116]
    NPC_OCHUNKS_STG8_BLOCK_LARGE = 279, ///< [0x117]
    NPC_MIMI_STG2 = 280, ///< [0x118]
    NPC_MIMI_STG2_RUBEE = 281, ///< [0x119]
    NPC_MIMI_STG6 = 282, ///< [0x11a]
    NPC_MIMI_STG6_RUBEE = 283, ///< [0x11b]
    NPC_MIMI_STG8 = 284, ///< [0x11c]
    NPC_MIMI_STG8_RUBEE = 285, ///< [0x11d]
    NPC_DIMENTIO_STG3 = 286, ///< [0x11e]
    NPC_DIMENTIO_STG3_CLONE = 287, ///< [0x11f]
    NPC_DIMENTIO_STG3_MAGIC = 288, ///< [0x120]
    NPC_DIMENTIO_STG5 = 289, ///< [0x121]
    NPC_DIMENTIO_STG5_CLONE = 290, ///< [0x122]
    NPC_DIMENTIO_STG5_MAGIC = 291, ///< [0x123]
    NPC_DIMENTIO_STG8 = 292, ///< [0x124]
    NPC_DIMENTIO_STG8_CLONE = 293, ///< [0x125]
    NPC_DIMENTIO_STG8_MAGIC = 294, ///< [0x126]
    NPC_MR_L = 295, ///< [0x127]
    NPC_BROBOT = 296, ///< [0x128]
    NPC_BROBOT_BIG_MISSILE = 297, ///< [0x129]
    NPC_BROBOT_EYE_BEAM = 298, ///< [0x12a]
    NPC_BROBOT_SMALL_MISSILE = 299, ///< [0x12b]
    NPC_BROBOT_LTYPE = 300, ///< [0x12c]
    NPC_BROBOT_LTYPE_MUSTACHE = 301, ///< [0x12d]
    NPC_BROBOT_LTYPE_HAND = 302, ///< [0x12e]
    NPC_BROBOT_LTYPE_MISSILE = 303, ///< [0x12f]
    NPC_NASTASIA = 304, ///< [0x130]
    NPC_COUNT_BLECK = 305, ///< [0x131]
    NPC_BLECK_SMALL_PORTAL = 306, ///< [0x132]
    NPC_BLECK_LARGE_PORTAL = 307, ///< [0x133]
    NPC_BLECK_DUMMY = 308, ///< [0x134]
    NPC_SUPER_DIMENTIO = 309, ///< [0x135]
    NPC_SUPER_DIMENTIO_BLOCK = 310, ///< [0x136]
    NPC_SUPER_DIMENTIO_BLOCK_PROJ = 311, ///< [0x137]
    NPC_SUPER_DIMENTIO_8BIT_LUIGI = 312, ///< [0x138]
    NPC_FRACKTAIL = 313, ///< [0x139]
    NPC_WRACKTAIL = 314, ///< [0x13a]
    NPC_BOWSER_STG3 = 315, ///< [0x13b]
    NPC_BOWSER_STG7 = 316, ///< [0x13c]
    NPC_BIG_BLOOPER = 317, ///< [0x13d]
    NPC_FRANCIS = 318, ///< [0x13e]
    NPC_KING_CROACUS = 319, ///< [0x13f]
    NPC_CROACUS_SEGMENT_PINK = 320, ///< [0x140]
    NPC_CROACUS_SEGMENT_ORANGE = 321, ///< [0x141]
    NPC_CROACUS_SEGMENT_BLUE = 322, ///< [0x142]
    NPC_CROACUS_PROJ = 323, ///< [0x143]
    NPC_UNDERCHOMP_RED = 324, ///< [0x144]
    NPC_UNDERCHOMP_BLUE = 325, ///< [0x145]
    NPC_UNDERCHOMP_YELLOW = 326, ///< [0x146]
    NPC_BONECHILL = 327, ///< [0x147]
    NPC_BONECHILL_ICE_BULLET = 328, ///< [0x148]
    NPC_BONECHILL_ICICLE = 329, ///< [0x149]
    NPC_DARK_MARIO = 330, ///< [0x14a]
    NPC_DARK_LUIGI = 331, ///< [0x14b]
    NPC_DARK_PEACH = 332, ///< [0x14c]
    NPC_DARK_BOWSER = 333, ///< [0x14d]
    NPC_SHELL_SHOCK_SMALL = 334, ///< [0x14e]
    NPC_SHELL_SHOCK_LARGE = 335, ///< [0x14f]
    NPC_KINKAI = 336, ///< [0x150]
    NPC_KINKAI3 = 337, ///< [0x151]
    NPC_CHERBIL = 440, ///< [0x1b8]
    NPC_CHERBIL_PROJ = 441, ///< [0x1b9]
    NPC_POISON_CHERBIL = 442, ///< [0x1ba]
    NPC_POISON_CHERBIL_PROJ = 443, ///< [0x1bb]
    NPC_ICE_CHERBIL = 444, ///< [0x1bc]
    NPC_ICE_CHERBIL_PROJ = 445, ///< [0x1bd]
    NPC_DARK_CHERBIL = 446, ///< [0x1be]
    NPC_DARK_CHERBIL_SLEEP_PROJ = 447, ///< [0x1bf]
    NPC_DARK_CHERBIL_ICE_PROJ = 448, ///< [0x1c0]
    NPC_DARK_CHERBIL_POISON_PROJ = 449, ///< [0x1c1]
    NPC_FRACKLE = 450, ///< [0x1c2]
    NPC_WRACKLE = 451, ///< [0x1c3]
    NPC_WRACKLE_PROJ = 452, ///< [0x1c4]
    NPC_UNUSED_KOOPA_STRIKER = 462, ///< [0x1ce]
    NPC_UNUSED_KOOPA_STRIKER_SHELL = 463, ///< [0x1cf]
    NPC_UNUSED_GLOOMBA = 464, ///< [0x1d0]
    NPC_SHADY_KOOPA = 465, ///< [0x1d1]
    NPC_FLIP_SHADY_KOOPA = 466, ///< [0x1d2]
    NPC_DARK_SHADY_KOOPA = 467, ///< [0x1d3]
    NPC_SHADY_PARATROOPA = 468, ///< [0x1d4]
    NPC_FLIP_SHADY_PARATROOPA = 469, ///< [0x1d5]
    NPC_FLIP_BUZZY_BEETLE = 470, ///< [0x1d6]
    NPC_FLIP_SPIKE_TOP = 471, ///< [0x1d7]
    NPC_SPINY_CEILING = 472, ///< [0x1d8]
    NPC_GREEN_MAGIKOOPA = 473, ///< [0x1d9]
    NPC_GREEN_BROOM_MAGIKOOPA = 474, ///< [0x1da]
    NPC_GREEN_MAGIKOOPA_PROJ = 475, ///< [0x1db]
    NPC_WHITE_MAGIKOOPA = 476, ///< [0x1dc]
    NPC_WHITE_BROOM_MAGIKOOPA = 477, ///< [0x1dd]
    NPC_WHITE_MAGIKOOPA_PROJ = 478, ///< [0x1de]
    NPC_RED_MAGIKOOPA = 479, ///< [0x1df]
    NPC_RED_BROOM_MAGIKOOPA = 480, ///< [0x1e0]
    NPC_RED_MAGIKOOPA_PROJ = 481, ///< [0x1e1]
    NPC_PIRANHA_PLANT_UPSIDE_DOWN = 482, ///< [0x1e2]
    NPC_POISON_PIRANHA_UPSIDE_DOWN = 483, ///< [0x1e3]
    NPC_FROST_PIRANHA_UPSIDE_DOWN = 484, ///< [0x1e4]
    NPC_BANDIT = 485, ///< [0x1e5]
    NPC_BADGE_BANDIT = 486, ///< [0x1e6]
    NPC_BADGE_BANDIT2 = 487, ///< [0x1e7]
    NPC_PIDER = 488, ///< [0x1e8]
    NPC_PIDER_PROJ = 489, ///< [0x1e9]
    NPC_ARANTULA = 490, ///< [0x1ea]
    NPC_ARANTULA_PROJ = 491, ///< [0x1eb]
    NPC_SWOOPULA = 492, ///< [0x1ec]
    NPC_RUFF_PUFF_UNUSED = 493, ///< [0x1ed]
    NPC_RUFF_PUFF_UNUSED_PROJ = 494, ///< [0x1ee]
    NPC_SPINIA = 495, ///< [0x1ef]
    NPC_SPUNIA = 496, ///< [0x1f0]
    NPC_DARK_BACK_CURSYA = 497, ///< [0x1f1]
    NPC_DARK_ATOMIC_BOO = 498, ///< [0x1f2]
    NPC_UNDERCHOMP_RED2 = 499, ///< [0x1f3]
    NPC_UNDERCHOMP_BLUE2 = 500, ///< [0x1f4]
    NPC_UNDERCHOMP_YELLOW2 = 501, ///< [0x1f5]
    NPC_BOMBSHELL_BILL = 502, ///< [0x1f6]
    NPC_BOMBSHELL_BILL_BLASTER = 503, ///< [0x1f7]
    NPC_GREEN_BOOMBOXER = 504, ///< [0x1f8]
    NPC_GREEN_BOOMBOXER_PROJ = 505, ///< [0x1f9]
    NPC_PURPLE_MUTH = 506, ///< [0x1fa]
    NPC_TEST_GAZIPIO1 = 507, ///< [0x1fb]
    NPC_TEST_GAZIPIO2 = 508, ///< [0x1fc]
    NPC_TEST_GAZIPIO3 = 509, ///< [0x1fd]
    NPC_SPIKE_TOP_UNUSED = 510, ///< [0x1fe]
    NPC_BROBOT_LTYPE_HAND2 = 511, ///< [0x1ff]
    NPC_BROBOT_LTYPE_HAND3 = 512, ///< [0x200]
    NPC_BROBOT_LTYPE_FOOT1 = 513, ///< [0x201]
    NPC_BROBOT_LTYPE_FOOT2 = 514, ///< [0x202]
    NPC_MONTY_MOLE = 516, ///< [0x204]
    NPC_MONTY_MOLE_PROJ = 517, ///< [0x205]
    NPC_DRY_BONES_PARTS = 518, ///< [0x206]
    NPC_GOOMBA_UNUSED1 = 519, ///< [0x207]
    NPC_GOOMBA_UNUSED2 = 520, ///< [0x208]
    NPC_LAVA_BUBBLE_UNUSED1 = 521, ///< [0x209]
    NPC_WIGGLER_SHORT = 522, ///< [0x20a]
    NPC_WIGGLER_LONG = 523, ///< [0x20b]
    NPC_KOOPA_TROOPA_UNUSED = 524, ///< [0x20c]
    NPC_GOOMBA_UNUSED3 = 525, ///< [0x20d]
    NPC_GOOMBA_UNUSED4 = 526, ///< [0x20e]
    NPC_GOOMBA_UNUSED5 = 527, ///< [0x20f]
    NPC_KAMIKAZE_GOOMBA = 528, ///< [0x210]
    NPC_DRY_BONES_UNUSED = 529, ///< [0x211]
    NPC_GOLD_FUZZY = 530, ///< [0x212]
    NPC_GREEN_FUZZY = 531, ///< [0x213]
    NPC_SWAMPIRE = 532, ///< [0x214]
    NPC_EMBER = 533, ///< [0x215]
    NPC_PHANTOM_EMBER = 534 ///< [0x216]
};

typedef struct
{
    u8 type; ///< [0x0]
    u8 defense; ///< [0x1]
    u16 flags; ///< [0x2]
} NPCDefense;
SIZE_ASSERT(NPCDefense, 0x4)

struct _NPCPart;
typedef void(NPCPartUpdateFunc)(struct _NPCPart * part, Unk);

typedef struct
{
    s32 id; ///< [0x0]
    const char * animName; ///< [0x4]
} NPCTribeAnimDef;
SIZE_ASSERT(NPCTribeAnimDef, 0x8)

typedef enum NPCMoveMode
{
    NPC_MOVE_WALK_NO_HIT = 0, ///< [0x0]
    NPC_MOVE_WALK = 1, ///< [0x1]
    NPC_MOVE_STAY_NO_DAMAGE = 2, ///< [0x2]
    NPC_MOVE_SPIN = 3, ///< [0x3]
    NPC_MOVE_GRABBED = 4, ///< [0x4]
    NPC_MOVE_THROWN = 5, ///< [0x5]
    NPC_MOVE_DEATH = 6, ///< [0x6]
    NPC_MOVE_DEATH_3D = 7, ///< [0x7]
    NPC_MOVE_UNK = 8, ///< [0x8]
    NPC_MOVE_BARRY = 9 ///< [0x9]
} NPCMoveMode;

typedef struct
{
    s32 m_nPoseId; ///< [0x0]
    char animPoseName[32]; ///< [0x4]
    u8 unknown_0x24[0x48 - 0x24]; ///< [0x24]
    NPCTribeAnimDef * tribeAnims; ///< [0x48]
    u8 unknown_0x4c[0xa0 - 0x4c]; ///< [0x4C]
    Vec3 scale; ///< [0xA0]
    u8 unknown_0xac[0xb8 - 0xac]; ///< [0xAC]
    u8 red; ///< [0xB8]
    u8 green; ///< [0xB9]
    u8 blue; ///< [0xBA]
    u8 alpha; ///< [0xBB]
    u8 unknown_0xbc[0x254 - 0xbc]; ///< [0xBC]
} NPCAnim; // unknown size
SIZE_ASSERT(NPCAnim, 0x254)

typedef struct _NPCPart
{
    u16 id; ///< [0x0]
    s16 mode; ///< [0x2]
    s32 minimum_damage; ///< [0x4]
    Vec3 position; ///< [0x8]
    Vec3 ownerPosLastAnimChange; ///< [0x14]
    Vec3 positionDelta; ///< [0x20]
    u32 flag2c; ///< [0x2C]
    u32 hitFlags; ///< [0x30]
    u8 unknown_0x34[0x3c - 0x34]; ///< [0x34]
    Vec3 hitboxScale; ///< [0x3c]
    u8 unknown_0x48[0x54 - 0x48]; ///< [0x48]
    NPCAnim m_Anim; ///< [0x54]
    u8 unknown_0x2a8[0x378 - 0x2a8]; ///< [0x2A8]
    s32 attackPower;  ///< [0x378] initialised as 1, changed by onSpawnScript if needed
    u8 unknown_0x37c[0x388 - 0x37c]; ///< [0x37C]
    struct _NPCEntry * owner; ///< [0x388]
    struct _NPCPart * prevPart; ///< [0x38C]
    struct _NPCPart * nextPart; ///< [0x390]
    u8 unknown_0x394[0x398 - 0x394]; ///< [0x394]
} NPCPart;
SIZE_ASSERT(NPCPart, 0x398)

typedef struct
{
    u16 id; ///< [0x0]
    s16 mode; ///< [0x2]
    s32 minimum_damage; ///< [0x4]
    Vec3 position; ///< [0x8]
    u32 flag14; ///< [0x14]
    u32 hitFlags; ///< [0x18]
    Vec3 hitboxScale; ///< [0x1C]
    NPCDefense * defenses; ///< [0x28]
    Unk * unknown_0x2c; ///< [0x2C]
    NPCPartUpdateFunc * updateFunc; ///< [0x30]
    const char * animPoseName; ///< [0x34]
    NPCTribeAnimDef * animDefs; ///< [0x38]
    Vec3 positionDelta; ///< [0x3C]
} NPCPartDef;
SIZE_ASSERT(NPCPartDef, 0x48)

typedef struct
{
    s32 itemId; ///< [0x0]
    s32 chance; ///< [0x4]
} NPCDropItem;
SIZE_ASSERT(NPCDropItem, 0x8)

typedef struct
{
    const char * animPoseName; ///< [0x0]
    NPCTribeAnimDef * animDefs;  ///< [0x4] list terminated by one with id -1
    s32 catchCardItemId; ///< [0x8]
    s16 catchCardDefense; ///< [0xC]
    s16 height;  ///< [0xE] y
    s16 width;  ///< [0x10] x
    s16 length;  ///< [0x12] z
    u8 unknown_0x14[0x18 - 0x14]; ///< [0x14]
    u8 maxHp; ///< [0x18]
    u8 partsCount; ///< [0x19]
    // padding 0x1a-1b
    NPCPartDef * partsList;  ///< [0x1C] partsCount length
    const char * powBlockDeathSfx; ///< [0x20]
    const char * bowserFireDeathSfx; ///< [0x24]
    const char * boomerDeathSfx; ///< [0x28]
    const char * barryDeathSfx; ///< [0x2c]
    const char * unused_sfx; ///< [0x30]
    const char * fireBurstDeathSfx; ///< [0x34]
    s16 killXp; ///< [0x38]
    s16 hitXp; ///< [0x3a]
    s16 stylishXp; ///< [0x3c]
    s16 stopWatchStunTime; ///< [0x3e]
    s16 sleepySheepStunTime; ///< [0x40]
    s16 iceStormStunTime; ///< [0x42]
    s16 voltShroomStunTime; ///< [0x44]
    u16 coinDropChance;  ///< [0x46] chance of dropping any coins at all, percentage
    u16 coinDropBaseCount;  ///< [0x48] minimum amount of coins to drop, if any are dropping
    u16 coinDropExtraChance;  ///< [0x4A] chance for each extra coin to drop, percentage
    u16 coinDropExtraMax;  ///< [0x4C] maximum amount of extra coins to drop on top of base count
    u16 dropItemChance;  ///< [0x4E] chance of dropping any item, percentage
    NPCDropItem * dropItemList;  ///< [0x50] terminated by an entry with id 0
    s32 unknown_0x54;  ///< [0x54] Sets a value in npcEntry which is unused
    f32 bounceEjection; ///< [0x58]
    f32 jumpEjection; ///< [0x5c]
    f32 unk_float; ///< [0x60]
    u8 attackStrength;  ///< [0x64] only used for the tattle and turn-based combat, doesn't affect
                        ///< normal damage
    u8 padding_0x65[0x68 - 0x65];  ///< [0x65] padding
} NPCTribe;
SIZE_ASSERT(NPCTribe, 0x68)

typedef struct _NPCEntry
{
    s32 id; ///< [0x0]
    s32 setupFileIndex;  ///< [0x4] 1-based index, 0 if not spawned from a setup file
    /*
        0x1 is active
        Others unknown
    */
    u32 flag8; ///< [0x8]
    u32 flagC; ///< [0xC]
    u32 flag10; ///< [0x10]
    s32 attackedDamageType;  ///< [0x14] clears after a few frames & copies to below field
    s32 lastAttackedDamageType; ///< [0x18]
    u8 unknown_0x1c[0x24 - 0x1c]; ///< [0x1C]
    char name[32]; ///< [0x24] name of this instance, npc_XXXXXXXX for template-spawned ones where
                   ///< XXXXXXXX is id in hex
    NPCAnim m_Anim; ///< [0x44]
    s32 cameraId; ///< [0x298]
    s32 offscreenId; ///< [0x29C]
    Vec3 position; ///< [0x2A0]
    u8 unknown_0x2ac[0x2ec - 0x2ac]; ///< [0x2AC]
    s32 flippedTo3d; ///< [0x2EC]
    u8 unknown_0x2f0[0x2f8 - 0x2f0]; ///< [0x2F0]
    NPCMoveMode moveMode; ///< [0x2F8]
    u8 unknown_0x2fc[0x348 - 0x2fc]; ///< [0x2FC]
    EvtScriptCode * templateInitScript; ///< [0x348] initScript from spawning SetupEnemyTemplate
                                        ///< (unknown for non-templated NPCs)
    u8 unknown_0x34c[0x360 - 0x34c]; ///< [0x34C]
    EvtScriptCode * templateMoveScript; ///< [0x360] moveScript from spawning SetupEnemyTemplate4
                                        ///< (unknown for non-templated NPCs)
    EvtScriptCode * templateOnHitScript; ///< [0x364] onHitScript from spawning SetupEnemyTemplate4
                                         ///< (unknown for non-templated NPCs)
    EvtScriptCode * templatePickupScript; ///< [0x368] pickupScript from spawning
                                          ///< SetupEnemyTemplate4 (unknown for non-templated NPCs)
    EvtScriptCode * templateThrowScript; ///< [0x36C] throwScript from spawning SetupEnemyTemplate4
                                         ///< (unknown for non-templated NPCs)
    EvtScriptCode * templateKouraKickScript; ///< [0x370] kouraKickScript from spawning
                                             ///< SetupEnemyTemplate4 (unknown for non-templated
                                             ///< NPCs)
    EvtScriptCode * templateDeathScript; ///< [0x374] deathScript from spawning SetupEnemyTemplate4
                                         ///< (unknown for non-templated NPCs)
    EvtScriptCode * templateAtkScript; ///< [0x378] atkScript from spawning SetupEnemyTemplate4
                                       ///< (unknown for non-templated NPCs)
    EvtScriptCode * templateMiscScript; ///< [0x37C] miscScript from spawning SetupEnemyTemplate4
                                        ///< (unknown for non-templated NPCs)
    u8 unknown_0x380[0x390 - 0x380]; ///< [0x380]
    s32 onSpawnEvtId; ///< [0x390] id of the EvtEntry running a templated npc's onSpawn scripts
                      ///< (unknown for non-templated NPCs)
    s32 unkEvtId; ///< [0x394]
    u32 flags_398; ///< [0x398]
    f32 tribeScaleY; ///< [0x39C] field 0xe of spawning NPCTribe cast to float
    f32 tribeScaleX; ///< [0x3A0] field 0x10 of spawning NPCTribe cast to float
    f32 tribeScaleZ; ///< [0x3A4] field 0x12 of spawning NPCTribe cast to float; not sure what this
                     ///< really is?
    u8 unknown_0x3a8[0x3ac - 0x3a8]; ///< [0x3A8]
    f32 unknown_0x3ac; ///< [0x3AC]
    u8 unknown_0x3b0[0x400 - 0x3b0]; ///< [0x3B0]
    f32 unknown_0x400; ///< [0x400]
    u8 unknown_0x404[0x428 - 0x404]; ///< [0x3B0]
    Unk unknown_0x428; ///< [0x428]
    Unk unknown_0x42c; ///< [0x42C]
    u8 unknown_0x430[0x46c - 0x430]; ///< [0x430]
    /*
        0x80000000 is frozen
        0x40000 is on different pane to Mario
        0x20000 is hidden & frozen
    */
    u32 flag46C; ///< [0x46C]
    f32 gravity; ///< [0x470]
    u8 unknown_0x474[0x478 - 0x474]; ///< [0x474]
    u32 tribeField0x54; ///< [0x478] field 0x54 of spawning NPCTribe, unused
    u8 unknown_0x47c[0x49c - 0x47c]; ///< [0x47C]
    s32 tribeId; ///< [0x49C] id of the NPCTribe this NPC was spawned with
    s32 tribeId2; ///< [0x4A0] seemingly just a copy of tribeId
    u8 unknown_0x4a4[0x4d8 - 0x4a4]; ///< [0x4A4]
    f32 fleepStunTime; ///< [0x4D8]
    u8 unknown_0x4dc[0x4ec - 0x4dc]; ///< [0x4DC]
    u32 maxHp; ///< [0x4EC] copied from spawning NPCTribe, 1 for NPCs not spawned by tribe
    u32 hp; ///< [0x4F0] copied from spawning NPCTribe, 1 for NPCs not spawned by tribe
    u8 unknown_0x4f4[0x508 - 0x4f4]; ///< [0x4F4]
    u32 axisMovementUnit; ///< [0x508]
    u8 unknown_0x50c[0x510 - 0x50c]; ///< [0x4F4]
    s32 unitWork[16]; ///< [0x510]
    u8 unknown_0x550[0x574 - 0x550]; ///< [0x550]
    s32 dropItemId; ///< [0x574] id of the item this npc would drop if killed (determined on spawn)
    u8 unknown_0x578[0x57c - 0x578]; ///< [0x578]
    u32 templateField0x5C; ///< [0x57C] field 0x5c of spawning SetupEnemyTemplate (unknown for
                           ///< non-templated NPCs)
    u32 templateField0x60; ///< [0x580] field 0x60 of spawning SetupEnemyTemplate (unknown for
                           ///< non-templated NPCs)
    u32 templateField0x64; ///< [0x584] field 0x64 of spawning SetupEnemyTemplate (unknown for
                           ///< non-templated NPCs)
    u8 unknown_0x588[0x618 - 0x588]; ///< [0x588]
    f32 gravRotation; ///< [0x618] degrees anti-clockwise about the z-axis
    u8 unknown_0x61c[0x624 - 0x61c]; ///< [0x588]
    f32 stunTime; ///< [0x624]
    u8 unknown_0x628[0x63c - 0x628]; ///< [0x628]
    f32 fireImmunityTime; ///< [0x63C] Won't register hits from Bowser's fire for this # of seconds
                          ///< (usually set to 1.0)
    u8 unknown_0x640[0x6e0 - 0x640]; ///< [0x640]
    const char * unkShellSfx; ///< [0x6E0]
    u8 unknown_0x6e4[0x714 - 0x6e4]; ///< [0x6E4]
    NPCPart * parts; ///< [0x714] made from tribe's NPCPartDef list, linked list
    EvtScriptCode * templateField0x58; ///< [0x718] field 0x58 from spawning SetupEnemyTemplate
                                       ///< (unknown for non-templated NPCs)
    u8 unknown_0x71c[0x730 - 0x71c]; ///< [0x71C]
    _NPCEntry * master; ///< [0x730]
    _NPCEntry * slaves[4]; ///< [0x734]
    u8 unknown_0x744[0x748 - 0x744]; ///< [0x744]
} NPCEntry;
SIZE_ASSERT(NPCEntry, 0x748)

typedef struct
{
    /*
        0x1 is freeze all NPCs
    */
    u32 flag; ///< [0x0]
    s32 num; ///< [0x4]
    NPCEntry * entries; ///< [0x8]
    u8 unknown_0xc[0x14 - 0xc]; ///< [0xC]
    s32 nextTemplateNpcId; ///< [0x14]
    Unk * setupFile; ///< [0x18] always updated to be v6 on load
    u8 unknown_0x1c[0x728 - 0x1c]; ///< [0x1C]
    u8 unknown_0x728[0x400]; ///< [0x728]
    u8 unknown_0xb28[0xb48 - 0xb28]; ///< [0xB28]
} NPCWork;
SIZE_ASSERT(NPCWork, 0xb48)

DECOMP_STATIC(NPCWork npcdrv_work)
DECOMP_STATIC(NPCWork * npcdrv_wp)

typedef bool(EnemyCanSpawnFunction)();

typedef struct
{
    s32 type; ///< [0x0]
    void * value; ///< [0x4]
} NPCEntryUnkDef;
SIZE_ASSERT(NPCEntryUnkDef, 0x8)

typedef struct
{
    u8 unknown_0x0; ///< [0x0]
    u8 unknown_0x1; ///< [0x1]
    u8 unknown_0x2; ///< [0x2]
    u8 unknown_0x3; ///< [0x3]
    s32 instanceId; ///< [0x4] left blank to be copied from SetupEnemy
    u32 unknown_0x8; ///< [0x8]
    EnemyCanSpawnFunction * canSpawnFunction; ///< [0xC]
    u8 unknown_0x10[0x14 - 0x10]; ///< [0x10]
    s32 tribeId; ///< [0x14]
    const char * instanceName; ///< [0x18] overrides instanceName of NPC spawned if not null
    const char * japaneseName; ///< [0x1C] unused debug information?
    Vec3 pos; ///< [0x20] left blank to be copied from SetupEnemy
    u32 flags; ///< [0x2C] ORd with NPCEntry's flags after spawning
    EvtScriptCode * onSpawnScript; ///< [0x30]
    EvtScriptCode * initScript; ///< [0x34]
    EvtScriptCode * moveScript; ///< [0x38]
    EvtScriptCode * onHitScript; ///< [0x3C]
    EvtScriptCode * pickupScript; ///< [0x40]
    EvtScriptCode * throwScript; ///< [0x44]
    EvtScriptCode * deathScript; ///< [0x48]
    EvtScriptCode * atkScript; ///< [0x4C]
    EvtScriptCode * miscScript; ///< [0x50]
    EvtScriptCode * kouraKickScript; ///< [0x54]
    NPCEntryUnkDef * unkDefinitionTable; ///< [0x58]
    u8 unknown_0x5c[0x68 - 0x5c]; ///< [0x5C] all left blank to be copied from SetupEnemy
} NPCEnemyTemplate;
SIZE_ASSERT(NPCEnemyTemplate, 0x68)

extern NPCTribe npcTribes[535];
extern NPCEnemyTemplate npcEnemyTemplates[NPCTEMPLATE_MAX];

typedef struct
{
    u8 unknown_0x00[0x04 - 0x00]; ///< [0x0]
    NPCEntry * npcDealingDamage; ///< [0x4]
    u32 collisionDefenseType; ///< [0x8]
    NPCEntry * npcTakingDamage; ///< [0xC]
    u8 unknown_0x10[0x80 - 0x10]; ///< [0x10]
} NPCCollide;
SIZE_ASSERT(NPCCollide, 0x80)

UNKNOWN_FUNCTION(npcSfxOn)
UNKNOWN_FUNCTION(func_801a96a4)
void npcInit();
void npcReset();
UNKNOWN_FUNCTION(npcFlag2On)
void npcMain();
UNKNOWN_FUNCTION(func_801aabe4)
UNKNOWN_FUNCTION(func_801aaca4)
UNKNOWN_FUNCTION(func_801aada8)
UNKNOWN_FUNCTION(npcHitMain)
UNKNOWN_FUNCTION(func_801ad058)
UNKNOWN_FUNCTION(func_801adda4)
void npcDispMain();
UNKNOWN_FUNCTION(func_801aef10)
UNKNOWN_FUNCTION(func_801aefd0)
UNKNOWN_FUNCTION(func_801af4fc)
UNKNOWN_FUNCTION(func_801afefc)
UNKNOWN_FUNCTION(func_801b000c)
UNKNOWN_FUNCTION(func_801b0154)
UNKNOWN_FUNCTION(func_801b0264)
UNKNOWN_FUNCTION(func_801b0480)
UNKNOWN_FUNCTION(func_801b0d10)
UNKNOWN_FUNCTION(func_801b0ed4)
void func_801b19e4();
UNKNOWN_FUNCTION(func_801b20dc)
UNKNOWN_FUNCTION(func_801b2460)
UNKNOWN_FUNCTION(func_801b24c0)
UNKNOWN_FUNCTION(func_801b2574)
UNKNOWN_FUNCTION(func_801b2640)
UNKNOWN_FUNCTION(func_801b285c)
UNKNOWN_FUNCTION(func_801b2928)

// Handles damage & behavior when two enemies collide, e.g. via Thoreau or shells
void npcHandleCollision(NPCCollide * collision);

UNKNOWN_FUNCTION(npcDispSub)
UNKNOWN_FUNCTION(func_801b3860)
UNKNOWN_FUNCTION(mtx_setup)
UNKNOWN_FUNCTION(func_801b4514)
UNKNOWN_FUNCTION(func_801b4fcc)
UNKNOWN_FUNCTION(npcDisp)
UNKNOWN_FUNCTION(npcPartDisp)
UNKNOWN_FUNCTION(npcDisp_xlu)
UNKNOWN_FUNCTION(npcPartDisp_xlu)
UNKNOWN_FUNCTION(func_801b5118)
UNKNOWN_FUNCTION(func_801b5214)
UNKNOWN_FUNCTION(npcDisp_general)
UNKNOWN_FUNCTION(npcPartDisp_general)
UNKNOWN_FUNCTION(npcHitboxDisp)
UNKNOWN_FUNCTION(npcDisp_offscreen)
UNKNOWN_FUNCTION(npcDisp_offscreen_xlu)
NPCEntry * npcEntry(const char * instanceName, const char * animPoseName, s32 instanceId,
                    bool param_4);
NPCEntry * npcIdToPtr(s32 id);
NPCEntry * npcNameToPtr(const char * instanceName);
NPCEntry * npcNameToPtr_NoAssert(const char * instanceName);
void npcDelete(const char * name);
UNKNOWN_FUNCTION(func_801b73cc)
UNKNOWN_FUNCTION(func_801b7a20)
UNKNOWN_FUNCTION(func_801b8064)
UNKNOWN_FUNCTION(npcHandleDmg)
UNKNOWN_FUNCTION(func_801ba124)
UNKNOWN_FUNCTION(func_801bb6fc)
UNKNOWN_FUNCTION(func_801bba3c)
UNKNOWN_FUNCTION(func_801bc5d0)
UNKNOWN_FUNCTION(func_801bc7cc)
UNKNOWN_FUNCTION(npcDropFromCatch)
UNKNOWN_FUNCTION(func_801bcc00)
UNKNOWN_FUNCTION(func_801bcc8c)
UNKNOWN_FUNCTION(func_801bce2c)
UNKNOWN_FUNCTION(func_801bd4ac)
UNKNOWN_FUNCTION(func_801bd584)
UNKNOWN_FUNCTION(func_801bd7dc)
UNKNOWN_FUNCTION(func_801bd86c)
UNKNOWN_FUNCTION(func_801bde20)
UNKNOWN_FUNCTION(func_801be14c)
NPCEntry * npcEntryFromTemplate(NPCEnemyTemplate * enemyTemplate);
bool npcAreOnSpawnEvtsDone();
UNKNOWN_FUNCTION(func_801be6cc)
UNKNOWN_FUNCTION(func_801be7c8)
UNKNOWN_FUNCTION(func_801be9c4)
UNKNOWN_FUNCTION(func_801beed4)
UNKNOWN_FUNCTION(func_801bf554)
UNKNOWN_FUNCTION(func_801bf5cc)
UNKNOWN_FUNCTION(func_801bf60c)
void func_801bf6a4(HitObj * hit3d, HitObj * hit2d);
NPCEntry * npcEntryFromSetupEnemy(s32 setupFileIndex, Vec3 * pos, s32 nTemplateNo,
                                  MiscSetupDataV6 * miscSetupData);
s32 npcGetNextTemplateNpcId();
UNKNOWN_FUNCTION(func_801bfc14)
const char * npcSearchAnimDefs(NPCTribeAnimDef * defs, s32 id);
UNKNOWN_FUNCTION(npcSetStayPose)
UNKNOWN_FUNCTION(npcSetTalkPose)
UNKNOWN_FUNCTION(npcSetAnimSub)
UNKNOWN_FUNCTION(_npcSetAnim)
UNKNOWN_FUNCTION(npcSetAnim)
UNKNOWN_FUNCTION(func_801c018c)
UNKNOWN_FUNCTION(func_801c01a8)
UNKNOWN_FUNCTION(func_801c01c0)
UNKNOWN_FUNCTION(func_801c01dc)
UNKNOWN_FUNCTION(func_801c0284)
UNKNOWN_FUNCTION(npcGetDefense)
EvtScriptCode * npcGetScript(NPCEntry * npc, s32 scriptId);
UNKNOWN_FUNCTION(func_801c0454)
bool npcReadSetupFile(const char * mapName, bool reAllocate);
void npcUpdateSetupFile0To1(Unk * file);
void npcUpdateSetupFile1To2(Unk * file);
void npcUpdateSetupFile2To3(Unk * file);
void npcUpdateSetupFile3To4(Unk * file);
void npcUpdateSetupFile4To5(Unk * file);
void npcUpdateSetupFile5To6(Unk * file);
void npcUpdateSetupFile(void * file);
NPCEntry * npcGetEntries();
s32 npcGetMaxEntries();
UNKNOWN_FUNCTION(func_801c213c)
NPCPart * npcAddPart(NPCEntry * entry, NPCPartDef * partDef);
UNKNOWN_FUNCTION(func_801c23b0)
NPCPart * npcGetPartById(NPCEntry * npc, u32 id);
NPCPart * npcGetMainPart(NPCEntry * npc, bool in3d);
UNKNOWN_FUNCTION(func_801c24cc)
void npcPartUpdatePosition(NPCPart * part);
UNKNOWN_FUNCTION(func_801c25d8)
UNKNOWN_FUNCTION(func_801c3050)
UNKNOWN_FUNCTION(func_801c35fc)
UNKNOWN_FUNCTION(func_801c360c)
void func_801c3694(const char *, const char *);
UNKNOWN_FUNCTION(func_801c3720)
void func_801c37e4(const char *);
void func_801c3848(const char *);
UNKNOWN_FUNCTION(func_801c38a4)
UNKNOWN_FUNCTION(func_801c38b4)
UNKNOWN_FUNCTION(func_801c38c4)
UNKNOWN_FUNCTION(func_801c38d4)
UNKNOWN_FUNCTION(func_801c3930)
UNKNOWN_FUNCTION(func_801c3968)
UNKNOWN_FUNCTION(func_801c3a74)
UNKNOWN_FUNCTION(func_801c3a84)
UNKNOWN_FUNCTION(func_801c3b6c)
UNKNOWN_FUNCTION(func_801c3b80)
UNKNOWN_FUNCTION(func_801c3b94)
UNKNOWN_FUNCTION(func_801c3ba8)
UNKNOWN_FUNCTION(func_801c3bb8)
UNKNOWN_FUNCTION(func_801c3bc4)
UNKNOWN_FUNCTION(func_801c3cb4)
UNKNOWN_FUNCTION(func_801c3d94)
UNKNOWN_FUNCTION(func_801c45a4)
UNKNOWN_FUNCTION(func_801c498c)

void npcGetFrameBoundingBox(NPCEntry * npc, Vec3 * ret1, Vec3 * ret2);

UNKNOWN_FUNCTION(func_801c5140)

// NOTE: npc is the one dealing damage, npcPart->owner is the one taking damage
s32 npcTakeDamage(NPCEntry * npc, NPCPart * npcPart, s32 damageType, s32 power, u32 flags,
                  s32 param_6);

UNKNOWN_FUNCTION(func_801c7f68)
UNKNOWN_FUNCTION(func_801c7fe0)
UNKNOWN_FUNCTION(func_801c7ff0)
UNKNOWN_FUNCTION(func_801c8000)
UNKNOWN_FUNCTION(npcTimerDisp)
// npcHandleHitXp would go here
UNKNOWN_FUNCTION(npcTimerMain)
UNKNOWN_FUNCTION(func_801c85e4)
UNKNOWN_FUNCTION(func_801c85ec)
UNKNOWN_FUNCTION(func_801c8760)
void npcFleeped(NPCEntry * entry);
UNKNOWN_FUNCTION(func_801c8b7c)
UNKNOWN_FUNCTION(func_801c8b98)
UNKNOWN_FUNCTION(func_801c8d48)
UNKNOWN_FUNCTION(func_801c8d54)
UNKNOWN_FUNCTION(func_801c8d70)
UNKNOWN_FUNCTION(npcCheckFlipFinished)
UNKNOWN_FUNCTION(func_801c9874)
UNKNOWN_FUNCTION(func_801c98f0)
UNKNOWN_FUNCTION(npcFinishFlipInstant)
UNKNOWN_FUNCTION(func_801c99b0)
UNKNOWN_FUNCTION(func_801c9a24)
NPCTribe * npcGetTribe(s32 tribeId);
NPCWork * npcGetWorkPtr();
UNKNOWN_FUNCTION(func_801c9ae4)
UNKNOWN_FUNCTION(func_801ca150)
UNKNOWN_FUNCTION(func_801ca198)
void func_801ca1a4(NPCEntry * npcEntry, NPCAnim * npcAnim);
UNKNOWN_FUNCTION(func_801ca238)
UNKNOWN_FUNCTION(func_801ca2d8)
UNKNOWN_FUNCTION(func_801ca300)
UNKNOWN_FUNCTION(func_801ca310)
UNKNOWN_FUNCTION(func_801ca3b8)
UNKNOWN_FUNCTION(func_801ca3e0)
UNKNOWN_FUNCTION(func_801ca448)
UNKNOWN_FUNCTION(func_801ca748)
UNKNOWN_FUNCTION(func_801ca768)
UNKNOWN_FUNCTION(func_801caab4)
UNKNOWN_FUNCTION(func_801cab08)
UNKNOWN_FUNCTION(func_801cab20)
UNKNOWN_FUNCTION(func_801cab2c)
UNKNOWN_FUNCTION(func_801cb268)
UNKNOWN_FUNCTION(func_801cb274)
UNKNOWN_FUNCTION(func_801cb754)
UNKNOWN_FUNCTION(func_801cbf84)
UNKNOWN_FUNCTION(func_801cbf9c)
UNKNOWN_FUNCTION(func_801cbfe8)
UNKNOWN_FUNCTION(func_801cc0a0)
UNKNOWN_FUNCTION(func_801cc0cc)
UNKNOWN_FUNCTION(npcGetKillXp)
UNKNOWN_FUNCTION(func_801cc134)

s32 npcDamageMario(NPCEntry * npcEntry, NPCPart * part, Vec3 * position, u32 status, s32 damage,
                   u32 flags);

UNKNOWN_FUNCTION(func_801cc644)
UNKNOWN_FUNCTION(func_801cc8d0)
UNKNOWN_FUNCTION(func_801cc9dc)
UNKNOWN_FUNCTION(func_801ccb68)
UNKNOWN_FUNCTION(func_801ccce0)
UNKNOWN_FUNCTION(func_801cce10)
UNKNOWN_FUNCTION(func_801ccf74)
UNKNOWN_FUNCTION(func_801cd124)
UNKNOWN_FUNCTION(func_801cd210)
UNKNOWN_FUNCTION(func_801cd3bc)
UNKNOWN_FUNCTION(func_801cd404)
UNKNOWN_FUNCTION(func_801cd5e8)
UNKNOWN_FUNCTION(func_801cd6d4)
UNKNOWN_FUNCTION(func_801cd82c)
UNKNOWN_FUNCTION(func_801cd834)
UNKNOWN_FUNCTION(func_801cd95c)
void func_801cdb84(NPCEntry * npcEntry);
UNKNOWN_FUNCTION(func_801ceb08)
UNKNOWN_FUNCTION(func_801ceeac)
UNKNOWN_FUNCTION(func_801cf0a0)
UNKNOWN_FUNCTION(func_801cf16c)
UNKNOWN_FUNCTION(func_801d0278)
UNKNOWN_FUNCTION(func_801d029c)
UNKNOWN_FUNCTION(func_801d02ac)
UNKNOWN_FUNCTION(func_801d0610)
UNKNOWN_FUNCTION(func_801d0624)
UNKNOWN_FUNCTION(func_801d0640)
UNKNOWN_FUNCTION(func_801d1058)
UNKNOWN_FUNCTION(func_801d1064)
UNKNOWN_FUNCTION(func_801d1074)
UNKNOWN_FUNCTION(func_801d1084)
UNKNOWN_FUNCTION(func_801d1094)
UNKNOWN_FUNCTION(func_801d10a4)
UNKNOWN_FUNCTION(func_801d10cc)
UNKNOWN_FUNCTION(func_801d1240)
UNKNOWN_FUNCTION(func_801d1424)
UNKNOWN_FUNCTION(func_801d1580)
UNKNOWN_FUNCTION(func_801d1b9c)
UNKNOWN_FUNCTION(npcTryCatchCard)
UNKNOWN_FUNCTION(func_801d1d7c)
UNKNOWN_FUNCTION(func_801d2028)
UNKNOWN_FUNCTION(func_801d2208)
UNKNOWN_FUNCTION(func_801d2304)
void npcFreezeAll();
UNKNOWN_FUNCTION(func_801d2384)
UNKNOWN_FUNCTION(func_801d23cc)
UNKNOWN_FUNCTION(func_801d23d4)
UNKNOWN_FUNCTION(func_801d2554)
UNKNOWN_FUNCTION(func_801d25b8)
UNKNOWN_FUNCTION(func_801d25f4)

CPP_WRAPPER_END()
