#include "game/GameData.h"
#include "game/StateMachine.h"
#include "game/FieldEntity.h"
#include "game/SpriteWork.h"
#include "game/ListMenu.h"
#include "game/data_table.h"

/*
 * Item passed by value to Shipment_ShipItem (0x020B7370): built zeroed on the stack, then copied
 * by halfwords into the argument temporary (user-written copy constructor).
 */
struct ItemArg {
    s16 id;      /* 0x0 */
    s8 variant;  /* 0x2 */
    s8 count;    /* 0x3 */

    ItemArg() {
        u16 *p = (u16 *)this;
        p[0] = 0;
        p[1] = 0;
    }
    ItemArg(int) {}
    ItemArg(const Item &other) {
        ((u16 *)this)[0] = ((const u16 *)&other)[0];
        ((u16 *)this)[1] = ((const u16 *)&other)[1];
    }
    ItemArg(const ItemArg &other) {
        ((u16 *)this)[0] = ((const u16 *)&other)[0];
        ((u16 *)this)[1] = ((const u16 *)&other)[1];
    }
};








extern "C" {

extern const u8 s_SpriteWork_AnimalCare1[];
extern const u8 s_SpriteWork_AnimalCare2[];
extern const u8 s_SpriteWork_MilkSize[];
extern const u8 s_SpriteWork_AnimalCare3Best[];
extern const u8 s_SpriteWork_WalkSpeed[];
extern const u8 s_SpriteWork_MilkSizeBest[];
extern const u8 s_SpriteWork_AnimalCare1Best[];
extern const u8 s_SpriteWork_AnimalCare3[];
extern const u8 s_SpriteWork_DebrisItemsBest[];
extern const u8 s_SpriteWork_FishChance[];
extern const u8 s_SpriteWork_DebrisItems[];
extern const u8 s_SpriteWork_WalkSteps[];
extern const u8 s_SpriteWork_AnimalCare2Best[];
extern const u8 s_SpriteWork_WoolPlacesBest[];
extern const u8 s_SpriteWork_WoolPlaces[];
extern const u8 s_SpriteWork_PauseFrames[];
extern const u8 s_SpriteWork_IdleAnims[];
extern const u16 s_SpriteWork_OffscreenFrames[][5];
extern u16 s_ItemFromFound_0[];
extern const s8 s_SpriteWork_RestTeamAnims[];
extern char vtbl_StateMsg[];
extern GameData *g_GameData;
extern int g_SpriteWork_WorkerJobWater_0;
extern char g_SpriteGfxCache[];
extern char g_ObjCharSlotsMain[];
extern char g_ObjCharSlotsSub[];
AnimalRefView *AnimalRef_Init(AnimalRefView *self, int id);
AnimalRefView *AnimalRef_Destroy(AnimalRefView *self);
void GameVar_Add(int id, int value);
void Building_SetStock(int which, s16 value);
s16 Building_GetStock(int which);
void Barn_GetInsidePos(int map, s32 *x, s32 *y);
void Barn_GetDoorPos(int map, s32 *x, s32 *y);
s16 Barn_FindEmptyTrough(s16 prev, fx32 *x, fx32 *y, int *kind);
BOOL Barn_FillTrough(s16 id, s16 kind, u8 *result);
int Field_FindDryCrop(int map, int *x, int *y, int *arg);
BOOL Field_WaterCrop(int map, int x, int y);
int Field_FindDebris(int map, int *x, int *y, int *arg);
void Field_ClearDebris(int map, int x, int y, u8 *flag);
BOOL Field_FindHarvestable(int map, int *x, int *y, int *arg);
void Field_HarvestTile(int map, int x, int y, Item *out);
BOOL Field_WaterNear(int map, int x, int y, int *dir);
void Shipment_ShipItem(UnkFD0 *self, ItemArg item, int a, int b, int c);
int Rand_UpTo(int n);
BOOL Rand_Chance(u32 percent);
void Map_ChooseStepDirNoBlock3x(void *scene, s32 x, s32 y, s32 tx, s32 ty, u8 *dir, int a, int b, int c);
s16 FarmAnimal_ListFindNeedingCare(void *list, int prev, int *kind);
BOOL FarmAnimal_ListGiveCare(void *list, int id, int kind);
s16 FarmAnimal_ListFindHarvest(void *list, int prev, s16 *arg);
BOOL FarmAnimal_ListHarvest(void *list, void *scene, int id, int a, s8 *size, s8 *variant);
void SpriteWork_WorkerLoadGfx(SpriteWorker *self, void *scene, int which);
void SpriteWork_WorkerResolveCollision(SpriteWorker *self, void *scene, s32 *x, s32 *y);
void SpriteWork_WorkerGainExperience(SpriteWorker *self);
void SpriteWork_WorkerTickWorkTime(SpriteWorker *self);
void SpriteWork_WorkerIdle(SpriteWorker *self);
void SpriteWork_WorkerOffscreenHarvest(SpriteWorker *self, int b);
void SpriteWork_WorkerOffscreenWater(SpriteWorker *self);
BOOL SpriteWork_WorkerInstantHarvest(SpriteWorker *self, int n, int b, int c);
void SpriteWork_WorkerReloadGfx(SpriteWorker *self, void *scene);
BOOL FishSpot_Update(void *obj, int kind, s16 *found);
BOOL FishSpot_Roll(void *obj, int kind, s16 *found);
EntityPos *Entity_GetPosConst(Entity *self);
EntityPos *Entity_GetPos(Entity *self);
void Entity_SetFineY(Entity *self, s32 y);
void Entity_SetMap(Entity *self, int map);
void Entity_SetPixelPos(Entity *self, int x, int y);
void Entity_SetFinePos(Entity *self, s32 x, s32 y);
void Entity_SetDir(Entity *self, int dir);
void Entity_SetAnimSet(Entity *self, int set);
MapObj *Entity_MatchMap(Entity *self, void *scene, int which);
MapObj *FieldScene_GetMap(void *scene, int which);
void ObjCharSlots_FreeKind(void *mgr, int id, int slot);
void SpriteGfx_Release(void *mgr, int a, int id, int b);
void Entity_SetFineX(Entity *self, s32 x);
void Entity_SetPixelPosMap(Entity *self, int x, int y, int map);
void Entity_SetFinePosMap(Entity *self, s32 x, s32 y, int map);
void Entity_LoadCharGfx(Entity *self, int which);
void Entity_LoadEnemyGfx(Entity *self, int id, int which);
void Entity_SetDir(Entity *self, int dir);
void Entity_SetAnimSet(Entity *self, int set);
void Entity_SetAnimSetDir(Entity *self, int set, int dir);
void Entity_SetObjPriority(Entity *self, int value);
void Entity_SetPosFlags(Entity *self, int flags);
void Entity_ClearPosFlags(Entity *self, int flags);
void Entity_SetSpriteFlags(Entity *self, int flags);
void Entity_ClearSpriteFlags(Entity *self, int flags);
void Entity_SetHeight(Entity *self, int value);
BOOL Entity_Animate(Entity *self, int force);
void Entity_Draw(Entity *self, MapObj *map, int prio, int layer);
MapObj *Entity_MatchMap(Entity *self, void *scene, int which);
MovingEntity *MovingEntity_Init(MovingEntity *self, int id);
void MovingEntity_DrawIcon(MovingEntity *self, MapObj *map, int prio, int layer);
void MovingEntity_UpdateIcon(MovingEntity *self);

/* The item found by a harvest sprite (entity 0x83 finds two). */
static inline ItemArg FoundItem(SpriteWorker *self, s16 id) {
    ItemArg item;
    item.id = id;
    item.count = self->id == 0x83 ? 2 : 1;
    ItemArg &r = item;
    return r;
}

/*
 * {found.id, found.variant, 1}: the ROM copies the constant half of an initializer template
 * (s_ItemFromFound_0 + 2, this file's .rodata) and fills in the rest.
 */
/*
 * FoundItem with the found id taken by `const s16 &`: the item's address (sp+6) is then computed
 * ahead of the record address and the zero / bitfield registers come out as in 0x020DF31C [XR].
 */
static inline ItemArg FoundItemRef(SpriteWorker *self, const s16 &id) {
    ItemArg item;
    item.id = id;
    item.count = self->id == 0x83 ? 2 : 1;
    ItemArg &r = item;
    return r;
}

static inline ItemArg ItemFromFound(const Item &found, int tmpl) {
    ItemArg item(0);
    ((u16 *)&item)[1] = s_ItemFromFound_0[tmpl];
    item.id = found.id;
    item.variant = *(const u16 *)&found.variant;
    ItemArg &r = item;
    return r;
}

static inline ItemArg MakeItem(int id, int variant, int count) {
    ItemArg item(0);
    item.id = id;
    item.variant = variant;
    item.count = count;
    ItemArg &r = item;
    return r;
}

static inline SpriteRec *RecOfId(int id) {
    return &((SpriteRec *)g_GameData->spriteRecs)[id - 0x53];
}






static inline EntityPos *PosOf(int id) {
    return (EntityPos *)((u8 *)g_GameData->entityPos + id * 8);
}

/*
 * &entityPos[id] kept as (gd + 0xFDC) + id * 8 with the field offset unfolded: the base pointer
 * is assigned twice (batch LO idiom, addressing.md); its `id * 8` is CSE'd with later PosOf(id).
 */
static inline EntityPos *PosRec(int id) {
    EntityPos *p = g_GameData->entityPos;
    p = (EntityPos *)((u8 *)p + id * 8);
    return p;
}

static inline SpriteRec *SelfRec(SpriteWorker *self) {
    return &((SpriteRec *)g_GameData->spriteRecs)[self->id - 0x53];
}
BOOL SpriteWork_WorkerInstantWater(SpriteWorker *self, int n, int b, int c);

// 0x020ddeb8
void SpriteWork_WorkerJobStaminaIdle(SpriteWorker *self) {
    if (self->actionTimer == 0) {
        if (self->animSet == 3) {
            Entity_SetAnimSet(self, 0);
        } else {
            BOOL turn = FALSE;
            if (self->animSet == 0) {
                if (Rand_Chance(0x50)) {
                    turn = TRUE;
                }
            } else if (self->animSet == 5) {
                if (Rand_Chance(0x32)) {
                    turn = TRUE;
                }
            } else if (self->animSet == 7) {
                if (Rand_Chance(0x46)) {
                    turn = TRUE;
                }
            }
            if (turn) {
                Entity_SetAnimSet(self, s_SpriteWork_RestTeamAnims[Rand_UpTo(9)]);
            }
            Entity_SetDir(self, Rand_UpTo(3));
        }
        self->actionTimer = Rand_UpTo(0xb4) + 0x3c;
        self->stepCounter = 0;
    }
    self->actionTimer--;
}

// 0x020ddf9c
void SpriteWork_WorkerJobWater(SpriteWorker *self, void *scene) {
    s32 x;
    s32 y;
    int tx;
    int ty;
    int dir2;
    u8 dir;
    int id = self->id;
    x = self->x;
    y = self->y;
    SpriteRec *rec = RecOfId(id);
    SpriteWork_WorkerTickWorkTime(self);
    if (self->actionTimer == 0) {
        self->actionTimer = s_SpriteWork_PauseFrames[self->level] + Rand_UpTo(0x1e);
        self->stepCounter = 0;
        if (rec->bit7 == 1) {
            SpriteWork_WorkerIdle(self);
        } else {
            if (self->targetIndexValid == 0) {
                self->targetIndex = g_SpriteWork_WorkerJobWater_0;
                self->targetFound = Field_FindDryCrop(self->GetMap(), &tx, &ty, &self->targetIndex);
                g_SpriteWork_WorkerJobWater_0 = self->targetIndex + 1;
                self->targetIndexValid = 1;
            } else {
                int prev = self->targetIndex;
                self->targetFound = Field_FindDryCrop(self->GetMap(), &tx, &ty, &self->targetIndex);
                if (prev != self->targetIndex) {
                    self->targetIndexValid = 0;
                    return;
                }
            }
            if (self->targetFound != 0) {
                if (self->animSet == 3) {
                    Entity_SetAnimSet(self, 0);
                    return;
                }
                Entity_SetAnimSet(self, 1);
                self->targetX = tx << 12;
                self->targetY = ty << 12;
                dir = Entity_GetPosConst(self)->dir;
                Map_ChooseStepDirNoBlock3x(scene, x, y, self->targetX + 0x800, self->targetY + 0x800, &dir, 3, 0x60, 0x10);
                Entity_SetDir(self, dir);
            } else {
                self->actionTimer = Rand_UpTo(0xb4) + 0x3c;
                Entity_SetAnimSet(self, s_SpriteWork_IdleAnims[Rand_UpTo(9)]);
                Entity_SetDir(self, Rand_UpTo(3));
                self->unk4C = 1;
                rec->unk6 = 0;
                rec->unk4 = 0;
            }
        }
    }
    int step;
    int steps;
    if (rec->bit7) {
        step = 0x100;
        steps = 0x10;
    } else {
        step = s_SpriteWork_WalkSpeed[self->level] << 8;
        steps = s_SpriteWork_WalkSteps[self->level];
    }
    if (self->stepCounter < steps) {
        if (self->animSet == 1) {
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
            SpriteWork_WorkerResolveCollision(self, scene, &x, &y);
            if (!rec->bit7 && self->targetFound != 0) {
                dir2 = Entity_GetPosConst(self)->dir;
                BOOL hit;
                if (x > self->targetX + 0x1800 || x < self->targetX - 0x800 || y > self->targetY + 0x1800 ||
                    y < self->targetY - 0x700) {
                    hit = Field_WaterNear(self->GetMap(), x, y, &dir2);
                } else {
                    int ty2 = self->targetY >> 12;
                    int tx2 = self->targetX >> 12;
                    hit = Field_WaterCrop(self->GetMap(), tx2, ty2);
                }
                if (hit) {
                    SpriteWork_WorkerGainExperience(self);
                    rec->bit2 = 1;
                    Entity_SetAnimSet(self, 3);
                    Entity_SetDir(self, dir2);
                    self->stepCounter = 0x10;
                    self->actionTimer = 0x78;
                }
            }
        }
        self->stepCounter++;
    } else {
        self->actionTimer--;
    }
    Entity_SetFinePos(self, x, y);
}

}  // extern "C"
/* Shipment_ShipItem seen with the item by reference: the caller's named copy is passed directly. */
namespace shipref {
extern "C" void Shipment_ShipItem(UnkFD0 *self, const ItemArg &item, int a, int b, int c);
}
extern "C" {

// 0x020de400
void SpriteWork_WorkerOffscreenProducts(SpriteWorker *self, void *scene) {
    if (self->unk4E != 0) {
        SpriteWork_WorkerOffscreenHarvest(self, (int)scene);
        return;
    }
    SpriteRec *rec = SelfRec(self);
    if (rec->unk8 == 0) {
        rec->unk8 = s_SpriteWork_OffscreenFrames[rec->team][self->level];
        self->unk60 = FarmAnimal_ListFindHarvest(self->farmAnimals, self->unk60, &self->unk62);
        if (self->unk60 != -1) {
            if (self->unk62 == self->GetMap()) {
                int x;
                int y;
                int item;
                int count;
                u8 t0;
                if (self->id == 0x53) {
                    t0 = s_SpriteWork_WoolPlacesBest[self->level];
                } else {
                    t0 = s_SpriteWork_WoolPlaces[self->level];
                }
                s8 size = t0;
                s8 variant;
                s8 orig = *(volatile s8 *)&size;
                if (!FarmAnimal_ListHarvest(self->farmAnimals, scene, self->unk60, 0, &size, &variant)) {
                    return;
                }
                int id = self->unk60;
                GameData *gd = g_GameData;
                int off = (id - 0x37) * 0x18;
                AnimalRec *animals = gd->animals;
                switch (((AnimalRec *)((u8 *)animals + off))->kind) {
                case 1: {
                    x = gd->entityPos[id].x;
                    y = gd->entityPos[id].y;
                    u8 t;
                    if (self->id == 0x53) {
                        t = s_SpriteWork_MilkSizeBest[self->level];
                    } else {
                        t = s_SpriteWork_MilkSize[self->level];
                    }
                    if (t == 1) {
                        item = 0x16f;
                    } else if (t == 2) {
                        item = 0x170;
                    } else if (t == 3) {
                        item = 0x171;
                    }
                    count = 1;
                    break;
                }
                case 2:
                    x = gd->entityPos[id].x;
                    y = gd->entityPos[id].y;
                    if (size == 0) {
                        if (orig == 1) {
                            item = 0x2e;
                        } else if (orig == 3) {
                            item = 0x2f;
                        } else if (orig == 5) {
                            item = 0x30;
                        }
                        count = 1;
                    } else {
                        switch (orig) {
                        case 5:
                            if (size == 4) {
                                item = 0x2e;
                                count = 1;
                            } else if (size == 3) {
                                item = 0x2e;
                                count = 2;
                            } else if (size == 2) {
                                item = 0x2f;
                                count = 1;
                            } else if (size == 1) {
                                item = 0x2f;
                                count = 2;
                            }
                            break;
                        case 3:
                            if (size == 2) {
                                item = 0x2e;
                                count = 1;
                            } else if (size == 1) {
                                item = 0x2e;
                                count = 2;
                            }
                            break;
                        }
                    }
                    break;
                case 3: {
                    AnimalRec *b = &animals[id - 0x37];
                    int v = b->unk0_21;
                    x = b->b.values[1];
                    y = b->b.values[2];
                    if (v >= 800) {
                        item = 0x174;
                    } else if (v >= 400) {
                        item = 0x173;
                    } else {
                        item = 0x172;
                    }
                    count = 1;
                    break;
                }
                case 4: {
                    AnimalRec *b = &animals[id - 0x37];
                    int v = b->unk0_21;
                    x = b->b.values[1];
                    y = b->b.values[2];
                    if (v >= 800) {
                        item = 0x178;
                    } else if (v >= 400) {
                        item = 0x177;
                    } else {
                        item = 0x176;
                    }
                    count = 1;
                    break;
                }
                }
                ItemArg arg = MakeItem(item, variant, count);
                shipref::Shipment_ShipItem(&gd->shipment, arg, 0, (int)scene, 1);
                Entity_SetPixelPos(self, x, y);
                SpriteWork_WorkerGainExperience(self);
                rec->bit2 = 1;
                StateMachine_Post(self->sm, 0x14);
                return;
            }
            s32 x;
            s32 y;
            if (self->unk62 == 1) {
                Barn_GetDoorPos(self->GetMap(), &x, &y);
                Entity_SetMap(self, 1);
                Entity_SetFinePos(self, x, y);
            } else if (self->GetMap() != 1) {
                Barn_GetDoorPos(self->GetMap(), &x, &y);
                Entity_SetMap(self, 1);
                Entity_SetFinePos(self, x, y);
            } else {
                int pid = *(volatile s16 *)&self->unk60;
                Entity_SetMap(self, PosOf(pid)->map);
                Barn_GetInsidePos(self->GetMap(), &x, &y);
                Entity_SetFinePos(self, x, y);
                Entity_SetFineY(self, self->y - 0x800);
            }
            SpriteWork_WorkerReloadGfx(self, scene);
        } else {
            self->unk62 = Barn_FindEmptyTrough(self->unk62, &self->targetX, &self->targetY, &self->targetFound);
            if (self->unk62 != -1) {
                if (self->unk62 == self->GetMap()) {
                    u8 result;
                    self->GetMap();
                    if (!Barn_FillTrough(self->GetMap(), self->targetFound, &result)) {
                        return;
                    }
                    Entity_SetPixelPos(self, self->targetX >> 8, self->targetY >> 8);
                    SpriteWork_WorkerGainExperience(self);
                    rec->bit2 = 1;
                    return;
                }
                if (self->unk62 == 1) {
                    s32 x;
                    s32 y;
                    Barn_GetDoorPos(self->GetMap(), &x, &y);
                    Entity_SetMap(self, 1);
                    Entity_SetFinePos(self, x, y);
                    SpriteWork_WorkerReloadGfx(self, scene);
                    return;
                }
                s32 x;
                s32 y;
                Entity_SetMap(self, self->unk62);
                Barn_GetInsidePos(self->GetMap(), &x, &y);
                Entity_SetFinePos(self, x, y);
                Entity_SetFineY(self, self->y - 0x800);
                SpriteWork_WorkerReloadGfx(self, scene);
                return;
            }
            if (self->GetMap() == 1) {
                self->unk4C = 1;
                rec->unk6 = 0;
                rec->unk4 = 0;
                return;
            }
            s32 x;
            s32 y;
            Barn_GetDoorPos(self->GetMap(), &x, &y);
            Entity_SetMap(self, 1);
            Entity_SetFinePos(self, x, y);
            SpriteWork_WorkerReloadGfx(self, scene);
        }
    } else {
        rec->unk8--;
    }
}

// 0x020deaf4
void SpriteWork_WorkerOffscreenDebris(SpriteWorker *self) {
    SpriteRec *rec = SelfRec(self);
    if (rec->unk8 == 0 || self->unk4F == 0) {
        rec->unk8 = s_SpriteWork_OffscreenFrames[rec->team][self->level];
        int x;
        int y;
        u8 flag;
        if ((self->targetFound = Field_FindDebris(self->GetMap(), &x, &y, 0)) != 0) {
            if (self->unk4F == 1) {
                Field_ClearDebris(self->GetMap(), x, y, &flag);
                Entity_SetPixelPos(self, x << 4, y << 4);
                SpriteWork_WorkerGainExperience(self);
                rec->bit2 = 1;
                s16 count = self->targetFound;
                int amount;
                if (self->id == 0x5f) {
                    amount = count * s_SpriteWork_DebrisItemsBest[self->level];
                } else {
                    amount = count * s_SpriteWork_DebrisItems[self->level];
                }
                if (flag) {
                    Building_SetStock(0, (s16)(amount + Building_GetStock(0)));
                } else {
                    Building_SetStock(1, (s16)(amount + Building_GetStock(1)));
                }
                StateMachine_Post(self->sm, 0x12);
            }
        } else {
            self->unk4C = 1;
            rec->unk6 = 0;
            rec->unk4 = 0;
        }
        self->unk4F = 1;
    } else {
        rec->unk8--;
    }
}

// 0x020decc8
void SpriteWork_WorkerOffscreenAnimalCare(SpriteWorker *self, void *scene) {
    if (self->unk4E != 0) {
        SpriteWork_WorkerOffscreenWater(self);
        return;
    }
    SpriteRec *rec = SelfRec(self);
    if (rec->unk8 == 0) {
        rec->unk8 = s_SpriteWork_OffscreenFrames[rec->team][self->level];
        self->unk60 = FarmAnimal_ListFindNeedingCare(self->farmAnimals, self->unk60, &self->targetFound);
        int id = self->unk60;
        if (id != -1) {
            /* PosRec's `id * 8` is the byte offset PosOf(id) reuses below (lsl r6). */
            if (self->GetMap() == PosRec(id)->map) {
                if (!FarmAnimal_ListGiveCare(self->farmAnimals, id, self->targetFound)) {
                    return;
                }
                int bonus = 0;
                if (self->targetFound == 1) {
                    if (self->id == 0x6b) {
                        bonus = s_SpriteWork_AnimalCare1Best[self->level];
                    } else {
                        bonus = s_SpriteWork_AnimalCare1[self->level];
                    }
                } else if (self->targetFound == 2) {
                    bonus = self->id == 0x6b ? s_SpriteWork_AnimalCare2Best[self->level] : s_SpriteWork_AnimalCare2[self->level];
                    GameVar_Add(0xb6, 1);
                } else if (self->targetFound == 3) {
                    bonus = self->id == 0x6b ? s_SpriteWork_AnimalCare3Best[self->level] : s_SpriteWork_AnimalCare3[self->level];
                    GameVar_Add(0xb4, 1);
                }
                {
                    AnimalRefView obj;
                    AnimalRef_Init(&obj, self->unk60);
                    obj.Data()->vfunc28(bonus + obj.Data()->vfunc24());
                    obj.Data()->vfunc24();
                    AnimalRef_Destroy(&obj);
                }
                StateMachine_Post(self->sm, 0x11);
                GameData *gd = g_GameData;
                EntityPos *pos = PosOf(id);
                int x = pos->x;
                int y = pos->y;
                if (x >= 0xa8 && x <= 0xdf && y >= 0x1f9 && y <= 0x234) {
                    x = 0xdf;
                }
                if (gd->unk61EC[12].flag) {
                    Unk61ECRec *b = gd->unk61EC;
                    int bx = b[12].pos.x << 4;
                    int by = b[12].pos.y << 4;
                    if (x > bx && x < bx + 0x30 && y > by && y < by + 0x40) {
                        x = bx + 0x2c;
                    }
                }
                Entity_SetPixelPos(self, x, y);
                SpriteWork_WorkerGainExperience(self);
                rec->bit2 = 1;
                return;
            }
            self->unk62 = PosRec(id)->map;
            if (self->unk62 == 1) {
                s32 x;
                s32 y;
                Barn_GetDoorPos(self->GetMap(), &x, &y);
                Entity_SetMap(self, 1);
                Entity_SetFinePos(self, x, y);
            } else if (self->GetMap() != 1) {
                s32 x;
                s32 y;
                Barn_GetDoorPos(self->GetMap(), &x, &y);
                Entity_SetMap(self, 1);
                Entity_SetFinePos(self, x, y);
            } else {
                s32 x;
                s32 y;
                Entity_SetMap(self, PosOf(id)->map);
                Barn_GetInsidePos(self->GetMap(), &x, &y);
                Entity_SetFineY(self, self->y - 0x800);
                Entity_SetFinePos(self, x, y);
            }
            SpriteWork_WorkerReloadGfx(self, scene);
        } else {
            if (self->GetMap() == 1) {
                self->unk4C = 1;
                rec->unk6 = 0;
                rec->unk4 = 0;
                return;
            }
            s32 x;
            s32 y;
            Barn_GetDoorPos(self->GetMap(), &x, &y);
            Entity_SetMap(self, 1);
            Entity_SetFinePos(self, x, y);
            SpriteWork_WorkerReloadGfx(self, scene);
        }
    } else {
        rec->unk8--;
    }
}

// 0x020df16c
void SpriteWork_WorkerOffscreenHarvest(SpriteWorker *self, int b) {
    SpriteRec *rec = SelfRec(self);
    if (rec->unk8 == 0 || self->unk4F == 0) {
        rec->unk8 = s_SpriteWork_OffscreenFrames[rec->team][self->level];
        int x;
        int y;
        if (Field_FindHarvestable(self->GetMap(), &x, &y, 0)) {
            if (self->unk4F == 1) {
                SpriteWork_WorkerGainExperience(self);
                rec->bit2 = 1;
                Item found;
                Field_HarvestTile(self->GetMap(), x, y, &found);
                Entity_SetPixelPos(self, x << 4, y << 4);
                Shipment_ShipItem(&g_GameData->shipment, ItemFromFound(found, 0), 0, b, 1);
                StateMachine_Post(self->sm, 0x14);
            }
        } else {
            self->unk4C = 1;
            rec->unk6 = 0;
            rec->unk4 = 0;
        }
        self->unk4F = 1;
    } else {
        rec->unk8--;
    }
}

// 0x020df31c
void SpriteWork_WorkerOffscreenFish(SpriteWorker *self, int b) {
    s16 found;
    if (!FishSpot_Update(self->unk40, s_SpriteWork_FishChance[self->level], &found)) {
        return;
    }
    SpriteWork_WorkerGainExperience(self);
    SelfRec(self)->bit2 = TRUE;
    Shipment_ShipItem(&g_GameData->shipment, FoundItemRef(self, found), 0, b, 1);
    StateMachine_Post(self->sm, 0x14);
    StateMachine_Post(self->sm, 0x15);
}


// 0x020df430
void SpriteWork_WorkerOffscreenStaminaIdle(SpriteWorker *self) {
}

// 0x020df434
void SpriteWork_WorkerOffscreenWater(SpriteWorker *self) {
    SpriteRec *rec = SelfRec(self);
    if (rec->unk8 == 0 || self->unk4F == 0) {
        rec->unk8 = s_SpriteWork_OffscreenFrames[rec->team][self->level];
        int x;
        int y;
        if (Field_FindDryCrop(self->GetMap(), &x, &y, 0)) {
            if (self->unk4F == 1) {
                Field_WaterCrop(self->GetMap(), x, y);
                Entity_SetPixelPos(self, x << 4, y << 4);
                SpriteWork_WorkerGainExperience(self);
                rec->bit2 = 1;
            }
        } else {
            self->unk4C = 1;
            rec->unk6 = 0;
            rec->unk4 = 0;
        }
        self->unk4F = 1;
    } else {
        rec->unk8--;
    }
}

// 0x020df568
BOOL SpriteWork_WorkerInstantProducts(SpriteWorker *self, int n, void *scene) {
    if (self->unk4E != 0) {
        return SpriteWork_WorkerInstantHarvest(self, n, (int)scene, 0);
    }
    SpriteRec *rec = SelfRec(self);
    for (; n != 0; n--) {
        rec->unk8 = s_SpriteWork_OffscreenFrames[rec->team][self->level];
        self->unk60 = FarmAnimal_ListFindHarvest(self->farmAnimals, self->unk60, &self->unk62);
        if (self->unk60 != -1) {
            int item;
            int count;
            u8 t0;
            if (self->id == 0x53) {
                t0 = s_SpriteWork_WoolPlacesBest[self->level];
            } else {
                t0 = s_SpriteWork_WoolPlaces[self->level];
            }
            s8 size = t0;
            s8 variant;
            s8 orig = *(volatile s8 *)&size;
            if (FarmAnimal_ListHarvest(self->farmAnimals, scene, self->unk60, 0, &size, &variant)) {
                int id = self->unk60;
                GameData *gd = g_GameData;
                int off = (id - 0x37) * 0x18;
                AnimalRec *animals = gd->animals;
                switch (((AnimalRec *)((u8 *)animals + off))->kind) {
                case 1: {
                    u8 t;
                    if (self->id == 0x53) {
                        t = s_SpriteWork_MilkSizeBest[self->level];
                    } else {
                        t = s_SpriteWork_MilkSize[self->level];
                    }
                    if (t == 1) {
                        item = 0x16f;
                    } else if (t == 2) {
                        item = 0x170;
                    } else if (t == 3) {
                        item = 0x171;
                    }
                    count = 1;
                    break;
                }
                case 2:
                    if (size == 0) {
                        if (orig == 1) {
                            item = 0x2e;
                        } else if (orig == 3) {
                            item = 0x2f;
                        } else if (orig == 5) {
                            item = 0x30;
                        }
                        count = 1;
                    } else {
                        switch (orig) {
                        case 5:
                            if (size == 4) {
                                item = 0x2e;
                                count = 1;
                            } else if (size == 3) {
                                item = 0x2e;
                                count = 2;
                            } else if (size == 2) {
                                item = 0x2f;
                                count = 1;
                            } else if (size == 1) {
                                item = 0x2f;
                                count = 2;
                            }
                            break;
                        case 3:
                            if (size == 2) {
                                item = 0x2e;
                                count = 1;
                            } else if (size == 1) {
                                item = 0x2e;
                                count = 2;
                            }
                            break;
                        }
                    }
                    break;
                case 3: {
                    AnimalRec *b = &animals[id - 0x37];
                    int v = b->unk0_21;
                    if (v >= 800) {
                        item = 0x174;
                    } else if (v >= 400) {
                        item = 0x173;
                    } else {
                        item = 0x172;
                    }
                    count = 1;
                    break;
                }
                case 4: {
                    AnimalRec *b = &animals[id - 0x37];
                    int v = b->unk0_21;
                    if (v >= 800) {
                        item = 0x178;
                    } else if (v >= 400) {
                        item = 0x177;
                    } else {
                        item = 0x176;
                    }
                    count = 1;
                    break;
                }
                }
                ItemArg arg = MakeItem(item, variant, count);
                shipref::Shipment_ShipItem(&gd->shipment, arg, 0, (int)scene, 1);
                SpriteWork_WorkerGainExperience(self);
                rec->bit2 = 1;
            }
        } else {
            self->unk62 = Barn_FindEmptyTrough(self->unk62, &self->targetX, &self->targetY, &self->targetFound);
            int t = self->unk62;
            if (t != -1) {
                u8 result;
                if (Barn_FillTrough(t, self->targetFound, &result)) {
                    SpriteWork_WorkerGainExperience(self);
                    rec->bit2 = 1;
                }
            } else {
                Entity_SetMap(self, 1);
                SpriteWork_WorkerReloadGfx(self, scene);
                self->unk4C = 1;
                rec->unk6 = 0;
                rec->unk4 = 0;
                return TRUE;
            }
        }
    }
    return FALSE;
}

// 0x020df900
BOOL SpriteWork_WorkerInstantDebris(SpriteWorker *self, int n) {
    SpriteRec *rec = SelfRec(self);
    int map = self->GetMap();
    for (; n != 0; n--) {
        rec->unk8 = s_SpriteWork_OffscreenFrames[rec->team][self->level];
        int x;
        int y;
        u8 flag;
        if ((self->targetFound = Field_FindDebris(self->GetMap(), &x, &y, 0)) != 0) {
            Field_ClearDebris(self->GetMap(), x, y, &flag);
            SpriteWork_WorkerGainExperience(self);
            rec->bit2 = 1;
            s16 count = self->targetFound;
            int amount = count * (self->id == 0x5f ? s_SpriteWork_DebrisItemsBest[self->level] : s_SpriteWork_DebrisItems[self->level]);
            if (flag) {
                Building_SetStock(0, (s16)(amount + Building_GetStock(0)));
            } else {
                Building_SetStock(1, (s16)(amount + Building_GetStock(1)));
            }
        } else {
            self->unk4C = 1;
            rec->unk6 = 0;
            rec->unk4 = 0;
            return TRUE;
        }
    }
    return FALSE;
}

// 0x020dfa98
BOOL SpriteWork_WorkerInstantAnimalCare(SpriteWorker *self, int n, void *scene) {
    if (self->unk4E != 0) {
        return SpriteWork_WorkerInstantWater(self, n, (int)scene, 0);
    }
    
    SpriteRec *rec = SelfRec(self);
    for (; n != 0; n--) {
        rec->unk8 = s_SpriteWork_OffscreenFrames[rec->team][self->level];
        self->unk60 = FarmAnimal_ListFindNeedingCare(self->farmAnimals, self->unk60, &self->targetFound);
        if (self->unk60 != -1) {
            if (FarmAnimal_ListGiveCare(self->farmAnimals, self->unk60, self->targetFound)) {
                int add = 0;
                if (self->targetFound == 1) {
                    if (self->id == 0x6b) {
                        add = s_SpriteWork_AnimalCare1Best[self->level];
                    } else {
                        add = s_SpriteWork_AnimalCare1[self->level];
                    }
                } else if (self->targetFound == 2) {
                    if (self->id == 0x6b) {
                        add = s_SpriteWork_AnimalCare2Best[self->level];
                    } else {
                        add = s_SpriteWork_AnimalCare2[self->level];
                    }
                    GameVar_Add(0xb6, 1);
                } else if (self->targetFound == 3) {
                    if (self->id == 0x6b) {
                        add = s_SpriteWork_AnimalCare3Best[self->level];
                    } else {
                        add = s_SpriteWork_AnimalCare3[self->level];
                    }
                    GameVar_Add(0xb4, 1);
                }
                {
                    AnimalRefView ref;
                    AnimalRef_Init(&ref, self->unk60);
                    ref.Data()->vfunc28(add + ref.Data()->vfunc24());
                    ref.Data()->vfunc24();
                    AnimalRef_Destroy(&ref);
                }
                SpriteWork_WorkerGainExperience(self);
                rec->bit2 = 1;
            }
        } else {
            Entity_SetMap(self, 1);
            Entity_GetPos(self)->map = 1;
            SpriteWork_WorkerReloadGfx(self, scene);
            self->unk4C = 1;
            rec->unk6 = 0;
            rec->unk4 = 0;
            return TRUE;
        }
    }
    return FALSE;
}

// 0x020dfcb4
BOOL SpriteWork_WorkerInstantHarvest(SpriteWorker *self, int n, int b, int c) {
    SpriteRec *rec = SelfRec(self);
    for (; n != 0; n--) {
        rec->unk8 = s_SpriteWork_OffscreenFrames[rec->team][self->level];
        int x;
        int y;
        if (Field_FindHarvestable(self->GetMap(), &x, &y, 0)) {
            SpriteWork_WorkerGainExperience(self);
            rec->bit2 = 1;
            Item found;
            Field_HarvestTile(self->GetMap(), x, y, &found);
            Shipment_ShipItem(&g_GameData->shipment, ItemFromFound(found, 2), 0, b, 1);
        } else {
            self->unk4C = 1;
            rec->unk6 = 0;
            rec->unk4 = 0;
            return TRUE;
        }
    }
    return FALSE;
}

// 0x020dfe0c
BOOL SpriteWork_WorkerInstantFish(SpriteWorker *self, int n, int b) {
    for (; n != 0; n--) {
        s16 found;
        if (FishSpot_Roll(self->unk40, s_SpriteWork_FishChance[self->level], &found)) {
            SpriteWork_WorkerGainExperience(self);
            ((SpriteRec *)g_GameData->spriteRecs)[self->id - 0x53].bit2 = 1;
            Shipment_ShipItem(&g_GameData->shipment, FoundItem(self, found), 0, b, 1);
        }
    }
    return FALSE;
}

// 0x020dfef0
BOOL SpriteWork_WorkerInstantStaminaIdle(SpriteWorker *self) {
    return FALSE;
}

// 0x020dfef8
BOOL SpriteWork_WorkerInstantWater(SpriteWorker *self, int n, int b, int c) {
    SpriteRec *rec = SelfRec(self);
    for (; n != 0; n--) {
        rec->unk8 = s_SpriteWork_OffscreenFrames[rec->team][self->level];
        int x;
        int y;
        if ((self->targetFound = Field_FindDryCrop(self->GetMap(), &x, &y, 0)) != 0) {
            Field_WaterCrop(self->GetMap(), x, y);
            SpriteWork_WorkerGainExperience(self);
            rec->bit2 = 1;
        } else {
            self->unk4C = 1;
            rec->unk6 = 0;
            rec->unk4 = 0;
            return TRUE;
        }
    }
    return FALSE;
}

// 0x020e0008
void SpriteWork_WorkerReloadGfx(SpriteWorker *self, void *scene) {
    if (self->onMainMap) {
        SpriteGfx_Release(g_SpriteGfxCache, 1, self->id, 1);
        ObjCharSlots_FreeKind(g_ObjCharSlotsMain, self->id, Entity_Anim(self)->tile);
    }
    if (self->onSubMap) {
        SpriteGfx_Release(g_SpriteGfxCache, 1, self->id, 0);
        ObjCharSlots_FreeKind(g_ObjCharSlotsSub, self->id, Entity_Anim(self)->tile);
    }
    self->cellAnim = 0;
    self->onSubMap = 0;
    self->onMainMap = 0;
    Entity_MatchMap(self, scene, 1);
    Entity_MatchMap(self, scene, 0);
    SpriteWork_WorkerLoadGfx(self, scene, 1);
    if (FieldScene_GetMap(scene, 0) != NULL) {
        SpriteWork_WorkerLoadGfx(self, scene, 0);
    }
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
#pragma explicit_zero_data on
extern const u16 s_ItemFromFound_0[] = {
    256,   0, 256,   0,
};
extern const S8Table<12> s_SpriteWork_RestTeamAnims = { {
    0, 0, 5, 5, 5, 7, 7, 7, 7, 7, 0, 0,
} };
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
