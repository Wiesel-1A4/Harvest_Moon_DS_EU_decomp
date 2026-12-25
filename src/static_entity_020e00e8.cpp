// The map entities 0xA7..0xAE (Entity0218b310, game/FieldEntity.h): eight static objects
// listed in StaticEntityList (scene+0x3474), shown while their status record (StatusRecB) has
// flag0 set and they are on the player's map.
#include "game/GameData.h"
#include "game/human_npc.h"
#include "game/map.h"
#include "game/FieldEntity.h"
#include "game/ListMenu.h"

extern "C" {

extern const u16 s_SpriteWork_WorkerRescue_0;
extern const s8 s_StaticEntity_Update_0[];
extern char vtbl_StaticEntity[];
extern GameData *g_GameData;
extern u32 g_StaticEntityList_Init_0;
extern char s_DtorNode_StaticEntities_0[];
extern char s_DtorNode_StaticEntities_1[];
extern char s_DtorNode_StaticEntities_2[];
extern char s_DtorNode_StaticEntities_3[];
extern char s_DtorNode_StaticEntities_4[];
extern char s_DtorNode_StaticEntities_5[];
extern char s_DtorNode_StaticEntities_6[];
extern char s_DtorNode_StaticEntities_7[];
extern Entity0218b310 g_StaticEntities[8];

void _ZdlPv(void *p);
int Rand_UpTo(int n);
int MapSprite_GetBaseY(void *sprite);
void StaticEntityList_Refresh(StaticEntityList *self);
Entity0218b310 *StaticEntity_Init(Entity0218b310 *self, int kind);
Entity0218b310 *StaticEntity_Dtor(Entity0218b310 *self);
void StaticEntity_ResetPos(Entity0218b310 *self);
void StaticEntity_Refresh(Entity0218b310 *self);
void StaticEntity_NewDay(Entity0218b310 *self);
Entity *Entity_Init(Entity *self, int id);
void Entity_DtorBase(Entity *self);
EntityPos *Entity_GetPos(Entity *self);
void Entity_SetTilePosMap(Entity *self, int x, int y, int map);
void Entity_SetAnimSet(Entity *self, int set);
void Entity_SetAnimSetDir(Entity *self, int set, int dir);
void Entity_SetObjPriority(Entity *self, int value);
void Entity_SetPosFlags(Entity *self, int flags);
void Entity_Draw(Entity *self, MapObj *map, int prio, int layer);
MapObj *FieldScene_GetMap(void *scene, int which);
MapObj *FieldScene_GetMapConst(void *scene, int which);
void SpriteAnim_LoadFrame(MapSpriteAnim *anim);
void SpriteAnim_TickOnce(MapSpriteAnim *anim);
void SpriteAnim_InitCharacter(int id, MapSpriteAnim *anim, int which);
void OS_Terminate(void);
void __register_global_object(void *obj, void *dtor, void *node);

// 0x020e00e8
void Entity_HideIcon(Entity *self) {
}

// 0x020e00ec
void StaticEntityList_Reset(StaticEntityList *self) {
    for (u16 i = 0; i < 8; i++) {
        StaticEntity_ResetPos(self->sprites[i]);
    }
    self->paused = 0;
}

// 0x020e0120
void StaticEntityList_Init(StaticEntityList *self) {
    /* function-local static Entity0218b310 objects[8] = {0xA7, ..., 0xAE} (guard g_StaticEntityList_Init_0) */
    if (!(g_StaticEntityList_Init_0 & 1)) {
        StaticEntity_Init(&g_StaticEntities[0], 0xa7);
        __register_global_object(&g_StaticEntities[0], (void *)StaticEntity_Dtor, s_DtorNode_StaticEntities_0);
        StaticEntity_Init(&g_StaticEntities[1], 0xa8);
        __register_global_object(&g_StaticEntities[1], (void *)StaticEntity_Dtor, s_DtorNode_StaticEntities_1);
        StaticEntity_Init(&g_StaticEntities[2], 0xa9);
        __register_global_object(&g_StaticEntities[2], (void *)StaticEntity_Dtor, s_DtorNode_StaticEntities_2);
        StaticEntity_Init(&g_StaticEntities[3], 0xaa);
        __register_global_object(&g_StaticEntities[3], (void *)StaticEntity_Dtor, s_DtorNode_StaticEntities_3);
        StaticEntity_Init(&g_StaticEntities[4], 0xab);
        __register_global_object(&g_StaticEntities[4], (void *)StaticEntity_Dtor, s_DtorNode_StaticEntities_4);
        StaticEntity_Init(&g_StaticEntities[5], 0xac);
        __register_global_object(&g_StaticEntities[5], (void *)StaticEntity_Dtor, s_DtorNode_StaticEntities_5);
        StaticEntity_Init(&g_StaticEntities[6], 0xad);
        __register_global_object(&g_StaticEntities[6], (void *)StaticEntity_Dtor, s_DtorNode_StaticEntities_6);
        StaticEntity_Init(&g_StaticEntities[7], 0xae);
        __register_global_object(&g_StaticEntities[7], (void *)StaticEntity_Dtor, s_DtorNode_StaticEntities_7);
        g_StaticEntityList_Init_0 |= 1;
    }
    for (u16 i = 0; i < 8; i++) {
        if ((self->sprites[i] = &g_StaticEntities[i]) == NULL) {
            OS_Terminate();
            break;
        } else {
            StaticEntity_ResetPos(self->sprites[i]);
        }
    }
    self->paused = 0;
}

// 0x020e02b4
void StaticEntityList_Refresh(StaticEntityList *self) {
    for (u16 i = 0; i < 8; i++) {
        StaticEntity_Refresh(self->sprites[i]);
    }
}

// 0x020e02e0
void StaticEntityList_NewDay(StaticEntityList *self) {
    for (u16 i = 0; i < 8; i++) {
        StaticEntity_NewDay(self->sprites[i]);
    }
}

// 0x020e030c
void StaticEntityList_Animate(StaticEntityList *self, void *scene) {
    if (self->paused) {
        return;
    }
    for (u16 i = 0; i < 8; i++) {
        self->sprites[i]->vfunc0C(scene);
    }
}

// 0x020e0354
void StaticEntityList_Update(StaticEntityList *self, void *scene) {
    for (u16 i = 0; i < 8; i++) {
        self->sprites[i]->vfunc08(scene);
    }
}

// 0x020e0390
void StaticEntityList_Draw(StaticEntityList *self, MapObj *map) {
    if (self->paused) {
        return;
    }
    for (u16 i = 0; i < 8; i++) {
        self->sprites[i]->vfunc10(map);
    }
}

// 0x020e03d8
void StaticEntityList_Pause(StaticEntityList *self) {
    self->paused = 1;
}

// 0x020e03e4
void StaticEntityList_Resume(StaticEntityList *self) {
    self->paused = 0;
    StaticEntityList_Refresh(self);
}

// 0x020e03f8
s8 StaticEntity_CountPresent(void) {
    s8 n = 0;
    {
        SpriteRef ref;
        SpriteRef_Init(&ref, 0xa7);
        BOOL exists = ref.Data()->vfunc20();
        SpriteRef_Destroy(&ref);
        if (exists) n++;
    }
    {
        SpriteRef ref;
        SpriteRef_Init(&ref, 0xa8);
        BOOL exists = ref.Data()->vfunc20();
        SpriteRef_Destroy(&ref);
        if (exists) n++;
    }
    {
        SpriteRef ref;
        SpriteRef_Init(&ref, 0xa9);
        BOOL exists = ref.Data()->vfunc20();
        SpriteRef_Destroy(&ref);
        if (exists) n++;
    }
    {
        SpriteRef ref;
        SpriteRef_Init(&ref, 0xaa);
        BOOL exists = ref.Data()->vfunc20();
        SpriteRef_Destroy(&ref);
        if (exists) n++;
    }
    {
        SpriteRef ref;
        SpriteRef_Init(&ref, 0xab);
        BOOL exists = ref.Data()->vfunc20();
        SpriteRef_Destroy(&ref);
        if (exists) n++;
    }
    {
        SpriteRef ref;
        SpriteRef_Init(&ref, 0xac);
        BOOL exists = ref.Data()->vfunc20();
        SpriteRef_Destroy(&ref);
        if (exists) n++;
    }
    {
        SpriteRef ref;
        SpriteRef_Init(&ref, 0xad);
        BOOL exists = ref.Data()->vfunc20();
        SpriteRef_Destroy(&ref);
        if (exists) n++;
    }
    {
        SpriteRef ref;
        SpriteRef_Init(&ref, 0xae);
        BOOL exists = ref.Data()->vfunc20();
        SpriteRef_Destroy(&ref);
        if (exists) n++;
    }
    return n;
}

// 0x020e05d0
Entity0218b310 *StaticEntity_Init(Entity0218b310 *self, int kind) {
    int x;
    int y;
    int dir;
    int map;
    Entity_Init(self, kind);
    *(void **)self = vtbl_StaticEntity;
    self->kind = kind;
    self->rec = (StatusRecB *)&g_GameData->staticEntityRecs[(kind - 0xa7) * 4];
    switch (self->kind) {
    case 0xa7: x = 0xaf; y = 0xaa; map = 0x2d; dir = 2; break;
    case 0xa8: x = 0x3a; y = 0xd6; map = 0x2e; dir = 1; break;
    case 0xa9: x = 0x60; y = 0x7b; map = 0x2e; dir = 2; break;
    case 0xaa: x = 0xbc; y = 0x7b; map = 0x2e; dir = 2; break;
    case 0xab: x = 0x118; y = 0x7b; map = 0x2e; dir = 2; break;
    case 0xac: x = 0xc0; y = 0xaa; map = 0x2d; dir = 2; break;
    case 0xad: x = 0; y = 0; map = 0x2d; dir = 2; break;
    case 0xae: x = 0x38; y = 0x3d; map = 0x2d; dir = 3; break;
    }
    Entity_SetTilePosMap(self, x, y, map);
    Entity_SetObjPriority(self, 3);
    Entity_SetAnimSetDir(self, 0, dir);
    self->unk1D = self->kind == 0xae ? 0 : 2;
    Entity_GetPos(self);
    Entity_SetPosFlags(self, s_SpriteWork_WorkerRescue_0 & 0xff);
    int timer = 0;
    self->unk48 = timer;
    if (self->kind == 0xae) {
        timer = Rand_UpTo(0x78) + 0xb4;
    }
    self->timer = timer;
    return self;
}

// 0x020e0770
Entity0218b310 *StaticEntity_Dtor(Entity0218b310 *self) {
    Entity_DtorBase(self);
    return self;
}

// 0x020e0784
Entity0218b310 *StaticEntity_Delete(Entity0218b310 *self) {
    Entity_DtorBase(self);
    _ZdlPv(self);
    return self;
}

// 0x020e07a0
void StaticEntity_ResetPos(Entity0218b310 *self) {
    int x;
    int y;
    int map;
    int dir;
    switch (self->kind) {
    case 0xa7: x = 0xaf; y = 0xaa; map = 0x2d; dir = 2; break;
    case 0xa8: x = 0x3a; y = 0xd6; map = 0x2e; dir = 1; break;
    case 0xa9: x = 0x60; y = 0x7b; map = 0x2e; dir = 2; break;
    case 0xaa: x = 0xbc; y = 0x7b; map = 0x2e; dir = 2; break;
    case 0xab: x = 0x118; y = 0x7b; map = 0x2e; dir = 2; break;
    case 0xac: x = 0xc0; y = 0xaa; map = 0x2d; dir = 2; break;
    case 0xad: x = 0; y = 0; map = 0x2d; dir = 2; break;
    case 0xae: x = 0x38; y = 0x3d; map = 0x2d; dir = 3; break;
    }
    Entity_SetTilePosMap(self, x, y, map);
    Entity_SetObjPriority(self, 3);
    Entity_SetAnimSetDir(self, 0, dir);
    self->unk1D = self->kind == 0xae ? 0 : 2;
    Entity_GetPos(self);
    Entity_SetPosFlags(self, s_SpriteWork_WorkerRescue_0 & 0xff);
}

// 0x020e08d4
void StaticEntity_Refresh(Entity0218b310 *self) {
    int map = self->GetMap();
    if (map != g_GameData->entityPos[0].map) {
        return;
    }
    if (!self->rec->flag0) {
        UiPos_SetShown((UiPos *)Entity_Sprite(self), self->kind == 0xae);
    } else {
        UiPos_SetShown((UiPos *)Entity_Sprite(self), 1);
    }
    int dir = Entity_GetPosConst(self)->dir;
    SpriteAnim_InitCharacter(self->kind, Entity_Anim(self), 1);
    Entity_SetObjPriority(self, 3);
    self->unk1D = self->kind == 0xae ? 0 : 2;
    if (self->kind == 0xae) {
        Entity_SetAnimSetDir(self, 0, 3);
    } else {
        Entity_SetAnimSetDir(self, 1, dir);
    }
    int timer = 0;
    self->unk48 = timer;
    if (self->kind == 0xae) {
        timer = Rand_UpTo(0x78) + 0xb4;
    }
    self->timer = timer;
}

// 0x020e09dc
void StaticEntity_NewDay(Entity0218b310 *self) {
    StatusRecB *rec = self->rec;
    if (!rec->flag0) {
        return;
    }
    if (self->kind != 0xae) {
        return;
    }
    if (rec->flag1) {
        rec->unk0_3 = 0;
    } else {
        rec->unk0_3++;
    }
    self->rec->flag1 = 0;
    self->rec->flag2 = 0;
}

// 0x020e0a4c
void StaticEntity_Animate(Entity0218b310 *self, void *scene) {
    if (!self->rec->flag0) {
        return;
    }
    int map = self->GetMap();
    if (map != g_GameData->entityPos[0].map) {
        return;
    }
    if (self->kind == 0xad) {
        UiPos_SetShown((UiPos *)Entity_Sprite(self), 0);
        return;
    }
    BOOL shown = FALSE;
    UiPos_SetShown((UiPos *)Entity_Sprite(self), shown);
    {
        int map = self->GetMap();
        MapObj *m = FieldScene_GetMapConst(scene, 1);
        if (map == (m != NULL ? m->id : -1)) {
            shown = TRUE;
            UiPos_SetShown((UiPos *)Entity_Sprite(self), shown);
        }
    }
    {
        int map = self->GetMap();
        MapObj *m = FieldScene_GetMapConst(scene, 0);
        if (map == (m != NULL ? m->id : -1)) {
            shown = TRUE;
            UiPos_SetShown((UiPos *)Entity_Sprite(self), shown);
        }
    }
    if (!shown) {
        UiPos_SetShown((UiPos *)Entity_Sprite(self), 0);
        return;
    }
    if (Entity_Anim(self)->timer == 0 && self->kind != 0xae) {
        Entity_Anim(self)->frame = 0;
        SpriteAnim_LoadFrame(Entity_Anim(self));
    }
    SpriteAnim_TickOnce(Entity_Anim(self));
}

// 0x020e0bb0
void StaticEntity_Update(Entity0218b310 *self, void *scene) {
    int map = self->GetMap();
    if (map != g_GameData->entityPos[0].map) {
        return;
    }
    if (!self->rec->flag0) {
        return;
    }
    FieldScene_GetMap(scene, 1);
    if (Entity_Anim(self)->timer == 0 && self->kind == 0xae) {
        int dir = Entity_GetPosConst(self)->dir;
        if (dir == 0 || dir == 2) {
            self->timer = 0;
        }
    }
    if (self->timer == 0) {
        if (self->kind == 0xae) {
            switch (Entity_GetPosConst(self)->dir) {
            case 0:
                Entity_SetAnimSetDir(self, 0, 1);
                self->timer = Rand_UpTo(0x78) + 0xb4;
                break;
            case 1:
                Entity_SetAnimSetDir(self, 0, 2);
                self->timer = Rand_UpTo(0x78) + 0xb4;
                break;
            case 2:
                Entity_SetAnimSetDir(self, 0, 3);
                self->timer = Rand_UpTo(0x78) + 0xb4;
                break;
            }
        } else {
            self->timer = Rand_UpTo(0x78) + 0x3c;
            self->unk48 = 0;
            Entity_SetAnimSet(self, s_StaticEntity_Update_0[Rand_UpTo(3)]);
        }
    }
    self->timer--;
}

// 0x020e0d34
void StaticEntity_Draw(Entity0218b310 *self, MapObj *map) {
    if (!self->rec->flag0) {
        return;
    }
    Entity_Draw(self, map, MapSprite_GetBaseY(Entity_Sprite(self)), 3);
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void StaticEntity_Dtor(void);
void StaticEntity_Delete(void);
void StaticEntity_Update(void);
void StaticEntity_Animate(void);
void StaticEntity_Draw(void);
void Entity_NopShowIcon(void);
void Entity_HideIcon(void);
#pragma explicit_zero_data on
extern const u32 s_StaticEntity_Update_0[] = {
    0x03020100, 0x00000000, 0x00000002, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000004, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000003, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000006, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000003, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000005, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000004, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000002, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
};
u32 data_0218b2e8[] = {
    0xffff0000, 0x00000002, 0x00000004, 0x00000053, 0x00000000, 0x000000a6, 0x00000053, 0x000000ae,
    0x00000000, 0x00000000,
};
void *vtbl_StaticEntity[] = {
    (void *)StaticEntity_Dtor, (void *)StaticEntity_Delete, (void *)StaticEntity_Update,
    (void *)StaticEntity_Animate, (void *)StaticEntity_Draw, (void *)Entity_NopShowIcon,
    (void *)Entity_HideIcon,
};
u32 g_StaticEntityList_Init_0[1];
u32 s_DtorNode_StaticEntities_0[3];
u32 s_DtorNode_StaticEntities_1[3];
u32 s_DtorNode_StaticEntities_2[3];
u32 s_DtorNode_StaticEntities_3[3];
u32 s_DtorNode_StaticEntities_4[3];
u32 s_DtorNode_StaticEntities_5[3];
u32 s_DtorNode_StaticEntities_6[3];
u32 s_DtorNode_StaticEntities_7[3];
u32 g_StaticEntities[19];
u32 data_022b9f1c[19];
u32 data_022b9f68[19];
u32 data_022b9fb4[19];
u32 data_022ba000[19];
u32 data_022ba04c[19];
u32 data_022ba098[19];
u32 data_022ba0e4[19];
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
