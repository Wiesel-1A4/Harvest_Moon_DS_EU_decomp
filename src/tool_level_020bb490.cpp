#include "game/GameData.h"
#include "game/MinMax.h"

/* GameData+0x7420 bits 2-8 (0..99). */

extern "C" {

extern const u16 s_Tool7Level_Set_0;  /* 0 (defined at the end of the file) */
extern const u16 s_Player_OnToolUse_0;  /* 99 (also read by player_020fe49c.cpp) */
extern GameData *g_GameData;

}  // extern "C"

template <> u16 Clamp<u16>(const u16 &v, const u16 &lo, const u16 &hi);

extern "C" {

int Tool7Level_Get();
void Tool7Level_Set(int value);

// 0x020bb490
int Tool7Level_Get() {
    return g_GameData->sub7420.bits0.tool7Level;
}

// 0x020bb4b0
int Tool7Level_Add(int amount) {
    Tool7Level_Set(amount + Tool7Level_Get());
    return Tool7Level_Get();
}

// 0x020bb4cc
void Tool7Level_Set(int value) {
    u16 v = value;
    GameData *gd = g_GameData;
    gd->sub7420.bits0.tool7Level = Clamp<u16>(v, s_Tool7Level_Set_0, s_Player_OnToolUse_0);
}

}  // extern "C"

// 0x020bb51c
template <> u16 Clamp<u16>(const u16 &v, const u16 &lo, const u16 &hi) {
    if (v < lo) {
        return lo;
    }
    if (v > hi) {
        return hi;
    }
    return v;
}

extern "C" const u16 s_Tool7Level_Set_0 = 0;
extern "C" const u16 s_Player_OnToolUse_0 = 99;
