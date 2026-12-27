// Entities 0xB0..0xB2 ("wild animals": ambient creatures drawn with the animal graphics 0x15..0x26; the name is an assumption) and their owner (game/WildAnimalList.h), then an OBJ character slot bitmap (ObjCharSlots_*).

#include "types.h"
#include "game/GameData.h"
#include "game/GameClock.h"
#include "game/human_npc.h"
#include "game/Prowler.h"
#include "game/WildAnimalList.h"
#include "game/data_table.h"

extern "C" {

extern const u16 s_SpriteWork_WorkerRescue_0;
extern const s16 s_WaveTable[];
extern const s16 s_WildAnimalSpots_18[];
extern const s16 s_WildAnimalSpots_16[];
extern const s16 s_WildAnimalSpots_1E[];
extern const s16 s_WildAnimalSpots_17[];
extern const u8 s_WildAnimalSpawnChances[];
extern char vtbl_WildAnimalNone[];
extern char vtbl_WildAnimal[];
extern char vtbl_WildAnimalBase[];
extern GameData *g_GameData;
void UiPos_SetShown(void *pos, int show);
void *_Znam(u32 size);
void _ZdlPv(void *p);
void _ZdaPv(void *p);
int Rand_UpTo(int max);
BOOL Rand_Chance(u32 percent);
int Sound_PlaySeq(int se, int a1);
Entity *Entity_Init(Entity *self, int id);
void Entity_DtorBase(Entity *self);
EntityPos *Entity_GetPosConst(Entity *self);
EntityPos *Entity_GetPos(Entity *self);
void Entity_SetMap(Entity *self, int a);
void Entity_SetPixelPos(Entity *self, int x, int y);
void Entity_SetFinePos(Entity *self, s32 x, s32 y);
void Entity_LoadAnimalGfx(Entity *self, int a, int b);
void Entity_SetDir(Entity *self, int dir);
void Entity_SetAnimSet(Entity *self, int a);
void Entity_SetAnimSetDir(Entity *self, int a, int b);
void Entity_SetObjPriority(Entity *self, int a);
void Entity_SetPosFlags(Entity *self, int a);
void Entity_SetHeight(Entity *self, int a);
MapObj *FieldScene_GetMap(void *scene, int which);
void WildAnimalList_ResetAll(WildAnimalList *self);
void WildAnimalList_Spawn(WildAnimalList *self, void *scene, int which);
void WildAnimalList_AddOne(WildAnimalList *self, int map, int kind, int state);
MapObj *WildAnimal_GetShownMap(WildAnimalBase *self, void *scene);
WildAnimalBase *WildAnimalList_At(WildAnimalList *self, int i);
void WildAnimalList_Construct(WildAnimalList *self, int real, u16 id);
void WildAnimalList_Destruct(WildAnimalList *self, u16 id);
void WildAnimalList_BuildAll(WildAnimalList *self);
void WildAnimalList_DestroyAll(WildAnimalList *self);
void WildAnimal_ResolveCollision(WildAnimalBase *self, void *scene, s32 *x, s32 *y);
void ObjCharSlots_Reset(ObjCharSlotBitmap *self);
int ObjCharSlots_Alloc(ObjCharSlotBitmap *self, int size);
void ObjCharSlots_Mark(ObjCharSlotBitmap *self, int addr, int size);
int ObjCharSlots_GetKindSize(ObjCharSlotBitmap *self, int kind);
void SpriteAnim_LoadFrame(MapSpriteAnim *anim);
void SpriteAnim_TickOnce(MapSpriteAnim *anim);
void SpriteGfx_ReuseAnimal(int id, MapSpriteAnim *anim, BOOL mainScreen);
void MIi_CpuClear32(u32 value, void *dest, u32 size);

// 0x0212286c
WildAnimalList *WildAnimalList_Init(WildAnimalList *self) {
    self->objs = (WildAnimalBase *)_Znam(0xfc);
    self->frozen = 0;
    return self;
}

// 0x02122890
WildAnimalList *WildAnimalList_Destroy(WildAnimalList *self) {
    WildAnimalList_DestroyAll(self);
    _ZdaPv(self->objs);
    return self;
}

// 0x021228ac
void WildAnimalList_Unload(WildAnimalList *self) {
    WildAnimalList_DestroyAll(self);
}

// 0x021228b8
void WildAnimalList_Load(WildAnimalList *self) {
    WildAnimalList_BuildAll(self);
    WildAnimalList_ResetAll(self);
}

// 0x021228d0
void WildAnimalList_ResetAll(WildAnimalList *self) {
    for (int i = 0; i < 3; i++) {
        WildAnimalList_At(self, i)->Reset();
    }
}

// 0x02122904
void WildAnimalList_Animate(WildAnimalList *self, void *scene) {
    if (self->frozen) {
        return;
    }
    for (int i = 0; i < 3; i++) {
        WildAnimalList_At(self, i)->vfunc0C(scene);
    }
}

// 0x0212294c
void WildAnimalList_Update(WildAnimalList *self, void *scene) {
    for (int i = 0; i < 3; i++) {
        WildAnimalList_At(self, i)->vfunc08(scene);
    }
}

static inline Unk614CRec *RecOf(GameData *gd, u32 id) {
    return &gd->wildAnimals[(int)(id - 0xb0)];
}

/* MATCH [FX]: the season is the loop counter `i` reused (`i = GetTime() / 1080000 % 4`, spelled out, not the
   GetSeason() inline whose result temp is older): a split-lifetime temp, the newest node, coloured first (r4)
   before scene/self; locals declared gd, hour, n first; cases 9 and 6 get their own loop counters j / j2. */
// 0x02122988
void WildAnimalList_Spawn(WildAnimalList *self, void *scene, int which) {
    GameData *gd = g_GameData;
    s16 hour;
    int n;
    int map1;
    int i;
    int k;
    int j;
    int j2;
    if (which) {
        for (i = 0; i < 3; i++) {
            if (!WildAnimalList_At(self, i)->onSubMap) {
                RecOf(gd, i + 0xb0)->active = 0;
            }
        }
    } else {
        for (i = 0; i < 3; i++) {
            if (!WildAnimalList_At(self, i)->onMainMap) {
                RecOf(gd, i + 0xb0)->active = 0;
            }
        }
    }
    map1 = SceneMapId(scene, 1);
    if (map1 != SceneMapId(scene, 0)) {
        hour = GameClockObj()->GetTime() / 1500 % 24;
        i = GameClockObj()->GetTime() / 1080000 % 4;  /* season */
        n = 0;
        for (int id = 0xb0; id < 0xb3; id++) {
            if (gd->wildAnimals[(u32)(id - 0xb0)].active) {
                n++;
            }
        }
        switch (SceneMapId(scene, which)) {
        case 0:
            if (hour > 5 && hour < 18 && n < 3) {
                if (Rand_Chance(s_WildAnimalSpawnChances[i])) {
                    WildAnimalList_AddOne(self, 0, 0x1a, 0);
                    n++;
                }
                if (n < 3 && Rand_Chance(s_WildAnimalSpawnChances[i + 4])) {
                    WildAnimalList_AddOne(self, 0, 0x18, 1);
                }
            }
            break;
        case 2:
            if ((hour <= 5 || hour >= 18) && n < 3) {
                if (Rand_Chance(s_WildAnimalSpawnChances[i + 8])) {
                    WildAnimalList_AddOne(self, 2, 0x16, 1);
                    n++;
                }
                if (n < 3 && Rand_Chance(s_WildAnimalSpawnChances[i + 0xc])) {
                    WildAnimalList_AddOne(self, 2, 0x1e, 1);
                }
            }
            break;
        case 3:
            if (hour > 5 && hour < 18 && n < 3) {
                if (Rand_Chance(s_WildAnimalSpawnChances[i + 0x10])) {
                    WildAnimalList_AddOne(self, 3, 0x15, 2);
                    n++;
                }
                if (n < 3) {
                    if (Rand_Chance(s_WildAnimalSpawnChances[i + 0x14])) {
                        WildAnimalList_AddOne(self, 3, 0x19, 2);
                        n++;
                    }
                    if (n < 3) {
                        if (Rand_Chance(s_WildAnimalSpawnChances[i + 0x18])) {
                            WildAnimalList_AddOne(self, 3, 0x26, 0);
                            n++;
                        }
                        for (k = 3; k > 0; k--) {
                            if (n >= 3) {
                                break;
                            }
                            if (Rand_Chance(s_WildAnimalSpawnChances[i + 0x1c])) {
                                WildAnimalList_AddOne(self, 3, 0x22, 0);
                                n++;
                            }
                        }
                    }
                }
            }
            break;
        case 9:
            if (hour > 5 && hour < 18) {
                if (n < 3) {
                    if (Rand_Chance(s_WildAnimalSpawnChances[i + 0x20])) {
                        WildAnimalList_AddOne(self, 9, 0x1b, 0);
                        n++;
                    }
                    for (j = 3; j > 0; j--) {
                        if (n >= 3) {
                            break;
                        }
                        if (Rand_Chance(s_WildAnimalSpawnChances[i + 0x24])) {
                            WildAnimalList_AddOne(self, 9, 0x17, 2);
                            n++;
                        }
                    }
                    if (n < 3 && Rand_Chance(s_WildAnimalSpawnChances[i + 0x28])) {
                        WildAnimalList_AddOne(self, 9, 0x1d, 0);
                    }
                }
            } else {
                if (n < 3 && Rand_Chance(s_WildAnimalSpawnChances[i + 0x2c])) {
                    WildAnimalList_AddOne(self, 9, 0x24, 5);
                }
            }
            break;
        case 6:
            if (hour > 5 && hour < 18) {
                for (j2 = 2; j2 > 0; j2--) {
                    if (n >= 3) {
                        break;
                    }
                    if (Rand_Chance(s_WildAnimalSpawnChances[i + 0x30])) {
                        WildAnimalList_AddOne(self, 6, 0x20, 0);
                        n++;
                    }
                }
                if (n < 3 && Rand_Chance(s_WildAnimalSpawnChances[i + 0x34])) {
                    WildAnimalList_AddOne(self, 6, 0x23, 0);
                }
            } else {
                if (n < 3 && Rand_Chance(s_WildAnimalSpawnChances[i + 0x38])) {
                    WildAnimalList_AddOne(self, 6, 0x1f, 0);
                }
            }
            break;
        case 7:
            if (hour > 5 && hour < 18) {
                for (k = 2; k > 0; k--) {
                    if (n >= 3) {
                        break;
                    }
                    if (Rand_Chance(s_WildAnimalSpawnChances[i + 0x3c])) {
                        WildAnimalList_AddOne(self, 7, 0x1c, 0);
                        n++;
                    }
                }
                for (k = 2; k > 0; k--) {
                    if (n >= 3) {
                        break;
                    }
                    if (Rand_Chance(s_WildAnimalSpawnChances[i + 0x40])) {
                        WildAnimalList_AddOne(self, 7, 0x25, 0);
                        n++;
                    }
                }
            }
            break;
        }
    }
    for (int id = 0xb0; id < 0xb3; id++) {
        Unk614CRec *rec = &gd->wildAnimals[id - 0xb0];
        if (!rec->active) {
            rec->kind = 0x22;
            rec->state = 1;
            WildAnimalList_Construct(self, 0, id);
        }
    }
    for (i = 0; i < 3; i++) {
        WildAnimalList_At(self, i)->vfunc20(scene, which);
    }
}

// 0x02123054
void WildAnimalList_AddOne(WildAnimalList *self, int map, int kind, int state) {
    for (int id = 0xb0; id < 0xb3; id++) {
        Unk614CRec *rec = &g_GameData->wildAnimals[id - 0xb0];
        if (!rec->active) {
            rec->active = 1;
            rec->kind = kind;
            rec->state = state;
            WildAnimalList_Construct(self, 1, id);
            Entity_SetMap(WildAnimalList_At(self, id - 0xb0), map);
            return;
        }
    }
}

// 0x021230dc
void WildAnimalList_ResetShown(WildAnimalList *self) {
    for (int i = 0; i < 3; i++) {
        WildAnimalBase *obj = WildAnimalList_At(self, i);
        obj->onSubMap = 0;
        UiPos_SetShown(&obj->x, obj->onMainMap);
    }
}

// 0x02123118
void WildAnimalList_PlaceAll(WildAnimalList *self, void *scene) {
    for (int i = 0; i < 3; i++) {
        WildAnimalList_At(self, i)->vfunc24(scene);
    }
}

// 0x02123154
void WildAnimalList_Draw(WildAnimalList *self, MapObj *map) {
    if (self->frozen) {
        return;
    }
    for (int i = 0; i < 3; i++) {
        WildAnimalList_At(self, i)->vfunc10(map);
    }
}

// 0x0212319c
void WildAnimalList_NewDay(WildAnimalList *self, void *scene) {
    WildAnimalList_DestroyAll(self);
    WildAnimalList_Construct(self, 0, 0xb0);
    WildAnimalList_Construct(self, 0, 0xb1);
    WildAnimalList_Construct(self, 0, 0xb2);
    WildAnimalList_Spawn(self, scene, 0);
}

// 0x021231f0
void WildAnimalList_Pause(WildAnimalList *self) {
    self->frozen = 1;
}

// 0x021231fc
void WildAnimalList_Resume(WildAnimalList *self, void *scene) {
    self->frozen = 0;
    for (int i = 0; i < 3; i++) {
        WildAnimalList_At(self, i)->onMainMap = 0;
        WildAnimalList_At(self, i)->onSubMap = 0;
        WildAnimalList_At(self, i)->vfunc20(scene, 1);
    }
}

// 0x0212326c
WildAnimalBase *WildAnimalList_GetEntityConst(WildAnimalList *self, int id) {
    return &self->objs[id - 0xb0];
}

// 0x02123280
WildAnimalBase *WildAnimalList_GetEntity(WildAnimalList *self, int id) {
    return &self->objs[id - 0xb0];
}

// 0x02123294
MapObj *WildAnimal_GetShownMap(WildAnimalBase *self, void *scene) {
    int map = self->GetMap();
    if (map == SceneMapId(scene, 1)) {
        return FieldScene_GetMap(scene, 1);
    }
    if (map == SceneMapId(scene, 0)) {
        return FieldScene_GetMap(scene, 0);
    }
    return NULL;
}

// 0x02123314
WildAnimalBase *WildAnimalList_At(WildAnimalList *self, int i) {
    return &self->objs[i];
}

// 0x02123324
void WildAnimalList_Construct(WildAnimalList *self, int real, u16 id) {
    WildAnimalBase *obj = &self->objs[id - 0xb0];
    if (!real) {
        if (obj != NULL) {
            Entity_Init(obj, id);
            *(void **)obj = vtbl_WildAnimalBase;
            obj->unk40[0] = 1;
            *(void **)obj = vtbl_WildAnimalNone;
            *(int *)&obj->unk40[4] = id;
            obj->rec = &g_GameData->wildAnimals[id - 0xb0];
        }
    } else {
        if (obj != NULL) {
            Entity_Init(obj, id);
            *(void **)obj = vtbl_WildAnimalBase;
            obj->unk40[0] = 0;
            *(void **)obj = vtbl_WildAnimal;
            *(int *)&obj->unk40[4] = id;
            obj->rec = &g_GameData->wildAnimals[id - 0xb0];
        }
    }
}

// 0x021233f4
void WildAnimalList_Destruct(WildAnimalList *self, u16 id) {
    self->objs[id - 0xb0].~WildAnimalBase();
}

// 0x02123418
WildAnimalBase *WildAnimalBase_Dtor(WildAnimalBase *self) {  // D1
    Entity_DtorBase(self);
    return self;
}

// 0x0212342c
void WildAnimalList_BuildAll(WildAnimalList *self) {
    for (int id = 0xb0; id < 0xb3; id++) {
        WildAnimalList_Construct(self, g_GameData->wildAnimals[(u32)(id - 0xb0)].active, id);
    }
}

// 0x02123478
void WildAnimalList_DestroyAll(WildAnimalList *self) {
    for (int id = 0xb0; id < 0xb3; id++) {
        WildAnimalList_Destruct(self, id);
    }
}

// 0x021234a4
void WildAnimal_Reset(WildAnimalBase *self) {
    self->onMainMap = self->onSubMap = 0;
    Entity_LoadAnimalGfx(self, 0x26, 1);
    UiPos_SetShown(&self->x, 0);
    self->unk4C = 0;
    self->timer = 0;
    self->soundTimer = 300;
    self->unk52 = 60;
}

// 0x021234f0
void WildAnimal_Animate(WildAnimalBase *self, void *scene) {
    WildAnimal_GetShownMap(self, scene);
    if (--self->soundTimer == 0) {
        switch (self->rec->kind) {
        case 0x18:
            Sound_PlaySeq(0xbc, 2);
            break;
        case 0x1e:
            if (GameClockObj()->GetTime() / 1500 % 24 < 18) {
                Sound_PlaySeq(0xbd, 2);
            }
            break;
        }
        self->soundTimer = 300;
    }
    BOOL shown = FALSE;
    int map = self->GetMap();
    if (map == SceneMapId(scene, 1)) {
        shown = TRUE;
    }
    if (map == SceneMapId(scene, 0)) {
        shown = TRUE;
    }
    if (!shown) {
        return;
    }
    if (self->Anim()->timer == 0) {
        self->Anim()->frame = 0;
        SpriteAnim_LoadFrame(self->Anim());
    }
    SpriteAnim_TickOnce(self->Anim());
}

// 0x02123638
void WildAnimal_Place(WildAnimalBase *self, void *scene) {
    if (self->GetMap() != SceneMapId(scene, 1)) {
        return;
    }
    Entity_LoadAnimalGfx(self, self->rec->kind, 1);
    self->onMainMap = 1;
    UiPos_SetShown(&self->x, 1);
    Entity_SetAnimSetDir(self, 0, 0);
    Entity_SetObjPriority(self, 3);
    Entity_GetPos(self);
    Entity_SetPosFlags(self, s_SpriteWork_WorkerRescue_0 & 0xff);
    self->unk4C = 0;
    self->timer = 0;
    self->soundTimer = 300;
    self->unk52 = 60;
    switch (self->rec->kind) {
    case 0x1a:
        Entity_SetPixelPos(self, self->GetPixelX(), self->GetPixelY());
        Entity_SetHeight(self, 0);
        self->unk1D = 1;
        break;
    case 0x18:
        Entity_SetPixelPos(self, self->GetPixelX(), self->GetPixelY());
        Entity_SetHeight(self, 0);
        self->unk1D = 0;
        break;
    case 0x16:
        Entity_SetPixelPos(self, self->GetPixelX(), self->GetPixelY());
        Entity_SetHeight(self, 0);
        self->unk1D = 0;
        break;
    case 0x1e:
        Entity_SetPixelPos(self, self->GetPixelX(), self->GetPixelY());
        Entity_SetHeight(self, 0);
        self->unk1D = 0;
        break;
    case 0x15:
        Entity_SetPixelPos(self, self->GetPixelX(), self->GetPixelY());
        Entity_SetHeight(self, 0x1000);
        self->unk1D = 0;
        break;
    case 0x19:
        Entity_SetPixelPos(self, self->GetPixelX(), self->GetPixelY());
        Entity_SetHeight(self, 0x1000);
        self->unk1D = 0;
        break;
    case 0x26:
        Entity_SetPixelPos(self, self->GetPixelX(), self->GetPixelY());
        Entity_SetHeight(self, 0);
        self->unk1D = 1;
        break;
    case 0x22:
        Entity_SetPixelPos(self, self->GetPixelX(), self->GetPixelY());
        Entity_SetHeight(self, 0);
        self->unk1D = 1;
        break;
    case 0x1b:
        Entity_SetPixelPos(self, self->GetPixelX(), self->GetPixelY());
        Entity_SetHeight(self, 0);
        self->unk1D = 1;
        break;
    case 0x17:
        Entity_SetPixelPos(self, self->GetPixelX(), self->GetPixelY());
        Entity_SetHeight(self, 0x1000);
        self->unk1D = 0;
        break;
    case 0x1d:
        Entity_SetPixelPos(self, self->GetPixelX(), self->GetPixelY());
        Entity_SetHeight(self, 0);
        self->unk1D = 1;
        break;
    case 0x24:
        Entity_SetPixelPos(self, self->GetPixelX(), self->GetPixelY());
        Entity_SetHeight(self, 0);
        self->unk1D = 0;
        break;
    case 0x20:
        Entity_SetPixelPos(self, self->GetPixelX(), self->GetPixelY());
        Entity_SetHeight(self, 0);
        self->unk1D = 1;
        break;
    case 0x23:
        Entity_SetPixelPos(self, self->GetPixelX(), self->GetPixelY());
        Entity_SetHeight(self, 0);
        self->unk1D = 1;
        break;
    case 0x1f:
        Entity_SetPixelPos(self, self->GetPixelX(), self->GetPixelY());
        Entity_SetHeight(self, 0);
        self->unk1D = 0;
        break;
    case 0x1c:
        Entity_SetPixelPos(self, self->GetPixelX(), self->GetPixelY());
        Entity_SetHeight(self, 0);
        self->unk1D = 1;
        break;
    case 0x25:
        Entity_SetPixelPos(self, self->GetPixelX(), self->GetPixelY());
        Entity_SetHeight(self, 0);
        self->unk1D = 1;
        break;
    case 0x21:
        break;
    }
}

// 0x02123dfc
void WildAnimal_LoadGfx(WildAnimalBase *self, void *scene, int which) {
    BOOL show = FALSE;
    int map = SceneMapId(scene, which);
    if (which) {
        self->onMainMap = 0;
        if (map == self->GetMap()) {
            self->onMainMap = 1;
            if (!self->onSubMap) {
                show = TRUE;
            } else {
                SpriteGfx_ReuseAnimal(self->rec->kind, self->Anim(), 1);
            }
        }
    } else {
        self->onSubMap = 0;
        if (map == self->GetMap()) {
            self->onSubMap = 1;
            if (!self->onMainMap) {
                show = TRUE;
            } else {
                SpriteGfx_ReuseAnimal(self->rec->kind, self->Anim(), 0);
            }
        }
    }
    UiPos_SetShown(&self->x, self->onMainMap || self->onSubMap);
    if (!show) {
        return;
    }
    Entity_LoadAnimalGfx(self, self->rec->kind, which);
    Entity_SetAnimSetDir(self, 0, 0);
    Entity_SetObjPriority(self, 3);
    Entity_GetPos(self);
    Entity_SetPosFlags(self, s_SpriteWork_WorkerRescue_0 & 0xff);
    self->unk4C = 0;
    self->timer = 0;
    self->soundTimer = 300;
    self->unk52 = 60;
    switch (self->rec->kind) {
    case 0x1a:
        Entity_SetPixelPos(self, 0x170, 0x78);
        Entity_SetHeight(self, 0);
        self->unk1D = 1;
        break;
    case 0x18: {
        s16 i = Rand_UpTo(5) * 2;
        Entity_SetPixelPos(self, s_WildAnimalSpots_18[i], s_WildAnimalSpots_18[i + 1]);
        Entity_SetHeight(self, 0);
        self->unk1D = 0;
        break;
    }
    case 0x16: {
        s16 i = Rand_UpTo(5) * 2;
        Entity_SetPixelPos(self, s_WildAnimalSpots_16[i], s_WildAnimalSpots_16[i + 1]);
        Entity_SetHeight(self, 0);
        self->unk1D = 0;
        break;
    }
    case 0x1e: {
        s16 i = Rand_UpTo(5) * 2;
        Entity_SetPixelPos(self, s_WildAnimalSpots_1E[i], s_WildAnimalSpots_1E[i + 1]);
        Entity_SetHeight(self, 0);
        self->unk1D = 0;
        break;
    }
    case 0x15:
        Entity_SetPixelPos(self, 0x80, 0x220);
        Entity_SetHeight(self, 0x1000);
        self->unk1D = 0;
        break;
    case 0x19:
        Entity_SetPixelPos(self, 0xba, 0x168);
        Entity_SetHeight(self, 0x1000);
        self->unk1D = 0;
        break;
    case 0x26:
        Entity_SetPixelPos(self, 0x350, 0x168);
        Entity_SetHeight(self, 0);
        self->unk1D = 1;
        break;
    case 0x22:
        Entity_SetPixelPos(self, 0x280, 0x1ca);
        Entity_SetHeight(self, 0);
        self->unk1D = 1;
        break;
    case 0x1b:
        Entity_SetPixelPos(self, 0xf8, 0x136);
        Entity_SetHeight(self, 0);
        self->unk1D = 1;
        break;
    case 0x17: {
        s16 i = Rand_UpTo(5) * 2;
        Entity_SetPixelPos(self, s_WildAnimalSpots_17[i], s_WildAnimalSpots_17[i + 1]);
        Entity_SetHeight(self, 0x1000);
        self->unk1D = 0;
        break;
    }
    case 0x1d:
        Entity_SetPixelPos(self, 0x130, 0xe3);
        Entity_SetHeight(self, 0);
        self->unk1D = 1;
        break;
    case 0x24: {
        s16 i = Rand_UpTo(1) * 2;
        Entity_SetPixelPos(self, i != 0 ? 0x6e : 0xb7, 0x15e);
        Entity_SetHeight(self, 0);
        self->unk1D = 0;
        break;
    }
    case 0x20:
        Entity_SetPixelPos(self, 0x544, 0x16a);
        Entity_SetHeight(self, 0);
        self->unk1D = 1;
        break;
    case 0x23:
        Entity_SetPixelPos(self, 0x89, 0x119);
        Entity_SetHeight(self, 0);
        self->unk1D = 1;
        break;
    case 0x1f:
        Entity_SetPixelPos(self, 0xbc, 0x189);
        Entity_SetHeight(self, 0);
        self->unk1D = 0;
        break;
    case 0x1c:
        Entity_SetPixelPos(self, 0x272, 0x180);
        Entity_SetHeight(self, 0);
        self->unk1D = 1;
        break;
    case 0x25:
        Entity_SetPixelPos(self, 0x258, 0x1b6);
        Entity_SetHeight(self, 0);
        self->unk1D = 1;
        break;
    case 0x21:
        break;
    }
}

/* s_WaveTable: s16 wave table, sign in bit 15, magnitude in the low byte. */
static inline s16 Wave(u32 i) {
    return s_WaveTable[i & 0xff];
}


// 0x02124320
void WildAnimal_Update(WildAnimalBase *self, void *scene) {
    s32 x = self->x;
    s32 y = self->y;
    switch (self->rec->state) {
    case 0:
        if (self->timer == 0) {
            switch (self->rec->kind) {
            case 0x1b:
            case 0x1f:
                Entity_SetAnimSet(self, 0);
                break;
            case 0x1a:
            case 0x1c:
            case 0x1d:
            case 0x20:
            case 0x22:
            case 0x23:
            case 0x25:
            case 0x26:
                Entity_SetAnimSet(self, Rand_UpTo(1));
                break;
            }
            Entity_SetDir(self, Rand_UpTo(3));
            self->timer = Rand_UpTo(0x78) + 0x78;
            self->unk4C = 0;
        }
        if (self->unk4C < 0x10) {
            switch (self->rec->kind) {
            case 0x1b:
            case 0x1f:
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
                break;
            case 0x1a:
            case 0x1c:
            case 0x1d:
            case 0x20:
            case 0x22:
            case 0x23:
            case 0x25:
            case 0x26:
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
                break;
            }
            WildAnimal_ResolveCollision(self, scene, &x, &y);
            self->unk4C++;
        } else {
            self->timer--;
        }
        break;
    case 5:
        if (self->timer != 0) {
            self->timer--;
        } else {
            Entity_SetDir(self, Rand_UpTo(3));
            self->timer = Rand_UpTo(0x78) + 0x78;
            self->unk4C = 0;
        }
        break;
    case 2: {
        if (self->timer == 0) {
            Entity_SetAnimSetDir(self, 0, Rand_UpTo(1));
            self->timer = 0x100;
            self->unk4C = 0;
            self->rec->step = 0;
            self->rec->dx = 0;
            self->rec->dz = 0;
            Entity_SetHeight(self, 0x1000);
        }
        u8 step = self->rec->step++;
        s16 a = Wave(step);
        /* The redundant inner mask is one more pre-RA node in the b-index chain (merged away by
           the peephole after pass 1): it makes `step * 2` win over the rec reload (scheduling.md [DR]). */
        s16 b = Wave((u8)((u8)(step * 2) & 0xff));
        if (self->rec->step == 0x30) {
            Entity_SetDir(self, 0);
        }
        if (self->rec->step == 0xb0) {
            Entity_SetDir(self, 1);
        }
        if ((a & 0x8000) == 0x8000) {
            x += self->rec->dx;
            self->rec->dx = ((a & 0xff) ^ 0xff) << 5;
            x -= self->rec->dx;
        } else {
            x -= self->rec->dx;
            self->rec->dx = ((u32)a & 0xff) << 5;
            x += self->rec->dx;
        }
        if ((b & 0x8000) == 0x8000) {
            Entity_SetHeight(self, self->rec->dz + self->unk18);
            self->rec->dz = ((b & 0xff) ^ 0xff) << 3;
            Entity_SetHeight(self, self->unk18 - self->rec->dz);
        } else {
            Entity_SetHeight(self, self->unk18 - self->rec->dz);
            self->rec->dz = ((u32)b & 0xff) << 3;
            Entity_SetHeight(self, self->rec->dz + self->unk18);
        }
        self->timer--;
        break;
    }
    case 4:
        if (self->unk52 == 0) {
            switch (self->rec->kind) {
            case 0x15:
            case 0x17:
            case 0x19:
                self->rec->state = 2;
                break;
            case 0x1a:
            case 0x1c:
            case 0x1d:
            case 0x20:
            case 0x22:
            case 0x23:
            case 0x25:
            case 0x26:
                self->rec->state = 0;
                break;
            default:
                self->rec->state = 1;
                break;
            }
        } else {
            self->unk52--;
        }
        break;
    }
    Entity_SetFinePos(self, x, y);
}

// 0x02124848
void WildAnimal_ResolveCollision(WildAnimalBase *self, void *scene, s32 *x, s32 *y) {
    MapObj *map = WildAnimal_GetShownMap(self, scene);
    if (map == NULL) {
        return;
    }
    if (*x == self->x && *y == self->y) {
        return;
    }
    int px = *x >> 8;
    int py = *y >> 8;
    switch (Entity_GetPosConst(self)->dir) {
    case 0:
        py -= 8;
        break;
    case 1:
        px += 7;
        break;
    case 2:
        py += 6;
        break;
    case 3:
        px -= 7;
        break;
    }
    int tx = px >> 3;
    int ty = py >> 3;
    switch (Entity_GetPosConst(self)->dir) {
    case 0:
    case 2: {
        int t = (px - 7) >> 3;
        if (IsBlocked(map, t, ty)) {
            *x += 0x100;
            int lim = ((t + 1) * 8 + 7) << 8;
            if (*x > lim) {
                *x = lim;
            }
        }
        t = (px + 7) >> 3;
        if (IsBlocked(map, t, ty)) {
            *x -= 0x100;
            int lim = (t * 8 - 8) << 8;
            if (*x < lim) {
                *x = lim;
            }
        }
        break;
    }
    case 1:
    case 3: {
        int t = (py - 8) >> 3;
        if (IsBlocked(map, tx, t)) {
            *y += 0x100;
            int lim = ((t + 1) * 8 + 8) << 8;
            if (*y > lim) {
                *y = lim;
            }
        }
        t = (py + 6) >> 3;
        if (IsBlocked(map, tx, t)) {
            *y -= 0x100;
            int lim = (t * 8 - 7) << 8;
            if (*y < lim) {
                *y = lim;
            }
        }
        break;
    }
    }
    u32 attr = Map_GetAttr(map, tx, ty);
    if (!(attr & 0xb)) {
        u32 k = attr & 0xf0;
        if (k != 0x60 && k != 0x10) {
            return;
        }
    }
    switch (Entity_GetPosConst(self)->dir) {
    case 0:
        *y = ((ty + 1) * 8 + 8) << 8;
        break;
    case 1:
        *x = (tx * 8 - 8) << 8;
        break;
    case 2:
        *y = (ty * 8 - 7) << 8;
        break;
    case 3:
        *x = ((tx + 1) * 8 + 7) << 8;
        break;
    }
}

// 0x02124ac4
WildAnimalBase *WildAnimalBase_DeletingDtor(WildAnimalBase *self) {  // D0
    Entity_DtorBase(self);
    _ZdlPv(self);
    return self;
}

// 0x02124ae0
WildAnimalBase *WildAnimal_Dtor(WildAnimalBase *self) {  // D1
    Entity_DtorBase(self);
    return self;
}

// 0x02124af4
WildAnimalBase *WildAnimal_DeletingDtor(WildAnimalBase *self) {  // D0
    Entity_DtorBase(self);
    _ZdlPv(self);
    return self;
}

// 0x02124b10
WildAnimalBase *WildAnimalNone_Dtor(WildAnimalBase *self) {  // D1
    Entity_DtorBase(self);
    return self;
}

// 0x02124b24
void WildAnimalNone_Reset(WildAnimalBase *self) {
}

// 0x02124b28
void WildAnimalNone_Animate(WildAnimalBase *self, void *scene) {
}

// 0x02124b2c
void WildAnimalNone_Update(WildAnimalBase *self, void *scene) {
}

// 0x02124b30
void WildAnimalNone_LoadGfx(WildAnimalBase *self, void *scene, int which) {
}

// 0x02124b34
void WildAnimalNone_Place(WildAnimalBase *self, void *scene) {
}

// 0x02124b38
void WildAnimalNone_Draw(WildAnimalBase *self, MapObj *map) {
}

// 0x02124b3c
WildAnimalBase *WildAnimalNone_DeletingDtor(WildAnimalBase *self) {  // D0
    Entity_DtorBase(self);
    _ZdlPv(self);
    return self;
}

// 0x02124b58
void ObjCharSlots_Init(ObjCharSlotBitmap *self, int start, int end) {
    self->start = start / 8;
    self->end = end / 8;
    self->unk14 = 0x7f;
    MIi_CpuClear32(-1, self->bits, 0x10);
    ObjCharSlots_Reset(self);
}

// 0x02124ba4
void ObjCharSlots_FreeOne(ObjCharSlotBitmap *self, int addr) {
    int slot = addr / 8;
    self->bits[slot >> 5] &= ~(1 << (slot & 0x1f));
}

// 0x02124bd0
void ObjCharSlots_FreeKind(ObjCharSlotBitmap *self, int kind, int addr) {
    if (kind != 0x34 && kind != 0x35 && kind != 0x36) {
        int n = (ObjCharSlots_GetKindSize(self, kind) + 7) / 8;
        int slot = addr / 8;
        self->bits[slot >> 5] &= ~(((1 << n) - 1) << (slot & 0x1f));
    }
}

// 0x02124c34
void ObjCharSlots_Reset(ObjCharSlotBitmap *self) {
    for (int i = self->start; i <= self->end; i++) {
        self->bits[i >> 5] &= ~(1 << (i & 0x1f));
    }
    self->unk14 = 0x7f;
}

// 0x02124c80
int ObjCharSlots_AllocKind(ObjCharSlotBitmap *self, int kind) {
    switch (kind) {
    case 0x34:
        return 0x130;
    case 0x36:
        return 0x136;
    case 0x35:
        return 0x137;
    }
    return ObjCharSlots_Alloc(self, ObjCharSlots_GetKindSize(self, kind));
}

// 0x02124cd8
int ObjCharSlots_Alloc(ObjCharSlotBitmap *self, int size) {
    int n = (size + 7) / 8;
    u32 mask = (1 << n) - 1;
    for (int w = self->start >> 5; w < 4; w++) {
        u32 m = mask;
        u32 bits = self->bits[w];
        for (int b = 0; b <= 32 - n; b++) {
            if (!(bits & m)) {
                self->bits[w] |= m;
                return (b + w * 32) << 3;
            }
            m <<= 1;
        }
    }
    return self->start << 3;
}

// 0x02124d68
void ObjCharSlots_MarkKind(ObjCharSlotBitmap *self, int kind, int addr) {
    if (kind != 0x34 && kind != 0x35 && kind != 0x36) {
        ObjCharSlots_Mark(self, addr, ObjCharSlots_GetKindSize(self, kind));
    }
}

// 0x02124d9c
void ObjCharSlots_Mark(ObjCharSlotBitmap *self, int addr, int size) {
    int slot = addr / 8;
    int n = (size + 7) / 8;
    self->bits[slot >> 5] |= ((1 << n) - 1) << (slot & 0x1f);
}

// 0x02124de0
int ObjCharSlots_GetKindSize(ObjCharSlotBitmap *self, int kind) {
    int size = 0;
    if (kind < 0x34) {
        switch (kind) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 7:
        case 0xe:
        case 0x32:
        case 0x33:
            return 0x10;
        case 0x2f:
            return 0x20;
        default:
            return 8;
        }
    } else if (kind < 0x37) {
        switch (kind) {
        case 0x34:
            return 6;
        case 0x35:
            return 1;
        case 0x36:
            size = 1;
            break;
        }
    } else if (kind < 0x53) {
        size = 8;
    } else if (kind < 0xaf) {
        size = 8;
    }
    return size;
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void WildAnimalNone_Dtor(void);
void WildAnimalNone_DeletingDtor(void);
void WildAnimalNone_Update(void);
void WildAnimalNone_Animate(void);
void WildAnimalNone_Draw(void);
void Entity_NopShowIcon(void);
void Entity_HideIcon(void);
void WildAnimalNone_Reset(void);
void WildAnimalNone_LoadGfx(void);
void WildAnimalNone_Place(void);
void WildAnimal_Dtor(void);
void WildAnimal_DeletingDtor(void);
void WildAnimal_Update(void);
void WildAnimal_Animate(void);
void Entity_DrawDefault(void);
void WildAnimal_Reset(void);
void WildAnimal_LoadGfx(void);
void WildAnimal_Place(void);
void WildAnimalBase_Dtor(void);
void WildAnimalBase_DeletingDtor(void);
void FarmAnimal_BaseUpdate(void);
void Entity_AnimateDefault(void);
void _ZN2vt15PureVirtualBaseD1Ev(void);
void _ZN2vt15PureVirtualBaseD0Ev(void);
#pragma explicit_zero_data on
extern const s16 s_WaveTable[] = {
       0,    6,   12,   18,   25,   31,   37,   43,   49,   56,   62,   68,   74,   80,   86,   92,
      97,  103,  109,  115,  120,  126,  131,  136,  142,  147,  152,  157,  162,  167,  171,  176,
     181,  185,  189,  193,  197,  201,  205,  209,  212,  216,  219,  222,  225,  228,  231,  234,
     236,  238,  241,  243,  244,  246,  248,  249,  251,  252,  253,  254,  254,  255,  255,  255,
     255,  255,  255,  255,  254,  254,  253,  252,  251,  249,  248,  246,  244,  243,  241,  238,
     236,  234,  231,  228,  225,  222,  219,  216,  212,  209,  205,  201,  197,  193,  189,  185,
     181,  176,  171,  167,  162,  157,  152,  147,  142,  136,  131,  126,  120,  115,  109,  103,
      97,   92,   86,   80,   74,   68,   62,   56,   49,   43,   37,   31,   25,   18,   12,    6,
       1,   -6,  -12,  -18,  -25,  -31,  -37,  -43,  -49,  -56,  -62,  -68,  -74,  -80,  -86,  -92,
     -97, -103, -109, -115, -120, -126, -131, -136, -142, -147, -152, -157, -162, -167, -171, -176,
    -181, -185, -189, -193, -197, -201, -205, -209, -212, -216, -219, -222, -225, -228, -231, -234,
    -236, -238, -241, -243, -244, -246, -248, -249, -251, -252, -253, -254, -254, -255, -255, -255,
    -255, -255, -255, -255, -254, -254, -253, -252, -251, -249, -248, -246, -244, -243, -241, -238,
    -236, -234, -231, -228, -225, -222, -219, -216, -212, -209, -205, -201, -197, -193, -189, -185,
    -181, -176, -171, -167, -162, -157, -152, -147, -142, -136, -131, -126, -120, -115, -109, -103,
     -97,  -92,  -86,  -80,  -74,  -68,  -62,  -56,  -49,  -43,  -37,  -31,  -25,  -18,  -12,   -6,
       1,
};
// positions { x, y } in pixels, one of them picked at random; the suffix is the animal kind
extern const s16 s_WildAnimalSpots_18[][2] = {
    { 359, 424 },
    { 359, 518 },
    { 359, 613 },
    { 143, 424 },
    { 143, 518 },
    { 143, 613 },
};
extern const s16 s_WildAnimalSpots_16[][2] = {
    { 132, 228 },
    { 145,  72 },
    { 360,  72 },
    {  64, 256 },
    {  24, 304 },
    {  24, 456 },
};
extern const s16 s_WildAnimalSpots_1E[][2] = {
    { 169, 223 },
    { 152,  90 },
    { 367,  90 },
    {  90, 415 },
    { 148, 160 },
    { 360, 160 },
};
extern const s16 s_WildAnimalSpots_17[] = {
    688, 315, 327, 187, 312, 278, 253, 288, 247, 350,  85, 379,   0,
};
// percent, by spawn check (WildAnimalList_Spawn) and season
extern const u8 s_WildAnimalSpawnChances[][4] = {
    { 20, 30, 10, 10 },
    {  0, 20,  0,  0 },
    {  0, 25,  0,  0 },
    {  0,  0, 30,  0 },
    { 20,  0,  0,  0 },
    {  0,  0, 30,  0 },
    { 20, 30,  0,  0 },
    { 20, 50, 30, 10 },
    { 25, 15,  0,  0 },
    { 30, 20,  0,  0 },
    { 10, 10, 25, 30 },
    { 30, 20,  0,  0 },
    { 10, 10, 20,  0 },
    { 15, 15,  0,  0 },
    { 10,  0,  0,  0 },
    {  5, 10,  5, 30 },
    { 30, 10, 20,  0 },
};
u32 data_0218c780[] = {
    0xffff0000, 0x00000002, 0x00000004, 0x00000000, 0x00000000, 0x00000000,
};
void *vtbl_WildAnimalNone[] = {
    (void *)WildAnimalNone_Dtor, (void *)WildAnimalNone_DeletingDtor, (void *)WildAnimalNone_Update,
    (void *)WildAnimalNone_Animate, (void *)WildAnimalNone_Draw, (void *)Entity_NopShowIcon,
    (void *)Entity_HideIcon, (void *)WildAnimalNone_Reset, (void *)WildAnimalNone_LoadGfx,
    (void *)WildAnimalNone_Place, NULL, NULL,
};
void *vtbl_WildAnimal[] = {
    (void *)WildAnimal_Dtor, (void *)WildAnimal_DeletingDtor, (void *)WildAnimal_Update,
    (void *)WildAnimal_Animate, (void *)Entity_DrawDefault, (void *)Entity_NopShowIcon,
    (void *)Entity_HideIcon, (void *)WildAnimal_Reset, (void *)WildAnimal_LoadGfx,
    (void *)WildAnimal_Place, NULL, NULL,
};
void *vtbl_WildAnimalBase[] = {
    (void *)WildAnimalBase_Dtor, (void *)WildAnimalBase_DeletingDtor, (void *)FarmAnimal_BaseUpdate,
    (void *)Entity_AnimateDefault, (void *)Entity_DrawDefault, (void *)Entity_NopShowIcon,
    (void *)Entity_HideIcon, NULL, NULL,
    NULL, NULL, NULL,
    (void *)_ZN2vt15PureVirtualBaseD1Ev, (void *)_ZN2vt15PureVirtualBaseD0Ev, NULL,
    NULL,
};
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
