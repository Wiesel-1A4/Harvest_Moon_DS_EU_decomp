/* Mine creatures: random free start tile away from the player. */

#include "game/GameData.h"
#include "game/human_npc.h"

extern "C" {

extern GameData *g_GameData;
extern MineGrid g_MineGrid;
extern u32 g_MineGrid_PickFreeTile_0[];  /* tiles already taken (g_MineGrid.count entries) */
int Rand_UpTo(int n);

/*
 * Picks a random tile of the mine grid not yet taken (and with no object in the high nibble of
 * GameData::mineCells unless `any`), at least 3 tiles away from the player; returns its centre in
 * fx32 (*x, *y) and records it.
 */
// 0x020f7c9c
void MineGrid_PickFreeTile(int *x, int *y, BOOL any) {
    u32 pos;
    int px, py;
    u32 w;
    int count;
    u8 *tiles = g_GameData->mineCells;
    int n = g_MineGrid.width * g_MineGrid.height;
    pos = Rand_UpTo(n - 1);
    px = g_GameData->entityPos[0].x << 8;
    py = g_GameData->entityPos[0].y << 8;
    count = g_MineGrid.count;
    w = g_MineGrid.width;
    for (;;) {
        BOOL ok = TRUE;
        for (s8 i = 0; i < count; i++) {
            if (pos == g_MineGrid_PickFreeTile_0[i]) {
                ok = FALSE;
                break;
            }
        }
        if (ok) {
            u8 obj = tiles[pos] >> 4;
            if (any || obj == 0) {
                *x = (pos % w + 1) * 0x1000 + 0x800;
                *y = (pos / w + 4) * 0x1000 + 0x800;
                if (px + 0x3000 < *x || px - 0x3000 > *x || py + 0x3000 < *y || py - 0x3000 > *y) {
                    g_MineGrid_PickFreeTile_0[count] = pos;
                    g_MineGrid.count++;
                    return;
                }
            }
        }
        pos++;
        if (pos >= n) {
            pos = 0;
        }
    }
}

}  // extern "C"
