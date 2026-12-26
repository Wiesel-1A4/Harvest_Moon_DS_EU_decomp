#include "game/GameData.h"
#include "game/GameClock.h"
#include "game/Fishing.h"

extern "C" {

extern FishRates *s_FishRatesByWater[];
extern GameData *g_GameData;
void _ZN6BitRefC1EP8BitArrayj(BitRef *ref, IBitArray *array, u32 index);
int FishRecord_CountAreaKinds(int slot);
BOOL GameFlag_Test(int flag);
int Rand_UpTo(int n);
int Rand_Range(int lo, int hi);

/* Caught-flag of the special catches 0x33..0x39 (GameRecords::flags[id - 0x33]) as a temporary. */
struct FishCatchFlag : BitRef {
    explicit FishCatchFlag(u32 index) { _ZN6BitRefC1EP8BitArrayj(this, &g_GameData->records.flags, index); }
    ~FishCatchFlag() { Destroy(); }
    FishCatchFlag &operator=(bool b) {
        value = b;
        return *this;
    }
};

// 0x020e8700
int Fishing_RollResult(Fishing *self) {
    u8 r = Rand_UpTo(100);
    int idx = self->area;
    idx %= 10;
    FishRates *rates = s_FishRatesByWater[idx];
    if (r <= rates->none) {
        return 0;
    }
    if (r <= rates->other + rates->none) {
        return 1;
    }
    if (r <= rates->other + rates->none + rates->junk) {
        self->kind = (u8)Rand_UpTo(99) < 0x46 ? 1 : -1;
        return 2;
    }
    if (r <= rates->other + rates->none + rates->junk + rates->fish) {
        self->kind = (u8)Rand_UpTo(99) < 0x46 ? 1 : -1;
        return 3;
    }
    if (r <= rates->other + rates->none + rates->junk + rates->fish + rates->special && self->power + 1 >= 6) {
        switch (self->area) {
        case 0:
            if (FishRecord_CountAreaKinds(2) >= 5) {
                if (!FishCatchFlag(4)) {
                    FishCatchFlag(4) = true;
                    self->fish = 0x37;
                    return 4;
                }
            }
            break;
        case 1:
        case 2:
        case 3:
            break;
        case 4:
            if (FishRecord_CountAreaKinds(0) >= 10) {
                if (!FishCatchFlag(1)) {
                    FishCatchFlag(1) = true;
                    self->fish = 0x34;
                    return 4;
                }
            }
            break;
        case 5:
            if (GameFlag_Test(0x794)) {
                if (!FishCatchFlag(6)) {
                    FishCatchFlag(6) = true;
                    self->fish = 0x39;
                    return 4;
                }
            }
            if (FishRecord_CountAreaKinds(1) >= 15) {
                if (!FishCatchFlag(2)) {
                    FishCatchFlag(2) = true;
                    self->fish = 0x35;
                    return 4;
                }
            }
            break;
        case 6:
            if (FishCatchFlag(4) == 1 && FishCatchFlag(1) == 1 && FishCatchFlag(6) == 1 &&
                FishCatchFlag(2) == 1 && FishCatchFlag(3) == 1 && FishCatchFlag(5) == 0) {
                FishCatchFlag(5) = true;
                self->fish = 0x38;
                return 4;
            }
            break;
        case 7:
            if (!FishCatchFlag(3)) {
                FishCatchFlag(3) = true;
                self->fish = 0x36;
                return 4;
            }
            break;
        }
    }
    return 6;
}

// 0x020e9164
u8 Fishing_PickSeasonal(Fishing *self) {
    switch (GameClockObj()->GetSeason()) {
    case 0:
        if (self->power + 1 == 5 && g_GameData->npc[48].affection >= 40000) {
            return 0x33;
        }
        break;
    case 1:
        if (self->power + 1 == 6) {
            return 0x31;
        }
        break;
    case 2:
        if (self->power + 1 == 6) {
            return 0x32;
        }
        break;
    case 3:
        break;
    }
    return 0x3b;
}

// 0x020e923c
u8 Fishing_PickJunk(Fishing *self) {
    if (self->kind != 1) {
        return 0x30;
    }
    return Rand_Range(0x2d, 0x2f);
}

}  // extern "C"
