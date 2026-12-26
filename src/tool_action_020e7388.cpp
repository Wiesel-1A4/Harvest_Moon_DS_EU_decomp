#include "game/GameData.h"
#include "game/ToolUseState.h"
#include "game/data_table.h"

extern "C" {

extern const u8 s_HammerPowerByLevel[];
extern const u8 s_WateringCanSize[];
extern const u8 s_WaterWidth[];
extern const u8 s_WaterDepth[];
extern GameData *g_GameData;
void Building_AddStock(int a, int b);
BOOL Field_UseHoe(int map, int x, int y);
void Field_Water(int item, int x, int y, int a);
int Field_UseHammer(int a, int b, int c, u8 d, int e);
int Field_UseAxe(int a, int b, int c, u8 d, int e);
void GameFlag_Set(int id);
int GameFlags_GetField(int id);
void GameFlags_SetField(int id, int value);
void Sound_PlaySeq(int se, int arg);
int MapArea_FindIndex35(fx32 x, fx32 y);
s8 MapArea_GetIdMap67(int map, int x, int y);
void Map_RemoveObstacle(Map *self, int index);
void Maker_Water(int obj);
Item Mine_TakeCellItem(int map, int x, int y);
Item Mine_DigBuriedItem(int id, int x, int y);

// 0x020e7388
void ToolAction_Water(ToolUseState *self) {
    u8 i;
    u8 j;
    if (self->item == 0x35) {
        fx32 x;
        fx32 y;
        switch (self->dir) {
        case 0:
            x = self->x << 12;
            y = (self->y - 1) << 12;
            break;
        case 1:
            x = (self->x + 1) << 12;
            y = self->y << 12;
            break;
        case 2:
            x = self->x << 12;
            y = (self->y + 1) << 12;
            break;
        case 3:
            x = (self->x - 1) << 12;
            y = self->y << 12;
            break;
        }
        int obj = MapArea_FindIndex35(x, y);
        if (obj != -1) {
            Maker_Water(obj);
        }
        if (g_GameData->item18.variant <= 4) {
            g_GameData->sub7420.unk2--;
            return;
        }
        g_GameData->sub7420.unk3--;
        return;
    }
    switch (self->dir) {
    case 0:
        self->x -= s_WaterWidth[self->level] / 2u;
        self->y -= 1;
        for (j = 0; j < s_WaterDepth[self->level]; j++) {
            for (i = 0; i < s_WaterWidth[self->level]; i++) {
                Field_Water(self->item, self->x + i, self->y - j, 0);
                if (g_GameData->item18.variant <= 4) {
                    Unk7420 *s = &g_GameData->sub7420;
                    if (--s->unk2 == 0) {
                        return;
                    }
                } else {
                    Unk7420 *s = &g_GameData->sub7420;
                    if (--s->unk3 == 0) {
                        return;
                    }
                }
            }
        }
        break;
    case 1:
        self->y -= s_WaterWidth[self->level] / 2u;
        self->x += 1;
        for (j = 0; j < s_WaterDepth[self->level]; j++) {
            for (i = 0; i < s_WaterWidth[self->level]; i++) {
                Field_Water(self->item, self->x + j, self->y + i, 0);
                if (g_GameData->item18.variant <= 4) {
                    Unk7420 *s = &g_GameData->sub7420;
                    if (--s->unk2 == 0) {
                        return;
                    }
                } else {
                    Unk7420 *s = &g_GameData->sub7420;
                    if (--s->unk3 == 0) {
                        return;
                    }
                }
            }
        }
        break;
    case 2:
        self->x += s_WaterWidth[self->level] / 2u;
        self->y += 1;
        for (j = 0; j < s_WaterDepth[self->level]; j++) {
            for (i = 0; i < s_WaterWidth[self->level]; i++) {
                Field_Water(self->item, self->x - i, self->y + j, 0);
                if (g_GameData->item18.variant <= 4) {
                    Unk7420 *s = &g_GameData->sub7420;
                    if (--s->unk2 == 0) {
                        return;
                    }
                } else {
                    Unk7420 *s = &g_GameData->sub7420;
                    if (--s->unk3 == 0) {
                        return;
                    }
                }
            }
        }
        break;
    case 3:
        self->y += s_WaterWidth[self->level] / 2u;
        self->x -= 1;
        for (j = 0; j < s_WaterDepth[self->level]; j++) {
            for (i = 0; i < s_WaterWidth[self->level]; i++) {
                Field_Water(self->item, self->x - j, self->y - i, 0);
                if (g_GameData->item18.variant <= 4) {
                    Unk7420 *s = &g_GameData->sub7420;
                    if (--s->unk2 == 0) {
                        return;
                    }
                } else {
                    Unk7420 *s = &g_GameData->sub7420;
                    if (--s->unk3 == 0) {
                        return;
                    }
                }
            }
        }
        break;
    default:
        if (g_GameData->item18.variant <= 4) {
            if (g_GameData->sub7420.unk2 == 0) {
                return;
            }
            Field_Water(*(volatile int *)&self->item, self->x, self->y, 0);
        } else {
            if (g_GameData->sub7420.unk3 == 0) {
                return;
            }
            Field_Water(*(volatile int *)&self->item, self->x, self->y, 0);
        }
        break;
    }
}

// 0x020e7880
void WateringCan_Fill(ToolUseState *self, int level) {
    if (level <= 4) {
        g_GameData->sub7420.unk2 = s_WateringCanSize[level];
    } else {
        g_GameData->sub7420.unk3 = s_WateringCanSize[level];
    }
}

// 0x020e78c8
BOOL ToolAction_HoeTile(ToolUseState *self, int map, int x, int y) {
    Sound_PlaySeq(self->level + 0x76, 3);
    if (map >= 0x39 && map < 0x41) {
        Item item(Mine_TakeCellItem(map, x, y));
        u16 hi = *(u16 *)&item.variant;
        if (item.id != -1 && g_GameData->item1C.id == -1) {
            g_GameData->item1C.id = item.id;
            g_GameData->item1C.variant = hi;
            g_GameData->item1C.unk3 = 1;
            self->fxTileX = x << 12;
            self->fxTileY = y << 12;
        }
        return item.id != -1;
    }
    return Field_UseHoe(map, x, y);
}

// 0x020e79b0
BOOL ToolAction_HammerTile(ToolUseState *self, int map, int x, int y, u8 d) {
    Sound_PlaySeq(self->level + 0x7d, 3);
    if (map >= 0x39 && map < 0x41) {
        Item item(Mine_DigBuriedItem(map, x, y));
        u16 hi = *(u16 *)&item.variant;
        if (item.id != -1 && g_GameData->item1C.id == -1) {
            g_GameData->item1C.id = item.id;
            g_GameData->item1C.variant = hi;
            g_GameData->item1C.unk3 = 1;
            self->fxTileX = x << 12;
            self->fxTileY = y << 12;
        }
        return item.id != -1;
    }
    int n = Field_UseHammer(map, x, y, d, 0);
    if (n != -1 && g_GameData->item1C.id == -1) {
        if (!g_GameData->unk61EC[2].flag) {
            self->count += n;
            if (self->count > 99) {
                self->count = 99;
            }
        } else {
            Building_AddStock(1, (s16)n);
        }
        GameFlag_Set(0x76b);
        return TRUE;
    }
    if (self->item == 6 || self->item == 7) {
        s8 obj = MapArea_GetIdMap67(self->item, x << 12, y << 12);
        int add = 0;
        if (obj != -1) {
            int hp = GameFlags_GetField(obj);
            if (hp > 0) {
                switch (obj) {
                case 0:
                case 1: {
                    add = 2;
                    u8 power = s_HammerPowerByLevel[self->level];
                    if (power > 1) {
                        hp -= power - 1;
                    }
                    break;
                }
                case 3:
                case 4:
                case 5: {
                    add = 3;
                    u8 power = s_HammerPowerByLevel[self->level];
                    if (power > 2) {
                        hp -= power - 2;
                    }
                    break;
                }
                case 2:
                case 6:
                case 7:
                case 8:
                case 9: {
                    add = 6;
                    u8 power = s_HammerPowerByLevel[self->level];
                    if (power > 7) {
                        hp -= power - 7;
                    }
                    break;
                }
                }
                if (hp <= 0) {
                    if (self->map != NULL) {
                        Map_RemoveObstacle(self->map, obj);
                    }
                    GameFlags_SetField(obj, 0);
                    if (g_GameData->item1C.id == -1) {
                        if (!g_GameData->unk61EC[2].flag) {
                            self->count += add;
                            if (self->count > 99) {
                                self->count = 99;
                            }
                        } else {
                            Building_AddStock(1, (s16)add);
                        }
                        GameFlag_Set(0x76b);
                        return TRUE;
                    }
                } else {
                    GameFlags_SetField(obj, hp);
                }
            }
        }
    }
    return FALSE;
}

// 0x020e7c98
BOOL ToolAction_AxeTile(ToolUseState *self, int a, int b, int c, u8 d) {
    int n = Field_UseAxe(a, b, c, d, 0);
    Sound_PlaySeq(self->level + 0x84, 3);
    if (n != -1 && g_GameData->item1C.id == -1) {
        if (!g_GameData->unk61EC[1].flag) {
            self->count += n;
            if (self->count > 99) {
                self->count = 99;
            }
        } else {
            Building_AddStock(0, (s16)n);
        }
        GameFlag_Set(0x76b);
        return TRUE;
    }
    return FALSE;
}

// 0x020e7d54
void WateringCan_ClampWater(void) {
    {
        Unk7420 *s = &g_GameData->sub7420;
        u8 max = s_WateringCanSize[g_GameData->item18.variant];
        if (s->unk2 > max) s->unk2 = max;
    }
    {
        Unk7420 *s = &g_GameData->sub7420;
        u8 max = s_WateringCanSize[g_GameData->item18.variant];
        if (s->unk3 > max) s->unk3 = max;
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
// by watering can level: capacity, then width and depth of the watered area in tiles
extern const U8Table<8> s_WateringCanSize = { {
     30,  45,  60,  90, 150, 255, 255, 255,
} };
extern const U8Table<8> s_WaterWidth = { {
     1,  3,  3,  3,  5, 13, 21,  0,
} };
extern const U8Table<8> s_WaterDepth = { {
     1,  1,  2,  3,  3,  6, 12,  0,
} };
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
