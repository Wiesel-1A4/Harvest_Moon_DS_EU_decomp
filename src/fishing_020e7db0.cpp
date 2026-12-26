#include "game/GameData.h"
#include "game/Fishing.h"
#include "game/data_table.h"

extern "C" {

extern const s8 s_FatigueByKind[];
extern GameData *const g_GameData;
extern u8 g_Fishing_UpdateCast_0;
void FishRecord_Add(int fish, int size, int kind);
int FishRecord_GetBestSize(int id);
int Item_GetFatigueById(int item);
s16 Fatigue_AccessoryDelta(s16 amount);
int Fishing_RollResult(Fishing *self);
u8 Fishing_PickSeasonal(Fishing *self);
u8 Fishing_PickJunk(Fishing *self);
u8 Fishing_PickFish(Fishing *self);
u16 Fishing_RollSize(Fishing *self);
void FishingLine_Init(FishingLine *self);
void FishingLine_Animate(FishingLine *self);
void FishingLine_Draw(FishingLine *self);
void FishingLine_Cast(FishingLine *self, int power, s32 x, s32 y);
BOOL FishingLine_Fly(FishingLine *self, Map *map);
void SpriteAnim_Play(MapSpriteAnim *anim, int index, int a2);

// 0x020e7db0
void Fatigue_AddByKind(int index) {
    GameData *gd = g_GameData;
    s8 amount = s_FatigueByKind[index];
    s16 v = gd->unkF;
    v += Fatigue_AccessoryDelta(amount);
    if (gd->unk29 < v) {
        v = gd->unk29;
    }
    if (v < 0) {
        v = 0;
    }
    gd->unkF = v;
}

// 0x020e7dfc
void Fatigue_AddFood(int item) {
    GameData *gd = g_GameData;
    s16 v = gd->unkF;
    v += Fatigue_AccessoryDelta(Item_GetFatigueById(item));
    if (gd->unk29 < v) {
        v = gd->unk29;
    }
    if (v < 0) {
        v = 0;
    }
    gd->unkF = v;
}

// 0x020e7e48
void Fatigue_Add(s16 amount) {
    GameData *gd = g_GameData;
    s16 v = gd->unkF;
    v += Fatigue_AccessoryDelta(amount);
    if (gd->unk29 < v) {
        v = gd->unk29;
    }
    if (v < 0) {
        v = 0;
    }
    gd->unkF = v;
}

// 0x020e7e88
s16 Fatigue_AccessoryDelta(s16 amount) {
    GameData *gd = g_GameData;
    if (gd->accessory != 0x138) {
        return amount;
    }
    if (amount <= 0) {
        return amount;
    }
    switch (gd->accessoryVariant) {
    case 0:
        return amount + 2;
    case 1:
        return amount - 1;
    case 2:
        return amount / 2;
    case 3:
        return amount / 4;
    }
    return amount;
}

// 0x020e7f0c
void Fishing_Init(Fishing *self, Map *map) {
    self->map = map;
    FishingLine_Init(&self->line);
}

// 0x020e7f1c
void Fishing_InitAt(Fishing *self, Map *map, s32 x, s32 y) {
    self->map = map;
    FishingLine_Init(&self->line);
    self->x = x;
    self->y = y;
}

// 0x020e7f44
void Fishing_Cast(Fishing *self, int power) {
    s32 x;
    s32 y;
    if (!self->map->mainScreen) {
        x = self->x;
        y = self->y;
    }
    FishingLine_Cast(&self->line, power, x, y);
    self->power = power;
    self->active = 0;
    self->unk10 = 0;
    self->fish = 0x3b;
    self->size = 0;
    if (self->map->mainScreen) {
        self->x = 0;
        self->y = 0;
    }
}

// 0x020e7fa4
BOOL Fishing_UpdateCast(Fishing *self) {
    if (FishingLine_Fly(&self->line, self->map)) {
        if (self->map->mainScreen) {
            self->x = self->line.bobber.x;
            self->y = self->line.bobber.y;
        }
        if (self->map->id == 1) {
            g_Fishing_UpdateCast_0 = 1;
        }
        return TRUE;
    }
    return FALSE;
}

// 0x020e800c
void Fishing_TickBiteTimer(Fishing *self) {
    self->timer8C--;
}

// 0x020e801c
void Fishing_UpdateBite(Fishing *self) {
    if (--self->timer8E >= 0) {
        self->active = 1;
        return;
    }
    SpriteAnim_Play(&self->line.bobber.anim, 0, 0);
    self->active = 0;
}

// 0x020e8060
void Fishing_Animate(Fishing *self) {
    FishingLine_Animate(&self->line);
}

// 0x020e8070
void Fishing_Draw(Fishing *self) {
    FishingLine_Draw(&self->line);
}

static inline void Fishing_HideLine(Fishing *self) {
    self->line.bobber.visFlags &= ~1;
    self->line.splash.visFlags &= ~1;
}

static inline int Fishing_AreaKind(Fishing *self) {
    switch (self->area) {
    case 0:
        return 2;
    case 4:
        return 0;
    case 5:
        return 1;
    }
    return -1;
}

// 0x020e8080
int Fishing_Resolve(Fishing *self) {
    int result = 0;
    if (self->active) {
        result = Fishing_RollResult(self);
    }
    switch (result) {
    case 0:
        break;
    case 1: {
        u8 fish = self->fish = Fishing_PickSeasonal(self);
        if (fish == 0x3b) {
            Fishing_HideLine(self);
            return 0;
        }
        FishRecord_Add(fish, 0, -1);
        break;
    }
    case 2: {
        u8 fish = self->fish = Fishing_PickJunk(self);
        if (fish == 0x3b) {
            Fishing_HideLine(self);
            return 0;
        }
        FishRecord_Add(fish, 0, -1);
        break;
    }
    case 3: {
        u8 fish = self->fish = Fishing_PickFish(self);
        if (fish == 0x3b) {
            Fishing_HideLine(self);
            return 0;
        }
        self->size = Fishing_RollSize(self);
        if (FishRecord_GetBestSize(self->fish) < self->size) {
            self->unk10 = 1;
        }
        FishRecord_Add(self->fish, self->size, Fishing_AreaKind(self));
        break;
    }
    case 4:
        if (self->map->mainScreen) {
            FishRecord_Add(self->fish, self->size, Fishing_AreaKind(self));
            break;
        }
        self->fish = 0x3b;
        Fishing_HideLine(self);
        return 0;
    }
    Fishing_HideLine(self);
    return result;
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
#pragma explicit_zero_data on
// fatigue added per kind of action (Fatigue_AddByKind)
extern const S8Table<20> s_FatigueByKind = { {
     1,  1,  2,  3,  4,  5, 10,  2, 10, -1, -5, -2,  1,  2,  1,  1,
    -1,  1,  0,  0,
} };
// per water (area 0..7): { min, max } frames a bite lasts (timer8E)
extern const U8Table<2> s_FishHookTime_LowerRiver = { {
     90, 180,
} };
extern const U8Table<2> s_FishHookTime_Pier = { {
     60, 150,
} };
extern const U8Table<2> s_FishHookTime_MountainPool = { {
     60, 150,
} };
extern const U8Table<2> s_FishHookTime_GoddessSpring = { {
     90, 180,
} };
extern const U8Table<2> s_FishHookTime_UpperRiver = { {
     60, 150,
} };
extern const U8Table<2> s_FishHookTime_Pond = { {
     90, 180,
} };
extern const U8Table<2> s_FishHookTime_Sea = { {
    120, 180,
} };
extern const U8Table<2> s_FishHookTime_HotSpring = { {
     60, 150,
} };
// per water: { none, other, junk, fish, special } percent (game/Fishing.h)
extern const FishRates s_FishRates_LowerRiver[] = {
    { 10, 0, 20, 70, 0 },
};
extern const FishRates s_FishRates_GoddessSpring[] = {
    { 20, 0, 5, 75, 0 },
};
extern const FishRates s_FishRates_UpperRiver[] = {
    { 10, 0, 10, 80, 0 },
};
extern const FishRates s_FishRates_Pond[] = {
    { 10, 0, 5, 84, 1 },
};
extern const FishRates s_FishRates_Sea[] = {
    { 2, 10, 25, 60, 3 },
};
extern const FishRates s_FishRates_Pier[] = {
    { 10, 0, 10, 77, 3 },
};
extern const FishRates s_FishRates_HotSpring[] = {
    { 97, 0, 0, 0, 3 },
};
extern const FishRates s_FishRates_MountainPool[] = {
    { 9, 0, 0, 90, 1 },
};
// per water: frames until the bite test by the hour of the cast: 6..8, 9..16 (never read), 17..19, night
extern const u16 s_FishWait_GoddessSpring[] = {
    180, 300, 180, 240,
};
extern const u16 s_FishWait_Pond[] = {
    180, 300, 180, 240,
};
extern const u16 s_FishWait_Sea[] = {
    180, 240, 120, 240,
};
extern const u16 s_FishWait_Pier[] = {
    180, 240, 120, 240,
};
extern const u16 s_FishWait_HotSpring[] = {
    600, 600, 600, 600,
};
extern const u16 s_FishWait_MountainPool[] = {
    180, 240, 120, 240,
};
extern const u16 s_FishWait_UpperRiver[] = {
    180, 300, 180, 240,
};
extern const u16 s_FishWait_LowerRiver[] = {
    240, 360, 240, 300,
};
extern const MenuTemplates s_MenuTemplates_021559d0 = { { { 0, 4 }, { 0, 3 }, { 0, 2 } }, { { 6 }, { 5 }, { 4 }, { 3 }, { 2 } } };
u32 g_Fishing_UpdateCast_0[1];
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
