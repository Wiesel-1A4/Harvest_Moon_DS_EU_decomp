#include "game/GameData.h"
#include "game/map.h"
#include "game/MapArea.h"

/*
 * Map area tables (game/MapArea.h): which area of the current map contains a position
 * (MapArea_GetId: the area id with event-flag / farm-building / held-item exceptions,
 * MapArea_FindIndex: the index of the area), and setters that move single areas.
 */

BOOL GetEventFlag(u32 id);

extern "C" {
void _Z12GetEventFlagj(void);

extern MapArea s_MapAreas_DarylsCellar[];
extern MapArea s_MapAreas_VestaShop[];
extern MapArea s_MapAreas_BlueBar[];
extern MapArea s_MapAreas_Inn[];
extern MapArea s_MapAreas_BoatLanding[];
extern MapArea s_MapAreas_FireworksHouse[];
extern MapArea s_MapAreas_BeachRoad[];
extern MapArea s_MapAreas_MountainPath[];
extern MapArea s_MapAreas_InnUpstairsHall[];
extern MapArea s_MapAreas_VillaFront[];
extern MapArea s_MapAreas_DarylsHouse[];
extern MapArea s_MapAreas_Cottage[];
extern MapArea s_MapAreas_HomeRoom1[];
extern MapArea s_MapAreas_HomeRoom3[];
extern MapArea s_MapArea_GetId_0[];
extern MapArea s_MapAreas_Village[];
extern MapArea s_MapAreas_HomeRoom2[];
extern MapArea s_MapAreas_Beach[];
extern MapArea s_MapAreas_BarnInside[];
extern MapArea s_MapAreas_Forest[];
extern MapArea s_MapAreas_CoopInside[];
extern MapArea s_MapAreas_SpriteCasino[];
extern MapArea s_MapAreas_Lake[];
extern MapArea s_MapAreas_BarnSigns[];
extern MapArea s_MapAreas_CoopSigns[];
extern MapArea s_MapAreas_FoodStorage[];
extern MapArea s_MapAreas_MushroomHouse[];
extern MapArea s_MapAreas_SpriteTree[];
extern MapArea s_MapAreas_HomeSmall[];
extern MapArea s_MapAreas_HomeMiddle[];
extern MapArea s_MapAreas_Farm[];
extern MapArea s_MapAreas_HomeLarge[];
extern GameData *g_GameData;
int Building_GetHouseLevel(void);
int Mine_GetId(void);
int Mine_GetFloor(void);

#define AREA_CONTAINS(a, x, y) \
    ((x) >= (a)->x0 << 8 && (x) <= (a)->x1 << 8 && (y) >= (a)->y0 << 8 && (y) <= (a)->y1 << 8)

static inline FarmBuildingRec *FarmBuilding(int map) {
    return &((FarmBuildingRec *)g_GameData->farmBuildings)[map - 0x41];
}

/* The farm-building record address of the switch is `b` assigned twice (batch LO, as in
   MapArea_FindIndex); the range test reads the unsigned union view `uid`, which IRO does not CSE
   with the return's `id` load although both use the shared tbl+8 address ([JX]). */
// 0x020eb1c4
int MapArea_GetId(int x, int y, int map) {
    MapArea *tbl;
    MapArea *a;
    u8 i;

    if (map == 1) {
        tbl = s_MapAreas_BarnSigns;
        for (i = 0;; i++) {
            a = &tbl[i];
            if (a->id == -1) {
                break;
            }
            if (AREA_CONTAINS(a, x, y)) {
                return a->id;
            }
        }
        tbl = s_MapAreas_CoopSigns;
        for (i = 0;; i++) {
            a = &tbl[i];
            if (a->id == -1) {
                break;
            }
            if (AREA_CONTAINS(a, x, y)) {
                return a->id;
            }
        }
    }
    switch (map) {
    case 0x30:
        if (Building_GetHouseLevel() == 0) {
            tbl = s_MapAreas_HomeSmall;
        } else if (Building_GetHouseLevel() == 1) {
            tbl = s_MapAreas_HomeMiddle;
        } else if (Building_GetHouseLevel() == 2) {
            tbl = s_MapAreas_HomeLarge;
        }
        break;
    case 0x41:
    case 0x42:
    case 0x43:
    case 0x44:
    case 0x45:
    case 0x46:
    case 0x47: {
        FarmBuildingRec *b = (FarmBuildingRec *)g_GameData->farmBuildings;
        b += map - 0x41;
        if (b->type == 1) {
            tbl = s_MapAreas_BarnInside;
        } else if (b->type == 2) {
            tbl = s_MapAreas_CoopInside;
        } else {
            return -1;
        }
        break;
    }
    case 0x1d:
        tbl = s_MapAreas_InnUpstairsHall;
        break;
    case 0x31:
        tbl = s_MapAreas_HomeRoom1;
        break;
    case 0x32:
        tbl = s_MapAreas_HomeRoom2;
        break;
    case 0x33:
        tbl = s_MapAreas_HomeRoom3;
        break;
    case 0x38:
        tbl = s_MapAreas_Cottage;
        break;
    case 0x29:
        tbl = s_MapAreas_VestaShop;
        break;
    case 1:
        tbl = s_MapAreas_Farm;
        break;
    case 0x19:
        tbl = s_MapAreas_Inn;
        break;
    case 0x2d:
        tbl = s_MapAreas_SpriteTree;
        break;
    case 0x2e:
        tbl = s_MapAreas_SpriteCasino;
        break;
    case 0x36:
        tbl = s_MapAreas_FoodStorage;
        break;
    case 0x35:
        tbl = s_MapAreas_MushroomHouse;
        break;
    case 9:
        tbl = s_MapAreas_Forest;
        break;
    case 3:
        tbl = s_MapAreas_BeachRoad;
        break;
    case 0x22:
        tbl = s_MapAreas_FireworksHouse;
        break;
    case 0x16:
        tbl = s_MapAreas_BlueBar;
        break;
    case 0x24:
        tbl = s_MapAreas_DarylsHouse;
        break;
    case 0x25:
        tbl = s_MapAreas_DarylsCellar;
        break;
    case 0:
        tbl = s_MapAreas_VillaFront;
        break;
    case 2:
        tbl = s_MapAreas_Village;
        break;
    case 6:
        tbl = s_MapAreas_Lake;
        break;
    case 4:
        tbl = s_MapAreas_Beach;
        break;
    case 7:
        tbl = s_MapAreas_MountainPath;
        break;
    case 5:
        tbl = s_MapAreas_BoatLanding;
        break;
    case 0x40:
        if (Mine_GetId() == 2 && Mine_GetFloor() == 0xff) {
            tbl = s_MapArea_GetId_0;
            break;
        }
    default:
        return -1;
    }
    for (i = 0;; i++) {
        a = &tbl[i];
        if (a->id == -1) {
            return a->id;
        }
        if (AREA_CONTAINS(a, x, y)) {
            if (map == 0x1d && g_GameData->entityPos[0].dir == 2 && !GetEventFlag(0x8e)) {
                return 0x8e;
            }
            if (map == 0x42 && FarmBuilding(map)->type == 2 && tbl[i].id == 0x1da) {
                return 0x1db;
            }
            if (map == 0x43 && FarmBuilding(map)->type == 2 && tbl[i].id == 0x1da) {
                return 0x1dc;
            }
            if (map == 0x44 && FarmBuilding(map)->type == 2 && tbl[i].id == 0x1da) {
                return 0x1dd;
            }
            if (map == 0x45 && FarmBuilding(map)->type == 2 && tbl[i].id == 0x1da) {
                return 0x1de;
            }
            if (map == 0x46 && FarmBuilding(map)->type == 2 && tbl[i].id == 0x1da) {
                return 0x1df;
            }
            if (map == 0x47 && FarmBuilding(map)->type == 2 && tbl[i].id == 0x1da) {
                return 0x1e0;
            }
            if (tbl[i].id == 0x8e && GetEventFlag(0x8e)) {
                return -1;
            }
            if (tbl[i].id == 0x91 && GetEventFlag(0x91)) {
                return -1;
            }
            if (tbl[i].id == 0x92 && GetEventFlag(0x92)) {
                return -1;
            }
            if (tbl[i].id == 0x93 && GetEventFlag(0x93)) {
                return -1;
            }
            if (tbl[i].id == 0x49 && GetEventFlag(0x49)) {
                return -1;
            }
            if (tbl[i].uid - 0x283 <= 1) { /* the unsigned union view: not CSE'd with the return ([JX]) */
                if (g_GameData->item18.id != 8 || g_GameData->item1C.id != -1) {
                    return -1;
                }
            }
            return tbl[i].id;
        }
    }
}

// 0x020eb8bc
s8 MapArea_FindIndex(int x, int y, int map) {
    MapArea *tbl;
    MapArea *a;
    u8 i;

    switch (map) {
    case 0x30:
        if (Building_GetHouseLevel() == 0) {
            tbl = s_MapAreas_HomeSmall;
        } else if (Building_GetHouseLevel() == 1) {
            tbl = s_MapAreas_HomeMiddle;
        } else if (Building_GetHouseLevel() == 2) {
            tbl = s_MapAreas_HomeLarge;
        }
        break;
    case 0x41:
    case 0x42:
    case 0x43:
    case 0x44:
    case 0x45:
    case 0x46:
    case 0x47: {
        FarmBuildingRec *b = (FarmBuildingRec *)g_GameData->farmBuildings;
        b += map - 0x41;
        if (b->type == 1) {
            tbl = s_MapAreas_BarnInside;
        } else if (b->type == 1) {
            tbl = s_MapAreas_CoopInside;
        } else {
            return -1;
        }
        break;
    }
    case 0x1d:
        tbl = s_MapAreas_InnUpstairsHall;
        break;
    case 0x31:
        tbl = s_MapAreas_HomeRoom1;
        break;
    case 0x32:
        tbl = s_MapAreas_HomeRoom2;
        break;
    case 0x33:
        tbl = s_MapAreas_HomeRoom3;
        break;
    case 0x38:
        tbl = s_MapAreas_Cottage;
        break;
    case 0x29:
        tbl = s_MapAreas_VestaShop;
        break;
    case 1:
        tbl = s_MapAreas_Farm;
        break;
    case 0x19:
        tbl = s_MapAreas_Inn;
        break;
    case 0x2d:
        tbl = s_MapAreas_SpriteTree;
        break;
    case 0x2e:
        tbl = s_MapAreas_SpriteCasino;
        break;
    case 0x36:
        tbl = s_MapAreas_FoodStorage;
        break;
    case 0x35:
        tbl = s_MapAreas_MushroomHouse;
        break;
    case 9:
        tbl = s_MapAreas_Forest;
        break;
    default:
        return -1;
    }
    for (i = 0;; i++) {
        a = &tbl[i];
        if (a->id == -1) {
            return a->id;
        }
        if (AREA_CONTAINS(a, x, y)) {
            return i;
        }
    }
}

// 0x020ebb3c
/* Index - 1 of the area of s_MapAreas_MushroomHouse that contains (x, y), -1 if none or area 0x1cf. */
s8 MapArea_FindIndex35(int x, int y) {
    MapArea *tbl = s_MapAreas_MushroomHouse;
    u8 i;
    MapArea *a;

    for (i = 0;; i++) {
        a = &tbl[i];
        if (a->id == -2) {
            return -1;
        }
        if (AREA_CONTAINS(a, x, y)) {
            if (a->id == 0x1cf) {
                return -1;
            }
            return i - 1;
        }
    }
}

// 0x020ebbc8
/* Moves the area of kind 3..6 / 15 of s_MapAreas_Farm. */
void MapArea_MoveBuildingAreaA(int kind, int x0, int y0, int x1, int y1) {
    u8 i;
    MapArea *tbl = s_MapAreas_Farm;
    int id;
    MapArea *a;

    switch (kind) {
    case 3:
        id = 0x1d0;
        break;
    case 4:
        id = 0x1d4;
        break;
    case 5:
        id = 0x1d2;
        break;
    case 6:
        id = 0x1c4;
        break;
    case 15:
        id = 0x1cb;
        break;
    default:
        return;
    }
    for (i = 0;; i++) {
        a = &tbl[i];
        if (a->id == -1) {
            return;
        }
        if (id == a->id) {
            a->x0 = x0;
            a->y0 = y0;
            a->x1 = x1;
            a->y1 = y1;
            return;
        }
    }
}

// 0x020ebc90
/* Moves the area of kind 3..8 of s_MapAreas_Farm. */
void MapArea_MoveBuildingAreaB(int kind, int x0, int y0, int x1, int y1) {
    u8 i;
    MapArea *tbl = s_MapAreas_Farm;
    int id;
    MapArea *a;

    switch (kind) {
    case 3:
        id = 0x1d1;
        break;
    case 4:
        id = 0x1d5;
        break;
    case 5:
        id = 0x1d3;
        break;
    case 6:
        id = 0x1c5;
        break;
    case 7:
        id = 0x1c9;
        break;
    case 8:
        id = 0x1c8;
        break;
    default:
        return;
    }
    for (i = 0;; i++) {
        a = &tbl[i];
        if (a->id == -1) {
            return;
        }
        if (id == a->id) {
            a->x0 = x0;
            a->y0 = y0;
            a->x1 = x1;
            a->y1 = y1;
            return;
        }
    }
}

// 0x020ebd60
void MapArea_SetFarmArea(int index, int x0, int y0, int x1, int y1) {
    MapArea *a = &s_MapAreas_BarnSigns[index];

    a->x0 = x0;
    a->y0 = y0;
    a->x1 = x1;
    a->y1 = y1;
}

// 0x020ebd90
void MapArea_SetFarmArea2(int index, int x0, int y0, int x1, int y1) {
    MapArea *a = &s_MapAreas_CoopSigns[index];

    a->x0 = x0;
    a->y0 = y0;
    a->x1 = x1;
    a->y1 = y1;
}

}  // extern "C"
