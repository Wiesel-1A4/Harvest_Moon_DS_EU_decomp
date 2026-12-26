#include "game/GameData.h"
#include "game/map.h"
#include "game/maker.h"

extern "C" {

extern const MakerInfo s_MushroomTypes[];
extern const MakerPos s_MushroomWoodPos[];
extern GameData *g_GameData;
extern char g_MapIcons[];
extern Map *g_MakerMap;
void _ZdaPv(void *p);
int Rand_Next32(void);
int Rand_UpTo(int n);
void MapIcons_Spawn(void *mgr, int map, int kind, f32 x, f32 y);
void Map_ClearCells(Map *self, u16 *dst, u32 w, u32 h);
void Map_PutPatch(Map *self, int x, int y, int patch);
void Map_ErasePatch(Map *self, int x, int y, int patch);
u16 *Map_GetCell(Map *self, int layer, int x, int y);
void Maker_ClearAll(void);
MakerRec *Maker_Get(int index);
MakerRec *Maker_GetWithPos(int index, int *x, int *y);

// 0x020f2080
void MapObj68_Free(MapObj68 *self) {
    _ZdaPv(self->data);
    self->data = NULL;
    self->released = 1;
}

// 0x020f20a4
void Maker_Reset(void) {
    Maker_ClearAll();
}

// 0x020f20b0
void Maker_DetachMap(void) {
    g_MakerMap = NULL;
}

// 0x020f20c4
void Maker_AttachMap(Map *map) {
    g_MakerMap = map;
}

// 0x020f20d4
void Maker_ClearAll(void) {
    MakerRec *m = (MakerRec *)g_GameData->makers;
    for (int i = 0; i < 6; i++) {
        m->used = 0;
        m->unk1 = 0;
        m->unk2 = 0;
        m->active = 0;
        m->type = 0;
        m->count = 0;
        m->timer = 0;
        m->stage = 0;
        m->productsLeft = 0;
        m->ready = 0;
        m->bonus = 0;
        m++;
    }
}

// 0x020f2138
BOOL Maker_IsFree(int index) {
    int x, y;
    return Maker_GetWithPos(index, &x, &y)->used == 0;
}

// 0x020f2168
BOOL Maker_Place(u32 index) {
    int x, y;
    MakerRec *m = Maker_GetWithPos(index, &x, &y);
    if (m->used) {
        return FALSE;
    }
    m->used = 1;
    m->unk1 = 0;
    m->unk2 = 0;
    Map_PutPatch(g_MakerMap, x + 1, y + 1, (index % 3) * 2);
    return TRUE;
}

// 0x020f21f8
BOOL Maker_PutItems(int index, int item, u32 count) {
    int x, y;
    MakerRec *m = Maker_GetWithPos(index, &x, &y);
    if (!m->used || m->unk2) {
        return FALSE;
    }
    u32 type = item - 0xe0;
    if (m->active) {
        if (type != m->type || m->stage != 0) {
            return FALSE;
        }
        if (count != m->count || m->count >= 99) {
            return FALSE;
        }
        if (m->bonus) {
            return FALSE;
        }
        if (Rand_Next32() & 1) {
            m->bonus = 1;
            m->count = m->count + 1;
        }
        return FALSE;
    }
    const MakerInfo *info = &s_MushroomTypes[type];
    m->active = 1;
    m->type = type;
    m->count = count;
    m->timer = info->stageTime[0];
    m->stage = 0;
    m->productsLeft = info->products - 2 + Rand_UpTo(4);
    Map_PutPatch(g_MakerMap, x + 1, y + 1, 0x1102);
    return TRUE;
}

// 0x020f238c
BOOL Maker_Water(u32 index) {
    int x, y;
    MakerRec *m = Maker_GetWithPos(index, &x, &y);
    if (!m->used) {
        return FALSE;
    }
    m->unk1 = 1;
    Map_PutPatch(g_MakerMap, x + 1, y + 1, (index % 3) * 2 + 1);
    return FALSE;
}

// 0x020f2414
BOOL Maker_TakeProduct(u32 index, MakerProduct *out) {
    int x, y;
    MakerRec *m = Maker_GetWithPos(index, &x, &y);
    if (!m->active || !m->ready) {
        return FALSE;
    }
    m->ready = 0;
    int base = (m->type - 1) * 3 + 0xfc;
    out->id = base + m->stage;
    out->count = m->count;
    int px;
    if (m->type == 0) {
        px = x + 2;
    } else {
        px = x;
    }
    Map_ErasePatch(g_MakerMap, px, y, 0x110d);
    m->productsLeft = m->productsLeft - 1;
    if (m->productsLeft == 0) {
        m->active = 0;
        m->type = 0;
        m->count = 0;
        m->timer = 0;
        m->stage = 0;
        m->productsLeft = 0;
        m->ready = 0;
        m->bonus = 0;
        m->unk2 = 1;
    } else {
        m->stage = 2;
        m->timer = s_MushroomTypes[m->type].stageTime[5];
        Map_PutPatch(g_MakerMap, px, y, s_MushroomTypes[m->type].patch + 1);
    }
    return TRUE;
}

// 0x020f2590
int Maker_Remove(u32 index) {
    int x, y;
    MakerRec *m = Maker_GetWithPos(index, &x, &y);
    if (!m->used) {
        return -1;
    }
    m->used = 0;
    m->unk1 = 0;
    m->unk2 = 0;
    m->active = 0;
    m->type = 0;
    m->count = 0;
    m->timer = 0;
    m->stage = 0;
    m->productsLeft = 0;
    m->ready = 0;
    m->bonus = 0;
    MapIcons_Spawn(g_MapIcons, 0x35, 0xb, (x + 2) << 11, (y + 3) << 11);
    if (g_MakerMap != NULL) {
        Map_PutPatch(g_MakerMap, x + 1, y + 1, index % 3 + 6);
        Map *map = g_MakerMap;
        Map_ClearCells(map, Map_GetCell(map, 1, x, y), 4, 3);
    }
    return 0;
}

// 0x020f26b4
void Maker_DailyUpdate(void) {
    MakerRec *m = (MakerRec *)g_GameData->makers;
    for (int i = 0; i < 6; i++) {
        if (m->active && m->unk1 && m->stage < 5) {
            m->timer = m->timer - 1;
            if (m->timer == 0) {
                m->stage = m->stage + 1;
                m->timer = s_MushroomTypes[m->type].stageTime[m->stage];
                if (m->stage >= 3) {
                    m->ready = 1;
                }
            }
        }
        m->unk1 = 0;
        m++;
    }
}

/* The BOOL term in its own statement first: the `i % 3` smull chain is scheduled before the unk1 test (scheduling.md [DR3]). */
// 0x020f27a4
void Maker_DrawAll(Map *map) {
    MakerRec *m = (MakerRec *)g_GameData->makers;
    for (int i = 0; i < 6; i++) {
        int x = s_MushroomWoodPos[i].x;
        int y = s_MushroomWoodPos[i].y;
        if (m->used) {
            int b = !m->unk1 ? 0 : 1;
            int base = i % 3;
            base *= 2;
            base += b;
            Map_PutPatch(map, x + 1, y + 1, base);
            if (m->active) {
                int patch;
                if (m->stage == 0) {
                    x += 1;
                    y += 1;
                    patch = 0x1102;
                } else {
                    if (m->type == 0) {
                        x += 2;
                    }
                    patch = m->stage + s_MushroomTypes[m->type].patch - 1;
                }
                Map_PutPatch(map, x, y, patch);
            }
        }
        m++;
    }
}

// 0x020f28a4
BOOL Maker_HasReadyProduct(u32 type) {
    for (int i = 0; i < 6; i++) {
        MakerRec *m = Maker_Get(i);
        if (m->active && m->ready && type == m->type) {
            return TRUE;
        }
    }
    return FALSE;
}

// 0x020f28f8
MakerRec *Maker_Get(int index) {
    return &((MakerRec *)g_GameData->makers)[index];
}

// 0x020f2914
MakerRec *Maker_GetWithPos(int index, int *x, int *y) {
    *x = s_MushroomWoodPos[index].x;
    *y = s_MushroomWoodPos[index].y;
    return &((MakerRec *)g_GameData->makers)[index];
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
#pragma explicit_zero_data on
// by mushroom type 0..2
extern const MakerInfo s_MushroomTypes[] = {
    { 0x110D, { 5, 10, 20, 3, 3, 3 }, 50, 0 },
    { 0x1108, { 9, 20, 30, 5, 6, 5 }, 10, 0 },
    { 0x1103, { 3, 21, 18, 3, 4, 4 }, 30, 0 },
};
// tile positions of the mushroom woods (last entry unused)
extern const MakerPos s_MushroomWoodPos[] = {
    {  7,  7 },
    { 14,  7 },
    { 21,  7 },
    {  7, 13 },
    { 14, 13 },
    { 21, 13 },
    {  0,  0 },
};
u32 g_MakerMap[1];
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
