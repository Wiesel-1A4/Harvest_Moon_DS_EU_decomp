#include "game/GameData.h"
#include "game/MinMax.h"

/*
 * Unreferenced .data words of the original TU: the per-TU marker 0xFFFF0000 (docs/tu_split.md) and
 * small values, then the Min temporary (29). Statics defined before the first function come out
 * ahead of its temporaries, here in reverse definition order (docs/idioms/globals_data.md [DP]).
 */
#pragma explicit_zero_data on
static int s_unk0218a300 = 0;
#pragma explicit_zero_data reset
static int s_unk0218a2fc = 2;
static int s_unk0218a2f8 = 1;
static int s_unk0218a2f4 = 0x33;
static int s_unk0218a2f0 = 4;
static int s_TuMarker = (int)0xFFFF0000;

extern "C" {

extern GameData *g_GameData;

/* Sum of the amounts (Item::unk3) in GameData::items0B3C[0..min(29, count)]. */
// 0x020b8c20
int Basket_CountItems() {
    GameData *gd = g_GameData;
    int count = *(int *)gd->unkFBC;
    const IArray<Item> *items = &gd->items0B3C;
    int sum = 0;
    int last = Min(29, count);
    for (int i = 0; i <= last; i++) {
        sum += items->At(i).unk3;
    }
    return sum;
}

}  // extern "C"
