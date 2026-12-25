/*
 * Carpenter work orders, part 2: the placement cursor of the build screen (g_BuildCursor, moved
 * with the keys / touch screen by BuildCursor_Update, read back by BuildCursor_GetBuilding..BuildCursor_GetResult), the
 * carpenter's position on the order's site (WorkOrder_PlaceCarpenterOnSite) and carrying out / finishing an order
 * (WorkOrder_Execute).
 */
#include "game/BuildOrder.h"

extern "C" {

extern const BuildSize s_BuildingSize[];
extern const BuildLot s_FarmFixedLots[];  /* lot rectangles (Building_GetHouseLevel() + 5 entries used) */
extern const s8 s_OrderBuilding[];        /* building id per order kind */
extern GameData *g_GameData;
extern u8 g_TouchFlags;   /* touch flags (bit 3: new touch) */
extern u16 g_KeysPressed;  /* keys pressed this frame */
extern u16 g_TouchY;  /* touch y */
extern u16 g_KeysRepeated;  /* keys repeated */
extern u16 g_TouchX;  /* touch x */
extern BuildCursor g_BuildCursor;
void UiPos_SetShown(void *pos, int show);
int GameVar_Get(int id);
void Building_Place(int x, int y, int id, int variant);
void Building_Finish(int id);
void Building_Destroy(int id);
void Building_ClearSite(int id);
int Building_FindAt(int x, int y);
BOOL Building_Overlaps(int x, int y, int w, int h);
int Building_GetHouseLevel(void);
void Building_SetPendingHouseLevel(u32 v);
void Building_ApplyHouseLevel(void);
void Barn_Build(int id, int type, int state, int x, int y);
void Barn_Rebuild(int id);
void Barn_Remove(int id);
void Barn_Demolish(int id);
int Barn_FindAt(int x, int y);
BOOL Barn_Overlaps(int x, int y, int w, int h);
int Field_CheckBuildArea(int x, int y, int size);
BOOL BuildCursor_HitsReservedArea(int x, int y);
int BuildOrder_GetBuilding(int order);
void FarmAnimal_ListMoveOutOfArea(void *self, int x0, int y0, int x1, int y1);
EntityPos *Entity_GetPosConst(Entity *self);
void Entity_SetTileX(Entity *self, int x);
void Entity_SetTileY(Entity *self, int y);
void Entity_SetTilePos(Entity *self, int x, int y);
void Entity_SetDir(Entity *self, int dir);
void Entity_SetAnimSetDir(Entity *self, int a, int dir);
void Entity_SetObjPriority(Entity *self, int value);
void Map_Reload(Map *map);
void HumanNpc_PlaceOnRoute(HumanNpc *self, void *scene);
Map *FieldScene_GetMap(void *scene, int which);
HumanNpcList *FieldScene_GetNpcs(void *scene);
Entity *FieldScene_GetEntity(void *scene, int which);

// 0x020c243c
void BuildCursor_Init(void) {
    GameData *gd = g_GameData;
    BuildOrder *order = GD_ORDER(gd);

    switch (order->kind) {
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 17:
        g_BuildCursor.building = s_OrderBuilding[order->kind];
        break;
    default:
        g_BuildCursor.building = 0xff;
        break;
    }
    g_BuildCursor.variant = order->variant;
    g_BuildCursor.x = 0;
    g_BuildCursor.y = 0x10;
    g_BuildCursor.w = s_BuildingSize[g_BuildCursor.building].w << 4;
    g_BuildCursor.h = (s_BuildingSize[g_BuildCursor.building].h + 1) << 4;
    g_BuildCursor.result = 0;
}

// 0x020c2508
void BuildCursor_Update(void *scene, Map *map, int *scrollX, int *scrollY) {
    s16 x = g_BuildCursor.x;
    s16 y = g_BuildCursor.y;
    s16 right = x + g_BuildCursor.w;
    s16 bottom = y + g_BuildCursor.h;
    u16 keys = g_KeysPressed | g_KeysRepeated;

    if (keys & 0x40) {
        y -= 0x10;
        bottom -= 0x10;
        if (y < 0x10) {
            *scrollY -= 0x1000;
            bottom += 0x10;
            y = 0x10;
            if (*scrollY < 0x6000) {
                *scrollY += 0x1000;
            }
        }
    }
    if (keys & 0x10) {
        right += 0x10;
        x += 0x10;
        if (right > 0x100) {
            x -= 0x10;
            *scrollX += 0x1000;
            if (*scrollX > (map->width << 11) - 0x8000) {
                *scrollX -= 0x1000;
            }
        }
    }
    if (keys & 0x80) {
        bottom += 0x10;
        y += 0x10;
        if (bottom > 0xd0) {
            y -= 0x10;
            *scrollY += 0x1000;
            if (*scrollY > (map->height << 11) - 0x6000) {
                *scrollY -= 0x1000;
            }
        }
    }
    if (keys & 0x20) {
        x -= 0x10;
        if (x < 0) {
            *scrollX -= 0x1000;
            x = 0;
            if (*scrollX < 0x8000) {
                *scrollX += 0x1000;
            }
        }
    }
    if ((g_TouchFlags & 8) && keys == 0) {
        if (GD_ORDER(g_GameData)->kind == 0x12) {
            int tx = (g_TouchX + (*scrollX >> 8) - 0x80) >> 4;
            int ty = (g_TouchY + (*scrollY >> 8) - 0x60) >> 4;
            int building;

            g_BuildCursor.building = 0xff;
            g_BuildCursor.target = -1;
            building = Building_FindAt(tx, ty);
            if (building != 0xff) {
                g_BuildCursor.building = building;
                if (building == 0xf) {
                    g_BuildCursor.result = 5;
                } else {
                    g_BuildCursor.result = 4;
                }
            } else {
                int target = Barn_FindAt(tx, ty);
                if (target != -1) {
                    g_BuildCursor.target = target;
                    g_BuildCursor.result = 4;
                } else if (BuildCursor_HitsReservedArea(tx, ty)) {
                    g_BuildCursor.result = 1;
                } else {
                    g_BuildCursor.result = 2;
                }
            }
        } else {
            int w;
            int h;

            switch (GD_ORDER(g_GameData)->kind) {
            case 8:
                w = 0x50;
                h = 0x60;
                break;
            case 9:
                w = 0x60;
                h = 0x60;
                break;
            case 10:
                w = 0x40;
                h = 0x50;
                break;
            case 11:
                w = 0x40;
                h = 0x50;
                break;
            case 12:
                w = 0x40;
                h = 0x50;
                break;
            case 13:
                w = 0x40;
                h = 0x50;
                break;
            case 14:
                w = 0x40;
                h = 0x50;
                break;
            case 15:
                w = 0x40;
                h = 0x50;
                break;
            case 17:
                w = 0x30;
                h = 0x40;
                break;
            default:
                return;
            }
            x = (g_TouchX & ~0xf) - ((w / 2) & ~0xf);
            y = (g_TouchY & ~0xf) - ((h / 2) & ~0xf);
            if (x < 0 || x + w > 0x100 || y < 0 || y + h > 0xc0) {
                x = g_BuildCursor.x;
                y = g_BuildCursor.y;
            }
        }
    }
    g_BuildCursor.x = x;
    g_BuildCursor.y = y;
    if ((g_KeysPressed & 1) && GD_ORDER(g_GameData)->kind != 0x12) {
        int tx = (x + (*scrollX >> 8) - 0x80) >> 4;
        int ty = (y + (*scrollY >> 8) - 0x60) >> 4;
        int w = s_BuildingSize[g_BuildCursor.building].w;
        int h = s_BuildingSize[g_BuildCursor.building].h;

        g_BuildCursor.tileX = tx;
        g_BuildCursor.tileY = ty;
        if (Building_Overlaps(tx, ty, w, h)) {
            g_BuildCursor.result = 1;
        } else if (Barn_Overlaps(tx, ty, w, h)) {
            g_BuildCursor.result = 1;
        } else {
            switch (Field_CheckBuildArea(tx, ty, g_BuildCursor.building)) {
            case 0:
            default:
                g_BuildCursor.result = 2;
                break;
            case 1:
                g_BuildCursor.result = 3;
                break;
            case 2:
                g_BuildCursor.result = 4;
                break;
            }
        }
    }
    if (g_KeysPressed & 2) {
        g_BuildCursor.result = 6;
    }
}

// 0x020c2a10
BOOL WorkOrder_PlaceCarpenterOnSite(HumanNpc *npc) {
    int map;
    int x;
    int y;
    GameData *gd = g_GameData;

    if (GameVar_Get(0x83) < 1 || GameVar_Get(0x83) > 3) {
        return FALSE;
    }
    switch (GD_ORDER(gd)->kind) {
    case 1:
        if (gd->sub7808.unk4 == 0) {
            return FALSE;
        }
        x = 0x1c2;
        map = 1;
        y = 0x21a;
        break;
    case 2:
        if (gd->sub7808.unk4 == 0) {
            return FALSE;
        }
        x = 0x1f4;
        y = 0x21a;
        map = 1;
        break;
    case 3:
        if (!gd->unk61EC[7].unk0_4) {
            return FALSE;
        }
        map = 0x30;
        x = 0x168;
        y = 0x60;
        break;
    case 4:
        if (!gd->unk61EC[8].unk0_4) {
            return FALSE;
        }
        map = 0x30;
        x = 0x1d0;
        y = 0x58;
        break;
    case 5:
        if (!gd->unk61EC[9].unk0_4) {
            return FALSE;
        }
        map = 0x30;
        x = 0x1c6;
        y = 0x82;
        break;
    case 6:
        if (!gd->unk61EC[10].unk0_4) {
            return FALSE;
        }
        map = 0x31;
        x = 0xec;
        y = 0x7c;
        break;
    case 7:
        if (!gd->unk61EC[11].unk0_4) {
            return FALSE;
        }
        map = 0x32;
        x = 0xec;
        y = 0x7c;
        break;
    case 8:
        map = 1;
        x = (FARM_REC(gd, GD_ORDER(gd)->target)->x + 4) << 4;
        y = ((FARM_REC(gd, GD_ORDER(gd)->target)->y + 6) << 4) - 8;
        break;
    case 9:
        map = 1;
        x = (FARM_REC(gd, GD_ORDER(gd)->target)->x + 5) << 4;
        y = ((FARM_REC(gd, GD_ORDER(gd)->target)->y + 6) << 4) - 8;
        break;
    case 10:
        map = 1;
        x = (gd->unk61EC[0].pos.x + 3) << 4;
        y = ((gd->unk61EC[0].pos.y + 5) << 4) - 8;
        break;
    case 11:
        map = 1;
        x = (gd->unk61EC[4].pos.x + 3) << 4;
        y = ((gd->unk61EC[4].pos.y + 5) << 4) - 8;
        break;
    case 12:
        map = 1;
        x = (gd->unk61EC[5].pos.x + 3) << 4;
        y = ((gd->unk61EC[5].pos.y + 5) << 4) - 8;
        break;
    case 13:
        map = 1;
        x = (gd->unk61EC[1].pos.x + 3) << 4;
        y = ((gd->unk61EC[1].pos.y + 5) << 4) - 8;
        break;
    case 14:
        map = 1;
        x = (gd->unk61EC[2].pos.x + 3) << 4;
        y = ((gd->unk61EC[2].pos.y + 5) << 4) - 8;
        break;
    case 15:
        map = 1;
        x = (gd->unk61EC[3].pos.x + 3) << 4;
        y = ((gd->unk61EC[3].pos.y + 5) << 4) - 8;
        break;
    case 16:
        map = 5;
        x = 0xb0;
        y = 0x70;
        break;
    case 17:
        map = 1;
        x = (gd->unk61EC[12].pos.x + 2) << 4;
        y = ((gd->unk61EC[12].pos.y + 4) << 4) - 8;
        break;
    case 18:
        x = 0;
        y = x;
        map = 1;
        break;
    default:
        return FALSE;
    }
    Entity_SetTileX(npc, x);
    Entity_SetTileY(npc, y);
    Entity_SetDir(npc, 2);
    UiPos_SetShown(&npc->x, 1);
    Entity_SetAnimSetDir(npc, 3, Entity_GetPosConst(npc)->dir);
    Entity_SetObjPriority(npc, 3);
    npc->unk1D = 2;
    g_GameData->entityPos[0x2f].map = map;
    return TRUE;
}

// 0x020c2de4
void WorkOrder_Execute(int mode, void *scene) {
    GameData *gd = g_GameData;
    int kind = GD_ORDER(gd)->kind;
    int building = BuildOrder_GetBuilding(kind);

    switch (mode) {
    case 0: {
        int map;
        int x0 = g_BuildCursor.tileX;
        int y0 = g_BuildCursor.tileY;
        int variant = GD_ORDER(gd)->variant;
        int x1 = x0;
        int y1 = y0;

        switch (kind) {
        case 8:
        case 9:
            Barn_Build(GD_ORDER(gd)->target, building, variant, x0, y0);
            map = 1;
            x1 = x0 + s_BuildingSize[building].w - 1;
            y1 = y0 + s_BuildingSize[building].h - 1;
            break;
        case 1:
            Building_SetPendingHouseLevel(1);
            map = 1;
            x0 = 0x16;
            y0 = 0x1c;
            x1 = 0x1e;
            y1 = 0x20;
            break;
        case 2:
            Building_SetPendingHouseLevel(2);
            map = 1;
            x0 = 0x16;
            y0 = 0x1c;
            x1 = 0x22;
            y1 = 0x20;
            break;
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            Building_Place(0, 0, building, variant);
            map = 0x30;
            break;
        case 16:
            Building_Place(0, 0, building, variant);
            map = 5;
            break;
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 17:
            Building_Place(x0, y0, building, variant);
            map = 1;
            x1 = x0 + s_BuildingSize[building].w - 1;
            y1 = y0 + s_BuildingSize[building].h - 1;
            break;
        case 18:
            GD_ORDER(gd)->building = g_BuildCursor.building;
            GD_ORDER(gd)->target = g_BuildCursor.target;
            if (g_BuildCursor.building != 0xff) {
                Building_Destroy(g_BuildCursor.building);
            } else {
                Barn_Remove(g_BuildCursor.target);
            }
            map = 1;
            break;
        }
        g_GameData->entityPos[0x2f].map = map;
        FarmAnimal_ListMoveOutOfArea((u8 *)scene + 0x35c8, x0, y0, x1, y1);
        if (FieldScene_GetEntity(scene, 0x34)->GetMap() == 1) {
            Entity_SetTilePos(FieldScene_GetEntity(scene, 0x34), 0x290, 0x218);
        }
        if (FieldScene_GetEntity(scene, 0x35)->GetMap() == 1) {
            Entity_SetTilePos(FieldScene_GetEntity(scene, 0x35), 0x290, 0x218);
        }
        if (FieldScene_GetEntity(scene, 0x36)->GetMap() == 1) {
            Entity_SetTilePos(FieldScene_GetEntity(scene, 0x36), 0x290, 0x218);
        }
        Map_Reload(FieldScene_GetMap(scene, 1));
        break;
    }
    case 1: {
        int built = GD_ORDER(gd)->building;
        int target = GD_ORDER(gd)->target;

        switch (kind) {
        case 8:
        case 9:
            Barn_Rebuild(target);
            break;
        case 1:
        case 2:
            Building_ApplyHouseLevel();
            break;
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
            Building_Finish(building);
            break;
        case 18:
            if (built != 0xff) {
                Building_ClearSite(built);
            } else {
                Barn_Demolish(target);
            }
            break;
        }
        GD_ORDER(gd)->kind = -1;
        HumanNpc_PlaceOnRoute(FieldScene_GetNpcs(scene)->npc[0x2f], scene);
        Map_Reload(FieldScene_GetMap(scene, 1));
        break;
    }
    case 2:
        GD_ORDER(gd)->kind = -1;
        break;
    }
}

// 0x020c31d0
BOOL BuildCursor_HitsReservedArea(int x, int y) {
    int n = Building_GetHouseLevel() + 5;
    int i;

    for (i = 0; i < n; i++) {
        if (s_FarmFixedLots[i].x0 <= x && x < s_FarmFixedLots[i].x1 && s_FarmFixedLots[i].y0 <= y &&
            y < s_FarmFixedLots[i].y1) {
            return TRUE;
        }
    }
    return FALSE;
}

// 0x020c3248
int BuildCursor_GetBuilding(void) {
    return g_BuildCursor.building;
}

// 0x020c3258
int BuildCursor_GetVariant(void) {
    return g_BuildCursor.variant;
}

// 0x020c3268
int BuildCursor_GetX(void) {
    return g_BuildCursor.x;
}

// 0x020c3278
int BuildCursor_GetY(void) {
    return g_BuildCursor.y;
}

// 0x020c3288
int BuildCursor_GetResult(void) {
    return g_BuildCursor.result;
}

// 0x020c3298
void BuildCursor_ClearResult(void) {
    g_BuildCursor.result = 0;
}

// 0x020c32ac
int BuildOrder_GetBuilding(int order) {
    return s_OrderBuilding[order];
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
#pragma explicit_zero_data on
extern const u32 s_FarmFixedLots[] = {
    0x21141c0f, 0x212d1c28, 0x21241f22, 0x240e1f0a, 0x211b1b16, 0x211f1b16, 0x21221b16,
};
extern const u32 s_OrderBuilding[] = {
    0x0affffff, 0x0e0d0c0b, 0x07030102, 0x06050408, 0x00ff0f09, 0x00000000, 0x00000004, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000003, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000002, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000006, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000005, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000002, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000004, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000003, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000,
};
u32 g_BuildCursor[7];
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
