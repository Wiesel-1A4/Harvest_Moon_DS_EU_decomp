#ifndef GAME_MAP_H
#define GAME_MAP_H

#include "types.h"

/*
 * Field map (src/map_020ec63c.cpp, destructor src/map_020ec5b4.cpp): one map/map.bin record
 * (see docs/systems/maps-entities.md) loaded into RAM and drawn to three BG layers.
 * Constructor _ZN3MapC1Ev, vtable _ZTV3Map = {D1, D0}. Embedded in field states
 * (e.g. BuildPlacement+0x1EB4); FieldScene_GetMap(scene, 1) returns the current one.
 */

struct Map;

/*
 * GameData+0x6170: 7 records of 8 bytes for the farm-building maps 0x41..0x47; type 1 loads the
 * barn record (map.bin slot 0x48), anything else the coop (0x49) (Map_GetFileIndex).
 */
struct FarmBuildingRec {
    u8 busy : 1;    /* 0x0 bit 0: barn: animal `animal` placed (Barn_AssignAnimal); coop: egg incubating */
    u8 troughFilled : 1;  /* 0x0 bits 1-5: set by Barn_SetTroughFilled(id, 0..4) */
    u8 unk0_2 : 1;
    u8 unk0_3 : 1;
    u8 unk0_4 : 1;
    u8 unk0_5 : 1;
    u8 state : 2;   /* 0x0 bits 6-7: passed to Map_DrawFarmBuilding */
    u8 type;        /* 0x1: 1 = barn (6x6), 2 = chicken coop (5x6), 0xFF = none (Barn_FindAt) */
    u8 x;           /* 0x2: position on the farm in 16-pixel units (door: Map_SetDoor) */
    u8 y;           /* 0x3 */
    u16 flag0 : 1;  /* 0x4 bit 0: (type 0xFF) lot shown as kind flag1 ? 2 : 1 */
    u16 flag1 : 1;  /* 0x4 bit 1 */
    u16 days : 2;   /* 0x4 bits 2-3: coop: incubation counter, 3 = ready (Barn_AdvanceIncubation) */
    u16 variant : 7; /* 0x4 bits 4-10: product variant (animal vfunc58 / Barn_StartIncubation) */
    u16 unk4_11 : 1; /* 0x4 bit 11 */
    u16 unk4_12 : 2; /* 0x4 bits 12-13 */
    u16 unk4_14 : 2;
    s16 animal;     /* 0x6: barn: entity id, -1 = none */
};

/* s_ShedPatches[kind - 4]: roof / front patch of the farm buildings 4..6 (Map_DrawFarmBuilding). */
struct MapPatchPair {
    u16 a;
    u16 b;
};

/*
 * s_MapObstacles[]: removable map obstacles (Map_PlaceObstacle places one unless its flag
 * (GameFlag_Test) is set; Map_RemoveObstacle sets the flag, removes it and spawns an effect).
 */
struct MapObstacle {
    u8 x;         /* 0x0 */
    u8 y;         /* 0x1 */
    u16 patch;    /* 0x2 */
};

/*
 * Door table s_DoorPatches[42] (6 bytes; Map_SetDoor(map, door, open)): door id = index * 2 + side,
 * side 0 = the door seen from map[0] (outside: patch drawn at x, y), side 1 = from map[1] (inside).
 * x == 2: the patch set is applied by Map_ApplyPatchSet; x == 1: position from the building records
 * (index 0xB/0xC: GameData::unk61EC[4/5].pos, else the farm building of map index + 0x34).
 */
struct DoorRec {
    u8 x;         /* 0x0: in 8x8 tiles */
    u8 y;         /* 0x1 */
    u16 patch;    /* 0x2: closed patch; patch + 1 = open */
    u8 map[2];    /* 0x4: outside map, inside map */
};

/* Header of a map/map.bin record (0x34 bytes; offsets are absolute in map.bin). */
struct MapHeader {
    u8 width;          /* 0x00: in 8x8 tiles */
    u8 height;         /* 0x01 */
    u8 unk2[2];        /* 0x02 */
    u32 tiles;         /* 0x04: LZ: 3 char blocks */
    u32 pal;           /* 0x08: raw palettes (4 time-of-day sets outdoors) */
    u32 cells;         /* 0x0C: LZ: 3 layers of BG entries */
    u32 attr;          /* 0x10: LZ: attribute byte per tile */
    u32 anim;          /* 0x14: raw animation frames */
    u32 animEnd;       /* 0x18 */
    u32 nPatchSets;    /* 0x1C */
    u32 patchSets[5];  /* 0x20: offsets of the patch sets + end */
};

/* Map id -> index of the building maps (the greenhouse maps 0x31..0x33 use GameData::unk61EC[index - 3]). */
inline u32 Map_BuildingIndex(int id) { return id - 0x25; }

/*
 * Per-season parts of /map/ground.bin (s_SeasonGroundGfx[season], 0x20 bytes; Map_LoadGround):
 * {offset, size} of BG tiles, more tiles, palettes and a patch block.
 */
struct GroundGfxRec {
    u32 tilesOffset;   /* 0x00: LZ -> BG VRAM + 0x1B500 */
    u32 tilesSize;     /* 0x04 */
    u32 tiles2Offset;  /* 0x08: LZ -> BG VRAM + 0x1AF00 (outdoor maps except the farm) */
    u32 tiles2Size;    /* 0x0C */
    u32 palOffset;     /* 0x10 */
    u32 palSize;       /* 0x14 */
    u32 patchOffset;   /* 0x18: -> patch block */
    u32 patchSize;     /* 0x1C */
};

/*
 * Patch block (Map::patches) and patch sets: u16 count + u16 offsets (relative to the block /
 * set). A patch is u8 width, u8 height, width*height BG entries; patch id = set << 8 | index.
 */
struct PatchIndex {
    u16 count;
    u16 offsets[1];
};

struct MapObj1C;
struct MapObj68;
extern "C" void MapTv_Free(MapObj1C *self);
extern "C" void MapObj68_Free(MapObj68 *self);

/*
 * Cell animation state at MapSprite+0x10 (set up by SpriteAnim_InitFromData / SpriteAnim_InitFromDataAt, stepped by
 * SpriteAnim_TickLoop / SpriteAnim_LoadFrame; code in src/effect_02124fdc.cpp, see game/SpriteGfx.h).
 * Data block (SpriteAnim_Init): u16 animsOffset, u16 charsOffset, then the cells (u16 offsets;
 * cell = u16 count + count OAM attribute triples). Anims: u16 offsets (the first one = 2 * count);
 * anim = u16 frameCount (bit 15: byte frames) + frames {duration, cell} (u16 or u8 pairs).
 */
struct MapSpriteAnim {
    u16 *cells;       /* 0x00: data + 4 */
    u16 *anims;       /* 0x04: data + animsOffset */
    u8 *chars;        /* 0x08: data + charsOffset (unkD = 1) */
    u8 palette;       /* 0x0C: OBJ palette */
    u8 copyChars;          /* 0x0D: 1 = characters at `chars` copied to `tile` when drawn */
    u8 frameCount;    /* 0x0E */
    u8 index;         /* 0x0F: current animation */
    void *frames;     /* 0x10 */
    u8 frame;         /* 0x14 */
    u8 cell;          /* 0x15 */
    u8 duration;      /* 0x16 */
    u8 timer;         /* 0x17 */
    u16 tile;         /* 0x18: first OBJ tile (unkD = 1) */
    u8 dirtyMain : 1; /* 0x1A bit 0: characters still to copy (main screen) */
    u8 dirtySub : 1;  /* 0x1A bit 1: (sub screen) */
    u8 byteFrames;    /* 0x1B: frames are u8 pairs */

    MapSpriteAnim() : cells(NULL) {}
};

/* A single OAM entry in place of the anim state (mode 1 of SpriteMgr_Add; ItemIcon_SetOam). */
struct MapSpriteOam {
    u16 unk0;       /* 0x0 */
    u16 attr0;      /* 0x2 */
    u16 attr1;      /* 0x4 */
    u16 attr2;      /* 0x6 */
};

/* Sprite part (0x2C bytes) as in UiPos (UiScreen.h); drawn with SpriteMgr_Add.
   The inline constructor is the loop of the Map / TouchFx02098588 constructors. */
struct MapSprite {
    s32 x;          /* 0x00: 24.8 */
    s32 y;          /* 0x04 */
    int height;       /* 0x08: height (subtracted from y) */
    u8 objPriority;        /* 0x0C: OBJ priority */
    u8 shadow;        /* 0x0D: shadow (1-based index into s_ShadowOams, list 3) */
    u8 visFlags;        /* 0x0E: 1 at construction; bit 0 visible, bit 1, bit 2 semi-transparent */
    u8 unkF;        /* 0x0F: bits 0-4 attr1 bits 9-13, bits 6-7 attr0 bits 8-9 */
    MapSpriteAnim anim;  /* 0x10; mode 1 of SpriteMgr_Add: a MapSpriteOam instead (Oam()) */

    MapSprite() : height(0), objPriority(0), shadow(0), visFlags(1), unkF(0) {}
    MapSpriteOam &Oam() { return *(MapSpriteOam *)&anim; }
};

/*
 * Map+0x1C (0x34 bytes): sprite loaded from a file (MapTv_ReadFile, s_Path_MapTv_ReadFile_0), drawn by
 * MapTv_Draw; MapTv_Free releases it (the inline destructor calls it).
 */
struct MapObj1C {
    MapSprite sprite;  /* 0x00 */
    void *data;        /* 0x2C: heap block */
    u16 slot;          /* 0x30: freed with ObjCharSlots_FreeOne */
    u8 unk32[2];       /* 0x32 */

    MapObj1C() : data(NULL) {}
    ~MapObj1C() { MapTv_Free(this); }
};

/* Map+0x50 (0x18 bytes): position marker (MapMarker_Init / MapMarker_Hide, drawn by MapMarker_Draw). */
struct MapMarker {
    s32 x;          /* 0x00: 20.12 */
    s32 y;          /* 0x04 */
    int unk8;       /* 0x08 */
    u8 unkC;        /* 0x0C */
    u8 unkD;        /* 0x0D */
    u8 visible;     /* 0x0E: 1 at construction */
    u8 unkF;        /* 0x0F */
    u8 unk10[8];    /* 0x10 */

    MapMarker() : unk8(0), unkC(0), unkD(0), visible(1) {}
};

/* Map+0x68 / Map+0x9C (0x34 bytes); MapObj68_Free releases it. */
struct MapObj68 {
    MapSprite sprite;  /* 0x00 */
    void *data;        /* 0x2C: heap block */
    u8 released;       /* 0x30: 1 = nothing loaded */
    u8 unk31[3];       /* 0x31 */

    MapObj68() : data(NULL), released(1) {}
    ~MapObj68() { MapObj68_Free(this); }
};

/*
 * Map+0x118 (0x2D8 bytes): falling particles drawn over outdoor maps, probably the weather
 * (kind from Weather_GetToday: 1/3 = 11 particles moving left (speed 0x120 / 0x400),
 * 2/4 = 16 particles drifting down on a sine curve (speed 0x40 / 0x700)).
 * Init MapWeather_Init, update MapWeather_Update, draw MapWeather_Draw.
 */
struct MapWeather {
    MapSprite sprites[16];  /* 0x000 */
    u8 phase[16];           /* 0x2C0 */
    u16 angle;              /* 0x2D0 */
    u8 count;               /* 0x2D2 */
    u8 kind;                /* 0x2D3 */
    s32 speed;              /* 0x2D4 */
};

/* Vertical screen shake (MapShake_Update(shake, map) sets Map::unk10). */
struct MapShake {
    s8 amount;    /* 0x0: sign flips every frame */
    u8 active;    /* 0x1 */
    u16 timer;    /* 0x2: random jitter while non-zero */
};

/*
 * Node of MapAnimList (heap blocks of 0x18 bytes, _Znwm; the kinds are defined in
 * src/map_anim_020ebe58.cpp). `update` returns FALSE when the node is finished (then removed).
 */
struct MapAnimNode {
    MapAnimNode *next;                  /* 0x0 */
    BOOL (*update)(MapAnimNode *node);  /* 0x4 */
};

/*
 * Map+0x104: list of tile/palette animation nodes built from the map's anim block
 * (src/map_anim_020ebe58.cpp: ctor, add MapAnim_Add, update MapAnim_Update, clear MapAnim_Clear).
 */
class MapAnimList {
public:
    MapAnimList();
    virtual ~MapAnimList();

    MapAnimNode *head;  /* 0x4: first node */
    void *unk8;         /* 0x8 */
    MapAnimNode *tail;  /* 0xC: last node (&head when empty: `next` is at offset 0) */
};

class Map {
public:
    Map();
    virtual ~Map();

    int id;               /* 0x004: map/map.bin slot, -1 = none */
    s32 scrollX;          /* 0x008: 24.8 pixels */
    s32 scrollY;          /* 0x00C */
    s32 shakeY;           /* 0x010: added to scrollY (MapShake, MapShake_Update) */
    u16 width;            /* 0x014: in 8x8 tiles */
    u16 height;           /* 0x016 */
    s16 hofs;             /* 0x018: BG scroll registers */
    s16 vofs;             /* 0x01A */
    MapObj1C unk1C;       /* 0x01C */
    MapMarker marker;     /* 0x050 */
    MapObj68 unk68;       /* 0x068 */
    MapObj68 unk9C;       /* 0x09C */
    u8 mainScreen;        /* 0x0D0: 1 = main engine BG (0x06000000), 0 = sub (0x06200000) */
    u8 season;            /* 0x0D1 */
    u8 unkD2[2];          /* 0x0D2 */
    u16 *cells;           /* 0x0D4: heap block: 3 layers of width*height BG entries */
    u8 *attr;             /* 0x0D8: width*height attribute bytes */
    void *anim;           /* 0x0DC: anim block */
    u16 *patches;         /* 0x0E0: patch-set block */
    u16 *rows[3];         /* 0x0E4: per layer, first visible row */
    s32 minX;             /* 0x0F0: scroll bounds (24.8, Map_SetScrollBounds) */
    s32 minY;             /* 0x0F4 */
    s32 maxX;             /* 0x0F8 */
    s32 maxY;             /* 0x0FC */
    u8 *bgVram;           /* 0x100: BG VRAM base */
    MapAnimList anims;    /* 0x104 */
    u8 weatherOn;         /* 0x114: weather particles active */
    u8 unk115[3];         /* 0x115 */
    MapWeather weather;   /* 0x118 */
    u16 screen[3][0x320]; /* 0x3F0: per layer 25 rows x 32 BG entries (visible part) */
    u16 palettes[4][0x1E0]; /* 0x16B0: time-of-day sets (palette RAM 0x040-0x3FF); interiors use [0] */
};

#define MAP_ASSERT_OFFSET(type, field, off) \
    typedef char __check_##type##_##field[((unsigned long)&((type *)0)->field == (off)) ? 1 : -1]

typedef char __check_MapSprite_size[(sizeof(MapSprite) == 0x2C) ? 1 : -1];
typedef char __check_MapSpriteAnim_size[(sizeof(MapSpriteAnim) == 0x1C) ? 1 : -1];
MAP_ASSERT_OFFSET(MapSpriteAnim, index, 0x0F);
MAP_ASSERT_OFFSET(MapSpriteAnim, frames, 0x10);
MAP_ASSERT_OFFSET(MapSpriteAnim, frame, 0x14);
MAP_ASSERT_OFFSET(MapSpriteAnim, tile, 0x18);
MAP_ASSERT_OFFSET(MapSpriteAnim, byteFrames, 0x1B);
typedef char __check_MapObj1C_size[(sizeof(MapObj1C) == 0x34) ? 1 : -1];
typedef char __check_MapMarker_size[(sizeof(MapMarker) == 0x18) ? 1 : -1];
typedef char __check_MapObj68_size[(sizeof(MapObj68) == 0x34) ? 1 : -1];
typedef char __check_MapAnimList_size[(sizeof(MapAnimList) == 0x10) ? 1 : -1];
MAP_ASSERT_OFFSET(Map, marker, 0x50);
MAP_ASSERT_OFFSET(Map, unk1C, 0x1C);
MAP_ASSERT_OFFSET(Map, unk68, 0x68);
MAP_ASSERT_OFFSET(Map, unk9C, 0x9C);
MAP_ASSERT_OFFSET(Map, mainScreen, 0xD0);
MAP_ASSERT_OFFSET(Map, cells, 0xD4);
MAP_ASSERT_OFFSET(Map, bgVram, 0x100);
MAP_ASSERT_OFFSET(Map, anims, 0x104);
MAP_ASSERT_OFFSET(Map, weatherOn, 0x114);
MAP_ASSERT_OFFSET(Map, weather, 0x118);
MAP_ASSERT_OFFSET(Map, screen, 0x3F0);
MAP_ASSERT_OFFSET(Map, palettes, 0x16B0);
typedef char __check_MapWeather_size[(sizeof(MapWeather) == 0x2D8) ? 1 : -1];

#endif
