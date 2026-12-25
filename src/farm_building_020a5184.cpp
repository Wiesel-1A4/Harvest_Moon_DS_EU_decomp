#include "game/GameData.h"
#include "game/GameClock.h"

/*
 * Farm buildings (ids 3..15, records GameData::unk61EC[id - 3]): placing, finishing and removing
 * them on the field, collision tests, and the map objects/doors that belong to them.
 */

/* Footprint of a building in tiles (s_BuildingSize, indexed by building id). */
struct BuildingSize {
    u8 w;
    u8 h;
};

extern "C" GameData *g_GameData;

/* Handle to a building record by building id. */
struct BuildingRef {
    u32 id;

    BuildingRef(u32 id) : id(id) {}
    Unk61ECRec *Rec() { return &g_GameData->unk61EC[id - 3]; }
};

/* Unused game clock accessor (Clock): only its vptr store remains. */
struct ClockVar {
    void *vtable;

    ClockVar() : vtable(vtbl_ClockVar) {}
    ~ClockVar() {}
};

static inline void ClearBuilding(int id) {
    Unk61ECRec *r = &g_GameData->unk61EC[id - 3];
    r->flag = 0;
    r->unk0_3 = 1;
    r->unk2s = -1;
}

extern "C" {

extern const BuildingSize s_BuildingSize[];
extern const u8 s_StormDamageChance[];  // damage chance per weather (+ variant * 5)
extern GameData *g_GameData;
void _ZN6BitRefC1EP8BitArrayj(BitRef *ref, IBitArray *array, u32 index);
void Building_Destroy(int id);
void Building_ClearSite(int id);
void Building_SetOwnedBit(int index, bool value);
u32 Building_GetHouseLevel(void);
void Building_SetStock(int idx, int v);
void Field_ResetMapTiles(int obj);
void Field_FillAreaWithObjects(int x, int y, int w, int h, int variant);
void Field_ClearArea(int x, int y, int w, int h);
void Field_RestoreArea(int x, int y, int w, int h);
int Weather_GetToday(void);  // weather today
int Rand_Next32(void);  // random
void Warp_Copy(int a, int b, int c, int d);
void Warp_MoveTo(int a, int b, int x, int y);
void Warp_Link(int a, int b, int c, int d);
void Warp_PlaceFarmDoor(int obj, int x, int y);
void Warp_LinkCopied(int a, int b, int c, int d, int e, int f);
void MapArea_MoveBuildingAreaA(int id, int x0, int y0, int x1, int y1);
void MapArea_MoveBuildingAreaB(int id, int x0, int y0, int x1, int y1);
void Maker_ClearAll(void);

// 0x020a5184
void Building_Place(int x, int y, int id, int variant) {
    Unk61ECRec *rec = &g_GameData->unk61EC[id - 3];
    rec->unk0_4 = 1;
    rec->paletteVariant = (u16)variant;
    rec->pos.x = x;
    u8 w = s_BuildingSize[id].w;
    u8 h = s_BuildingSize[id].h;
    rec->pos.y = y;
    int px = x << 4;
    int py = y << 4;
    switch (id) {
    case 3:
        Field_ClearArea(x, y, w, h);
        MapArea_MoveBuildingAreaB(id, px + 8, py + 0x40, px + 0x18, py + 0x50);
        break;
    case 4:
    case 5:
    case 6:
        Field_ClearArea(x, y, w, h);
        MapArea_MoveBuildingAreaB(id, px + 8, py + 0x40, px + 0x18, py + 0x50);
        break;
    case 7:
        Field_ClearArea(x, y, w, h);
        MapArea_MoveBuildingAreaB(id, px + 8, py + 0x40, px + 0x18, py + 0x50);
        break;
    case 8:
        Field_ClearArea(x, y, w, h);
        MapArea_MoveBuildingAreaB(id, px + 8, py + 0x40, px + 0x18, py + 0x50);
        break;
    case 12:
    case 13:
    case 14:
        rec->unk2s = -1;
        break;
    case 15:
        Field_ClearArea(x, y, w, h);
        break;
    }
}

// 0x020a5300
void Building_Finish(int id) {
    Unk61ECRec *rec = &g_GameData->unk61EC[id - 3];
    rec->flag = 1;
    rec->unk0_4 = 0;
    int px = rec->pos.x << 4;
    int py = rec->pos.y << 4;
    switch (id) {
    case 4:
    case 5:
    case 6:
        MapArea_MoveBuildingAreaA(id, px + 0x18, py + 0x30, px + 0x28, py + 0x40);
        break;
    case 7:
        Warp_PlaceFarmDoor(0x35, rec->pos.x, rec->pos.y);
        break;
    case 8:
        Warp_PlaceFarmDoor(0x36, rec->pos.x, rec->pos.y);
        break;
    case 9:
        Warp_MoveTo(5, 1, 0x14, 0xb);
        break;
    case 12:
        Warp_LinkCopied(0x30, 0x4c, 1, 0x31, 0x4e, 0);
        break;
    case 13:
        Warp_LinkCopied(0x30, 0x4c, 1, 0x31, 0x4d, 0);
        Warp_LinkCopied(0x31, 0x4d, 1, 0x32, 0x4e, 0);
        break;
    case 14:
        Warp_LinkCopied(0x30, 0x4c, 1, 0x31, 0x4d, 0);
        Warp_LinkCopied(0x31, 0x4d, 1, 0x32, 0x4d, 0);
        Warp_LinkCopied(0x32, 0x4d, 1, 0x33, 0x4e, 0);
        break;
    case 15:
        MapArea_MoveBuildingAreaA(id, px, py, px + 0x30, py + 0x40);
        break;
    }
}

// 0x020a5508
void Building_Destroy(int id) {
    Unk61ECRec *rec = &g_GameData->unk61EC[id - 3];
    rec->flag = 0;
    rec->unk0_4 = 1;
    switch (id) {
    case 3:
        Building_SetStock(3, 0);
        break;
    case 4:
        Building_SetStock(0, 0);
        MapArea_MoveBuildingAreaA(id, 0, 0, 0, 0);
        break;
    case 5:
        Building_SetStock(1, 0);
        MapArea_MoveBuildingAreaA(id, 0, 0, 0, 0);
        break;
    case 6:
        Building_SetStock(2, 0);
        MapArea_MoveBuildingAreaA(id, 0, 0, 0, 0);
        break;
    case 7:
        Maker_ClearAll();
        Warp_MoveTo(1, 4, 0, 0);
        break;
    case 8:
        for (int i = 0x11; i < 0x17; i++) {
            Building_SetOwnedBit(i, 0);
        }
        Warp_MoveTo(1, 5, 0, 0);
        break;
    case 9:
        Warp_MoveTo(5, 1, 0, 0);
        break;
    case 12:
    case 13:
    case 14:
        Field_ResetMapTiles(0x31);
        Field_ResetMapTiles(0x32);
        Field_ResetMapTiles(0x33);
        ClearBuilding(12);
        ClearBuilding(13);
        ClearBuilding(14);
        Warp_MoveTo(0x30, 1, 0, 0);
        break;
    case 15:
        MapArea_MoveBuildingAreaA(id, 0, 0, 0, 0);
        break;
    }
}

// 0x020a574c
void Building_ClearSite(int id) {
    Unk61ECRec *rec = &g_GameData->unk61EC[id - 3];
    rec->unk0_3 = 1;
    rec->unk0_4 = 0;
    int x = rec->pos.x;
    int y = rec->pos.y;
    int w = s_BuildingSize[id].w;
    int h = s_BuildingSize[id].h;
    switch (id) {
    case 3:
        Field_RestoreArea(x, y, w, h);
        MapArea_MoveBuildingAreaB(id, 0, 0, 0, 0);
        break;
    case 4:
        Field_RestoreArea(x, y, w, h);
        MapArea_MoveBuildingAreaB(id, 0, 0, 0, 0);
        break;
    case 5:
        Field_RestoreArea(x, y, w, h);
        MapArea_MoveBuildingAreaB(id, 0, 0, 0, 0);
        break;
    case 6:
        Field_RestoreArea(x, y, w, h);
        MapArea_MoveBuildingAreaB(id, 0, 0, 0, 0);
        break;
    case 7:
        Field_RestoreArea(x, y, w, h);
        MapArea_MoveBuildingAreaB(id, 0, 0, 0, 0);
        break;
    case 8:
        Field_RestoreArea(x, y, w, h);
        MapArea_MoveBuildingAreaB(id, 0, 0, 0, 0);
        break;
    case 15:
        Field_RestoreArea(x, y, w, h);
        break;
    }
}

// 0x020a58d8
int Building_FindAt(int x, int y) {
    for (int id = 3; id < 16; id++) {

        Unk61ECRec *rec = &g_GameData->unk61EC[id - 3];
        if (rec->flag) {
            u32 dx = x - rec->pos.x;
            u32 dy = y - rec->pos.y;
            if (dx < s_BuildingSize[id].w && dy < s_BuildingSize[id].h) {
                return id;
            }
        }

    }
    return 0xFF;
}

// 0x020a595c
BOOL Building_Overlaps(int x, int y, int w, int h) {
    int x2 = x + w;
    int y2 = y + h;
    for (int id = 3; id < 16; id++) {
        Unk61ECRec *rec = &g_GameData->unk61EC[id - 3];
        if (rec->flag && s_BuildingSize[id].w != 0) {
            int bw = s_BuildingSize[id].w;
            int bh = s_BuildingSize[id].h;
            if (x2 > rec->pos.x && y2 > rec->pos.y && rec->pos.x + bw > x && rec->pos.y + bh > y) {
                return TRUE;
            }
        }
    }
    return FALSE;
}

// 0x020a59f4
void Building_DailyDamage(void) {
    Unk61ECRec *rec;
    const u8 *chance;
    int id;
    int weather = Weather_GetToday();
    ClockVar clock;
    GameData *gd = g_GameData;
    chance = s_StormDamageChance + weather;
    for (id = 3; id < 16; id++) {
        rec = &gd->unk61EC[id - 3];
        if (!rec->flag || id == 15) {
            continue;
        }
        switch (id) {
        case 12:
        case 13:
        case 14:
            if (((s8 *)gd->unk783C)[1] != -1 || ((s8 *)gd->unk783C)[0] != -1) {
                continue;
            }
            break;
        }
        if (id == 9 && gd->entityPos[0].map == 0x38) {
            continue;
        }
        if ((Rand_Next32() & 0xff) < chance[rec->paletteVariant * 5]) {
            Building_Destroy(id);
            Building_ClearSite(id);
            Field_FillAreaWithObjects(rec->pos.x, rec->pos.y, s_BuildingSize[id].w, s_BuildingSize[id].h, rec->paletteVariant);
        }
    }
}

// 0x020a5b08
void Building_RestoreMapLinks(void) {
    Warp_Copy(0x30, 0, Building_GetHouseLevel() + 0x4a, 0);
    Warp_Link(1, 2, 0x30, 0);
    for (int id = 3; id < 16; id++) {
        Unk61ECRec *rec = &g_GameData->unk61EC[id - 3];
        int px = rec->pos.x << 4;
        int py = rec->pos.y << 4;
        if (rec->unk0_4 || rec->flag) {
            switch (id) {
            case 3:
                MapArea_MoveBuildingAreaB(id, px + 8, py + 0x40, px + 0x18, py + 0x50);
                break;
            case 4:
            case 5:
            case 6:
                MapArea_MoveBuildingAreaB(id, px + 8, py + 0x40, px + 0x18, py + 0x50);
                break;
            case 7:
                MapArea_MoveBuildingAreaB(id, px + 8, py + 0x40, px + 0x18, py + 0x50);
                break;
            case 8:
                MapArea_MoveBuildingAreaB(id, px + 8, py + 0x40, px + 0x18, py + 0x50);
                break;
            }
        } else {
            switch (id) {
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
                MapArea_MoveBuildingAreaB(id, 0, 0, 0, 0);
                break;
            }
            switch (id) {
            case 4:
            case 5:
            case 6:
                MapArea_MoveBuildingAreaA(id, 0, 0, 0, 0);
                break;
            case 7:
                Warp_MoveTo(1, 4, 0, 0);
                break;
            case 8:
                Warp_MoveTo(1, 5, 0, 0);
                break;
            case 9:
                Warp_MoveTo(5, 1, 0, 0);
                break;
            case 12:
                Warp_MoveTo(0x30, 1, 0, 0);
                break;
            case 15:
                MapArea_MoveBuildingAreaA(id, 0, 0, 0, 0);
                break;
            }
        }
        if (rec->flag) {
            switch (id) {
            case 4:
            case 5:
            case 6:
                MapArea_MoveBuildingAreaA(id, px + 0x18, py + 0x30, px + 0x28, py + 0x40);
                break;
            case 7:
                Warp_PlaceFarmDoor(0x35, rec->pos.x, rec->pos.y);
                break;
            case 8:
                Warp_PlaceFarmDoor(0x36, rec->pos.x, rec->pos.y);
                break;
            case 9:
                Warp_MoveTo(5, 1, 0x14, 0xb);
                break;
            case 12:
                Warp_LinkCopied(0x30, 0x4c, 1, 0x31, 0x4e, 0);
                break;
            case 13:
                Warp_LinkCopied(0x30, 0x4c, 1, 0x31, 0x4d, 0);
                Warp_LinkCopied(0x31, 0x4d, 1, 0x32, 0x4e, 0);
                break;
            case 14:
                Warp_LinkCopied(0x30, 0x4c, 1, 0x31, 0x4d, 0);
                Warp_LinkCopied(0x31, 0x4d, 1, 0x32, 0x4d, 0);
                Warp_LinkCopied(0x32, 0x4d, 1, 0x33, 0x4e, 0);
                break;
            case 15:
                MapArea_MoveBuildingAreaA(id, px, py, px + 0x30, py + 0x40);
                break;
            }
        }
    }
}

// 0x020a5f3c
void Building_SetOwnedBit(int index, bool value) {
    BitRef ref;
    _ZN6BitRefC1EP8BitArrayj(&ref, &g_GameData->sub7808.bits, index);
    ref = value;
    ref.Destroy();
}

// 0x020a5fc0
bool Building_GetOwnedBit(int index) {
    BitRef ref;
    _ZN6BitRefC1EP8BitArrayj(&ref, &g_GameData->sub7808.bits, index);
    bool value = ref;
    ref.Destroy();
    return value;
}

// 0x020a6044
u32 Building_GetHouseLevel(void) {
    return g_GameData->sub7808.unk0;
}

// 0x020a605c
void Building_SetPendingHouseLevel(u32 v) {
    g_GameData->sub7808.unk4 = v;
}

// 0x020a6074
void Building_ApplyHouseLevel(void) {
    Unk7808 *s = &g_GameData->sub7808;
    g_GameData->sub7808.unk0 = s->unk4;
    s->unk4 = 0;
}

// 0x020a60a0
int Building_Count12To14(void) {
    int n = 0;
    if (g_GameData->unk61EC[9].flag) {
        n++;
    }
    if (g_GameData->unk61EC[10].flag) {
        n++;
    }
    if (g_GameData->unk61EC[11].flag) {
        n++;
    }
    return n;
}

// 0x020a60f0
s16 Building_GetUnk2(int idx) {
    BuildingRef ref(idx + 11);
    Unk61ECRec *rec = ref.Rec();
    if (rec->flag) {
        return rec->unk2;
    }
    return -1;
}

// 0x020a612c
void Building_SetUnk2(int idx, u16 v) {
    BuildingRef ref(idx + 11);
    ref.Rec()->unk2 = v;
}

// 0x020a6150
void Building_SetStock(int idx, int v) {
    if (v < 0) {
        v = 0;
    } else if (v > 999) {
        v = 999;
    }
    ((s16 *)g_GameData->stock)[idx] = v;
}

// 0x020a6188
s16 Building_GetStock(int idx) {
    return ((s16 *)g_GameData->stock)[idx];
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
struct DpBytes1 { u8 b[1]; };  /* byte table outside a char-array section */
struct DpBytes31 { u8 b[31]; };  /* byte table outside a char-array section */
extern "C" {
#pragma explicit_zero_data on
extern const DpBytes1 s_BuildingSize = {{
    0x00,
}};
extern const DpBytes31 s_Field_CheckBuildArea_0 = {{
    0x00, 0x06, 0x06, 0x05, 0x06, 0x04, 0x05, 0x04, 0x05, 0x04, 0x05, 0x04, 0x05, 0x04, 0x05, 0x04,
    0x05, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x04,
}};
extern const u32 s_StormDamageChance[] = {
    0x64191401, 0x01000080, 0x00001914, 0x00010100, 0x00000000, 0x00000000, 0x00000004, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000003, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000002, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000004, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000003, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000002, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000006, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000005, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000,
};
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
