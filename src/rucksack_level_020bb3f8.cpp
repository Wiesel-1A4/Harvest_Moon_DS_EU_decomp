#include "game/GameData.h"
#include "game/MinMax.h"

/*
 * Rucksack upgrade level (GameData+0x7420 bits 0-1: 0..2 = 18/36/54 slots).
 * .data: TU marker 0xFFFF0000 and an unreferenced zero (statics before the first function), the two
 * Clamp temporaries (0, 2), an unreferenced zero word (s_unk0218aa80, defined after the functions).
 */
static int s_TuMarker = (int)0xFFFF0000;
#pragma explicit_zero_data on
static int s_unk0218aa74 = 0;
#pragma explicit_zero_data reset

extern "C" {

extern GameData *g_GameData;

}  // extern "C"

template <> int Clamp<int>(const int &v, const int &lo, const int &hi);

// 0x020bb3f8
int Rucksack_GetLevel() {
    return g_GameData->sub7420.bits0.rucksackLevel;
}

// 0x020bb418
void Rucksack_SetLevel(int value) {
    GameData *gd = g_GameData;
    gd->sub7420.bits0.rucksackLevel = (u16)Clamp<int>(value, 0, 2);
}

// 0x020bb470
template <> int Clamp<int>(const int &v, const int &lo, const int &hi) {
    int x = v;
    if (x < lo) {
        return lo;
    }
    if (x > hi) {
        return hi;
    }
    return x;
}

/* Unreferenced zero word after the temporaries (in .data, so explicit_zero_data). */
#pragma explicit_zero_data on
static int s_unk0218aa80 = 0;
#pragma explicit_zero_data reset
