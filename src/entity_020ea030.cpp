// Map entity base classes (include/game/human_npc.h): Entity (0x40 bytes: id, position and a
// sprite at 0x10) and MovingEntity (second sprite at 0x40: an icon shown above the entity for a
// while). Position setters keep GameData::entityPos[id] and the sprite position in sync unless
// the entity is detached (unkA); the animation of a sprite is `unk3C << 2 | direction`.
#include "game/GameData.h"
#include "game/human_npc.h"
#include "game/map.h"

u32 Pedometer_AddSteps(int steps);

/*
 * Unreferenced .data words at the start of the TU, {(int)0xFFFF0000, 0, 2, 4}: const-ref
 * temporaries of an unused static function (code dropped by mwcc, globals_data.md [DP]).
 */
static void TuRef(const int &v);
static void Unused() {
    TuRef(2);
    TuRef(0);
    TuRef((int)0xFFFF0000);
    TuRef(4);
}

extern "C" {

extern void *s_HeadSignCells;
extern void *data_0218b594[];  /* defined at the end of the file */
extern void *data_0218b5b8[];  /* defined at the end of the file */
extern GameData *g_GameData;
extern char g_SpriteMgr[];
void UiPos_SetShown(MapSprite *sprite, int show);
void _ZdlPv(void *p);
int MapSprite_GetBaseY(void *sprite);
MapObj *FieldScene_GetMap(void *scene, int which);
void SpriteMgr_Add(void *mgr, int layer, int prio, MapSprite *sprite, int flag);
void SpriteAnim_Init(MapSpriteAnim *anim, void *data);
void SpriteAnim_Play(MapSpriteAnim *anim, int index, int a2);
void SpriteAnim_Change(MapSpriteAnim *anim, int index);
void SpriteAnim_LoadFrame(MapSpriteAnim *anim);
void SpriteAnim_TickOnce(MapSpriteAnim *anim);
void SpriteAnim_InitFromData(void *data, MapSpriteAnim *anim);
void SpriteAnim_InitCharacter(int id, MapSpriteAnim *anim, int which);
void SpriteAnim_InitAnimal(int id, MapSpriteAnim *anim, int which);
void SpriteAnim_InitEnemy(int id, MapSpriteAnim *anim, int which);
void SpriteAnim_InitExtraChar(int id, MapSpriteAnim *anim, int which);
void *CharaGfx_Get(int set);
EntityPos *Entity_GetPos(Entity *self);
void Entity_AnimateSprite(MapSprite *sprite, int force);
void Entity_DrawSprite(MapSprite *sprite, int prio, int layer);
BOOL Entity_Animate(Entity *self, int force);
void Entity_Draw(Entity *self, MapObj *map, int prio, int layer);

}  // extern "C"

static inline MapSprite *EntitySprite(Entity *self) { return (MapSprite *)&self->x; }
static inline MapSpriteAnim *EntityAnim(Entity *self) { return (MapSpriteAnim *)&self->cellAnim; }
static inline MapSprite *IconSprite(MovingEntity *self) { return (MapSprite *)self->unk40; }

extern "C" {

// 0x020ea030
Entity *Entity_Init(Entity *self, int id) {
    *(void **)self = data_0218b5b8;
    self->id = id;
    self->onMainMap = 0;
    self->onSubMap = 0;
    self->hasOwnPos = 0;
    self->unk18 = 0;
    self->unk1C = 0;
    self->unk1D = 0;
    self->spriteFlags = 1;
    self->unk1F = 0;
    self->cellAnim = 0;
    self->animSet = 0;
    return self;
}

// 0x020ea074
Entity *Entity_Dtor(Entity *self) {
    return self;
}

// 0x020ea078
Entity *Entity_Delete(Entity *self) {
    _ZdlPv(self);
    return self;
}

// 0x020ea08c
void Entity_DtorBase(Entity *self) {
}

// 0x020ea090
EntityPos *Entity_GetPosConst(Entity *self) {
    return &g_GameData->entityPos[self->id];
}

// 0x020ea0b0
EntityPos *Entity_GetPos(Entity *self) {
    return &g_GameData->entityPos[self->id];
}

// 0x020ea0d0
void Entity_Detach(Entity *self) {
    self->hasOwnPos = 1;
}

// 0x020ea0dc
void Entity_Attach(Entity *self) {
    EntityPos *pos = Entity_GetPos(self);
    self->hasOwnPos = 0;
    self->x = pos->x << 8;
    self->y = pos->y << 8;
}

// 0x020ea10c
void Entity_SetPixelX(Entity *self, int x) {
    EntityPos *pos = Entity_GetPos(self);
    if (!self->hasOwnPos) {
        pos->x = x;
        self->x = pos->x << 8;
    } else {
        self->x = x << 8;
    }
}

// 0x020ea144
void Entity_SetPixelY(Entity *self, int y) {
    EntityPos *pos = Entity_GetPos(self);
    if (!self->hasOwnPos) {
        pos->y = y;
        self->y = pos->y << 8;
    } else {
        self->y = y << 8;
    }
}

// 0x020ea17c
void Entity_SetFineX(Entity *self, s32 x) {
    if (!self->hasOwnPos) {
        Entity_GetPos(self)->x = x >> 8;
    }
    self->x = x;
}

// 0x020ea1a8
void Entity_SetFineY(Entity *self, s32 y) {
    if (!self->hasOwnPos) {
        Entity_GetPos(self)->y = y >> 8;
    }
    self->y = y;
}

// 0x020ea1d4
void Entity_SetMap(Entity *self, int map) {
    if (self->hasOwnPos) {
        self->ownMap = map;
        return;
    }
    Entity_GetPos(self)->map = map;
}

// 0x020ea1f8
void Entity_SetPixelPos(Entity *self, int x, int y) {
    EntityPos *pos = Entity_GetPos(self);
    if (!self->hasOwnPos) {
        pos->x = x;
        pos->y = y;
        self->x = pos->x << 8;
        self->y = pos->y << 8;
    } else {
        self->x = x << 8;
        self->y = y << 8;
    }
}

// 0x020ea24c
void Entity_SetPixelPosMap(Entity *self, int x, int y, int map) {
    EntityPos *pos = Entity_GetPos(self);
    if (!self->hasOwnPos) {
        pos->x = x;
        pos->y = y;
        pos->map = map;
        self->x = pos->x << 8;
        self->y = pos->y << 8;
        return;
    }
    self->ownMap = map;
    self->x = x << 8;
    self->y = y << 8;
}

// 0x020ea2b0
void Entity_SetFinePos(Entity *self, s32 x, s32 y) {
    EntityPos *pos = Entity_GetPos(self);
    if (!self->hasOwnPos) {
        pos->x = x >> 8;
        pos->y = y >> 8;
    }
    self->x = x;
    self->y = y;
}

// 0x020ea2ec
void Entity_SetFinePosMap(Entity *self, s32 x, s32 y, int map) {
    EntityPos *pos = Entity_GetPos(self);
    if (!self->hasOwnPos) {
        pos->x = x >> 8;
        pos->y = y >> 8;
        pos->map = map;
    }
    self->ownMap = map;
    self->x = x;
    self->y = y;
}

// 0x020ea334
void Entity_LoadCharGfx(Entity *self, int which) {
    SpriteAnim_InitCharacter(self->id, EntityAnim(self), which);
    SpriteAnim_Play(EntityAnim(self), (Entity_GetPosConst(self)->dir & 3) | (self->animSet << 2), 0);
}

// 0x020ea374
void Entity_LoadCharGfxId(Entity *self, int id, int which) {
    SpriteAnim_InitCharacter(id, EntityAnim(self), which);
    SpriteAnim_Play(EntityAnim(self), (Entity_GetPosConst(self)->dir & 3) | (self->animSet << 2), 0);
}

// 0x020ea3b0
void Entity_LoadAnimalGfx(Entity *self, int id, int which) {
    SpriteAnim_InitAnimal(id, EntityAnim(self), which);
    SpriteAnim_Play(EntityAnim(self), (Entity_GetPosConst(self)->dir & 3) | (self->animSet << 2), 0);
}

// 0x020ea3ec
void Entity_LoadEnemyGfx(Entity *self, int id, int which) {
    SpriteAnim_InitEnemy(id, EntityAnim(self), which);
    SpriteAnim_Play(EntityAnim(self), (Entity_GetPosConst(self)->dir & 3) | (self->animSet << 2), 0);
}

// 0x020ea428
void Entity_LoadExtraCharGfx(Entity *self, int id, int which) {
    SpriteAnim_InitExtraChar(id, EntityAnim(self), which);
    SpriteAnim_Play(EntityAnim(self), (Entity_GetPosConst(self)->dir & 3) | (self->animSet << 2), 0);
}

// 0x020ea464
void Entity_SetDir(Entity *self, int dir) {
    if (dir == Entity_GetPosConst(self)->dir) {
        return;
    }
    Entity_GetPos(self)->dir = dir;
    if (self->cellAnim == 0) {
        return;
    }
    if (self->id == 0) {
        SpriteAnim_Init(EntityAnim(self), CharaGfx_Get(self->animSet));
        SpriteAnim_Change(EntityAnim(self), Entity_GetPosConst(self)->dir);
    } else if (self->id == 0xae) {
        SpriteAnim_Play(EntityAnim(self), Entity_GetPosConst(self)->dir, 0);
    } else {
        SpriteAnim_Change(EntityAnim(self), (Entity_GetPosConst(self)->dir & 3) | (self->animSet << 2));
    }
}

// 0x020ea514
void Entity_SetAnimSet(Entity *self, int set) {
    if (self->animSet == set) {
        return;
    }
    self->animSet = set;
    if (self->cellAnim == 0) {
        return;
    }
    if (self->id == 0) {
        SpriteAnim_Init(EntityAnim(self), CharaGfx_Get(self->animSet));
        SpriteAnim_Play(EntityAnim(self), Entity_GetPosConst(self)->dir, 0);
    } else {
        int anim = (Entity_GetPosConst(self)->dir & 3) | (self->animSet << 2);
        if (anim != EntityAnim(self)->index) {
            SpriteAnim_Play(EntityAnim(self), anim, 0);
        }
    }
}

// 0x020ea5a0
void Entity_SetAnimSetDir(Entity *self, int set, int dir) {
    Entity_GetPos(self)->dir = dir;
    self->animSet = set;
    if (self->cellAnim == 0) {
        return;
    }
    if (self->id == 0) {
        SpriteAnim_Init(EntityAnim(self), CharaGfx_Get(self->animSet));
        SpriteAnim_Play(EntityAnim(self), Entity_GetPosConst(self)->dir, 0);
    } else {
        int anim = (Entity_GetPosConst(self)->dir & 3) | (self->animSet << 2);
        if (anim != EntityAnim(self)->index) {
            SpriteAnim_Play(EntityAnim(self), anim, 0);
        }
    }
}

// 0x020ea638
void Entity_SetAnimKeepFrame(Entity *self, int set) {
    if (self->cellAnim == 0) {
        return;
    }
    if (self->id == 0) {
        SpriteAnim_Change(EntityAnim(self), Entity_GetPosConst(self)->dir + (set << 2));
    } else {
        SpriteAnim_Change(EntityAnim(self), (Entity_GetPosConst(self)->dir & 3) | (self->animSet << 2));
    }
}

// 0x020ea694
void Entity_SetObjPriority(Entity *self, int value) {
    self->unk1C = value;
}

// 0x020ea69c
void Entity_SetPosFlags(Entity *self, int flags) {
    Entity_GetPos(self)->flags |= flags;
}

// 0x020ea6b8
void Entity_ClearPosFlags(Entity *self, int flags) {
    Entity_GetPos(self)->flags &= ~flags;
}

// 0x020ea6d8
void Entity_SetSpriteFlags(Entity *self, int flags) {
    self->spriteFlags |= flags;
}

// 0x020ea6e8
void Entity_ClearSpriteFlags(Entity *self, int flags) {
    self->spriteFlags &= ~flags;
}

// 0x020ea6fc
void Entity_SetHeight(Entity *self, int value) {
    self->unk18 = value;
}

// 0x020ea704
void Entity_AnimateSprite(MapSprite *sprite, int force) {
    if (sprite->anim.cells == NULL) {
        return;
    }
    if (sprite->anim.timer == 0 && force == 0) {
        sprite->anim.frame = 0;
        SpriteAnim_LoadFrame(&sprite->anim);
    }
    SpriteAnim_TickOnce(&sprite->anim);
}

// 0x020ea744
void Entity_DrawSprite(MapSprite *sprite, int prio, int layer) {
    if (sprite->anim.cells == NULL) {
        return;
    }
    SpriteMgr_Add(g_SpriteMgr, layer, prio, sprite, 0);
}

// 0x020ea77c
BOOL Entity_Animate(Entity *self, int force) {
    int id = self->id;
    if (id == 2 || id == 3 || id == 4 || id == 7 || id == 0xe || id == 1 || id == 0x33) {
        if (self->cellAnim != 0) {
            if (EntityAnim(self)->timer == 0 && force == 0) {
                if (self->animSet != 4 && self->animSet != 5) {
                    EntityAnim(self)->frame = 0;
                    SpriteAnim_LoadFrame(EntityAnim(self));
                }
            }
            SpriteAnim_TickOnce(EntityAnim(self));
        }
    } else if (id == 0x32) {
        if (self->cellAnim != 0) {
            if (EntityAnim(self)->timer == 0 && force == 0) {
                if (self->animSet != 7 && self->animSet != 4 && self->animSet != 5 && self->animSet != 8) {
                    EntityAnim(self)->frame = 0;
                    SpriteAnim_LoadFrame(EntityAnim(self));
                }
            }
            SpriteAnim_TickOnce(EntityAnim(self));
        }
    } else if (id == 0) {
        if (self->cellAnim != 0) {
            if (EntityAnim(self)->timer == 0 && force == 0) {
                EntityAnim(self)->frame = 0;
                SpriteAnim_LoadFrame(EntityAnim(self));
                int set = self->animSet;
                if (set == 1 || set == 0x24 || set == 0x14) {
                    Pedometer_AddSteps(1);
                    SpriteAnim_TickOnce(EntityAnim(self));
                    return TRUE;
                }
                if (set == 2 || set == 0x17 || set == 0x22 || set == 0x21 || set == 0x12) {
                    Pedometer_AddSteps(2);
                    SpriteAnim_TickOnce(EntityAnim(self));
                    return TRUE;
                }
                if (set == 0x11) {
                    Pedometer_AddSteps(3);
                    SpriteAnim_TickOnce(EntityAnim(self));
                    return TRUE;
                }
            }
            SpriteAnim_TickOnce(EntityAnim(self));
        }
    } else {
        Entity_AnimateSprite(EntitySprite(self), force);
    }
    return FALSE;
}

// 0x020ea914
void Entity_Draw(Entity *self, MapObj *map, int prio, int layer) {
    /* the first read of unkA is not reused by GetMap() */
    if (*(volatile u8 *)&self->hasOwnPos == 0) {
        if (map->id == self->GetMap()) {
            Entity_DrawSprite(EntitySprite(self), prio, layer);
        }
    } else {
        Entity_DrawSprite(EntitySprite(self), prio, layer);
    }
}

// 0x020ea980
MapObj *Entity_FindMap(Entity *self, void *scene) {
    MapObj *map = FieldScene_GetMap(scene, 1);
    if (map->id != self->GetMap()) {
        map = FieldScene_GetMap(scene, 0);
        if (map == NULL || map->id != self->GetMap()) {
            return NULL;
        }
    }
    return map;
}

// 0x020eaa10
MapObj *Entity_MatchMap(Entity *self, void *scene, int which) {
    MapObj *map = FieldScene_GetMap(scene, which);
    if (map != NULL && map->id == self->GetMap()) {
        return map;
    }
    return NULL;
}

// 0x020eaa60
MovingEntity *MovingEntity_Init(MovingEntity *self, int id) {
    Entity_Init(self, id);
    *(void **)self = data_0218b594;
    self->unk48 = 0;
    self->unk4C = 0;
    self->unk4D = 0;
    self->unk4E = 1;
    self->unk4F = 0;
    self->unk50 = 0;
    self->unk6C = 0;
    self->unk4C = 1;
    return self;
}

// 0x020eaaa8
void MovingEntity_DrawIcon(MovingEntity *self, MapObj *map, int prio, int layer) {
    if (*(volatile u8 *)&self->hasOwnPos == 0) {
        if (map->id == self->GetMap()) {
            Entity_DrawSprite(IconSprite(self), prio, layer);
        }
    } else {
        Entity_DrawSprite(IconSprite(self), prio, layer);
    }
}

// 0x020eab14
void MovingEntity_ShowIcon(MovingEntity *self, int anim, int time) {
    SpriteAnim_InitFromData(s_HeadSignCells, &IconSprite(self)->anim);
    /* per-language variants of the icons 9 and 10 */
    if (g_GameData->language == 1) {
        if (anim == 9) anim = 0xc;
        if (anim == 10) anim = 0xd;
    } else if (g_GameData->language == 2) {
        if (anim == 9) anim = 0xe;
        if (anim == 10) anim = 0xf;
    } else if (g_GameData->language == 3) {
        if (anim == 9) anim = 0x10;
        if (anim == 10) anim = 0x11;
    } else if (g_GameData->language == 4) {
        if (anim == 9) anim = 0x12;
        if (anim == 10) anim = 0x13;
    } else if (g_GameData->language == 5) {
        if (anim == 9) anim = 0x14;
        if (anim == 10) anim = 0x15;
    }
    SpriteAnim_Play(&IconSprite(self)->anim, anim, 0);
    UiPos_SetShown(IconSprite(self), 1);
    IconSprite(self)->x = self->x - 0x800;
    IconSprite(self)->y = self->y - 0x2800;
    IconSprite(self)->height = self->unk18;
    self->unk6C = (s16)time;
}

// 0x020eac20
void MovingEntity_HideIcon(MovingEntity *self) {
    self->unk50 = 0;
    self->unk6C = 0;
}

// 0x020eac30
void MovingEntity_UpdateIcon(MovingEntity *self) {
    if (self->unk6C == 0) {
        return;
    }
    if (self->unk6C > 0) {
        if (--self->unk6C == 0) {
            self->vfunc18();
        }
    }
    IconSprite(self)->x = self->x - 0x800;
    IconSprite(self)->y = self->y - 0x2800;
    IconSprite(self)->height = self->unk18;
    Entity_AnimateSprite(IconSprite(self), 0);
}

// 0x020eac90
MovingEntity *MovingEntity_Delete(MovingEntity *self) {
    Entity_DtorBase(self);
    _ZdlPv(self);
    return self;
}

// 0x020eacac
MovingEntity *MovingEntity_Dtor(MovingEntity *self) {
    Entity_DtorBase(self);
    return self;
}

// 0x020eacc0
BOOL Entity_AnimateDefault(Entity *self) {
    return Entity_Animate(self, 0);
}

// 0x020eacd0
void Entity_DrawDefault(Entity *self, MapObj *map) {
    Entity_Draw(self, map, MapSprite_GetBaseY(&self->x), 3);
}

}  // extern "C"

/* Vtables of the TU ({0, 0} header, then the slots), written out. */
namespace vtfn {
extern "C" void MovingEntity_Dtor(void);
extern "C" void MovingEntity_Delete(void);
extern "C" void FarmAnimal_BaseUpdate(void);
extern "C" void FarmAnimal_BaseAnimate(void);
extern "C" void MineCreature_DrawBase(void);
extern "C" void MovingEntity_ShowIcon(void);
extern "C" void MovingEntity_HideIcon(void);
extern "C" void Entity_Dtor(void);
extern "C" void Entity_Delete(void);
extern "C" void Entity_AnimateDefault(void);
extern "C" void Entity_DrawDefault(void);
extern "C" void Entity_NopShowIcon(void);
extern "C" void Entity_HideIcon(void);
}
#pragma explicit_zero_data on
static void *s_unk0218b58c[] = {NULL, NULL};  /* vtable header */
#pragma explicit_zero_data reset
extern "C" void *data_0218b594[] = {
    (void *)vtfn::MovingEntity_Dtor, (void *)vtfn::MovingEntity_Delete, (void *)vtfn::FarmAnimal_BaseUpdate,
    (void *)vtfn::FarmAnimal_BaseAnimate, (void *)vtfn::MineCreature_DrawBase, (void *)vtfn::MovingEntity_ShowIcon,
    (void *)vtfn::MovingEntity_HideIcon,
};
#pragma explicit_zero_data on
static void *s_unk0218b5b0[] = {NULL, NULL};  /* vtable header */
#pragma explicit_zero_data reset
extern "C" void *data_0218b5b8[] = {
    (void *)vtfn::Entity_Dtor, (void *)vtfn::Entity_Delete, (void *)vtfn::FarmAnimal_BaseUpdate,
    (void *)vtfn::Entity_AnimateDefault, (void *)vtfn::Entity_DrawDefault, (void *)vtfn::Entity_NopShowIcon,
    (void *)vtfn::Entity_HideIcon,
};
