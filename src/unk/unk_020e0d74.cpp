// Entities 0xB3..0xC2 (Entity0218b3bc, game/FieldEntity.h) and their list MineCreatureList.
#include "game/GameData.h"
#include "game/human_npc.h"
#include "game/map.h"
#include "game/FieldEntity.h"
#include "game/StateMachine.h"
#include "game/data_table.h"

extern "C" {

extern const u16 s_SpriteWork_WorkerRescue_0;
extern char s_MineCreatureList_Spawn_0[];
extern char vtbl_MineCreatureNone[];
extern char vtbl_MineCreature[];
extern char vtbl_MineCreatureBase[];
extern GameData *g_GameData;
void RecordFlag_SetCreatureSeen(int id);
void Stats_IncCounter(int index);
s16 *Player_GetTool(void);
void *_Znam(u32 size);
void _ZdlPv(void *p);
void _ZdaPv(void *p);
int Rand_UpTo(int n);
BOOL Rand_Chance(int pct);
void Map_ChooseStepDir(MapObj *map, s32 x, s32 y, s32 px, s32 py, u8 *dir, int a, int b, int c);
int MapSprite_GetBaseY(void *sprite);
void MineCreatureList_ResetAll(MineCreatureList *self);
void MineCreatureList_ResetAtPos(MineCreatureList *self, int arg);
MapObj *MineCreature_FindMap(Entity *self, void *scene);
Entity0218b3bc *MineCreatureList_At(MineCreatureList *self, int index);
void MineCreatureList_Create(MineCreatureList *self, int kind, u16 id);
void MineCreatureList_Destroy(MineCreatureList *self, u16 id);
void MineCreatureList_CreateAll(MineCreatureList *self, int kind);
void MineCreatureList_DestroyAll(MineCreatureList *self);
BOOL MineCreature_ClipMove(Entity0218b3bc *self, MapObj *map, s32 *px, s32 *py);
BOOL MineCreature_ClipMoveH(Entity0218b3bc *self, MapObj *map, s32 *px, s32 *py);
BOOL MineCreature_ClipMoveV(Entity0218b3bc *self, MapObj *map, s32 *px, s32 *py);
void Entity_DtorBase(Entity *self);
EntityPos *Entity_GetPosConst(Entity *self);
EntityPos *Entity_GetPos(Entity *self);
void Entity_SetFineX(Entity *self, s32 x);
void Entity_SetFineY(Entity *self, s32 y);
void Entity_SetMap(Entity *self, int map);
void Entity_SetFinePos(Entity *self, s32 x, s32 y);
void Entity_LoadEnemyGfx(Entity *self, int id);
void Entity_SetDir(Entity *self, int dir);
void Entity_SetAnimSet(Entity *self, int set);
void Entity_SetAnimSetDir(Entity *self, int set, int dir);
void Entity_SetObjPriority(Entity *self, int value);
void Entity_SetPosFlags(Entity *self, int flags);
void Entity_SetSpriteFlags(Entity *self, int flags);
void Entity_ClearSpriteFlags(Entity *self, int flags);
void Entity_SetHeight(Entity *self, int value);
BOOL Entity_Animate(Entity *self, int force);
void Entity_Draw(Entity *self, MapObj *map, int prio, int layer);
MovingEntity *MovingEntity_Init(MovingEntity *self, int id);
void MovingEntity_DrawIcon(MovingEntity *self, MapObj *map, int prio, int layer);
void MovingEntity_UpdateIcon(MovingEntity *self);
u8 Map_GetAttr(MapObj *map, int x, int y);
int Mine_GetId(void);
int Mine_GetFloor(void);
void MineGrid_PickFreeTile(s32 *px, s32 *py, int flag);
void MineGrid_ClearEntries(void);
MapObj *FieldScene_GetMap(void *scene, int which);
MapObj *FieldScene_GetMapConst(void *scene, int which);
void SpriteAnim_LoadFrame(MapSpriteAnim *anim);
void SpriteAnim_TickOnce(MapSpriteAnim *anim);
void MI_CpuCopy8(const void *src, void *dst, u32 size);

// 0x020e0d74
MineCreatureList *MineCreatureList_Init(MineCreatureList *self) {
    self->objs = (Entity0218b3bc *)_Znam(0x880);
    self->paused = 0;
    return self;
}

// 0x020e0d98
MineCreatureList *MineCreatureList_Dtor(MineCreatureList *self) {
    MineCreatureList_DestroyAll(self);
    _ZdaPv(self->objs);
    return self;
}

// 0x020e0db4
void MineCreatureList_Clear(MineCreatureList *self) {
    MineCreatureList_DestroyAll(self);
}

// 0x020e0dc0
void MineCreatureList_Build(MineCreatureList *self) {
    MineCreatureList_Create(self, (u8)((Unk61A8Rec *)g_GameData->mineCreatureRecs)[0].kind, 0xb3);
    MineCreatureList_Create(self, (u8)((Unk61A8Rec *)g_GameData->mineCreatureRecs)[1].kind, 0xb4);
    MineCreatureList_Create(self, (u8)((Unk61A8Rec *)g_GameData->mineCreatureRecs)[2].kind, 0xb5);
    MineCreatureList_Create(self, (u8)((Unk61A8Rec *)g_GameData->mineCreatureRecs)[3].kind, 0xb6);
    MineCreatureList_Create(self, (u8)((Unk61A8Rec *)g_GameData->mineCreatureRecs)[4].kind, 0xb7);
    MineCreatureList_Create(self, (u8)((Unk61A8Rec *)g_GameData->mineCreatureRecs)[5].kind, 0xb8);
    MineCreatureList_Create(self, (u8)((Unk61A8Rec *)g_GameData->mineCreatureRecs)[6].kind, 0xb9);
    MineCreatureList_Create(self, (u8)((Unk61A8Rec *)g_GameData->mineCreatureRecs)[7].kind, 0xba);
    MineCreatureList_Create(self, (u8)((Unk61A8Rec *)g_GameData->mineCreatureRecs)[8].kind, 0xbb);
    MineCreatureList_Create(self, (u8)((Unk61A8Rec *)g_GameData->mineCreatureRecs)[9].kind, 0xbc);
    MineCreatureList_Create(self, (u8)((Unk61A8Rec *)g_GameData->mineCreatureRecs)[10].kind, 0xbd);
    MineCreatureList_Create(self, (u8)((Unk61A8Rec *)g_GameData->mineCreatureRecs)[11].kind, 0xbe);
    MineCreatureList_Create(self, (u8)((Unk61A8Rec *)g_GameData->mineCreatureRecs)[12].kind, 0xbf);
    MineCreatureList_Create(self, (u8)((Unk61A8Rec *)g_GameData->mineCreatureRecs)[13].kind, 0xc0);
    MineCreatureList_Create(self, (u8)((Unk61A8Rec *)g_GameData->mineCreatureRecs)[14].kind, 0xc1);
    MineCreatureList_Create(self, (u8)((Unk61A8Rec *)g_GameData->mineCreatureRecs)[15].kind, 0xc2);
    MineCreatureList_ResetAll(self);
}

// 0x020e0f94
void MineCreatureList_ResetAll(MineCreatureList *self) {
    for (int i = 0; i < 16; i++) {
        MineCreatureList_At(self, i)->vfunc1C();
    }
}

// 0x020e0fc8
void MineCreatureList_Animate(MineCreatureList *self, void *scene) {
    if (self->paused) {
        return;
    }
    for (int i = 0; i < 16; i++) {
        MineCreatureList_At(self, i)->vfunc0C(scene);
    }
}

// 0x020e1010
void MineCreatureList_Update(MineCreatureList *self, void *scene) {
    for (int i = 0; i < 16; i++) {
        MineCreatureList_At(self, i)->vfunc08(scene);
    }
}

/* s_MineCreatureList_Spawn_0[0x1D]: creatures per mine floor class: {count, extra} for each of the 10 types. */
struct MineSpawn {
    s8 count;
    s8 extra;
};

static inline void MF_Clear(MineCreatureList *self, int id) {
    ((Unk61A8Rec *)g_GameData->mineCreatureRecs)[(u32)(id - 0xb3)].kind = 0;
    ((Unk61A8Rec *)g_GameData->mineCreatureRecs)[(u32)(id - 0xb3)].creatureType = 0xb;
    ((Unk61A8Rec *)g_GameData->mineCreatureRecs)[(u32)(id - 0xb3)].unk2 = 0;
    g_GameData->entityPos[id].x = 0;
    g_GameData->entityPos[id].y = 0;
    MineCreatureList_Create(self, 0, id);
}

static inline void MF_Spawn(MineCreatureList *self, int id, s8 kind, s8 type, s8 hp) {
    ((Unk61A8Rec *)g_GameData->mineCreatureRecs)[(u32)(id - 0xb3)].kind = kind;
    ((Unk61A8Rec *)g_GameData->mineCreatureRecs)[(u32)(id - 0xb3)].creatureType = type;
    ((Unk61A8Rec *)g_GameData->mineCreatureRecs)[(u32)(id - 0xb3)].unk2 = hp;
    MineCreatureList_Create(self, kind, id);
}

#define MF_FIRST(k, hp)                                  \
    if (cur[k].count != 0) {                             \
        cur[k].count--;                                  \
        id = i + 0xb3;                                   \
        i++;                                             \
        MF_Spawn(self, id, 1, k, hp);                    \
    } else

#define MF_SECOND(k, hp)                                 \
    if (state == k) {                                    \
        if (cur[k].extra != 0) {                         \
            cur[k].extra--;                              \
            if (Rand_Chance(50)) {                       \
                id = i + 0xb3;                           \
                i++;                                     \
                MF_Spawn(self, id, 1, k, hp);            \
                reroll = TRUE;                           \
                continue;                                \
            } else {                                     \
                state++;                                 \
            }                                            \
        } else {                                         \
            state++;                                     \
        }                                                \
    }

#define MF_CLAMP(k)                                      \
    if (cur[k].extra <= base[k].count) {                 \
        cur[k].extra = 0;                                \
    } else {                                             \
        cur[k].extra -= base[k].count;                   \
    }

// 0x020e104c
/* Places the creatures of a mine floor (maps 0x3A..0x3F) on the entities 0xB3..0xC2. */
void MineCreatureList_Spawn(MineCreatureList *self) {
    s8 i;
    int id;
    MineSpawn cur[10];
    MineSpawn base[10];
    int idx;
    int type;
    int floor;
    s8 state;
    BOOL reroll;
    s8 map;

    map = g_GameData->entityPos[0].map;
    if (map < 0x3a || map > 0x3f) {
        return;
    }
    MineGrid_ClearEntries();
    i = 0;
    if (g_GameData->unk5238[2] == 0x40) {
        for (;;) {
            if (i >= 16) {
                break;
            }
            id = i + 0xb3;
            i++;
            MF_Clear(self, id);
        }
    }
    type = (s8)Mine_GetId();
    floor = Mine_GetFloor();
    idx = 0;
    switch (type) {
    case 0:
        if (floor != 0) {
            if (floor <= 9) {
                idx = 1;
            } else {
                idx = 2;
            }
        }
        break;
    case 1:
        if (floor == 0) {
            idx = 3;
        } else if (floor % 50 == 0) {
            idx = 5;
        } else if (floor % 10 == 0) {
            idx = 6;
        } else if (floor % 3 == 0) {
            idx = 7;
        } else if (floor <= 10) {
            idx = 8;
        } else if (floor <= 50) {
            idx = 9;
        } else if (floor <= 100) {
            idx = 10;
        } else if (floor <= 200) {
            idx = 11;
        } else if (floor <= 254) {
            idx = 12;
        } else {
            idx = 4;
        }
        break;
    case 2:
        if (floor == 0) {
            idx = 13;
        } else if (floor % 50 == 0) {
            idx = 14;
        } else if (floor % 10 == 0) {
            if (floor < 255) {
                idx = 15;
            } else {
                idx = 18;
            }
        } else if (floor <= 254) {
            idx = 16;
        } else if (floor == 255) {
            idx = 17;
        } else if (floor <= 998) {
            idx = 19;
        } else {
            idx = 20;
        }
        break;
    case 3:
        if (floor == 0) {
            idx = 21;
        } else if (floor == 0xffff) {
            idx = 22;
        } else if (floor % 1000 == 0) {
            idx = 23;
        } else if (floor % 100 == 0) {
            if (floor < 950) {
                idx = 24;
            } else if (floor < 9950) {
                idx = 25;
            } else {
                idx = 26;
            }
        } else if (floor % 10 == 0) {
            idx = 27;
        } else {
            idx = 28;
        }
        break;
    }
    MI_CpuCopy8(s_MineCreatureList_Spawn_0 + idx * 0x14, cur, sizeof(cur));
    MI_CpuCopy8(s_MineCreatureList_Spawn_0 + idx * 0x14, base, sizeof(base));

    for (;;) {
        if (i == 16) {
            break;
        }
        MF_FIRST(0, 3)
        MF_FIRST(1, 3)
        MF_FIRST(2, 10)
        MF_FIRST(3, 10)
        MF_FIRST(4, 5)
        MF_FIRST(5, 15)
        MF_FIRST(6, 20)
        MF_FIRST(7, 30)
        MF_FIRST(8, 50)
        MF_FIRST(9, 100)
        {
            break;
        }
    }

    state = Rand_UpTo(9);
    reroll = FALSE;
    MF_CLAMP(0)
    MF_CLAMP(1)
    MF_CLAMP(2)
    MF_CLAMP(3)
    MF_CLAMP(4)
    MF_CLAMP(5)
    MF_CLAMP(6)
    MF_CLAMP(7)
    MF_CLAMP(8)
    MF_CLAMP(9)

    for (;;) {
        if (i == 16 || cur[0].extra + cur[1].extra + cur[2].extra + cur[3].extra + cur[4].extra +
                          cur[5].extra + cur[6].extra + cur[7].extra + cur[8].extra +
                          cur[9].extra == 0) {
            break;
        }
        if (reroll == TRUE) {
            state = Rand_UpTo(9);
            reroll = FALSE;
        }
        MF_SECOND(0, 3)
        MF_SECOND(1, 3)
        MF_SECOND(2, 10)
        MF_SECOND(3, 10)
        MF_SECOND(4, 5)
        MF_SECOND(5, 15)
        MF_SECOND(6, 20)
        MF_SECOND(7, 30)
        MF_SECOND(8, 50)
        if (state == 9) {
            if (cur[9].extra != 0) {
                cur[9].extra--;
                if (Rand_Chance(50)) {
                    id = i + 0xb3;
                    i++;
                    MF_Spawn(self, id, 1, 9, 100);
                    reroll = TRUE;
                    continue;
                } else {
                    state++;
                }
            } else {
                state = 0;
            }
        }
    }

    for (;;) {
        if (i == 16) {
            break;
        }
        id = i + 0xb3;
        i++;
        MF_Clear(self, id);
    }
    for (int j = 0; j < 16; j++) {
        MineCreatureList_At(self, j)->vfunc20();
    }
}

// 0x020e219c
void MineCreatureList_ResetAtPos(MineCreatureList *self, int arg) {
    for (int i = 0; i < 16; i++) {
        MineCreatureList_At(self, i)->vfunc30();
    }
}

// 0x020e21d0
void MineCreatureList_Draw(MineCreatureList *self, MapObj *map) {
    if (self->paused) {
        return;
    }
    for (int i = 0; i < 16; i++) {
        MineCreatureList_At(self, i)->vfunc10(map);
    }
}

// 0x020e2218
void MineCreature_DrawBase(Entity0218b3bc *self, MapObj *map) {
    Entity_Draw(self, map, MapSprite_GetBaseY(&self->x), 3);
    MovingEntity_DrawIcon(self, map, MapSprite_GetBaseY(self->unk40), 3);
}

// 0x020e2260
void MineCreatureList_ToolHit(MineCreatureList *self) {
    switch (*Player_GetTool()) {
    case 1:
    case 5:
    case 6:
    case 7:
        return;
    case 0:
    case 2:
    case 3:
    case 4:
    case 8:
        break;
    default:
        return;
    }
    for (int i = 0; i < 16; i++) {
        MineCreatureList_At(self, i)->vfunc24();
    }
}

// 0x020e22d0
void MineCreatureList_Empty(MineCreatureList *self) {
    MineCreatureList_DestroyAll(self);
    MineCreatureList_CreateAll(self, 0);
}

// 0x020e22ec
BOOL MineCreature_NoneLeft(void) {
    for (s16 id = 0xb3; id <= 0xc2; id++) {
        if (((Unk61A8Rec *)g_GameData->mineCreatureRecs)[(u32)(id - 0xb3)].kind == 1) {
            return FALSE;
        }
    }
    return TRUE;
}

// 0x020e2338
BOOL MineCreatureList_FindTouching(MineCreatureList *self, int *id) {
    for (int i = 0; i < 16; i++) {
        if (MineCreatureList_At(self, i)->vfunc28() == 2) {
            *id = i + 0xb3;
            return TRUE;
        }
    }
    *id = -1;
    return FALSE;
}

// 0x020e2394
void MineCreatureList_Pause(MineCreatureList *self) {
    self->paused = 1;
}

// 0x020e23a0
void MineCreatureList_Resume(MineCreatureList *self, int arg) {
    self->paused = 0;
    MineCreatureList_ResetAtPos(self, arg);
}

// 0x020e23b4
Entity0218b3bc *MineCreatureList_Get(MineCreatureList *self, int id) {
    return &self->objs[id - 0xb3];
}

// 0x020e23c8
Entity0218b3bc *MineCreatureList_GetConst(MineCreatureList *self, int id) {
    return &self->objs[id - 0xb3];
}

// 0x020e23dc
MapObj *MineCreature_FindMap(Entity *self, void *scene) {
    int map = self->GetMap();
    MapObj *m = FieldScene_GetMapConst(scene, 1);
    if (map == (m != NULL ? m->id : -1)) {
        return FieldScene_GetMap(scene, 1);
    }
    m = FieldScene_GetMapConst(scene, 0);
    if (map != (m != NULL ? m->id : -1)) {
        return NULL;
    }
    return FieldScene_GetMap(scene, 0);
}

// 0x020e245c
Entity0218b3bc *MineCreatureList_At(MineCreatureList *self, int index) {
    return &self->objs[index];
}

// 0x020e246c
void MineCreatureList_Create(MineCreatureList *self, int kind, u16 id) {
    Entity0218b3bc *p = &self->objs[id - 0xb3];
    if (kind == 0) {
        if (p != NULL) {
            MovingEntity_Init(p, id);
            *(void **)p = vtbl_MineCreatureBase;
            p->unk70 = 1;
            *(void **)p = vtbl_MineCreatureNone;
            p->entityId = id;
            p->rec = &((Unk61A8Rec *)g_GameData->mineCreatureRecs)[id - 0xb3];
        }
    } else {
        if (p != NULL) {
            MovingEntity_Init(p, id);
            *(void **)p = vtbl_MineCreatureBase;
            p->unk70 = 0;
            *(void **)p = vtbl_MineCreature;
            p->entityId = id;
            p->rec = &((Unk61A8Rec *)g_GameData->mineCreatureRecs)[id - 0xb3];
        }
    }
}

// 0x020e2534
void MineCreatureList_Destroy(MineCreatureList *self, u16 id) {
    self->objs[id - 0xb3].~Entity0218b3bc();
}

// 0x020e2558
Entity0218b3bc *MineCreatureBase_Dtor(Entity0218b3bc *self) {
    Entity_DtorBase(self);
    return self;
}

// 0x020e256c
void MineCreatureList_CreateAll(MineCreatureList *self, int kind) {
    for (int id = 0xb3; id < 0xc3; id++) {
        MineCreatureList_Create(self, kind, id);
    }
}

// 0x020e25a0
void MineCreatureList_DestroyAll(MineCreatureList *self) {
    for (int id = 0xb3; id < 0xc3; id++) {
        MineCreatureList_Destroy(self, id);
    }
}

// 0x020e25cc
void MineCreature_Reset(Entity0218b3bc *self) {
    self->unk7C = 0;
    self->unk7E = 0;
    self->state = 0;
    self->blinkFrames = 0;
    self->unk84 = 0;
}

// 0x020e25e8
void MineCreature_Animate(Entity0218b3bc *self, void *scene) {
    if (self->rec->kind == 0) {
        return;
    }
    MapObj *m = FieldScene_GetMapConst(scene, 1);
    int map = m != NULL ? m->id : -1;
    if (map < 0x3a || map > 0x3f) {
        return;
    }
    if (Entity_Anim(self)->timer == 0) {
        Entity_Anim(self)->frame = 0;
        SpriteAnim_LoadFrame(Entity_Anim(self));
    }
    SpriteAnim_TickOnce(Entity_Anim(self));
    Entity_Animate(self, 0);
    MovingEntity_UpdateIcon(self);
}

// 0x020e2664
/*
 * vfunc08: behaviour on the maps 0x3A..0x3F. State 0 walks (types 0/2 left-right, 1/3 up-down,
 * 4..9 walk towards the player via Map_ChooseStepDir), 1 = knocked back after a hit, 2 = pause after
 * touching the player, 3 = blinks and disappears (message 0x16 to the scene's state machine).
 */
void MineCreature_Update(Entity0218b3bc *self, void *scene) {
    MapObj *map;
    s32 px;
    s32 py;
    s32 x;
    s32 y;

    if (self->rec->kind == 0) {
        return;
    }
    if (g_GameData->entityPos[0].map < 0x3a || g_GameData->entityPos[0].map > 0x3f) {
        return;
    }
    map = MineCreature_FindMap(self, scene);
    if (map == NULL) {
        return;
    }
    x = self->x;
    y = self->y;
    px = g_GameData->entityPos[0].x << 8;
    py = g_GameData->entityPos[0].y << 8;
    {
        int dx = (x >> 8) - (((Map *)map)->scrollX >> 8);
        int dy = (y >> 8) - (((Map *)map)->scrollY >> 8);
        if (dx >= 0 && dx < 0x100 && dy >= 0 && dy < 0xc0) {
            RecordFlag_SetCreatureSeen(self->rec->creatureType);
        }
    }
    switch (self->state) {
    case 0:
        switch (self->rec->creatureType) {
        case 0:
            if (self->unk7E == 0) {
                switch (Entity_GetPosConst(self)->dir) {
                case 0:
                    x -= 0x80;
                    break;
                case 1:
                    x += 0x80;
                    break;
                }
                if (MineCreature_ClipMoveH(self, map, &x, &y) == TRUE) {
                    Entity_SetAnimSet(self, 0);
                    Entity_SetDir(self, (Entity_GetPosConst(self)->dir + 1) & 1);
                }
            } else {
                self->unk7E--;
            }
            break;
        case 2:
            if (self->unk7E == 0) {
                switch (Entity_GetPosConst(self)->dir) {
                case 0:
                    x -= 0x100;
                    break;
                case 1:
                    x += 0x100;
                    break;
                }
                if (MineCreature_ClipMoveH(self, map, &x, &y) == TRUE) {
                    Entity_SetAnimSet(self, 0);
                    Entity_SetDir(self, (Entity_GetPosConst(self)->dir + 1) & 1);
                }
            } else {
                self->unk7E--;
            }
            break;
        case 1:
            if (self->unk7E == 0) {
                switch (Entity_GetPosConst(self)->dir) {
                case 0:
                    y -= 0x80;
                    break;
                case 1:
                    y += 0x80;
                    break;
                }
                if (MineCreature_ClipMoveV(self, map, &x, &y) == TRUE) {
                    Entity_SetAnimSet(self, 0);
                    Entity_SetDir(self, (Entity_GetPosConst(self)->dir + 1) & 1);
                }
            } else {
                self->unk7E--;
            }
            break;
        case 3:
            if (self->unk7E == 0) {
                switch (Entity_GetPosConst(self)->dir) {
                case 0:
                    y -= 0x100;
                    break;
                case 1:
                    y += 0x100;
                    break;
                }
                if (MineCreature_ClipMoveV(self, map, &x, &y) == TRUE) {
                    Entity_SetAnimSet(self, 0);
                    Entity_SetDir(self, (Entity_GetPosConst(self)->dir + 1) & 1);
                }
            } else {
                self->unk7E--;
            }
            break;
        case 4:
            if (self->unk7E == 0) {
                u8 d;
                Entity_SetAnimSet(self, 1);
                d = Entity_GetPosConst(self)->dir;
                Map_ChooseStepDir(map, x, y, px, py, &d, 0xb, 0x60, 0x10);
                Entity_SetDir(self, d);
                self->unk7E = 1;
                self->unk7C = 0;
            }
            if (self->unk7C < 0x10) {
                if (self->animSet == 1) {
                    switch (Entity_GetPosConst(self)->dir) {
                    case 0:
                        y -= 0x80;
                        break;
                    case 1:
                        x += 0x80;
                        break;
                    case 2:
                        y += 0x80;
                        break;
                    case 3:
                        x -= 0x80;
                        break;
                    }
                }
                MineCreature_ClipMove(self, map, &x, &y);
                self->unk7C++;
            } else {
                self->unk7E--;
            }
            break;
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
            if (self->unk7E == 0) {
                u8 d;
                Entity_SetAnimSet(self, 1);
                d = Entity_GetPosConst(self)->dir;
                Map_ChooseStepDir(map, x, y, px, py, &d, 0xb, 0x60, 0x10);
                Entity_SetDir(self, d);
                self->unk7E = 1;
                self->unk7C = 0;
            }
            if (self->unk7C < 0x10) {
                if (self->animSet == 1) {
                    switch (Entity_GetPosConst(self)->dir) {
                    case 0:
                        y -= 0x100;
                        break;
                    case 1:
                        x += 0x100;
                        break;
                    case 2:
                        y += 0x100;
                        break;
                    case 3:
                        x -= 0x100;
                        break;
                    }
                }
                MineCreature_ClipMove(self, map, &x, &y);
                self->unk7C++;
            } else {
                self->unk7E--;
            }
            break;
        }
        break;
    case 1:
        if (self->unk7E == 0) {
            self->state = 0;
            self->unk7E = 1;
        }
        if (self->unk84 < 10) {
            self->unk84++;
            if (self->unk84 == 9) {
                self->vfunc14(0, 0x3c);
            }
        } else if (self->unk7C < 0x10) {
            int dir = Entity_GetPosConst(self)->dir;
            Entity_SetDir(self, g_GameData->entityPos[0].dir);
            switch (Entity_GetPosConst(self)->dir) {
            case 0:
                y -= self->unk82;
                break;
            case 1:
                x += self->unk82;
                break;
            case 2:
                y += self->unk82;
                break;
            case 3:
                x -= self->unk82;
                break;
            }
            if (self->unk82 < 0) {
                self->unk82 = 0;
            } else {
                self->unk82 -= 0x20;
            }
            MineCreature_ClipMove(self, map, &x, &y);
            self->unk7C++;
            Entity_SetDir(self, dir);
        } else {
            self->unk7E--;
        }
        break;
    case 2:
        if (self->unk7E != 0) {
            self->unk7E--;
        } else {
            self->state = 0;
            self->unk7C = 0x10;
            self->unk7E = 0x3c;
        }
        break;
    case 3:
        switch (++self->blinkFrames) {
        case 5:
        case 15:
        case 25:
            Entity_ClearSpriteFlags(self, 1);
            break;
        case 10:
        case 20:
        case 30:
            Entity_SetSpriteFlags(self, 1);
            break;
        case 35:
            Entity_ClearSpriteFlags(self, 1);
            self->rec->kind = 0;
            Stats_IncCounter(self->rec->creatureType);
            StateMachine_Post((StateMachine *)((u8 *)scene + 0x3680), 0x16);
            break;
        }
        break;
    }
    if (x - 0x800 > px + 0x700 || x + 0x800 < px - 0x700 || y - 0x400 > py + 0x200 ||
        y + 0x400 < py - 0x200) {
        Entity_SetFineX(self, x);
        Entity_SetFineY(self, y);
        return;
    }
    if (self->state == 3) {
        return;
    }
    if (self->state == 1) {
        Entity_SetFineX(self, x);
        Entity_SetFineY(self, y);
        return;
    }
    self->state = 2;
    self->unk7C = 0;
    self->unk7E = 0;
    switch (self->rec->creatureType) {
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        Entity_SetAnimSet(self, 2);
        break;
    }
}

// 0x020e2f74
/* vfunc30: resets the creature on the maps 0x3A..0x3F at its position (kind 2: a random one). */
void MineCreature_ResetAtPos(Entity0218b3bc *self) {
    int map = g_GameData->entityPos[0].map;
    s32 x;
    s32 y;

    if (map < 0x3a || map > 0x3f) {
        return;
    }
    self->unk7C = 0;
    self->unk7E = 0;
    self->state = 0;
    self->blinkFrames = 0;
    self->unk84 = 0;
    Entity_LoadEnemyGfx(self, self->rec->creatureType);
    Entity_SetObjPriority(self, 3);
    Entity_SetSpriteFlags(self, 1);
    Entity_GetPos(self);
    Entity_SetPosFlags(self, s_SpriteWork_WorkerRescue_0 & 0xff);
    Entity_SetAnimSetDir(self, 0, 0);
    x = self->x;
    y = self->y;
    switch (self->rec->creatureType) {
    case 0:
        Entity_SetFinePos(self, x, y);
        Entity_SetMap(self, map);
        Entity_SetHeight(self, 0x1000);
        self->unk1D = 1;
        break;
    case 1:
        Entity_SetFinePos(self, x, y);
        Entity_SetMap(self, map);
        Entity_SetHeight(self, 0x1000);
        self->unk1D = 1;
        break;
    case 2:
        MineGrid_PickFreeTile(&x, &y, 1);
        Entity_SetFinePos(self, x, y);
        Entity_SetMap(self, map);
        Entity_SetHeight(self, 0x1000);
        self->unk1D = 1;
        break;
    case 3:
        Entity_SetFinePos(self, x, y);
        Entity_SetMap(self, map);
        Entity_SetHeight(self, 0x1000);
        self->unk1D = 1;
        break;
    case 4:
        Entity_SetFinePos(self, x, y);
        Entity_SetMap(self, map);
        Entity_SetHeight(self, 0);
        self->unk1D = 1;
        break;
    case 5:
        Entity_SetFinePos(self, x, y);
        Entity_SetMap(self, map);
        Entity_SetHeight(self, 0);
        self->unk1D = 2;
        break;
    case 6:
        Entity_SetFinePos(self, x, y);
        Entity_SetMap(self, map);
        Entity_SetHeight(self, 0);
        self->unk1D = 2;
        break;
    case 7:
        Entity_SetFinePos(self, x, y);
        Entity_SetMap(self, map);
        Entity_SetHeight(self, 0);
        self->unk1D = 2;
        break;
    case 8:
        Entity_SetFinePos(self, x, y);
        Entity_SetMap(self, map);
        Entity_SetHeight(self, 0);
        self->unk1D = 2;
        break;
    case 9:
        Entity_SetFinePos(self, x, y);
        Entity_SetMap(self, map);
        Entity_SetHeight(self, 0);
        self->unk1D = 2;
        break;
    }
}

// 0x020e325c
/* vfunc20: resets the creature on the maps 0x3A..0x3F at a random position. */
void MineCreature_ResetRandomPos(Entity0218b3bc *self) {
    int map = g_GameData->entityPos[0].map;
    s32 x;
    s32 y;

    if (map < 0x3a || map > 0x3f) {
        return;
    }
    self->unk7C = 0;
    self->unk7E = 0;
    self->state = 0;
    self->blinkFrames = 0;
    self->unk84 = 0;
    Entity_LoadEnemyGfx(self, self->rec->creatureType);
    Entity_SetObjPriority(self, 3);
    Entity_SetSpriteFlags(self, 1);
    Entity_GetPos(self);
    Entity_SetPosFlags(self, s_SpriteWork_WorkerRescue_0 & 0xff);
    Entity_SetAnimSetDir(self, 0, 0);
    switch (self->rec->creatureType) {
    case 0:
        MineGrid_PickFreeTile(&x, &y, 1);
        Entity_SetFinePos(self, x, y);
        Entity_SetMap(self, map);
        Entity_SetHeight(self, 0x1000);
        self->unk1D = 1;
        break;
    case 1:
        MineGrid_PickFreeTile(&x, &y, 1);
        Entity_SetFinePos(self, x, y);
        Entity_SetMap(self, map);
        Entity_SetHeight(self, 0x1000);
        self->unk1D = 1;
        break;
    case 2:
        MineGrid_PickFreeTile(&x, &y, 1);
        Entity_SetFinePos(self, x, y);
        Entity_SetMap(self, map);
        Entity_SetHeight(self, 0x1000);
        self->unk1D = 1;
        break;
    case 3:
        MineGrid_PickFreeTile(&x, &y, 1);
        Entity_SetFinePos(self, x, y);
        Entity_SetMap(self, map);
        Entity_SetHeight(self, 0x1000);
        self->unk1D = 1;
        break;
    case 4:
        MineGrid_PickFreeTile(&x, &y, 0);
        Entity_SetFinePos(self, x, y);
        Entity_SetMap(self, map);
        Entity_SetHeight(self, 0);
        self->unk1D = 1;
        break;
    case 5:
        MineGrid_PickFreeTile(&x, &y, 0);
        Entity_SetFinePos(self, x, y);
        Entity_SetMap(self, map);
        Entity_SetHeight(self, 0);
        self->unk1D = 2;
        break;
    case 6:
        MineGrid_PickFreeTile(&x, &y, 0);
        Entity_SetFinePos(self, x, y);
        Entity_SetMap(self, map);
        Entity_SetHeight(self, 0);
        self->unk1D = 2;
        break;
    case 7:
        MineGrid_PickFreeTile(&x, &y, 0);
        Entity_SetFinePos(self, x, y);
        Entity_SetMap(self, map);
        Entity_SetHeight(self, 0);
        self->unk1D = 2;
        break;
    case 8:
        MineGrid_PickFreeTile(&x, &y, 0);
        Entity_SetFinePos(self, x, y);
        Entity_SetMap(self, map);
        Entity_SetHeight(self, 0);
        self->unk1D = 2;
        break;
    case 9:
        MineGrid_PickFreeTile(&x, &y, 0);
        Entity_SetFinePos(self, x, y);
        Entity_SetMap(self, map);
        Entity_SetHeight(self, 0);
        self->unk1D = 2;
        break;
    }
}

// 0x020e360c
void MineCreature_Draw(Entity0218b3bc *self, MapObj *map) {
    if (self->rec->kind == 0) {
        return;
    }
    Entity_Draw(self, map, MapSprite_GetBaseY(&self->x), 3);
    MovingEntity_DrawIcon(self, map, MapSprite_GetBaseY(self->unk40), 3);
}

// 0x020e3664
/* vfunc24: hit by the player's tool when it stands next to the creature and faces it. */
void MineCreature_HitByTool(Entity0218b3bc *self) {
    int tool;
    int px;
    int py;
    int cx;
    int cy;
    int dir;

    if (self->rec->kind == 0 || self->state == 3) {
        return;
    }
    dir = g_GameData->entityPos[0].dir;
    px = g_GameData->entityPos[0].x;
    py = g_GameData->entityPos[0].y;
    /* cx/cy written out with two-statement arms instead of the GetPixelX/Y ternaries: named
       variables instead of late ternary temps, as the ROM's registers need (regalloc.md [RA]). */
    if (self->hasOwnPos) {
        cx = self->x;
        cx >>= 8;
    } else {
        cx = Entity_GetPosConst(self)->x;
    }
    if (self->hasOwnPos) {
        cy = self->y;
        cy >>= 8;
    } else {
        cy = Entity_GetPosConst(self)->y;
    }
    tool = *Player_GetTool();
    if (tool == 8) {
        switch (dir) {
        case 0:
            if (px - 0x18 > cx || px + 0x18 < cx || py - 0x20 > cy || py < cy) {
                return;
            }
            break;
        case 1:
            if (px > cx || px + 0x20 < cx || py + 0x18 < cy || py - 0x18 > cy) {
                return;
            }
            break;
        case 2:
            if (px - 0x18 > cx || px + 0x18 < cx || py > cy || py + 0x20 < cy) {
                return;
            }
            break;
        case 3:
            if (px - 0x20 > cx || px < cx || py + 0x18 < cy || py - 0x18 > cy) {
                return;
            }
            break;
        }
    } else {
        switch (dir) {
        case 0:
            if (px - 8 > cx || px + 8 < cx || py - 0x20 > cy || py < cy) {
                return;
            }
            break;
        case 1:
            if (px > cx || px + 0x20 < cx || py + 8 < cy || py - 8 > cy) {
                return;
            }
            break;
        case 2:
            if (px - 8 > cx || px + 8 < cx || py > cy || py + 0x20 < cy) {
                return;
            }
            break;
        case 3:
            if (px - 0x20 > cx || px < cx || py + 8 < cy || py - 8 > cy) {
                return;
            }
            break;
        }
    }
    switch (tool) {
    case 0:
        self->rec->unk2 -= 7;
        break;
    case 2:
        self->rec->unk2 -= 4;
        break;
    case 3:
        self->rec->unk2 -= 4;
        break;
    case 4:
        self->rec->unk2 -= 7;
        break;
    case 8:
        self->rec->unk2 -= 14;
        break;
    }
    if (self->rec->unk2 <= 0) {
        self->rec->unk2 = 0;
        self->state = 3;
        return;
    }
    self->unk7E = 0x3c;
    self->unk7C = 0;
    self->state = 1;
    self->vfunc14(0, 0x3c);
    Entity_SetAnimSet(self, 0);
    self->unk82 = 0x200;
    self->unk84 = 0;
    switch (dir) {
    case 0:
        dir = 2;
        break;
    case 1:
        dir = 3;
        break;
    case 2:
        dir = 0;
        break;
    case 3:
        dir = 1;
        break;
    }
    switch (self->rec->creatureType) {
    case 0:
    case 2: {
        int d;
        switch (dir) {
        case 1:
            d = 1;
            break;
        case 3:
            d = 0;
            break;
        default:
            d = Entity_GetPosConst(self)->dir;
            break;
        }
        Entity_SetDir(self, d);
        break;
    }
    case 1:
    case 3: {
        int d;
        switch (dir) {
        case 0:
            d = 0;
            break;
        case 2:
            d = 1;
            break;
        default:
            d = Entity_GetPosConst(self)->dir;
            break;
        }
        Entity_SetDir(self, d);
        break;
    }
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        Entity_SetDir(self, dir);
        break;
    }
}

// 0x020e3a84
void MineCreature_Kill(Entity0218b3bc *self) {
    self->rec->unk2 = 0;
    self->state = 3;
}

// 0x020e3a9c
/* Moves (px, py) out of blocked tiles in the facing direction; TRUE if it hit a wall. */
BOOL MineCreature_ClipMove(Entity0218b3bc *self, MapObj *map, s32 *px, s32 *py) {
    int x;
    int y;
    int tx;
    int ty;
    int t;
    u8 attr;

    if (*px != self->x || *py != self->y) {
        x = *px >> 8;
        y = *py >> 8;
        switch (Entity_GetPosConst(self)->dir) {
        case 0:
            y -= 8;
            break;
        case 1:
            x += 7;
            break;
        case 2:
            y += 6;
            break;
        case 3:
            x -= 7;
            break;
        }
        tx = x >> 3;
        ty = y >> 3;
        switch (Entity_GetPosConst(self)->dir) {
        case 0:
        case 2:
            t = (x - 7) >> 3;
            if ((u8)(Map_GetAttr(map, t, ty) & 0xb)) {
                *px += 0x100;
                if (*px > (((t + 1) * 8 + 7) << 8)) {
                    *px = ((t + 1) * 8 + 7) << 8;
                }
            }
            t = (x + 7) >> 3;
            if ((u8)(Map_GetAttr(map, t, ty) & 0xb)) {
                *px -= 0x100;
                if (*px < ((t * 8 - 8) << 8)) {
                    *px = (t * 8 - 8) << 8;
                }
            }
            break;
        case 1:
        case 3:
            t = (y - 8) >> 3;
            if ((u8)(Map_GetAttr(map, tx, t) & 0xb)) {
                *py += 0x100;
                if (*py > (((t + 1) * 8 + 8) << 8)) {
                    *py = ((t + 1) * 8 + 8) << 8;
                }
            }
            t = (y + 6) >> 3;
            if ((u8)(Map_GetAttr(map, tx, t) & 0xb)) {
                *py -= 0x100;
                if (*py < ((t * 8 - 7) << 8)) {
                    *py = (t * 8 - 7) << 8;
                }
            }
            break;
        }
        attr = Map_GetAttr(map, tx, ty);
        if ((attr & 0xb) || (attr & 0xf0) == 0x60 || (attr & 0xf0) == 0x10) {
            switch (Entity_GetPosConst(self)->dir) {
            case 0:
                *py = ((ty + 1) * 8 + 8) << 8;
                return TRUE;
            case 1:
                *px = (tx * 8 - 8) << 8;
                return TRUE;
            case 2:
                *py = (ty * 8 - 7) << 8;
                return TRUE;
            case 3:
                *px = ((tx + 1) * 8 + 7) << 8;
                return TRUE;
            }
        }
    }
    return FALSE;
}

// 0x020e3d28
/* Horizontal version of MineCreature_ClipMove (directions 0 and 1). */
BOOL MineCreature_ClipMoveH(Entity0218b3bc *self, MapObj *map, s32 *px, s32 *py) {
    int x;
    int y;
    int tx;
    int ty;
    int t;
    u8 attr;

    if (*px != self->x || *py != self->y) {
        x = *px >> 8;
        y = *py >> 8;
        switch (Entity_GetPosConst(self)->dir) {
        case 0:
            x -= 7;
            break;
        case 1:
            x += 7;
            break;
        }
        tx = x >> 3;
        t = (y - 8) >> 3;
        ty = y >> 3;
        if ((u8)(Map_GetAttr(map, tx, t) & 0xa)) {
            *py += 0x100;
            if (*py > (((t + 1) * 8 + 8) << 8)) {
                *py = ((t + 1) * 8 + 8) << 8;
            }
        }
        t = (y + 6) >> 3;
        if ((u8)(Map_GetAttr(map, tx, t) & 0xa)) {
            *py -= 0x100;
            if (*py < ((t * 8 - 7) << 8)) {
                *py = (t * 8 - 7) << 8;
            }
        }
        attr = Map_GetAttr(map, tx, ty);
        if ((attr & 0xa) || (attr & 0xf0) == 0x60 || (attr & 0xf0) == 0x10) {
            switch (Entity_GetPosConst(self)->dir) {
            case 0:
                *px = ((tx + 1) * 8 + 7) << 8;
                return TRUE;
            case 1:
                *px = (tx * 8 - 8) << 8;
                return TRUE;
            }
        }
    }
    return FALSE;
}

// 0x020e3ea0
/* Vertical version of MineCreature_ClipMove (directions 0 and 1 = up / down here). */
BOOL MineCreature_ClipMoveV(Entity0218b3bc *self, MapObj *map, s32 *px, s32 *py) {
    int x;
    int y;
    int ty;
    int tx;
    int t;
    u8 attr;

    if (*px != self->x || *py != self->y) {
        x = *px >> 8;
        y = *py >> 8;
        switch (Entity_GetPosConst(self)->dir) {
        case 0:
            y -= 8;
            break;
        case 1:
            y += 6;
            break;
        }
        ty = y >> 3;
        t = (x - 7) >> 3;
        tx = x >> 3;
        if ((u8)(Map_GetAttr(map, t, ty) & 0xa)) {
            *px += 0x100;
            if (*px > (((t + 1) * 8 + 7) << 8)) {
                *px = ((t + 1) * 8 + 7) << 8;
            }
        }
        t = (x + 7) >> 3;
        if ((u8)(Map_GetAttr(map, t, ty) & 0xa)) {
            *px -= 0x100;
            if (*px < ((t * 8 - 8) << 8)) {
                *px = (t * 8 - 8) << 8;
            }
        }
        attr = Map_GetAttr(map, tx, ty);
        if ((attr & 0xa) || (attr & 0xf0) == 0x60 || (attr & 0xf0) == 0x10) {
            switch (Entity_GetPosConst(self)->dir) {
            case 0:
                *py = ((ty + 1) * 8 + 8) << 8;
                return TRUE;
            case 1:
                *py = (ty * 8 - 7) << 8;
                return TRUE;
            }
        }
    }
    return FALSE;
}

// 0x020e4018
Entity0218b3bc *MineCreatureBase_Delete(Entity0218b3bc *self) {
    Entity_DtorBase(self);
    _ZdlPv(self);
    return self;
}

// 0x020e4034
Entity0218b3bc *MineCreature_Dtor(Entity0218b3bc *self) {
    Entity_DtorBase(self);
    return self;
}

// 0x020e4048
int MineCreature_GetState(Entity0218b3bc *self) {
    return self->state;
}

// 0x020e4050
Entity0218b3bc *MineCreature_Delete(Entity0218b3bc *self) {
    Entity_DtorBase(self);
    _ZdlPv(self);
    return self;
}

// 0x020e406c
Entity0218b3bc *MineCreatureNone_Dtor(Entity0218b3bc *self) {
    Entity_DtorBase(self);
    return self;
}

// 0x020e4080
void MineCreatureNone_Reset(Entity0218b3bc *self) {
}

// 0x020e4084
void MineCreatureNone_Animate(Entity0218b3bc *self) {
}

// 0x020e4088
void MineCreatureNone_Update(Entity0218b3bc *self) {
}

// 0x020e408c
void MineCreatureNone_ResetRandomPos(Entity0218b3bc *self) {
}

// 0x020e4090
void MineCreatureNone_ResetAtPos(Entity0218b3bc *self) {
}

// 0x020e4094
void MineCreatureNone_Draw(Entity0218b3bc *self) {
}

// 0x020e4098
void MineCreatureNone_HitByTool(Entity0218b3bc *self) {
}

// 0x020e409c
void MineCreatureNone_Kill(Entity0218b3bc *self) {
}

// 0x020e40a0
int MineCreatureNone_GetState(Entity0218b3bc *self) {
    return 0;
}

// 0x020e40a8
Entity0218b3bc *MineCreatureNone_DeletingDtor(Entity0218b3bc *self) {
    Entity_DtorBase(self);
    _ZdlPv(self);
    return self;
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void MineCreatureNone_Dtor(void);
void MineCreatureNone_DeletingDtor(void);
void MineCreatureNone_Update(void);
void MineCreatureNone_Animate(void);
void MineCreatureNone_Draw(void);
void MovingEntity_ShowIcon(void);
void MovingEntity_HideIcon(void);
void MineCreatureNone_Reset(void);
void MineCreatureNone_ResetRandomPos(void);
void MineCreatureNone_HitByTool(void);
void MineCreatureNone_GetState(void);
void MineCreatureNone_Kill(void);
void MineCreatureNone_ResetAtPos(void);
void MineCreature_Dtor(void);
void MineCreature_Delete(void);
void MineCreature_Update(void);
void MineCreature_Animate(void);
void MineCreature_Draw(void);
void MineCreature_Reset(void);
void MineCreature_ResetRandomPos(void);
void MineCreature_HitByTool(void);
void MineCreature_GetState(void);
void MineCreature_Kill(void);
void MineCreature_ResetAtPos(void);
void MineCreatureBase_Dtor(void);
void MineCreatureBase_Delete(void);
void FarmAnimal_BaseUpdate(void);
void FarmAnimal_BaseAnimate(void);
void MineCreature_DrawBase(void);
void StateMsg_Dtor(void);
void StateMsg_DeletingDtor(void);
#pragma explicit_zero_data on
// by floor class (chosen from mine and floor): { count, extra } for each of the 10 creature types
extern const MineSpawn s_MineCreatureList_Spawn_0[][10] = {
    { { 0, 0 }, { 0, 0 },  { 0, 0 }, { 0, 0 },  { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
    { { 0, 0 }, { 0, 0 },  { 0, 0 }, { 0, 0 },  { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
    { { 0, 0 }, { 0, 0 },  { 0, 0 }, { 0, 0 },  { 1, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
    { { 1, 0 }, { 1, 2 },  { 0, 0 }, { 0, 0 },  { 1, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
    { { 0, 0 }, { 0, 0 },  { 3, 5 }, { 4, 6 },  { 1, 0 }, { 2, 4 }, { 0, 0 }, { 1, 0 }, { 0, 0 }, { 0, 0 } },
    { { 0, 0 }, { 0, 0 },  { 1, 2 }, { 2, 3 },  { 5, 0 }, { 2, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
    { { 0, 0 }, { 0, 0 },  { 0, 0 }, { 0, 0 },  { 5, 0 }, { 1, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
    { { 2, 4 }, { 2, 5 },  { 0, 0 }, { 0, 0 },  { 2, 3 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
    { { 1, 2 }, { 1, 3 },  { 0, 0 }, { 0, 0 },  { 1, 2 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
    { { 1, 2 }, { 2, 3 },  { 0, 0 }, { 0, 0 },  { 1, 2 }, { 1, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
    { { 1, 2 }, { 1, 3 },  { 1, 0 }, { 1, 0 },  { 1, 2 }, { 1, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
    { { 1, 2 }, { 2, 3 },  { 1, 0 }, { 2, 0 },  { 1, 2 }, { 1, 2 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
    { { 0, 1 }, { 1, 2 },  { 1, 2 }, { 1, 2 },  { 1, 2 }, { 2, 3 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
    { { 1, 2 }, { 3, 4 },  { 0, 0 }, { 0, 0 },  { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
    { { 1, 0 }, { 1, 2 },  { 1, 2 }, { 3, 4 },  { 0, 0 }, { 0, 0 }, { 1, 2 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
    { { 2, 4 }, { 5, 7 },  { 0, 0 }, { 0, 0 },  { 0, 0 }, { 1, 2 }, { 1, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
    { { 2, 3 }, { 5, 7 },  { 0, 0 }, { 0, 0 },  { 0, 1 }, { 0, 1 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
    { { 2, 3 }, { 2, 4 },  { 1, 2 }, { 1, 3 },  { 1, 0 }, { 2, 0 }, { 0, 0 }, { 1, 0 }, { 0, 0 }, { 0, 0 } },
    { { 1, 0 }, { 1, 2 },  { 1, 2 }, { 3, 5 },  { 0, 0 }, { 0, 0 }, { 1, 2 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
    { { 2, 4 }, { 5, 8 },  { 0, 0 }, { 0, 0 },  { 0, 1 }, { 1, 0 }, { 1, 2 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
    { { 1, 0 }, { 2, 0 },  { 2, 3 }, { 3, 4 },  { 0, 0 }, { 2, 0 }, { 1, 2 }, { 1, 0 }, { 1, 0 }, { 0, 0 } },
    { { 4, 5 }, { 9, 10 }, { 0, 0 }, { 0, 0 },  { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
    { { 0, 0 }, { 0, 0 },  { 0, 0 }, { 0, 0 },  { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 5, 0 } },
    { { 0, 0 }, { 0, 0 },  { 4, 5 }, { 9, 10 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 1, 0 } },
    { { 4, 5 }, { 8, 9 },  { 0, 0 }, { 0, 0 },  { 0, 0 }, { 0, 0 }, { 0, 0 }, { 1, 2 }, { 0, 0 }, { 0, 0 } },
    { { 1, 2 }, { 2, 3 },  { 2, 3 }, { 5, 6 },  { 0, 0 }, { 0, 0 }, { 0, 0 }, { 1, 0 }, { 1, 0 }, { 0, 0 } },
    { { 0, 0 }, { 0, 0 },  { 3, 4 }, { 7, 8 },  { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 3, 4 }, { 0, 0 } },
    { { 0, 0 }, { 0, 0 },  { 0, 0 }, { 0, 0 },  { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 1, 0 }, { 0, 0 } },
    { { 1, 2 }, { 2, 4 },  { 1, 2 }, { 2, 4 },  { 1, 0 }, { 0, 1 }, { 1, 2 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
};
extern const u32 data_021558f4 = 1;
u32 data_0218b32c[] = {
    0xffff0000, 0x00000002, 0x00000004, 0x00000000, 0x00000000, 0x00000000,
};
void *vtbl_MineCreatureNone[] = {
    (void *)MineCreatureNone_Dtor, (void *)MineCreatureNone_DeletingDtor, (void *)MineCreatureNone_Update,
    (void *)MineCreatureNone_Animate, (void *)MineCreatureNone_Draw, (void *)MovingEntity_ShowIcon,
    (void *)MovingEntity_HideIcon, (void *)MineCreatureNone_Reset, (void *)MineCreatureNone_ResetRandomPos,
    (void *)MineCreatureNone_HitByTool, (void *)MineCreatureNone_GetState, (void *)MineCreatureNone_Kill,
    (void *)MineCreatureNone_ResetAtPos, NULL, NULL,
};
void *vtbl_MineCreature[] = {
    (void *)MineCreature_Dtor, (void *)MineCreature_Delete, (void *)MineCreature_Update,
    (void *)MineCreature_Animate, (void *)MineCreature_Draw, (void *)MovingEntity_ShowIcon,
    (void *)MovingEntity_HideIcon, (void *)MineCreature_Reset, (void *)MineCreature_ResetRandomPos,
    (void *)MineCreature_HitByTool, (void *)MineCreature_GetState, (void *)MineCreature_Kill,
    (void *)MineCreature_ResetAtPos, NULL, NULL,
};
void *vtbl_MineCreatureBase[] = {
    (void *)MineCreatureBase_Dtor, (void *)MineCreatureBase_Delete, (void *)FarmAnimal_BaseUpdate,
    (void *)FarmAnimal_BaseAnimate, (void *)MineCreature_DrawBase, (void *)MovingEntity_ShowIcon,
    (void *)MovingEntity_HideIcon, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    (void *)StateMsg_Dtor, (void *)StateMsg_DeletingDtor,
};
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
