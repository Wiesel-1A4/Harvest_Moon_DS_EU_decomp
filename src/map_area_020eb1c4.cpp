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

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
#pragma explicit_zero_data on
u32 data_0218b5d4[] = {
    0xffff0000, 0x00000000,
};
u32 s_MapAreas_DarylsCellar[] = {
    0x003000a0, 0x005800e0, 0x00000222, 0x00000000, 0x00000000, 0xffffffff,
};
u32 s_MapAreas_VestaShop[] = {
    0x00600068, 0x00780098, 0x000001c0, 0x00000000, 0x00000000, 0xffffffff,
};
u32 s_MapAreas_BlueBar[] = {
    0x00600008, 0x007800a8, 0x000001b7, 0x00000000, 0x00000000, 0xffffffff,
};
u32 s_MapAreas_Inn[] = {
    0x005800e0, 0x007800f0, 0x000001e3, 0x00000000, 0x00000000, 0xffffffff,
};
u32 s_MapAreas_BoatLanding[] = {
    0x01000038, 0x01280050, 0x00000205, 0x00000000, 0x00000000, 0xffffffff,
};
u32 s_MapAreas_FireworksHouse[] = {
    0x00680070, 0x00800090, 0x00000206, 0x00000000, 0x00000000, 0xffffffff,
};
u32 s_MapAreas_BeachRoad[] = {
    0x006000d0, 0x007000e8, 0x00000204, 0x00000000, 0x00000000, 0xffffffff,
};
u32 s_MapAreas_MountainPath[] = {
    0x007800c0, 0x00a800f0, 0x00000284, 0x00000000, 0x00000000, 0xffffffff,
};
u32 s_MapAreas_InnUpstairsHall[] = {
    0x00880018, 0x00b00030, 0x000001b6, 0x00000000, 0x00000000, 0xffffffff,
};
u32 s_MapAreas_VillaFront[] = {
    0x00e000e0, 0x01200120, 0x00000093, 0x00000000, 0x00000000, 0xffffffff,
};
u32 s_MapAreas_DarylsHouse[] = {
    0x00400030, 0x00600050, 0x00000207, 0x00000000, 0x00000000, 0xffffffff,
};
u32 s_MapAreas_Cottage[] = {
    0x00280008, 0x00500028, 0x000001bf, 0x00000000, 0x00000000, 0xffffffff,
};
u32 s_MapAreas_HomeRoom1[] = {
    0x004000b8, 0x005800c8, 0x000001b8, 0x008000e8, 0x009000f8, 0x000001c2, 0x00000000, 0x00000000,
    0xffffffff,
};
u32 s_MapAreas_HomeRoom3[] = {
    0x004000b8, 0x005800c8, 0x000001ba, 0x008000e8, 0x009000f8, 0x000001c2, 0x00000000, 0x00000000,
    0xffffffff,
};
u32 s_MapArea_GetId_0[] = {
    0x00580060, 0x00680070, 0x00000221, 0x00580070, 0x00b80090, 0x00000220, 0x00000000, 0x00000000,
    0xffffffff,
};
u32 s_MapAreas_Village[] = {
    0x017001e8, 0x01a00228, 0x00000091, 0x01600388, 0x01680390, 0x00000092, 0x00000000, 0x00000000,
    0xffffffff,
};
u32 s_MapAreas_HomeRoom2[] = {
    0x004000b8, 0x005800c8, 0x000001b9, 0x008000e8, 0x009000f8, 0x000001c2, 0x00000000, 0x00000000,
    0xffffffff,
};
u32 s_MapAreas_Beach[] = {
    0x01f80038, 0x02200050, 0x00000208, 0x00800198, 0x00a001c8, 0x00000223, 0x00f000b0, 0x01000150,
    0x000001d6, 0x00000000, 0x00000000, 0xffffffff,
};
u32 s_MapAreas_BarnInside[] = {
    0x002800d0, 0x003800e8, 0x000001b4, 0x00f00058, 0x01080070, 0x000001cf, 0x002800f0, 0x00380108,
    0x000001b5, 0x00000000, 0x00000000, 0xffffffff,
};
u32 s_MapAreas_Forest[] = {
    0x007802b8, 0x00a802e8, 0x00000283, 0x01580158, 0x01680168, 0x000001d7, 0x010801d0, 0x011801e0,
    0x000001d8, 0x011001b0, 0x012001d0, 0x000001e2, 0x00000000, 0x00000000, 0xffffffff,
};
u32 s_MapAreas_CoopInside[] = {
    0x00180070, 0x00380088, 0x000001d9, 0x00780008, 0x00a00020, 0x000001da, 0x00b00040, 0x00c80058,
    0x000001cf, 0x00280090, 0x003800a8, 0x000001e1, 0x00000000, 0x00000000, 0xffffffff,
};
u32 s_MapAreas_SpriteCasino[] = {
    0x00b80020, 0x00e80050, 0x000001f0, 0x00600048, 0x00900078, 0x000001f1, 0x006000a8, 0x009000d0,
    0x000001f2, 0x00600100, 0x00900130, 0x000001f3, 0x00000000, 0x00000000, 0xffffffff,
};
u32 s_MapAreas_Lake[] = {
    0x01580418, 0x01700448, 0x000001bb, 0x00500438, 0x00700460, 0x000001bc, 0x00c00508, 0x00d00518,
    0x000001bd, 0x00700580, 0x00800590, 0x000001be, 0x00780560, 0x00880580, 0x000001e2, 0x00000000,
    0x00000000, 0xffffffff,
};
u32 s_MapAreas_BarnSigns[] = {
    0xffffffff, 0xffffffff, 0x000001c1, 0xffffffff, 0xffffffff, 0x000001c1, 0xffffffff, 0xffffffff,
    0x000001c1, 0xffffffff, 0xffffffff, 0x000001c1, 0xffffffff, 0xffffffff, 0x000001c1, 0xffffffff,
    0xffffffff, 0x000001c1, 0xffffffff, 0xffffffff, 0x000001c1, 0xffffffff, 0xffffffff, 0xffffffff,
};
u32 s_MapAreas_CoopSigns[] = {
    0xffffffff, 0xffffffff, 0x000001c6, 0xffffffff, 0xffffffff, 0x000001c6, 0xffffffff, 0xffffffff,
    0x000001c6, 0xffffffff, 0xffffffff, 0x000001c6, 0xffffffff, 0xffffffff, 0x000001c6, 0xffffffff,
    0xffffffff, 0x000001c6, 0xffffffff, 0xffffffff, 0x000001c6, 0xffffffff, 0xffffffff, 0xffffffff,
};
u32 s_MapAreas_FoodStorage[] = {
    0x00900048, 0x00a80060, 0x000001cf, 0x00380020, 0x00580040, 0x00000200, 0x00380040, 0x00580060,
    0x000001ff, 0x00380060, 0x00580080, 0x00000203, 0x00380080, 0x005800a0, 0x00000202, 0x003800a0,
    0x005800c0, 0x00000201, 0x003800c0, 0x005800e0, 0x000001fe, 0x00000000, 0x00000000, 0xffffffff,
};
u32 s_MapAreas_MushroomHouse[] = {
    0x00900018, 0x00a80030, 0x000001cf, 0x00380038, 0x00580058, 0xffffffff, 0x00380070, 0x00580090,
    0xffffffff, 0x003800a8, 0x005800c8, 0xffffffff, 0x00680038, 0x00880058, 0xffffffff, 0x00680070,
    0x00880090, 0xffffffff, 0x006800a8, 0x008800c8, 0xffffffff, 0x00000000, 0x00000000, 0xfffffffe,
};
u32 s_MapAreas_SpriteTree[] = {
    0x00a00068, 0x00b00080, 0x000001e5, 0x00b000a8, 0x00c000b8, 0x000001e6, 0x00b000b8, 0x00c000c8,
    0x000001e7, 0x00380068, 0x00580088, 0x000001e8, 0x00580068, 0x00780088, 0x000001e9, 0x00780068,
    0x00980088, 0x000001ea, 0x003800e8, 0x00580108, 0x000001eb, 0x005800e8, 0x00780108, 0x000001ec,
    0x007800e8, 0x00980108, 0x000001ed, 0x009800e8, 0x00c00108, 0x000001ee, 0x00380030, 0x00500040,
    0x000001ef, 0x00000000, 0x00000000, 0xffffffff,
};
u32 s_MapAreas_HomeSmall[] = {
    0x00000000, 0x00000000, 0x00000209, 0x00280008, 0x00600028, 0x0000020b, 0x00180098, 0x003800a8,
    0x00000218, 0x001800a8, 0x003800b8, 0x0000020f, 0x00600070, 0x00800090, 0x00000210, 0x001800b8,
    0x004000c8, 0x00000211, 0x00600008, 0x00700018, 0x00000212, 0x009000d8, 0x00a800f0, 0x00000214,
    0x00780008, 0x00980020, 0x00000215, 0x00800020, 0x00980038, 0x0000021a, 0x00180078, 0x00400098,
    0x0000021b, 0x009000b8, 0x00a800d0, 0x0000021e, 0x00000000, 0x00000000, 0xffffffff,
};
u32 s_MapAreas_HomeMiddle[] = {
    0x00280008, 0x00600028, 0x0000020b, 0x00180098, 0x003800a8, 0x00000218, 0x001800a8, 0x003800b8,
    0x0000020f, 0x00580070, 0x008800a0, 0x00000210, 0x001800b8, 0x004000c8, 0x00000211, 0x00600008,
    0x00700018, 0x00000212, 0x00280108, 0x00680118, 0x00000213, 0x00280118, 0x00480138, 0x00000213,
    0x00280138, 0x00780148, 0x00000213, 0x009000d8, 0x00a800f0, 0x00000214, 0x00780008, 0x00980020,
    0x00000215, 0x001800e8, 0x00400108, 0x00000216, 0x001000c8, 0x004000e8, 0x00000217, 0x00800020,
    0x00980038, 0x0000021a, 0x00180078, 0x00400098, 0x0000021b, 0x009000b8, 0x00a800d0, 0x0000021e,
    0x00000000, 0x00000000, 0xffffffff,
};
u32 s_MapAreas_Farm[] = {
    0x01f80228, 0x02100240, 0x000001c3, 0xffffffff, 0xffffffff, 0x000001c4, 0xffffffff, 0xffffffff,
    0x000001c5, 0xffffffff, 0xffffffff, 0x000001ca, 0xffffffff, 0xffffffff, 0x000001cb, 0xffffffff,
    0xffffffff, 0x000001cc, 0x023800c8, 0x024800d8, 0x000001cd, 0x01f80158, 0x02100168, 0x000001ce,
    0x01f00270, 0x02100288, 0x000001cf, 0xffffffff, 0xffffffff, 0x000001d0, 0xffffffff, 0xffffffff,
    0x000001d1, 0xffffffff, 0xffffffff, 0x000001d2, 0xffffffff, 0xffffffff, 0x000001d3, 0xffffffff,
    0xffffffff, 0x000001d4, 0xffffffff, 0xffffffff, 0x000001d5, 0x01f800a8, 0x023000d8, 0x000001ca,
    0x021000f8, 0x02200108, 0x000001c7, 0xffffffff, 0xffffffff, 0x000001c9, 0xffffffff, 0xffffffff,
    0x000001c8, 0xffffffff, 0xffffffff, 0xffffffff,
};
u32 s_MapAreas_HomeLarge[] = {
    0x00300198, 0x005801b0, 0x0000021c, 0x00300038, 0x00580058, 0x0000020b, 0x00180098, 0x003800a8,
    0x00000218, 0x001800a8, 0x003800b8, 0x0000020f, 0x00580070, 0x008800a0, 0x00000210, 0x001800b8,
    0x004000c8, 0x00000211, 0x00600008, 0x00700018, 0x00000212, 0x00280108, 0x00680118, 0x00000213,
    0x00280118, 0x00480138, 0x00000213, 0x00280138, 0x00780148, 0x00000213, 0x009000d8, 0x00a800f0,
    0x00000214, 0x00780008, 0x00980020, 0x00000215, 0x001800e8, 0x00400108, 0x00000216, 0x001000c8,
    0x004000e8, 0x00000217, 0x00800020, 0x00980038, 0x0000021a, 0x00180078, 0x00400098, 0x0000021b,
    0x00300168, 0x00580180, 0x00000209, 0x009000b8, 0x00a800d0, 0x0000021e, 0x00280008, 0x00600020,
    0x00000219, 0x00280020, 0x00600038, 0x0000020c, 0x00000000, 0x00000000, 0xffffffff,
};
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
