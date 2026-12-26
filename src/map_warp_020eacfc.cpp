#include "game/GameData.h"
#include "game/map.h"
#include "game/MapWarp.h"

extern "C" {

extern u16 s_MapWarps[];
extern GameData *g_GameData;
MapWarp *Warp_Get(int map, int index);
void Warp_Copy(int map, int index, int srcMap, int srcIndex);
void Warp_Link(int map, int index, int map2, int index2);

static inline MapWarp *MapWarp_First(int map) {
    return (MapWarp *)((u8 *)s_MapWarps + s_MapWarps[map]);
}

// 0x020eacfc
void Warp_GetArrivalPos(MapWarp *self, s32 *x, s32 *y) {
    MapWarp *dst = Warp_Get(self->map, self->index);
    if (self->flags & 1) {
        *x = dst->x << 8;
        *y = dst->y << 8;
    } else {
        *x += self->x << 8;
        *y += self->y << 8;
    }
    if (dst->flags & 2) {
        *y += 0x800;
    }
}

// 0x020ead74
MapWarp *Warp_Find(int map, s32 x, s32 y, int *outIndex) {
    if ((u32)map >= 0x48) {
        return NULL;
    }
    MapWarp *w = MapWarp_First(map);
    u16 *o = &s_MapWarps[map];
    MapWarp *end = (MapWarp *)((u8 *)s_MapWarps + o[1]);
    u32 tx = x >> 11;
    u32 ty = y >> 11;
    int i = 0;
    for (; w < end; w++, i++) {
        if (w->x0 <= tx && tx < w->x1 && w->y0 <= ty && ty < w->y1) {
            if (outIndex != NULL) {
                *outIndex = i;
            }
            if (map >= 0x41 && map < 0x48) {
                w->unk6 = (map - 0x41) * 2 + 0x1b;
            }
            return w;
        }
    }
    return NULL;
}

// 0x020eae30
MapWarp *Warp_Get(int map, int index) {
    MapWarp *w = MapWarp_First(map) + index;
    if (map >= 0x41 && map < 0x48) {
        w->unk6 = (map - 0x41) * 2 + 0x1b;
    }
    return w;
}

// 0x020eae74
void Warp_Copy(int map, int index, int srcMap, int srcIndex) {
    MapWarp *dst = Warp_Get(map, index);
    *dst = *Warp_Get(srcMap, srcIndex);
}

// 0x020eaee8
void Warp_MoveTo(int map, int index, int x, int y) {
    MapWarp *w = Warp_Get(map, index);
    w->x1 = x + (w->x1 - w->x0);
    w->y1 = y + (w->y1 - w->y0);
    w->x0 = x;
    w->y0 = y;
}

// 0x020eaf2c
void Warp_Link(int map, int index, int map2, int index2) {
    MapWarp *a = Warp_Get(map, index);
    MapWarp *b = Warp_Get(map2, index2);
    a->map = map2;
    a->index = index2;
    a->flags = 3;
    a->x = ((a->x0 + a->x1) << 3) >> 1;
    a->y = (a->y0 << 3) + 8;
    b->map = map;
    b->index = index;
    b->flags = 1;
    b->x = ((b->x0 + b->x1) << 3) >> 1;
    b->y = (b->y0 << 3) - 8;
}

// 0x020eafc8
/*
 * [JX] wx = x + 4 is computed in both arms (not before the if): the two arms then start with the same
 * `add r5, r2, #4`, which the post-RA head merge hoists in front of the branch (phase 1, one leading pair
 * per call), so the shared `add r6, r1, #8` (wy) is no longer leading and stays in both arms - the ROM's
 * `cmp; add r5; addne r6; movne r2; movne r7; bne` / `add r6; mov r2; mov r7`.
 */
void Warp_PlaceFarmBuildingDoor(int map) {
    FarmBuildingRec *rec = (FarmBuildingRec *)g_GameData->farmBuildings;
    rec += map - 0x41;
    int x = rec->x * 2;
    int y = rec->y * 2;
    int wx;
    int wy;
    int src;
    int w;
    if (rec->type == 1) {
        wx = x + 4;
        wy = y + 8;
        src = 0x48;
        w = 4;
    } else {
        wx = x + 4;
        wy = y + 8;
        src = 0x49;
        w = 2;
    }
    Warp_Copy(map, 0, src, 0);
    int idx = map - 0x3b;
    MapWarp *wp = Warp_Get(1, idx);
    wp->x0 = wx;
    wp->y0 = wy;
    wp->x1 = wx + w;
    wp->y1 = wy + 1;
    wp->index = idx;
    Warp_Link(1, idx, map, 0);
}

/*
 * [JX] A code-neutral 100-pcode block split ([GY]: 26 dead doubles, 4 pcodes each at instruction
 * selection, deleted before pass 1) between `wx = x2 + 3` and the Warp_Get call: pass 1 then keeps
 * the add in its own block ahead of `mov r1, idx`, so x2 dies before r1 is reused and stays in r1
 * (ROM `add r6, r1, #3; mov r1, r5`). 25 doubles are the minimum. y * 2 written in both arms is
 * hoisted by the post-RA head merge (identical leading `lsl`), which leaves the `add r7` in both.
 */
static inline void Warp_SplitBlock(void) {
    double d0 = 0.0, d1 = 0.0, d2 = 0.0, d3 = 0.0, d4 = 0.0, d5 = 0.0, d6 = 0.0, d7 = 0.0, d8 = 0.0,
           d9 = 0.0, d10 = 0.0, d11 = 0.0, d12 = 0.0, d13 = 0.0, d14 = 0.0, d15 = 0.0, d16 = 0.0,
           d17 = 0.0, d18 = 0.0, d19 = 0.0, d20 = 0.0, d21 = 0.0, d22 = 0.0, d23 = 0.0, d24 = 0.0,
           d25 = 0.0;
}

// 0x020eb078
void Warp_PlaceFarmDoor(int map, int x, int y) {
    int idx, wx, wy;
    int x2 = x * 2;
    if (map == 0x35) {
        idx = 4;
        wy = y * 2 + 6;
    } else {
        idx = 5;
        wy = y * 2 + 6;
    }
    wx = x2 + 3;
    Warp_SplitBlock();
    MapWarp *wp = Warp_Get(1, idx);
    wp->x0 = wx;
    wp->y0 = wy;
    wp->x1 = wx + 2;
    wp->y1 = wy + 1;
    wp->index = idx;
    Warp_Link(1, idx, map, 0);
}

// 0x020eb0e0
void Warp_LinkCopied(int map, int srcMap, int index, int map2, int srcMap2, int index2) {
    Warp_Copy(map, index, srcMap, index);
    Warp_Copy(map2, index2, srcMap2, index2);
    MapWarp *a = Warp_Get(map, index);
    MapWarp *b = Warp_Get(map2, index2);
    a->map = map2;
    a->index = index2;
    a->x = (b->x0 - a->x0) << 3;
    a->y = ((b->y0 - a->y0) << 3) + 8;
    b->map = map;
    b->index = index;
    b->x = (a->x0 - b->x0) << 3;
    b->y = ((a->y0 - b->y0) << 3) - 8;
}

// 0x020eb1a4
void Warp_SetMineEntryIndex(int n) {
    Warp_Get(0x3a, 0)->index = n + 1;
}

}  // extern "C"
