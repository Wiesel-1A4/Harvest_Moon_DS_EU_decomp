#ifndef GAME_MAP_TILE_H
#define GAME_MAP_TILE_H

#include "types.h"

/*
 * Field tile (u32) of the farm/field maps (0x020B0514..0x020B5C10). 0xFFFFFFFF = no tile.
 * The meaning of the upper bits depends on `type` (bits 0-2):
 *   1: kind 0x14 uses `stage` (bits 23-25)
 *   2: `size` (bits 24-26), `corner` (bits 27-28: bit 0 = right half, bit 1 = lower half of a
 *      2x2 object)
 *   3: placed object `kind` (bits 8-12, e.g. dropdata kinds), `corner` (bits 13-14) for the 2x2
 *      kinds 3/4/5, bits 15+ from DropDef::unk6
 *   5: `corner` in the upper halfword
 * Bits 3 and 6 survive clearing (Field_ClearObject: raw &= 0x48).
 */
union MapTile {
    s32 raw;
    struct {              /* low byte (accessed as u8) */
        u8 type : 3;      /* 0-2 */
        u8 flag3 : 1;     /* 3: tilled (set by the hoe, Field_UseHoe) */
        u8 flag4 : 1;     /* 4: watered (Field_Water, rain in Field_UseHoe) */
        u8 flag5 : 1;     /* 5: crop ripe / harvestable (Field_PickUp clears it) */
        u8 flag6 : 1;     /* 6: set next to big objects (Field_MarkShaded), cleared by Field_TryUnshade */
        u8 flag7 : 1;     /* 7: type 2: grew today (Field_TryRaiseTreeSeedQuality) */
    } lo;
    struct {
        u32 : 8;
        u32 kind : 5;     /* 8-12 */
        u32 corner : 2;   /* 13-14 */
        u32 unk15 : 8;    /* 15-22 */
        u32 stage : 3;    /* 23-25 */
        u32 : 6;
    } a;
    struct {              /* type 1 (crops) */
        u32 : 8;
        u32 kind : 5;     /* 8-12 */
        u32 unk13 : 7;    /* 13-19 */
        u32 stageDays : 3;    /* 20-22: set from Crop_AdjustStageDays */
        u32 stage : 3;    /* 23-25 */
        u32 unk26 : 6;    /* 26-31 */
    } crop;
    struct {
        u32 : 8;
        u32 unk8 : 3;     /* 8-10 */
        u32 quality : 7;    /* 11-17 */
        u32 unk18 : 6;    /* 18-23 */
        u32 size : 3;     /* 24-26 */
        u32 corner : 2;   /* 27-28 */
        u32 unk29 : 3;    /* 29-31 */
    } b;
    struct {
        u16 lo;
        u16 hi;           /* type 5: corner */
    } h;
    struct {
        u32 : 18;
        u32 flag18 : 1;   /* 18 (type 3): cleared on all tiles by Field_ClearHitFlags */
        u32 : 13;
    } c;
    struct {              /* type 3 (placed objects) */
        u32 : 8;
        u32 kind : 5;     /* 8-12 */
        u32 corner : 2;   /* 13-14 */
        u32 hp : 3;       /* 15-17: hits left (DropDef::unk6 at placement, Field_UseHammer) */
        u32 : 14;
    } obj;
};
typedef char __check_MapTile_size[(sizeof(MapTile) == 4) ? 1 : -1];

/* Rectangle of tiles {x0, y0, x1, y1 (exclusive), tiles} (8 bytes); tiles row-major. */
struct MapRect {
    u8 x0;          /* 0x0 */
    u8 y0;          /* 0x1 */
    u8 x1;          /* 0x2 */
    u8 y1;          /* 0x3 */
    MapTile *tiles; /* 0x4 */
};

/* g_DropDefs: per dropped-object kind (8 bytes). */
struct DropDef {
    u16 patch;      /* 0x0: map patch of the object */
    s16 item;       /* 0x2: item id it gives when picked up (-1 = none) */
    u8 seasonMask;  /* 0x4: bit n: stays on the ground when season n (0 = spring) starts */
    u8 hardness;    /* 0x5: subtracted from the tool power (Field_UseHammer) */
    u8 hp;        /* 0x6: stored in tile bits 15+ (MapTile::obj.hp) */
    u8 tileFlags;        /* 0x7: bit 0 = can be picked up (Field_UseSickle), bit 1 = breakable (Field_UseHammer) */
};

extern "C" {
MapTile *Field_GetTile(int map, int x, int y);  /* tile at (x, y), NULL if none */
}

#endif
