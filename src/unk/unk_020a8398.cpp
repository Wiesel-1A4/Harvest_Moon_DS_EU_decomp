#include "game/GameData.h"
#include "game/map.h"
#include "game/AnimalRef.h"
#include "game/cons_msg.h"
#include "game/item.h"

/*
 * Animal/building counts (barns and coops at GameData+0x6170, ids 0x41..0x47), the map objects of
 * the farm buildings, and item classification helpers (item kind from tbl_Items flagA).
 */

extern "C" {

extern GameData *g_GameData;
extern const ItemData s_ItemTable[];
BOOL Barn_IsBusy(int id, int n);
s8 Building_Count(int type);
int Item_GetKind(const Item *item);
BOOL Item_IsNone(const Item *item);
BOOL Item_FitsRucksack(const Item *item);
BOOL Item_FitsShelf(const Item *item);
void Warp_MoveTo(int a, int b, int c, int d);
void Warp_PlaceFarmBuildingDoor(int id);
void MapArea_SetFarmArea(u8 a, int b, int c, int d, int e);
void MapArea_SetFarmArea2(u8 a, int b, int c, int d, int e);

}  // extern "C"

/* The farm building records (GameData+0x6170), index = id - 0x41. */
static inline FarmBuildingRec *Buildings() {
    return (FarmBuildingRec *)g_GameData->farmBuildings;
}

extern "C" {

/* Number of animals in a barn (big: cows/sheep, kinds 1/2) or coop (kinds 3/4) on map `map`. */
// 0x020a8398
s8 Building_CountAnimalsOnMap(int map, BOOL big) {
    s8 n = 0;
    int i;
    if (big) {
        for (i = 0; i < 0x1c; i++) {
            AnimalObj obj;
            AnimalRef_Init(&obj, i + 0x37);
            if (AnimalRef_GetKind(&obj) == 1 || AnimalRef_GetKind(&obj) == 2) {
                if (map == g_GameData->entityPos[(u32)(i + 0x37)].map) {
                    n++;
                }
            }
            AnimalRef_Destroy(&obj);
        }
    } else {
        for (i = 0; i < 0x1c; i++) {
            AnimalObj obj;
            AnimalRef_Init(&obj, i + 0x37);
            if (AnimalRef_GetKind(&obj) == 3 || AnimalRef_GetKind(&obj) == 4) {
                if (map == g_GameData->entityPos[(u32)(i + 0x37)].map) {
                    n++;
                }
            }
            AnimalRef_Destroy(&obj);
        }
    }
    return n;
}

/* Number of buildings: 0 all, 1 barns, 2 coops. */
// 0x020a84a0
s8 Building_Count(int type) {
    s8 n = 0;
    for (int id = 0x41; id < 0x48; id++) {
        FarmBuildingRec *b = &Buildings()[id - 0x41];
        switch (type) {
        case 0:
            if (b->type != 0xff) {
                n++;
            }
            break;
        case 1:
            if (b->type == 1) {
                n++;
            }
            break;
        case 2:
            if (b->type == 2) {
                n++;
            }
            break;
        }
    }
    return n;
}

/* The coops are full (4 places each; incubating eggs count). */
// 0x020a8540
BOOL Building_CoopsFull(void) {
    int n = 0;
    for (int id = 0x37; id < 0x53; id++) {
        AnimalObj obj;
        AnimalRef_Init(&obj, id);
        int kind = AnimalRef_GetKind(&obj);
        switch (kind) {
        case 3:
        case 4:
            n++;
            break;
        }
        AnimalRef_Destroy(&obj);
    }
    for (int id = 0x41; id < 0x48; id++) {
        if (Barn_IsBusy(id, 2)) {
            n++;
        }
    }
    return n >= Building_Count(2) * 4;
}

/* The barns are full (4 places each; pregnant animals count twice). */
// 0x020a85cc
BOOL Building_BarnsFull(void) {
    int n = 0;
    for (int id = 0x37; id < 0x53; id++) {
        AnimalObj obj;
        AnimalRef_Init(&obj, id);
        int kind = AnimalRef_GetKind(&obj);
        switch (kind) {
        case 1:
        case 2:
            if (obj.Data()->vfunc14()) {
                n += 2;
            } else {
                n += 1;
            }
            break;
        }
        AnimalRef_Destroy(&obj);
    }
    return n >= Building_Count(1) * 4;
}

/* Places the map objects (doors) of all buildings and lots. */
// 0x020a8650
void Building_PlaceAll(void) {
    for (int id = 0x41; id < 0x48; id++) {
        u32 idx = id - 0x41;
        FarmBuildingRec *b = &Buildings()[idx];
        int px = b->x << 4;
        int py = b->y << 4;
        int shown = b->flag0;
        int coop = b->flag1;
        if (b->type != 0xff) {
            Warp_PlaceFarmBuildingDoor(id);
            shown = 1;
            coop = b->type == 1 ? 0 : 1;
        }
        if (shown) {
            if (!coop) {
                MapArea_SetFarmArea(idx, px + 8, py + 0x50, px + 0x18, py + 0x60);
            } else {
                MapArea_SetFarmArea2(idx, px + 8, py + 0x50, px + 0x18, py + 0x60);
            }
        } else {
            MapArea_SetFarmArea(idx, 0, 0, 0, 0);
            MapArea_SetFarmArea2(idx, 0, 0, 0, 0);
            Warp_MoveTo(1, idx + 6, 0, 0);
        }
    }
}

/* No item. */
// 0x020a876c
BOOL Item_IsNone(const Item *item) {
    return item->id == -1;
}

/* Same item id and variant. */
// 0x020a8784
BOOL Item_Equals(const Item *a, const Item *b) {
    return a->id == b->id && a->variant == b->variant;
}

/* Item text from cons_msg group 0 block 9 (NULL for no item). */
// 0x020a87a8
const char *Item_GetNameStr(const Item *item) {
    ConsMsgObj msg;
    ConsMsg_LoadBlock(&msg, 0, 9);
    if (item->id != -1) {
        return ConsMsg_Get(&msg, item->id);
    }
    return NULL;
}

/* Item kind (tbl_Items flagA), -1 for no item. */
// 0x020a8820
int Item_GetKind(const Item *item) {
    if (item->id == -1) {
        return -1;
    }
    return s_ItemTable[item->id].flagA;
}

// 0x020a8848
BOOL Item_IsCursed(const Item *item) {
    if (item->id != -1) {
        switch (item->id) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            if (item->variant == 6) {
                return TRUE;
            }
            break;
        case 0x130:
        case 0x131:
        case 0x132:
        case 0x133:
        case 0x134:
        case 0x135:
        case 0x136:
        case 0x137:
        case 0x138:
            if (item->variant == 0) {
                return TRUE;
            }
            break;
        }
        return FALSE;
    }
    return FALSE;
}

// 0x020a8924
BOOL Item_FitsRucksack(const Item *item) {
    switch (item->id) {
    case 0x188:
    case 0x18c:
    case 0x190:
    case 0x191:
    case 0x192:
    case 0x193:
    case 0x194:
    case 0x195:
        return FALSE;
    }
    return TRUE;
}

// 0x020a8980
BOOL Item_FitsFridge(const Item *item) {
    if (Item_FitsRucksack(item)) {
        if (Item_IsNone(item)) {
            return TRUE;
        }
        if (Item_GetKind(item) == 1) {
            return !Item_FitsShelf(item);
        }
    }
    return FALSE;
}

// 0x020a89d8
BOOL Item_FitsToolBox(const Item *item) {
    if (Item_FitsRucksack(item)) {
        if (Item_IsNone(item)) {
            return TRUE;
        }
        return Item_GetKind(item) == 0;
    }
    return FALSE;
}

// 0x020a8a20
BOOL Item_FitsShelf(const Item *item) {
    if (Item_FitsRucksack(item)) {
        if (Item_IsNone(item)) {
            return TRUE;
        }
        if (Item_GetKind(item) == 1) {
            switch (item->id) {
            case 0xf:
            case 0x10:
            case 0x11:
            case 0x12:
            case 0x13:
            case 0x14:
            case 0x15:
            case 0x16:
            case 0x17:
            case 0x18:
            case 0x19:
            case 0x1a:
            case 0x1b:
            case 0x1c:
            case 0x1d:
            case 0x1e:
            case 0x1f:
            case 0x20:
            case 0x21:
            case 0x22:
            case 0x23:
            case 0x24:
            case 0x25:
            case 0x26:
            case 0x27:
            case 0x28:
            case 0x29:
            case 0x2a:
            case 0x2b:
            case 0x2c:
            case 0x2d:
            case 0x2e:
            case 0x2f:
            case 0x30:
            case 0x34:
            case 0x35:
            case 0x36:
            case 0x37:
            case 0x38:
            case 0x39:
            case 0x3a:
            case 0x3b:
            case 0x3c:
            case 0x3d:
            case 0x3e:
            case 0x3f:
            case 0x40:
            case 0x41:
            case 0x42:
            case 0x43:
            case 0x44:
            case 0x45:
            case 0x46:
            case 0x47:
            case 0x48:
            case 0x49:
            case 0x4a:
            case 0x4b:
            case 0x4c:
            case 0x4d:
            case 0x4e:
            case 0x4f:
            case 0x50:
            case 0xf2:
            case 0xf3:
            case 0xf4:
            case 0xf5:
            case 0xf6:
            case 0x182:
            case 0x183:
            case 0x184:
            case 0x185:
            case 0x186:
            case 0x187:
            case 0x189:
            case 0x18a:
            case 0x18b:
            case 0x18c:
            case 0x18d:
            case 0x18e:
            case 0x18f:
                return TRUE;
            }
        }
    }
    return FALSE;
}

// 0x020a8c98
BOOL Item_FitsBeautyBox(const Item *item) {
    if (Item_FitsRucksack(item)) {
        if (Item_IsNone(item)) {
            return TRUE;
        }
        return Item_GetKind(item) == 2;
    }
    return FALSE;
}

// 0x020a8ce0
BOOL Script_ReturnTrue(void) {
    return TRUE;
}

}  // extern "C"
