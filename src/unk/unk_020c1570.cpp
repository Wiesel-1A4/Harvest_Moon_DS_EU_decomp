/*
 * Map icons (g_MapIcons: sprites shown on the field maps, e.g. by Field_InitScene's tiles and the
 * maker/map code through MapIcons_Spawn) and the carpenter's work orders (GameData+0x783C): placing
 * an order (WorkOrder_Place), starting it (WorkOrder_Start), the carpenter's route / position while
 * working (WorkOrder_SelectCarpenterRoute, WorkOrder_PlaceCarpenter) and the script run when talking to him (WorkOrder_RunTalkScript).
 */
#include "game/BuildOrder.h"
#include "game/GameClock.h"

extern "C" {

extern GameData *g_GameData;
extern char g_SpriteGfxCache[];  /* SpriteGfxCache */
extern char g_SpriteMgr[];  /* OAM builder */
void UiPos_SetShown(void *pos, int show);
int GameVar_Get(int id);
BOOL Barn_FindFreeSlot(int *out);
BOOL WorkOrder_IsPending(void);
EntityPos *Entity_GetPosConst(Entity *self);
void Entity_SetPixelX(Entity *self, int x);
void Entity_SetPixelY(Entity *self, int y);
void Entity_SetMap(Entity *self, int map);
void Entity_LoadCharGfx(Entity *self, int a);
void Entity_SetDir(Entity *self, int dir);
void Entity_SetAnimSetDir(Entity *self, int a, int dir);
void Entity_SetObjPriority(Entity *self, int value);
BOOL SpriteGfx_Release(void *cache, int kind, int id, BOOL mainScreen);
void SpriteMgr_Add(void *mgr, int layer, int prio, void *sprite, int flag);
void SpriteAnim_TickOnce(MapSpriteAnim *anim);
void SpriteAnim_InitItemBreak(int id, MapSpriteAnim *anim, BOOL mainScreen);
u16 *SpriteGfx_GetItemBreak(int id, BOOL mainScreen);
void ScriptMgr_RunScript(ScriptRunner *self, int index, int a0, int a1, int a2, int a3, int a4, int a5, int a6);

// 0x020c1570
void MapIcons_Init(MapIcons *self, Map *map) {
    int i;

    self->map = map;
    self->subMap = NULL;
    for (i = 0; i < 32; i++) {
        MapIcon *icon = &self->icons[i];
        icon->kind = 0x19;
        icon->sprite.height = 0;
    }
}

// 0x020c15a4
BOOL MapIcons_Update(MapIcons *self) {
    int i;

    for (i = 0; i < 32; i++) {
        MapIcon *icon = &self->icons[i];
        if (icon->kind != 0x19) {
            if (icon->sprite.anim.timer == 0) {
                if (icon->map == self->map->id) {
                    SpriteGfx_Release(g_SpriteGfxCache, 4, icon->kind, 1);
                }
                if (self->subMap != NULL && icon->map == self->subMap->id) {
                    SpriteGfx_Release(g_SpriteGfxCache, 4, icon->kind, 0);
                }
                icon->kind = 0x19;
            } else {
                SpriteAnim_TickOnce(&icon->sprite.anim);
            }
        }
    }
    return TRUE;
}

// 0x020c1660
void MapIcons_Draw(MapIcons *self, Map *map) {
    int id = map->id;
    int i;

    for (i = 0; i < 32; i++) {
        MapIcon *icon = &self->icons[i];
        if (icon->kind != 0x19 && icon->map == id) {
            SpriteMgr_Add(g_SpriteMgr, 3, 0, &icon->sprite, 0);
        }
    }
}

// 0x020c16c4
void MapIcons_Spawn(MapIcons *self, int map, int kind, f32 x, f32 y) {
    BOOL onMain;
    BOOL onSub;
    int i;

    if ((u32)kind >= 0x18) {
        return;
    }
    onMain = FALSE;
    onSub = FALSE;
    if (self->map->id == map) {
        onMain = TRUE;
    }
    if (self->subMap != NULL && self->subMap->id == map) {
        onSub = TRUE;
    }
    if (!onMain && !onSub) {
        return;
    }
    {
        GameClockObj clock;
        if (clock->GetSeason() == 3 && kind >= 4 && kind < 0xe) {
            kind += 10;
        }
    }
    for (i = 0; i < 32; i++) {
        MapIcon *icon = &self->icons[i];
        if (icon->kind == 0x19) {
            icon->kind = kind;
            icon->map = map;
            if (onMain) {
                SpriteAnim_InitItemBreak(kind, &icon->sprite.anim, 1);
            }
            if (onSub) {
                SpriteAnim_InitItemBreak(kind, &icon->sprite.anim, 0);
            }
            icon->sprite.objPriority = 3;
            icon->sprite.x = x;
            icon->sprite.y = y;
            return;
        }
    }
}

// 0x020c17e8
void MapIcons_ReloadGfx(MapIcons *self) {
    Map *sub = self->subMap;
    Map *map = self->map;
    int subId = sub != NULL ? sub->id : -1;
    int id = map->id;
    int i;

    for (i = 0; i < 32; i++) {
        MapIcon *icon = &self->icons[i];
        if (icon->kind != 0x19) {
            if (icon->map == id) {
                SpriteGfx_GetItemBreak(icon->kind, 1);
            } else if (icon->map != subId) {
                SpriteGfx_Release(g_SpriteGfxCache, 4, icon->kind, 1);
            }
        }
    }
}

// 0x020c1874
void MapIcons_SetSubMap(MapIcons *self, Map *map) {
    int id;
    int i;

    self->subMap = map;
    id = map->id;
    for (i = 0; i < 32; i++) {
        MapIcon *icon = &self->icons[i];
        if (icon->kind != 0x19 && icon->map == id) {
            SpriteGfx_GetItemBreak(icon->kind, 0);
        }
    }
}

// 0x020c18c0
void MapIcons_ClearSubMap(MapIcons *self) {
    int id;
    int i;

    self->subMap = NULL;
    id = self->map->id;
    for (i = 0; i < 32; i++) {
        MapIcon *icon = &self->icons[i];
        if (icon->kind != 0x19 && icon->map != id) {
            icon->kind = 0x19;
        }
    }
}

// 0x020c1900
void WorkOrder_Place(int order, u16 variant) {
    if (WorkOrder_IsPending()) {
        return;
    }
    if ((u32)(order - 8) <= 1) {
        int target;
        Barn_FindFreeSlot(&target);
        GD_ORDER(g_GameData)->target = target;
    }
    GD_ORDER(g_GameData)->pending = order;
    GD_ORDER(g_GameData)->variant = variant;
    GD_ORDER(g_GameData)->kind = -1;
}

// 0x020c1974
BOOL WorkOrder_IsPending(void) {
    BOOL res = FALSE;
    s8 pending = GD_ORDER(g_GameData)->pending;
    if (pending != -1 && pending != 0) {
        res = TRUE;
    }
    return res;
}

// 0x020c19a0
BOOL WorkOrder_Start(void) {
    if (!WorkOrder_IsPending()) {
        return FALSE;
    }
    GD_ORDER(g_GameData)->kind = GD_ORDER(g_GameData)->pending;
    return TRUE;
}

// 0x020c19dc
BOOL WorkOrder_SelectCarpenterRoute(NpcSchedule *sched) {
    const ScheduleVariant *v;

    if (GameVar_Get(0x83) <= 1) {
        return FALSE;
    }
    switch (GD_ORDER(g_GameData)->kind) {
    case 1:
        v = &sched->table[1];
        break;
    case 2:
        v = &sched->table[2];
        break;
    case 3:
        v = &sched->table[3];
        break;
    case 4:
        v = &sched->table[4];
        break;
    case 5:
        v = &sched->table[5];
        break;
    case 6:
        v = &sched->table[6];
        break;
    case 7:
        v = &sched->table[7];
        break;
    case 8:
        v = &sched->table[8];
        break;
    case 9:
        v = &sched->table[9];
        break;
    case 10:
        v = &sched->table[10];
        break;
    case 11:
        v = &sched->table[11];
        break;
    case 12:
        v = &sched->table[12];
        break;
    case 13:
        v = &sched->table[13];
        break;
    case 14:
        v = &sched->table[14];
        break;
    case 15:
        v = &sched->table[15];
        break;
    case 16:
        v = &sched->table[16];
        break;
    case 17:
        v = &sched->table[17];
        break;
    case 18:
        v = &sched->table[18];
        break;
    default:
        return FALSE;
    }
    sched->route = v->route;
    sched->routePos = 0;
    sched->routeLen = v->nRoute;
    sched->unkC[0] = 0;
    sched->unkC[1] = ROUTE_MOVES(sched)->count;
    return TRUE;
}

// 0x020c1b84
void WorkOrder_RunTalkScript(BuildScene *scene) {
    if (GD_ORDER(g_GameData)->kind == -1) {
        return;
    }
    switch (GD_ORDER(g_GameData)->kind) {
    case 1:
        ScriptMgr_RunScript(&scene->runner, 0x28b, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 2:
        ScriptMgr_RunScript(&scene->runner, 0x28c, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 3:
        ScriptMgr_RunScript(&scene->runner, 0x28e, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 4:
        ScriptMgr_RunScript(&scene->runner, 0x28f, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 5:
        ScriptMgr_RunScript(&scene->runner, 0x290, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 6:
        ScriptMgr_RunScript(&scene->runner, 0x291, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 7:
        ScriptMgr_RunScript(&scene->runner, 0x292, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 8:
        ScriptMgr_RunScript(&scene->runner, 0x293, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 9:
        ScriptMgr_RunScript(&scene->runner, 0x294, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 10:
        ScriptMgr_RunScript(&scene->runner, 0x295, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 11:
        ScriptMgr_RunScript(&scene->runner, 0x296, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 12:
        ScriptMgr_RunScript(&scene->runner, 0x297, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 13:
        ScriptMgr_RunScript(&scene->runner, 0x298, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 14:
        ScriptMgr_RunScript(&scene->runner, 0x299, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 15:
        ScriptMgr_RunScript(&scene->runner, 0x29a, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 16:
        ScriptMgr_RunScript(&scene->runner, 0x36a, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 17:
        ScriptMgr_RunScript(&scene->runner, 0x28d, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 18:
        ScriptMgr_RunScript(&scene->runner, 0x29b, 0, 0, 0, 0, 0, 0, 0);
        break;
    }
    GD_ORDER(g_GameData)->pending = -1;
}

// 0x020c1f4c
BOOL WorkOrder_PlaceCarpenter(HumanNpc *npc) {
    int map;
    int x;
    int y;
    NpcSchedule *sched;
    GameData *gd;

    if (GameVar_Get(0x83) <= 1 || GameVar_Get(0x83) > 3) {
        return FALSE;
    }
    gd = g_GameData;
    sched = npc->schedule;
    switch (GD_ORDER(gd)->kind) {
    case 1:
        if (gd->sub7808.unk4 == 0) {
            return FALSE;
        }
        x = 0x1c2;
        map = -1;
        y = 0x21a;
        break;
    case 2:
        if (gd->sub7808.unk4 == 0) {
            return FALSE;
        }
        x = 0x1f4;
        y = 0x21a;
        map = -1;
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
    case 7:
        if (!gd->unk61EC[11].unk0_4) {
            return FALSE;
        }
        map = 0x32;
        x = 0x1c6;
        y = 0x82;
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
    Entity_SetMap(npc, map);
    sched->unkC[0] = 0;
    sched->unkC[1] = ROUTE_MOVES(sched)->count;
    if (CUR_STEP(sched)->x == -0x80 && CUR_STEP(sched)->y == -0x80) {
        CUR_STEP(sched)->x = x;
        CUR_STEP(sched)->y = y;
    }
    Entity_SetPixelX(npc, CUR_STEP(sched)->x);
    Entity_SetPixelY(npc, CUR_STEP(sched)->y);
    if (CUR_STEP(sched)->dir == 4) {
        Entity_SetDir(npc, 2);
    } else {
        Entity_SetDir(npc, CUR_STEP(sched)->dir);
    }
    if (map == g_GameData->entityPos[0].map) {
        Entity_LoadCharGfx(npc, 1);
        UiPos_SetShown(&npc->x, 1);
        Entity_SetAnimSetDir(npc, 1, Entity_GetPosConst(npc)->dir);
        Entity_SetObjPriority(npc, 3);
        npc->unk1D = 2;
    }
    sched->unk14 = 0;
    return TRUE;
}

}  // extern "C"

/* The map icons object (.bss); MapSprite's inline constructor makes the TU's static initialiser
   __sinit_02147ba8 (.init, pointer in .ctor) [DP2]. */
extern "C" {
MapIcons g_MapIcons;
}