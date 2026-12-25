// Farm buildings (GameData+0x6170, entity/map ids 0x41..0x47: barns and chicken coops) and
// the material counters at GameData+0x18D4.

#include "game/GameData.h"
#include "game/GameClock.h"
#include "game/map.h"
#include "game/AnimalRef.h"

/* Polymorphic stand-in base: the empty destructor keeps `this` in a register (docs/MATCHING.md). */
struct VtBase {
    void *vtable;  /* 0x0 */
    ~VtBase() {}
};

/* Today's date as a local Date (vtable vtbl_Date) copied from the game clock. */
struct TodayDate : VtBase {
    u32 time;      /* 0x4 */

    TodayDate(GameClockObj &clock) {
        vtable = vtbl_Date;
        time = clock->GetTime();
    }
    TimeBase *operator->() { return (TimeBase *)this; }
};

extern "C" {

extern const u8 s_StormDamageChance[];  /* storm damage chance per weather (+ state * 5) */
extern const int s_StockAdd_Min;  /* 0 */
extern const int s_StockAdd_Max;  /* 999 */
extern const int s_StockSub_Min;  /* 0 */
extern const int s_StockSub_Max;  /* 999 */
extern GameData *g_GameData;
extern s16 g_NextTroughBuilding;  /* next building for Barn_FindEmptyTrough (- 0x41) */
BOOL InRange_Int(const int &v, const int &lo, const int &hi);
void Building_SetStock(int i, int v);
s16 Building_GetStock(int i);
BOOL Building_SubStock(int i, int n);
void Barn_Clear(int id);
void Barn_Remove(int id);
void Barn_Demolish(int id);
void Barn_AdvanceIncubation(int id);
int Building_CountAnimalsOnMap(int id, BOOL barn);
int Building_Count(int kind);
void Field_FillAreaWithObjects(int x, int y, int w, int h, int variant);
void Field_ClearArea(int x, int y, int w, int h);
void Field_RestoreArea(int x, int y, int w, int h);
void GameFlag_Set(int flag);
int Weather_GetToday(void);
int Rand_UpTo(int n);
void FarmAnimal_ListFeedOneOnMap(void *arg, int id);
void FarmAnimal_ListFeedOneOnMapExcept(void *arg, int id, int animal);
void Warp_MoveTo(int a, int b, int c, int d);
void Warp_PlaceFarmBuildingDoor(int id);
void MapArea_SetFarmArea(u8 a, int b, int c, int d, int e);
void MapArea_SetFarmArea2(u8 a, int b, int c, int d, int e);
void Map_SetAttrRect(Map *self, int x, int y, int w, int h, int add, int mask);
void Map_PutPatch(Map *self, int x, int y, int patch);

/* The farm building records (GameData+0x6170), index = id - 0x41. */
static inline FarmBuildingRec *Buildings() {
    return (FarmBuildingRec *)g_GameData->farmBuildings;
}

/* Byte 0 of a building record (bits set with |=). */
#define BFLAGS(b) (*(u8 *)(b))

// 0x020a61a4
/* Adds n to counter i if the result stays in 0..999. */
BOOL Building_AddStock(int i, int n) {
    u16 *arr = g_GameData->stock;
    int v = *(u16 *)((u8 *)arr + i * 2);
    v += n;
    if (!InRange_Int(v, s_StockAdd_Min, s_StockAdd_Max)) {
        return FALSE;
    }
    *(u16 *)((u8 *)arr + i * 2) = v;
    return TRUE;
}

// 0x020a61fc
/* Subtracts |n| from counter i if the result stays in 0..999. */
BOOL Building_SubStock(int i, int n) {
    u16 *p = &g_GameData->stock[i];
    int v;
    if (n < 0) {
        v = *p + n;
    } else {
        v = *p - n;
    }
    if (!InRange_Int(v, s_StockSub_Min, s_StockSub_Max)) {
        return FALSE;
    }
    *p = v;
    return TRUE;
}

// 0x020a6264
int Barn_MapIdToIndex(int x) {
    switch (x) {
    case 3:
        return 3;
    case 4:
        return 0;
    case 5:
        return 1;
    case 6:
        return 2;
    case 17:
        return 7;
    case 18:
        return 6;
    case 19:
        return 5;
    case 2:
        return 4;
    case 1:
        return 3;
    default:
        return -1;
    }
}

// 0x020a6310
/* Clears all farm building records. */
void Barn_ClearAll(void) {
    g_NextTroughBuilding = 0;
    Barn_Clear(0x41);
    Barn_Clear(0x42);
    Barn_Clear(0x43);
    Barn_Clear(0x44);
    Barn_Clear(0x45);
    Barn_Clear(0x46);
    Barn_Clear(0x47);
}

// 0x020a6360
/* Clears the record of farm building id (0x41..0x47). */
void Barn_Clear(int id) {
    FarmBuildingRec *b = &Buildings()[id - 0x41];
    b->busy = 0;
    b->troughFilled = 0;
    b->unk0_2 = 0;
    b->unk0_3 = 0;
    b->unk0_4 = 0;
    b->unk0_5 = 0;
    b->state = 0;
    b->type = 0xff;
    b->x = 0;
    b->y = 0;
    b->flag0 = 0;
    b->flag1 = 0;
    b->days = 0;
    b->animal = -1;
    b->variant = 0;
    b->unk4_11 = 0;
}

// 0x020a6424
/* Draws the state patches of the farm building whose interior `map` shows. */
void Barn_DrawInterior(Map *map) {
    int id = *(volatile int *)&map->id;
    FarmBuildingRec *b = &Buildings()[id - 0x41];
    BOOL flag = g_GameData->unk61EC[0].flag ? TRUE : FALSE;
    if (b->type == 1) {
        if (b->troughFilled) {
            Map_PutPatch(map, 0x13, 9, 0x1000);
        }
        if (b->unk0_2) {
            Map_PutPatch(map, 0x23, 9, 0x1000);
        }
        if (b->unk0_3) {
            Map_PutPatch(map, 0x13, 0x13, 0x1000);
        }
        if (b->unk0_4) {
            Map_PutPatch(map, 0x23, 0x13, 0x1000);
        }
        if (b->unk0_5) {
            Map_PutPatch(map, 3, 8, 0x1000);
        }
        if (flag) {
            Map_PutPatch(map, 0x1a, 3, 0x1001);
            Map_SetAttrRect(map, 0x1a, 5, 3, 2, 0x40, 0xf0);
            Map_PutPatch(map, 0x1e, 4, 0x1002);
            Map_SetAttrRect(map, 0x1e, 5, 3, 2, 0x40, 0xf0);
        }
    } else if (b->type == 2) {
        if (b->troughFilled) {
            Map_PutPatch(map, 4, 9, 0x1000);
        }
        if (b->unk0_2) {
            Map_PutPatch(map, 8, 9, 0x1000);
        }
        if (b->unk0_3) {
            Map_PutPatch(map, 0x18, 9, 0x1000);
        }
        if (b->unk0_4) {
            Map_PutPatch(map, 0x1c, 9, 0x1000);
        }
        if (b->busy) {
            Map_PutPatch(map, 1, 0x10, (!b->unk4_11 ? 0x1004 : 0x1001) + b->unk4_12);
        }
    }
}

// 0x020a66b0
/*
 * Daily update of the farm buildings: the troughs are emptied (the animals eat), coop eggs
 * advance, and storms may destroy a building (chance per weather and building state).
 */
void Barn_DailyUpdate(void *arg) {
    int weather;
    int r;
    int x, y;
    FarmBuildingRec *b;
    int id;
    g_NextTroughBuilding = 0;
    GameClockObj clock;
    TodayDate today(clock);
    weather = Weather_GetToday();
    const u8 *chance = s_StormDamageChance + weather;
    for (id = 0x41; id < 0x48; id++) {
        b = &Buildings()[id - 0x41];
        if (b->type == 0xff) {
            continue;
        }
        if (b->animal != -1) {
            if (b->unk0_5 == 1) {
                AnimalObj obj;
                AnimalRef_Init(&obj, b->animal);
                r = obj.Data()->vfunc44();
                AnimalRef_Destroy(&obj);
                if (r == 0) {
                    b->unk0_5 = 0;
                    AnimalObj obj2;
                    AnimalRef_Init(&obj2, b->animal);
                    obj2.Data()->vfunc74(1);
                    AnimalRef_Destroy(&obj2);
                }
            }
            if (b->troughFilled == 1) {
                b->troughFilled = 0;
                FarmAnimal_ListFeedOneOnMapExcept(arg, id, b->animal);
            }
            if (b->unk0_2 == 1) {
                b->unk0_2 = 0;
                FarmAnimal_ListFeedOneOnMapExcept(arg, id, b->animal);
            }
            if (b->unk0_3 == 1) {
                b->unk0_3 = 0;
                FarmAnimal_ListFeedOneOnMapExcept(arg, id, b->animal);
            }
            if (b->unk0_4 == 1) {
                b->unk0_4 = 0;
                FarmAnimal_ListFeedOneOnMapExcept(arg, id, b->animal);
            }
            if (b->unk0_5 == 1) {
                b->unk0_5 = 0;
                FarmAnimal_ListFeedOneOnMapExcept(arg, id, b->animal);
            }
        } else {
            if (b->troughFilled == 1) {
                b->troughFilled = 0;
                FarmAnimal_ListFeedOneOnMap(arg, id);
            }
            if (b->unk0_2 == 1) {
                b->unk0_2 = 0;
                FarmAnimal_ListFeedOneOnMap(arg, id);
            }
            if (b->unk0_3 == 1) {
                b->unk0_3 = 0;
                FarmAnimal_ListFeedOneOnMap(arg, id);
            }
            if (b->unk0_4 == 1) {
                b->unk0_4 = 0;
                FarmAnimal_ListFeedOneOnMap(arg, id);
            }
            if (b->unk0_5 == 1) {
                b->unk0_5 = 0;
                FarmAnimal_ListFeedOneOnMap(arg, id);
            }
        }
        if (weather != 3 && weather != 4 && today->GetFestivalToday() == -1) {
            Barn_AdvanceIncubation(id);
        }
        if (b->busy != 1 && (u8)Rand_UpTo(0x100) < chance[b->state * 5]) {
            if (b->type == 2) {
                if (!Building_SubStock(4, (s16)(Building_GetStock(4) / Building_Count(2)))) {
                    Building_SetStock(4, 0);
                }
            }
            x = b->x;
            y = b->y;
            Barn_Remove(id);
            Barn_Demolish(id);
            int w, h;
            if (b->type == 1) {
                w = 6;
                h = 6;
            } else {
                w = 5;
                h = 6;
            }
            Field_FillAreaWithObjects(x, y, w, h, b->state);
        }
    }
}

// 0x020a6a74
/* First free building slot (type 0xFF) in *out; FALSE (and -1) if there is none. */
BOOL Barn_FindFreeSlot(int *out) {
    for (int id = 0x41; id < 0x48; id++) {
        FarmBuildingRec *b = &Buildings()[(u32)(id - 0x41)];
        if (b->type == 0xff) {
            *out = id;
            return TRUE;
        }
    }
    *out = -1;
    return FALSE;
}

// 0x020a6ac4
/* Builds a barn (type 1) or chicken coop at farm tile (x, y). */
void Barn_Build(int id, int type, int state, int x, int y) {
    Barn_Clear(id);
    FarmBuildingRec *b = &Buildings()[id - 0x41];
    b->flag0 = 1;
    b->flag1 = type == 1 ? 0 : 1;
    b->state = (u8)state;
    b->x = x;
    b->y = y;
    u32 idx = id - 0x41;
    int px = x << 4;
    int py = y << 4;
    if (type == 1) {
        Field_ClearArea(x, y, 6, 6);
        MapArea_SetFarmArea((u8)idx, px + 8, py + 0x50, px + 0x18, py + 0x60);
    } else {
        Field_ClearArea(x, y, 5, 6);
        MapArea_SetFarmArea2((u8)idx, px + 8, py + 0x50, px + 0x18, py + 0x60);
    }
}

// 0x020a6bdc
/* Rebuilds the building on its lot (type from flag1: barn or coop). */
void Barn_Rebuild(int id) {
    FarmBuildingRec *b = &Buildings()[id - 0x41];
    b->flag0 = 0;
    b->type = !b->flag1 ? 1 : 2;
    Warp_PlaceFarmBuildingDoor(id);
}

// 0x020a6c28
/* Removes building id (animals inside leave its map); the lot remembers the kind. */
void Barn_Remove(int id) {
    for (int a = 0x37; a < 0x53; a++) {
        AnimalObj obj;
        AnimalRef_Init(&obj, a);
        obj.Data()->vfuncF8(id);
        AnimalRef_Destroy(&obj);
    }
    FarmBuildingRec *b = &Buildings()[id - 0x41];
    Warp_MoveTo(1, id - 0x3b, 0, 0);
    b->flag0 = 1;
    b->flag1 = b->type == 1 ? 0 : 1;
    b->type = 0xff;
}

// 0x020a6cf0
/* Demolishes building id: animals leave, the lot is freed (flag 0x790 barn / 0x791 coop). */
void Barn_Demolish(int id) {
    for (int a = 0x37; a < 0x53; a++) {
        AnimalObj obj;
        AnimalRef_Init(&obj, a);
        obj.Data()->vfuncF8(id);
        AnimalRef_Destroy(&obj);
    }
    u32 idx = id - 0x41;
    FarmBuildingRec *b = &Buildings()[idx];
    int x = b->x;
    int y = b->y;
    int w, h;
    if (!b->flag1) {
        GameFlag_Set(0x790);
        w = 6;
        h = 6;
        MapArea_SetFarmArea((u8)idx, 0, 0, 0, 0);
    } else {
        GameFlag_Set(0x791);
        w = 5;
        h = 6;
        MapArea_SetFarmArea2((u8)idx, 0, 0, 0, 0);
    }
    Field_RestoreArea(x, y, w, h);
    Barn_Clear(id);
}

// 0x020a6dec
/* Building covering farm tile (x, y), or -1. */
int Barn_FindAt(int x, int y) {
    for (int id = 0x41; id < 0x48; id++) {
        FarmBuildingRec *b = &Buildings()[id - 0x41];
        u32 dx = x - b->x;
        u32 dy = y - b->y;
        if (b->type == 2) {
            if (dx < 5 && dy < 6) {
                return id;
            }
        } else if (b->type == 1) {
            if (dx < 6 && dy < 6) {
                return id;
            }
        }
    }
    return -1;
}

// 0x020a6e6c
/* TRUE if the rectangle (x, y, w, h) overlaps a building. */
BOOL Barn_Overlaps(int x, int y, int w, int h) {
    int bw, bh;
    int x2 = x + w;
    int y2 = y + h;
    for (int id = 0x41; id < 0x48; id++) {
        FarmBuildingRec *b = &Buildings()[id - 0x41];
        if (b->type == 2) {
            bw = 5;
            bh = 6;
        } else if (b->type == 1) {
            bw = 6;
            bh = 6;
        } else {
            continue;
        }
        if (x2 > b->x && y2 > b->y && b->x + bw > x && b->y + bh > y) {
            return TRUE;
        }
    }
    return FALSE;
}

// 0x020a6f04
/* Puts animal into the first free barn. */
void Barn_AssignAnimal(int animal) {
    for (int id = 0x41; id < 0x48; id++) {
        FarmBuildingRec *b = &Buildings()[id - 0x41];
        if (b->type == 1 && b->busy != 1) {
            b->busy = 1;
            b->animal = animal;
            AnimalObj obj;
            AnimalRef_Init(&obj, animal);
            b->variant = (u16)obj.Data()->vfunc58();
            AnimalRef_Destroy(&obj);
            return;
        }
    }
}

// 0x020a6fb8
/* Starts incubating egg item (0x172..0x174 / 0x176..0x178) in coop id. */
void Barn_StartIncubation(int id, int item, int variant) {
    FarmBuildingRec *b = &Buildings()[id - 0x41];
    b->busy = 1;
    b->days = 0;
    b->variant = (u16)variant;
    if ((u32)(item - 0x172) <= 2) {
        if (item == 0x172) {
            b->unk4_12 = 0;
        }
        if (item == 0x173) {
            b->unk4_12 = 1;
        }
        if (item == 0x174) {
            b->unk4_12 = 2;
        }
        b->unk4_11 = 1;
    } else if ((u32)(item - 0x176) <= 2) {
        if (item == 0x176) {
            b->unk4_12 = 0;
        }
        if (item == 0x177) {
            b->unk4_12 = 1;
        }
        if (item == 0x178) {
            b->unk4_12 = 2;
        }
        b->unk4_11 = 0;
    }
}

// 0x020a70ec
/* Number of busy buildings (mode 0: any, 1: barns, 2: coops). */
s8 Barn_CountBusy(int mode) {
    s8 n = 0;
    for (int id = 0x41; id < 0x48; id++) {
        FarmBuildingRec *b = &Buildings()[id - 0x41];
        switch (mode) {
        case 0:
            if (b->type != 0xff && b->busy == 1) {
                n++;
            }
            break;
        case 1:
            if (b->type == 1 && b->busy == 1) {
                n++;
            }
            break;
        case 2:
            if (b->type == 2 && b->busy == 1) {
                n++;
            }
            break;
        }
    }
    return n;
}

// 0x020a71cc
BOOL Barn_IsBusy(int id, int mode) {
    FarmBuildingRec *b = &Buildings()[id - 0x41];
    switch (mode) {
    case 0:
        if (b->type != 0xff && b->busy == 1) {
            return TRUE;
        }
        break;
    case 1:
        if (b->type == 1 && b->busy == 1) {
            return TRUE;
        }
        break;
    case 2:
        if (b->type == 2 && b->busy == 1) {
            return TRUE;
        }
        break;
    }
    return FALSE;
}

// 0x020a7280
BOOL Barn_GetHatchKind(u8 *out) {
    for (int id = 0x41; id < 0x48; id++) {
        FarmBuildingRec *b = &Buildings()[id - 0x41];
        if (b->busy && b->type == 2 && b->days == 3) {
            *out = b->unk4_11 ? 3 : 4;
            return TRUE;
        }
    }
    return FALSE;
}

// 0x020a7300
BOOL Barn_HasEggToHatch(void) {
    for (int id = 0x41; id < 0x48; id++) {
        FarmBuildingRec *b = &Buildings()[id - 0x41];
        if (b->busy && b->type == 2 && b->days == 3) {
            return TRUE;
        }
    }
    return FALSE;
}

// 0x020a7368
void Barn_TakeEggToHatch(int *outId, u8 *outFlag) {
    for (int id = 0x41; id < 0x48; id++) {
        FarmBuildingRec *b = &Buildings()[id - 0x41];
        if (b->busy && b->type == 2 && b->days == 3) {
            b->busy = 0;
            b->days = 0;
            *outFlag = b->unk4_11;
            *outId = id;
            return;
        }
    }
}

// 0x020a73f8
/* Incubation counter of coop id, -1 if it is not a coop or has no egg. */
int Barn_GetIncubationDays(int id) {
    FarmBuildingRec *b = &Buildings()[id - 0x41];
    if (b->type != 2) {
        return -1;
    }
    return !b->busy ? -1 : b->days;
}

// 0x020a7444
void Barn_AdvanceIncubation(int id) {
    FarmBuildingRec *b = &Buildings()[id - 0x41];
    if (!b->busy) {
        return;
    }
    if (b->days < 4) {
        b->days = b->days + 1;
    }
}

// 0x020a74a4
/* Barn holding animal, or -1. */
int Barn_FindByAnimal(int animal) {
    for (int id = 0x41; id < 0x48; id++) {
        FarmBuildingRec *b = &Buildings()[id - 0x41];
        if (b->type == 1 && b->animal == animal) {
            return id;
        }
    }
    return -1;
}

// 0x020a74f0
void Barn_ReleaseAnimal(int animal, int *out) {
    for (int id = 0x41; id < 0x48; id++) {
        FarmBuildingRec *b = &Buildings()[id - 0x41];
        if (b->type == 1 && b->animal == animal) {
            b->animal = -1;
            b->variant = 0;
            b->unk4_11 = 0;
            b->busy = 0;
            b->days = 0;
            *out = id;
            return;
        }
    }
}

// 0x020a7578
/*
 * Feeding-trough slot of building id at position (x, y) (24.8) for item (0xF: fodder in a barn,
 * 0x1C: chicken feed in a coop): 0..4, or -1 if there is none or it is already filled.
 */
int Barn_GetTroughSlotAt(int id, int item, int x, int y) {
    if (id < 0x41 || id > 0x47) {
        return -1;
    }
    s16 px, py;
    FarmBuildingRec *b = &Buildings()[id - 0x41];
    px = x >> 8;
    py = y >> 8;
    if (b->type == 1) {
        if (item != 0xf) {
            return -1;
        }
        if (px >= 0x88 && px <= 0xb0 && py >= 0x30 && py <= 0x60) {
            return b->troughFilled == 1 ? (s8)-1 : (s8)0;
        }
        if (px >= 0x110 && px <= 0x138 && py >= 0x30 && py <= 0x60) {
            return b->unk0_2 == 1 ? -1 : 1;
        }
        if (px >= 0x88 && px <= 0xb0 && py >= 0x80 && py <= 0xb0) {
            return b->unk0_3 == 1 ? -1 : 2;
        }
        if (px >= 0x110 && px <= 0x138 && py >= 0x80 && py <= 0xb0) {
            return b->unk0_4 == 1 ? -1 : 3;
        }
        if (px >= 0x8 && px <= 0x3c && py >= 0x30 && py <= 0x60) {
            return b->unk0_5 == 1 ? -1 : 4;
        }
    } else if (b->type == 2) {
        if (item != 0x1c) {
            return -1;
        }
        if (px >= 0x10 && px <= 0x38 && py >= 0x38 && py <= 0x58) {
            return b->troughFilled == 1 ? (s8)-1 : (s8)0;
        }
        if (px >= 0x38 && px <= 0x60 && py >= 0x38 && py <= 0x58) {
            return b->unk0_2 == 1 ? -1 : 1;
        }
        if (px >= 0xb0 && px <= 0xd8 && py >= 0x38 && py <= 0x58) {
            return b->unk0_3 == 1 ? -1 : 2;
        }
        if (px >= 0xd8 && px <= 0x100 && py >= 0x38 && py <= 0x58) {
            return b->unk0_4 == 1 ? -1 : 3;
        }
    }
    return -1;
}

// 0x020a7828
void Barn_SetTroughFilled(int id, int n) {
    if (id < 0x41 || id > 0x47) {
        return;
    }
    FarmBuildingRec *b = &Buildings()[id - 0x41];
    if (b->type == 1) {
        if (n == 0) {
            *(u8 *)b |= 2;
        }
        if (n == 1) {
            *(u8 *)b |= 4;
        }
        if (n == 2) {
            *(u8 *)b |= 8;
        }
        if (n == 3) {
            *(u8 *)b |= 0x10;
        }
        if (n == 4) {
            *(u8 *)b |= 0x20;
        }
    } else if (b->type == 2) {
        if (n == 0) {
            *(u8 *)b |= 2;
        }
        if (n == 1) {
            *(u8 *)b |= 4;
        }
        if (n == 2) {
            *(u8 *)b |= 8;
        }
        if (n == 3) {
            *(u8 *)b |= 0x10;
        }
    }
}

// 0x020a7904
void Barn_GetInsidePos(int id, int *x, int *y) {
    if (id == 0x37) {
        *x = 0x8000;
        *y = 0xbe00;
        return;
    }
    switch (Buildings()[id - 0x41].type) {
    case 1:
        *x = 0xa000;
        *y = 0x13000;
        return;
    case 2:
        *x = 0x8800;
        *y = 0xee00;
        return;
    default:
        *x = 0;
        *y = 0;
        return;
    }
}

// 0x020a7988
void Barn_GetDoorPos(int id, int *x, int *y) {
    if (id == 0x37) {
        *x = 0x11800;
        *y = 0x21800;
        return;
    }
    FarmBuildingRec *b = &Buildings()[id - 0x41];
    switch (b->type) {
    case 1:
        *x = (b->x << 12) + 0x3000;
        *y = (b->y << 12) + 0x6000;
        return;
    case 2:
        *x = (b->x << 12) + 0x2800;
        *y = (b->y << 12) + 0x6000;
        return;
    default:
        *x = 0;
        *y = 0;
        return;
    }
}

// 0x020a7a30
/*
 * Finds an empty trough slot to fill: first in building id, then round-robin from the last
 * building used (g_NextTroughBuilding). Returns the building (position *x, *y, slot *slot) or -1.
 * The slot bits go into u8 locals: int locals give the same code with one spill store scheduled
 * one instruction later in the loop's barn block (idioms/scheduling.md [NM]).
 */
s16 Barn_FindEmptyTrough(s16 id, int *x, int *y, int *slot) {
    BOOL flag = g_GameData->unk61EC[0].flag ? TRUE : FALSE;
    if (id >= 0x41 && id < 0x48) {
        FarmBuildingRec *b = &Buildings()[id - 0x41];
        if (b->type == 1) {
            if (flag && Building_GetStock(3) != 0) {
                u8 f5, f1, f2, f3, f4;
                f1 = b->troughFilled;
                f2 = b->unk0_2;
                f3 = b->unk0_3;
                f4 = b->unk0_4;
                f5 = b->unk0_5;
                if (f1 + f2 + f3 + f4 + f5 < Building_CountAnimalsOnMap(id, 1)) {
                    if (!f5) {
                        *x = 0x1e00;
                        *y = 0x6000;
                        *slot = 5;
                        return id;
                    }
                    if (!f1) {
                        *x = 0xb800;
                        *y = 0x5000;
                        *slot = 1;
                        return id;
                    }
                    if (!f2) {
                        *x = 0x10800;
                        *y = 0x5000;
                        *slot = 2;
                        return id;
                    }
                    if (!f3) {
                        *x = 0xb800;
                        *y = 0xa000;
                        *slot = 3;
                        return id;
                    }
                    if (!f4) {
                        *x = 0x10800;
                        *y = 0xa000;
                        *slot = 4;
                        return id;
                    }
                }
            }
        } else if (b->type == 2) {
            if (Building_GetStock(4) != 0) {
                u8 f1, f2, f3, f4;
                f2 = b->unk0_2;
                f1 = b->troughFilled;
                f3 = b->unk0_3;
                f4 = b->unk0_4;
                if (f1 + f2 + f3 + f4 < Building_CountAnimalsOnMap(id, 0)) {
                    if (!f1) {
                        *x = 0x2800;
                        *y = 0x6000;
                        *slot = 6;
                        return id;
                    }
                    if (!f2) {
                        *x = 0x4c00;
                        *y = 0x6000;
                        *slot = 7;
                        return id;
                    }
                    if (!f3) {
                        *x = 0xc200;
                        *y = 0x6000;
                        *slot = 8;
                        return id;
                    }
                    if (!f4) {
                        *x = 0xe600;
                        *y = 0x6000;
                        *slot = 9;
                        return id;
                    }
                }
            }
        }
    }
    for (int i = g_NextTroughBuilding + 0x41; i < 0x48; i++) {
        FarmBuildingRec *b = &Buildings()[i - 0x41];
        if (b->type == 1) {
            if (flag && Building_GetStock(3) != 0) {
                u8 f5, f1, f2, f3, f4;
                f2 = b->unk0_2;
                f1 = b->troughFilled;
                f3 = b->unk0_3;
                f4 = b->unk0_4;
                f5 = b->unk0_5;
                if (f1 + f2 + f3 + f4 + f5 < Building_CountAnimalsOnMap(i, 1)) {
                    if (!f5) {
                        g_NextTroughBuilding = i - 0x40;
                        *x = 0x1e00;
                        *y = 0x6000;
                        *slot = 5;
                        return i;
                    }
                    if (!f1) {
                        g_NextTroughBuilding = i - 0x40;
                        *x = 0xb800;
                        *y = 0x5000;
                        *slot = 1;
                        return i;
                    }
                    if (!f2) {
                        g_NextTroughBuilding = i - 0x40;
                        *x = 0x10800;
                        *y = 0x5000;
                        *slot = 2;
                        return i;
                    }
                    if (!f3) {
                        g_NextTroughBuilding = i - 0x40;
                        *x = 0xb800;
                        *y = 0xa000;
                        *slot = 3;
                        return i;
                    }
                    if (!f4) {
                        g_NextTroughBuilding = i - 0x40;
                        *x = 0x10800;
                        *y = 0xa000;
                        *slot = 4;
                        return i;
                    }
                }
            }
        } else if (b->type == 2) {
            if (Building_GetStock(4) != 0) {
                u8 f1, f2, f3, f4;
                f2 = b->unk0_2;
                f1 = b->troughFilled;
                f3 = b->unk0_3;
                f4 = b->unk0_4;
                if (f1 + f2 + f3 + f4 < Building_CountAnimalsOnMap(i, 0)) {
                    if (!f1) {
                        g_NextTroughBuilding = i - 0x40;
                        *x = 0x2800;
                        *y = 0x6000;
                        *slot = 6;
                        return i;
                    }
                    if (!f2) {
                        g_NextTroughBuilding = i - 0x40;
                        *x = 0x4c00;
                        *y = 0x6000;
                        *slot = 7;
                        return i;
                    }
                    if (!f3) {
                        g_NextTroughBuilding = i - 0x40;
                        *x = 0xc200;
                        *y = 0x6000;
                        *slot = 8;
                        return i;
                    }
                    if (!f4) {
                        g_NextTroughBuilding = i - 0x40;
                        *x = 0xe600;
                        *y = 0x6000;
                        *slot = 9;
                        return i;
                    }
                }
            }
        }
    }
    g_NextTroughBuilding = 0;
    return -1;
}

// 0x020a80bc
/*
 * Fills trough slot (1..5 barn, 6..9 coop) of building id, using one fodder (counter 3) or
 * chicken feed (counter 4); *dir gets the facing for the animation. FALSE if not possible.
 */
BOOL Barn_FillTrough(int id, int slot, u8 *dir) {
    BOOL flag = g_GameData->unk61EC[0].flag ? TRUE : FALSE;
    FarmBuildingRec *b = &Buildings()[id - 0x41];
    if (b->type == 1) {
        switch (slot) {
        case 1:
            if (b->troughFilled == 1) {
                return FALSE;
            }
            break;
        case 2:
            if (b->unk0_2 == 1) {
                return FALSE;
            }
            break;
        case 3:
            if (b->unk0_3 == 1) {
                return FALSE;
            }
            break;
        case 4:
            if (b->unk0_4 == 1) {
                return FALSE;
            }
            break;
        case 5:
            if (b->unk0_5 == 1) {
                return FALSE;
            }
            break;
        }
        if (!flag) {
            return FALSE;
        }
        if (!Building_SubStock(3, 1)) {
            return FALSE;
        }
    } else if (b->type == 2) {
        switch (slot) {
        case 1:
            if (b->troughFilled == 1) {
                return FALSE;
            }
            break;
        case 2:
            if (b->unk0_2 == 1) {
                return FALSE;
            }
            break;
        case 3:
            if (b->unk0_3 == 1) {
                return FALSE;
            }
            break;
        case 4:
            if (b->unk0_4 == 1) {
                return FALSE;
            }
            break;
        }
        if (!Building_SubStock(4, 1)) {
            return FALSE;
        }
    }
    switch (slot) {
    case 1:
        *dir = 3;
        BFLAGS(b) |= 2;
        break;
    case 2:
        *dir = 1;
        BFLAGS(b) |= 4;
        break;
    case 3:
        *dir = 3;
        BFLAGS(b) |= 8;
        break;
    case 4:
        *dir = 1;
        BFLAGS(b) |= 0x10;
        break;
    case 5:
        *dir = 0;
        BFLAGS(b) |= 0x20;
        break;
    case 6:
        *dir = 0;
        BFLAGS(b) |= 2;
        break;
    case 7:
        *dir = 0;
        BFLAGS(b) |= 4;
        break;
    case 8:
        *dir = 0;
        BFLAGS(b) |= 8;
        break;
    case 9:
        *dir = 0;
        BFLAGS(b) |= 0x10;
        break;
    }
    return TRUE;
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void _ZN2vt15PureVirtualBaseD1Ev(void);
void _ZN2vt15PureVirtualBaseD0Ev(void);
void _ZN6BitRefD1Ev(void);
void _ZN6BitRefD0Ev(void);
#pragma explicit_zero_data on
u32 data_0218a060[] = {
    0xffff0000, 0x00000000,
};
// limits of the stock counts
int s_StockAdd_Min = 0;
int s_StockAdd_Max = 999;
int s_StockSub_Min = 0;
int s_StockSub_Max = 999;
// vtable copies (PureVirtualBase, BitRef), not referenced
u8 *data_0218a078[] = {
                                 NULL,                              NULL,
    (u8 *)_ZN2vt15PureVirtualBaseD1Ev, (u8 *)_ZN2vt15PureVirtualBaseD0Ev,
                                 NULL,                              NULL,
                                 NULL,                              NULL,
                 (u8 *)_ZN6BitRefD1Ev,              (u8 *)_ZN6BitRefD0Ev,
};
u32 g_NextTroughBuilding[1];
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
