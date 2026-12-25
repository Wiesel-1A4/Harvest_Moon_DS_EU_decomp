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
extern MapArea s_MapAreas_KeiraRoom[];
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
            tbl = s_MapAreas_KeiraRoom;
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
// not referenced by any code
u32 data_0218b5d4[] = {
    0xffff0000, 0x00000000,
};
// One table per map: x0, y0, x1, y1 in pixels, then the script of the area (-1 ends the table).
MapArea s_MapAreas_DarylsCellar[] = {
    { 160, 48, 224, 88, 546 },
    {   0,  0,   0,  0,  -1 },
};
MapArea s_MapAreas_VestaShop[] = {
    { 104, 96, 152, 120, 448 },
    {   0,  0,   0,   0,  -1 },
};
MapArea s_MapAreas_BlueBar[] = {
    { 8, 96, 168, 120, 439 },
    { 0,  0,   0,   0,  -1 },
};
MapArea s_MapAreas_Inn[] = {
    { 224, 88, 240, 120, 483 },
    {   0,  0,   0,   0,  -1 },
};
MapArea s_MapAreas_BoatLanding[] = {
    { 56, 256, 80, 296, 517 },
    {  0,   0,  0,   0,  -1 },
};
MapArea s_MapAreas_FireworksHouse[] = {
    { 112, 104, 144, 128, 518 },
    {   0,   0,   0,   0,  -1 },
};
MapArea s_MapAreas_BeachRoad[] = {
    { 208, 96, 232, 112, 516 },
    {   0,  0,   0,   0,  -1 },
};
MapArea s_MapAreas_MountainPath[] = {
    { 192, 120, 240, 168, 644 },
    {   0,   0,   0,   0,  -1 },
};
MapArea s_MapAreas_InnUpstairsHall[] = {
    { 24, 136, 48, 176, 438 },
    {  0,   0,  0,   0,  -1 },
};
MapArea s_MapAreas_VillaFront[] = {
    { 224, 224, 288, 288, 147 },
    {   0,   0,   0,   0,  -1 },
};
MapArea s_MapAreas_DarylsHouse[] = {
    { 48, 64, 80, 96, 519 },
    {  0,  0,  0,  0,  -1 },
};
MapArea s_MapAreas_Cottage[] = {
    { 8, 40, 40, 80, 447 },
    { 0,  0,  0,  0,  -1 },
};
MapArea s_MapAreas_HomeRoom1[] = {
    { 184,  64, 200,  88, 440 },
    { 232, 128, 248, 144, 450 },
    {   0,   0,   0,   0,  -1 },
};
MapArea s_MapAreas_HomeRoom3[] = {
    { 184,  64, 200,  88, 442 },
    { 232, 128, 248, 144, 450 },
    {   0,   0,   0,   0,  -1 },
};
// MAP_KEIRA_ROOM (mine 2, floor 255)
MapArea s_MapAreas_KeiraRoom[] = {
    {  96, 88, 112, 104, 545 },
    { 112, 88, 144, 184, 544 },
    {   0,  0,   0,   0,  -1 },
};
MapArea s_MapAreas_Village[] = {
    { 488, 368, 552, 416, 145 },
    { 904, 352, 912, 360, 146 },
    {   0,   0,   0,   0,  -1 },
};
MapArea s_MapAreas_HomeRoom2[] = {
    { 184,  64, 200,  88, 441 },
    { 232, 128, 248, 144, 450 },
    {   0,   0,   0,   0,  -1 },
};
MapArea s_MapAreas_Beach[] = {
    {  56, 504,  80, 544, 520 },
    { 408, 128, 456, 160, 547 },
    { 176, 240, 336, 256, 470 },
    {   0,   0,   0,   0,  -1 },
};
MapArea s_MapAreas_BarnInside[] = {
    { 208,  40, 232,  56, 436 },
    {  88, 240, 112, 264, 463 },
    { 240,  40, 264,  56, 437 },
    {   0,   0,   0,   0,  -1 },
};
MapArea s_MapAreas_Forest[] = {
    { 696, 120, 744, 168, 643 },
    { 344, 344, 360, 360, 471 },
    { 464, 264, 480, 280, 472 },
    { 432, 272, 464, 288, 482 },
    {   0,   0,   0,   0,  -1 },
};
MapArea s_MapAreas_CoopInside[] = {
    { 112,  24, 136,  56, 473 },
    {   8, 120,  32, 160, 474 },
    {  64, 176,  88, 200, 463 },
    { 144,  40, 168,  56, 481 },
    {   0,   0,   0,   0,  -1 },
};
MapArea s_MapAreas_SpriteCasino[] = {
    {  32, 184,  80, 232, 496 },
    {  72,  96, 120, 144, 497 },
    { 168,  96, 208, 144, 498 },
    { 256,  96, 304, 144, 499 },
    {   0,   0,   0,   0,  -1 },
};
MapArea s_MapAreas_Lake[] = {
    { 1048, 344, 1096, 368, 443 },
    { 1080,  80, 1120, 112, 444 },
    { 1288, 192, 1304, 208, 445 },
    { 1408, 112, 1424, 128, 446 },
    { 1376, 120, 1408, 136, 482 },
    {    0,   0,    0,   0,  -1 },
};
// on MAP_FARM, one area per farm building; corners are -1 (unset) until MapArea_SetFarmArea/2
MapArea s_MapAreas_BarnSigns[] = {
    { 65535, 65535, 65535, 65535, 449 },
    { 65535, 65535, 65535, 65535, 449 },
    { 65535, 65535, 65535, 65535, 449 },
    { 65535, 65535, 65535, 65535, 449 },
    { 65535, 65535, 65535, 65535, 449 },
    { 65535, 65535, 65535, 65535, 449 },
    { 65535, 65535, 65535, 65535, 449 },
    { 65535, 65535, 65535, 65535,  -1 },
};
MapArea s_MapAreas_CoopSigns[] = {
    { 65535, 65535, 65535, 65535, 454 },
    { 65535, 65535, 65535, 65535, 454 },
    { 65535, 65535, 65535, 65535, 454 },
    { 65535, 65535, 65535, 65535, 454 },
    { 65535, 65535, 65535, 65535, 454 },
    { 65535, 65535, 65535, 65535, 454 },
    { 65535, 65535, 65535, 65535, 454 },
    { 65535, 65535, 65535, 65535,  -1 },
};
MapArea s_MapAreas_FoodStorage[] = {
    {  72, 144,  96, 168, 463 },
    {  32,  56,  64,  88, 512 },
    {  64,  56,  96,  88, 511 },
    {  96,  56, 128,  88, 515 },
    { 128,  56, 160,  88, 514 },
    { 160,  56, 192,  88, 513 },
    { 192,  56, 224,  88, 510 },
    {   0,   0,   0,   0,  -1 },
};
// area 0 is the door; MapArea_FindIndex35 returns 0..5 for the six areas without a script
MapArea s_MapAreas_MushroomHouse[] = {
    {  24, 144,  48, 168, 463 },
    {  56,  56,  88,  88,  -1 },
    { 112,  56, 144,  88,  -1 },
    { 168,  56, 200,  88,  -1 },
    {  56, 104,  88, 136,  -1 },
    { 112, 104, 144, 136,  -1 },
    { 168, 104, 200, 136,  -1 },
    {   0,   0,   0,   0,  -2 },
};
MapArea s_MapAreas_SpriteTree[] = {
    { 104, 160, 128, 176, 485 },
    { 168, 176, 184, 192, 486 },
    { 184, 176, 200, 192, 487 },
    { 104,  56, 136,  88, 488 },
    { 104,  88, 136, 120, 489 },
    { 104, 120, 136, 152, 490 },
    { 232,  56, 264,  88, 491 },
    { 232,  88, 264, 120, 492 },
    { 232, 120, 264, 152, 493 },
    { 232, 152, 264, 192, 494 },
    {  48,  56,  64,  80, 495 },
    {   0,   0,   0,   0,  -1 },
};
MapArea s_MapAreas_HomeSmall[] = {
    {   0,   0,   0,   0, 521 },
    {   8,  40,  40,  96, 523 },
    { 152,  24, 168,  56, 536 },
    { 168,  24, 184,  56, 527 },
    { 112,  96, 144, 128, 528 },
    { 184,  24, 200,  64, 529 },
    {   8,  96,  24, 112, 530 },
    { 216, 144, 240, 168, 532 },
    {   8, 120,  32, 152, 533 },
    {  32, 128,  56, 152, 538 },
    { 120,  24, 152,  64, 539 },
    { 184, 144, 208, 168, 542 },
    {   0,   0,   0,   0,  -1 },
};
MapArea s_MapAreas_HomeMiddle[] = {
    {   8,  40,  40,  96, 523 },
    { 152,  24, 168,  56, 536 },
    { 168,  24, 184,  56, 527 },
    { 112,  88, 160, 136, 528 },
    { 184,  24, 200,  64, 529 },
    {   8,  96,  24, 112, 530 },
    { 264,  40, 280, 104, 531 },
    { 280,  40, 312,  72, 531 },
    { 312,  40, 328, 120, 531 },
    { 216, 144, 240, 168, 532 },
    {   8, 120,  32, 152, 533 },
    { 232,  24, 264,  64, 534 },
    { 200,  16, 232,  64, 535 },
    {  32, 128,  56, 152, 538 },
    { 120,  24, 152,  64, 539 },
    { 184, 144, 208, 168, 542 },
    {   0,   0,   0,   0,  -1 },
};
// areas with -1 corners belong to farm buildings: MapArea_MoveBuildingAreaA/B fill them
MapArea s_MapAreas_Farm[] = {
    {   552,   504,   576,   528, 451 },
    { 65535, 65535, 65535, 65535, 452 },
    { 65535, 65535, 65535, 65535, 453 },
    { 65535, 65535, 65535, 65535, 458 },
    { 65535, 65535, 65535, 65535, 459 },
    { 65535, 65535, 65535, 65535, 460 },
    {   200,   568,   216,   584, 461 },
    {   344,   504,   360,   528, 462 },
    {   624,   496,   648,   528, 463 },
    { 65535, 65535, 65535, 65535, 464 },
    { 65535, 65535, 65535, 65535, 465 },
    { 65535, 65535, 65535, 65535, 466 },
    { 65535, 65535, 65535, 65535, 467 },
    { 65535, 65535, 65535, 65535, 468 },
    { 65535, 65535, 65535, 65535, 469 },
    {   168,   504,   216,   560, 458 },
    {   248,   528,   264,   544, 455 },
    { 65535, 65535, 65535, 65535, 457 },
    { 65535, 65535, 65535, 65535, 456 },
    { 65535, 65535, 65535, 65535,  -1 },
};
MapArea s_MapAreas_HomeLarge[] = {
    { 408,  48, 432,  88, 540 },
    {  56,  48,  88,  88, 523 },
    { 152,  24, 168,  56, 536 },
    { 168,  24, 184,  56, 527 },
    { 112,  88, 160, 136, 528 },
    { 184,  24, 200,  64, 529 },
    {   8,  96,  24, 112, 530 },
    { 264,  40, 280, 104, 531 },
    { 280,  40, 312,  72, 531 },
    { 312,  40, 328, 120, 531 },
    { 216, 144, 240, 168, 532 },
    {   8, 120,  32, 152, 533 },
    { 232,  24, 264,  64, 534 },
    { 200,  16, 232,  64, 535 },
    {  32, 128,  56, 152, 538 },
    { 120,  24, 152,  64, 539 },
    { 360,  48, 384,  88, 521 },
    { 184, 144, 208, 168, 542 },
    {   8,  40,  32,  96, 537 },
    {  32,  40,  56,  96, 524 },
    {   0,   0,   0,   0,  -1 },
};
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
