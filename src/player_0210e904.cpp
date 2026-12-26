#include "game/Player.h"
#include "game/FieldEntity.h"
#include "game/GameClock.h"
#include "game/MapWarp.h"
#include "game/npc.h"

/* 2x2 fx32 matrix (MtxFx22) and OAM entry with its affine parameter (NitroSDK). */
struct MtxFx22 {
    fx32 _00, _01, _10, _11;
};

struct OamAttr {
    u16 attr0;
    u16 attr1;
    u16 attr2;
    s16 affineParam;
};

/* G2_SetOBJAffine: the 4 parameters of an affine group are spread over 4 OAM entries. */
static inline void SetObjAffine(OamAttr *oam, const MtxFx22 *m) {
    oam[0].affineParam = (s16)(m->_00 >> 4);
    oam[1].affineParam = (s16)(m->_01 >> 4);
    oam[2].affineParam = (s16)(m->_10 >> 4);
    oam[3].affineParam = (s16)(m->_11 >> 4);
}

/* Sprite of the 16-entry effect list at Player+0x370. */
struct EffectSprite : public MapSprite {
    void SetY(s32 y) {
        this->y = y;
        objPriority = 3;
    }
};

/* State of the creatures 0xB3..0xC2 (GameData+0x61A8). */
inline Unk61A8Rec *Rec61A8(int id) { return &((Unk61A8Rec *)g_GameData->mineCreatureRecs)[id - 0xb3]; }

/* Event script `i` of the player's scene without arguments. */
#define RUN(i) ScriptMgr_RunScript(&self->scene->runner, (i), 0, 0, 0, 0, 0, 0, 0)

/* Farm-building records GameData+0x6170 (map.h FarmBuildingRec, maps 0x41..0x47). */
static inline FarmBuildingRec *FarmBuildings() { return (FarmBuildingRec *)g_GameData->farmBuildings; }

/* Building record of map `id` (0x41..0x47); a volatile argument gives the ROM's index/GameData registers. */
static inline FarmBuildingRec *BRecV(int id) { return &((FarmBuildingRec *)g_GameData->farmBuildings)[id - 0x41]; }

void SetEventFlag(u32 id, bool value);

#define FX_F32_TO_FX32(x) ((fx32)(((x) > 0) ? ((x) * 4096.0f + .5f) : ((x) * 4096.0f - .5f)))

extern "C" {

extern void *const s_HeadSignCells[];
extern char vtbl_ClockVar[];
extern GameData *g_GameData;
extern char g_MainOamBuffer[];
extern char g_SpriteMgr[];
u32 _Z17Item_GetSellPricei(int item);
void Money_PayPendingIncome(void);
BOOL GameFlag_Test(int flag);
void GameFlag_Set(int flag);
void GameFlag_Clear(int flag);
u8 GameCounter_Get(int id);
void GameCounter_Add(int id, int amount);
void Sound_PlaySeq(int se, int a1);
void Sound_StopSeq(int a0, int a1);
void FarmAnimal_ListSkipNight(void *a0, PlayerScene *scene);
BOOL MineCreatureList_FindTouching(void *obj, int *outId);
void Fatigue_AddByKind(int a0);
void Fatigue_Add(s16 a0);
void Fishing_Init(Fishing *obj, Map *map);
EntityPos *Entity_GetPos(Entity *self);
void Entity_SetFineX(Entity *self, s32 x);
void Entity_SetFineY(Entity *self, s32 y);
void Entity_SetObjPriority(Entity *self, int value);
void Entity_SetSpriteFlags(Entity *self, int flags);
void Entity_SetHeight(Entity *self, int value);
u8 Map_GetAttr(void *map, u32 x, u32 y);
u8 Mine_GetId(void);
u16 Mine_GetFloor(void);
void Mine_ClearFloorFlags(void);
void Player_SetAnim(Player *self, int dir, int anim, int a3);
void Player_SetAction(Player *self, int state);
void Player_SetNextAction(Player *self, int value);
void Player_HoldItem(PlayerHeldItem *self, Item *item, s32 x, s32 y);
void Player_LoadItemPalette(Player *player, int id, int variant);
void Player_LoadItemGfx(Player *player, int id, int variant);
FieldMapSize *FieldScene_GetMap(PlayerScene *scene, int which);
Entity *FieldScene_GetEntity(PlayerScene *scene, int id);
void ClockHud_ShowPanel(int a0, int a1);
void Stamina_AddByKind(int a0);
void Stamina_Add(s16 a0);
void SpriteMgr_Add(void *mgr, int list, u16 prio, MapSprite *spr, u8 mode);
void MapSprite_SetItemIconOam(int id, int tile, int palette, MapSprite *spr);
void SpriteAnim_Play(MapSpriteAnim *anim, int value, int a2);
void SpriteAnim_TickOnce(MapSpriteAnim *anim);
void SpriteAnim_InitFromData(void *data, MapSpriteAnim *anim);
void CharaGfx_FreeStreamed(void);
void CharaGfx_Stream(int id);
void ScriptMgr_RunScript(ScriptRunner *self, int index, int a0, int a1, int a2, int a3, int a4, int a5, int a6);
BOOL ScriptRunner_IsRunning(ScriptRunner *self);
void MTX_Scale22_(MtxFx22 *dst, fx32 x, fx32 y);
void _fadd(void);
void _fgr(void);
void _fls(void);
void _feq(void);
void _ffix(void);
void _fmul(void);
void _fsub(void);


// 0x0210e904
void Player_CheckCreatureHit(Player *self) {
    int id;
    if (MineCreatureList_FindTouching(self->mineCreatures, &id) == 0 || self->action == 0xc) {
        return;
    }
    Sound_StopSeq(0, 5);
    if (self->data->stamina != 0) {
        Stamina_Add(-(Rec61A8(*(volatile int *)&id)->unk2 / 10));
        if (Rec61A8(*(volatile int *)&id)->unk2 % 10 > 0) {
            Stamina_Add(-1);
        }
    } else {
        Fatigue_Add(Rec61A8(*(volatile int *)&id)->unk2 / 10);
        if (Rec61A8(*(volatile int *)&id)->unk2 % 10 > 0) {
            Fatigue_Add(1);
        }
    }
    Unk61A8Rec *rec = (Unk61A8Rec *)g_GameData->mineCreatureRecs + (id - 0xb3);
    if (rec->unk2 > 2) {
        rec->unk2 -= 2;
    } else {
        rec->unk2 = 0;
    }
    if (self->data->maxFatigue == self->data->fatigue) {
        if (!GameFlag_Test(0x796)) {
            GameFlag_Set(0x796);
            Money_PayPendingIncome();
        }
        ScriptMgr_RunScript(&self->scene->runner, 0x270, 0, 0, 0, 0, 0, 0, 0);
        Player_SetAction(self, 0x1f);
        return;
    }
    self->unk325 = 0x3c;
    self->vfunc14(0, 0x3c);
    if (self->animSet == 0x20) {
        self->held.bob.unk0 = 0;
        self->held.bob.unk1 = 0;
    }
    if (self->animSet == 0xc) {
        Fishing_Init(&self->fishing, self->map);
    } else if (self->animSet == 7) {
        if (self->data->held.id != -1) {
            Player_LoadItemPalette(self, self->data->held.id, self->data->held.variant);
        }
    }
    int dx, dirX, dy, dirY;
    s32 px = self->x;
    s32 py = self->y;
    s32 ex = FieldScene_GetEntity(self->scene, id)->x;
    s32 ey = FieldScene_GetEntity(self->scene, id)->y;
    if (px > ex) {
        dx = px - ex;
        dirX = 3;
    } else {
        dx = ex - px;
        dirX = 1;
    }
    if (py > ey) {
        dy = py - ey;
        dirY = 0;
    } else {
        dy = 0;
        dirY = 2;
    }
    if (dx > dy) {
        Player_SetAnim(self, dirX, 0, 0);
    } else {
        Player_SetAnim(self, dirY, 0, 0);
    }
    self->unk656 = 0;
    self->unk657 = 0;
    self->zVelocity = 0x20;
    Player_SetAction(self, 0x1f);
}

/* Sleeping: advances the clock to 6:00 (one Stamina_AddByKind(2) per hour). */
// 0x0210ec14
void Player_Sleep(Player *self) {
    self->unk1D = 0;
    GameData8E40 *p = GameData_8E40();
    if (p->map == 8 && p->x >= 0x45800) {
        p->x = -1;
        GameData_8E40()->y = -1;
        GameData_8E40()->state = 2;
    }
    if (!GameFlag_Test(0x796)) {
        GameFlag_Set(0x796);
        Money_PayPendingIncome();
    }
    Stamina_AddByKind(1);
    Fatigue_AddByKind(10);
    FarmAnimal_ListSkipNight(self->unk1EC, self->scene);
    GameClockObj clock;
    s8 hour = clock->GetTime() / 1500 % 24;
    s8 n;
    if (hour < 6) {
        n = 6 - hour;
    } else {
        n = 24 - (hour - 6);
    }
    for (s8 i = 0; i < n; i++) {
        Stamina_AddByKind(2);
        Fatigue_AddByKind(0xb);
    }
}

/* Starts putting the held item down (basket 0x188: shows Player108 at the player; other sellable items: anim 0x2B). FALSE if it cannot. */
// 0x0210ed60
BOOL Player_StartPutDown(Player *self) {
    self->unk638 = 0;
    self->unk639 = 0;
    self->troughSlot = -1;
    self->unk63C = -1;
    self->unk63B = 0;
    self->unk63D = 0;
    if (self->data->held.id != 0x188 && _Z17Item_GetSellPricei(self->data->held.id) == 0) {
        return FALSE;
    }
    if (self->data->held.id == 0x188) {
        SpriteAnim_Play(&self->unk108.sprite.anim, Entity_GetPos(self)->dir, 0);
        self->unk108.sprite.x = self->held.icon.x;
        self->unk108.sprite.y = self->held.icon.y;
        if (Entity_GetPos(self)->dir != 0) {
            self->unk108.sprite.objPriority = 1;
            self->unk108.spriteLayer = 2;
        } else {
            self->unk108.sprite.objPriority = 2;
            self->unk108.spriteLayer = 3;
            self->unk108.sprite.y -= 0x800;
        }
        self->unk108.sprite.visFlags |= 1;
        self->held.icon.flags &= ~1;
        Player_SetAnim(self, Entity_GetPos(self)->dir, 5, 0);
        Player_SetAction(self, 0xf);
        Player_SetNextAction(self, 1);
    } else {
        if ((u16)(s16)(self->data->held.id - 0x190) <= 5) {
            return FALSE;
        }
        Player_SetAnim(self, Entity_GetPos(self)->dir, 0x2b, 0);
        Player_SetAction(self, 0xd);
        Player_SetNextAction(self, 0x22);
    }
    self->unk63B = 1;
    return TRUE;
}

/* Shows `item` as an icon at (x - 8, y - 22) px. */
// 0x0210eed4
void Player_ShowToolIcon(PlayerItemIcon *self, Item *item, s32 x, s32 y) {
    self->item = item;
    Player_LoadItemGfx(self->owner, self->item->id, self->item->variant);
    MapSprite_SetItemIconOam(self->item->id, 0x107, 5, self->icon.Sprite());
    self->icon.priority = 2;
    self->icon.x = x - 0x800;
    self->icon.y = y - 0x1600;
    self->icon.flags |= 1;
}

/* Initialises the held-item object (no item, hidden sprite). */
// 0x0210ef40
void Player_InitHeldItem(PlayerHeldItem *self) {
    self->item = NULL;
    self->icon.priority = 2;
    self->icon.x = 0;
    self->icon.y = 0;
    self->bob.Reset();
    SpriteAnim_InitFromData(s_HeadSignCells[4], &self->sprite.anim);
    self->sprite.objPriority = 3;
    self->sprite.x = 0;
    self->sprite.y = 0;
    self->sprite.height = 0;
    SpriteAnim_Play(&self->sprite.anim, 0, 0);
    self->sprite.visFlags &= ~1;
}

/* Holds `item` over the head at (x, y) (items 0xF7..0xFB drawn higher). */
// 0x0210efc4
void Player_HoldItem(PlayerHeldItem *self, Item *item, s32 x, s32 y) {
    self->item = item;
    Player_LoadItemGfx(self->owner, self->item->id, self->item->variant);
    MapSprite_SetItemIconOam(self->item->id, 0x107, 5, self->icon.Sprite());
    self->icon.priority = 2;
    self->icon.x = x;
    self->icon.y = y;
    if (self->item->id >= 0xf7 && self->item->id <= 0xfb) {
        self->icon.height = 0x1800;
    } else {
        self->icon.height = 0;
    }
    self->icon.flags |= 1;
    self->bob.Reset();
    Player_LoadItemPalette(self->owner, self->item->id, self->item->variant);
}

/* Re-shows the held item at (x, y) (item 0x189 4 px lower). */
// 0x0210f084
void Player_ShowHeldItemAt(PlayerHeldItem *self, s32 x, s32 y) {
    if (self->item == NULL) {
        return;
    }
    Player_LoadItemGfx(self->owner, self->item->id, self->item->variant);
    MapSprite_SetItemIconOam(self->item->id, 0x107, 5, self->icon.Sprite());
    self->icon.flags |= 1;
    self->icon.priority = 2;
    self->icon.x = x;
    if (self->item->id == 0x189) {
        self->icon.y = y + 0x400;
    } else {
        self->icon.y = y;
    }
    self->icon.height = 0x1400;
    self->bob.Reset();
    Player_LoadItemPalette(self->owner, self->item->id, self->item->variant);
}

/* Bobbing of the held item for the animations 0x24 / 0x22. */
// 0x0210f144
void Player_BobHeldItem(PlayerHeldItem *self, int kind) {
    if (kind == 0x24) {
        if (self->bob.timerA == 0) {
            if (self->bob.dirA > 0) {
                if (self->icon.height < 0x1400) {
                    self->icon.height += 0x400;
                }
            } else if (self->bob.dirA < 0) {
                self->icon.height -= 0x400;
            }
            self->bob.timerA++;
        } else if (self->bob.timerA < 0xb) {
            self->bob.timerA++;
        } else {
            self->bob.timerA = 0;
            self->bob.dirA *= -1;
        }
    } else if (kind == 0x22) {
        if (self->bob.timerB == 0) {
            if (self->bob.dirB > 0) {
                if (self->icon.height < 0x1400) {
                    self->icon.height += 0x400;
                }
            } else if (self->bob.dirB < 0) {
                self->icon.height -= 0x400;
            }
            self->bob.timerB++;
        } else if (self->bob.timerB < 8) {
            self->bob.timerB++;
        } else {
            self->bob.timerB = 0;
            self->bob.dirB *= -1;
        }
    }
}

/* Initialises the carried-entity object. */
// 0x0210f234
void Player_InitCarry(PlayerCarry *self, PlayerScene *scene) {
    self->scene = scene;
    self->unk0 = 0;
    self->bob.Reset();
}

/* Starts carrying entity `id`. */
// 0x0210f260
void Player_StartCarry(PlayerCarry *self, int id) {
    self->entity = FieldScene_GetEntity(self->scene, id);
    self->bob.Reset();
}

/* Puts the carried entity at (x, y), raised by 0x1400. */
// 0x0210f298
void Player_PlaceCarriedAt(PlayerCarry *self, s32 x, s32 y) {
    Entity_SetSpriteFlags(self->entity, 1);
    Entity_SetObjPriority(self->entity, 2);
    Entity_SetFineX(self->entity, x);
    Entity_SetFineY(self->entity, y);
    Entity_SetHeight(self->entity, 0x1400);
    self->bob.Reset();
}

/* Bobbing of the carried entity for the animations 0x24 / 0x22. */
// 0x0210f308
void Player_BobCarried(PlayerCarry *self, int kind) {
    int h = self->entity->unk18;
    if (kind == 0x24) {
        if (self->bob.timerA == 0) {
            if (self->bob.dirA > 0) {
                if (h < 0x1400) {
                    h += 0x400;
                }
            } else if (self->bob.dirA < 0) {
                h -= 0x400;
            }
            self->bob.timerA++;
        } else if (self->bob.timerA < 0xb) {
            self->bob.timerA++;
        } else {
            self->bob.timerA = 0;
            self->bob.dirA *= -1;
        }
    } else if (kind == 0x22) {
        if (self->bob.timerB == 0) {
            if (self->bob.dirB > 0) {
                if (h < 0x1400) {
                    h += 0x400;
                }
            } else if (self->bob.dirB < 0) {
                h -= 0x400;
            }
            self->bob.timerB++;
        } else if (self->bob.timerB < 8) {
            self->bob.timerB++;
        } else {
            self->bob.timerB = 0;
            self->bob.dirB *= -1;
        }
    }
    Entity_SetHeight(self->entity, h);
}

/* Initialises the item container (basket) from GameData::items0B3C / unkFBC. */
// 0x0210f3f8
void Player_InitBasket(Player108 *self) {
    SpriteAnim_InitFromData(s_HeadSignCells[9], &self->sprite.anim);
    IArray<Item> *dst = &self->items;
    const IArray<Item> *src = &g_GameData->items0B3C;
    const Item *end;
    Item *d = dst->Begin();
    end = src->End();
    for (const Item *s = src->Begin(); s < end; s++, d++) {
        *d = *s;
    }
    self->fbc = *(GameDataFBC *)g_GameData->unkFBC;
    self->sprite.x = ((GameDataFBC *)g_GameData->unkFBC)->x;
    self->sprite.y = ((GameDataFBC *)g_GameData->unkFBC)->y;
    self->sprite.objPriority = 2;
    SpriteAnim_Play(&self->sprite.anim, 5, 0);
    self->sprite.visFlags |= 1;
    self->spriteLayer = 3;
    self->unkBD = 0;
    self->scaleX = 1.0f;
    self->scaleY = 1.0f;
    self->unkBE = 0x3c;
}


/* The volatile read of the stack parameter `map` creates its load before the FBC map load (the
   plain compare creates the parameter load last; regalloc.md [N2] "Stack parameter read first"). */
// 0x0210f530
BOOL Player_IsBasketInReach(Player108 *self, s32 x, s32 y, int dir, int map) {
    int dx, dy;
    int m;
    dx = (x >> 8) - (self->sprite.x >> 8);
    dy = (y >> 8) - (self->sprite.y >> 8);
    int mp = *(volatile int *)&map;
    m = GameData_FBC()->map;
    if (mp != m) {
        return FALSE;
    }
    if (m > 0x39 && m < 0x41) {
        if (GameData_FBC()->mineId != Mine_GetId() || GameData_FBC()->mineFloor != Mine_GetFloor()) {
            return FALSE;
        }
    }
    if (self->unkBD != 0) {
        return FALSE;
    }
    if (dx <= 0x18 && dx >= -0x18 && dy <= 0x12 && dy >= -0x12) {
        if (dir == 4) {
            return TRUE;
        }
        if (dx <= 0 && dir == 1 && dy <= 0xc && dy >= -0xc) {
            return TRUE;
        }
        if (dx >= 0 && dir == 3 && dy <= 0xc && dy >= -0xc) {
            return TRUE;
        }
        if (dy <= 0 && dir == 2 && dx <= 0xc && dx >= -0xc) {
            return TRUE;
        }
        if (dy >= 0 && dir == 0 && dx <= 0xc && dx >= -0xc) {
            return TRUE;
        }
    }
    return FALSE;
}

/* Picks the basket up: `item` = {0x188, 1, 1} held over the head, container sprite hidden. */
// 0x0210f6ac
void Player_PickUpBasket(Player108 *self, Item *item, PlayerHeldItem *held) {
    item->id = 0x188;
    item->variant = 1;
    item->unk3 = 1;
    Player_HoldItem(held, item, self->sprite.x, self->sprite.y);
    self->sprite.visFlags &= ~1;
}

/* Puts the basket down at (x, y) on `map` (mine maps also store the mine and floor). */
// 0x0210f6e4
void Player_PutBasketAt(Player108 *self, s32 x, s32 y, int map) {
    GameData_FBC()->map = map;
    if (GameData_FBC()->map > 0x39 && GameData_FBC()->map < 0x41) {
        GameData_FBC()->mineId = Mine_GetId();
        GameData_FBC()->mineFloor = Mine_GetFloor();
    }
    self->sprite.x = x;
    self->sprite.y = y;
    GameData_FBC()->x = self->sprite.x;
    GameData_FBC()->y = self->sprite.y;
    self->sprite.visFlags |= 1;
}

/* Whether the basket lies one tile in direction `dir` from (x, y) on the current map. */
// 0x0210f774
BOOL Player_IsBasketInFront(Player108 *self, int dir, s32 x, s32 y) {
    int m = GameData_FBC()->map;
    if (m != g_GameData->entityPos[0].map) {
        return FALSE;
    }
    if (m > 0x39 && m < 0x41) {
        if (GameData_FBC()->mineId != Mine_GetId() || GameData_FBC()->mineFloor != Mine_GetFloor()) {
            return FALSE;
        }
    }
    if (self->unkBD != 0) {
        return FALSE;
    }
    switch (dir) {
    case 0:
        y -= 0x1000;
        break;
    case 1:
        x += 0x1000;
        break;
    case 2:
        y += 0x1000;
        break;
    case 3:
        x -= 0x1000;
        break;
    }
    if (self->sprite.x + 0x800 < x || self->sprite.x - 0x800 > x || self->sprite.y + 0x800 < y ||
        self->sprite.y - 0x800 > y) {
        return FALSE;
    }
    return TRUE;
}

/* Adds `item` to the basket. */
// 0x0210f888
void Player_BasketAddItem(Player108 *self, Item *item) {
    IArray<Item> *items = &g_GameData->items0B3C;
    items->At(GameData_FBC()->count).id = item->id;
    items->At(GameData_FBC()->count).variant = item->variant;
    items->At(GameData_FBC()->count).unk3 = item->unk3;
    GameData_FBC()->count++;
}

/* Whether the basket has room (< 30 items). */
// 0x0210f91c
BOOL Player_BasketHasRoom(void) {
    return GameData_FBC()->count < 30;
}

/* Starts the basket's scale animation (SE 0xA9). */
// 0x0210f93c
void Player_StartBasketBounce(Player108 *self) {
    self->unkBD = 1;
    self->unkBE = 0x3c;
    self->sprite.unkF = 0xc0;
    self->sprite.x -= 0x800;
    self->sprite.y -= 0x800;
    self->putDownY = self->sprite.y;
    Sound_PlaySeq(0xa9, 3);
}

/* Updates the basket on the current map: scale animation, TRUE when it ends with flag 0x797 set. */
// 0x0210f984
BOOL Player_UpdateBasket(Player108 *self) {
    int m = GameData_FBC()->map;
    if (m != g_GameData->entityPos[0].map) {
        self->sprite.visFlags &= ~1;
        return FALSE;
    }
    if (m > 0x39 && m < 0x41) {
        if (GameData_FBC()->mineId != Mine_GetId() || GameData_FBC()->mineFloor != Mine_GetFloor()) {
            self->sprite.visFlags &= ~1;
            return FALSE;
        }
    }
    SpriteAnim_TickOnce(&self->sprite.anim);
    if (self->unkBD == 0) {
        return FALSE;
    }
    if (self->unkBE > 0x38) {
        self->scaleX += 0.1f;
        self->scaleY -= 0.1f;
    } else if (self->unkBE > 0x32) {
        self->scaleX -= 0.07f;
        if (self->scaleX < 1.0f) {
            self->scaleX = 1.0f;
        }
        self->scaleY += 0.07f;
        if (self->scaleY > 1.0f) {
            self->scaleY = 1.0f;
        }
    } else if (self->unkBE > 0x2e) {
        self->scaleX -= 0.07f;
        self->scaleY += 0.07f;
        self->sprite.y -= 0x100;
    } else {
        self->scaleX += 0.05f;
        if (self->scaleX > 1.0f) {
            self->scaleX = 1.0f;
        }
        self->scaleY -= 0.05f;
        if (self->scaleY < 1.0f) {
            self->scaleY = 1.0f;
        }
        self->sprite.y += 0x100;
    }
    MtxFx22 mtx;
    fx32 sy = FX_F32_TO_FX32(self->scaleX);
    fx32 sx = FX_F32_TO_FX32(self->scaleY);
    MTX_Scale22_(&mtx, sx, sy);
    SetObjAffine((OamAttr *)g_MainOamBuffer, &mtx);
    self->unkBE--;
    if (self->scaleY == 1.0f && self->scaleX == 1.0f && self->unkBE < 0x28) {
        self->unkBE = 0;
    }
    if (self->unkBE == 0) {
        self->unkBD = 0;
        self->sprite.unkF = 0;
        self->sprite.x += 0x800;
        self->sprite.y = self->putDownY + 0x800;
        if (GameFlag_Test(0x797)) {
            return TRUE;
        }
    }
    return FALSE;
}

/* Empties the basket. */
// 0x0210fca4
void Player_EmptyBasket(Player108 *self) {
    self->sprite.objPriority = 2;
    self->sprite.visFlags &= ~1;
    SpriteAnim_Play(&self->sprite.anim, 5, 0);
    self->spriteLayer = 3;
    GameData_FBC()->count = 0;
}

/* Initialises the sprite of the GameData::unk8E40 object. */
// 0x0210fcf0
void Player340_InitSprite(Player340 *self) {
    SpriteAnim_InitFromData(s_HeadSignCells[8], &self->sprite.anim);
    SpriteAnim_Play(&self->sprite.anim, 0x1c, 0);
    self->sprite.x = GameData_8E40()->x;
    self->sprite.y = GameData_8E40()->y;
    self->sprite.height = 0;
    self->sprite.objPriority = 3;
    self->sprite.shadow = 1;
    self->map = g_GameData->entityPos[0].map;
}

/* Puts the GameData::unk8E40 object down at (x, y): lost in water tiles (SE 0xA8) or outside the map. */
// 0x0210fd6c
BOOL Player340_PutDown(Player340 *self, PlayerScene *scene, void *map, s32 x, s32 y) {
    GameData_8E40()->x = x;
    GameData_8E40()->y = y;
    self->sprite.x = GameData_8E40()->x;
    self->sprite.y = GameData_8E40()->y;
    self->sprite.visFlags |= 1;
    self->sprite.shadow = 1;
    GameData_8E40()->map = g_GameData->entityPos[0].map;
    self->map = GameData_8E40()->map;
    GameData8E40 *t = GameData_8E40();
    if (t->map > 0x39 && t->map < 0x41) {
        t->mineId = Mine_GetId();
        t = GameData_8E40();
        t->mineFloor = Mine_GetFloor();
    }
    switch (Map_GetAttr(map, x >> 11, y >> 11) & 0xf0) {
    case 0x60:
    case 0x70:
    case 0x80:
    case 0x90:
        Sound_PlaySeq(0xa8, 3);
        GameData_8E40()->x = -1;
        GameData_8E40()->y = -1;
        self->sprite.visFlags &= ~1;
        self->sprite.shadow = 0;
        GameData_8E40()->state = 3;
        return FALSE;
    }
    GameData8E40 *p = GameData_8E40();
    if (p->x > 0) {
        int w = FieldScene_GetMap(scene, 1)->width;
        p = GameData_8E40();
        if (p->x < w << 11) {
            int h = FieldScene_GetMap(scene, 1)->height;
            p = GameData_8E40();
            if (p->y < h << 11 && p->y > 0) {
                goto ok;
            }
        }
    }
    p->x = -1;
    GameData_8E40()->y = -1;
    GameData_8E40()->state = 0;
    return FALSE;
ok:
    return TRUE;
}

/* Draws the GameData::unk8E40 object when it is on the current map / mine floor. */
// 0x0210ff8c
void Player340_Draw(Player340 *self) {
    int m = GameData_8E40()->map;
    if (m != g_GameData->entityPos[0].map) {
        return;
    }
    if (m > 0x39 && m < 0x41) {
        if (GameData_8E40()->mineId != Mine_GetId()) {
            return;
        }
        if (GameData_8E40()->mineFloor != Mine_GetFloor()) {
            return;
        }
    }
    if (GameData_8E40()->unkC != 0) {
        return;
    }
    self->sprite.x = GameData_8E40()->x;
    self->sprite.y = GameData_8E40()->y;
    SpriteMgr_Add(g_SpriteMgr, 3, (u16)(self->sprite.y >> 8) + (u16)(self->sprite.height >> 8), &self->sprite, 0);
}

/* Whether the GameData::unk8E40 object is in reach from (x, y) facing `dir`. */
// 0x02110074
BOOL Player340_IsInReach(Player340 *self, s32 x, s32 y, int dir, int map) {
    int dx = (x >> 8) - (GameData_8E40()->x >> 8);
    int dy = (y >> 8) - (GameData_8E40()->y >> 8);
    if (map != -1 && map != GameData_8E40()->map) {
        return FALSE;
    }
    int m = GameData_8E40()->map;
    if (m != g_GameData->entityPos[0].map) {
        return FALSE;
    }
    if (m > 0x39 && m < 0x41) {
        if (GameData_8E40()->mineId != Mine_GetId() || GameData_8E40()->mineFloor != Mine_GetFloor()) {
            return FALSE;
        }
    }
    if (dx <= 0x18 && dx >= -0x18 && dy <= 0x12 && dy >= -0x12) {
        if (dir == 4) {
            return TRUE;
        }
        if (dx <= 0 && dir == 1) {
            return TRUE;
        }
        if (dx >= 0 && dir == 3) {
            return TRUE;
        }
        if (dy <= 0 && dir == 2) {
            return TRUE;
        }
        if (dy >= 0 && dir == 0) {
            return TRUE;
        }
    }
    return FALSE;
}

/* Initialises the 16 effect sprites. */
// 0x021101b0
void Player_InitEffects(MapSprite *self) {
    for (u8 i = 0; i < 16; i++) {
        MapSprite *s = &self[i];
        SpriteAnim_InitFromData(s_HeadSignCells[1], &s->anim);
        SpriteAnim_Play(&s->anim, 0, 0);
        self[i].x = -1;
        s->y = -1;
        s->height = 0;
        s->visFlags = 0;
    }
}

/* Shows the next free effect sprite (anim kind * 2 + dir) at (x, y). */
// 0x0211021c
void Player_SpawnEffect(MapSprite *self, int kind, s32 x, s32 y, s8 dir) {
    for (u8 i = 0; i < 16; i++) {
        MapSprite *s = &self[i];
        if (!(s->visFlags & 1)) {
            SpriteAnim_Play(&s->anim, dir + (u8)kind * 2, 0);
            s->x = x;
            ((EffectSprite *)&self[i])->SetY(y);
            self[i].visFlags |= 1;
            return;
        }
    }
}

/* Animates the effect sprites, hiding finished ones. */
// 0x0211029c
void Player_UpdateEffects(MapSprite *self) {
    for (int i = 0; i < 16; i++, self++) {
        if (self->visFlags & 1) {
            SpriteAnim_TickOnce(&self->anim);
            if (self->anim.timer == 0) {
                self->visFlags &= ~1;
            }
        }
    }
}

/* Draws the effect sprites. */
// 0x021102e4
void Player_DrawEffects(MapSprite *self) {
    for (int i = 0; i < 16; i++, self++) {
        SpriteMgr_Add(g_SpriteMgr, 3, (u16)(self->y >> 8), self, 0);
    }
}

/* Applies the accessory (status+0x14, ids 0x130..0x136): stamina / fatigue maxima, unk690..fatigueKind, scene+0x38FA; when the fatigue exceeds its maximum, script 0x270. */
// 0x0211033c
void Player_ApplyAccessory(Player *self) {
    self->unk690 = -1;
    self->unk692 = -1;
    self->unk694 = 0;
    self->unk696 = 0;
    self->scene->clockStepsPerFrame = 1;
    self->data->maxStamina = 100;
    self->data->maxFatigue = 100;
    switch (self->data->accessory.id) {
    case 0x134:
        switch (self->data->accessory.variant) {
        case 0:
            self->data->maxStamina = 70;
            break;
        case 1:
            self->data->maxStamina = 150;
            break;
        case 2:
            self->data->maxStamina = 200;
            break;
        case 3:
            self->data->maxStamina = 250;
            break;
        }
        break;
    case 0x135:
        switch (self->data->accessory.variant) {
        case 0:
            self->data->maxFatigue = 70;
            break;
        case 1:
            self->data->maxFatigue = 150;
            break;
        case 2:
            self->data->maxFatigue = 200;
            break;
        case 3:
            self->data->maxFatigue = 250;
            break;
        }
        break;
    case 0x130:
        switch (self->data->accessory.variant) {
        case 0:
            self->unk690 = 125;
            self->staminaKind = 5;
            break;
        case 1:
            self->unk690 = 125;
            self->staminaKind = 4;
            break;
        case 2:
            self->unk690 = 75;
            self->staminaKind = 4;
            break;
        case 3:
            self->unk690 = 25;
            self->staminaKind = 4;
            break;
        }
        break;
    case 0x131:
        switch (self->data->accessory.variant) {
        case 0:
            self->unk692 = 125;
            self->fatigueKind = 17;
            break;
        case 1:
            self->unk692 = 250;
            self->fatigueKind = 16;
            break;
        case 2:
            self->unk692 = 125;
            self->fatigueKind = 16;
            break;
        case 3:
            self->unk692 = 50;
            self->fatigueKind = 16;
            break;
        }
        break;
    case 0x132:
        switch (self->data->accessory.variant) {
        case 0:
            self->unk690 = 125;
            self->staminaKind = 5;
            self->unk692 = 250;
            self->fatigueKind = 17;
            break;
        case 1:
            self->unk690 = 125;
            self->staminaKind = 4;
            self->unk692 = 250;
            self->fatigueKind = 16;
            break;
        }
        break;
    case 0x136:
        switch (self->data->accessory.variant) {
        case 0:
            self->scene->clockStepsPerFrame = 2;
            break;
        case 1: {
            PlayerScene *scene = self->scene;
            scene->clockStepsPerFrame = 0;
            scene->unk38FC = 1;
            break;
        }
        }
        break;
    }
    if (self->data->stamina > self->data->maxStamina) {
        self->data->stamina = self->data->maxStamina;
    }
    if (self->data->fatigue > self->data->maxFatigue) {
        self->data->fatigue = self->data->maxFatigue;
        if (!GameFlag_Test(0x796)) {
            GameFlag_Set(0x796);
            Money_PayPendingIncome();
        }
        ScriptMgr_RunScript(&self->scene->runner, 0x270, 0, 0, 0, 0, 0, 0, 0);
    }
}

/* ClockHud_ShowPanel mode by accessory (0x126: 0, 0x12A: 1, else 4). */
// 0x0211065c
void Player_ShowAccessoryPanel(Player *self) {
    switch (self->data->accessory.id) {
    case 0x126:
        ClockHud_ShowPanel(0, 0);
        break;
    case 0x12a:
        ClockHud_ShowPanel(1, 0);
        break;
    case 0x12b:
        ClockHud_ShowPanel(4, 0);
        break;
    default:
        ClockHud_ShowPanel(4, 0);
        break;
    }
}

/* Resets (CharaGfx_FreeStreamed) and adds the CharaGfx_Stream ids of the tool in hand (status+0xC). */
// 0x021106d4
void Player_LoadToolAnims(Player *self) {
    s16 tool = self->data->item18.id;
    switch (tool) {
    case 0:
        CharaGfx_FreeStreamed();
        CharaGfx_Stream(3);
        CharaGfx_Stream(4);
        CharaGfx_Stream(0x37);
        break;
    case 1:
        CharaGfx_FreeStreamed();
        CharaGfx_Stream(0x38);
        CharaGfx_Stream(9);
        CharaGfx_Stream(0xa);
        CharaGfx_Stream(0xb);
        CharaGfx_Stream(0xc);
        break;
    case 2:
        CharaGfx_FreeStreamed();
        CharaGfx_Stream(0x39);
        CharaGfx_Stream(0xe);
        CharaGfx_Stream(0xf);
        break;
    case 3:
        CharaGfx_FreeStreamed();
        CharaGfx_Stream(0x3a);
        CharaGfx_Stream(0x10);
        break;
    case 4:
        CharaGfx_FreeStreamed();
        CharaGfx_Stream(0x3b);
        CharaGfx_Stream(0x26);
        CharaGfx_Stream(0x27);
        break;
    case 5:
        CharaGfx_FreeStreamed();
        CharaGfx_Stream(0x31);
        CharaGfx_Stream(0x3d);
        CharaGfx_Stream(0x32);
        CharaGfx_Stream(0x33);
        CharaGfx_Stream(0x34);
        break;
    case 6:
        CharaGfx_FreeStreamed();
        CharaGfx_Stream(0x2e);
        break;
    case 7:
        CharaGfx_FreeStreamed();
        CharaGfx_Stream(0x2f);
        break;
    case 8:
        CharaGfx_FreeStreamed();
        CharaGfx_Stream(0x3c);
        CharaGfx_Stream(0x2a);
        break;
    case 9:
        CharaGfx_FreeStreamed();
        CharaGfx_Stream(0x49);
        break;
    case 10:
        CharaGfx_FreeStreamed();
        CharaGfx_Stream(0x2c);
        break;
    case 11:
        CharaGfx_FreeStreamed();
        break;
    case 12:
        CharaGfx_FreeStreamed();
        CharaGfx_Stream(0x2d);
        break;
    default:
        if (tool >= 0xc7 && tool <= 0xe2) {
            CharaGfx_FreeStreamed();
            CharaGfx_Stream(0x30);
        }
        break;
    }
}

/* Arrival events: runs the event script for entering map `map` through `warp` (visit counters of maps 7 and 14). */
// 0x02110888
void Player_RunArrivalEvent(Player *self, int map, MapWarp *warp) {
    if (ScriptRunner_IsRunning(&self->scene->runner)) {
        return;
    }
    switch (map) {
    case 0:
        switch (warp->map) {
        case 10: RUN(0x18b); break;
        case 2: RUN(0x18c); break;
        case 16: RUN(0x190); break;
        }
        break;
    case 1:
        switch (warp->map) {
        case 2: RUN(0x150); break;
        case 0x37: RUN(0x152); break;
        case 0x36: RUN(0x153); break;
        case 0x35: RUN(0x154); break;
        case 0x30: RUN(0x155); break;
        case 0x34: RUN(0x156); break;
        case 0x41:
        case 0x42:
        case 0x43:
        case 0x44:
        case 0x45:
        case 0x46:
        case 0x47:
            if (BRecV(warp->map)->type == 1) {
                RUN(0x14f);
            }
            if (BRecV(*(volatile u8 *)&warp->map)->type == 2) {
                RUN(0x151);
            }
            break;
        }
        break;
    case 2:
        switch (warp->map) {
        case 0x16: RUN(0x164); break;
        case 8: RUN(0x165); break;
        case 1: RUN(0x166); break;
        case 9: RUN(0x167); break;
        case 3:
            if (warp->index == 4) {
                RUN(0x168);
            } else {
                RUN(0x169);
            }
            break;
        case 0x19: RUN(0x16a); break;
        case 0: RUN(0x16b); break;
        case 0x11: RUN(0x18d); break;
        case 0x13: RUN(0x18e); break;
        case 0x15: RUN(0x18f); break;
        }
        break;
    case 3:
        switch (warp->map) {
        case 0x23: RUN(0x15b); break;
        case 0x26: RUN(0x15c); break;
        case 2:
            if (warp->index == 0) {
                RUN(0x15d);
            } else {
                RUN(0x15e);
            }
            break;
        case 0x22: RUN(0x15f); break;
        case 0x24: RUN(0x160); break;
        case 4: RUN(0x161); break;
        }
        break;
    case 4:
        RUN(0x1a3);
        break;
    case 5:
        switch (warp->map) {
        case 0x38: RUN(0x186); break;
        case 4: RUN(0x187); break;
        }
        break;
    case 6:
        switch (warp->map) {
        case 0x2b: RUN(0x139); break;
        case 8:
            if (warp->index == 0) {
                RUN(0x13a);
            } else {
                RUN(0x13b);
            }
            break;
        case 0x2a: RUN(0x13c); break;
        }
        break;
    case 7:
        switch (warp->map) {
        case 8: RUN(0x13f); break;
        case 9: RUN(0x140); break;
        case 0x39:
            if (!GameFlag_Test(0x763)) {
                GameCounter_Add(0xe, 1);
                if (!GameFlag_Test(0x75e)) {
                    if (GameCounter_Get(0xe) >= 30) {
                        GameFlag_Set(0x75e);
                        NpcRef(0xe).AddAffection(2500);
                    }
                } else if (!GameFlag_Test(0x75f)) {
                    if (GameCounter_Get(0xe) >= 60) {
                        GameFlag_Set(0x75f);
                        NpcRef(0xe).AddAffection(2500);
                    }
                } else if (!GameFlag_Test(0x760)) {
                    if (GameCounter_Get(0xe) >= 90) {
                        GameFlag_Set(0x760);
                        NpcRef(0xe).AddAffection(2500);
                    }
                } else if (!GameFlag_Test(0x761)) {
                    if (GameCounter_Get(0xe) >= 120) {
                        GameFlag_Set(0x761);
                        NpcRef(0xe).AddAffection(2500);
                    }
                } else if (!GameFlag_Test(0x762)) {
                    if (GameCounter_Get(0xe) >= 150) {
                        GameFlag_Set(0x762);
                        NpcRef(0xe).AddAffection(2500);
                    }
                }
                GameFlag_Set(0x763);
            }
            Mine_ClearFloorFlags();
            RUN(0x141);
            break;
        case 0x2c: RUN(0x142); break;
        case 0x2f: RUN(0x143); break;
        }
        break;
    case 8:
        switch (warp->map) {
        case 6:
            if (warp->index == 2) {
                RUN(0x149);
            } else {
                RUN(0x148);
            }
            break;
        case 7: RUN(0x14a); break;
        case 0x27: RUN(0x14b); break;
        case 0x29: RUN(0x14c); break;
        case 2: RUN(0x14d); break;
        case 8: RUN(0x95); break;
        }
        break;
    case 9:
        switch (warp->map) {
        case 7: RUN(0x157); break;
        case 2: RUN(0x158); break;
        case 0x2d: RUN(0x159); break;
        }
        break;
    case 10:
        switch (warp->map) {
        case 0: RUN(0x133); break;
        case 0xe: RUN(0x12f); break;
        case 0xb: RUN(0x130); break;
        case 0xc: RUN(0x131); break;
        case 0xd: RUN(0x132); break;
        }
        break;
    case 11:
        RUN(0x134);
        break;
    case 12:
        RUN(0x135);
        break;
    case 13:
        RUN(0x136);
        break;
    case 14:
        switch (warp->map) {
        case 0xa: RUN(0x12d); break;
        case 0xf:
            if (!GameFlag_Test(0x769)) {
                GameCounter_Add(0xf, 1);
                if (!GameFlag_Test(0x764)) {
                    if (GameCounter_Get(0xf) >= 30) {
                        GameFlag_Set(0x764);
                        NpcRef(7).AddAffection(2500);
                    }
                } else if (!GameFlag_Test(0x765)) {
                    if (GameCounter_Get(0xf) >= 60) {
                        GameFlag_Set(0x765);
                        NpcRef(7).AddAffection(2500);
                    }
                } else if (!GameFlag_Test(0x766)) {
                    if (GameCounter_Get(0xf) >= 90) {
                        GameFlag_Set(0x766);
                        NpcRef(7).AddAffection(2500);
                    }
                } else if (!GameFlag_Test(0x767)) {
                    if (GameCounter_Get(0xf) >= 120) {
                        GameFlag_Set(0x767);
                        NpcRef(7).AddAffection(2500);
                    }
                } else if (!GameFlag_Test(0x768)) {
                    if (GameCounter_Get(0xf) >= 150) {
                        GameFlag_Set(0x768);
                        NpcRef(7).AddAffection(2500);
                    }
                }
                GameFlag_Set(0x769);
            }
            RUN(0x12e);
            break;
        }
        break;
    case 15:
        RUN(0x137);
        break;
    case 16:
        RUN(0x1a9);
        break;
    case 17:
        switch (warp->map) {
        case 0x12: RUN(0x16e); break;
        case 2: RUN(0x16f); break;
        }
        break;
    case 18:
        RUN(0x170);
        break;
    case 19:
        switch (warp->map) {
        case 0x14: RUN(0x171); break;
        case 2: RUN(0x172); break;
        }
        break;
    case 20:
        RUN(0x173);
        break;
    case 21:
        RUN(0x174);
        break;
    case 22:
        switch (warp->map) {
        case 0x17: RUN(0x123); break;
        case 2: RUN(0x124); break;
        }
        break;
    case 23:
        switch (warp->map) {
        case 0x16: RUN(0x125); break;
        case 0x18: RUN(0x126); break;
        }
        break;
    case 24:
        RUN(0x127);
        break;
    case 25:
        switch (warp->map) {
        case 2: RUN(0x181); break;
        case 0x1c: RUN(0x182); break;
        case 0x1a: RUN(0x183); break;
        case 0x1b: RUN(0x184); break;
        }
        break;
    case 26:
        RUN(0x180);
        break;
    case 27:
        RUN(0x185);
        break;
    case 28:
        switch (warp->map) {
        case 0x1d: RUN(0x175); break;
        case 0x1e: RUN(0x176); break;
        case 0x1f: RUN(0x177); break;
        case 0x19: RUN(0x178); break;
        }
        break;
    case 29:
        switch (warp->map) {
        case 0x1c: RUN(0x179); break;
        case 0x20: RUN(0x17a); break;
        case 0x21: RUN(0x17b); break;
        }
        break;
    case 30:
        RUN(0x17e);
        break;
    case 31:
        RUN(0x17f);
        break;
    case 32:
        RUN(0x17c);
        break;
    case 33:
        RUN(0x17d);
        break;
    case 35:
        RUN(0x122);
        break;
    case 36:
        if (warp->map == 3) {
            RUN(0x1a1);
        }
        break;
    case 37:
        RUN(0x1a2);
        break;
    case 38:
        RUN(0x162);
        break;
    case 39:
        switch (warp->map) {
        case 0x28: RUN(0x144); break;
        case 8: RUN(0x145); break;
        }
        break;
    case 40:
        RUN(0x146);
        break;
    case 41:
        RUN(0x147);
        break;
    case 42:
        RUN(0x163);
        break;
    case 43:
        RUN(0x138);
        break;
    case 44:
        RUN(0x1a7);
        break;
    case 45:
        switch (warp->map) {
        case 9: RUN(0x188); break;
        case 0x2e: RUN(0x189); break;
        }
        break;
    case 46:
        RUN(0x18a);
        break;
    case 47:
        RUN(0x1a8);
        break;
    case 48:
        switch (warp->map) {
        case 0x31: RUN(0x193); break;
        case 1: RUN(0x194); break;
        }
        break;
    case 49:
        switch (warp->map) {
        case 0x30: RUN(0x129); break;
        case 0x32: RUN(0x128); break;
        }
        break;
    case 50:
        switch (warp->map) {
        case 0x31: RUN(0x12a); break;
        case 0x33: RUN(0x12c); break;
        }
        break;
    case 51:
        RUN(0x12b);
        break;
    case 52:
        RUN(0x1a6);
        break;
    case 53:
        RUN(0x192);
        break;
    case 54:
        RUN(0x191);
        break;
    case 55:
        RUN(0x16d);
        break;
    case 56:
        RUN(0x13e);
        break;
    case 57:
        Mine_ClearFloorFlags();
        switch (warp->map) {
        case 7: RUN(0x19c); break;
        case 0x3a:
        case 0x3b:
        case 0x3c:
        case 0x3d:
        case 0x3e:
        case 0x3f:
        case 0x40: {
            GameFlag_Clear(0xf61);
            GameFlag_Clear(0xf62);
            GameFlag_Clear(0xf63);
            GameFlag_Clear(0xf64);
            int v;
            int id;
            id = 0x32c;
            for (v = 100; v < 600; v += 100) {
                SetEventFlag(id, false);
                id++;
            }
            id = 0x331;
            for (v = 1000; v < 5100; v += 1000) {
                SetEventFlag(id, false);
                id++;
            }
            id = 0x336;
            for (v = 10000; v < 70000; v += 10000) {
                SetEventFlag(id, false);
                id++;
            }
            if (Mine_GetId() == 0) {
                RUN(0x19d);
            } else if (Mine_GetId() == 1) {
                RUN(0x19e);
            } else if (Mine_GetId() == 2) {
                RUN(0x19f);
            } else if (Mine_GetId() == 3) {
                RUN(0x1a0);
            }
            break;
        }
        }
        break;
    case 58:
        if (warp->map == 0x39) {
            if (Mine_GetId() == 0) {
                RUN(0x198);
            } else if (Mine_GetId() == 1) {
                RUN(0x19a);
            } else if (Mine_GetId() == 2) {
                RUN(0x199);
            } else if (Mine_GetId() == 3) {
                RUN(0x19b);
            }
        }
        break;
    case 59:
        switch (Mine_GetId()) {
        case 0:
            break;
        case 1:
            if (Mine_GetFloor() == 0xff) {
                RUN(0x197);
            } else {
                RUN(0x444);
            }
            break;
        case 2:
            if (Mine_GetFloor() == 0xff) {
                RUN(0x195);
            } else {
                RUN(0x444);
            }
            break;
        case 3:
            if (Mine_GetFloor() == 0xffff) {
                RUN(0x196);
            } else if (Mine_GetFloor() % 100 == 0) {
                RUN(0x196);
            } else {
                RUN(0x444);
            }
            break;
        }
        break;
    case 64:
        if (warp->map == 0x3b) {
            RUN(0x444);
        }
        break;
    case 65:
    case 66:
    case 67:
    case 68:
    case 69:
    case 70:
    case 71: {
        /* two assignments keep `b` a variable: unfolded (gd + 0x6170) + i * 8, then [b, #1] */
        FarmBuildingRec *b = FarmBuildings();
        b += map - 0x41;
        if (b->type == 1) {
            RUN(0x121);
        } else if (b->type == 2) {
            RUN(0x16c);
        } else {
            RUN(0x444);
        }
        break;
    }
    }
}

/* Runs event script `script`. */
// 0x021131dc
void Player_RunScript(Player *self, int script) {
    ScriptMgr_RunScript(&self->scene->runner, script, 0, 0, 0, 0, 0, 0, 0);
}

}  // extern "C"
