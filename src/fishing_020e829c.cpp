#include "game/GameClock.h"
#include "game/Fishing.h"

extern "C" {

extern u16 *s_FishBiteTimers[];
extern u8 *s_FishHookTimeByWater[];
extern u8 g_Fishing_UpdateCast_0;
int Rand_Range(int lo, int hi);
BOOL Rand_Chance(int percent);
void Fishing_SetBiteTimer(Fishing *self);
u8 Map_GetAttr(Map *self, u32 x, u32 y);
void SpriteAnim_Play(MapSpriteAnim *anim, int index, int a2);

// 0x020e829c
BOOL Fishing_CheckBite(Fishing *self) {
    if (self->timer8C != 0) {
        return FALSE;
    }
    Fishing_SetBiteTimer(self);
    if (g_Fishing_UpdateCast_0) {
        return FALSE;
    }
    if (self->power < 6) {
        if (!Rand_Chance(30)) {
            return FALSE;
        }
    } else {
        if (!Rand_Chance(60)) {
            return FALSE;
        }
        self->power = 5;
    }
    SpriteAnim_Play(&self->line.bobber.anim, 1, 0);
    self->timer8E = Rand_Range(s_FishHookTimeByWater[self->area][0], s_FishHookTimeByWater[self->area][1]);
    return TRUE;
}

// 0x020e8348
u8 Fishing_DetectArea(Fishing *self) {
    int map = self->map->id;
    u8 attr = Map_GetAttr(self->map, self->x >> 11, self->y >> 11);
    self->area = 10;
    if (map == 3) {
        switch (attr & 0xf0) {
        case 0x60:
            self->area = 2;
            break;
        case 0x70:
            self->area = 4;
            break;
        }
    } else if (map == 4) {
        switch (attr & 0xf0) {
        case 0x60:
            self->area = 5;
            break;
        }
    } else if (map == 5) {
        switch (attr & 0xf0) {
        case 0x60:
            self->area = 6;
            break;
        }
    } else if (map == 9) {
        switch (attr & 0xf0) {
        case 0x60:
            self->area = 3;
            break;
        case 0x70:
            self->area = 7;
            break;
        case 0x80:
            self->area = 0;
            break;
        case 0x90:
            self->area = 1;
            break;
        }
    } else if (map == 6) {
        switch (attr & 0xf0) {
        case 0x60:
            self->area = 2;
            break;
        case 0x70:
            self->area = 7;
            break;
        }
    } else if (map == 7) {
        switch (attr & 0xf0) {
        case 0x60:
            self->area = 0;
            break;
        case 0x70:
            self->area = 1;
            break;
        }
    } else if (map == 2) {
        switch (attr & 0xf0) {
        case 0x60:
            self->area = 1;
            break;
        case 0x70:
            self->area = 2;
            break;
        }
    } else if (map == 8) {
        switch (attr & 0xf0) {
        case 0x60:
            self->area = 1;
            break;
        case 0x70:
            self->area = 2;
            break;
        }
    } else if (map == 1) {
        if ((attr & 0xf0) == 0x60) {
            self->area = 0;
        } else if ((attr & 0xf0) == 0x70) {
            self->area = 8;
        }
    } else {
        switch (attr & 0xf0) {
        case 0x60:
            self->area = 1;
            break;
        default:
            return 10;
        }
    }
    if (self->area != 10) {
        Fishing_SetBiteTimer(self);
    } else {
        return 10;
    }
    return self->area;
}

static inline u32 FishHour() {
    return GameClockObj()->GetTime() / 1500 % 24;
}

// 0x020e8564
void Fishing_SetBiteTimer(Fishing *self) {
    if (FishHour() < 6) {
        self->timer8C = s_FishBiteTimers[self->area][3];
        return;
    }
    if (FishHour() < 9) {
        self->timer8C = s_FishBiteTimers[self->area][0];
        return;
    }
    if (FishHour() < 17) {
        return;
    }
    if (FishHour() < 20) {
        self->timer8C = s_FishBiteTimers[self->area][2];
    } else {
        self->timer8C = s_FishBiteTimers[self->area][3];
    }
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void _ZN6BitRefD1Ev(void);
void _ZN6BitRefD0Ev(void);
void _ZN2vt15PureVirtualBaseD1Ev(void);
void _ZN2vt15PureVirtualBaseD0Ev(void);
extern char s_FishRates_MountainPool[];
extern char s_FishRates_UpperRiver[];
extern char s_FishRates_LowerRiver[];
extern char s_FishRates_GoddessSpring[];
extern char s_FishRates_Pond[];
extern char s_FishRates_Sea[];
extern char s_FishRates_Pier[];
extern char s_FishRates_HotSpring[];
extern char s_FishWait_MountainPool[];
extern char s_FishWait_UpperRiver[];
extern char s_FishWait_LowerRiver[];
extern char s_FishWait_GoddessSpring[];
extern char s_FishWait_Pond[];
extern char s_FishWait_Sea[];
extern char s_FishWait_Pier[];
extern char s_FishWait_HotSpring[];
extern char s_FishHookTime_MountainPool[];
extern char s_FishHookTime_UpperRiver[];
extern char s_FishHookTime_LowerRiver[];
extern char s_FishHookTime_GoddessSpring[];
extern char s_FishHookTime_Pond[];
extern char s_FishHookTime_Sea[];
extern char s_FishHookTime_Pier[];
extern char s_FishHookTime_HotSpring[];
#pragma explicit_zero_data on
u32 data_0218b4e4[] = {
    0xffff0000, 0x00000004, 0x00000002, 0x00000000,
};
FishRates *s_FishRatesByWater[] = {
     (FishRates *)s_FishRates_MountainPool,    (FishRates *)s_FishRates_UpperRiver,
       (FishRates *)s_FishRates_LowerRiver, (FishRates *)s_FishRates_GoddessSpring,
             (FishRates *)s_FishRates_Pond,           (FishRates *)s_FishRates_Sea,
             (FishRates *)s_FishRates_Pier,     (FishRates *)s_FishRates_HotSpring,
};
u16 *s_FishBiteTimers[] = {
     (u16 *)s_FishWait_MountainPool,    (u16 *)s_FishWait_UpperRiver,    (u16 *)s_FishWait_LowerRiver,
    (u16 *)s_FishWait_GoddessSpring,          (u16 *)s_FishWait_Pond,           (u16 *)s_FishWait_Sea,
             (u16 *)s_FishWait_Pier,     (u16 *)s_FishWait_HotSpring,
};
u8 *s_FishHookTimeByWater[] = {
     (u8 *)s_FishHookTime_MountainPool,    (u8 *)s_FishHookTime_UpperRiver,
       (u8 *)s_FishHookTime_LowerRiver, (u8 *)s_FishHookTime_GoddessSpring,
             (u8 *)s_FishHookTime_Pond,           (u8 *)s_FishHookTime_Sea,
             (u8 *)s_FishHookTime_Pier,     (u8 *)s_FishHookTime_HotSpring,
                                  NULL,                               NULL,
                  (u8 *)_ZN6BitRefD1Ev,               (u8 *)_ZN6BitRefD0Ev,
                                  NULL,                               NULL,
     (u8 *)_ZN2vt15PureVirtualBaseD1Ev,  (u8 *)_ZN2vt15PureVirtualBaseD0Ev,
                                  NULL,                               NULL,
};
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
