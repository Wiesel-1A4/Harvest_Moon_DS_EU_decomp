#ifndef GAME_MAP_ANIM_H
#define GAME_MAP_ANIM_H

#include "types.h"

/* Moving parts of the maps (src/map_anim_020ebe58.cpp; the definitions are in src/map_020ec63c.cpp). */

/* Tile animation definition (MapAnim_AddTile). */
struct MapTileAnimDef {
    u32 frames;     /* 0x0: in 32-byte tiles from the anim block */
    u16 tile;       /* 0x4: destination tile in BG VRAM */
    u16 size;       /* 0x6: bytes per frame */
    u16 *script;    /* 0x8 */
};

/* Patch animation definition (MapAnim_AddPatch). */
struct MapPatchAnimDef {
    u8 x;           /* 0x0: in 8x8 tiles */
    u8 y;           /* 0x1 */
    u16 patch;      /* 0x2: first patch; frame n draws patch + n */
    u16 *script;    /* 0x4 */
};

/* Palette animation definition (MapAnim_AddPal). */
struct MapPalAnimDef {
    u32 frames;     /* 0x0: byte offset in the anim block */
    u8 size;        /* 0x4: bytes per frame */
    u8 enabled;     /* 0x5: 1 = copy the frames */
    u16 offset;     /* 0x6: in palette RAM */
    u16 *script;    /* 0x8 */
};

#endif
