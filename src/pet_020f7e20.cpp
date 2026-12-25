#include "game/GameData.h"
#include "game/human_npc.h"

#include "game/StateMachine.h"
#include "game/map.h"
#include "game/GameClock.h"

/*
 * The player's pets, entities 0x34 (Horse_*), 0x35 / 0x36 (Pet35_* / Pet36_*, both carriable) (Pets and its three members: constructor, map
 * setup, daily reset, tool-hit, bump and "notice the player" handlers, movement), and the grid of
 * g_MineGrid. Per-pet records: GameData::sub5E64 (PetRec view: affection 0..1000; state 0 idle,
 * 1 set by Horse_HitByTool (a tool 0/2/3/4/8 swung next to it), 2 by Horse_NoticePlayer (player nearby: walk towards him),
 * 3 by Horse_Bump, 4 while 0x34 is ridden, see Horse_LoadGfx).
 */

extern "C" char vtbl_ClockVar[];

/* A game clock accessor that is never used (the ROM keeps its vptr store). */
struct DeadClock {
    void *vtable;
    DeadClock() : vtable(vtbl_ClockVar) {}
    ~DeadClock() {}
};

/* View of GameData::sub5E64.recs[] (Unk5E64Rec keeps byte arrays for its other users). */
struct PetRec {
    u8 unk0[6];
    s16 love;       /* 0x06: 0..1000 (Unk5E64Rec::unk6) */
    u8 unk8;        /* 0x08 */
    u8 unk9;        /* 0x09 */
    u8 unkA[2];
    s16 state;      /* 0x0C: Unk5E64Rec::unkC */
    s16 unkE;       /* 0x0E */
    u16 unk10;      /* 0x10: Mine_GetId() when left on a grid map */
    u16 unk12;      /* 0x12: Mine_GetFloor() */
    s8 unk14;       /* 0x14 */
    s8 unk15;       /* 0x15 */
    s8 unk16;       /* 0x16 */
    u8 unk17;       /* 0x17 */
};
typedef char __check_PetRec_size[(sizeof(PetRec) == sizeof(Unk5E64Rec)) ? 1 : -1];
#define PET_REC(i) (((PetRec *)g_GameData->sub5E64.recs)[i])

extern "C" GameData *g_GameData;

/* Record of pet `id` (0x34..0x36). Called with the id read through a volatile access, mwcc
   keeps the id and the index in one register like the ROM (Horse_NewDay). */
static inline PetRec &PetById(int id) { return ((PetRec *)g_GameData->sub5E64.recs)[id - 0x34]; }
static inline s16 &PetLove(int id) { return g_GameData->sub5E64.Six(id - 0x34); }
/* Record i of the pet block, the block address kept (like Unk5E64::C / Six). */
static inline PetRec &PetRecOf(Unk5E64 *pets, int i) { return ((PetRec *)pets->recs)[i]; }

/* Sprite object at Pet35+0xA8 (0x34 bytes; PetIcon_Init resets it). */
struct PetIcon {
    int unk0;       /* 0x00 */
    int unk4;       /* 0x04 */
    int unk8;       /* 0x08 */
    u8 unkC;        /* 0x0C */
    u8 unkD;        /* 0x0D */
    u8 unkE;        /* 0x0E */
    u8 unkF;
    u8 anim[0x20];  /* 0x10: cell animation (SpriteAnim_InitFromData / SpriteAnim_Play) */
    u16 unk30;      /* 0x30 */
    u8 unk32;       /* 0x32 */
    u8 unk33;       /* 0x33 */
};

#define PET_ICON(e) ((PetIcon *)(e)->unkA8)
#define PET_ANIM(e) ((MapSpriteAnim *)&(e)->cellAnim)

/* Hour of the game clock. */
inline u32 Pet_Hour() {
    return GameClockObj()->GetTime() / 1500 % 24;
}

/* GameData+0x8E40 (GameData::unk8E40, 0x18 bytes; same view as PlGd8E40 in src/player_020fe49c.cpp). */
struct PetGd8E40 {
    s32 map;        /* 0x00 */
    u8 unk4[8];
    int unkC;       /* 0x0C: set by PetIcon_Show */
    int unk10;      /* 0x10 */
    int unk14;      /* 0x14 */
};
#define PET_GD8E40() ((PetGd8E40 *)g_GameData->unk8E40)

/* Animation table s_PetIconAnims (14 words), copied to the stack by PetIcon_PlayAt. */
struct PetAnimTable {
    int v[14];
};

extern "C" BOOL Map_IsIndoors(int map);
extern "C" EntityPos *Entity_GetPos(Entity *self);

/* The entity is on an outdoor map (map ids >= 10 are inside buildings, Map_IsIndoors). */
inline BOOL Pet_IsOutside(Entity *e) {
    DeadClock clock;
    return Map_IsIndoors(Entity_GetPos(e)->map) ? FALSE : TRUE;
}

#include "game/MapWarp.h"
#include "game/Containers.h"
#include "game/data_table.h"

/* Element of the IArray at scene+0x36AC (const At, vtable +0x20; script_native_game.cpp H2Pair). */
struct PetScenePair {
    s32 a;
    s32 b;
};
#define PET_SCENE_PAIRS(scene) ((const IArray<PetScenePair> *)((u8 *)(scene) + 0x36ac))

/* Pet records with a reference accessor: the block base stays for a constant index (addressing.md [TH-PDP]). */
struct PetPets {
    Unk5E64Rec recs[3];
    u8 &B17(int i) { return recs[i].unk17; }
};
#define PET_PETS() ((PetPets *)&g_GameData->sub5E64)


extern "C" {

extern GridSize s_GridSizeByMap[];
extern GridSize s_GridSizeByMap[];
extern u8 s_Cat_NightOdds[];
extern u8 s_Cat_NightSecondsMax[];
extern u8 s_Cat_DayOdds[];
extern u8 s_Cat_DaySecondsMin[];
extern u8 s_Cat_NightSecondsMin[];
extern u8 s_Cat_DaySecondsMax[];
extern u8 s_Horse_NightSecondsMax[];
extern u8 s_Horse_DaySecondsMin[];
extern u8 s_Horse_DayOdds[];
extern u8 s_Horse_DaySecondsMax[];
extern u8 s_Horse_NightOdds[];
extern u8 s_Horse_NightSecondsMin[];
extern u8 s_Dog_DayOdds[];
extern u8 s_Dog_DaySecondsMin[];
extern u8 s_Dog_DaySecondsMax[];
extern u8 s_Dog_NightOdds[];
extern u8 s_Dog_NightSecondsMin[];
extern u8 s_Dog_NightSecondsMax[];
extern PetAnimTable s_PetIconAnims;
extern void *s_HeadSignCells[];
extern char vtbl_StateMsg[];
extern char vtbl_ClockVar[];
extern int s_Cat_AnimSets[];
extern int s_Horse_AnimSets[];
extern int s_Dog_AnimSets[];
extern char vtbl_Pet36[];
extern char vtbl_Pet35[];
extern char vtbl_Horse[];
extern GameData *g_GameData;
extern u16 g_KeysHeld;
extern u16 g_KeysPressed;
extern MineGrid g_MineGrid;
extern char g_SpriteMgr[];
void UiPos_SetShown(void *p, int flag);
BOOL EventFlag_Is26ESet(void);
Item *Player_GetTool(void);
int Weather_GetToday(void);
void _ZdlPv(void *p);
int Rand_UpTo(int max);
int Rand_Range(int min, int max);
BOOL Rand_Chance(int percent);
void Map_ChooseStepDir(Map *map, int x, int y, int tx, int ty, u8 *dir, int a, int b, int c);
void Map_ChooseStepDirOtherAxis(Map *map, int x, int y, int tx, int ty, u8 *dir, int a, int b, int c);
int MapSprite_GetBaseY(void *p);
void Entity_DtorBase(Entity *self);
EntityPos *Entity_GetPosConst(Entity *self);
EntityPos *Entity_GetPos(Entity *self);
void Entity_SetFineX(Entity *self, s32 x);
void Entity_SetFineY(Entity *self, s32 y);
void Entity_SetMap(Entity *self, int map);
void Entity_SetTilePos(Entity *self, int x, int y);
void Entity_SetFinePosMap(Entity *self, s32 x, s32 y, int map);
void Entity_LoadCharGfx(Entity *self, int a);
void Entity_SetDir(Entity *self, int dir);
void Entity_SetAnimSet(Entity *self, int a);
void Entity_SetAnimSetDir(Entity *self, int a, int dir);
void Entity_ClearPosFlags(Entity *self, int a);
BOOL Entity_Animate(Entity *self, int force);
void Entity_Draw(Entity *self, MapObj *map, int a, int b);
Map *Entity_FindMap(Entity *self, void *scene);
void MovingEntity_Init(MovingEntity *self, int id);
void MovingEntity_DrawIcon(Entity *self, MapObj *map, int a, int b);
void MovingEntity_UpdateIcon(MovingEntity *self);
void Warp_GetArrivalPos(MapWarp *self, s32 *x, s32 *y);
MapWarp *Warp_Find(int map, s32 x, s32 y, int *outIndex);
u8 Map_GetAttr(Map *map, int x, int y);
void Map_SetAttrRect(Entity *obj, int x, int y, int w, int h, u8 a, u8 b);
void Map_PutPatch(Entity *obj, int x, int y, int a);
void Map_ErasePatch(Entity *obj, int x, int y, int a);
void Map_DrawFieldTile(Entity *e, int x, int y, int a);
u8 *Mine_GetCell(int id, int x, int y);
u8 Mine_GetId(void);
u16 Mine_GetFloor(void);
void Horse_LoadGfx(Horse *self, MapObj *map, int which);
void Horse_NewDay(Horse *self);
void Pet35_LoadGfx(Pet35 *self, MapObj *map, int which);
void Pet35_NewDay(Pet35 *self);
void PetIcon_Init(PetIcon *self);
void PetIcon_Show(PetIcon *self);
void PetIcon_PlayAt(PetIcon *self, int kind, int frame, int x, int y);
void Pet36_LoadGfx(Pet36 *self, MapObj *map, int which);
void Pet36_NewDay(Pet36 *self);
MapObj *FieldScene_GetMap(void *scene, int which);
Entity *FieldScene_GetEntity(void *scene, int which);
void Prowler_HitByPet35(int a);
void SpriteMgr_Add(void *mgr, int list, int prio, void *sprite, int mode);
void SpriteAnim_Play(void *anim, int index, int frame);
void SpriteAnim_LoadFrame(MapSpriteAnim *anim);
void SpriteAnim_InitFromData(void *src, void *cell);
void SpriteGfx_ReuseCharacter(int id, int *anim, int which);

// 0x020f7e20
void MineGrid_ClearEntries(void) {
    g_MineGrid.count = 0;
}

// 0x020f7e34
void MineGrid_RandomPos(int id, s32 *x, s32 *y) {
    int col;
    int idx = id - 0x39;
    col = Rand_UpTo(s_GridSizeByMap[idx].width - 1) + 1;
    int row = Rand_UpTo(s_GridSizeByMap[idx].height - 1) + 4;
    *x = (col << 12) + 0x800;
    *y = (row << 12) + 0x800;
}

// 0x020f7e90
void MineGrid_GetEntrancePos(s32 *x, s32 *y) {
    *y = 0x4100;
    switch (Mine_GetId()) {
    case 0:
        *x = 0x2000;
        break;
    case 1:
        *x = 0x6000;
        break;
    case 2:
        *x = 0xa000;
        break;
    case 3:
        *x = 0xdf00;
        break;
    }
}

// 0x020f7ef0
void MineGrid_EraseTopPatch(void) {
    g_GameData->sub5234.flag2 = 1;
    Map_ErasePatch(g_MineGrid.obj, 0xe, 2, 0x1006);
    Map_SetAttrRect(g_MineGrid.obj, 0xe, 2, 4, 4, 0, 3);
}

// 0x020f7f68
void MineGrid_PutBottomPatch(void) {
    Map_PutPatch(g_MineGrid.obj, 0xe, 0xd, 0x1008);
    g_GameData->sub5234.flag1 = 1;
}

// 0x020f7fac
void MineGrid_DrawFieldTile(int x, int y) {
    if ((*Mine_GetCell(g_MineGrid.obj->id, x, y) & 0xf) < 0xc) {
        Map_DrawFieldTile(g_MineGrid.obj, x, y, 0x1002);
    }
}

// 0x020f8004
Pets *Pets_Construct(Pets *self, void *scene) {
    MovingEntity_Init(&self->a, 0x34);
    *(void **)&self->a = vtbl_Horse;
    MovingEntity_Init(&self->b, 0x35);
    *(void **)&self->b = vtbl_Pet35;
    self->b.unkB0 = 0;
    self->b.unkB4 = 0;
    self->b.unkB5 = 0;
    self->b.unkB6 = 1;
    self->b.unkB7 = 0;
    self->b.unkB8 = 0;
    MovingEntity_Init(&self->c, 0x36);
    *(void **)&self->c = vtbl_Pet36;
    self->scene = scene;
    self->a.scene = self->scene;
    self->b.scene = self->scene;
    self->c.scene = self->scene;
    self->petEntity = -1;
    return self;
}

// 0x020f809c
Pet36 *Pet36_Dtor(Pet36 *self) {  // Pet36::~Pet36()
    Entity_DtorBase(self);
    return self;
}

// 0x020f80b0
Pet35 *Pet35_Dtor(Pet35 *self) {  // Pet35::~Pet35()
    Entity_DtorBase(self);
    return self;
}

// 0x020f80c4
Horse *Horse_Dtor(Horse *self) {  // Horse::~Horse()
    Entity_DtorBase(self);
    return self;
}

// 0x020f80d8
Pets *Pets_Dtor(Pets *self) {  // Pets::~Pets()
    Entity_DtorBase(&self->c);
    Entity_DtorBase(&self->b);
    Entity_DtorBase(&self->a);
    return self;
}

// 0x020f8100
void Pets_Animate(Pets *self) {
    self->a.vfunc0C(self->scene);
    self->b.vfunc0C(self->scene);
    self->c.vfunc0C(self->scene);
}

// 0x020f8144
void Pets_Draw(Pets *self, MapObj *arg) {
    self->a.vfunc10(arg);
    self->b.vfunc10(arg);
    self->c.vfunc10(arg);
}

// 0x020f8188
void Pets_CheckOnMap(Pets *self, MapObj *map, int which) {
    Horse_LoadGfx(&self->a, map, which);
    Pet35_LoadGfx(&self->b, map, which);
    Pet36_LoadGfx(&self->c, map, which);
}

// 0x020f81c0
void Pets_DailyUpdate(Pets *self) {
    Horse_NewDay(&self->a);
    Pet35_NewDay(&self->b);
    Pet36_NewDay(&self->c);
}

// 0x020f81e0
void Horse_Suspend(Horse *self) {
    int i = 0;
    self->unk7A = 1;
    if (g_GameData->sub5E64.C(i) == 2 || g_GameData->sub5E64.C(i) == 3) {
        self->unk9C = 0;
        self->unk9E = 0;
        Entity_SetAnimSet(self, 0);
        g_GameData->sub5E64.recs[0].unkC = 0;
    }
    if (g_GameData->sub5E64.C(1) == 2) {
        g_GameData->sub5E64.C(1) = 0;
    }
    if (g_GameData->sub5E64.C(2) == 2) {
        g_GameData->sub5E64.C(2) = 0;
    }
}

// 0x020f8278
void Pets_SuspendCarriable(Pets *self) {
    self->b.unk7C = 1;
    self->c.unk78 = 1;
}

// 0x020f8290
void Pets_Resume(Pets *self) {
    MapObj *map = FieldScene_GetMap(self->scene, 1);
    self->a.unk7A = 0;
    self->a.onSubMap = 0;
    self->a.onMainMap = 0;
    Horse_LoadGfx(&self->a, map, 1);
    self->b.unk7C = 0;
    self->b.onMainMap = self->b.onSubMap = 0;
    Pet35_LoadGfx(&self->b, map, 1);
    self->c.onMainMap = self->c.onSubMap = self->c.unk78 = 0;
    Pet36_LoadGfx(&self->c, map, 1);
}

// 0x020f8314
void Pets_ResetShown(Pets *self) {
    self->a.onSubMap = 0;
    self->b.onSubMap = 0;
    self->c.onSubMap = 0;
}

// 0x020f8328
BOOL Pets_FindNear(Pets *self, int map, int x, int y) {
    int dx = x - (FieldScene_GetEntity(self->scene, 0x34)->x >> 8);
    int dy = y - (FieldScene_GetEntity(self->scene, 0x34)->y >> 8);
    if (dx <= 4 && dx >= -4 && dy <= 4 && dy >= -4 && map == g_GameData->entityPos[0x34].map) {
        self->petEntity = 0x34;
        return TRUE;
    }
    dx = x - (FieldScene_GetEntity(self->scene, 0x35)->x >> 8);
    dy = y - (FieldScene_GetEntity(self->scene, 0x35)->y >> 8);
    if (dx <= 4 && dx >= -4 && dy <= 4 && dy >= -4 && map == g_GameData->entityPos[0x35].map) {
        self->petEntity = 0x35;
        return TRUE;
    }
    dx = x - (FieldScene_GetEntity(self->scene, 0x36)->x >> 8);
    dy = y - (FieldScene_GetEntity(self->scene, 0x36)->y >> 8);
    if (dx <= 4 && dx >= -4 && dy <= 4 && dy >= -4 && map == g_GameData->entityPos[0x36].map) {
        self->petEntity = 0x36;
        return TRUE;
    }
    if (self->petEntity == -1) {
        return TRUE;
    }
    return map != g_GameData->entityPos[self->petEntity].map;
}

// 0x020f84d4
void Pets_SendSelectedTo(Pets *self, int a, int b) {
    if (self->petEntity == -1) {
        return;
    }
    s16 love = g_GameData->sub5E64.recs[self->petEntity - 0x34].unk6;
    int tx = FieldScene_GetEntity(self->scene, self->petEntity)->GetTileX();
    int ty = FieldScene_GetEntity(self->scene, self->petEntity)->GetTileY();
    s16 &st = g_GameData->sub5E64.C(*(volatile int *)&self->petEntity - 0x34);
    if (st == 0) {
        st = 2;
    }
    if (self->petEntity == 0x34) {
        self->a.unk7C = a;
        self->a.unk80 = b;
        self->a.unk84 = 1;
        self->a.unk99 = 0;
        if (love > 800) {
            self->a.unk86 = Rand_UpTo(300) + 1500;
        } else if (love > 600) {
            self->a.unk86 = Rand_UpTo(300) + 1200;
        } else if (love > 400) {
            self->a.unk86 = Rand_UpTo(300) + 900;
        } else if (love > 200) {
            self->a.unk86 = Rand_UpTo(300) + 600;
        } else {
            self->a.unk86 = Rand_UpTo(300) + 300;
        }
    } else if (self->petEntity == 0x35) {
        self->b.unk80 = a;
        self->b.unk84 = b;
        self->b.unk88 = 1;
        self->b.unk9D = 0;
        if (love > 800) {
            self->b.unk8A = Rand_UpTo(300) + 1500;
        } else if (love > 600) {
            self->b.unk8A = Rand_UpTo(300) + 1200;
        } else if (love > 400) {
            self->b.unk8A = Rand_UpTo(300) + 900;
        } else if (love > 200) {
            self->b.unk8A = Rand_UpTo(300) + 600;
        } else {
            self->b.unk8A = Rand_UpTo(300) + 300;
        }
    } else if (self->petEntity == 0x36) {
        self->c.unk7C = a;
        self->c.unk80 = b;
        self->c.unk84 = 1;
        self->c.unk99 = 0;
        if (love > 800) {
            self->c.unk86 = Rand_UpTo(300) + 1500;
        } else if (love > 600) {
            self->c.unk86 = Rand_UpTo(300) + 1200;
        } else if (love > 400) {
            self->c.unk86 = Rand_UpTo(300) + 900;
        } else if (love > 200) {
            self->c.unk86 = Rand_UpTo(300) + 600;
        } else {
            self->c.unk86 = Rand_UpTo(300) + 300;
        }
    }
    self->petEntity = -1;
}

// 0x020f877c
void Horse_Place(Horse *self) {
    Entity_LoadCharGfx(self, 1);
    self->onMainMap = 0;
    self->onSubMap = 0;
    Entity_SetAnimSetDir(self, 1, 2);
    self->unk1C = 2;
    Entity_SetTilePos(self, self->GetTileX(), self->GetTileY());
    self->unk18 = 0;
    self->unk1D = 2;
    Entity_SetMap(self, self->GetMap());
    self->unk78 = 3;
    g_GameData->sub5E64.recs[self->id - 0x34].unkC = 0;
    self->unk99 = 0;
    self->unk98 = 0;
    Entity_ClearPosFlags(self, 1);
    self->unk9C = 0;
    self->unkA6 = 0;
    self->unk9E = 0;
    self->unkA8 = 0;
    self->unkA0 = 0;
    self->unkA2 = 0;
    self->unk7A = 0;
}

// 0x020f8898
void Horse_LoadGfx(Horse *self, MapObj *map, int which) {
    self->vfunc18();
    if (g_GameData->sub5E64.recs[self->id - 0x34].unkC == 2) {
        self->unk84 = 0;
        g_GameData->sub5E64.recs[self->id - 0x34].unkC = 0;
    }
    GameData *gd = g_GameData;
    if (gd->sub5E64.recs[self->id - 0x34].unkC == 4) {
        Entity_GetPos(self)->map = gd->entityPos[0].map;
    }
    if (which) {
        self->onMainMap = 0;
        EntityPos *player = &g_GameData->entityPos[0];
        EntityPos *pos = Entity_GetPos(self);
        if (pos->map == player->map) {
            if (g_GameData->sub5E64.recs[self->id - 0x34].unkC == 4) {
                self->onSubMap = 0;
            }
            self->onMainMap = 1;
            if (self->onSubMap) {
                SpriteGfx_ReuseCharacter(0x34, &self->cellAnim, 1);
            } else {
                Entity_LoadCharGfx(self, 1);
                if (g_GameData->sub5E64.recs[self->id - 0x34].unkC == 4) {
                    Entity_SetAnimSetDir(self, 8, 4);
                    self->unk18 = 0;
                    self->unk1D = 2;
                    Entity_GetPos(self)->map = FieldScene_GetEntity(self->scene, 0)->GetMap();
                    if (FieldScene_GetEntity(self->scene, 0)->animSet == 0x12) {
                        Entity_SetAnimSet(self, 2);
                    } else if (FieldScene_GetEntity(self->scene, 0)->animSet == 0x14) {
                        Entity_SetAnimSet(self, 1);
                    } else if (FieldScene_GetEntity(self->scene, 0)->animSet == 0x13) {
                        Entity_SetAnimSet(self, 0);
                    }
                    Entity_SetDir(self, Entity_GetPosConst(FieldScene_GetEntity(self->scene, 0))->dir);
                    Entity_SetFineX(self, FieldScene_GetEntity(self->scene, 0)->x);
                    Entity_SetFineY(self, FieldScene_GetEntity(self->scene, 0)->y);
                } else {
                    Entity_SetAnimSet(self, self->animSet);
                    Entity_SetDir(self, Entity_GetPosConst(self)->dir);
                    self->unk1D = 2;
                }
            }
        }
        if (FieldScene_GetMap(self->scene, 0) != NULL) {
            which = 0;
        }
    }
    if (!which) {
        MapObj *m0 = FieldScene_GetMap(self->scene, 0);
        self->onSubMap = 0;
        if (m0->id == Entity_GetPos(self)->map) {
            self->onSubMap = 1;
            if (self->onMainMap) {
                SpriteGfx_ReuseCharacter(0x34, &self->cellAnim, 0);
            } else {
                Entity_LoadCharGfx(self, 0);
                self->unk18 = 0;
                Entity_SetAnimSet(self, self->animSet);
                Entity_SetDir(self, Entity_GetPosConst(self)->dir);
                self->unk1D = 2;
            }
        }
    }
    UiPos_SetShown(&self->x, self->onMainMap != 0 || self->onSubMap != 0);
}

// 0x020f8c00
void Horse_Animate(Horse *self, void *scene) {  // Horse::vfunc0C
    int dir0 = Entity_GetPosConst(self)->dir;
    u8 r;
    u8 sum;
    u8 i;
    s32 x = self->x;
    s32 y = self->y;
    if (self->unk7A != 0) {
        UiPos_SetShown(&self->x, 0);
        self->unk1D = 0;
        PET_REC(self->id - 0x34).state = 0;
        return;
    }
    if (!EventFlag_Is26ESet()) {
        UiPos_SetShown(&self->x, 0);
        return;
    }
    if (self->onMainMap || self->onSubMap) {
        UiPos_SetShown(&self->x, 1);
    } else {
        UiPos_SetShown(&self->x, 0);
        return;
    }
    MovingEntity_UpdateIcon(self);
    if (self->unkA0 != 0) {
        Entity_SetAnimSet(self, 0);
        return;
    }
    if (self->unkA2 != 0) {
        Entity_SetAnimSet(self, 0);
        self->unk84 = 0;
        if (PET_SCENE_PAIRS(scene)->At(0).b != 0x2e) {
            self->unkA2 = 0;
        } else {
            return;
        }
    }
    Map *map = Entity_FindMap(self, self->scene);
    if (map == NULL) {
        return;
    }
    if (self->onMainMap || self->onSubMap) {
        if (Pet_IsOutside(self)) {
            PetRecOf(&g_GameData->sub5E64, self->id - 0x34).unkE++;
        }
    } else {
        PET_REC(self->id - 0x34).state = 0;
    }
    int rid = *(volatile int *)&self->id;
    PetRec &rec = PetRecOf(&g_GameData->sub5E64, rid - 0x34);
    if ((u32)rec.unkE > 9000) {
        if (rec.love > 0) {
            rec.love = rec.love - 1;
            StateMachine_Post(*(StateMachine **)self->unk74, 0x10);
        }
        PET_REC(self->id - 0x34).unkE = 0;
    }
    PetRec &cur = PetRecOf(&g_GameData->sub5E64, self->id - 0x34);
    switch (cur.state) {
    case 0:
        self->unk84 = 0;
        if (FieldScene_GetEntity(self->scene, 0)->animSet == 0x13) {
            int s1 = *(volatile int *)&self->id;
            PET_REC(s1 - 0x34).unkE = 0;
            int s2 = *(volatile int *)&self->id;
            PET_REC(s2 - 0x34).state = 4;
        } else if (FieldScene_GetEntity(self->scene, 0)->animSet == 0x25) {
            Entity_SetAnimSet(self, 7);
        } else if (self->unk98 == 0) {
            if (PET_ANIM(self)->timer == 0) {
                Entity_SetDir(self, Rand_UpTo(3));
                r = Rand_UpTo(100);
                sum = 0;
                BOOL day = Pet_Hour() >= 6;
                if (day) {
                    day = Pet_Hour() < 21;
                }
                if (day) {
                    i = 0;
                    do {
                        sum += s_Horse_DayOdds[i];
                        if (r <= sum) {
                            break;
                        }
                        i++;
                    } while (i < 6);
                    Entity_SetAnimSet(self, s_Horse_AnimSets[i]);
                    self->unk98 = Rand_Range(s_Horse_DaySecondsMin[i], s_Horse_DaySecondsMax[i]) * 60;
                } else {
                    i = 0;
                    do {
                        sum += s_Horse_NightOdds[i];
                        if (r <= sum) {
                            break;
                        }
                        i++;
                    } while (i < 6);
                    Entity_SetAnimSet(self, s_Horse_AnimSets[i]);
                    self->unk98 = Rand_Range(s_Horse_NightSecondsMin[i], s_Horse_NightSecondsMax[i]) * 60;
                }
            }
        } else {
            switch (self->animSet) {
            case 0:
                break;
            case 1:
                switch (Entity_GetPos(self)->dir) {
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
                break;
            case 2:
                switch (Entity_GetPos(self)->dir) {
                case 0:
                    y -= 0x200;
                    break;
                case 1:
                    x += 0x200;
                    break;
                case 2:
                    y += 0x200;
                    break;
                case 3:
                    x -= 0x200;
                    break;
                }
                break;
            case 3:
                break;
            case 4:
                break;
            case 5:
                break;
            case 6:
                switch (Entity_GetPos(self)->dir) {
                case 0:
                    y -= 0x200;
                    break;
                case 1:
                    x += 0x200;
                    break;
                case 2:
                    y += 0x200;
                    break;
                case 3:
                    x -= 0x200;
                    break;
                }
                if (PET_ANIM(self)->timer == 0) {
                    Entity_SetAnimSet(self, 1);
                }
                break;
            }
            self->unk98--;
            if (PET_ANIM(self)->timer == 0) {
                PET_ANIM(self)->frame = 0;
                SpriteAnim_LoadFrame(PET_ANIM(self));
            }
        }
        break;
    case 1:
        self->unk84 = 0;
        if (FieldScene_GetEntity(self->scene, 0)->animSet == 0x13) {
            int s1 = *(volatile int *)&self->id;
            PET_REC(s1 - 0x34).unkE = 0;
            int s2 = *(volatile int *)&self->id;
            PET_REC(s2 - 0x34).state = 4;
        } else if (FieldScene_GetEntity(self->scene, 0)->animSet == 0x25) {
            Entity_SetAnimSet(self, 7);
        } else if (self->unk6C == 0) {
            if (PET_ANIM(self)->timer == 0) {
                Entity_SetAnimSet(self, 2);
            }
            if (self->unk98 == 0) {
                if (self->unk99 != 0) {
                    self->unk99--;
                } else {
                    u8 d = Entity_GetPosConst(self)->dir;
                    int px = FieldScene_GetEntity(self->scene, 0)->x;
                    Map_ChooseStepDirOtherAxis(map, self->x, self->y, px, FieldScene_GetEntity(self->scene, 0)->y, &d, 3, 0x60, 0x10);
                    Entity_SetDir(self, d);
                    self->unk98 = 0x20;
                    self->unk99 = 1;
                }
            } else {
                switch (Entity_GetPos(self)->dir) {
                case 0:
                    y -= 0x200;
                    break;
                case 1:
                    x += 0x200;
                    break;
                case 2:
                    y += 0x200;
                    break;
                case 3:
                    x -= 0x200;
                    break;
                }
                self->unk98--;
            }
            if (--self->unk9A[0] == 0) {
                PET_REC(self->id - 0x34).state = 0;
                self->unk98 = 0;
                self->unk99 = 0;
            }
        }
        break;
    case 3:
        FieldScene_GetEntity(self->scene, 0);
        FieldScene_GetEntity(self->scene, 0);
        if (FieldScene_GetEntity(self->scene, 0)->animSet == 0x13) {
            self->unk9C = 0;
            self->unk9E = 0;
            self->unk99 = 0;
            self->unk98 = 0;
            PET_REC(self->id - 0x34).state = 4;
        } else if (FieldScene_GetEntity(self->scene, 0)->animSet == 0x25) {
            self->unk9C = 0;
            self->unk9E = 0;
            self->unk99 = 0;
            self->unk98 = 0;
            Entity_SetAnimSet(self, 7);
        } else {
            if (!(g_KeysHeld & 0xf0)) {
                self->unk9C = 0;
            } else if ((g_KeysPressed & 0x2fff) && !(g_KeysPressed & 2)) {
                self->unk9C = 0;
            }
            if (self->unk9C == 1) {
                Entity_SetAnimSet(self, 1);
                GameData *gd = g_GameData;
                switch (gd->entityPos[0].dir) {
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
                Entity_SetDir(self, gd->entityPos[0].dir);
            } else {
                self->unk9C = 0;
                self->unk9E = 0;
                self->unk99 = 0;
                self->unk98 = 0;
                Entity_SetAnimSet(self, 0);
                PET_REC(self->id - 0x34).state = 0;
                break;
            }
                u8 attr = 0;
                int dy = 0;
                switch (Entity_GetPosConst(self)->dir) {
                case 0:
                    dy = -0x1400;
                    attr = Map_GetAttr(map, self->x >> 11, (self->y - 0x1400) >> 11);
                    break;
                case 2:
                    dy = 0x800;
                    attr = Map_GetAttr(map, self->x >> 11, (self->y + 0x800) >> 11);
                    break;
                }
                if ((attr & 0xf0) == 0x10) {
                    s32 wy = self->y;
                    s32 wx = self->x;
                    MapWarp *w = Warp_Find(self->GetMap(), wx, dy + wy, NULL);
                    if (w != NULL) {
                        u8 kind = w->map;
                        if (Entity_GetPos(self)->map != 2 && (kind == 1 || kind == 0x37)) {
                            s32 ax = self->x;
                            s32 ay = self->y;
                            Warp_GetArrivalPos(w, &ax, &ay);
                            if (kind != 1) {
                                ay -= 0x2000;
                            }
                            Entity_SetFinePosMap(self, ax, ay, kind);
                            PET_REC(self->id - 0x34).state = 0;
                            self->unk9C = 0;
                            return;
                        }
                    }
                }
        }
        break;
    case 2: {
        u8 d = Entity_GetPosConst(self)->dir;
        int tx;
        int ty;
        if (self->unk84 != 0) {
            tx = self->unk7C << 8;
            ty = self->unk80 << 8;
        } else {
            tx = FieldScene_GetEntity(self->scene, 0)->x;
            ty = FieldScene_GetEntity(self->scene, 0)->y;
        }
        if (self->unk99 == 0) {
            if (x - 0x800 <= tx + 0x800 && x + 0x800 >= tx - 0x800 && y - 0x800 <= ty + 0x900 &&
                y + 0x800 >= ty - 0x900) {
                self->unk86 = 0;
            }
            self->unk99 = 1;
            self->unk98 = 0;
            Entity_SetAnimSet(self, 1);
            Map_ChooseStepDir(map, x, y, tx, ty, &d, 3, 0x60, 0x10);
            Entity_SetDir(self, d);
        }
        if (self->unk98 < 0x10) {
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
            self->unk98++;
        } else {
            self->unk99--;
        }
        if (self->unk86 != 0) {
            self->unk86--;
        } else {
            self->unk99 = 0;
            self->unk98 = 0;
            PET_REC(self->id - 0x34).state = 0;
        }
        break;
    }
    case 4:
        if (FieldScene_GetEntity(self->scene, 0)->animSet == 0xd) {
            int s5 = *(volatile int *)&self->id;
            PET_REC(s5 - 0x34).state = 5;
            Entity_SetAnimSet(self, 0);
        } else {
            if (FieldScene_GetEntity(self->scene, 0)->animSet == 0x12) {
                Entity_SetAnimSet(self, 2);
            } else if (FieldScene_GetEntity(self->scene, 0)->animSet == 0x14) {
                Entity_SetAnimSet(self, 1);
            } else if (FieldScene_GetEntity(self->scene, 0)->animSet == 0x13) {
                Entity_SetAnimSet(self, 0);
            }
            int pd = Entity_GetPosConst(FieldScene_GetEntity(self->scene, 0))->dir;
            int md = Entity_GetPos(self)->dir;
            if (md != pd) {
                Entity_SetDir(self, Entity_GetPosConst(FieldScene_GetEntity(self->scene, 0))->dir);
            }
            x = FieldScene_GetEntity(self->scene, 0)->x;
            y = FieldScene_GetEntity(self->scene, 0)->y;
        }
        break;
    case 5:
        cur.state = 0;
        self->unk1C = 2;
        Entity_SetAnimSet(self, 1);
        break;
    }
    if (g_GameData->sub5E64.C(self->id - 0x34) != 4 && g_GameData->sub5E64.C(self->id - 0x34) != 5) {
        if (x != self->x || y != self->y) {
            int fx = x >> 8;
            int fy = y >> 8;
            switch (Entity_GetPos(self)->dir) {
            case 0:
                fy -= 8;
                break;
            case 1:
                fx += 7;
                break;
            case 2:
                fy += 6;
                break;
            case 3:
                fx -= 7;
                break;
            }
            int tx = fx >> 3;
            int ty = fy >> 3;
            BOOL walk = TRUE;
            if (!(Map_GetAttr(map, tx, ty) & 0x10)) {
                if (g_GameData->sub5E64.C(self->id - 0x34) != 3 && g_GameData->sub5E64.C(self->id - 0x34) != 2 && (Map_GetAttr(map, tx, ty) & 1) && !(Map_GetAttr(map, tx, ty) & 2)) {
                    int jx = self->x >> 8;
                    int jy = self->y >> 8;
                    switch (dir0) {
                    case 0:
                        jy -= 0x1a;
                        break;
                    case 1:
                        jx += 0x1a;
                        break;
                    case 2:
                        jy += 0x1a;
                        break;
                    case 3:
                        jx -= 0x1a;
                        break;
                    }
                    if (jx << 8 <= 0 || jx << 8 >= map->width << 11 || jy << 8 <= 0 || jy << 8 >= map->height << 11) {
                        x = self->x;
                        y = self->y;
                    } else if (Map_GetAttr(map, jx >> 3, jy >> 3) & 3) {
                        x = self->x;
                        y = self->y;
                    } else {
                        Entity_SetAnimSet(self, 6);
                    }
                    if (self->animSet == 6) {
                        walk = FALSE;
                    } else {
                        walk = TRUE;
                    }
                }
                if (walk) {
                    int t;
                    switch (Entity_GetPosConst(self)->dir) {
                    case 0:
                    case 2:
                        t = (fx - 7) >> 3;
                        if ((u8)(Map_GetAttr(map, t, ty) & 3)) {
                            x += 0x100;
                            if (x > (((t + 1) << 3) + 7) << 8) {
                                x = (((t + 1) << 3) + 7) << 8;
                            }
                        }
                        t = (fx + 7) >> 3;
                        if ((u8)(Map_GetAttr(map, t, ty) & 3)) {
                            x -= 0x100;
                            if (x < ((t << 3) - 8) << 8) {
                                x = ((t << 3) - 8) << 8;
                            }
                        }
                        break;
                    case 1:
                    case 3:
                        t = (fy - 8) >> 3;
                        if ((u8)(Map_GetAttr(map, tx, t) & 3)) {
                            y += 0x100;
                            if (y > (((t + 1) << 3) + 8) << 8) {
                                y = (((t + 1) << 3) + 8) << 8;
                            }
                        }
                        t = (fy + 6) >> 3;
                        if ((u8)(Map_GetAttr(map, tx, t) & 3)) {
                            y -= 0x100;
                            if (y < ((t << 3) - 7) << 8) {
                                y = ((t << 3) - 7) << 8;
                            }
                        }
                        break;
                    }
                }
                if ((Map_GetAttr(map, tx, ty) & 3) && walk == TRUE) {
                    switch (Entity_GetPosConst(self)->dir) {
                    case 0:
                        y = (((ty + 1) << 3) + 8) << 8;
                        break;
                    case 1:
                        x = ((tx << 3) - 8) << 8;
                        break;
                    case 2:
                        y = ((ty << 3) - 7) << 8;
                        break;
                    case 3:
                        x = (((tx + 1) << 3) + 7) << 8;
                        break;
                    }
                }
                if (x <= 0 || x >= map->width << 11 || y >= map->height << 11 || y <= 0) {
                    x = self->x;
                    y = self->y;
                }
            } else {
                x = self->x;
                y = self->y;
            }
        } else {
            x = self->x;
            y = self->y;
        }
    }
    Entity_SetFineX(self, x);
    Entity_SetFineY(self, y);
    Entity_Animate(self, PET_REC(self->id - 0x34).state == 0);
}

// 0x020f9e58
void Horse_NewDay(Horse *self) {
    self->onMainMap = self->onSubMap = 0;
    Entity_SetAnimSetDir(self, 1, 2);
    self->unk1C = 2;
    self->unk18 = 0;
    self->unk1D = 2;
    if (Pet_IsOutside(self) && Entity_GetPos(self)->map != 1) {
        Entity_SetTilePos(self, 0x290, 0x218);
        Entity_GetPos(self)->map = 1;
    }
    self->unk9C = 0;
    self->unk9E = 0;
    self->unk99 = 0;
    self->unk98 = 0;
    self->unk7A = 0;
    PetById(*(volatile int *)&self->id).state = 0;
    PetById(*(volatile int *)&self->id).unk8 = 0;
    PetById(*(volatile int *)&self->id).unk9 = 0;
    PetById(*(volatile int *)&self->id).unk14 = 0;
    PetById(*(volatile int *)&self->id).unk15 = 0;
    PetById(*(volatile int *)&self->id).unk16 = 0;
    PetById(*(volatile int *)&self->id).unk14 = 0;
    PetById(*(volatile int *)&self->id).unkE = 0;
    if (Entity_GetPos(self)->map != 0x30 &&
        (Weather_GetToday() == 1 || Weather_GetToday() == 3 || Weather_GetToday() == 4)) {
        s16 &love = g_GameData->sub5E64.Six(*(volatile int *)&self->id - 0x34);
        if (love > 3) {
            love = love - 3;
        } else {
            love = 0;
        }
        StateMachine_Post(*(StateMachine **)self->unk74, 0x10);
    }
    MapObj *map = FieldScene_GetMap(self->scene, 0);
    if (map != NULL) {
        Horse_LoadGfx(self, map, 0);
    }
}

// 0x020fa090
void Horse_Draw(Horse *self, MapObj *map) {  // Horse::vfunc10
    Entity_Draw(self, map, MapSprite_GetBaseY(&self->x), self->unk78);
    MovingEntity_DrawIcon(self, map, MapSprite_GetBaseY(self->unk40), self->unk78);
}

// 0x020fa0d8
void Horse_HitByTool(Horse *self) {
    switch (Player_GetTool()->id) {
    case 0:
    case 2:
    case 3:
    case 4:
    case 8:
        break;
    default:
        return;
    }
    EntityPos *player = &g_GameData->entityPos[0];
    int px = g_GameData->entityPos[0].x;
    int py = player->y;
    int x = self->GetTileX();
    int y = self->GetTileY();
    switch (player->dir) {
    case 0:
        if (px - 8 > x) return;
        if (px + 8 < x) return;
        if (py - 0x18 > y) return;
        if (py < y) return;
        break;
    case 1:
        if (px > x) return;
        if (px + 0x18 < x) return;
        if (py + 8 < y) return;
        if (py - 8 > y) return;
        break;
    case 2:
        if (px - 8 > x) return;
        if (px + 8 < x) return;
        if (py > y) return;
        if (py + 0x18 < y) return;
        break;
    case 3:
        if (px - 0x18 > x) return;
        if (px < x) return;
        if (py + 8 < y) return;
        if (py - 8 > y) return;
        break;
    }
    self->unk9A[0] = 0x58;
    PetById(*(volatile int *)&self->id).state = 1;
    s16 &love = PetLove(*(volatile int *)&self->id);
    if (love > 40) {
        love = love - 40;
    } else {
        love = 0;
    }
    StateMachine_Post(*(StateMachine **)self->unk74, 0x10);
    self->vfunc14(2, 0x3c);
    self->unk99 = 0;
    self->unk98 = 0;
    Entity_SetAnimSet(self, 0);
}

// 0x020fa33c
void Horse_Bump(Horse *self) {
    GameData *gd = g_GameData;
    s16 &st = gd->sub5E64.C(self->id - 0x34);
    EntityPos *player = &gd->entityPos[0];
    if (st >= 4) {
        return;
    }
    if (g_KeysPressed & 2) {
        return;
    }
    if (g_KeysHeld & 2) {
        return;
    }
    if (self->unk9C == 1) {
        return;
    }
    st = 3;
    self->unk9C = 1;
    self->unkA8 = 1;
    self->unkA6 = player->dir;
    int x;
    int y;
    int px = player->x << 8;
    int py = player->y << 8;
    x = self->x;
    y = self->y;
    switch (Entity_GetPosConst(FieldScene_GetEntity(self->scene, 0))->dir) {
    case 0:
        if (y != py - 0x1100) return;
        if (px - 0x800 > x + 0x700) return;
        if (px + 0x800 < x - 0x700) return;
        Entity_SetAnimSet(self, 1);
        break;
    case 2:
        if (y != py + 0x1100) return;
        if (px - 0x800 > x + 0x700) return;
        if (px + 0x800 < x - 0x700) return;
        Entity_SetAnimSet(self, 1);
        break;
    case 1:
        if (x != px + 0x1000) return;
        if (py - 0x800 > y + 0x800) return;
        if (py + 0x800 < y - 0x800) return;
        Entity_SetAnimSet(self, 1);
        break;
    case 3:
        if (x != px - 0x1000) return;
        if (py - 0x800 > y + 0x800) return;
        if (py + 0x800 < y - 0x800) return;
        Entity_SetAnimSet(self, 1);
        break;
    }
}

// 0x020fa504
void Horse_NoticePlayer(Horse *self) {
    s16 love;
    EntityPos *player = &g_GameData->entityPos[0];
    if (player->map != Entity_GetPos(self)->map) {
        return;
    }
    love = PET_REC(self->id - 0x34).love;
    int px = player->x;
    int py = player->y;
    int x = self->GetTileX();
    int y = self->GetTileY();
    int range;
    if (love > 800) {
        range = 0x1e8;
    } else if (love > 600) {
        range = 0xf8;
    } else if (love > 400) {
        range = 0xa8;
    } else if (love > 200) {
        range = 0x68;
    } else {
        range = 0x38;
    }
    if (x - range > px) return;
    if (x + range < px) return;
    if (y - range > py) return;
    if (y + range < py) return;
    if (PET_REC(self->id - 0x34).state == 0) {
        self->vfunc14(2, 0x3c);
    }
    PET_REC(self->id - 0x34).state = 2;
    self->unk99 = 0;
    if (love > 800) {
        self->unk86 = Rand_UpTo(300) + 1500;
    } else if (love > 600) {
        self->unk86 = Rand_UpTo(300) + 1200;
    } else if (love > 400) {
        self->unk86 = Rand_UpTo(300) + 900;
    } else if (love > 200) {
        self->unk86 = Rand_UpTo(300) + 600;
    } else {
        self->unk86 = Rand_UpTo(300) + 300;
    }
    PetRec &rec = PetRecOf(&g_GameData->sub5E64, *(volatile int *)&self->id - 0x34);
    if (rec.unk16 == 0) {
        rec.unk16 = 1;
        int id = self->id;
        Unk5E64 *pets = &g_GameData->sub5E64;
        s16 v = pets->Six(id - 0x34) + 1;
        if (v > 1000) {
            v = 1000;
        }
        pets->Six((u32)id - 0x34) = v;
        StateMachine_Post(*(StateMachine **)self->unk74, 0x10);
    }
    self->unk7C = px;
    self->unk80 = py;
}

// 0x020fa798
void Pet35_Place(Pet35 *self) {
    Entity_LoadCharGfx(self, 1);
    self->onMainMap = 0;
    self->onSubMap = 0;
    Entity_SetAnimSetDir(self, 1, 2);
    self->unk1C = 3;
    Entity_SetTilePos(self, self->GetTileX(), self->GetTileY());
    self->unk18 = 0;
    self->unk1D = 2;
    Entity_SetMap(self, self->GetMap());
    self->unkA4 = 3;
    self->unk9D = 0;
    self->unk9C = 0;
    PetIcon_Init((PetIcon *)self->unkA8);
    self->unkA0 = 0;
    self->unk7C = 0;
    PET_REC(self->id - 0x34).state = 0;
}

// 0x020fa89c
void Pet35_ResetAnim(Pet35 *self) {
    PET_REC(self->id - 0x34).state = 0;
    Entity_LoadCharGfx(self, 1);
    self->unk18 = 0;
    self->unk1D = 2;
    Entity_SetAnimSet(self, self->animSet);
    Entity_SetDir(self, Entity_GetPosConst(self)->dir);
}

// 0x020fa908
void Pet35_LoadGfx(Pet35 *self, MapObj *map, int which) {
    self->vfunc18();
    if (PET_REC(self->id - 0x34).state == 2) {
        self->unk88 = 0;
        PET_REC(self->id - 0x34).state = 0;
    }
    if (which) {
        self->onMainMap = 0;
        GameData *gd = g_GameData;
        if (gd->unk24 == 0x35) {
            Entity_GetPos(self)->map = gd->entityPos[0].map;
            if (Entity_GetPos(self)->map > 0x39 && Entity_GetPos(self)->map < 0x41) {
                PetRecOf(&g_GameData->sub5E64, self->id - 0x34).unk10 = Mine_GetId();
                PetRecOf(&g_GameData->sub5E64, self->id - 0x34).unk12 = Mine_GetFloor();
            }
            self->onSubMap = 0;
        }
        EntityPos *player = &g_GameData->entityPos[0];
        EntityPos *pos = Entity_GetPos(self);
        if (pos->map == player->map) {
            if (Entity_GetPos(self)->map > 0x39 && Entity_GetPos(self)->map < 0x41) {
                if (PetRecOf(&g_GameData->sub5E64, self->id - 0x34).unk10 == Mine_GetId() &&
                    PetRecOf(&g_GameData->sub5E64, self->id - 0x34).unk12 == Mine_GetFloor()) {
                    self->onMainMap = 1;
                    if (self->onSubMap) {
                        SpriteGfx_ReuseCharacter(0x35, &self->cellAnim, 1);
                    } else {
                        Entity_LoadCharGfx(self, 1);
                        self->unk18 = 0;
                        self->unk1D = 2;
                        Entity_SetAnimSet(self, self->animSet);
                        Entity_SetDir(self, Entity_GetPosConst(self)->dir);
                    }
                }
            } else {
                self->onMainMap = 1;
                if (self->onSubMap) {
                    SpriteGfx_ReuseCharacter(0x35, &self->cellAnim, 1);
                } else {
                    Entity_LoadCharGfx(self, 1);
                    self->unk18 = 0;
                    self->unk1D = 2;
                    Entity_SetAnimSet(self, self->animSet);
                    Entity_SetDir(self, Entity_GetPosConst(self)->dir);
                }
            }
        }
        MapObj *m = FieldScene_GetMap(self->scene, 0);
        if (m != NULL) {
            Pet35_LoadGfx(self, m, 0);
            return;
        }
    } else {
        self->onSubMap = 0;
        if (map->id == Entity_GetPos(self)->map) {
            self->onSubMap = 1;
            if (self->onMainMap) {
                SpriteGfx_ReuseCharacter(0x35, &self->cellAnim, 0);
            } else {
                Entity_LoadCharGfx(self, 0);
                self->unk18 = 0;
                self->unk1D = 2;
                Entity_SetAnimSet(self, self->animSet);
                Entity_SetDir(self, Entity_GetPosConst(self)->dir);
            }
        }
    }
    UiPos_SetShown(&self->x, self->onMainMap != 0 || self->onSubMap != 0);
}

// 0x020fac64
static inline void PetIcon_Set(PetIcon *icon, int kind, int dir, s32 x, s32 y) { PetIcon_PlayAt(icon, kind, dir, x, y); }
void Pet35_Animate(Pet35 *self, void *scene) {  // Pet35::vfunc0C
    int dir0 = Entity_GetPos(self)->dir;
    u8 r;
    u8 sum;
    u8 i;
    if (self->unk7C != 0) {
        PET_REC(self->id - 0x34).state = 0;
        return;
    }
    if (self->onMainMap || self->onSubMap) {
        self->unkA4 = 3;
        self->unk1C = 3;
        UiPos_SetShown(&self->x, 1);
    } else {
        UiPos_SetShown(&self->x, 0);
        return;
    }
    GameData *gd = g_GameData;
    if (gd->unk24 == 0x35) {
        ((PetRec *)gd->sub5E64.recs)[self->id - 0x34].unkE = 0;
        self->unk88 = 0;
        int sid = *(volatile int *)&self->id;
        PET_REC(sid - 0x34).state = 0;
        self->vfunc18();
        Entity_SetAnimSetDir(self, 0xc, Entity_GetPosConst(FieldScene_GetEntity(scene, 0))->dir);
        self->unkA4 = 2;
        self->unk1C = 2;
        return;
    }
    Map *map = Entity_FindMap(self, self->scene);
    if (map == NULL) {
        return;
    }
    s32 x = self->x;
    s32 y = self->y;
    if (self->unkDA != 0) {
        self->unk88 = 0;
        PET_REC(self->id - 0x34).state = 0;
        PET_GD8E40()->unkC = 0;
        self->unkDA = 0;
        self->unkDB = 0;
    }
    if (self->onMainMap || self->onSubMap) {
        if (Pet_IsOutside(self)) {
            PetRecOf(&g_GameData->sub5E64, self->id - 0x34).unkE++;
        }
    } else {
        PET_REC(self->id - 0x34).state = 0;
    }
    int rid = *(volatile int *)&self->id;
    PetRec &rec = PetRecOf(&g_GameData->sub5E64, rid - 0x34);
    if ((u32)rec.unkE > 9000) {
        if (rec.love > 0) {
            rec.love = rec.love - 1;
            StateMachine_Post(*(StateMachine **)self->unk74, 0x10);
        }
        PET_REC(self->id - 0x34).unkE = 0;
    }
    int sw = *(volatile int *)&self->id;
    switch (PET_REC(sw - 0x34).state) {
    case 0: {
        self->unk88 = 0;
        if (self->unkD8 != 0) {
            int chance;
            int k = self->id;
            if (PET_PETS()->B17(k - 0x34) < 0x34) {
                self->unk8A = 0x1e0;
                chance = 0x32;
            } else if (PET_PETS()->B17(k - 0x34) < 0x68) {
                self->unk8A = 0x2d0;
                chance = 0x32;
            } else if (PET_PETS()->B17(self->id - 0x34) < 0x9c) {
                self->unk8A = 0x3c0;
                chance = 0x50;
            } else if (PET_PETS()->B17(self->id - 0x34) < 0xd0) {
                self->unk8A = 0x5a0;
                chance = 0x64;
            } else if (PET_PETS()->B17(self->id - 0x34) < 0x100) {
                self->unk8A = 0x5a0;
                chance = 0x64;
            }
            if (Rand_Chance(chance)) {
                int i5 = *(volatile int *)&self->id;
                PET_REC(i5 - 0x34).state = 6;
                int i6 = *(volatile int *)&self->id;
                PetRec &r6 = PetRecOf(&g_GameData->sub5E64, i6 - 0x34);
                if (r6.unk15 == 0) {
                    r6.unk15 = 1;
                    int v = PET_PETS()->B17(self->id - 0x34) + 1;
                    if (v > 0xff) {
                        v = 0xff;
                    }
                    PET_PETS()->B17((u32)self->id - 0x34) = v;
                }
            }
            self->unkD8 = 0;
        }
        BOOL night = FALSE;
        if (Pet_Hour() > 20 && (s8)g_GameData->unk61E8[2] > 0) {
            night = TRUE;
        }
        if (night) {
            int range = 0x10;
            if (PET_PETS()->B17(1) < 0x34) {
                range = 0x30;
            } else if (PET_PETS()->B17(1) < 0x68) {
                range = 0x60;
            } else if (PET_PETS()->B17(1) < 0x9c) {
                range = 0xa0;
            } else if (PET_PETS()->B17(1) < 0xd0) {
                range = 0xf0;
            } else if (PET_PETS()->B17(1) < 0x100) {
                range = 0x1e0;
            }
            if (range + (self->x >> 8) >= FieldScene_GetEntity(self->scene, 0xaf)->x >> 8 &&
                (self->x >> 8) - range <= FieldScene_GetEntity(self->scene, 0xaf)->x >> 8 &&
                range + (self->y >> 8) >= FieldScene_GetEntity(self->scene, 0xaf)->y >> 8 &&
                (self->y >> 8) - range <= FieldScene_GetEntity(self->scene, 0xaf)->y >> 8) {
                PET_REC(self->id - 0x34).state = 7;
            }
        }
        if (self->unk9C == 0) {
            if (PET_ANIM(self)->timer == 0) {
                Entity_SetDir(self, Rand_UpTo(3));
                r = Rand_UpTo(100);
                sum = 0;
                BOOL day = Pet_Hour() >= 6;
                if (day) {
                    day = Pet_Hour() < 21;
                }
                if (day) {
                    i = 0;
                    do {
                        sum += s_Dog_DayOdds[i];
                        if (r <= sum) {
                            break;
                        }
                        i++;
                    } while (i < 11);
                    Entity_SetAnimSet(self, s_Dog_AnimSets[i]);
                    self->unk9C = Rand_Range(s_Dog_DaySecondsMin[i], s_Dog_DaySecondsMax[i]) * 60;
                } else {
                    i = 0;
                    do {
                        sum += s_Dog_NightOdds[i];
                        if (r <= sum) {
                            break;
                        }
                        i++;
                    } while (i < 11);
                    Entity_SetAnimSet(self, s_Dog_AnimSets[i]);
                    self->unk9C = Rand_Range(s_Dog_NightSecondsMin[i], s_Dog_NightSecondsMax[i]) * 60;
                }
            }
        } else {
            switch (self->animSet) {
            case 0:
                break;
            case 1:
                switch (Entity_GetPos(self)->dir) {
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
                break;
            case 2:
                switch (Entity_GetPos(self)->dir) {
                case 0:
                    y -= 0x180;
                    break;
                case 1:
                    x += 0x180;
                    break;
                case 2:
                    y += 0x180;
                    break;
                case 3:
                    x -= 0x180;
                    break;
                }
                break;
            case 3:
                break;
            case 4:
                break;
            case 5:
                break;
            case 6:
                break;
            case 7:
                break;
            case 8:
                break;
            case 13:
                switch (Entity_GetPos(self)->dir) {
                case 0:
                    y -= 0x200;
                    break;
                case 1:
                    x += 0x200;
                    break;
                case 2:
                    y += 0x200;
                    break;
                case 3:
                    x -= 0x200;
                    break;
                }
                if (PET_ANIM(self)->timer == 0) {
                    Entity_SetAnimSet(self, 1);
                }
                break;
            case 9:
                if (PET_ANIM(self)->timer == 0) {
                    Entity_SetAnimSet(self, 10);
                }
                break;
            case 10:
                break;
            case 11:
                break;
            case 12:
                break;
            }
            self->unk9C--;
            if (PET_ANIM(self)->timer == 0) {
                PET_ANIM(self)->frame = 0;
                SpriteAnim_LoadFrame(PET_ANIM(self));
            }
        }
        break;
    }
    case 1:
        self->unk88 = 0;
        if (self->unk6C != 0) {
            break;
        }
        if (PET_ANIM(self)->timer == 0) {
            Entity_SetAnimSet(self, 2);
        }
        if (self->unk9C == 0) {
            if (self->unk9D != 0) {
                self->unk9D--;
            } else {
                u8 d = Entity_GetPosConst(self)->dir;
                int px = FieldScene_GetEntity(self->scene, 0)->x;
                Map_ChooseStepDirOtherAxis(map, self->x, self->y, px, FieldScene_GetEntity(self->scene, 0)->y, &d, 3, 0x60, 0x10);
                Entity_SetDir(self, d);
                self->unk9C = 0x20;
                self->unk9D = 1;
            }
        } else {
            switch (Entity_GetPos(self)->dir) {
            case 0:
                y -= 0x200;
                break;
            case 1:
                x += 0x200;
                break;
            case 2:
                y += 0x200;
                break;
            case 3:
                x -= 0x200;
                break;
            }
            self->unk9C--;
        }
        if (--self->unk9E[0] == 0) {
            PET_REC(self->id - 0x34).state = 0;
            self->unk9C = 0;
            self->unk9D = 0;
        }
        break;
    case 2: {
        u8 d = Entity_GetPosConst(self)->dir;
        int tx;
        int ty;
        if (self->unk88 != 0) {
            tx = self->unk80 << 8;
            ty = self->unk84 << 8;
        } else {
            tx = FieldScene_GetEntity(self->scene, 0)->x;
            ty = FieldScene_GetEntity(self->scene, 0)->y;
        }
        if (self->unk9D == 0) {
            if (x - 0x800 <= tx + 0x800 && x + 0x800 >= tx - 0x800 && y - 0x800 <= ty + 0x900 &&
                y + 0x800 >= ty - 0x900) {
                self->unk8A = 0;
                self->unkDA = 1;
            }
            self->unk9D = 1;
            self->unk9C = 0;
            Entity_SetAnimSet(self, 1);
            Map_ChooseStepDir(map, x, y, tx, ty, &d, 3, 0x60, 0x10);
            Entity_SetDir(self, d);
        }
        if (self->unk9C < 0x10) {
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
            self->unk9C++;
        } else {
            self->unk9D--;
        }
        if (self->unk8A != 0) {
            self->unk8A--;
        } else {
            self->unk9D = 0;
            self->unk9C = 0;
            PET_REC(self->id - 0x34).state = 0;
        }
        break;
    }
    case 6: {
        u8 d = Entity_GetPosConst(self)->dir;
        if (self->unk9D == 0) {
            if (x <= PET_ICON(self)->unk0 + 0x1000 && x >= PET_ICON(self)->unk0 - 0x1000 &&
                y <= PET_ICON(self)->unk4 + 0x1000 && y >= PET_ICON(self)->unk4 - 0x1000) {
                self->unk8A = 0x5a0;
                if (Rand_Chance(100)) {
                    PetIcon_Show(PET_ICON(self));
                    PET_REC(self->id - 0x34).state = 2;
                    self->unk9D = 0;
                    d = 0xb;
                    int px = FieldScene_GetEntity(self->scene, 0)->x;
                    Map_ChooseStepDir(map, x, y, px, FieldScene_GetEntity(self->scene, 0)->y, &d, 3, 0x60, 0x10);
                    Entity_SetDir(self, d);
                } else {
                    PET_REC(self->id - 0x34).state = 0;
                    self->unk8A = 0;
                }
                break;
            }
            self->unk9D = 1;
            self->unk9C = 0;
            Entity_SetAnimSet(self, 1);
            Map_ChooseStepDir(map, x, y, PET_ICON(self)->unk0, PET_ICON(self)->unk4, &d, 3, 0x60, 0x10);
            Entity_SetDir(self, d);
        }
        if (self->unk9C < 8) {
            switch (Entity_GetPosConst(self)->dir) {
            case 0:
                y -= 0x200;
                break;
            case 1:
                x += 0x200;
                break;
            case 2:
                y += 0x200;
                break;
            case 3:
                x -= 0x200;
                break;
            }
            self->unk9C++;
        } else {
            self->unk9D--;
        }
        if (self->unk8A != 0) {
            self->unk8A--;
        } else {
            self->unk9D = 0;
            self->unk9C = 0;
            PET_REC(self->id - 0x34).state = 0;
        }
        break;
    }
    case 7: {
        u8 d = Entity_GetPosConst(self)->dir;
        int tx = FieldScene_GetEntity(self->scene, 0xaf)->x;
        int ty = FieldScene_GetEntity(self->scene, 0xaf)->y;
        if (self->unk9D == 0) {
            if (x - 0x700 <= tx + 0x1700 && x + 0x700 >= tx - 0x1700 && y - 0x800 <= ty + 0x1800 &&
                y + 0x800 >= ty - 0x1800) {
                if ((s8)g_GameData->unk61E8[2] > 0) {
                    self->unkA0 = 0;
                    self->unk9D = 0;
                    self->unk9C = 0;
                    PET_REC(self->id - 0x34).state = 0;
                } else {
                    Prowler_HitByPet35(self->unk78);
                    self->unkA0 = 1;
                }
            }
            if (self->unkA0 != 0) {
                if (PET_PETS()->B17(1) < 0x34) {
                    self->unk9D = 0xf0;
                } else if (PET_PETS()->B17(1) < 0x68) {
                    self->unk9D = 0xb4;
                } else if (PET_PETS()->B17(1) < 0x9c) {
                    self->unk9D = 0x78;
                } else if (PET_PETS()->B17(1) < 0xd0) {
                    self->unk9D = 0x3c;
                } else if (PET_PETS()->B17(1) < 0x100) {
                    self->unk9D = 0x1e;
                }
            } else {
                self->unk9D = 0x1c;
            }
            self->unk9C = 0;
            Entity_SetAnimSet(self, 1);
            Map_ChooseStepDir(map, x, y, tx, ty, &d, 3, 0x60, 0x10);
            Entity_SetDir(self, d);
        }
        if (self->unk9C < 8) {
            int step = PET_REC(self->id - 0x34).unk17 < 0x80 ? 0x100 : 0x200;
            switch (Entity_GetPosConst(self)->dir) {
            case 0:
                y -= step;
                break;
            case 1:
                x += step;
                break;
            case 2:
                y += step;
                break;
            case 3:
                x -= step;
                break;
            }
            self->unk9C++;
        } else {
            self->unk9D--;
        }
        break;
    }
    }
    if (x != self->x || y != self->y) {
        int fx = x >> 8;
        int fy = y >> 8;
        switch (Entity_GetPos(self)->dir) {
        case 0:
            fy -= 8;
            break;
        case 1:
            fx += 7;
            break;
        case 2:
            fy += 6;
            break;
        case 3:
            fx -= 7;
            break;
        }
        int tx = fx >> 3;
        int ty = fy >> 3;
        BOOL walk = TRUE;
        if ((Map_GetAttr(map, tx, ty) & 0xf0) != 0x10) {
            if (PET_REC(self->id - 0x34).state == 2 && (Map_GetAttr(map, tx, ty) & 1) &&
                !(Map_GetAttr(map, tx, ty) & 2)) {
                int jx = self->x >> 8;
                int jy = self->y >> 8;
                switch (dir0) {
                case 0:
                    jy -= 0x1a;
                    break;
                case 1:
                    jx += 0x1a;
                    break;
                case 2:
                    jy += 0x1a;
                    break;
                case 3:
                    jx -= 0x1a;
                    break;
                }
                if (jx << 8 <= 0 || jx << 8 >= map->width << 11 || jy << 8 <= 0 || jy << 8 >= map->height << 11) {
                    x = self->x;
                    y = self->y;
                } else if (Map_GetAttr(map, jx >> 3, jy >> 3) & 3) {
                    x = self->x;
                    y = self->y;
                } else {
                    Entity_SetAnimSet(self, 0xd);
                }
                if (self->animSet == 0xd) {
                    walk = FALSE;
                } else {
                    walk = TRUE;
                }
            }
            if (walk) {
                int t;
                switch (Entity_GetPosConst(self)->dir) {
                case 0:
                case 2:
                    t = (fx - 7) >> 3;
                    if ((u8)(Map_GetAttr(map, t, ty) & 3)) {
                        x += 0x100;
                        if (x > (((t + 1) << 3) + 7) << 8) {
                            x = (((t + 1) << 3) + 7) << 8;
                        }
                    }
                    t = (fx + 7) >> 3;
                    if ((u8)(Map_GetAttr(map, t, ty) & 3)) {
                        x -= 0x100;
                        if (x < ((t << 3) - 8) << 8) {
                            x = ((t << 3) - 8) << 8;
                        }
                    }
                    break;
                case 1:
                case 3:
                    t = (fy - 8) >> 3;
                    if ((u8)(Map_GetAttr(map, tx, t) & 3)) {
                        y += 0x100;
                        if (y > (((t + 1) << 3) + 8) << 8) {
                            y = (((t + 1) << 3) + 8) << 8;
                        }
                    }
                    t = (fy + 6) >> 3;
                    if ((u8)(Map_GetAttr(map, tx, t) & 3)) {
                        y -= 0x100;
                        if (y < ((t << 3) - 7) << 8) {
                            y = ((t << 3) - 7) << 8;
                        }
                    }
                    break;
                }
            }
            if ((Map_GetAttr(map, tx, ty) & 3) && walk == TRUE) {
                switch (Entity_GetPos(self)->dir) {
                case 0:
                    y = (((ty + 1) << 3) + 8) << 8;
                    break;
                case 1:
                    x = ((tx << 3) - 8) << 8;
                    break;
                case 2:
                    y = ((ty << 3) - 7) << 8;
                    break;
                case 3:
                    x = (((tx + 1) << 3) + 7) << 8;
                    break;
                }
            }
        } else {
            x = self->x;
            y = self->y;
        }
    }
    Entity_SetFineX(self, x);
    Entity_SetFineY(self, y);
    Entity_Animate(self, PET_REC(self->id - 0x34).state == 0);
    MovingEntity_UpdateIcon(self);
    s32 py = self->y;
    s32 px = self->x;
    PetIcon_Set(PET_ICON(self), self->animSet, Entity_GetPosConst(self)->dir, px, py);
}

// 0x020fc0e4
void Pet35_NewDay(Pet35 *self) {
    self->onMainMap = self->onSubMap = 0;
    int mapId = FieldScene_GetMap(self->scene, 1)->id;
    if (mapId == Entity_GetPos(self)->map) {
        Entity_LoadCharGfx(self, 1);
        self->onMainMap = 1;
        Entity_SetAnimSetDir(self, 1, 2);
    }
    UiPos_SetShown(&self->x, self->onMainMap);
    self->unk1C = 3;
    self->unk18 = 0;
    self->unk1D = 2;
    if (Pet_IsOutside(self) && Entity_GetPos(self)->map != 1 && g_GameData->unk24 != 0x35) {
        Entity_SetTilePos(self, 0x290, 0x218);
        Entity_GetPos(self)->map = 1;
    }
    self->unk9D = 0;
    self->unk9C = 0;
    self->unk7C = 0;
    PET_REC(self->id - 0x34).state = 0;
    PetIcon_Init(PET_ICON(self));
    self->unkA0 = 0;
    PetById(*(volatile int *)&self->id).unk8 = 0;
    PetById(*(volatile int *)&self->id).unk9 = 0;
    PetById(*(volatile int *)&self->id).unk15 = 0;
    PetById(*(volatile int *)&self->id).unk16 = 0;
    PetById(*(volatile int *)&self->id).unk14 = 0;
    PetById(*(volatile int *)&self->id).unkE = 0;
    if (Entity_GetPos(self)->map != 0x30 &&
        (Weather_GetToday() == 1 || Weather_GetToday() == 3 || Weather_GetToday() == 4)) {
        s16 &love = g_GameData->sub5E64.Six(*(volatile int *)&self->id - 0x34);
        if (love > 3) {
            love = love - 3;
        } else {
            love = 0;
        }
        StateMachine_Post(*(StateMachine **)self->unk74, 0x10);
    }
    MapObj *map = FieldScene_GetMap(self->scene, 0);
    if (map != NULL) {
        Pet35_LoadGfx(self, map, 0);
    }
}

// 0x020fc370
void Pet35_Draw(Pet35 *self, MapObj *map) {  // Pet35::vfunc10
    Entity_Draw(self, map, MapSprite_GetBaseY(&self->x), self->unkA4);
    MovingEntity_DrawIcon(self, map, MapSprite_GetBaseY(self->unk40), self->unkA4);
    if (!PET_ICON(self)->unk33) {
        return;
    }
    if (map->id != g_GameData->entityPos[0].map) {
        return;
    }
    SpriteMgr_Add(g_SpriteMgr, 3, (u16)((u16)(PET_ICON(self)->unk4 >> 8) + (u16)(PET_ICON(self)->unk8 >> 8)),
                  PET_ICON(self), 0);
}

// 0x020fc420
void Pet35_HitByTool(Pet35 *self) {
    switch (Player_GetTool()->id) {
    case 0:
    case 2:
    case 3:
    case 4:
    case 8:
        break;
    default:
        return;
    }
    EntityPos *player = &g_GameData->entityPos[0];
    if (g_GameData->entityPos[0].map != g_GameData->entityPos[0x35].map) {
        return;
    }
    int px = player->x;
    int py = player->y;
    int x = self->GetTileX();
    int y = self->GetTileY();
    switch (player->dir) {
    case 0:
        if (px - 8 > x) return;
        if (px + 8 < x) return;
        if (py - 0x18 > y) return;
        if (py < y) return;
        break;
    case 1:
        if (px > x) return;
        if (px + 0x18 < x) return;
        if (py + 8 < y) return;
        if (py - 8 > y) return;
        break;
    case 2:
        if (px - 8 > x) return;
        if (px + 8 < x) return;
        if (py > y) return;
        if (py + 0x18 < y) return;
        break;
    case 3:
        if (px - 0x18 > x) return;
        if (px < x) return;
        if (py + 8 < y) return;
        if (py - 8 > y) return;
        break;
    }
    self->unk9E[0] = 0x58;
    PetById(*(volatile int *)&self->id).state = 1;
    s16 &love = PetLove(*(volatile int *)&self->id);
    if (love > 40) {
        love = love - 40;
    } else {
        love = 0;
    }
    StateMachine_Post(*(StateMachine **)self->unk74, 0x10);
    self->vfunc14(2, 0x3c);
    self->unk9D = 0;
    self->unk9C = 0;
    Entity_SetAnimSet(self, 0);
}

// 0x020fc69c
void Pet35_NoticePlayer(Pet35 *self) {
    s16 love;
    EntityPos *player = &g_GameData->entityPos[0];
    if (player->map != Entity_GetPos(self)->map) {
        return;
    }
    love = PET_REC(self->id - 0x34).love;
    int px = player->x;
    int py = player->y;
    int x = self->GetTileX();
    int y = self->GetTileY();
    int range;
    if (love > 800) {
        range = 0x1e8;
    } else if (love > 600) {
        range = 0xf8;
    } else if (love > 400) {
        range = 0xa8;
    } else if (love > 200) {
        range = 0x68;
    } else {
        range = 0x38;
    }
    if (x - range > px) return;
    if (x + range < px) return;
    if (y - range > py) return;
    if (y + range < py) return;
    if (PET_REC(self->id - 0x34).state == 0) {
        self->vfunc14(2, 0x3c);
    }
    PET_REC(self->id - 0x34).state = 2;
    self->unk9D = 0;
    if (love > 800) {
        self->unk8A = Rand_UpTo(300) + 1500;
    } else if (love > 600) {
        self->unk8A = Rand_UpTo(300) + 1200;
    } else if (love > 400) {
        self->unk8A = Rand_UpTo(300) + 900;
    } else if (love > 200) {
        self->unk8A = Rand_UpTo(300) + 600;
    } else {
        self->unk8A = Rand_UpTo(300) + 300;
    }
    PetRec &rec = PetRecOf(&g_GameData->sub5E64, *(volatile int *)&self->id - 0x34);
    if (rec.unk16 == 0) {
        rec.unk16 = 1;
        int id = self->id;
        Unk5E64 *pets = &g_GameData->sub5E64;
        s16 v = pets->Six(id - 0x34) + 1;
        if (v > 1000) {
            v = 1000;
        }
        pets->Six((u32)id - 0x34) = v;
        StateMachine_Post(*(StateMachine **)self->unk74, 0x10);
    }
    self->unk80 = px;
    self->unk84 = py;
}

// 0x020fc930
void PetIcon_Init(PetIcon *self) {
    SpriteAnim_InitFromData(s_HeadSignCells[8], self->anim);
    SpriteAnim_Play(self->anim, 0x1c, 0);
    self->unk0 = 0;
    self->unk4 = 0;
    self->unk8 = 0;
    self->unkC = 2;
    self->unkE = 0;
    self->unkD = 1;
    self->unk30 = 0;
    self->unk32 = 0;
    self->unk33 = 0;
}

// 0x020fc990
void PetIcon_Show(PetIcon *self) {
    self->unkE |= 1;
    self->unkD = 0;
    self->unk33 = 1;
    PET_GD8E40()->unkC = 1;
}

// 0x020fc9c4
void PetIcon_PlayAt(PetIcon *self, int kind, int frame, int x, int y) {
    PetAnimTable tbl = s_PetIconAnims;
    if (!self->unk33) {
        return;
    }
    SpriteAnim_Play(self->anim, frame + tbl.v[kind] * 4, 0);
    PET_GD8E40()->unk10 = x;
    PET_GD8E40()->unk14 = y;
    self->unk0 = PET_GD8E40()->unk10;
    self->unk4 = PET_GD8E40()->unk14;
}

// 0x020fca7c
void Pet36_Place(Pet36 *self) {
    Entity_LoadCharGfx(self, 1);
    self->onMainMap = 0;
    self->onSubMap = 0;
    Entity_SetAnimSetDir(self, 1, 2);
    self->unk1C = 3;
    Entity_SetTilePos(self, self->GetTileX(), self->GetTileY());
    self->unk18 = 0;
    self->unk1D = 2;
    Entity_SetMap(self, self->GetMap());
    self->unk9E = 3;
    self->unk99 = 0;
    self->unk98 = 0;
    self->unk78 = 0;
    PET_REC(self->id - 0x34).state = 0;
}

// 0x020fcb70
void Pet36_ResetAnim(Entity *self) {
    Entity_LoadCharGfx(self, 1);
    self->unk18 = 0;
    self->unk1D = 2;
    Entity_SetAnimSet(self, self->animSet);
    Entity_SetDir(self, Entity_GetPosConst(self)->dir);
}

// 0x020fcbb4
void Pet36_LoadGfx(Pet36 *self, MapObj *map, int which) {
    self->vfunc18();
    if (PET_REC(self->id - 0x34).state == 2) {
        self->unk84 = 0;
        PET_REC(self->id - 0x34).state = 0;
    }
    if (which) {
        self->onMainMap = 0;
        GameData *gd = g_GameData;
        if (gd->unk24 == 0x36) {
            Entity_GetPos(self)->map = gd->entityPos[0].map;
            if (Entity_GetPos(self)->map > 0x39 && Entity_GetPos(self)->map < 0x41) {
                PetRecOf(&g_GameData->sub5E64, self->id - 0x34).unk10 = Mine_GetId();
                PetRecOf(&g_GameData->sub5E64, self->id - 0x34).unk12 = Mine_GetFloor();
            }
            self->onSubMap = 0;
        }
        EntityPos *player = &g_GameData->entityPos[0];
        EntityPos *pos = Entity_GetPos(self);
        if (pos->map == player->map) {
            if (Entity_GetPos(self)->map > 0x39 && Entity_GetPos(self)->map < 0x41) {
                if (PetRecOf(&g_GameData->sub5E64, self->id - 0x34).unk10 == Mine_GetId() &&
                    PetRecOf(&g_GameData->sub5E64, self->id - 0x34).unk12 == Mine_GetFloor()) {
                    self->onMainMap = 1;
                    if (self->onSubMap) {
                        SpriteGfx_ReuseCharacter(0x36, &self->cellAnim, 1);
                    } else {
                        Entity_LoadCharGfx(self, 1);
                        self->unk18 = 0;
                        self->unk1D = 2;
                        Entity_SetAnimSet(self, self->animSet);
                        Entity_SetDir(self, Entity_GetPosConst(self)->dir);
                    }
                }
            } else {
                self->onMainMap = 1;
                if (self->onSubMap) {
                    SpriteGfx_ReuseCharacter(0x36, &self->cellAnim, 1);
                } else {
                    Entity_LoadCharGfx(self, 1);
                    self->unk18 = 0;
                    self->unk1D = 2;
                    Entity_SetAnimSet(self, self->animSet);
                    Entity_SetDir(self, Entity_GetPosConst(self)->dir);
                }
            }
        }
        MapObj *m = FieldScene_GetMap(self->scene, 0);
        if (m != NULL) {
            Pet36_LoadGfx(self, m, 0);
            return;
        }
    } else {
        self->onSubMap = 0;
        if (map->id == Entity_GetPos(self)->map) {
            self->onSubMap = 1;
            if (self->onMainMap) {
                SpriteGfx_ReuseCharacter(0x36, &self->cellAnim, 0);
            } else {
                Entity_LoadCharGfx(self, 0);
                self->unk18 = 0;
                self->unk1D = 2;
                Entity_SetAnimSet(self, self->animSet);
                Entity_SetDir(self, Entity_GetPosConst(self)->dir);
            }
        }
    }
    UiPos_SetShown(&self->x, self->onMainMap != 0 || self->onSubMap != 0);
}

#if 0
/* Draft of 0x020fcf10: 69.4%; every instruction matches except the register allocation: self gets r9 (ROM r4) and x/y r4/r5 (ROM r8/r9); declaration orders, an inline movement helper and self/scene copies change nothing */
void Pet36_Animate(Pet36 *self, void *scene) {  // Pet36::vfunc0C
    int dir0 = Entity_GetPos(self)->dir;
    if (self->unk78 != 0) {
        PET_REC(self->id - 0x34).state = 0;
        return;
    }
    if (self->unk8 || self->unk9) {
        self->unk9E = 3;
        self->unk1C = 3;
        UiPos_SetShown(&self->x, 1);
    } else {
        UiPos_SetShown(&self->x, 0);
        return;
    }
    GameData *gd = g_GameData;
    if (gd->unk24 == 0x36) {
        ((PetRec *)gd->sub5E64.recs)[self->id - 0x34].unkE = 0;
        self->unk84 = 0;
        PET_REC(self->id - 0x34).state = 0;
        self->vfunc18();
        Entity_SetAnimSetDir(self, 3, Entity_GetPosConst(FieldScene_GetEntity(scene, 0))->dir);
        self->unk9E = 2;
        self->unk1C = 2;
        return;
    }
    Map *map = Entity_FindMap(self, self->scene);
    if (map == NULL) {
        return;
    }
    s32 x = self->x;
    s32 y = self->y;
    if (self->unk8 || self->unk9) {
        if (Pet_IsOutside(self)) {
            PetRecOf(&g_GameData->sub5E64, self->id - 0x34).unkE++;
        }
    } else {
        PET_REC(self->id - 0x34).state = 0;
    }
    PetRec &rec = PetRecOf(&g_GameData->sub5E64, self->id - 0x34);
    if ((u32)rec.unkE > 9000) {
        if (rec.love > 0) {
            rec.love = rec.love - 1;
            StateMachine_Post(*(StateMachine **)self->unk74, 0x10);
        }
        PET_REC(self->id - 0x34).unkE = 0;
    }
    switch (PET_REC(self->id - 0x34).state) {
    case 0:
        self->unk84 = 0;
        if (self->unk98 == 0) {
            if (PET_ANIM(self)->timer == 0) {
                Entity_SetDir(self, Rand_UpTo(3));
                u8 r = Rand_UpTo(100);
                u8 sum = 0;
                BOOL day = Pet_Hour() >= 6;
                if (day) {
                    day = Pet_Hour() < 21;
                }
                u8 i = 0;
                if (day) {
                    do {
                        sum += s_Cat_DayOdds[i];
                        if (r <= sum) {
                            break;
                        }
                        i++;
                    } while (i < 5);
                    Entity_SetAnimSet(self, s_Cat_AnimSets[i]);
                    self->unk98 = Rand_Range(s_Cat_DaySecondsMin[i], s_Cat_DaySecondsMax[i]) * 60;
                } else {
                    do {
                        sum += s_Cat_NightOdds[i];
                        if (r <= sum) {
                            break;
                        }
                        i++;
                    } while (i < 5);
                    Entity_SetAnimSet(self, s_Cat_AnimSets[i]);
                    self->unk98 = Rand_Range(s_Cat_NightSecondsMin[i], s_Cat_NightSecondsMax[i]) * 60;
                }
            }
        } else {
            switch (self->unk3C) {
            case 0:
                break;
            case 1:
                switch (Entity_GetPos(self)->dir) {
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
                break;
            case 2:
                break;
            case 3:
                break;
            case 4:
                break;
            case 5:
                switch (Entity_GetPos(self)->dir) {
                case 0:
                    y -= 0x200;
                    break;
                case 1:
                    x += 0x200;
                    break;
                case 2:
                    y += 0x200;
                    break;
                case 3:
                    x -= 0x200;
                    break;
                }
                if (PET_ANIM(self)->timer == 0) {
                    Entity_SetAnimSet(self, 1);
                }
                break;
            }
            self->unk98--;
            if (PET_ANIM(self)->timer == 0) {
                PET_ANIM(self)->frame = 0;
                SpriteAnim_LoadFrame(PET_ANIM(self));
            }
        }
        break;
    case 1:
        self->unk84 = 0;
        if (self->unk6C != 0) {
            break;
        }
        if (PET_ANIM(self)->timer == 0) {
            Entity_SetAnimSet(self, 1);
        }
        if (self->unk98 == 0) {
            if (self->unk99 != 0) {
                self->unk99--;
            } else {
                u8 d = Entity_GetPosConst(self)->dir;
                int px = FieldScene_GetEntity(self->scene, 0)->x;
                Map_ChooseStepDirOtherAxis(map, self->x, self->y, px, FieldScene_GetEntity(self->scene, 0)->y, &d, 3, 0x60, 0x10);
                Entity_SetDir(self, d);
                self->unk98 = 0x20;
                self->unk99 = 1;
            }
        } else {
            switch (Entity_GetPos(self)->dir) {
            case 0:
                y -= 0x200;
                break;
            case 1:
                x += 0x200;
                break;
            case 2:
                y += 0x200;
                break;
            case 3:
                x -= 0x200;
                break;
            }
            self->unk98--;
        }
        if (--self->unk9A[0] == 0) {
            PET_REC(self->id - 0x34).state = 0;
            self->unk98 = 0;
            self->unk99 = 0;
        }
        break;
    case 2: {
        u8 d = Entity_GetPosConst(self)->dir;
        int tx;
        int ty;
        if (self->unk84 != 0) {
            tx = self->unk7C << 8;
            ty = self->unk80 << 8;
        } else {
            tx = FieldScene_GetEntity(self->scene, 0)->x;
            ty = FieldScene_GetEntity(self->scene, 0)->y;
        }
        if (self->unk99 == 0) {
            if (x - 0x800 <= tx + 0x800 && x + 0x800 >= tx - 0x800 && y - 0x800 <= ty + 0x900 &&
                y + 0x800 >= ty - 0x900) {
                self->unk86 = 0;
            }
            self->unk99 = 1;
            self->unk98 = 0;
            Entity_SetAnimSet(self, 1);
            Map_ChooseStepDir(map, x, y, tx, ty, &d, 3, 0x60, 0x10);
            Entity_SetDir(self, d);
        }
        if (self->unk98 < 0x10) {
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
            self->unk98++;
        } else {
            self->unk99--;
        }
        if (self->unk86 != 0) {
            self->unk86--;
        } else {
            self->unk99 = 0;
            self->unk98 = 0;
            PET_REC(self->id - 0x34).state = 0;
        }
        break;
    }
    }
    if (x != self->x || y != self->y) {
        int fx = x >> 8;
        int fy = y >> 8;
        switch (Entity_GetPos(self)->dir) {
        case 0:
            fy -= 8;
            break;
        case 1:
            fx += 7;
            break;
        case 2:
            fy += 6;
            break;
        case 3:
            fx -= 7;
            break;
        }
        int tx = fx >> 3;
        int ty = fy >> 3;
        BOOL walk = TRUE;
        if (!(Map_GetAttr(map, tx, ty) & 0x10)) {
            if (PET_REC(self->id - 0x34).state == 2 && (Map_GetAttr(map, tx, ty) & 1) &&
                !(Map_GetAttr(map, tx, ty) & 2)) {
                int jy = self->y >> 8;
                int jx = self->x >> 8;
                switch (dir0) {
                case 0:
                    jy -= 0x1a;
                    break;
                case 1:
                    jx += 0x1a;
                    break;
                case 2:
                    jy += 0x1a;
                    break;
                case 3:
                    jx -= 0x1a;
                    break;
                }
                if (jx << 8 <= 0 || jx << 8 >= map->width << 11 || jy << 8 <= 0 || jy << 8 >= map->height << 11) {
                    x = self->x;
                    y = self->y;
                } else if (Map_GetAttr(map, jx >> 3, jy >> 3) & 3) {
                    x = self->x;
                    y = self->y;
                } else {
                    Entity_SetAnimSet(self, 5);
                }
                if (self->unk3C == 5) {
                    walk = FALSE;
                } else {
                    walk = TRUE;
                }
            }
            if (walk) {
                int t;
                switch (Entity_GetPosConst(self)->dir) {
                case 0:
                case 2:
                    t = (fx - 7) >> 3;
                    if ((u8)(Map_GetAttr(map, t, ty) & 3)) {
                        x += 0x100;
                        if (x > (((t + 1) << 3) + 7) << 8) {
                            x = (((t + 1) << 3) + 7) << 8;
                        }
                    }
                    t = (fx + 7) >> 3;
                    if ((u8)(Map_GetAttr(map, t, ty) & 3)) {
                        x -= 0x100;
                        if (x < ((t << 3) - 8) << 8) {
                            x = ((t << 3) - 8) << 8;
                        }
                    }
                    break;
                case 1:
                case 3:
                    t = (fy - 8) >> 3;
                    if ((u8)(Map_GetAttr(map, tx, t) & 3)) {
                        y += 0x100;
                        if (y > (((t + 1) << 3) + 8) << 8) {
                            y = (((t + 1) << 3) + 8) << 8;
                        }
                    }
                    t = (fy + 6) >> 3;
                    if ((u8)(Map_GetAttr(map, tx, t) & 3)) {
                        y -= 0x100;
                        if (y < ((t << 3) - 7) << 8) {
                            y = ((t << 3) - 7) << 8;
                        }
                    }
                    break;
                }
            }
            if ((Map_GetAttr(map, tx, ty) & 3) && walk == TRUE) {
                switch (Entity_GetPos(self)->dir) {
                case 0:
                    y = (((ty + 1) << 3) + 8) << 8;
                    break;
                case 1:
                    x = ((tx << 3) - 8) << 8;
                    break;
                case 2:
                    y = ((ty << 3) - 7) << 8;
                    break;
                case 3:
                    x = (((tx + 1) << 3) + 7) << 8;
                    break;
                }
            }
        } else {
            x = self->x;
            y = self->y;
        }
    }
    Entity_SetFineX(self, x);
    Entity_SetFineY(self, y);
    Entity_Animate(self, PET_REC(self->id - 0x34).state == 0);
    MovingEntity_UpdateIcon(self);
}
#endif
// 0x020fcf10
void Pet36_Animate(Pet36 *self, void *scene) {  // Pet36::vfunc0C
    int dir0 = Entity_GetPos(self)->dir;
    u8 r;
    u8 sum;
    u8 i;
    if (self->unk78 != 0) {
        PET_REC(self->id - 0x34).state = 0;
        return;
    }
    if (self->onMainMap || self->onSubMap) {
        self->unk9E = 3;
        self->unk1C = 3;
        UiPos_SetShown(&self->x, 1);
    } else {
        UiPos_SetShown(&self->x, 0);
        return;
    }
    GameData *gd = g_GameData;
    if (gd->unk24 == 0x36) {
        ((PetRec *)gd->sub5E64.recs)[self->id - 0x34].unkE = 0;
        self->unk84 = 0;
        int sid = *(volatile int *)&self->id;
        PET_REC(sid - 0x34).state = 0;
        self->vfunc18();
        Entity_SetAnimSetDir(self, 3, Entity_GetPosConst(FieldScene_GetEntity(scene, 0))->dir);
        self->unk9E = 2;
        self->unk1C = 2;
        return;
    }
    Map *map = Entity_FindMap(self, self->scene);
    if (map == NULL) {
        return;
    }
    s32 x = self->x;
    s32 y = self->y;
    if (self->onMainMap || self->onSubMap) {
        if (Pet_IsOutside(self)) {
            PetRecOf(&g_GameData->sub5E64, self->id - 0x34).unkE++;
        }
    } else {
        PET_REC(self->id - 0x34).state = 0;
    }
    int rid = *(volatile int *)&self->id;
    PetRec &rec = PetRecOf(&g_GameData->sub5E64, rid - 0x34);
    if ((u32)rec.unkE > 9000) {
        if (rec.love > 0) {
            rec.love = rec.love - 1;
            StateMachine_Post(*(StateMachine **)self->unk74, 0x10);
        }
        PET_REC(self->id - 0x34).unkE = 0;
    }
    switch (PET_REC(self->id - 0x34).state) {
    case 0:
        self->unk84 = 0;
        if (self->unk98 == 0) {
            if (PET_ANIM(self)->timer == 0) {
                Entity_SetDir(self, Rand_UpTo(3));
                r = Rand_UpTo(100);
                sum = 0;
                BOOL day = Pet_Hour() >= 6;
                if (day) {
                    day = Pet_Hour() < 21;
                }
                if (day) {
                    i = 0;
                    do {
                        sum += s_Cat_DayOdds[i];
                        if (r <= sum) {
                            break;
                        }
                        i++;
                    } while (i < 5);
                    Entity_SetAnimSet(self, s_Cat_AnimSets[i]);
                    self->unk98 = Rand_Range(s_Cat_DaySecondsMin[i], s_Cat_DaySecondsMax[i]) * 60;
                } else {
                    i = 0;
                    do {
                        sum += s_Cat_NightOdds[i];
                        if (r <= sum) {
                            break;
                        }
                        i++;
                    } while (i < 5);
                    Entity_SetAnimSet(self, s_Cat_AnimSets[i]);
                    self->unk98 = Rand_Range(s_Cat_NightSecondsMin[i], s_Cat_NightSecondsMax[i]) * 60;
                }
            }
        } else {
            switch (self->animSet) {
            case 0:
                break;
            case 1:
                switch (Entity_GetPos(self)->dir) {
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
                break;
            case 2:
                break;
            case 3:
                break;
            case 4:
                break;
            case 5:
                switch (Entity_GetPos(self)->dir) {
                case 0:
                    y -= 0x200;
                    break;
                case 1:
                    x += 0x200;
                    break;
                case 2:
                    y += 0x200;
                    break;
                case 3:
                    x -= 0x200;
                    break;
                }
                if (PET_ANIM(self)->timer == 0) {
                    Entity_SetAnimSet(self, 1);
                }
                break;
            }
            self->unk98--;
            if (PET_ANIM(self)->timer == 0) {
                PET_ANIM(self)->frame = 0;
                SpriteAnim_LoadFrame(PET_ANIM(self));
            }
        }
        break;
    case 1:
        self->unk84 = 0;
        if (self->unk6C != 0) {
            break;
        }
        if (PET_ANIM(self)->timer == 0) {
            Entity_SetAnimSet(self, 1);
        }
        if (self->unk98 == 0) {
            if (self->unk99 != 0) {
                self->unk99--;
            } else {
                u8 d = Entity_GetPosConst(self)->dir;
                int px = FieldScene_GetEntity(self->scene, 0)->x;
                Map_ChooseStepDirOtherAxis(map, self->x, self->y, px, FieldScene_GetEntity(self->scene, 0)->y, &d, 3, 0x60, 0x10);
                Entity_SetDir(self, d);
                self->unk98 = 0x20;
                self->unk99 = 1;
            }
        } else {
            switch (Entity_GetPos(self)->dir) {
            case 0:
                y -= 0x200;
                break;
            case 1:
                x += 0x200;
                break;
            case 2:
                y += 0x200;
                break;
            case 3:
                x -= 0x200;
                break;
            }
            self->unk98--;
        }
        if (--self->unk9A[0] == 0) {
            PET_REC(self->id - 0x34).state = 0;
            self->unk98 = 0;
            self->unk99 = 0;
        }
        break;
    case 2: {
        u8 d = Entity_GetPosConst(self)->dir;
        int tx;
        int ty;
        if (self->unk84 != 0) {
            tx = self->unk7C << 8;
            ty = self->unk80 << 8;
        } else {
            tx = FieldScene_GetEntity(self->scene, 0)->x;
            ty = FieldScene_GetEntity(self->scene, 0)->y;
        }
        if (self->unk99 == 0) {
            if (x - 0x800 <= tx + 0x800 && x + 0x800 >= tx - 0x800 && y - 0x800 <= ty + 0x900 &&
                y + 0x800 >= ty - 0x900) {
                self->unk86 = 0;
            }
            self->unk99 = 1;
            self->unk98 = 0;
            Entity_SetAnimSet(self, 1);
            Map_ChooseStepDir(map, x, y, tx, ty, &d, 3, 0x60, 0x10);
            Entity_SetDir(self, d);
        }
        if (self->unk98 < 0x10) {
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
            self->unk98++;
        } else {
            self->unk99--;
        }
        if (self->unk86 != 0) {
            self->unk86--;
        } else {
            self->unk99 = 0;
            self->unk98 = 0;
            PET_REC(self->id - 0x34).state = 0;
        }
        break;
    }
    }
    if (x != self->x || y != self->y) {
        int fx = x >> 8;
        int fy = y >> 8;
        switch (Entity_GetPos(self)->dir) {
        case 0:
            fy -= 8;
            break;
        case 1:
            fx += 7;
            break;
        case 2:
            fy += 6;
            break;
        case 3:
            fx -= 7;
            break;
        }
        int tx = fx >> 3;
        int ty = fy >> 3;
        BOOL walk = TRUE;
        if (!(Map_GetAttr(map, tx, ty) & 0x10)) {
            if (PET_REC(self->id - 0x34).state == 2 && (Map_GetAttr(map, tx, ty) & 1) &&
                !(Map_GetAttr(map, tx, ty) & 2)) {
                int jx = self->x >> 8;
                int jy = self->y >> 8;
                switch (dir0) {
                case 0:
                    jy -= 0x1a;
                    break;
                case 1:
                    jx += 0x1a;
                    break;
                case 2:
                    jy += 0x1a;
                    break;
                case 3:
                    jx -= 0x1a;
                    break;
                }
                if (jx << 8 <= 0 || jx << 8 >= map->width << 11 || jy << 8 <= 0 || jy << 8 >= map->height << 11) {
                    x = self->x;
                    y = self->y;
                } else if (Map_GetAttr(map, jx >> 3, jy >> 3) & 3) {
                    x = self->x;
                    y = self->y;
                } else {
                    Entity_SetAnimSet(self, 5);
                }
                if (self->animSet == 5) {
                    walk = FALSE;
                } else {
                    walk = TRUE;
                }
            }
            if (walk) {
                int t;
                switch (Entity_GetPosConst(self)->dir) {
                case 0:
                case 2:
                    t = (fx - 7) >> 3;
                    if ((u8)(Map_GetAttr(map, t, ty) & 3)) {
                        x += 0x100;
                        if (x > (((t + 1) << 3) + 7) << 8) {
                            x = (((t + 1) << 3) + 7) << 8;
                        }
                    }
                    t = (fx + 7) >> 3;
                    if ((u8)(Map_GetAttr(map, t, ty) & 3)) {
                        x -= 0x100;
                        if (x < ((t << 3) - 8) << 8) {
                            x = ((t << 3) - 8) << 8;
                        }
                    }
                    break;
                case 1:
                case 3:
                    t = (fy - 8) >> 3;
                    if ((u8)(Map_GetAttr(map, tx, t) & 3)) {
                        y += 0x100;
                        if (y > (((t + 1) << 3) + 8) << 8) {
                            y = (((t + 1) << 3) + 8) << 8;
                        }
                    }
                    t = (fy + 6) >> 3;
                    if ((u8)(Map_GetAttr(map, tx, t) & 3)) {
                        y -= 0x100;
                        if (y < ((t << 3) - 7) << 8) {
                            y = ((t << 3) - 7) << 8;
                        }
                    }
                    break;
                }
            }
            if ((Map_GetAttr(map, tx, ty) & 3) && walk == TRUE) {
                switch (Entity_GetPos(self)->dir) {
                case 0:
                    y = (((ty + 1) << 3) + 8) << 8;
                    break;
                case 1:
                    x = ((tx << 3) - 8) << 8;
                    break;
                case 2:
                    y = ((ty << 3) - 7) << 8;
                    break;
                case 3:
                    x = (((tx + 1) << 3) + 7) << 8;
                    break;
                }
            }
        } else {
            x = self->x;
            y = self->y;
        }
    }
    Entity_SetFineX(self, x);
    Entity_SetFineY(self, y);
    Entity_Animate(self, PET_REC(self->id - 0x34).state == 0);
    MovingEntity_UpdateIcon(self);
}

// 0x020fdb60
void Pet36_NewDay(Pet36 *self) {
    self->onMainMap = self->onSubMap = 0;
    int mapId = FieldScene_GetMap(self->scene, 1)->id;
    if (mapId == Entity_GetPos(self)->map) {
        Entity_LoadCharGfx(self, 1);
        self->onMainMap = 1;
        Entity_SetAnimSetDir(self, 1, 2);
    }
    UiPos_SetShown(&self->x, self->onMainMap);
    self->unk1C = 3;
    self->unk18 = 0;
    self->unk1D = 2;
    if (Pet_IsOutside(self) && Entity_GetPos(self)->map != 1 && g_GameData->unk24 != 0x36) {
        Entity_SetTilePos(self, 0x290, 0x218);
        Entity_GetPos(self)->map = 1;
    }
    self->unk99 = 0;
    self->unk98 = 0;
    self->unk78 = 0;
    PetById(*(volatile int *)&self->id).state = 0;
    PetById(*(volatile int *)&self->id).unk8 = 0;
    PetById(*(volatile int *)&self->id).unk9 = 0;
    PetById(*(volatile int *)&self->id).unk15 = 0;
    PetById(*(volatile int *)&self->id).unk14 = 0;
    PetById(*(volatile int *)&self->id).unkE = 0;
    if (Entity_GetPos(self)->map != 0x30 &&
        (Weather_GetToday() == 1 || Weather_GetToday() == 3 || Weather_GetToday() == 4)) {
        s16 &love = g_GameData->sub5E64.Six(*(volatile int *)&self->id - 0x34);
        if (love > 3) {
            love = love - 3;
        } else {
            love = 0;
        }
        StateMachine_Post(*(StateMachine **)self->unk74, 0x10);
    }
    MapObj *map = FieldScene_GetMap(self->scene, 0);
    if (map != NULL) {
        Pet36_LoadGfx(self, map, 0);
    }
}

// 0x020fddbc
void Pet36_Draw(Pet36 *self, MapObj *map) {  // Pet36::vfunc10
    Entity_Draw(self, map, MapSprite_GetBaseY(&self->x), self->unk9E);
    MovingEntity_DrawIcon(self, map, MapSprite_GetBaseY(self->unk40), self->unk9E);
}

// 0x020fde04
void Pet36_HitByTool(Pet36 *self) {
    switch (Player_GetTool()->id) {
    case 0:
    case 2:
    case 3:
    case 4:
    case 8:
        break;
    default:
        return;
    }
    EntityPos *player = &g_GameData->entityPos[0];
    if (g_GameData->entityPos[0].map != g_GameData->entityPos[0x36].map) {
        return;
    }
    int px = player->x;
    int py = player->y;
    int x = self->GetTileX();
    int y = self->GetTileY();
    switch (player->dir) {
    case 0:
        if (px - 8 > x) return;
        if (px + 8 < x) return;
        if (py - 0x18 > y) return;
        if (py < y) return;
        break;
    case 1:
        if (px > x) return;
        if (px + 0x18 < x) return;
        if (py + 8 < y) return;
        if (py - 8 > y) return;
        break;
    case 2:
        if (px - 8 > x) return;
        if (px + 8 < x) return;
        if (py > y) return;
        if (py + 0x18 < y) return;
        break;
    case 3:
        if (px - 0x18 > x) return;
        if (px < x) return;
        if (py + 8 < y) return;
        if (py - 8 > y) return;
        break;
    }
    self->unk9A[0] = 0x58;
    PetById(*(volatile int *)&self->id).state = 1;
    s16 &love = PetLove(*(volatile int *)&self->id);
    if (love > 40) {
        love = love - 40;
    } else {
        love = 0;
    }
    StateMachine_Post(*(StateMachine **)self->unk74, 0x10);
    self->vfunc14(0, 0x3c);
    self->unk99 = 0;
    self->unk98 = 0;
    Entity_SetAnimSet(self, 0);
}

// 0x020fe080
void Pet36_NoticePlayer(Pet36 *self) {
    s16 love;
    EntityPos *player = &g_GameData->entityPos[0];
    if (player->map != Entity_GetPos(self)->map) {
        return;
    }
    love = PET_REC(self->id - 0x34).love;
    int px = player->x;
    int py = player->y;
    int x = self->GetTileX();
    int y = self->GetTileY();
    int range;
    if (love > 800) {
        range = 0x1e8;
    } else if (love > 600) {
        range = 0xf8;
    } else if (love > 400) {
        range = 0xa8;
    } else if (love > 200) {
        range = 0x68;
    } else {
        range = 0x38;
    }
    if (x - range > px) return;
    if (x + range < px) return;
    if (y - range > py) return;
    if (y + range < py) return;
    if (PET_REC(self->id - 0x34).state == 0) {
        self->vfunc14(2, 0x3c);
    }
    PET_REC(self->id - 0x34).state = 2;
    self->unk99 = 0;
    if (love > 800) {
        self->unk86 = Rand_UpTo(300) + 1500;
    } else if (love > 600) {
        self->unk86 = Rand_UpTo(300) + 1200;
    } else if (love > 400) {
        self->unk86 = Rand_UpTo(300) + 900;
    } else if (love > 200) {
        self->unk86 = Rand_UpTo(300) + 600;
    } else {
        self->unk86 = Rand_UpTo(300) + 300;
    }
    PetRec &rec = PetRecOf(&g_GameData->sub5E64, *(volatile int *)&self->id - 0x34);
    if (rec.unk15 == 0) {
        rec.unk15 = 1;
        int id = self->id;
        Unk5E64 *pets = &g_GameData->sub5E64;
        s16 v = pets->Six(id - 0x34) + 1;
        if (v > 1000) {
            v = 1000;
        }
        pets->Six((u32)id - 0x34) = v;
        StateMachine_Post(*(StateMachine **)self->unk74, 0x10);
    }
    self->unk7C = px;
    self->unk80 = py;
}

// 0x020fe314
BOOL Pet_GainDailyAffection(int id, StateMachine *sm) {
    switch (id) {
    case 0x34:
        if (PetRecOf(&g_GameData->sub5E64, id - 0x34).unk14 != 0) {
            return FALSE;
        }
        PetRecOf(&g_GameData->sub5E64, id - 0x34).unk14 = 1;
        break;
    case 0x35:
        if (PetRecOf(&g_GameData->sub5E64, id - 0x34).unk14 != 0) {
            return FALSE;
        }
        PetRecOf(&g_GameData->sub5E64, id - 0x34).unk14 = 1;
        break;
    case 0x36:
        if (PetRecOf(&g_GameData->sub5E64, id - 0x34).unk14 != 0) {
            return FALSE;
        }
        PetRecOf(&g_GameData->sub5E64, id - 0x34).unk14 = 1;
        break;
    }
    int v = g_GameData->sub5E64.Six(id - 0x34) + 1;
    if (v > 1000) {
        v = 1000;
    }
    g_GameData->sub5E64.Six(id - 0x34) = v;
    StateMachine_Post(sm, 0x10);
    return TRUE;
}

// 0x020fe448
Horse *Horse_DeletingDtor(Horse *self) {  // Horse::~Horse() (deleting)
    Entity_DtorBase(self);
    _ZdlPv(self);
    return self;
}

// 0x020fe464
Pet35 *Pet35_DeletingDtor(Pet35 *self) {  // Pet35::~Pet35() (deleting)
    Entity_DtorBase(self);
    _ZdlPv(self);
    return self;
}

// 0x020fe480
Pet36 *Pet36_DeletingDtor(Pet36 *self) {  // Pet36::~Pet36() (deleting)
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
void Pet36_Dtor(void);
void Pet36_DeletingDtor(void);
void FarmAnimal_BaseUpdate(void);
void Pet36_Animate(void);
void Pet36_Draw(void);
void MovingEntity_ShowIcon(void);
void MovingEntity_HideIcon(void);
void Pet35_Dtor(void);
void Pet35_DeletingDtor(void);
void Pet35_Animate(void);
void Pet35_Draw(void);
void Horse_Dtor(void);
void Horse_DeletingDtor(void);
void Horse_Animate(void);
void Horse_Draw(void);
void StateMsg_Dtor(void);
void StateMsg_DeletingDtor(void);
void _ZN2vt15PureVirtualBaseD1Ev(void);
void _ZN2vt15PureVirtualBaseD0Ev(void);
#pragma explicit_zero_data on
extern const U8Table<8> s_Cat_NightOdds = { {
    15, 25,  0,  0, 60,  0,  0,  0,
} };
extern const U8Table<8> s_Cat_NightSecondsMax = { {
     3,  3,  0,  0, 12,  0,  0,  0,
} };
extern const U8Table<8> s_Cat_DayOdds = { {
    15, 30, 30, 15,  5,  0,  0,  0,
} };
extern const U8Table<8> s_Cat_DaySecondsMin = { {
    1, 1, 1, 1, 1, 0, 0, 0,
} };
extern const U8Table<8> s_Cat_NightSecondsMin = { {
    1, 1, 0, 0, 8, 0, 0, 0,
} };
extern const U8Table<8> s_Cat_DaySecondsMax = { {
    3, 3, 3, 2, 5, 0, 0, 0,
} };
extern const U8Table<8> s_Horse_NightSecondsMax = { {
     8,  0,  0,  0, 12,  0,  0,  0,
} };
extern const U8Table<8> s_Horse_DaySecondsMin = { {
    1, 1, 1, 1, 1, 1, 0, 0,
} };
extern const U8Table<8> s_Horse_DayOdds = { {
    20, 20, 20, 20, 10, 10,  0,  0,
} };
extern const U8Table<8> s_Horse_DaySecondsMax = { {
    2, 3, 3, 2, 3, 4, 0, 0,
} };
extern const U8Table<8> s_Horse_NightOdds = { {
    10,  0,  0,  0, 90,  0,  0,  0,
} };
extern const U8Table<8> s_Horse_NightSecondsMin = { {
    5, 0, 0, 0, 8, 0, 0, 0,
} };
extern const U8Table<12> s_Dog_DayOdds = { {
    10, 10, 20,  5, 15, 10,  5, 10,  5,  5,  5,  0,
} };
extern const U8Table<12> s_Dog_DaySecondsMin = { {
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0,
} };
extern const U8Table<12> s_Dog_DaySecondsMax = { {
    3, 3, 3, 2, 2, 3, 2, 3, 5, 2, 3, 0,
} };
extern const U8Table<12> s_Dog_NightOdds = { {
     5, 25,  0,  0,  0,  0,  0, 10, 60,  0,  0,  0,
} };
extern const U8Table<12> s_Dog_NightSecondsMin = { {
    1, 1, 0, 0, 0, 0, 0, 5, 8, 0, 0, 0,
} };
extern const U8Table<12> s_Dog_NightSecondsMax = { {
     3,  3,  0,  0,  0,  0,  0,  8, 12,  0,  0,  0,
} };
extern const MenuTemplates s_MenuTemplates_02157468 = { { { 0, 4 }, { 0, 3 }, { 0, 2 } }, { { 6 }, { 5 }, { 4 }, { 3 }, { 2 } } };
extern const u32 s_PetIconAnims[] = {
    0x00000000, 0x00000001, 0x00000002, 0x00000003, 0x00000004, 0x00000005, 0x00000008, 0x00000008,
    0x00000008, 0x00000008, 0x00000008, 0x00000008, 0x00000008, 0x00000006, 0x00000006, 0x00000007,
    0x00000008, 0x00000006, 0x00000007, 0x00000008, 0x00000006, 0x00000007, 0x00000008,
};
u32 data_0218c074[] = {
    0xffff0000, 0x00000002, 0x00000004, 0x00000000,
};
int s_Cat_AnimSets[] = {
    0, 1, 2, 3, 4,
};
int s_Horse_AnimSets[] = {
    0, 1, 2, 3, 4, 5,
};
int s_Dog_AnimSets[] = {
     0,  1,  2,  3,  4,  5,  6,  7,  8,  9, 11,  0,  0,
};
void *vtbl_Pet36[] = {
    (void *)Pet36_Dtor, (void *)Pet36_DeletingDtor, (void *)FarmAnimal_BaseUpdate,
    (void *)Pet36_Animate, (void *)Pet36_Draw, (void *)MovingEntity_ShowIcon,
    (void *)MovingEntity_HideIcon, NULL, NULL,
};
void *vtbl_Pet35[] = {
    (void *)Pet35_Dtor, (void *)Pet35_DeletingDtor, (void *)FarmAnimal_BaseUpdate,
    (void *)Pet35_Animate, (void *)Pet35_Draw, (void *)MovingEntity_ShowIcon,
    (void *)MovingEntity_HideIcon, NULL, NULL,
};
void *vtbl_Horse[] = {
    (void *)Horse_Dtor, (void *)Horse_DeletingDtor, (void *)FarmAnimal_BaseUpdate,
    (void *)Horse_Animate, (void *)Horse_Draw, (void *)MovingEntity_ShowIcon,
    (void *)MovingEntity_HideIcon, NULL, NULL,
    (void *)StateMsg_Dtor, (void *)StateMsg_DeletingDtor, NULL,
    NULL, (void *)_ZN2vt15PureVirtualBaseD1Ev, (void *)_ZN2vt15PureVirtualBaseD0Ev,
    NULL, NULL,
};
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
