#include "game/map.h"
#include "game/map_tile.h"
#include "game/GameData.h"
#include "game/GameClock.h"
#include "game/data_table.h"

/*
 * Crop growth record, 12 bytes per crop kind (MapTile::a.kind) at s_CropTypes (Field_PickUp);
 * kind 0x14 is grass.
 */
struct CropDef {
    u16 patch;      /* 0x0: map patch of stage 1 (Field_PickUp) */
    u8 stageDays[5]; /* 0x2: days of each stage (Crop_AdjustStageDays), 0xFF = fully grown */
    u8 last;        /* 0x7: last stage, 0xFF = removed when harvested */
    u16 witheredPatch; /* 0x8: halfword stored in tile bits 16-31 when the crop withers (Field_SeasonChange) */
    u8 season;      /* 0xA: last season (0-based) the crop grows in, 4 = any (Field_SeasonChange) */
    u8 unkB;        /* 0xB */
};

/* s_FruitTreeTypes: per big (2x2) field object (10 bytes; Field_PickUp). */
struct BigObjDef {
    u16 patch;      /* 0x0 */
    u8 stageDays[4]; /* 0x2: days of sizes 0..3 */
    u8 seasonSize4; /* 0x6: season in which size 3 grows to 4 */
    u8 seasonSize5; /* 0x7: season in which size 4 grows to 5 */
    u8 fruitDays;   /* 0x8: days of size 5 (stored in MapTile::b.unk18) */
    u8 unk9;        /* 0x9 */
};

/* Item produced by Field_PickUp (id, quality/argument). */
struct FieldItem {
    s16 id;
    s16 arg;
};

/* {x, y} offset (tables of this file) */
struct S16Pair {
    s16 x;
    s16 y;
};

extern "C" {

extern const u8 s_BuildingSize[];     /* per size: {width, height} */
extern char s_FieldNewLitterPerDay[];
extern char s_FieldNewLitterAtSeason[];
extern const S16Pair s_TreeShadeOffsets[4];  /* neighbour offsets */
struct S8Pair {
    s8 x;
    s8 y;
};
extern const S8Pair s_GrazeOffsets[9];  /* 3x3 neighbourhood offsets */
extern char s_CropTypes[];
extern char s_FruitTreeTypes[];
extern const DropDef g_DropDefs[];
extern char s_SeedKinds[];
extern const u8 g_FieldMapIds[10];   /* map ids of the field maps */
extern char vtbl_ClockVar[];
extern const u16 g_FieldRectOffsets[];    /* per field map: byte offset of its MapRect list */
extern GameData *g_GameData;
extern Map *g_FieldMaps[2];   /* two field maps (Field_AttachMap) */
extern u8 g_RipeGrassPerBlock[7][8];   /* per 8x8 block of field 0 (1-based): count of flag5 kind-0x14 tiles */
extern char g_MapIcons[];
s16 Basement_GetSeasonStone(int idx);
MapTile Field_ReadTile(int mapId, int x, int y);
int Field_Water(int mapId, int x, int y, int arg);
int Field_PickUp(int mapId, int x, int y, FieldItem *out);
int Field_UseHammer(int mapId, int x, int y, int power, u8 flag);
int Field_UseAxe(int mapId, int x, int y, int power, u8 flag);
void Field_SpawnEffect(int map, int kind, int x, int y);
void Field_CutGrass(MapTile *t, int map, int x, int y);
void Field_TrySpawnBigCrop(int map, u16 *cells, MapRect *r);
void Field_RemoveBigCrop(int mapId);
void Field_SeasonChange(int season);
void Field_TryRaiseTreeSeedQuality(int map, int x, int y, u32 a, u32 b);
int Field_FellTree(MapTile *t, int map, int x, int y, u8 flag);
void Field_Untill2x2(MapTile *t, int map, int x, int y);
void Field_ShadeAround(int map, int x, int y);
void Field_MarkShaded(MapTile *t);
void Field_UnshadeAround(int map, int x, int y);
BOOL Field_TryUnshade(MapTile *t, int map, int x, int y);
BOOL Field_TreeHasRoom(MapTile *t, int map, int x, int y);
BOOL Field_IsRipeGrass(int x, int y);
BOOL Field_FindRipeGrassInBlock(int bx, int by, int *outX, int *outY);
void Field_CountRipeGrass(void);
BOOL Field_FindDryCrop(int mapId, int *x, int *y, u32 *cursor);
int Field_WaterCrop(int mapId, int x, int y);
BOOL Field_FindDebris(int mapId, int *x, int *y, u32 *cursor);
int Field_ClearDebris(int mapId, int x, int y, u8 *out);
BOOL Field_FindHarvestable(int mapId, int *x, int *y, u32 *cursor);
int Field_HarvestTile(int mapId, int x, int y, FieldItem *out);
int Field_CheckWaterSpot(int a, int b, int c);
MapTile *Field_GetTileSafe(int map, int x, int y);
MapRect *Field_FindRect(int map, u32 x, u32 y);
int Field_GetMapIndex(int mapId);
MapTile *Field_GetOriginTile(MapTile *t, int map, int *x, int *y);
BOOL Field_ClearObject(MapTile *t, int map, int x, int y);
void Drop_ScatterObjects(int map);
int Crop_GetGrassPatch(int map, int x, int y, MapTile *t);
int Crop_AdjustStageDays(int v, int map, MapTile *t);
void _ZNK8TimeBase13GetFarmSeasonEv(void);
void GameFlag_Set(int flag);
u8 GameCounter_Get(int i);
void GameCounter_Set(int i, int value);
int GameCounter_Add(int i, int amount);
void GameCounter16_Add(int id, int amount);
Unk75B0Rec *GameFlagRec_Get(int id);
void GameFlagRec_Set(int id, int a, int b, int c, int d);
int Weather_GetToday(void);
void *_Znam(u32 size);
void _ZdaPv(void *p);
u32 Rand_Next32(void);
int Rand_UpTo(int n);
void MapIcons_Spawn(void *mgr, int map, int kind, f32 x, f32 y);
void Map_DrawFieldTile(Map *self, int x, int y, int arg);
void MapMarker_Hide(MapMarker *marker);
void MIi_CpuClear32(u32 value, void *dest, u32 size);
void MI_CpuFill8(void *dst, u8 value, u32 size);
void _fflt(void);
void _s32_div_f(void);

void Field_ClearArea(int x, int y, int w, int h);
/* MapRect list of a field map (index from Field_GetMapIndex). */
inline MapRect *Field_RectsBegin(int map) {
    return (MapRect *)((u8 *)g_FieldRectOffsets + g_FieldRectOffsets[map]);
}
inline MapRect *Field_RectsEnd(int map) {
    return (MapRect *)((u8 *)g_FieldRectOffsets + g_FieldRectOffsets[map + 1]);
}

// 0x020b0514
void Field_InitScene(void) {
    Field_CountRipeGrass();
    g_FieldMaps[1] = 0;
    g_FieldMaps[0] = 0;
}

// 0x020b0534
void Field_AttachMap(Map *map, BOOL first) {
    if (first) {
        g_FieldMaps[0] = map;
    } else {
        g_FieldMaps[1] = map;
    }
}

// 0x020b0550
void Field_DetachMap(BOOL first) {
    if (first) {
        g_FieldMaps[0] = 0;
    } else {
        g_FieldMaps[1] = 0;
    }
}

// 0x020b0570
MapTile Field_ReadTile(int mapId, int x, int y) {
    MapTile *t = Field_GetTileSafe(Field_GetMapIndex(mapId), x, y);
    if (t != NULL) {
        return *t;
    }
    MapTile tile;
    tile.raw = -1;
    return tile;
}

// 0x020b05a0
int Field_UseHoe(int mapId, int x, int y) {
    int map = Field_GetMapIndex(mapId);
    MapTile *t = Field_GetTileSafe(map, x, y);
    if (t == NULL) {
        return 0;
    }
    int rain;
    if (map < 6) {
        BOOL winter = GameClockObj()->GetFarmSeason() == 3;
        if (winter) {
            return 0;
        }
        rain = Weather_GetToday();
    } else {
        rain = 0;
    }
    int patch = 0x401;
    int patch2 = 0xffff;
    switch (t->lo.type) {
    case 0:
        t->lo.flag3 = 1;
        t->lo.flag4 = 0;
        break;
    case 1:
        if (t->a.stage == 0) {
            patch2 = 0x7500;
            t->raw &= 0x48;
            break;
        }
        if (t->a.stage == 1 && t->a.kind == 0x14) {
            t->raw &= 0x48;
            break;
        }
        return 0;
    case 2:
        t = Field_GetOriginTile(t, map, &x, &y);
        if (t->b.size != 0) {
            return 0;
        }
        Field_ClearObject(t, map, x, y);
        if (rain) {
            Field_GetTile(map, x + 1, y)->lo.flag4 = 1;
            Field_GetTile(map, x, y + 1)->lo.flag4 = 1;
            Field_GetTile(map, x + 1, y + 1)->lo.flag4 = 1;
        }
        patch2 = 0x7507;
        break;
    default:
        return 0;
    }
    if (rain) {
        t->lo.flag4 = 1;
        patch = 0x402;
    }
    if (g_FieldMaps[0] != NULL && g_FieldMaps[0]->id == mapId) {
        Map_DrawFieldTile(g_FieldMaps[0], x, y, patch);
        if (patch2 == 0x7507) {
            Map_DrawFieldTile(g_FieldMaps[0], x + 1, y, patch);
            Map_DrawFieldTile(g_FieldMaps[0], x, y + 1, patch);
            Map_DrawFieldTile(g_FieldMaps[0], x + 1, y + 1, patch);
        }
        if (patch2 != 0xffff) {
            Map_DrawFieldTile(g_FieldMaps[0], x, y, patch2);
        }
    }
    if (g_FieldMaps[1] != NULL && g_FieldMaps[1]->id == mapId) {
        Map_DrawFieldTile(g_FieldMaps[1], x, y, patch);
        if (patch2 == 0x7507) {
            Map_DrawFieldTile(g_FieldMaps[1], x + 1, y, patch);
            Map_DrawFieldTile(g_FieldMaps[1], x, y + 1, patch);
            Map_DrawFieldTile(g_FieldMaps[1], x + 1, y + 1, patch);
        }
        if (patch2 != 0xffff) {
            Map_DrawFieldTile(g_FieldMaps[1], x, y, patch2);
        }
    }
    return 1;
}

// 0x020b0924
int Field_Sow(int mapId, int x, int y, int item, u32 quality) {
    MapTile *t;
    u32 kind;
    int map = Field_GetMapIndex(mapId);
    t = Field_GetTileSafe(map, x, y);
    if (t == NULL || !t->lo.flag3) {
        return 0;
    }
    if (map < 6) {
        BOOL winter = GameClockObj()->GetFarmSeason() == 3;
        if (winter) {
            return 0;
        }
    }
    kind = ((const u8 *)s_SeedKinds)[item - 0xc7];
    if (item < 0xdb) {
        if (t->lo.type == 0) {
            if (kind == 0x13 && (u8)Rand_Next32() <= 0xdd) {
                kind = 0x12;
            }
            t->lo.type = 1;
            t->a.kind = kind;
            t->crop.unk13 = quality;
            t->a.stage = 0;
            t->crop.stageDays = Crop_AdjustStageDays(((const CropDef *)s_CropTypes)[kind].stageDays[0], map, t);
        } else if (t->lo.type == 1) {
            if (t->a.stage != 0) {
                return 0;
            }
            if (kind == 0x13) {
                if (t->a.kind != 0x13 && t->a.kind != 0x12) {
                    return 0;
                }
            } else if (t->a.kind != kind) {
                return 0;
            }
            if (quality != t->crop.unk13 || t->crop.unk13 >= 0x63) {
                return 0;
            }
            if (t->lo.flag7) {
                return 0;
            }
            if (Rand_Next32() & 1) {
                t->lo.flag7 = 1;
                t->crop.unk13 = t->crop.unk13 + 1;
            }
            return 1;
        } else {
            return 0;
        }
    } else if (item < 0xe0) {
        Field_TryRaiseTreeSeedQuality(map, x, y, kind, quality);
        Field_TryRaiseTreeSeedQuality(map, x + 1, y, kind, quality);
        Field_TryRaiseTreeSeedQuality(map, x, y + 1, kind, quality);
        Field_TryRaiseTreeSeedQuality(map, x + 1, y + 1, kind, quality);
        if (t->lo.type != 0) {
            return 0;
        }
        MapTile *t1 = Field_GetTile(map, x + 1, y);
        if (t1 == NULL || t1->lo.type != 0 || !t1->lo.flag3) {
            return 0;
        }
        MapTile *t2 = Field_GetTile(map, x, y + 1);
        if (t2 == NULL || t2->lo.type != 0 || !t2->lo.flag3) {
            return 0;
        }
        MapTile *t3 = Field_GetTile(map, x + 1, y + 1);
        if (t3 == NULL || t3->lo.type != 0 || !t3->lo.flag3) {
            return 0;
        }
        t->lo.type = 2;
        t->b.unk8 = kind;
        t->b.quality = quality;
        t->b.size = 0;
        t->b.unk18 = Crop_AdjustStageDays(((const BigObjDef *)s_FruitTreeTypes)[kind].stageDays[0], map, t);
        t->b.unk29 = 6;
        t->b.corner = 0;
        *t1 = *t;
        t1->b.corner = 1;
        t2->lo.type = 2;
        t2->b.unk8 = kind;
        t2->b.corner = 2;
        t3->lo.type = 2;
        t3->b.unk8 = kind;
        t3->b.corner = 3;
    } else {
        return 0;
    }
    if (g_FieldMaps[0] != NULL && g_FieldMaps[0]->id == mapId) {
        Map_DrawFieldTile(g_FieldMaps[0], x, y, 0x1522);
        if (t->lo.type == 2) {
            Map_DrawFieldTile(g_FieldMaps[0], x + 1, y, 0x1522);
            Map_DrawFieldTile(g_FieldMaps[0], x, y + 1, 0x1522);
            Map_DrawFieldTile(g_FieldMaps[0], x + 1, y + 1, 0x1522);
        }
    }
    if (g_FieldMaps[1] != NULL && g_FieldMaps[1]->id == mapId) {
        Map_DrawFieldTile(g_FieldMaps[1], x, y, 0x1522);
        if (t->lo.type == 2) {
            Map_DrawFieldTile(g_FieldMaps[1], x + 1, y, 0x1522);
            Map_DrawFieldTile(g_FieldMaps[1], x, y + 1, 0x1522);
            Map_DrawFieldTile(g_FieldMaps[1], x + 1, y + 1, 0x1522);
        }
    }
    return 1;
}

// 0x020b0e9c
int Field_Water(int mapId, int x, int y, int arg) {
    int map = Field_GetMapIndex(mapId);
    MapTile *t = Field_GetTileSafe(map, x, y);
    if (t == NULL || !t->lo.flag3 || t->lo.flag4) {
        return 0;
    }
    if (map < 6) {
        BOOL winter = GameClockObj()->GetFarmSeason() == 3;
        if (winter) {
            return 0;
        }
    }
    BOOL show = TRUE;
    if (t->lo.type == 1 && t->a.kind == 0x14 && t->a.stage != 0) {
        show = FALSE;
    }
    t->lo.flag4 = 1;
    if (show) {
        if (g_FieldMaps[0] != NULL && g_FieldMaps[0]->id == mapId) {
            Map_DrawFieldTile(g_FieldMaps[0], x, y, 0x402);
        }
        if (g_FieldMaps[1] != NULL && g_FieldMaps[1]->id == mapId) {
            Map_DrawFieldTile(g_FieldMaps[1], x, y, 0x402);
        }
    }
    GameCounter16_Add(3, 1);
    if (arg != 0) {
        return 1;
    }
    GameFlag_Set(0x76b);
    Field_CheckWaterSpot(mapId, x, y);
    return 1;
}

// 0x020b100c
int Field_PickUp(int mapId, int x, int y, FieldItem *out) {
    int map = Field_GetMapIndex(mapId);
    MapTile *t = Field_GetTileSafe(map, x, y);
    if (t == NULL) {
        return 0;
    }
    int patch;
    switch (t->lo.type) {
    case 1: {
        if (!t->lo.flag5) {
            return 0;
        }
        if (t->a.kind == 0x14) {
            return 0;
        }
        out->id = t->a.kind + 0xe3;
        out->arg = t->crop.unk13;
        const CropDef *def = &((const CropDef *)s_CropTypes)[t->a.kind];
        t->lo.flag5 = 0;
        if (def->last == 0xff) {
            t->raw &= 0x58;
            patch = 0x6500;
        } else {
            t->a.stage = def->last;
            t->crop.stageDays = Crop_AdjustStageDays(def->stageDays[def->last], map, t);
            patch = def->patch - 1 + t->a.stage;
        }
        break;
    }
    case 2: {
        if (!t->lo.flag5) {
            return 0;
        }
        int x0 = x;
        t = Field_GetOriginTile(t, map, &x, &y);
        out->id = t->b.unk8 + 0xf7;
        out->arg = t->b.quality;
        const BigObjDef *def = &((const BigObjDef *)s_FruitTreeTypes)[t->b.unk8];
        if (x0 == x) {
            patch = def->patch + 1 + 0x4000;
        } else {
            t = Field_GetTile(map, x0, y);
            patch = def->patch + 3 + 0x5000;
        }
        t->b.size = 5;
        t->b.unk18 = def->fruitDays;
        t->lo.flag5 = 0;
        Field_GetTile(map, x0, y + 1)->lo.flag5 = 0;
        break;
    }
    case 3:
        out->id = g_DropDefs[t->a.kind].item;
        out->arg = 0;
        if (out->id == -1) {
            return 0;
        }
        t->raw &= 0x58;
        patch = 0x7500;
        break;
    default:
        return 0;
    }
    if (g_FieldMaps[0] != NULL && g_FieldMaps[0]->id == mapId) {
        Map_DrawFieldTile(g_FieldMaps[0], x, y, patch);
    }
    if (g_FieldMaps[1] != NULL && g_FieldMaps[1]->id == mapId) {
        Map_DrawFieldTile(g_FieldMaps[1], x, y, patch);
    }
    return 1;
}

// 0x020b1320
int Field_PutDownItem(int mapId, int x, int y, int item) {
    int kind;
    int patch;
    int map;
    MapTile *t;
    int patch2;
    map = Field_GetMapIndex(mapId);
    t = Field_GetTileSafe(map, x, y);
    if (t == NULL || t->lo.type != 0) {
        return 0;
    }
    patch2 = 0x400;
    if (map < 6) {
        BOOL winter = GameClockObj()->GetFarmSeason() == 3;
        if (winter) {
            patch2 = 0xffff;
        }
    }
    switch (item) {
    case 0x18b:
        kind = 1;
        patch = 0xb500;
        break;
    case 0x18a:
        kind = 2;
        patch = 0xb502;
        break;
    case 0x18d:
        kind = 0x18;
        patch = 0xb501;
        break;
    case 0x18e:
        kind = 0x19;
        patch = 0xb505;
        break;
    case 0x18f:
        kind = 0x1a;
        patch = 0xb503;
        break;
    default:
        return 0;
    }
    t->raw = (kind << 8) + 3;
    t->raw += g_DropDefs[kind].hp << 15;
    if (g_FieldMaps[0] != NULL && g_FieldMaps[0]->id == mapId) {
        Map_DrawFieldTile(g_FieldMaps[0], x, y, patch);
        if (patch2 != 0xffff) {
            Map_DrawFieldTile(g_FieldMaps[0], x, y, patch2);
        }
    }
    if (g_FieldMaps[1] != NULL && g_FieldMaps[1]->id == mapId) {
        Map_DrawFieldTile(g_FieldMaps[1], x, y, patch);
        if (patch2 != 0xffff) {
            Map_DrawFieldTile(g_FieldMaps[1], x, y, patch2);
        }
    }
    return 1;
}

// 0x020b14e8
int Field_UseSickle(int mapId, int x, int y) {
    int map = Field_GetMapIndex(mapId);
    MapTile *t = Field_GetTileSafe(map, x, y);
    if (t == NULL) {
        return 0x19;
    }
    int result = 0x19;
    int patch = 0xffff;
    switch (t->lo.type) {
    case 1:
        if (t->a.kind == 0x14) {
            if (t->lo.flag5) {
                Field_CutGrass(t, map, x, y);
                result = 3;
            }
        } else if (t->a.stage != 0) {
            result = 1;
            t->raw &= 0x58;
            patch = 0x6500;
        }
        break;
    case 3:
        if (g_DropDefs[t->a.kind].tileFlags & 1) {
            result = 1;
            if ((u32)(t->a.kind - 0x13) <= 3) {
                result = 2;
            }
            t->raw &= 0x58;
            patch = 0x7500;
        }
        break;
    case 4:
        result = 2;
        t->raw &= 0x58;
        patch = 0x6500;
        break;
    }
    if (patch != 0xffff) {
        if (g_FieldMaps[0] != NULL && g_FieldMaps[0]->id == mapId) {
            Map_DrawFieldTile(g_FieldMaps[0], x, y, patch);
        }
        if (g_FieldMaps[1] != NULL && g_FieldMaps[1]->id == mapId) {
            Map_DrawFieldTile(g_FieldMaps[1], x, y, patch);
        }
    }
    return result;
}

// 0x020b1670
int Field_UseHammer(int mapId, int x, int y, int power, u8 flag) {
    int map;
    int effect;
    MapTile *t;
    int patch;
    int dmg;
    int result;
    map = Field_GetMapIndex(mapId);
    t = Field_GetTileSafe(map, x, y);
    if (t == NULL) {
        return -1;
    }
    effect = 0x19;
    patch = 0xffff;
    result = -1;
    switch (t->lo.type) {
    case 0:
        if (t->lo.flag3 == 1) {
            t->lo.flag3 = 0;
            patch = 0x400;
            if (!flag) {
                GameFlag_Set(0x76b);
            }
        }
        break;
    case 3: {
        const DropDef *d = &g_DropDefs[t->a.kind];
        if (!(d->tileFlags & 2)) {
            break;
        }
        dmg = power - d->hardness;
        if (dmg <= 0) {
            break;
        }
        MapTile *o = Field_GetOriginTile(t, map, &x, &y);
        int hp = o->obj.hp - dmg;
        if (hp > 0) {
            o->obj.hp = hp;
            break;
        }
        result = 0;
        switch (o->a.kind) {
        case 1:
            result = 1;
            effect = 6;
            patch = 0x7500;
            GameCounter16_Add(4, 1);
            break;
        case 4:
            effect = 0x87;
            patch = 0x7507;
            result = 2;
            GameCounter_Add(0x11, 1);
            break;
        case 5:
            effect = 0x88;
            patch = 0x7507;
            result = 3;
            break;
        case 0x18:
            effect = 0xb;
            patch = 0x7500;
            break;
        case 0x19:
            effect = 0xc;
            patch = 0x7500;
            break;
        case 0x1a:
            effect = 0xd;
            patch = 0x7500;
            break;
        case 0x17:
            patch = 0x7500;
            break;
        }
        if (patch == 0x7500) {
            o->raw &= 0x48;
        } else {
            Field_ClearObject(o, map, x, y);
        }
        break;
    }
    }
    if (patch != 0xffff) {
        if (g_FieldMaps[0] != NULL && g_FieldMaps[0]->id == mapId) {
            Map_DrawFieldTile(g_FieldMaps[0], x, y, patch);
        }
        if (g_FieldMaps[1] != NULL && g_FieldMaps[1]->id == mapId) {
            Map_DrawFieldTile(g_FieldMaps[1], x, y, patch);
        }
        Field_SpawnEffect(mapId, effect, x, y);
    }
    return result;
}

// 0x020b190c
int Field_UseAxe(int mapId, int x, int y, int power, u8 flag) {
    int map = Field_GetMapIndex(mapId);
    MapTile *t = Field_GetTileSafe(map, x, y);
    if (t == NULL) {
        return -1;
    }
    int effect = 0x19;
    int patch = 0xffff;
    int result = -1;
    switch (t->lo.type) {
    case 2: {
        MapTile *o = Field_GetOriginTile(t, map, &x, &y);
        int size = o->b.size;
        if (size == 0) {
            break;
        }
        int dmg = power - 7;
        if (dmg <= 0) {
            break;
        }
        int hp = o->b.unk29 - dmg;
        if (hp > 0) {
            o->b.unk29 = hp;
            break;
        }
        effect = 0x85;
        if (size == 1) {
            result = 2;
        } else if (size == 2) {
            result = 3;
        } else {
            result = 6;
        }
        patch = Field_FellTree(o, map, x, y, 1);
        break;
    }
    case 3: {
        const DropDef *d = &g_DropDefs[t->a.kind];
        if (!(d->tileFlags & 4)) {
            break;
        }
        MapTile *o = Field_GetOriginTile(t, map, &x, &y);
        if (o->c.flag18) {
            break;
        }
        o->c.flag18 = 1;
        int dmg = power - d->hardness;
        if (dmg <= 0) {
            break;
        }
        int hp = o->obj.hp - dmg;
        if (hp > 0) {
            o->obj.hp = hp;
            break;
        }
        result = 0;
        switch (o->a.kind) {
        case 2:
            result = 1;
            effect = 4;
            patch = 0x7500;
            GameCounter16_Add(5, 1);
            break;
        case 3:
            effect = 0x85;
            patch = 0x7507;
            result = 6;
            GameCounter_Add(0x12, 1);
            break;
        case 0x18:
            effect = 0xb;
            patch = 0x7500;
            break;
        case 0x17:
            patch = 0x7500;
            break;
        }
        if (patch == 0x7500) {
            o->raw &= 0x48;
        } else {
            Field_ClearObject(o, map, x, y);
        }
        break;
    }
    }
    if (patch != 0xffff) {
        if (g_FieldMaps[0] != NULL && g_FieldMaps[0]->id == mapId) {
            Map_DrawFieldTile(g_FieldMaps[0], x, y, patch);
        }
        if (g_FieldMaps[1] != NULL && g_FieldMaps[1]->id == mapId) {
            Map_DrawFieldTile(g_FieldMaps[1], x, y, patch);
        }
        Field_SpawnEffect(mapId, effect, x, y);
    }
    return result;
}

// 0x020b1bc4
void Field_ClearHitFlags(int mapId) {
    int map = Field_GetMapIndex(mapId);
    if (map == 0xb) {
        return;
    }
    MapRect *r = Field_RectsBegin(map);
    MapRect *end = Field_RectsEnd(map);
    for (; r < end; r++) {
        MapTile *t = r->tiles;
        MapTile *tend = t + (r->x1 - r->x0) * (r->y1 - r->y0);
        for (; t < tend; t++) {
            if (t->raw != -1 && t->lo.type == 3) {
                t->c.flag18 = 0;
            }
        }
    }
}

// 0x020b1c74
void Field_SpawnEffect(int map, int kind, int x, int y) {
    if (kind == 0x19) {
        return;
    }
    if (kind & 0x80) {
        MapIcons_Spawn(g_MapIcons, map, kind & 0x7f, (x << 12) + 0x1000, (y << 12) + 0x2000);
    } else {
        MapIcons_Spawn(g_MapIcons, map, kind & 0x7f, (x << 12) + 0x800, (y << 12) + 0x1000);
    }
}

// 0x020b1d14
void Field_CutGrass(MapTile *t, int map, int x, int y) {
    const CropDef *def = (const CropDef *)(s_CropTypes + 0x14 * sizeof(CropDef));
    t->a.stage = def->last;
    t->crop.stageDays = Crop_AdjustStageDays(def->stageDays[def->last], map, t);
    t->lo.flag5 = 0;
    if (map == 0) {
        g_RipeGrassPerBlock[(u32)y / 8 + 1][(u32)x / 8 + 1]--;
    }
    int up = 0xffff;
    int down = 0xffff;
    MapTile *n = Field_GetTile(map, x, y - 1);
    if (n != NULL && n->lo.type == 1 && n->a.kind == 0x14 && n->a.stage >= 2) {
        up = Crop_GetGrassPatch(map, x, y - 1, n);
    }
    n = Field_GetTile(map, x, y + 1);
    if (n != NULL && n->lo.type == 1 && n->a.kind == 0x14 && n->a.stage >= 2) {
        down = Crop_GetGrassPatch(map, x, y + 1, n);
    }
    int mapId = g_FieldMapIds[map];
    if (g_FieldMaps[0] != NULL && g_FieldMaps[0]->id == mapId) {
        if (up != 0xffff) {
            Map_DrawFieldTile(g_FieldMaps[0], x, y - 1, up);
        }
        if (down != 0xffff) {
            Map_DrawFieldTile(g_FieldMaps[0], x, y + 1, down);
        }
        Map_DrawFieldTile(g_FieldMaps[0], x, y, 0x403);
    }
    if (g_FieldMaps[1] != NULL && g_FieldMaps[1]->id == mapId) {
        if (up != 0xffff) {
            Map_DrawFieldTile(g_FieldMaps[1], x, y - 1, up);
        }
        if (down != 0xffff) {
            Map_DrawFieldTile(g_FieldMaps[1], x, y + 1, down);
        }
        Map_DrawFieldTile(g_FieldMaps[1], x, y, 0x403);
    }
}

// 0x020b1f80
void Field_ResetMapTiles(int mapId) {
    int map = Field_GetMapIndex(mapId);
    MapRect *r = Field_RectsBegin(map);
    MapRect *end = Field_RectsEnd(map);
    for (; r < end; r++) {
        MapTile *t = r->tiles;
        MapTile *tend = t + (r->x1 - r->x0) * (r->y1 - r->y0);
        for (; t < tend; t++) {
            if (t->raw != -1) {
                t->raw = 0;
            }
        }
    }
}

// 0x020b2010
void Field_FillAreaWithObjects(u32 x, u32 y, u32 w, u32 h, int variant) {
    BOOL skip = variant == 0;
    if (skip) {
        skip = GameClockObj()->GetSeason() == 3;
    }
    if (skip) {
        return;
    }
    for (u32 ty = y; ty < y + h; ty++) {
        for (u32 tx = x; tx < x + w; tx++) {
            MapTile *t = Field_GetTile(0, tx, ty);
            int kind;
            switch (variant) {
            default:
            case 0:
                kind = 0;
                break;
            case 1:
                kind = 0x17;
                break;
            case 2:
                kind = 1;
                break;
            }
            t->raw = (kind << 8) + 3;
            t->raw += g_DropDefs[kind].hp << 15;
        }
    }
}

// 0x020b2144
void Field_DailyUpdate(void) {
    MapTile *t;
    u16 *c;
    int x;
    const BigObjDef *def;
    int map;
    int y;
    int s;
    int season = GameClockObj()->GetSeason();
    int weather = Weather_GetToday();
    if (GameClockObj()->GetDay() == 0) {
        Field_SeasonChange(season);
    }
    u8 n = ((const u8 *)s_FieldNewLitterPerDay)[season];
    if (weather == 1) {
        n++;
    } else if (weather == 3 || weather == 4) {
        n += 2;
    }
    Drop_ScatterObjects(n);
    u16 *cells = (u16 *)_Znam(0x1a0);
    for (map = 0; map < 10; map++) {
        if (map < 6) {
            s = GameClockObj()->GetSeason();
            weather = Weather_GetToday();
        } else if (map == 6) {
            s = GameClockObj()->GetSeason();
            weather = 0;
        } else {
            int v = Basement_GetSeasonStone(map - 6);
            if (v == -1) {
                s = 3;
            } else {
                weather = 0;
                s = v - 0x182;
            }
        }
        MapRect *r = Field_RectsBegin(map);
        MapRect *end = Field_RectsEnd(map);
        for (; r < end; r++) {
            MIi_CpuClear32(0, cells, 0x1a0);
            c = cells;
            t = r->tiles;
            for (y = r->y0; y < r->y1; y++) {
                for (x = r->x0; x < r->x1; x++, t++, c++) {
                    s32 raw = t->raw;
                    if (raw == -1) {
                        continue;
                    }
                    if (s != 3) {
                        switch (t->lo.type) {
                        case 1: {
                            if (t->lo.flag6) {
                                t->raw = raw & 0x48;
                                break;
                            }
                            int kind = t->a.kind;
                            const CropDef *cdef = &((const CropDef *)s_CropTypes)[kind];
                            if (cdef->season != s && cdef->season != 4) {
                                t->raw = raw & 0x48;
                                break;
                            }
                            if (t->lo.flag5) {
                                break;
                            }
                            if (kind == 0x14) {
                                t->crop.stageDays--;
                                if (t->crop.stageDays != 0) {
                                    break;
                                }
                                t->a.stage += t->a.stage == 0 ? 2 : 1;
                            } else {
                                if (!t->lo.flag4) {
                                    break;
                                }
                                t->crop.stageDays--;
                                if (t->crop.stageDays != 0) {
                                    break;
                                }
                                t->a.stage++;
                            }
                            if (cdef->stageDays[t->a.stage] == 0xff) {
                                t->lo.flag5 = 1;
                                if (t->a.kind != 0x14) {
                                    *c = (t->a.kind << 8) + t->crop.unk13 + 1;
                                }
                            } else {
                                t->crop.stageDays = Crop_AdjustStageDays(cdef->stageDays[t->a.stage], map, t);
                            }
                            break;
                        }
                        case 2: {
                            def = &((const BigObjDef *)s_FruitTreeTypes)[t->b.unk8];
                            if (t->b.corner != 0) {
                                break;
                            }
                            if (t->b.size == 1 && !Field_TreeHasRoom(t, map, x, y)) {
                                break;
                            }
                            if (def->unk9 == 2 && t->b.size >= 5) {
                                MapTile *nb = Field_GetTile(map, x + 1, y);
                                if (!nb->lo.flag5) {
                                    nb->b.unk18--;
                                    if (nb->b.unk18 == 0) {
                                        nb->b.size = 6;
                                        nb->lo.flag5 = 1;
                                        Field_GetTile(map, x + 1, y + 1)->lo.flag5 = 1;
                                    }
                                }
                            }
                            if (t->lo.flag5) {
                                break;
                            }
                            t->b.unk18--;
                            if (t->b.unk18 != 0) {
                                break;
                            }
                            switch (t->b.size) {
                            case 0:
                                t->b.size++;
                                t->b.unk18 = Crop_AdjustStageDays(def->stageDays[t->b.size], map, t);
                                Field_Untill2x2(t, map, x, y);
                                break;
                            case 1:
                                t->b.size++;
                                t->b.unk18 = Crop_AdjustStageDays(def->stageDays[t->b.size], map, t);
                                Field_ShadeAround(map, x, y);
                                break;
                            case 2:
                                t->b.size++;
                                t->b.unk18 = Crop_AdjustStageDays(def->stageDays[t->b.size], map, t);
                                break;
                            case 3:
                                if ((u8)s == def->seasonSize4) {
                                    t->b.unk18 = 1;
                                    t->b.size = 4;
                                } else {
                                    t->b.unk18 = 30 - GameClockObj()->GetDay();
                                }
                                break;
                            case 4:
                                if ((u8)s == def->seasonSize5) {
                                    t->b.size = 5;
                                    t->b.unk18 = def->fruitDays;
                                    if (def->unk9 == 2) {
                                        MapTile *nb = Field_GetTile(map, x + 1, y);
                                        nb->b.size = t->b.size;
                                        nb->b.unk18 = t->b.unk18;
                                    }
                                } else {
                                    t->b.unk18 = 30 - GameClockObj()->GetDay();
                                }
                                break;
                            case 5:
                                t->b.size = 6;
                                t->lo.flag5 = 1;
                                Field_GetTile(map, x, y + 1)->lo.flag5 = 1;
                                break;
                            }
                            break;
                        }
                        }
                    }
                    t->lo.flag4 = (u8)(weather ? TRUE : FALSE);
                }
            }
            Field_TrySpawnBigCrop(map, cells, r);
        }
    }
    _ZdaPv(cells);
    Field_CountRipeGrass();
}

// 0x020b2974
void Field_TrySpawnBigCrop(int map, u16 *cells, MapRect *r) {
    int prev;
    int cur;
    int n;
    int mapId;
    u16 *c = cells;
    int y;
    int x;
    if (map >= 6) {
        return;
    }
    mapId = g_FieldMapIds[map];
    if (GameFlagRec_Get(mapId)->unk2 != 0) {
        return;
    }
    n = (u8)Rand_Next32();
    for (y = r->y0; y < r->y1 - 1; y++) {
        cur = 0;
        for (x = r->x0; x < r->x1; x++, c++) {
            prev = cur;
            cur = *c;
            if (prev != 0 && prev == cur) {
                u16 *p = c + (r->x1 - r->x0) - 1;
                if (p[0] == prev && p[1] == prev && --n == 0) {
                    GameFlagRec_Set(mapId, (prev >> 8) + 0x111, (prev & 0xff) - 1, x - 1, y);
                    int px = x - 1;
                    Field_GetTile(map, px, y)->raw = 5;
                    Field_GetTile(map, x, y)->raw = 0x10005;
                    Field_GetTile(map, px, y + 1)->raw = 0x20005;
                    Field_GetTile(map, x, y + 1)->raw = 0x30005;
                    return;
                }
            }
        }
    }
}


// 0x020b2af0
void Field_RemoveBigCrop(int mapId) {
    Unk75B0Rec *rec = GameFlagRec_Get(mapId);
    if (rec->unk2 == 0) {
        return;
    }
    int map = Field_GetMapIndex(mapId);
    MapTile *t = Field_GetTile(map, rec->unk0, rec->unk1);
    Field_ClearObject(t, map, rec->unk0, rec->unk1);
    if (g_FieldMaps[0] != NULL && g_FieldMaps[0]->id == mapId) {
        MapMarker_Hide(&g_FieldMaps[0]->marker);
    }
    if (g_FieldMaps[1] != NULL && g_FieldMaps[1]->id == mapId) {
        MapMarker_Hide(&g_FieldMaps[1]->marker);
    }
    GameFlagRec_Set(mapId, 0, 0, 0, 0);
}

// 0x020b2ba8
void Field_SeasonChange(int season) {
    Drop_ScatterObjects(((const u8 *)s_FieldNewLitterAtSeason)[season]);
    MapTile *t = (MapTile *)g_GameData->fieldTiles;
    if (season == 3) {
        MapTile *p;
        MapTile *tend;
        for (int map = 0; map <= 6; map++) {
            MapRect *r = Field_RectsBegin(map);
            MapRect *end = Field_RectsEnd(map);
            for (; r < end; r++) {
                p = r->tiles;
                tend = p + (r->x1 - r->x0) * (r->y1 - r->y0);
                for (; p < tend; p++) {
                    s32 raw = p->raw;
                    if (raw == -1) {
                        continue;
                    }
                    switch (p->lo.type) {
                    case 0:
                        if (map < 6) {
                            p->lo.flag3 = 0;
                        }
                        break;
                    case 1:
                        if (p->a.kind == 0x14 && p->a.stage != 0) {
                            const CropDef *def = (const CropDef *)(s_CropTypes + 0x14 * sizeof(CropDef));
                            p->a.stage = def->last;
                            p->crop.stageDays = Crop_AdjustStageDays(def->stageDays[def->last], map, p);
                        } else {
                            p->raw &= 0x40;
                        }
                        break;
                    case 2:
                        if (p->b.corner == 0 && p->b.size > 3) {
                            p->b.size = 3;
                            p->b.unk18 = 1;
                        }
                        break;
                    case 3:
                        if (!(g_DropDefs[p->a.kind].seasonMask & 8)) {
                            p->raw = raw & 0x40;
                        }
                        break;
                    case 4:
                        p->raw = raw & 0x40;
                        break;
                    case 5:
                        break;
                    }
                    p->lo.flag5 = 0;
                }
            }
        }
        for (int i = 0; i < 6; i++) {
            Field_RemoveBigCrop(g_FieldMapIds[i]);
        }
        return;
    }
    MapTile *end = t + 0xC8A;
    for (; t < end; t++) {
        s32 raw = t->raw;
        if (raw == -1) {
            continue;
        }
        switch (t->lo.type) {
        case 0:
            break;
        case 1: {
            const CropDef *def = &((const CropDef *)s_CropTypes)[t->a.kind];
            int last = def->season + 1;
            if (last == season) {
                if (t->a.stage == 0) {
                    t->raw = raw & 0x48;
                } else {
                    t->lo.type = 4;
                    t->lo.flag5 = 0;
                    t->h.hi = def->witheredPatch;
                }
            } else if (last < season) {
                t->raw = raw & 0x48;
            }
            break;
        }
        case 2:
            t->lo.flag5 = 0;
            if (t->b.corner == 0 && t->b.size >= 5) {
                t->b.size = 3;
            }
            break;
        case 3:
            if (!(g_DropDefs[t->a.kind].seasonMask & (1 << season))) {
                t->raw = raw & 0x48;
            }
            break;
        case 4:
            t->raw = raw & 0x48;
            break;
        case 5:
            break;
        }
    }
    for (int i = 0; i < 6; i++) {
        int id = g_FieldMapIds[i];
        Unk75B0Rec *rec = GameFlagRec_Get(id);
        if (rec->unk2 != 0 && ((const CropDef *)s_CropTypes)[rec->unk2 - 0x111].season + 1 <= season) {
            Field_RemoveBigCrop(id);
        }
    }
}

// 0x020b2f4c
void Field_SetupNewGame(void) {
    Drop_ScatterObjects(0);
    MapTile *t0 = Field_GetTile(0, 0x17, 0x11);
    Field_ClearObject(t0, 0, 0x17, 0x11);
    MapTile *t1 = Field_GetTile(0, 0x18, 0x11);
    MapTile *t2 = Field_GetTile(0, 0x17, 0x12);
    MapTile *t3 = Field_GetTile(0, 0x18, 0x12);
    t0->lo.type = 2;
    t0->b.unk8 = 0;
    t0->b.quality = 0;
    t0->b.unk18 = 0x1d;
    t0->b.size = 4;
    t0->b.unk29 = 6;
    t0->b.corner = 0;
    *t1 = *t0;
    t1->b.corner = 1;
    t2->lo.type = 2;
    t2->b.unk8 = 0;
    t2->b.corner = 2;
    t3->lo.type = 2;
    t3->b.unk8 = 0;
    t3->b.corner = 3;
    Field_ShadeAround(0, 0x17, 0x11);
}

// 0x020b3058
void Field_ApplyToMap(Map *self) {
    int map = Field_GetMapIndex(self->id);
    if (map == 11) {
        return;
    }
    int season = self->season;
    MapRect *r = Field_RectsBegin(map);
    MapRect *const end = Field_RectsEnd(map);
    MapTile *t;
    int x;
    int patch;
    int y;
    for (; r < end; r++) {
        t = r->tiles;
        for (y = r->y0; y < r->y1; y++) {
            for (x = r->x0; x < r->x1; x++, t++) {
                if (t->raw == -1) {
                    continue;
                }
                int ground;
                if (t->lo.flag3) {
                    ground = t->lo.flag4 ? 0x401 + 1 : 0x401;
                } else {
                    ground = 0x400;
                }
                patch = 0xffff;
                switch (t->lo.type) {
                case 0:
                    break;
                case 1:
                    if (t->a.stage == 0) {
                        patch = 0x1522;
                    } else if (t->a.kind != 0x14) {
                        patch = t->a.stage + (*(u16 *)(s_CropTypes + t->a.kind * 12) - 1);
                        if (t->a.kind == 0x12 && t->a.stage >= 3) {
                            patch += 2;
                        }
                    } else if (t->a.stage == 1) {
                        patch = 0x7500;
                        ground = 0x401 + 2;
                    } else {
                        patch = 0x7500;
                        ground = Crop_GetGrassPatch(map, x, y, t);
                    }
                    break;
                case 2:
                    if (t->b.corner != 0) {
                        break;
                    }
                    switch (t->b.size) {
                    case 0:
                        if (map >= 6 || season != 3) {
                            Map_DrawFieldTile(self, x + 1, y, 0x1522);
                            Map_DrawFieldTile(self, x, y + 1, 0x1522);
                            Map_DrawFieldTile(self, x + 1, y + 1, 0x1522);
                            patch = 0x1522;
                        }
                        break;
                    case 1:
                        patch = 0xb509;
                        break;
                    case 2:
                        patch = 0x450c;
                        break;
                    case 3:
                        patch = 0x550d;
                        break;
                    case 4:
                        patch = *(u16 *)(s_FruitTreeTypes + t->b.unk8 * 10);
                        break;
                    case 5:
                    case 6:
                        Map_DrawFieldTile(self, x, y, 0x550d);
                        patch = *(u16 *)(s_FruitTreeTypes + t->b.unk8 * 10) + t->b.size + 0x3ffc;
                        break;
                    }
                    if (((u8 *)s_FruitTreeTypes)[t->b.unk8 * 10 + 9] == 2 && t->b.size >= 5) {
                        MapTile *n = Field_GetTile(map, x + 1, y);
                        Map_DrawFieldTile(self, x, y, *(u16 *)(s_FruitTreeTypes + n->b.unk8 * 10) + n->b.size + 0x4ffe);
                    }
                    break;
                case 3:
                    patch = *(u16 *)&g_DropDefs[t->a.kind];
                    if ((u32)(t->a.kind - 3) <= 2 && t->a.corner != 0) {
                        patch = 0xffff;
                    }
                    break;
                case 4:
                    patch = t->h.hi;
                    break;
                }
                if (patch != 0xffff) {
                    Map_DrawFieldTile(self, x, y, patch);
                }
                if (map >= 6 || season != 3) {
                    Map_DrawFieldTile(self, x, y, ground);
                }
            }
        }
    }
}

// 0x020b347c
void Field_TryRaiseTreeSeedQuality(int map, int x, int y, u32 a, u32 b) {
    MapTile *t = Field_GetTile(map, x, y);
    if (t == NULL || t->lo.type != 2) {
        return;
    }
    t = Field_GetOriginTile(t, map, &x, &y);
    if (a != t->b.unk8) {
        return;
    }
    if (t->b.size != 0) {
        return;
    }
    if (b != t->b.quality) {
        return;
    }
    if (t->b.quality >= 99) {
        return;
    }
    if (t->lo.flag7) {
        return;
    }
    if (!(Rand_Next32() & 1)) {
        return;
    }
    t->lo.flag7 = 1;
    t->b.quality++;
}

static inline s32 ObjTile(const DropDef *def) {
    s32 v = 0x203;
    v += def->hp << 15;
    return v;
}
/* 24 dead doubles: 4 pcodes each at instruction selection, deleted before scheduling, so they
 * only move mwcc's 100-pcode block split (scheduling.md [GY], [FX]). The split before t->raw &= 0x48 gives pass 1 the ROM's place of the stack-parameter load. */
static inline void Field_SplitBlock(void) {
    double d0 = 0.0, d1 = 0.0, d2 = 0.0, d3 = 0.0, d4 = 0.0, d5 = 0.0, d6 = 0.0, d7 = 0.0, d8 = 0.0,
           d9 = 0.0, d10 = 0.0, d11 = 0.0, d12 = 0.0, d13 = 0.0, d14 = 0.0, d15 = 0.0, d16 = 0.0,
           d17 = 0.0, d18 = 0.0, d19 = 0.0, d20 = 0.0, d21 = 0.0, d22 = 0.0, d23 = 0.0;
}
// 0x020b3594
int Field_FellTree(MapTile *t, int map, int x, int y, u8 flag) {
    MapTile *r = Field_GetTile(map, x + 1, y);
    MapTile *d = Field_GetTile(map, x, y + 1);
    MapTile *rd = Field_GetTile(map, x + 1, y + 1);
    if (t->b.size == 1) {
        const DropDef *def = &g_DropDefs[2];
        Field_SplitBlock();
        t->raw &= 0x48;
        r->raw = ObjTile(def);
        d->raw = ObjTile(def);
        rd->raw &= 0x48;
        if (flag) { r->c.flag18 = 1; d->c.flag18 = 1; }
        return 0x8502;
    }
    t->raw = (3 << 8) + 3;
    t->raw += g_DropDefs[3].hp << 15;
    r->raw = (3 << 8) + 3 + (1 << 13);
    d->raw = (3 << 8) + 3 + (2 << 13);
    rd->raw = (3 << 8) + 3 + (3 << 13);
    if (flag) { t->c.flag18 = 1; }
    Field_UnshadeAround(map, x, y);
    return 0x8508;
}


// 0x020b36cc
void Field_Untill2x2(MapTile *t, int map, int x, int y) {
    t->lo.flag3 = 0;
    Field_GetTile(map, x + 1, y)->lo.flag3 = 0;
    Field_GetTile(map, x, y + 1)->lo.flag3 = 0;
    Field_GetTile(map, x + 1, y + 1)->lo.flag3 = 0;
}

// 0x020b3740
void Field_ShadeAround(int map, int x, int y) {
    MapTile *t;
    int i;
    y--;
    for (i = 0; i < 4; i++) {
        t = Field_GetTile(map, x - 1 + i, y);
        if (t != NULL) {
            Field_MarkShaded(t);
        }
    }
    for (i = 0; i < 2; i++) {
        y++;
        t = Field_GetTile(map, x - 1, y);
        if (t != NULL) {
            Field_MarkShaded(t);
        }
        t = Field_GetTile(map, x + 2, y);
        if (t != NULL) {
            Field_MarkShaded(t);
        }
    }
}

// 0x020b37d8
void Field_MarkShaded(MapTile *t) {
    t->lo.flag6 = 1;
    if (t->lo.type == 1) {
        t->raw &= 0x48;
    }
}

// 0x020b3800
void Field_UnshadeAround(int map, int x, int y) {
    MapTile *t;
    int i;
    y--;
    for (i = 0; i < 4; i++) {
        t = Field_GetTile(map, x - 1 + i, y);
        if (t != NULL) {
            Field_TryUnshade(t, map, x - 1 + i, y);
        }
    }
    for (i = 0; i < 2; i++) {
        y++;
        t = Field_GetTile(map, x - 1, y);
        if (t != NULL) {
            Field_TryUnshade(t, map, x - 1, y);
        }
        t = Field_GetTile(map, x + 2, y);
        if (t != NULL) {
            Field_TryUnshade(t, map, x + 2, y);
        }
    }
}

// 0x020b38bc
BOOL Field_TryUnshade(MapTile *t, int map, int x, int y) {
    const S16Pair *d = s_TreeShadeOffsets;
    for (int i = 0; i < 4; i++) {
        int nx = x + d->x;
        int ny = y + d->y;
        d++;
        MapTile *n = Field_GetTile(map, nx, ny);
        if (n != NULL) {
            n = Field_GetOriginTile(n, map, &nx, &ny);
            if (n->lo.type == 2 && n->b.size >= 2) {
                return FALSE;
            }
        }
    }
    t->lo.flag6 = 0;
    return TRUE;
}

// 0x020b3978
BOOL Field_TreeHasRoom(MapTile *t, int map, int x, int y) {
    if (t->lo.flag6 == 1) {
        return FALSE;
    }
    if (Field_GetTile(map, x + 1, y)->lo.flag6 == 1) {
        return FALSE;
    }
    if (Field_GetTile(map, x, y + 1)->lo.flag6 == 1) {
        return FALSE;
    }
    if (Field_GetTile(map, x + 1, y + 1)->lo.flag6 == 1) {
        return FALSE;
    }
    for (int i = 0; i < 4; i++) {
        int nx = x - 1 + i;
        int ny = y - 1;
        MapTile *n = Field_GetTile(map, nx, ny);
        if (n != NULL && n->lo.type == 2) {
            if (Field_GetOriginTile(n, map, &nx, &ny)->b.size >= 2) {
                return FALSE;
            }
        }
    }
    return TRUE;
}

// 0x020b3ab8
BOOL Field_IsRipeGrass(int x, int y) {
    MapTile *t = Field_GetTile(0, x, y);
    if (t != NULL && t->lo.flag5 && t->lo.type == 1 && t->a.kind == 0x14) {
        return TRUE;
    }
    return FALSE;
}

// 0x020b3b14
BOOL Field_FindRipeGrassInBlock(int bx, int by, int *outX, int *outY) {
    int x0 = (bx - 1) * 8;
    int y0 = (by - 1) * 8;
    int r = Rand_UpTo(0x3f);
    int x = r % 8;
    int y = r / 8;
    for (int i = 0; i < 0x40; i++) {
        if (++x >= 8) {
            x = 0;
            if (++y >= 8) {
                y = 0;
            }
        }
        if (Field_IsRipeGrass(x + x0, y + y0)) {
            *outX = x + x0;
            *outY = y + y0;
            return TRUE;
        }
    }
    return FALSE;
}

// 0x020b3bbc
BOOL Field_GrazeGrass(fx32 px, fx32 py) {
    int i;
    int j;
    int bx = (u32)(px >> 12) / 8 + 1;
    int by = (u32)(py >> 12) / 8 + 1;
    for (i = 0; i < 9; i++) {
        int x;
        int y;
        int nx = bx + s_GrazeOffsets[i].x;
        int ny = by + s_GrazeOffsets[i].y;
        if (g_RipeGrassPerBlock[ny][nx] != 0 && Field_FindRipeGrassInBlock(nx, ny, &x, &y)) {
            MapTile *t = Field_GetTile(0, x, y);
            Field_CutGrass(t, 0, x, y);
            return TRUE;
        }
    }
    for (j = 0; j < 0x38; j++) {
        int x;
        int y;
        if (++bx >= 8) {
            by++;
            bx = 0;
            if (by >= 7) {
                by = 0;
            }
        }
        if (g_RipeGrassPerBlock[by][bx] != 0 && Field_FindRipeGrassInBlock(bx, by, &x, &y)) {
            MapTile *t = Field_GetTile(0, x, y);
            Field_CutGrass(t, 0, x, y);
            return TRUE;
        }
    }
    return FALSE;
}

// 0x020b3d08
void Field_CountRipeGrass(void) {
    MI_CpuFill8(g_RipeGrassPerBlock, 0, sizeof(g_RipeGrassPerBlock));
    MapRect *r = Field_RectsBegin(0);
    MapRect *end = Field_RectsEnd(0);
    for (; r < end; r++) {
        MapTile *t = r->tiles;
        for (int y = r->y0; y < r->y1; y++) {
            for (int x = r->x0; x < r->x1; x++, t++) {
                if (t->raw != -1 && t->lo.flag5 && t->lo.type == 1 && t->a.kind == 0x14) {
                    g_RipeGrassPerBlock[(u32)y / 8 + 1][(u32)x / 8 + 1]++;
                }
            }
        }
    }
}

// 0x020b3df0
void Field_ClearArea(int x, int y, int w, int h) {
    for (int ty = y; ty < y + h; ty++) {
        for (int tx = x; tx < x + w; tx++) {
            MapTile *t = Field_GetTile(0, tx, ty);
            switch (t->lo.type) {
            case 0:
                break;
            case 1:
                if (t->a.stage != 0 && t->lo.flag5 && t->a.kind == 0x14) {
                    g_RipeGrassPerBlock[(u32)ty / 8 + 1][(u32)tx / 8 + 1]--;
                }
                break;
            case 2:
            case 3:
            case 4:
                Field_ClearObject(t, 0, tx, ty);
                break;
            case 5:
                Field_RemoveBigCrop(1);
                break;
            }
            t->raw = -1;
        }
    }
}

// 0x020b3f14
void Field_RestoreArea(int x, int y, int w, int h) {
    for (int ty = y; ty < y + h; ty++) {
        for (int tx = x; tx < x + w; tx++) {
            MapRect *r = Field_FindRect(0, tx, ty);
            int dx = tx - r->x0;
            int dy = ty - r->y0;
            MapTile *row = r->tiles + dy * (r->x1 - r->x0);
            MapTile *t = &row[dx];
            row[dx].raw = 0;
            if (!Field_TryUnshade(t, 0, dx, dy)) {
                t->lo.flag6 = 1;
            }
        }
    }
}

// 0x020b3fb8
int Field_CheckBuildArea(int x, int y, int size) {
    int x1 = x + s_BuildingSize[size * 2];
    int y1 = y + (s_BuildingSize + 1)[size * 2];
    int result = 2;
    for (; y < y1; y++) {
        for (int i = x; i < x1; i++) {
            MapTile *t = Field_GetTileSafe(0, i, y);
            if (t == NULL) {
                return 0;
            }
            if (t->lo.type != 0 && t->lo.type != 4) {
                result = 1;
            }
        }
    }
    return result;
}

// 0x020b4054
BOOL Field_FindDryCrop(int mapId, int *x, int *y, u32 *cursor) {
    int map = Field_GetMapIndex(mapId);
    MapRect *r = Field_RectsBegin(map);
    MapRect *const end = Field_RectsEnd(map);
    u32 skip = 0;
    if (cursor != NULL) {
        for (skip = *cursor; r < end; r++) {
            u32 n = (r->x1 - r->x0) * (r->y1 - r->y0);
            if (skip < n) {
                break;
            }
            skip -= n;
        }
    }
    int count = 0;
    for (; r < end; r++) {
        MapTile *t = r->tiles + skip;
        MapTile *tend = r->tiles + (r->x1 - r->x0) * (r->y1 - r->y0);
        skip = 0;
        for (; t < tend; t++, count++) {
            if (t->raw != -1 && !t->lo.flag4 && t->lo.type == 1 && t->a.kind != 0x14) {
                int idx = t - r->tiles;
                *x = r->x0 + idx % (r->x1 - r->x0);
                *y = r->y0 + idx / (r->x1 - r->x0);
                if (cursor != NULL) {
                    *cursor += count;
                }
                return TRUE;
            }
        }
    }
    return FALSE;
}

// 0x020b41ec
BOOL Field_AnyDryCrop(void) {
    int x;
    int y;
    for (int i = 0; i < 6; i++) {
        if (Field_FindDryCrop(g_FieldMapIds[i], &x, &y, 0)) {
            return TRUE;
        }
    }
    return FALSE;
}

// 0x020b424c
int Field_CountCrops(int mapId) {
    int map = Field_GetMapIndex(mapId);
    int n = 0;
    MapRect *r = Field_RectsBegin(map);
    MapRect *end = Field_RectsEnd(map);
    for (; r < end; r++) {
        MapTile *t = r->tiles;
        MapTile *tend = t + (r->x1 - r->x0) * (r->y1 - r->y0);
        for (; t < tend; t++) {
            if (t->raw != -1 && t->lo.type == 1 && t->a.kind != 0x14) {
                n++;
            }
        }
    }
    return n;
}

// 0x020b4304
int Field_WaterCrop(int mapId, int x, int y) {
    MapTile *t = Field_GetTileSafe(Field_GetMapIndex(mapId), x, y);
    if (t == NULL || !t->lo.flag3 || t->lo.flag4) {
        return 0;
    }
    if (t->lo.type != 1 || t->a.kind == 0x14) {
        return 0;
    }
    return Field_Water(mapId, x, y, 1);
}

/* The ROM numbers count between the result split temp and the named locals: count is reused as
   the per-rectangle tile count of the cursor loop, so its counting lifetime is a split temp. */
// 0x020b4394
BOOL Field_FindDebris(int mapId, int *x, int *y, u32 *cursor) {
    int result;
    int count;
    int map = Field_GetMapIndex(mapId);
    Unk61ECRec *recs = g_GameData->unk61EC;
    MapRect *r = Field_RectsBegin(map);
    MapRect *const end = Field_RectsEnd(map);
    BOOL a = recs[1].flag ? TRUE : FALSE;
    BOOL b = recs[2].flag ? TRUE : FALSE;
    u32 skip = 0;
    if (cursor != NULL) {
        for (skip = *cursor; r < end; r++) {
            count = (r->x1 - r->x0) * (r->y1 - r->y0);
            if (skip < count) {
                break;
            }
            skip -= count;
        }
    }
    count = 0;
    result = 0;
    MapTile *t;
    for (; r < end; r++) {
        t = r->tiles + skip;
        MapTile *tend = r->tiles + (r->x1 - r->x0) * (r->y1 - r->y0);
        skip = 0;
        for (; t < tend; t++, count++) {
            if (t->raw != -1 && t->lo.type == 3) {
                if (a && (t->a.kind == 2 || t->a.kind == 3)) {
                    result = t->a.kind == 2 ? 1 : 4;
                    goto found;
                }
                if (b && (t->a.kind == 1 || t->a.kind == 4 || t->a.kind == 5)) {
                    result = t->a.kind == 1 ? 1 : 4;
                    goto found;
                }
            }
        }
    }
found:
    int idx = t - r->tiles;
    *x = r->x0 + idx % (r->x1 - r->x0);
    *y = r->y0 + idx / (r->x1 - r->x0);
    if (cursor != NULL) {
        *cursor += count;
    }
    return result;
}


// 0x020b45ac
BOOL Field_AnyDebris(void) {
    int x;
    int y;
    for (int i = 0; i < 6; i++) {
        if (Field_FindDebris(g_FieldMapIds[i], &x, &y, 0)) {
            return TRUE;
        }
    }
    return FALSE;
}

// 0x020b460c
int Field_CountDebris(int mapId) {
    int map = Field_GetMapIndex(mapId);
    Unk61ECRec *recs = g_GameData->unk61EC;
    MapRect *r = Field_RectsBegin(map);
    MapRect *end = Field_RectsEnd(map);
    BOOL a = recs[1].flag ? TRUE : FALSE;
    BOOL b = recs[2].flag ? TRUE : FALSE;
    int n = 0;
    for (; r < end; r++) {
        MapTile *t = r->tiles;
        MapTile *tend = t + (r->x1 - r->x0) * (r->y1 - r->y0);
        for (; t < tend; t++) {
            if (t->raw != -1 && t->lo.type == 3) {
                if (a && (t->a.kind == 2 || t->a.kind == 3)) {
                    n++;
                }
                if (b && (t->a.kind == 1 || t->a.kind == 4 || t->a.kind == 5)) {
                    n++;
                }
            }
        }
    }
    return n;
}

// 0x020b4738
int Field_ClearDebris(int mapId, int x, int y, u8 *out) {
    MapTile tile = Field_ReadTile(mapId, x, y);
    if (tile.raw == -1 || tile.lo.type != 3) {
        return 0;
    }
    if (tile.a.kind == 2 || tile.a.kind == 3) {
        int r = Field_UseAxe(mapId, x, y, 100, 1);
        *out = 1;
        return r;
    }
    if (tile.a.kind == 1 || tile.a.kind == 4 || tile.a.kind == 5) {
        int r = Field_UseHammer(mapId, x, y, 100, 1);
        *out = 0;
        return r;
    }
    return 0;
}

// 0x020b4814
BOOL Field_FindHarvestable(int mapId, int *x, int *y, u32 *cursor) {
    int map = Field_GetMapIndex(mapId);
    MapRect *r = Field_RectsBegin(map);
    MapRect *const end = Field_RectsEnd(map);
    u32 skip = 0;
    if (cursor != NULL) {
        for (skip = *cursor; r < end; r++) {
            u32 n = (r->x1 - r->x0) * (r->y1 - r->y0);
            if (skip < n) {
                break;
            }
            skip -= n;
        }
    }
    int count = 0;
    for (; r < end; r++) {
        MapTile *t = r->tiles + skip;
        MapTile *tend = r->tiles + (r->x1 - r->x0) * (r->y1 - r->y0);
        skip = 0;
        for (; t < tend; t++, count++) {
            if (t->raw != -1
                && (t->lo.flag5 || (t->lo.type == 3 && t->a.kind >= 6 && t->a.kind < 0x17))
                && !(t->lo.type == 1 && t->a.kind == 0x14)) {
                int idx = t - r->tiles;
                *x = r->x0 + idx % (r->x1 - r->x0);
                *y = r->y0 + idx / (r->x1 - r->x0);
                if (cursor != NULL) {
                    *cursor += count;
                }
                return TRUE;
            }
        }
    }
    return FALSE;
}

// 0x020b49cc
BOOL Field_AnyHarvestable(void) {
    int x;
    int y;
    for (int i = 0; i < 6; i++) {
        if (Field_FindHarvestable(g_FieldMapIds[i], &x, &y, 0)) {
            return TRUE;
        }
    }
    return FALSE;
}

// 0x020b4a2c
int Field_CountHarvestable(int mapId) {
    int map = Field_GetMapIndex(mapId);
    int n = 0;
    MapRect *r = Field_RectsBegin(map);
    MapRect *end = Field_RectsEnd(map);
    for (; r < end; r++) {
        MapTile *t = r->tiles;
        MapTile *tend = t + (r->x1 - r->x0) * (r->y1 - r->y0);
        for (; t < tend; t++) {
            if (t->raw != -1
                && (t->lo.flag5 || (t->lo.type == 3 && t->a.kind >= 6 && t->a.kind < 0x17))
                && !(t->lo.type == 1 && t->a.kind == 0x14)
                && !(t->lo.type == 2 && t->b.corner >= 2)) {
                n++;
            }
        }
    }
    return n;
}

// 0x020b4b40
int Field_HarvestTile(int mapId, int x, int y, FieldItem *out) {
    MapTile *t = Field_GetTileSafe(Field_GetMapIndex(mapId), x, y);
    if (t != NULL && t->raw != -1
        && (t->lo.flag5 || (t->lo.type == 3 && t->a.kind >= 6 && t->a.kind < 0x17))
        && !(t->lo.type == 1 && t->a.kind == 0x14)) {
        return Field_PickUp(mapId, x, y, out);
    }
    return 0;
}

// 0x020b4bfc
int Field_WaterNear(int mapId, fx32 px, fx32 py, int *dir) {
    int r;
    if ((r = Field_WaterCrop(mapId, (px + 0x800) >> 12, py >> 12)) != 0) {
        *dir = 1;
        return r;
    }
    if ((r = Field_WaterCrop(mapId, px >> 12, (py + 0x700) >> 12)) != 0) {
        *dir = 2;
        return r;
    }
    if ((r = Field_WaterCrop(mapId, (px - 0x800) >> 12, py >> 12)) != 0) {
        *dir = 3;
        return r;
    }
    if ((r = Field_WaterCrop(mapId, px >> 12, (py - 0x900) >> 12)) != 0) {
        *dir = 0;
        return r;
    }
    return 0;
}

// 0x020b4ca8
int Field_ClearDebrisNear(int mapId, fx32 px, fx32 py, int *dir, u8 *out) {
    int r;
    if ((r = Field_ClearDebris(mapId, (px + 0x800) >> 12, py >> 12, out)) != 0) {
        *dir = 1;
        return r;
    }
    if ((r = Field_ClearDebris(mapId, px >> 12, (py + 0x700) >> 12, out)) != 0) {
        *dir = 2;
        return r;
    }
    if ((r = Field_ClearDebris(mapId, (px - 0x800) >> 12, py >> 12, out)) != 0) {
        *dir = 3;
        return r;
    }
    if ((r = Field_ClearDebris(mapId, px >> 12, (py - 0x900) >> 12, out)) != 0) {
        *dir = 0;
        return r;
    }
    return 0;
}

// 0x020b4d68
BOOL Field_HarvestNear(int mapId, fx32 px, fx32 py, int *dir, FieldItem *out) {
    if (Field_HarvestTile(mapId, (px + 0x800) >> 12, py >> 12, out)) {
        *dir = 1;
        return TRUE;
    }
    if (Field_HarvestTile(mapId, px >> 12, (py + 0x700) >> 12, out)) {
        *dir = 2;
        return TRUE;
    }
    if (Field_HarvestTile(mapId, (px - 0x800) >> 12, py >> 12, out)) {
        *dir = 3;
        return TRUE;
    }
    if (Field_HarvestTile(mapId, px >> 12, (py - 0x900) >> 12, out)) {
        *dir = 0;
        return TRUE;
    }
    return FALSE;
}

// 0x020b4e38
void Field_RollWaterSpots(int id) {
    u32 area = Rand_Next32();
    MapRect *begin;
    MapRect *end;
    MapRect *rect;
    int k;
    for (int i = 0; i < 3; i++, id += 3) {
        do {
            area = (area + 1) % 6;
        } while (area == 0);
        begin = Field_RectsBegin(area);
        end = Field_RectsEnd(area);
        do {
            rect = &begin[Rand_UpTo(end - begin - 1)];
            k = Rand_UpTo((rect->x1 - rect->x0) * (rect->y1 - rect->y0) - 1);
        } while (rect->tiles[k].raw == -1);
        int x0 = rect->x0;
        int w = rect->x1 - x0;
        int y = rect->y0 + k / w;
        GameCounter_Set(id, g_FieldMapIds[area]);
        GameCounter_Set(id + 1, (u8)(x0 + k % w));
        GameCounter_Set(id + 2, (u8)y);
    }
}

// 0x020b4f58
int Field_CheckWaterSpot(int a, int b, int c) {
    int id = 0x14;
    for (int i = 0; i < 3; i++, id += 3) {
        int v = GameCounter_Get(id);
        if (a == v) {
            int v1 = GameCounter_Get(id + 1);
            int v2 = GameCounter_Get(id + 2);
            if (b == v1 && c == v2) {
                GameCounter_Set(id, (u8)(v | 0x80));
                return i;
            }
        }
    }
    return -1;
}

// 0x020b4fd4
void Field_ResetGrownOnPlayerMap(void) {
    MapRect *r;
    MapTile *t;
    int x;
    int map;
    int y;
    MapRect *end;
    map = Field_GetMapIndex(g_GameData->entityPos[0].map);
    r = Field_RectsBegin(map);
    end = Field_RectsEnd(map);
    for (; r < end; r++) {
        t = r->tiles;
        for (y = r->y0; y < r->y1; y++) {
            for (x = r->x0; x < r->x1; x++, t++) {
                if (t->raw == -1) {
                    continue;
                }
                t->lo.flag5 = 0;
                int type = t->lo.type;
                if (type == 1 && t->crop.stage != 0) {
                    int arg;
                    if (t->crop.kind == 0x14) {
                        const CropDef *def = (const CropDef *)(s_CropTypes + 0x14 * sizeof(CropDef));
                        t->crop.stage = def->last;
                        t->crop.stageDays = Crop_AdjustStageDays(def->stageDays[def->last], map, t);
                        arg = 0x403;
                    } else {
                        t->raw &= 0x48;
                        arg = 0x6500;
                    }
                    Map_DrawFieldTile(g_FieldMaps[0], x, y, arg);
                } else if (type == 2) {
                    if (t->b.corner == 0 && t->b.size > 3) {
                        t->b.size = 3;
                        t->b.unk18 = 1;
                        Map_DrawFieldTile(g_FieldMaps[0], x, y, 0x550d);
                    }
                }
            }
        }
    }
}

// 0x020b519c
MapTile *Field_GetTile(int map, int x, int y) {
    MapRect *r = Field_FindRect(map, x, y);
    if (r != NULL) {
        x -= r->x0;
        y -= r->y0;
        MapTile *t = r->tiles + y * (r->x1 - r->x0) + x;
        if (t->raw == -1) {
            t = NULL;
        }
        return t;
    }
    return NULL;
}

// 0x020b51f8
MapTile *Field_GetTileSafe(int map, int x, int y) {
    if (map >= 10) {
        return NULL;
    }
    return Field_GetTile(map, x, y);
}

// 0x020b5210
MapRect *Field_FindRect(int map, u32 x, u32 y) {
    MapRect *r = (MapRect *)((u8 *)g_FieldRectOffsets + g_FieldRectOffsets[map]);
    MapRect *end = (MapRect *)((u8 *)g_FieldRectOffsets + g_FieldRectOffsets[map + 1]);
    for (; r < end; r++) {
        if (r->x0 <= x && x < r->x1 && r->y0 <= y && y < r->y1) {
            return r;
        }
    }
    return NULL;
}

// 0x020b5284
int Field_GetMapIndex(int mapId) {
    for (int i = 0; i < 10; i++) {
        if (g_FieldMapIds[i] == mapId) {
            return i;
        }
    }
    return 0xb;
}

// 0x020b52b8
MapTile *Field_GetOriginTile(MapTile *t, int map, int *x, int *y) {
    if (t->lo.type == 2) {
        if (t->b.corner == 0) {
            return t;
        }
        if (t->b.corner & 1) {
            (*x)--;
        }
        if (t->b.corner >= 2) {
            (*y)--;
        }
    } else if (t->lo.type == 3) {
        if (t->a.corner == 0) {
            return t;
        }
        if (t->a.corner & 1) {
            (*x)--;
        }
        if (t->a.corner >= 2) {
            (*y)--;
        }
    } else if (t->lo.type == 3) {
        if (t->h.hi == 0) {
            return t;
        }
        if (t->h.hi & 1) {
            (*x)--;
        }
        if (t->h.hi >= 2) {
            (*y)--;
        }
    } else {
        return t;
    }
    return Field_GetTile(map, *x, *y);
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
#pragma explicit_zero_data on
extern const char s_EmptyItem[] = "\xff\xff\xff";
// by season: litter added per day, and the drop set scattered when the season starts
extern const U8Table<4> s_FieldNewLitterPerDay = { {
     5,  7, 10, 12,
} };
extern const U8Table<4> s_FieldNewLitterAtSeason = { {
    1, 2, 3, 4,
} };
extern const S16Pair s_TreeShadeOffsets[] = {
    { -1, 0 },
    {  1, 0 },
    { -1, 1 },
    {  1, 1 },
};
extern const S8Pair s_GrazeOffsets[] = {
    {  0,  0 },
    {  1,  0 },
    {  0,  1 },
    { -1,  0 },
    { -1, -1 },
    {  1,  1 },
    { -1,  1 },
    { -1, -1 },
    {  1, -1 },
};
// { patch, stageDays[5], last, witheredPatch, season, unkB } by crop kind; kind 0x14 is grass
extern const CropDef s_CropTypes[] = {
    { 0x3600, { 2, 2, 255, 0, 0 }, 255, 0x3600, 0, 0 },
    { 0x3602, { 3, 4, 255, 0, 0 }, 255, 0x3601, 0, 0 },
    { 0x3604, { 4, 3, 2, 255, 0 },   1, 0x3602, 0, 0 },
    { 0x3607, { 3, 3, 2, 255, 0 },   2, 0x3603, 0, 0 },
    { 0x360A, { 4, 5, 5, 255, 0 }, 255, 0x3604, 0, 0 },
    { 0x3607, { 2, 2, 2, 3, 255 },   3, 0x3600, 1, 0 },
    { 0x360B, { 3, 4, 4, 3, 255 },   3, 0x3601, 1, 0 },
    { 0x3616, { 3, 4, 255, 0, 0 }, 255, 0x3604, 1, 0 },
    { 0x360F, { 4, 5, 5, 255, 0 }, 255, 0x3602, 1, 0 },
    { 0x3612, { 5, 5, 5, 5, 255 },   3, 0x3603, 1, 0 },
    { 0x3606, { 3, 3, 3, 255, 0 },   2, 0x0000, 2, 0 },
    { 0x360F, { 3, 4, 255, 0, 0 }, 255, 0x0000, 2, 0 },
    { 0x3609, { 3, 2, 255, 0, 0 },   1, 0x0000, 2, 0 },
    { 0x3611, { 2, 3, 255, 0, 0 }, 255, 0x0000, 2, 0 },
    { 0x360B, { 2, 1, 2, 2, 255 },   3, 0x0000, 2, 0 },
    { 0x360D, { 2, 2, 2, 255, 0 }, 255, 0x3605, 0, 0 },
    { 0x3610, { 3, 3, 3, 3, 255 }, 255, 0x3606, 0, 0 },
    { 0x3618, { 2, 2, 2, 255, 0 }, 255, 0x3605, 1, 0 },
    { 0x3613, { 3, 3, 2, 2, 255 }, 255, 0x0000, 2, 0 },
    { 0x3613, { 3, 3, 2, 2, 255 }, 255, 0x0000, 2, 0 },
    { 0x0403, { 3, 3, 4, 4, 255 },   1, 0x0000, 4, 0 },
};
// { patch, stageDays[4], seasonSize4, seasonSize5, fruitDays, unk9 } by fruit tree kind
extern const BigObjDef s_FruitTreeTypes[] = {
    { 0x5516, { 8, 10, 39, 3 }, 0, 1, 2, 1 },
    { 0x550E, { 9, 6, 24, 3 },  0, 1, 3, 1 },
    { 0x5511, { 3, 21, 18, 3 }, 0, 1, 3, 2 },
    { 0x5519, { 9, 12, 30, 3 }, 1, 2, 2, 1 },
    { 0x551C, { 3, 21, 33, 3 }, 1, 2, 3, 2 },
};
// by placed object kind (game/map_tile.h)
extern const DropDef g_DropDefs[] = {
    { 0xB521, 393,  7, 0, 0, 1 },
    { 0xB500, 395, 15, 0, 1, 2 },
    { 0xB502, 394, 15, 0, 1, 4 },
    { 0xB508,  -1, 15, 1, 6, 4 },
    { 0xB506,  -1, 15, 1, 3, 2 },
    { 0xB507,  -1, 15, 2, 6, 2 },
    { 0xB615, 242,  1, 0, 0, 1 },
    { 0xB61C, 244,  2, 0, 0, 1 },
    { 0xB61D, 245,  4, 0, 0, 1 },
    { 0xB61C, 246,  4, 0, 0, 1 },
    { 0xB616, 243,  1, 0, 0, 1 },
    { 0xB61D, 263,  2, 0, 0, 1 },
    { 0xB621, 264,  2, 0, 0, 1 },
    { 0xB61E, 267,  6, 0, 0, 1 },
    { 0xB617, 261,  1, 0, 0, 1 },
    { 0xB619, 262,  5, 0, 0, 1 },
    { 0xB61F, 266,  2, 0, 0, 1 },
    { 0xB620, 265,  2, 0, 0, 1 },
    { 0xB50E, 268,  8, 0, 0, 1 },
    { 0xB61B, 258,  4, 0, 0, 1 },
    { 0xB61A, 255,  4, 0, 0, 1 },
    { 0xB614, 271,  1, 0, 0, 1 },
    { 0xB61B, 272,  2, 0, 0, 1 },
    { 0xB504,  -1, 15, 0, 1, 6 },
    { 0xB501, 397, 15, 0, 1, 6 },
    { 0xB505, 398, 15, 0, 1, 2 },
    { 0xB503, 399, 15, 3, 6, 2 },
};
// not referenced by any code
extern const u32 data_02154338[] = {
    0x00000011, 0x00000017, 0x00000007,
};
// by seed item - 0xC7: crop kind (items 0xC7..0xDA), then fruit tree kind (from 0xDB)
extern const U8Table<28> s_SeedKinds = { {
     0,  1,  2,  3,  4,  5,  6,  7,  8,  9, 10, 11, 12, 13, 14, 15,
    16, 17, 19, 20,  0,  1,  2,  3,  4,  0,  0,  0,
} };
u32 g_FieldMaps[2];
u32 g_RipeGrassPerBlock[14];
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
