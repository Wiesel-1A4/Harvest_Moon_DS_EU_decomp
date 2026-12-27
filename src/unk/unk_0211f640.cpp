// Entity 0xAF (game/Prowler.h) and two functions before it.

#include "types.h"
#include "game/GameData.h"
#include "game/GameClock.h"
#include "game/StateMachine.h"
#include "game/human_npc.h"
#include "game/Prowler.h"

/* Object at LiftItemOwner+0x7A0 (layout unknown). */
struct LiftItemOwnerObj7A0 {
    u8 unk0[0x10];
    u16 unk10;    /* 0x10 */
    u8 unk12;     /* 0x12 */
    u8 unk13;     /* 0x13 */
};

/* Owner of Player_LiftItemInFront (called by ReadingList_PostVBlank): the player entity at +0x5C4. */
struct LiftItemOwner {
    u8 unk0[0x5C4];
    MovingEntity player;            /* 0x5C4 */
    u8 unk634[0x65C - 0x634];
    u8 unk65C[0x7A0 - 0x65C];       /* 0x65C: passed to Player_HoldItem */
    LiftItemOwnerObj7A0 *unk7A0;         /* 0x7A0 */
    u8 unk7A4[0x7D0 - 0x7A4];
    StateMachine *sm;               /* 0x7D0 */
};

typedef char __check_Unk0211f640_player[((unsigned long)&((LiftItemOwner *)0)->player == 0x5C4) ? 1 : -1];
typedef char __check_Unk0211f640_unk65C[((unsigned long)&((LiftItemOwner *)0)->unk65C == 0x65C) ? 1 : -1];
extern "C" {

extern const u16 s_SpriteWork_WorkerRescue_0;
extern char vtbl_StateMsg[];
extern char vtbl_ClockVar[];
extern char vtbl_Prowler[];
extern GameData *g_GameData;
void UiPos_SetShown(void *pos, int show);
BOOL _Z12GetEventFlagj(u32 flag);
Item *Player_GetTool(void);
BOOL Weather_GetToday(void);
void _ZdlPv(void *p);
int Rand_UpTo(int max);
BOOL Rand_Chance(u32 percent);
int Sound_PlaySeq(int se, int a1);
void Map_ChooseStepDir(void *map, s32 x, s32 y, s32 tx, s32 ty, u8 *dir, int a, int b, int c);
void Map_ChooseStepDirOtherAxis(void *map, s32 x, s32 y, s32 tx, s32 ty, u8 *dir, int a, int b, int c);
void FarmAnimal_ListAttack(void *a, void *scene, int id);
BOOL FarmAnimal_ListHasAttackTarget(void *a);
void FarmAnimal_ListUpsetOnFarm(void *a, int b);
s16 FarmAnimal_ListFindAttackTarget(void *a, int b);
int MapSprite_GetBaseY(void *p);
int SpriteWork_CountRescued(void *p);
int StaticEntity_CountPresent(void *p);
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
void Entity_SetSpriteFlags(Entity *self, int flags);
void Entity_ClearSpriteFlags(Entity *self, int a);
void Entity_Animate(Entity *self, int a);
void Entity_Draw(Entity *self, MapObj *map, int a, int b);
void MovingEntity_Init(MovingEntity *self, int id);
void MovingEntity_DrawIcon(Entity *self, MapObj *map, int a, int b);
void MovingEntity_UpdateIcon(Entity *self);
u32 Map_GetAttr(void *map, int x, int y);
void Player_SetAnim(Entity *self, int dir, int a, int b);
void Player_SetAction(Entity *self, int a);
void Player_SetNextAction(Entity *self, int a);
void Player_HoldItem(void *a, void *b, s32 x, s32 y);
MapObj *FieldScene_GetMap(void *scene, int which);
MapObj *FieldScene_GetMapConst(void *scene, int which);
Entity *FieldScene_GetEntity(void *scene, int which);
void Prowler_LoadGfx(Prowler *self, void *scene, int which);
void Prowler_Nop(Prowler *self);
void *Prowler_GetShownMap(Prowler *self, void *scene);
BOOL Prowler_TryAppear(Prowler *self, void *scene);
void Prowler_ResolveCollision(Prowler *self, void *map, s32 *x, s32 *y);
void Prowler_Reset(Prowler *self);
void SpriteGfx_ReuseAnimal(int a, void *b, int c);
void ScriptMgr_RunScript(void *self, int index, int a0, int a1, int a2, int a3, int a4, int a5, int a6);

// 0x0211f640
void Player_LiftItemInFront(LiftItemOwner *self, int a, int b, int c) {
    int dx;
    int dy;
    switch (Entity_GetPosConst(&self->player)->dir) {
    case 0:
        dx = 0;
        dy = -0x10;
        break;
    case 1:
        dx = 0x10;
        dy = 0;
        break;
    case 2:
        dx = 0;
        dy = 0x10;
        break;
    case 3:
        dx = -0x10;
        dy = 0;
        break;
    }
    int dir = Entity_GetPosConst(&self->player)->dir;
    Player_SetAnim(&self->player, dir, 0x20, 0);
    Player_SetAction(&self->player, 0xc);
    Player_SetNextAction(&self->player, 1);
    self->unk7A0->unk10 = a;
    self->unk7A0->unk12 = b;
    self->unk7A0->unk13 = c;
    Player_HoldItem(self->unk65C, &self->unk7A0->unk10, self->player.x + (dx << 8), self->player.y + (dy << 8));
    StateMachine_Post(self->sm, 0xb);
}

// 0x0211f758
int HSprite_CountAllFound(u8 *self) {
    int n = 0;
    if (_Z12GetEventFlagj(0xad)) {
        n++;
    }
    if (_Z12GetEventFlagj(0xae)) {
        n++;
    }
    if (_Z12GetEventFlagj(0xaf)) {
        n++;
    }
    if (_Z12GetEventFlagj(0xb0)) {
        n++;
    }
    if (_Z12GetEventFlagj(0xb1)) {
        n++;
    }
    if (_Z12GetEventFlagj(0xb2)) {
        n++;
    }
    if (_Z12GetEventFlagj(0xb3)) {
        n++;
    }
    if (_Z12GetEventFlagj(0xb4)) {
        n++;
    }
    if (_Z12GetEventFlagj(0xb5)) {
        n++;
    }
    n += SpriteWork_CountRescued(self + 0x3314);
    return n + StaticEntity_CountPresent(self + 0x3474);
}

// 0x0211f818
Prowler *Prowler_Init(Prowler *self) {
    MovingEntity_Init(self, 0xaf);
    *(void **)self = vtbl_Prowler;
    self->save = (Unk61E8 *)g_GameData->unk61E8;
    Entity_SetPixelPos(self, self->GetPixelX(), self->GetPixelY());
    Entity_SetMap(self, 1);
    self->unk1D = 2;
    Entity_SetObjPriority(self, 3);
    Entity_SetAnimSetDir(self, 0, 2);
    Entity_GetPos(self);
    Entity_SetPosFlags(self, s_SpriteWork_WorkerRescue_0 & 0xff);
    Entity_ClearSpriteFlags(self, 1);
    return self;
}

// 0x0211f8fc
Prowler *Prowler_Dtor(Prowler *self) {  // D1
    Entity_DtorBase(self);
    return self;
}

// 0x0211f910
Prowler *Prowler_DeletingDtor(Prowler *self) {  // D0
    Entity_DtorBase(self);
    _ZdlPv(self);
    return self;
}

// 0x0211f92c
void Prowler_ResetOnReload(Prowler *self) {
    self->unk78 = 0;
    self->stepCounter = 0;
    self->timer = 0x3c;
    self->target = -1;
    self->unk7E = 0;
    self->onSubMap = 0;
    self->onMainMap = 0;
}

// 0x0211f958
void Prowler_ResetTimers(Prowler *self) {
    self->unk78 = 0;
    self->stepCounter = 0;
    self->timer = 0x3c;
    self->target = -1;
    self->unk7E = 0;
}

// 0x0211f97c
void Prowler_LoadGfx(Prowler *self, void *scene, int which) {
    if (!self->save->active) {
        return;
    }
    BOOL show = FALSE;
    if (which != 0) {
        self->onMainMap = 0;
        if (self->GetMap() == SceneMapId(scene, which)) {
            self->onMainMap = 1;
            if (!self->onSubMap) {
                show = TRUE;
            } else {
                SpriteGfx_ReuseAnimal(0x21, &self->cellAnim, which);
            }
        }
    } else {
        self->onSubMap = 0;
        if (self->GetMap() == SceneMapId(scene, which)) {
            self->onSubMap = 1;
            if (!self->onMainMap) {
                show = TRUE;
            } else {
                SpriteGfx_ReuseAnimal(0x21, &self->cellAnim, which);
            }
        }
    }
    if (show) {
        Entity_LoadAnimalGfx(self, 0x21, which);
        Entity_SetAnimSetDir(self, self->animSet, Entity_GetPosConst(self)->dir);
    }
}

// 0x0211faa8
void Prowler_NewDay(Prowler *self, int a) {
    self->onMainMap = self->onSubMap = 0;
    if (self->save->appeared == 0) {
        if (!Weather_GetToday()) {
            FarmAnimal_ListUpsetOnFarm(self->farmAnimals, a);
        }
    } else if (self->save->state != 4) {
        FarmAnimal_ListUpsetOnFarm(self->farmAnimals, a);
    }
    Prowler_Reset(self);
}

// 0x0211fb0c
void Prowler_Nop(Prowler *self) {
}

// 0x0211fb10
void Prowler_Update(Prowler *self, void *scene) {
    void *map;
    int anim;
    int anim3;
    Unk61E8 *save;
    int px;
    int py;
    if (!self->save->active) {
        return;
    }
    map = Prowler_GetShownMap(self, scene);
    if (map == NULL) {
        Prowler_Nop(self);
        return;
    }
    s32 x = self->x;
    s32 y = self->y;
    px = FieldScene_GetEntity(scene, 0)->x;
    py = FieldScene_GetEntity(scene, 0)->y;
    u8 dir = Entity_GetPosConst(self)->dir;
    save = self->save;
    switch (save->state) {
    case 0:
        y -= 0x100;
        if ((y >> 8) <= 0x230) {
            self->save->state = 1;
        }
        break;
    case 1:
        if (self->timer == 0) {
            u8 r = Rand_UpTo(99);
            if (r < 30) {
                anim = 0;
            } else if (r < 80) {
                anim = 1;
            } else if (r < 100) {
                anim = 2;
            }
            Entity_SetAnimSet(self, anim);
            self->timer = anim == 2 ? Rand_UpTo(60) : 20;
            self->stepCounter = 0;
            self->target = FarmAnimal_ListFindAttackTarget(self->farmAnimals, self->target);
            if (self->target != -1) {
                Map_ChooseStepDir(map, x, y, g_GameData->entityPos[self->target].x << 8,
                              g_GameData->entityPos[self->target].y << 8, &dir, 0xb, 0x60, 0xff);
                Entity_SetDir(self, dir);
            } else {
                self->save->state = 3;
            }
        }
        if (self->stepCounter < 0x10) {
            if ((u32)(self->animSet - 1) <= 1) {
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
            Prowler_ResolveCollision(self, map, &x, &y);
            if (self->target != -1) {
                /* volatile: tx's load is created at this statement, before ty's (regalloc.md [OX]) */
                int tx = *(volatile s16 *)&g_GameData->entityPos[self->target].x;
                int ty = g_GameData->entityPos[self->target].y;
                if (x - 0x1000 <= tx << 8 && x + 0x1000 >= tx << 8 && y - 0x1000 <= ty << 8 &&
                    y + 0x1000 >= ty << 8) {
                    FarmAnimal_ListAttack(self->farmAnimals, scene, self->target);
                    self->stepCounter = 0x10;
                    self->timer = 0x3c;
                    self->save->hp -= 4;
                    if (self->save->hp <= 0) {
                        self->save->state = 3;
                        self->save->hp = 0;
                        self->unk7E = 0;
                    }
                    Entity_SetAnimSet(self, 3);
                    Sound_PlaySeq(0xbb, 2);
                }
            }
            self->stepCounter++;
        } else {
            self->timer--;
        }
        break;
    case 2:
        if (self->timer == 0) {
            Entity_SetAnimSet(self, 2);
            self->timer = 5;
            self->stepCounter = 0;
            Map_ChooseStepDirOtherAxis(map, x, y, px, py, &dir, 0xb, 0x60, 0xff);
            Entity_SetDir(self, dir);
        }
        if (self->stepCounter < 8) {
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
            Prowler_ResolveCollision(self, map, &x, &y);
            self->stepCounter++;
        } else {
            self->timer--;
        }
        if (self->unk7E != 0) {
            self->unk7E--;
        } else {
            self->save->state = 1;
        }
        break;
    case 3:
        if ((x >> 8) >= 0x247 && (x >> 8) <= 0x288 && (y >> 8) >= 0x230) {
            save->state = 4;
            Entity_SetAnimSetDir(self, 2, 2);
            self->timer = 0;
            self->stepCounter = 0;
        } else {
            if (self->timer == 0) {
                u8 r = Rand_UpTo(99);
                if (r < 30) {
                    anim3 = 0;
                } else if (r < 80) {
                    anim3 = 1;
                } else if (r < 100) {
                    anim3 = 2;
                }
                Entity_SetAnimSet(self, anim3);
                self->timer = anim3 == 2 ? Rand_UpTo(60) : 20;
                self->stepCounter = 0;
                Map_ChooseStepDir(map, x, y, 0x26800, 0x24400, &dir, 0xb, 0x60, 0xff);
                Entity_SetDir(self, dir);
            }
            if (self->stepCounter < 0x10) {
                if ((u32)(self->animSet - 1) <= 1) {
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
                Prowler_ResolveCollision(self, map, &x, &y);
                self->stepCounter++;
            } else {
                self->timer--;
            }
        }
        break;
    case 4:
        y += 0x100;
        if ((y >> 8) >= 0x276) {
            Entity_SetPixelPos(self, 0x268, 0x276);
            self->save->active = 0;
        }
        break;
    }
    Entity_SetFinePos(self, x, y);
}

// 0x02120184
void Prowler_Animate(Prowler *self, void *scene) {
    if (self->unk78) {
        return;
    }
    if (!self->save->active && !Prowler_TryAppear(self, scene)) {
        return;
    }
    BOOL night = GameClockObj()->GetTime() / 1500 % 24 > 22;
    if (!night) {
        night = GameClockObj()->GetTime() / 1500 % 24 < 6;
    }
    if (night && self->save->state == 1) {
        self->save->hp = 0;
        self->unk7E = 0;
        self->save->state = 3;
    }
    Entity_Animate(self, 0);
    MovingEntity_UpdateIcon(self);
    int map = self->GetMap();
    if (map == SceneMapId(scene, 1)) {
        UiPos_SetShown(&self->x, 1);
        return;
    }
    if (map == SceneMapId(scene, 0)) {
        UiPos_SetShown(&self->x, 1);
        return;
    }
    UiPos_SetShown(&self->x, 0);
}

// 0x02120340
void Prowler_Draw(Prowler *self, MapObj *map) {
    if (self->unk78) {
        return;
    }
    if (!self->save->active) {
        return;
    }
    Entity_Draw(self, map, MapSprite_GetBaseY(&self->x), 3);
    MovingEntity_DrawIcon(self, map, MapSprite_GetBaseY(self->unk40), 3);
}

// 0x021203a4
void Prowler_HitByTool(Prowler *self) {
    if (!self->save->active) {
        return;
    }
    if (self->unk7E != 0) {
        return;
    }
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
    int dir = g_GameData->entityPos[0].dir;
    int px = g_GameData->entityPos[0].x;
    int py = g_GameData->entityPos[0].y;
    int x = self->GetPixelX();
    int y = self->GetPixelY();
    switch (dir) {
    case 0:
        if (px - 8 > x || px + 8 < x || py - 0x18 > y || py < y) {
            return;
        }
        break;
    case 1:
        if (px > x || px + 0x18 < x || py + 8 < y || py - 8 > y) {
            return;
        }
        break;
    case 2:
        if (px - 8 > x || px + 8 < x || py > y || py + 0x18 < y) {
            return;
        }
        break;
    case 3:
        if (px - 0x18 > x || px < x || py + 8 < y || py - 8 > y) {
            return;
        }
        break;
    }
    self->save->hp -= 0x14;
    if (self->save->hp <= 0) {
        self->save->state = 3;
        self->save->hp = 0;
        self->unk7E = 0;
        return;
    }
    self->timer = 0x3c;
    self->stepCounter = 0x10;
    self->unk7E = 300;
    self->save->state = 2;
    Entity_SetAnimSet(self, 4);
    self->vfunc14(0, 0x3c);
}

// 0x021205b8
void Prowler_HitByPet35(Prowler *self) {
    if (!self->save->active) {
        return;
    }
    if (self->unk7E != 0) {
        return;
    }
    int dir = g_GameData->entityPos[0x35].dir;
    int px = g_GameData->entityPos[0x35].x;
    int py = g_GameData->entityPos[0x35].y;
    int x = self->GetPixelX();
    int y = self->GetPixelY();
    switch (dir) {
    case 0:
        if (px - 8 > x || px + 8 < x || py - 0x18 > y || py < y) {
            return;
        }
        break;
    case 1:
        if (px > x || px + 0x18 < x || py + 8 < y || py - 8 > y) {
            return;
        }
        break;
    case 2:
        if (px - 8 > x || px + 8 < x || py > y || py + 0x18 < y) {
            return;
        }
        break;
    case 3:
        if (px - 0x18 > x || px < x || py + 8 < y || py - 8 > y) {
            return;
        }
        break;
    }
    self->save->hp -= 5;
    if (self->save->hp <= 0) {
        self->save->state = 3;
        self->save->hp = 0;
        self->unk7E = 0;
        return;
    }
    self->timer = 0x3c;
    self->stepCounter = 0x10;
    self->unk7E = 300;
    self->save->state = 2;
    Entity_SetAnimSet(self, 4);
    self->vfunc14(0, 0x3c);
}

// 0x0212078c
void Prowler_Suspend(Prowler *self) {
    self->unk78 = 1;
    self->vfunc18();
}

// 0x021207a8
void Prowler_Resume(Prowler *self, void *scene) {
    self->unk78 = 0;
    self->onSubMap = 0;
    self->onMainMap = 0;
    Prowler_LoadGfx(self, scene, 1);
}

// 0x021207c8
void Prowler_ResetShown(Prowler *self) {
    self->onSubMap = 0;
}

// 0x021207d4
void *Prowler_GetShownMap(Prowler *self, void *scene) {
    int map = self->GetMap();
    if (map == SceneMapId(scene, 1)) {
        return FieldScene_GetMap(scene, 1);
    }
    if (map == SceneMapId(scene, 0)) {
        return FieldScene_GetMap(scene, 0);
    }
    return 0;
}

// 0x02120854
BOOL Prowler_TryAppear(Prowler *self, void *scene) {
    if (self->save->appeared == 1) {
        return FALSE;
    }
    if (GameClockObj()->GetTime() / 1500 % 24 != 20) {
        return FALSE;
    }
    if (GameClockObj()->GetTime() / 25 % 60 != 0) {
        return FALSE;
    }
    self->save->appeared = 1;
    if (Weather_GetToday()) {
        return FALSE;
    }
    if (!FarmAnimal_ListHasAttackTarget(self->farmAnimals)) {
        return FALSE;
    }
    if (Rand_Chance(0x4b)) {
        return FALSE;
    }
    if (self->GetMap() == SceneMapId(scene, 1)) {
        Entity_LoadAnimalGfx(self, 0x21, 1);
        self->onMainMap = 1;
    } else if (self->GetMap() == SceneMapId(scene, 0)) {
        Entity_LoadAnimalGfx(self, 0x21, 0);
        self->onSubMap = 1;
    }
    self->save->state = 0;
    self->save->active = 1;
    Entity_SetSpriteFlags(self, 1);
    Entity_GetPos(self);
    Entity_SetPosFlags(self, s_SpriteWork_WorkerRescue_0 & 0xff);
    Entity_SetAnimSetDir(self, 2, 0);
    if (_Z12GetEventFlagj(0xb0)) {
        ScriptMgr_RunScript((u8 *)scene + 8, 0xc8, 0, 0, 0, 0, 0, 0, 0);
    }
    return TRUE;
}

// 0x02120ab4
void Prowler_ResolveCollision(Prowler *self, void *map, s32 *px, s32 *py) {
    if (*px == self->x && *py == self->y) {
        return;
    }
    int x = *px >> 8;
    int y = *py >> 8;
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
    int tx = x >> 3;
    int ty = y >> 3;
    int t;
    switch (Entity_GetPosConst(self)->dir) {
    case 0:
    case 2:
        t = (x - 7) >> 3;
        if (IsBlocked(map, t, ty)) {
            *px += 0x100;
            if (*px > (((t + 1) * 8 + 7) << 8)) {
                *px = ((t + 1) * 8 + 7) << 8;
            }
        }
        t = (x + 7) >> 3;
        if (IsBlocked(map, t, ty)) {
            *px -= 0x100;
            if (*px < ((t * 8 - 8) << 8)) {
                *px = (t * 8 - 8) << 8;
            }
        }
        break;
    case 1:
    case 3:
        t = (y - 8) >> 3;
        if (IsBlocked(map, tx, t)) {
            *py += 0x100;
            if (*py > (((t + 1) * 8 + 8) << 8)) {
                *py = ((t + 1) * 8 + 8) << 8;
            }
        }
        t = (y + 6) >> 3;
        if (IsBlocked(map, tx, t)) {
            *py -= 0x100;
            if (*py < ((t * 8 - 7) << 8)) {
                *py = (t * 8 - 7) << 8;
            }
        }
        break;
    }
    if (Map_GetAttr(map, tx, ty) & 0xb) {
        switch (Entity_GetPosConst(self)->dir) {
        case 0:
            *py = ((ty + 1) * 8 + 8) << 8;
            return;
        case 1:
            *px = (tx * 8 - 8) << 8;
            return;
        case 2:
            *py = (ty * 8 - 7) << 8;
            return;
        case 3:
            *px = ((tx + 1) * 8 + 7) << 8;
            return;
        }
    }
}

// 0x02120d18
void Prowler_Reset(Prowler *self) {
    Entity_SetPixelPos(self, 0x268, 0x276);
    self->save->appeared = 0;
    self->save->active = 0;
    self->save->hp = 0x7f;
    self->save->state = 0;
    self->unk78 = 0;
    self->stepCounter = 0;
    self->timer = 0x3c;
    self->target = -1;
    self->unk7E = 0;
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void Prowler_Dtor(void);
void Prowler_DeletingDtor(void);
void Prowler_Update(void);
void Prowler_Animate(void);
void Prowler_Draw(void);
void MovingEntity_ShowIcon(void);
void MovingEntity_HideIcon(void);
void _ZN2vt15PureVirtualBaseD1Ev(void);
void _ZN2vt15PureVirtualBaseD0Ev(void);
#pragma explicit_zero_data on
u32 data_0218c658[] = {
    0xffff0000, 0x00000000, 0x00000004, 0x00000002, 0x00000000, 0x00000000,
};
void *vtbl_Prowler[] = {
    (void *)Prowler_Dtor, (void *)Prowler_DeletingDtor, (void *)Prowler_Update,
    (void *)Prowler_Animate, (void *)Prowler_Draw, (void *)MovingEntity_ShowIcon,
    (void *)MovingEntity_HideIcon, NULL, NULL,
    (void *)_ZN2vt15PureVirtualBaseD1Ev, (void *)_ZN2vt15PureVirtualBaseD0Ev, NULL,
    NULL,
};
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
