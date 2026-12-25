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

extern MapArea data_0218b5dc[];
extern MapArea data_0218b5f4[];
extern MapArea data_0218b60c[];
extern MapArea data_0218b624[];
extern MapArea data_0218b63c[];
extern MapArea data_0218b654[];
extern MapArea data_0218b66c[];
extern MapArea data_0218b684[];
extern MapArea data_0218b69c[];
extern MapArea data_0218b6b4[];
extern MapArea data_0218b6cc[];
extern MapArea data_0218b6e4[];
extern MapArea data_0218b6fc[];
extern MapArea data_0218b720[];
extern MapArea data_0218b744[];
extern MapArea data_0218b768[];
extern MapArea data_0218b78c[];
extern MapArea data_0218b7b0[];
extern MapArea data_0218b7e0[];
extern MapArea data_0218b810[];
extern MapArea data_0218b84c[];
extern MapArea data_0218b888[];
extern MapArea data_0218b8c4[];
extern MapArea data_0218b90c[];
extern MapArea data_0218b96c[];
extern MapArea data_0218b9cc[];
extern MapArea data_0218ba2c[];
extern MapArea data_0218ba8c[];
extern MapArea data_0218bb1c[];
extern MapArea data_0218bbb8[];
extern MapArea data_0218bc84[];
extern MapArea data_0218bd74[];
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
        tbl = data_0218b90c;
        for (i = 0;; i++) {
            a = &tbl[i];
            if (a->id == -1) {
                break;
            }
            if (AREA_CONTAINS(a, x, y)) {
                return a->id;
            }
        }
        tbl = data_0218b96c;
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
            tbl = data_0218bb1c;
        } else if (Building_GetHouseLevel() == 1) {
            tbl = data_0218bbb8;
        } else if (Building_GetHouseLevel() == 2) {
            tbl = data_0218bd74;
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
            tbl = data_0218b7e0;
        } else if (b->type == 2) {
            tbl = data_0218b84c;
        } else {
            return -1;
        }
        break;
    }
    case 0x1d:
        tbl = data_0218b69c;
        break;
    case 0x31:
        tbl = data_0218b6fc;
        break;
    case 0x32:
        tbl = data_0218b78c;
        break;
    case 0x33:
        tbl = data_0218b720;
        break;
    case 0x38:
        tbl = data_0218b6e4;
        break;
    case 0x29:
        tbl = data_0218b5f4;
        break;
    case 1:
        tbl = data_0218bc84;
        break;
    case 0x19:
        tbl = data_0218b624;
        break;
    case 0x2d:
        tbl = data_0218ba8c;
        break;
    case 0x2e:
        tbl = data_0218b888;
        break;
    case 0x36:
        tbl = data_0218b9cc;
        break;
    case 0x35:
        tbl = data_0218ba2c;
        break;
    case 9:
        tbl = data_0218b810;
        break;
    case 3:
        tbl = data_0218b66c;
        break;
    case 0x22:
        tbl = data_0218b654;
        break;
    case 0x16:
        tbl = data_0218b60c;
        break;
    case 0x24:
        tbl = data_0218b6cc;
        break;
    case 0x25:
        tbl = data_0218b5dc;
        break;
    case 0:
        tbl = data_0218b6b4;
        break;
    case 2:
        tbl = data_0218b768;
        break;
    case 6:
        tbl = data_0218b8c4;
        break;
    case 4:
        tbl = data_0218b7b0;
        break;
    case 7:
        tbl = data_0218b684;
        break;
    case 5:
        tbl = data_0218b63c;
        break;
    case 0x40:
        if (Mine_GetId() == 2 && Mine_GetFloor() == 0xff) {
            tbl = data_0218b744;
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
            tbl = data_0218bb1c;
        } else if (Building_GetHouseLevel() == 1) {
            tbl = data_0218bbb8;
        } else if (Building_GetHouseLevel() == 2) {
            tbl = data_0218bd74;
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
            tbl = data_0218b7e0;
        } else if (b->type == 1) {
            tbl = data_0218b84c;
        } else {
            return -1;
        }
        break;
    }
    case 0x1d:
        tbl = data_0218b69c;
        break;
    case 0x31:
        tbl = data_0218b6fc;
        break;
    case 0x32:
        tbl = data_0218b78c;
        break;
    case 0x33:
        tbl = data_0218b720;
        break;
    case 0x38:
        tbl = data_0218b6e4;
        break;
    case 0x29:
        tbl = data_0218b5f4;
        break;
    case 1:
        tbl = data_0218bc84;
        break;
    case 0x19:
        tbl = data_0218b624;
        break;
    case 0x2d:
        tbl = data_0218ba8c;
        break;
    case 0x2e:
        tbl = data_0218b888;
        break;
    case 0x36:
        tbl = data_0218b9cc;
        break;
    case 0x35:
        tbl = data_0218ba2c;
        break;
    case 9:
        tbl = data_0218b810;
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
/* Index - 1 of the area of data_0218ba2c that contains (x, y), -1 if none or area 0x1cf. */
s8 MapArea_FindIndex35(int x, int y) {
    MapArea *tbl = data_0218ba2c;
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
/* Moves the area of kind 3..6 / 15 of data_0218bc84. */
void MapArea_MoveBuildingAreaA(int kind, int x0, int y0, int x1, int y1) {
    u8 i;
    MapArea *tbl = data_0218bc84;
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
/* Moves the area of kind 3..8 of data_0218bc84. */
void MapArea_MoveBuildingAreaB(int kind, int x0, int y0, int x1, int y1) {
    u8 i;
    MapArea *tbl = data_0218bc84;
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
    MapArea *a = &data_0218b90c[index];

    a->x0 = x0;
    a->y0 = y0;
    a->x1 = x1;
    a->y1 = y1;
}

// 0x020ebd90
void MapArea_SetFarmArea2(int index, int x0, int y0, int x1, int y1) {
    MapArea *a = &data_0218b96c[index];

    a->x0 = x0;
    a->y0 = y0;
    a->x1 = x1;
    a->y1 = y1;
}

}  // extern "C"
