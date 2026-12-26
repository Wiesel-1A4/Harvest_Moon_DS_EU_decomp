#include "game/GameData.h"
#include "game/GameClock.h"
#include "game/inventory.h"
#include "game/Fishing.h"

extern "C" {

extern const FishSizeRange s_FishSizes[];
extern const s8 s_FishBySeason_Spring[];
extern const s8 s_FishBySeason_Winter[];
extern const s8 s_FishBySeason_Summer[];
extern const s8 s_FishBySeason_Autumn[];
extern void *const s_HeadSignCells[];
extern FishRates *s_FishRatesByWater[];
extern u16 *s_FishBiteTimers[];
extern GameData *g_GameData;
extern u8 g_Fishing_UpdateCast_0;
extern char g_SpriteMgr[];
void _ZN18ScopedRucksackViewD1Ev(RucksackViewObj *self);
u32 ItemView54_Find(RucksackViewObj *view, const Item *item, u32 start);
void FishRecord_Add(int fish, int size, int kind);
RucksackViewObj *RucksackView_Construct(RucksackViewObj *self);
u32 RucksackView_Size(RucksackViewObj *self);
int Rand_UpTo(int n);
int Rand_Range(int lo, int hi);
BOOL Rand_Chance(int percent);
int FishSpot_RollResult(FishSpot *self);
u8 FishSpot_PickJunk(FishSpot *self);
u8 FishSpot_PickFish(FishSpot *self);
u16 FishSpot_RollSize(FishSpot *self);
void FishSpot_SetTimer(FishSpot *self);
u8 Map_GetAttr(Map *self, u32 x, u32 y);
void SpriteMgr_Add(void *mgr, int layer, int prio, void *sprite, int flag);
void ItemIcon_LoadPalette(int a, int b, int c, int d);
void SpriteAnim_Play(MapSpriteAnim *anim, int index, int a2);
void SpriteAnim_LoadFrame(MapSpriteAnim *anim);
void SpriteAnim_TickOnce(MapSpriteAnim *anim);
void SpriteAnim_InitFromData(void *data, MapSpriteAnim *anim);

// 0x020e9264
u8 Fishing_PickFish(Fishing *self) {
    u8 n = 0;
    const s8 *tbl;
    u8 list[8];
    u8 i;
    switch (GameClockObj()->GetSeason()) {
    case 0:
        tbl = s_FishBySeason_Spring;
        break;
    case 1:
        tbl = s_FishBySeason_Summer;
        break;
    case 2:
        tbl = s_FishBySeason_Autumn;
        break;
    case 3:
        tbl = s_FishBySeason_Winter;
        break;
    }
    const s8 *row = tbl + self->area;
    for (i = 0; i < 0x2d; i++) {
        s8 v = row[i * 9];
        if (v != 0) {
            if (self->kind > 0) {
                if (v > 0 && v <= (self->power + 1) * self->kind) {
                    list[n] = i;
                    n++;
                }
            } else if (self->kind < 0 && v < 0) {
                if (v >= (self->power + 1) * self->kind) {
                    list[n] = i;
                    n++;
                }
            }
        }
    }
    if (n == 0) {
        return 0x3b;
    }
    if (n - 1 <= 1) {
        return list[0];
    }
    return list[Rand_UpTo(n - 1)];
}

// 0x020e93b0
u16 Fishing_RollSize(Fishing *self) {
    if (self->fish == 0x3b) {
        return 0;
    }
    return Rand_Range(s_FishSizes[self->fish].min, s_FishSizes[self->fish].max);
}

// 0x020e93f0
int Fishing_GetCatchItem(Fishing *self) {
    u8 fish = self->fish;
    if (fish <= 0x2c) {
        u8 size = self->size;
        if (size <= 0x19) {
            return 0x13f;
        }
        if (size <= 0x32) {
            return 0x140;
        }
        return 0x141;
    }
    if (fish <= 0x30) {
        switch (fish) {
        case 0x2d:
            return 0x15;
        case 0x30:
            return 0x18a;
        case 0x2e:
            return 0x11;
        case 0x2f:
            return 0x13;
        }
    } else if (fish <= 0x33) {
        switch (fish) {
        case 0x31:
            return 0x3b;
        case 0x32:
            return 0x17;
        case 0x33:
            return 0x14;
        }
    } else switch (fish) {
    case 0x34:
        return 0x13c;
    case 0x35:
        return 0x139;
    case 0x36:
        return 0x13e;
    case 0x37:
        return 0x13d;
    case 0x38:
        return 0x13a;
    case 0x39:
        return 0x13b;
    }
    return -1;
}

// 0x020e9520
u8 Fishing_GetFish(Fishing *self) {
    if (self->fish == 0x3b) {
        return 0x3b;
    }
    return self->fish;
}

// 0x020e9530
int Fishing_GetSize(Fishing *self) {
    if (self->fish == 0x3b) {
        return -1;
    }
    return self->size;
}

// 0x020e9544
void FishingLine_Init(FishingLine *self) {
    ItemIcon_LoadPalette(1, 0, 5, 1);
    SpriteAnim_InitFromData(s_HeadSignCells[10], &self->bobber.anim);
    self->bobber.x = 0;
    self->bobber.y = 0;
    self->bobber.height = 0;
    self->bobber.visFlags &= ~1;
    SpriteAnim_Play(&self->bobber.anim, 2, self->bobberAnim);
    SpriteAnim_InitFromData(s_HeadSignCells[4], &self->splash.anim);
    self->splash.x = 0;
    self->splash.y = 0;
    self->splash.height = 0;
    SpriteAnim_Play(&self->splash.anim, 0, 0);
    self->splash.visFlags &= ~1;
}

// 0x020e95dc
void FishingLine_Animate(FishingLine *self) {
    SpriteAnim_TickOnce(&self->bobber.anim);
    if (self->bobber.anim.timer == 0) {
        self->bobber.anim.frame = 0;
        SpriteAnim_LoadFrame(&self->bobber.anim);
    }
    SpriteAnim_TickOnce(&self->splash.anim);
    if (self->splash.anim.timer == 0) {
        self->splash.visFlags &= ~1;
    }
}

// 0x020e9628
void FishingLine_Draw(FishingLine *self) {
    SpriteMgr_Add(g_SpriteMgr, 3, (u16)((u16)(self->bobber.y >> 8) + (u16)(self->bobber.height >> 8)), &self->bobber, 0);
    SpriteMgr_Add(g_SpriteMgr, 2, (u16)((u16)(self->splash.y >> 8) + (u16)(self->splash.height >> 8)), &self->splash, 0);
}

// 0x020e96b0
void FishingLine_Cast(FishingLine *self, int power, s32 x, s32 y) {
    SpriteAnim_InitFromData(s_HeadSignCells[10], &self->bobber.anim);
    SpriteAnim_Play(&self->bobber.anim, 2, self->bobberAnim);
    self->power = power;
    switch (g_GameData->entityPos[0].dir) {
    case 0:
        self->vx = 0;
        self->vy = -0x180;
        break;
    case 1:
        self->vx = 0x180;
        self->vy = 0;
        break;
    case 2:
        self->vx = 0;
        self->vy = 0x180;
        break;
    case 3:
        self->vx = -0x180;
        self->vy = 0;
        break;
    }
    self->vz = power * 0xa0 + ((power + 1) << 9);
    self->bobber.x = x;
    self->bobber.y = y;
    self->bobber.height = 0xc00;
    self->bobber.visFlags &= ~1;
    g_Fishing_UpdateCast_0 = 0;
}

// 0x020e97b0
BOOL FishingLine_Fly(FishingLine *self, Map *map) {
    if (map->mainScreen) {
        self->bobber.x += self->vx;
        self->bobber.y += self->vy;
        self->bobber.visFlags |= 1;
        if (Map_GetAttr(map, self->bobber.x >> 11, self->bobber.y >> 11) & 2) {
            int a = Map_GetAttr(map, self->bobber.x >> 11, self->bobber.y >> 11) & 0xf0;
            if (a != 0x60 && a != 0x70 && a != 0x80 && a != 0x90) {
                return TRUE;
            }
        }
    } else {
        self->bobber.visFlags &= ~1;
    }
    self->bobber.height += self->vz;
    self->vz -= (self->power + 1) * 0x28;
    if (self->bobber.height >= 0) {
        return FALSE;
    }
    self->bobber.height = 0;
    SpriteAnim_Play(&self->bobber.anim, 0, self->bobberAnim);
    self->bobber.visFlags |= 1;
    self->splash.x = self->bobber.x;
    self->splash.y = self->bobber.y;
    self->splash.visFlags |= 1;
    SpriteAnim_Play(&self->splash.anim, 0, 0);
    return TRUE;
}

// 0x020e98e0
void FishSpot_ResetTimer(FishSpot *self) {
    FishSpot_SetTimer(self);
}

// 0x020e98ec
void FishSpot_UpdateRodLevel(FishSpot *self) {
    RucksackViewObj view;
    RucksackView_Construct(&view);
    u8 i;
    int level = 1;
    Item item;
    item.id = 1;
    item.unk3 = 1;
    for (i = 0; i < 9; i++) {
        item.variant = i;
        if (ItemView54_Find(&view, &item, 0) != RucksackView_Size(&view) + 1) {
            level = i;
        }
    }
    self->level = level;
    if (self->level > 6) {
        self->level = 6;
    }
    _ZN18ScopedRucksackViewD1Ev(&view);
}

// 0x020e997c
void FishSpot_SetArea(FishSpot *self, u8 area) {
    self->area = area;
}

// 0x020e9984
BOOL FishSpot_Update(FishSpot *self, int chance, u16 *item) {
    if (--self->timer != 0) {
        return FALSE;
    }
    FishSpot_SetTimer(self);
    if (!Rand_Chance(chance)) {
        return FALSE;
    }
    switch (FishSpot_RollResult(self)) {
    case 2: {
        u8 fish = self->fish = FishSpot_PickJunk(self);
        if (fish == 0x3b) {
            return FALSE;
        }
        if (fish == 0x2d) {
            *item = 0x15;
        } else if (fish == 0x30) {
            *item = 0x18a;
        } else if (fish == 0x2e) {
            *item = 0x11;
        } else if (fish == 0x2f) {
            *item = 0x13;
        }
        FishRecord_Add(self->fish, 0, -1);
        break;
    }
    case 3: {
        u8 fish = self->fish = FishSpot_PickFish(self);
        if (fish == 0x3b) {
            return FALSE;
        }
        if (fish > 0x2c) {
            return FALSE;
        }
        u8 size = self->size = 0;
        if (size <= 0x19) {
            *item = 0x13f;
        } else if (size <= 0x32) {
            *item = 0x140;
        } else {
            *item = 0x141;
        }
        FishRecord_Add(self->fish, 0, -1);
        break;
    }
    default:
        return FALSE;
    }
    return TRUE;
}

// 0x020e9acc
BOOL FishSpot_Roll(FishSpot *self, int chance, u16 *item) {
    FishSpot_SetTimer(self);
    if (!Rand_Chance(chance)) {
        return FALSE;
    }
    switch (FishSpot_RollResult(self)) {
    case 2: {
        u8 fish = self->fish = FishSpot_PickJunk(self);
        if (fish == 0x3b) {
            return FALSE;
        }
        if (fish == 0x2d) {
            *item = 0x15;
        } else if (fish == 0x30) {
            *item = 0x18a;
        } else if (fish == 0x2e) {
            *item = 0x11;
        } else if (fish == 0x2f) {
            *item = 0x13;
        }
        FishRecord_Add(self->fish, 0, -1);
        break;
    }
    case 3: {
        u8 fish = self->fish = FishSpot_PickFish(self);
        if (fish == 0x3b) {
            return FALSE;
        }
        if (fish <= 0x2c) {
            u8 size = self->size = FishSpot_RollSize(self);
            if (size <= 0x19) {
                *item = 0x13f;
            } else if (size <= 0x32) {
                *item = 0x140;
            } else {
                *item = 0x141;
            }
            FishRecord_Add(self->fish, 0, -1);
        } else {
            return FALSE;
        }
        break;
    }
    default:
        return FALSE;
    }
    return TRUE;
}

static inline FishRates *FishSpot_Rates(FishSpot *self) {
    return s_FishRatesByWater[self->area % 10];
}

static inline FishRates *FishSpot_Rates2(int area) {
    return s_FishRatesByWater[area % 10];
}

static inline FishRates *FishSpot_Rates3(u8 area) {
    int i = area % 10;
    return s_FishRatesByWater[i];
}

// 0x020e9c0c
int FishSpot_RollResult(FishSpot *self) {
    u8 r = Rand_UpTo(99);
    int idx = self->area;
    idx %= 10;
    FishRates *rates = s_FishRatesByWater[idx];
    if (r <= rates->none) {
        return 0;
    }
    if (r <= rates->other + rates->none + rates->junk) {
        self->kind = (u8)Rand_UpTo(99) < 0x46 ? 1 : -1;
        return 2;
    }
    if (r <= rates->other + rates->none + rates->junk + rates->fish) {
        self->kind = (u8)Rand_UpTo(99) < 0x46 ? 1 : -1;
        return 3;
    }
    return 6;
}

// 0x020e9ce0
u8 FishSpot_PickJunk(FishSpot *self) {
    if (self->kind == 0) {
        return 0x30;
    }
    return Rand_Range(0x2d, 0x2f);
}

// 0x020e9d08
u8 FishSpot_PickFish(FishSpot *self) {
    u8 n = 0;
    const s8 *tbl;
    u8 list[8];
    u8 i;
    switch (GameClockObj()->GetSeason()) {
    case 0:
        tbl = s_FishBySeason_Spring;
        break;
    case 1:
        tbl = s_FishBySeason_Summer;
        break;
    case 2:
        tbl = s_FishBySeason_Autumn;
        break;
    case 3:
        tbl = s_FishBySeason_Winter;
        break;
    }
    const s8 *row = tbl + self->area;
    for (i = 0; i < 0x2d; i++) {
        s8 v = row[i * 9];
        if (v != 0) {
            if (self->kind > 0) {
                if (v > 0 && v <= (self->level + 1) * self->kind) {
                    list[n] = i;
                    n++;
                }
            } else if (self->kind < 0 && v < 0) {
                if (v >= (self->level + 1) * self->kind) {
                    list[n] = i;
                    n++;
                }
            }
        }
    }
    if (n == 0) {
        return 0x3b;
    }
    if (n - 1 <= 1) {
        return list[0];
    }
    return list[Rand_UpTo(n - 1)];
}

// 0x020e9e54
u16 FishSpot_RollSize(FishSpot *self) {
    if (self->fish == 0x3b) {
        return 0;
    }
    return Rand_Range(s_FishSizes[self->fish].min, s_FishSizes[self->fish].max);
}

static inline u32 FishHour() {
    return GameClockObj()->GetTime() / 1500 % 24;
}

// 0x020e9e94
void FishSpot_SetTimer(FishSpot *self) {
    if (FishHour() < 6) {
        self->timer = s_FishBiteTimers[self->area][3];
        return;
    }
    if (FishHour() < 9) {
        self->timer = s_FishBiteTimers[self->area][0];
        return;
    }
    if (FishHour() < 17) {
        return;
    }
    if (FishHour() < 20) {
        self->timer = s_FishBiteTimers[self->area][2];
    } else {
        self->timer = s_FishBiteTimers[self->area][3];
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
// by fish id 0..0x2C: { min, max } size
extern const FishSizeRange s_FishSizes[] = {
    {  20,  40 },
    {  20,  40 },
    {  10,  15 },
    {  10,  25 },
    {  20,  40 },
    {  15,  25 },
    {  15,  50 },
    {  15,  35 },
    {  50, 100 },
    {   7,  15 },
    {  70,  90 },
    {  40,  60 },
    {  20,  30 },
    {   7,  20 },
    {  10,  30 },
    {  50,  70 },
    {  50, 100 },
    {  30,  70 },
    {  30,  50 },
    {  20,  40 },
    {  80, 100 },
    {  20,  40 },
    { 100, 180 },
    {  80, 100 },
    {  30,  50 },
    {   5,  12 },
    {  15,  25 },
    {  50, 100 },
    {  15,  30 },
    {  50, 100 },
    {  10,  20 },
    {  60,  80 },
    {  40,  50 },
    {  30,  50 },
    {  80, 100 },
    {  15,  25 },
    {  25,  50 },
    {  20,  40 },
    { 150, 250 },
    { 150, 250 },
    {  20,  30 },
    {  20,  30 },
    {  20,  30 },
    {  40,  80 },
    {  10,  15 },
};
// by season, then fish id; columns = water area (game/Fishing.h says how a value decides a bite)
extern const FishAreaRow s_FishBySeason_Spring[] = {
    { {  0,  0,  0,  0,  0,  3,  0,  0,  0 } },
    { {  0,  0,  0,  0,  0,  3,  0,  0,  0 } },
    { {  1,  1,  0,  0,  0,  0,  0,  0,  0 } },
    { { -1, -1,  0,  0,  0,  0,  0,  0,  0 } },
    { {  0,  0,  0,  0,  0,  3,  3,  0,  0 } },
    { {  0,  0,  0,  0,  0,  0,  1,  0,  0 } },
    { {  4,  4,  0,  4,  0,  0,  0,  0,  0 } },
    { {  0,  0,  2,  2,  2,  0,  0,  0,  0 } },
    { {  0,  0, -5,  0, -5,  0,  0,  0,  0 } },
    { {  0,  0,  1,  0,  1,  0,  0,  0,  0 } },
    { {  0,  0,  0,  0,  0,  0, -5,  0,  0 } },
    { {  0,  0,  0,  0,  0, -4, -4,  0,  0 } },
    { {  0,  0,  0,  0,  0, -2,  0,  0,  0 } },
    { {  0,  0,  1,  1,  1,  0,  0,  0,  0 } },
    { {  0,  0,  2,  2,  2,  0,  0,  0,  0 } },
    { {  0,  0,  0,  0,  0, -4,  0,  0,  0 } },
    { {  0,  0,  5,  0,  5,  0,  0,  0,  0 } },
    { {  0,  0,  0,  0,  0,  0,  0,  0,  0 } },
    { {  0,  0,  0,  0,  0, -4,  0,  0,  0 } },
    { {  0,  0,  3,  0,  0,  3,  0,  0,  0 } },
    { {  0,  0,  0,  0,  0,  5,  0,  0,  0 } },
    { {  0,  0,  0,  0,  0,  0,  0,  0,  0 } },
    { {  0,  0,  0,  0,  0,  0,  0,  0,  0 } },
    { {  0,  0,  0,  0,  0,  0,  5,  0,  0 } },
    { {  0,  0,  0,  0,  0, -4, -4,  0,  0 } },
    { {  0,  0,  1,  1,  1,  0,  0,  0,  0 } },
    { {  1,  1,  1,  0,  1,  0,  0,  0,  0 } },
    { {  5,  5,  0,  0,  0,  0,  0,  0,  0 } },
    { {  0,  0,  0,  0,  0,  1,  0,  0,  0 } },
    { {  0,  0,  5,  0,  5,  0,  0,  0,  0 } },
    { {  0,  0,  0,  0,  0, -1,  0,  0,  0 } },
    { {  0,  0,  0,  0,  0,  5,  0,  0,  0 } },
    { {  0,  0,  0,  0,  0, -4, -4,  0,  0 } },
    { {  0,  0,  4,  0,  4,  0,  0,  0,  0 } },
    { {  0,  0,  0,  0,  0, -5, -5,  0,  0 } },
    { {  1,  1,  1,  0,  1,  0,  0,  0,  0 } },
    { {  4,  0,  0,  4,  4,  0,  0,  0,  0 } },
    { {  0,  0,  0,  0,  0,  3,  0,  0,  0 } },
    { {  0,  0,  0,  0,  0,  0,  5,  0,  0 } },
    { {  0,  0,  0,  0,  0,  0,  5,  0,  0 } },
    { {  0,  0,  0,  0,  0,  2,  2,  0,  0 } },
    { {  0,  0,  0,  0,  0, -2,  0,  0,  0 } },
    { {  2,  2,  0,  2,  0,  0,  0,  0,  0 } },
    { {  0,  0, -5, -5, -5,  0,  0,  0,  0 } },
    { { -1,  0,  0, -1, -1,  0,  0,  0,  0 } },
};
extern const FishAreaRow s_FishBySeason_Winter[] = {
    { {  0,  0,  0,  0,  0,  3,  0,  0,  0 } },
    { {  0,  0,  0,  0,  0, -3, -3,  0,  0 } },
    { {  1,  1,  0,  0,  0,  0,  0,  0,  0 } },
    { { -1, -1,  0,  0,  0,  0,  0,  0,  0 } },
    { {  0,  0,  0,  0,  0, -3,  0,  0,  0 } },
    { {  0,  0,  0,  0,  0,  1,  1,  0,  0 } },
    { {  0,  0,  0,  0,  0,  0,  0,  0,  0 } },
    { {  0,  0,  2,  2,  2,  0,  0,  0,  0 } },
    { {  0,  0, -5,  0, -5,  0,  0,  0,  0 } },
    { {  0,  0,  1,  0,  0,  0,  0,  0,  0 } },
    { {  0,  0,  0,  0,  0,  0,  0,  0,  0 } },
    { {  0,  0,  0,  0,  0,  4,  0,  0,  0 } },
    { {  0,  0,  0,  0,  0,  2,  0,  0,  0 } },
    { {  0,  0, -1, -1, -1,  0,  0,  0,  0 } },
    { {  0,  0, -2, -2,  0,  0,  0,  0,  0 } },
    { {  0,  0,  0,  0,  0,  4,  4,  0,  0 } },
    { {  0,  0,  5,  0,  0,  0,  0,  0,  0 } },
    { {  0,  0,  0,  0,  0,  0,  0,  0,  0 } },
    { {  0,  0,  0,  0,  0,  4,  4,  0,  0 } },
    { {  0,  0,  0,  0,  0,  0,  0,  0,  0 } },
    { {  0,  0,  0,  0,  5,  5,  0,  0,  0 } },
    { {  0,  0,  0,  0,  0,  0,  0,  0,  0 } },
    { {  0,  0,  0,  0,  0,  0,  0,  0,  0 } },
    { {  0,  0,  0,  0,  0, -5, -5,  0,  0 } },
    { {  0,  0,  0,  0,  0,  4,  4,  0,  0 } },
    { {  0,  0,  0,  0,  0,  0,  0,  0,  0 } },
    { {  1,  1,  1,  0,  0,  0,  0,  0,  0 } },
    { {  5,  5,  0,  0,  0,  0,  0,  0,  0 } },
    { {  0,  0,  0,  0,  0,  1,  1,  0,  0 } },
    { {  0,  0,  5,  0,  5,  0,  0,  0,  0 } },
    { {  0,  0,  0,  0,  0,  1,  1,  0,  0 } },
    { {  0,  0,  0,  0,  0,  5,  0,  0,  0 } },
    { {  0,  0,  0,  0,  0,  4,  4,  0,  0 } },
    { {  0,  0, -4,  0, -4,  0,  0,  0,  0 } },
    { {  0,  0,  0,  0,  0,  5,  5,  0,  0 } },
    { { -1, -1, -1,  0,  0,  0,  0,  0,  0 } },
    { {  4,  0,  0,  4,  4,  0,  0,  0,  0 } },
    { {  0,  0,  0,  0, -3, -3,  0,  0,  0 } },
    { {  0,  0,  0,  0,  0,  0,  5,  0,  0 } },
    { {  0,  0,  0,  0,  0,  0,  5,  0,  0 } },
    { {  0,  0,  0,  0,  0,  2,  2,  0,  0 } },
    { {  0,  0,  0,  0,  0,  2,  2,  0,  0 } },
    { { -2, -2,  0, -2,  0,  0,  0,  0,  0 } },
    { {  0,  0,  0,  0,  0,  0,  0,  0,  0 } },
    { {  1,  0,  0,  1,  1,  0,  0,  0,  0 } },
};
extern const FishAreaRow s_FishBySeason_Summer[] = {
    { {  0,  0,  0,  0,  0, -3,  0,  0,  0 } },
    { {  0,  0,  0,  0,  0,  3,  3,  0,  0 } },
    { {  1,  1,  0,  0,  0,  0,  0,  0,  0 } },
    { {  1,  1,  0,  0,  0,  0,  0,  0,  0 } },
    { {  0,  0,  0,  0,  0,  3,  3,  0,  0 } },
    { {  0,  0,  0,  0,  0,  0,  1,  0,  0 } },
    { {  4,  4,  0,  4,  0,  0,  0,  0,  0 } },
    { {  0,  0,  2,  2,  2,  0,  0,  0,  0 } },
    { {  0,  0,  5,  0,  0,  0,  0,  0,  0 } },
    { {  0,  0,  1,  0,  0,  0,  0,  0,  0 } },
    { {  0,  0,  0,  0,  0,  0,  5,  0,  0 } },
    { {  0,  0,  0,  0, -4, -4,  0,  0,  0 } },
    { {  0,  0,  0,  0,  0, -2,  0,  0,  0 } },
    { {  0,  0, -1,  1,  1,  0,  0,  0,  0 } },
    { {  0,  0,  2,  2,  0,  0,  0,  0,  0 } },
    { {  0,  0,  0,  0,  0,  0,  0,  0,  0 } },
    { {  0,  0,  5,  0,  0,  0,  0,  0,  0 } },
    { {  0,  0, -4,  0,  0,  0,  0,  0,  0 } },
    { {  0,  0,  0,  0,  0,  4,  4,  0,  0 } },
    { {  0,  0, -3,  0,  0, -3,  0,  0,  0 } },
    { {  0,  0,  0,  0, -5, -5,  0,  0,  0 } },
    { {  0,  0,  0,  0,  0,  0,  0,  0,  0 } },
    { {  0,  0,  0,  0,  0,  5,  5,  0,  0 } },
    { {  0,  0,  0,  0,  0,  0,  5,  0,  0 } },
    { {  0,  0,  0,  0,  0,  0,  0,  0,  0 } },
    { {  0,  0, -1, -1, -1,  0,  0,  0,  0 } },
    { {  1,  1,  1,  0,  0,  0,  0,  0,  0 } },
    { {  5,  5,  0,  0,  0,  0,  0,  0,  0 } },
    { {  0,  0,  0,  0,  0,  1,  1,  0,  0 } },
    { {  0,  0,  5,  0,  5,  0,  0,  0,  0 } },
    { {  0,  0,  0,  0,  0,  0,  0,  0,  0 } },
    { {  0,  0,  0,  0,  0,  0,  0,  0,  0 } },
    { {  0,  0,  0,  0,  0,  0,  0,  0,  0 } },
    { {  0,  0,  4,  0,  4,  0,  0,  0,  0 } },
    { {  0,  0,  0,  0,  0,  0,  0,  0,  0 } },
    { {  1,  1,  1,  0,  0,  0,  0,  0,  0 } },
    { {  4,  0,  0,  4,  4,  0,  0,  0,  0 } },
    { {  0,  0,  0,  0,  0,  0,  0,  0,  0 } },
    { {  0,  0,  0,  0,  0,  0,  5,  0,  0 } },
    { {  0,  0,  0,  0,  0,  0,  5,  0,  0 } },
    { {  0,  0,  0,  0,  0, -2, -2,  0,  0 } },
    { {  0,  0,  0,  0,  0,  2,  2,  0,  0 } },
    { {  2,  2,  0,  2,  0,  0,  0,  0,  0 } },
    { {  0,  0,  0,  5,  5,  0,  0,  0,  0 } },
    { {  0,  0,  0,  0,  0,  0,  0,  0,  0 } },
};
extern const FishAreaRow s_FishBySeason_Autumn[] = {
    { {  0,  0,  0,  0,  0, -3,  0,  0,  0 } },
    { {  0,  0,  0,  0,  0,  3,  3,  0,  0 } },
    { {  1,  1,  0,  0,  0,  0,  0,  0,  0 } },
    { {  1,  1,  0,  0,  0,  0,  0,  0,  0 } },
    { {  0,  0,  0,  0,  0, -3,  0,  0,  0 } },
    { {  0,  0,  0,  0,  0,  1,  1,  0,  0 } },
    { {  4,  4,  0,  4,  0,  0,  0,  0,  0 } },
    { {  0,  0,  2,  2,  2,  0,  0,  0,  0 } },
    { {  0,  0,  5,  0,  0,  0,  0,  0,  0 } },
    { {  0,  0,  1,  0,  0,  0,  0,  0,  0 } },
    { {  0,  0,  0,  0,  0,  0,  5,  0,  0 } },
    { {  0,  0,  0,  0,  0,  4,  0,  0,  0 } },
    { {  0,  0,  0,  0,  0,  2,  0,  0,  0 } },
    { {  0,  0,  1,  1,  1,  0,  0,  0,  0 } },
    { {  0,  0,  2,  2,  0,  0,  0,  0,  0 } },
    { {  0,  0,  0,  0,  0,  4,  4,  0,  0 } },
    { {  0,  0,  5,  0,  0,  0,  0,  0,  0 } },
    { {  0,  0,  4,  0,  0,  0,  0,  0,  0 } },
    { {  0,  0,  0,  0,  0,  4,  4,  0,  0 } },
    { {  0,  0,  3,  0,  0,  3,  0,  0,  0 } },
    { {  0,  0,  0,  0,  0,  0,  0,  0,  0 } },
    { {  0,  0,  0,  0,  3,  3,  0,  0,  0 } },
    { {  0,  0,  0,  0,  0, -5, -5,  0,  0 } },
    { {  0,  0,  0,  0,  0,  5,  5,  0,  0 } },
    { {  0,  0,  0,  0,  0,  0,  0,  0,  0 } },
    { {  0,  0,  1,  1,  1,  0,  0,  0,  0 } },
    { { -1, -1, -1,  0,  0,  0,  0,  0,  0 } },
    { {  5,  5,  0,  0,  0,  0,  0,  0,  0 } },
    { {  0,  0,  0,  0,  0, -1, -1,  0,  0 } },
    { {  0,  0,  5,  0,  5,  0,  0,  0,  0 } },
    { {  0,  0,  0,  0,  0, -1, -1,  0,  0 } },
    { {  0,  0,  0,  0,  0,  5,  0,  0,  0 } },
    { {  0,  0,  0,  0,  0,  0,  0,  0,  0 } },
    { {  0,  0,  4,  0,  4,  0,  0,  0,  0 } },
    { {  0,  0,  0,  0,  0,  0,  0,  0,  0 } },
    { {  1,  1,  1,  0,  0,  0,  0,  0,  0 } },
    { {  4,  0,  0,  4,  4,  0,  0,  0,  0 } },
    { {  0,  0,  0,  0, -3, -3,  0,  0,  0 } },
    { {  0,  0,  0,  0,  0,  0,  5,  0,  0 } },
    { {  0,  0,  0,  0,  0,  0, -5,  0,  0 } },
    { {  0,  0,  0,  0,  0,  2,  2,  0,  0 } },
    { {  0,  0,  0,  0,  0,  2,  2,  0,  0 } },
    { {  2,  2,  0,  2,  0,  0,  0,  0,  0 } },
    { {  0,  0,  0,  5,  5,  0,  0,  0,  0 } },
    { { -1,  0,  0, -1, -1,  0,  0,  0,  0 } },
};
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
