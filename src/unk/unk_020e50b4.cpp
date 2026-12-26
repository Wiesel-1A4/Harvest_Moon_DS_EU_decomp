#include "game/GameData.h"
#include "game/ToolUseState.h"
#include "game/data_table.h"

extern "C" {

extern const u8 s_ToolTiles_Sickle[];
extern const u8 s_ToolTiles_Axe[];
extern const u8 s_HammerPowerByLevel[];
extern const u8 s_ToolTiles_Hoe[];
extern const u8 s_AxeStrength[];
extern const u8 s_ToolTiles_WateringCan[];
extern const u8 s_ToolTiles_Hammer[];
extern GameData *g_GameData;
extern char g_MapIcons[];
extern ToolActionState g_ToolAction;
extern u8 g_ToolUse_Start_0[];
void Building_AddStock(int a, int b);
void Field_Sow(int item, int x, int y, int kind, int level);
int Field_UseSickle(int item, int x, int y);
int Field_ClearHitFlags(int item);
void GameFlag_Set(int id);
int Sound_PlaySeq(int se, int a1);
void MapIcons_Spawn(void *mgr, int item, int kind, f32 x, f32 y);
void ToolUse_UpdateAxe(ToolUseState *self);
void ToolUse_UpdateHammer(ToolUseState *self);
void ToolUse_UpdateHoe(ToolUseState *self);
void ToolUse_UpdateSickle(ToolUseState *self);
void ToolAction_Water(ToolUseState *self);
BOOL ToolAction_HoeTile(ToolUseState *self, int item, int x, int y);
BOOL ToolAction_HammerTile(ToolUseState *self, int map, int x, int y, u8 d);
BOOL ToolAction_AxeTile(ToolUseState *self, int a, int b, int c, u8 d);
int MapArea_FindIndex35(fx32 x, fx32 y);
void MapShake_Update(MapShake *self, Map *map);
void Maker_PutItems(int obj, int kind, int level);
int Maker_Remove(u32 index);
void _fflt(void);

// 0x020e50b4
void ToolUse_Start(ToolUseState *self, u8 kind) {
    self->unk0 = kind;
    self->count = 0;
    g_ToolAction.kind = 0x63;
    if (self->item >= 0x39 && self->item <= 0x40) {
        self->level = 0;
    }
    if (self->item == 0x35) {
        self->level = 0;
    }
    switch (self->unk0) {
    case 1:  /* do-nothing case: it moves the compare-tree split (switches.md [CT]) */
        break;
    case 0:
        g_ToolAction.kind = 0;
        self->timer = s_ToolTiles_Axe[self->level];
        return;
    case 2:
        g_ToolAction.kind = 2;
        self->timer = s_ToolTiles_Hammer[self->level];
        return;
    case 3: {
        g_ToolAction.kind = 3;
        self->timer = s_ToolTiles_Hoe[self->level];
        for (u8 i = 0; i < 5; i++) {
            g_ToolUse_Start_0[i] = 1;
        }
        return;
    }
    case 4:
        g_ToolAction.kind = 4;
        self->timer = s_ToolTiles_Sickle[self->level];
        return;
    case 5:
        g_ToolAction.kind = 5;
        self->timer = s_ToolTiles_WateringCan[self->level];
        return;
    case 8:
        g_ToolAction.kind = 4;
        self->timer = s_ToolTiles_Sickle[0];
        return;
    case 0xc7:
    case 0xc8:
    case 0xc9:
    case 0xca:
    case 0xcb:
    case 0xcc:
    case 0xcd:
    case 0xce:
    case 0xcf:
    case 0xd0:
    case 0xd1:
    case 0xd2:
    case 0xd3:
    case 0xd4:
    case 0xd5:
    case 0xd6:
    case 0xd7:
    case 0xd8:
    case 0xd9:
    case 0xda:
    case 0xdb:
    case 0xdc:
    case 0xdd:
    case 0xde:
    case 0xdf:
        if (self->unk0 >= 0xc7 && self->unk0 < 0xdb) {
            Field_Sow(self->item, self->x - 1, self->y - 1, self->unk0, g_GameData->item18.variant);
            Field_Sow(self->item, self->x, self->y - 1, self->unk0, g_GameData->item18.variant);
            Field_Sow(self->item, self->x + 1, self->y - 1, self->unk0, g_GameData->item18.variant);
            Field_Sow(self->item, self->x - 1, self->y, self->unk0, g_GameData->item18.variant);
            Field_Sow(self->item, self->x, self->y, self->unk0, g_GameData->item18.variant);
            Field_Sow(self->item, self->x + 1, self->y, self->unk0, g_GameData->item18.variant);
            Field_Sow(self->item, self->x - 1, self->y + 1, self->unk0, g_GameData->item18.variant);
            Field_Sow(self->item, self->x, self->y + 1, self->unk0, g_GameData->item18.variant);
            Field_Sow(self->item, self->x + 1, self->y + 1, self->unk0, g_GameData->item18.variant);
        } else {
            Field_Sow(self->item, self->x, self->y, self->unk0, g_GameData->item18.variant);
        }
        Sound_PlaySeq(0x93, 3);
        return;
    case 0xe0:
    case 0xe1:
    case 0xe2: {
        fx32 x;
        fx32 y;
        Sound_PlaySeq(0x93, 3);
        if (self->item != 0x35) {
            return;
        }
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
        if (obj == -1) {
            return;
        }
        Maker_PutItems(obj, self->unk0, g_GameData->item18.variant);
        return;
    }
    }
}

// 0x020e5568
BOOL ToolUse_Update(ToolUseState *self, Map *map) {
    if (self->timer == 0) {
        if (g_ToolAction.kind == 0) {
            Field_ClearHitFlags(self->item);
            if (!g_GameData->unk61EC[1].flag) {
                if (self->count == 0) {
                    return TRUE;
                }
                g_GameData->item1C.id = 0x18d;
                g_GameData->item1C.variant = 0;
                g_GameData->item1C.unk3 = self->count;
                switch (g_GameData->entityPos[0].dir) {
                case 0:
                    self->tileY--;
                    break;
                case 1:
                    self->tileX++;
                    break;
                case 2:
                    self->tileY++;
                    break;
                case 3:
                    self->tileX--;
                    break;
                }
                self->fxTileX = self->tileX << 12;
                self->fxTileY = self->tileY << 12;
            }
        }
        if (g_ToolAction.kind == 2) {
            if (!g_GameData->unk61EC[2].flag) {
                if (self->count == 0) {
                    return TRUE;
                }
                g_GameData->item1C.id = 0x18e;
                g_GameData->item1C.variant = 0;
                g_GameData->item1C.unk3 = self->count;
                switch (g_GameData->entityPos[0].dir) {
                case 0:
                    self->tileY--;
                    break;
                case 1:
                    self->tileX++;
                    break;
                case 2:
                    self->tileY++;
                    break;
                case 3:
                    self->tileX--;
                    break;
                }
                self->fxTileX = self->tileX << 12;
                self->fxTileY = self->tileY << 12;
            }
        }
        if (g_ToolAction.kind == 4) {
            if (!g_GameData->unk61EC[0].flag) {
                if (self->count == 0) {
                    return TRUE;
                }
                g_GameData->item1C.id = 0xf;
                g_GameData->item1C.variant = 1;
                g_GameData->item1C.unk3 = self->count;
                switch (g_GameData->entityPos[0].dir) {
                case 0:
                    self->tileY--;
                    break;
                case 1:
                    self->tileX++;
                    break;
                case 2:
                    self->tileY++;
                    break;
                case 3:
                    self->tileX--;
                    break;
                }
                self->fxTileX = self->tileX << 12;
                self->fxTileY = self->tileY << 12;
            }
        }
        return TRUE;
    }
    if (map != NULL) {
        MapShake_Update(&self->shake, map);
        self->map = map;
    } else {
        MapShake_Update(&self->shake, self->map);
    }
    switch (g_ToolAction.kind) {
    case 0:
        ToolUse_UpdateAxe(self);
        break;
    case 2:
        ToolUse_UpdateHammer(self);
        break;
    case 3:
        ToolUse_UpdateHoe(self);
        break;
    case 4:
        ToolUse_UpdateSickle(self);
        break;
    case 5:
        ToolAction_Water(self);
        break;
    default:
        return TRUE;
    }
    if (self->timer != 0) {
        self->timer--;
        return FALSE;
    }
    return FALSE;
}

// 0x020e58dc
/* Register order of the head (regalloc.md [RA]): the volatile `t` local creates the timer load before
   the table address; `tm` defined after the y store creates the subtraction before the 0x20 constant
   (the second, differently cast store keeps tm from being forward-substituted and costs no code). */
void ToolUse_UpdateAxe(ToolUseState *self) {
    if (self->level > 4) {
        u8 t = *(volatile u8 *)&self->timer;
        u8 full = s_ToolTiles_Axe[self->level];
        if (t == full) {
            g_ToolAction.w = 3;
            g_ToolAction.h = 3;
            g_ToolAction.x = self->x;
            g_ToolAction.y = self->y;
            int tm = full - 0x22;
            self->shake.amount = 0x20;
            self->shake.timer = tm;
            self->shake.timer = (s16)tm;
            self->shake.active = 1;
        }
        if (self->timer % 12 != 0) {
            return;
        }
        u8 i;
        u8 j;
        u8 w = g_ToolAction.w;
        self->x = g_ToolAction.x - w / 2u;
        for (i = 0; i < w; i++, self->x++, w = g_ToolAction.w) {
            if (i == 0 || i == w - 1) {
                u8 h = g_ToolAction.h;
                self->y = g_ToolAction.y - h / 2u;
                for (j = 0; j < h; j++, h = g_ToolAction.h) {
                    ToolAction_AxeTile(self, self->item, self->x, self->y, s_AxeStrength[self->level]);
                    self->y++;
                }
            } else {
                ToolAction_AxeTile(self, self->item, self->x, g_ToolAction.y - g_ToolAction.h / 2u, s_AxeStrength[self->level]);
                ToolAction_AxeTile(self, self->item, self->x, g_ToolAction.y + g_ToolAction.h / 2u, s_AxeStrength[self->level]);
            }
        }
        g_ToolAction.w += 2;
        g_ToolAction.h += 2;
        return;
    }
    switch (self->dir) {
    case 0:
        self->y--;
        break;
    case 1:
        self->x++;
        break;
    case 2:
        self->y++;
        break;
    case 3:
        self->x--;
        break;
    }
    ToolAction_AxeTile(self, self->item, self->x, self->y, s_AxeStrength[self->level]);
}

// 0x020e5b38
/* Kind-2 head: the same `t` / `tm` locals as in ToolUse_UpdateAxe (regalloc.md [RA]). */
void ToolUse_UpdateHammer(ToolUseState *self) {
// a
    u8 i;
    u8 j;
    if (self->item == 0x35) {
        fx32 x;
        fx32 y;
        Sound_PlaySeq(self->level + 0x7d, 3);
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
        case 4:
            x = self->x << 12;
            y = self->y << 12;
            break;
        }
        int obj = MapArea_FindIndex35(x, y);
        if (obj == -1) {
            return;
        }
        Maker_Remove(obj);
        return;
    }
    if (self->level > 5) {
        u8 t = *(volatile u8 *)&self->timer;
        u8 full = s_ToolTiles_Hammer[self->level];
        if (t == full) {
            g_ToolAction.w2 = 3;
            g_ToolAction.h2 = 3;
            g_ToolAction.x2 = self->x;
            g_ToolAction.y2 = self->y;
            int tm = full - 0x22;
            self->shake.amount = 0x20;
            self->shake.timer = tm;
            self->shake.timer = (s16)tm;
            self->shake.active = 1;
        }
        if (self->timer % 12 != 0) {
            return;
        }
        u8 w = g_ToolAction.w2;
        self->x = g_ToolAction.x2 - w / 2u;
        for (i = 0; i < w; i++, self->x++, w = g_ToolAction.w2) {
            if (i == 0 || i == w - 1) {
                u8 h = g_ToolAction.h2;
                self->y = g_ToolAction.y2 - h / 2u;
                for (j = 0; j < h; j++, h = g_ToolAction.h2) {
                    ToolAction_HammerTile(self, self->item, self->x, self->y, s_HammerPowerByLevel[self->level]);
                    self->y++;
                }
            } else {
                ToolAction_HammerTile(self, self->item, self->x, g_ToolAction.y2 - g_ToolAction.h2 / 2u, s_HammerPowerByLevel[self->level]);
                ToolAction_HammerTile(self, self->item, self->x, g_ToolAction.y2 + g_ToolAction.h2 / 2u, s_HammerPowerByLevel[self->level]);
            }
        }
        g_ToolAction.w2 += 2;
        g_ToolAction.h2 += 2;
        return;
    }
    switch (self->dir) {
    case 0: {
        if (self->level < 5) {
            self->y--;
            ToolAction_HammerTile(self, self->item, self->x, self->y, s_HammerPowerByLevel[self->level]);
            return;
        }
        if (self->timer == s_ToolTiles_Hammer[self->level]) {
            g_ToolAction.dir[0].w = 1;
            g_ToolAction.dir[0].h = 1;
            g_ToolAction.dir[0].x = self->x;
            g_ToolAction.dir[0].y = self->y;
            self->shake.amount = 0x18;
            self->shake.timer = 0x40;
            self->shake.active = 1;
        }
        if (self->timer % 12 != 0) {
            return;
        }
        u8 w = g_ToolAction.dir[0].w;
        self->x = g_ToolAction.dir[0].x - w / 2u;
        for (i = 0; i < w; i++, self->x++, w = g_ToolAction.dir[0].w) {
            if (i == 0 || i == w - 1) {
                u8 h = g_ToolAction.dir[0].h;
                self->y = g_ToolAction.dir[0].y - h;
                for (j = 0; j < h; j++, h = g_ToolAction.dir[0].h) {
                    ToolAction_HammerTile(self, self->item, self->x, self->y, s_HammerPowerByLevel[self->level]);
                    self->y++;
                }
            } else {
                ToolAction_HammerTile(self, self->item, self->x, g_ToolAction.dir[0].y - g_ToolAction.dir[0].h, s_HammerPowerByLevel[self->level]);
            }
        }
        if (w < 9) {
            g_ToolAction.dir[0].w += 2;
        }
        g_ToolAction.dir[0].h += 1;
        return;
    }
    case 1: {
        if (self->level < 5) {
            self->x++;
            ToolAction_HammerTile(self, self->item, self->x, self->y, s_HammerPowerByLevel[self->level]);
            return;
        }
        if (self->timer == s_ToolTiles_Hammer[self->level]) {
            g_ToolAction.dir[1].w = 1;
            g_ToolAction.dir[1].h = 1;
            g_ToolAction.dir[1].x = self->x;
            g_ToolAction.dir[1].y = self->y;
            self->shake.amount = 0x18;
            self->shake.timer = 0x40;
            self->shake.active = 1;
        }
        if (self->timer % 12 != 0) {
            return;
        }
        u8 h = g_ToolAction.dir[1].h;
        self->y = g_ToolAction.dir[1].y - h / 2u;
        for (j = 0; j < h; j++, self->y++, h = g_ToolAction.dir[1].h) {
            if (j == 0 || j == h - 1) {
                u8 w = g_ToolAction.dir[1].w;
                self->x = g_ToolAction.dir[1].x + w;
                for (i = 0; i < w; i++, w = g_ToolAction.dir[1].w) {
                    ToolAction_HammerTile(self, self->item, self->x, self->y, s_HammerPowerByLevel[self->level]);
                    self->x--;
                }
            } else {
                ToolAction_HammerTile(self, self->item, g_ToolAction.dir[1].x + g_ToolAction.dir[1].w, self->y, s_HammerPowerByLevel[self->level]);
            }
        }
        g_ToolAction.dir[1].w += 1;
        if (h >= 9) {
            return;
        }
        g_ToolAction.dir[1].h += 2;
        return;
    }
    case 2: {
        if (self->level < 5) {
            self->y++;
            ToolAction_HammerTile(self, self->item, self->x, self->y, s_HammerPowerByLevel[self->level]);
            return;
        }
        if (self->timer == s_ToolTiles_Hammer[self->level]) {
            g_ToolAction.dir[2].w = 1;
            g_ToolAction.dir[2].h = 1;
            g_ToolAction.dir[2].x = self->x;
            g_ToolAction.dir[2].y = self->y;
            self->shake.amount = 0x18;
            self->shake.timer = 0x40;
            self->shake.active = 1;
        }
        if (self->timer % 12 != 0) {
            return;
        }
        u8 w = g_ToolAction.dir[2].w;
        self->x = g_ToolAction.dir[2].x - w / 2u;
        for (i = 0; i < w; i++, self->x++, w = g_ToolAction.dir[2].w) {
            if (i == 0 || i == w - 1) {
                u8 h = g_ToolAction.dir[2].h;
                self->y = g_ToolAction.dir[2].y + h;
                for (j = 0; j < h; j++, h = g_ToolAction.dir[2].h) {
                    ToolAction_HammerTile(self, self->item, self->x, self->y, s_HammerPowerByLevel[self->level]);
                    self->y--;
                }
            } else {
                ToolAction_HammerTile(self, self->item, self->x, g_ToolAction.dir[2].y + g_ToolAction.dir[2].h, s_HammerPowerByLevel[self->level]);
            }
        }
        if (w < 9) {
            g_ToolAction.dir[2].w += 2;
        }
        g_ToolAction.dir[2].h += 1;
        return;
    }
    case 3: {
        if (self->level < 5) {
            self->x--;
            ToolAction_HammerTile(self, self->item, self->x, self->y, s_HammerPowerByLevel[self->level]);
            return;
        }
        if (self->timer == s_ToolTiles_Hammer[self->level]) {
            g_ToolAction.dir[3].w = 1;
            g_ToolAction.dir[3].h = 1;
            g_ToolAction.dir[3].x = self->x;
            g_ToolAction.dir[3].y = self->y;
            self->shake.amount = 0x18;
            self->shake.timer = 0x40;
            self->shake.active = 1;
        }
        if (self->timer % 12 != 0) {
            return;
        }
        u8 h = g_ToolAction.dir[3].h;
        self->y = g_ToolAction.dir[3].y - h / 2u;
        for (j = 0; j < h; j++, self->y++, h = g_ToolAction.dir[3].h) {
            if (j == 0 || j == h - 1) {
                u8 w = g_ToolAction.dir[3].w;
                self->x = g_ToolAction.dir[3].x - w;
                for (i = 0; i < w; i++, w = g_ToolAction.dir[3].w) {
                    ToolAction_HammerTile(self, self->item, self->x, self->y, s_HammerPowerByLevel[self->level]);
                    self->x++;
                }
            } else {
                ToolAction_HammerTile(self, self->item, g_ToolAction.dir[3].x - g_ToolAction.dir[3].w, self->y, s_HammerPowerByLevel[self->level]);
            }
        }
        g_ToolAction.dir[3].w += 1;
        if (h >= 9) {
            return;
        }
        g_ToolAction.dir[3].h += 2;
        return;
    }
    }
    ToolAction_HammerTile(self, *(volatile int *)&self->item, self->x, self->y, s_HammerPowerByLevel[self->level]);
}

#define FIELD_LANE(k, x, y)                                       \
    if (g_ToolUse_Start_0[k]) {                                       \
        if (!ToolAction_HoeTile(self, self->item, x, y)) {             \
            g_ToolUse_Start_0[k] = 0;                                 \
        } else {                                                  \
            GameFlag_Set(0x76b);                                 \
        }                                                         \
    }

// 0x020e652c
void ToolUse_UpdateHoe(ToolUseState *self) {
    switch (self->dir) {
    case 0:
        self->y--;
        FIELD_LANE(0, self->x, self->y);
        if (self->level >= 5) {
            FIELD_LANE(1, self->x + 1, self->y);
            FIELD_LANE(2, self->x - 1, self->y);
        }
        if (self->level >= 6) {
            FIELD_LANE(3, self->x + 2, self->y);
            FIELD_LANE(4, self->x - 2, self->y);
        }
        break;
    case 1:
        self->x++;
        FIELD_LANE(0, self->x, self->y);
        if (self->level >= 5) {
            FIELD_LANE(1, self->x, self->y + 1);
            FIELD_LANE(2, self->x, self->y - 1);
        }
        if (self->level >= 6) {
            FIELD_LANE(3, self->x, self->y + 2);
            FIELD_LANE(4, self->x, self->y - 2);
        }
        break;
    case 2:
        self->y++;
        FIELD_LANE(0, self->x, self->y);
        if (self->level >= 5) {
            FIELD_LANE(1, self->x + 1, self->y);
            FIELD_LANE(2, self->x - 1, self->y);
        }
        if (self->level >= 6) {
            FIELD_LANE(3, self->x + 2, self->y);
            FIELD_LANE(4, self->x - 2, self->y);
        }
        break;
    case 3:
        self->x--;
        FIELD_LANE(0, self->x, self->y);
        if (self->level >= 5) {
            FIELD_LANE(1, self->x, self->y + 1);
            FIELD_LANE(2, self->x, self->y - 1);
        }
        if (self->level >= 6) {
            FIELD_LANE(3, self->x, self->y + 2);
            FIELD_LANE(4, self->x, self->y - 2);
        }
        break;
    default:
        if (!ToolAction_HoeTile(self, self->item, self->x, self->y)) {
            g_ToolUse_Start_0[0] = 0;
        } else {
            GameFlag_Set(0x76b);
        }
        break;
    }
}

#define FIELD_DIG_EFFECT(r, X, Y)                                              \
    {                                                                          \
        f32 fx = (f32)(X);                                                     \
        f32 fy = (f32)(Y);                                                     \
        MapIcons_Spawn(g_MapIcons, self->item, r, fx, fy);                   \
    }                                                                          \
    if (r == 3 && g_GameData->item1C.id == -1) {                            \
        if (!g_GameData->unk61EC[0].flag) {                                 \
            self->count++;                                                     \
            if (self->count > 99) {                                            \
                self->count = 99;                                              \
            }                                                                  \
        } else {                                                               \
            Building_AddStock(3, 1);                                               \
        }                                                                      \
    }

// 0x020e6b60
void ToolUse_UpdateSickle(ToolUseState *self) {
    int r;
    if (self->level <= 1) {
        switch (self->dir) {
        case 0:
            self->x++;
            Sound_PlaySeq(self->level + 0x6f, 3);
            r = Field_UseSickle(self->item, self->x - (self->level + 1), self->y - 1);
            if (r == 0x19) {
                return;
            }
            GameFlag_Set(0x76b);
            FIELD_DIG_EFFECT(r, ((self->x - (self->level + 1)) << 12) + 0x800, self->y << 12);
            break;
        case 1:
            self->y++;
            Sound_PlaySeq(self->level + 0x6f, 3);
            r = Field_UseSickle(self->item, self->x + 1, self->y - (self->level + 1));
            if (r == 0x19) {
                return;
            }
            GameFlag_Set(0x76b);
            FIELD_DIG_EFFECT(r, (self->x << 12) + 0x1800, ((self->y - (self->level + 1)) << 12) + 0x1000);
            break;
        case 2:
            self->x--;
            Sound_PlaySeq(self->level + 0x6f, 3);
            r = Field_UseSickle(self->item, self->x + (self->level + 1), self->y + 1);
            if (r == 0x19) {
                return;
            }
            GameFlag_Set(0x76b);
            FIELD_DIG_EFFECT(r, ((self->x + (self->level + 1)) << 12) + 0x800, (self->y << 12) + 0x2000);
            break;
        case 3:
            self->y--;
            Sound_PlaySeq(self->level + 0x6f, 3);
            r = Field_UseSickle(self->item, self->x - 1, self->y + (self->level + 1));
            if (r == 0x19) {
                return;
            }
            GameFlag_Set(0x76b);
            FIELD_DIG_EFFECT(r, (self->x << 12) - 0x800, ((self->y + (self->level + 1)) << 12) + 0x1000);
            break;
        default:
            Sound_PlaySeq(self->level + 0x6f, 3);
            r = Field_UseSickle(self->item, self->x, self->y);
            if (r == 0x19) {
                return;
            }
            GameFlag_Set(0x76b);
            FIELD_DIG_EFFECT(r, (self->x << 12) + 0x800, (self->y << 12) + 0x1000);
            break;
        }
        return;
    }
    if (self->timer == s_ToolTiles_Sickle[self->level]) {
        g_ToolAction.lenY = 1;
        g_ToolAction.lenX = 1;
        g_ToolAction.stepY = 0;
        g_ToolAction.stepX = 0;
        switch (self->dir) {
        case 0:
            g_ToolAction.vertical = 0;
            g_ToolAction.incX = 1;
            g_ToolAction.incY = 0;
            break;
        case 1:
            g_ToolAction.vertical = 1;
            g_ToolAction.incX = 1;
            g_ToolAction.incY = 0;
            break;
        case 2:
            g_ToolAction.vertical = 0;
            g_ToolAction.incX = 0;
            g_ToolAction.incY = 1;
            break;
        case 3:
            g_ToolAction.vertical = 1;
            g_ToolAction.incX = 0;
            g_ToolAction.incY = 0;
            break;
        case 4:
            g_ToolAction.vertical = 1;
            g_ToolAction.incX = 0;
            g_ToolAction.incY = 0;
            break;
        }
    }
    Sound_PlaySeq(self->level + 0x6f, 3);
    r = Field_UseSickle(self->item, self->x, self->y);
    if (r != 0x19) {
        GameFlag_Set(0x76b);
        FIELD_DIG_EFFECT(r, (self->x << 12) + 0x800, (self->y << 12) + 0x1000);
    }
    if (g_ToolAction.vertical == 0) {
        if (g_ToolAction.incX == 0) {
            self->x--;
            if (++g_ToolAction.stepX != g_ToolAction.lenX) {
                return;
            }
            g_ToolAction.stepX = 0;
            g_ToolAction.lenX++;
            g_ToolAction.vertical = 1;
            g_ToolAction.incX = 1;
        } else {
            self->x++;
            if (++g_ToolAction.stepX != g_ToolAction.lenX) {
                return;
            }
            g_ToolAction.stepX = 0;
            g_ToolAction.lenX++;
            g_ToolAction.vertical = 1;
            g_ToolAction.incX = 0;
        }
    } else {
        if (g_ToolAction.incY == 0) {
            self->y--;
            if (++g_ToolAction.stepY != g_ToolAction.lenY) {
                return;
            }
            g_ToolAction.stepY = 0;
            g_ToolAction.lenY++;
            g_ToolAction.vertical = 0;
            g_ToolAction.incY = 1;
        } else {
            self->y++;
            if (++g_ToolAction.stepY != g_ToolAction.lenY) {
                return;
            }
            g_ToolAction.stepY = 0;
            g_ToolAction.lenY++;
            g_ToolAction.vertical = 0;
            g_ToolAction.incY = 0;
        }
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
// All seven are indexed by the tool level (0..6). s_ToolTiles_*: value ToolAction::timer starts
// with; HammerPower / AxeStrength: passed to ToolAction_HammerTile / AxeTile.
extern const U8Table<8> s_ToolTiles_Sickle = { {
      1,   3,   6,   9,  25,  81, 225,   0,
} };
extern const U8Table<8> s_ToolTiles_Axe = { {
      1,   1,   1,   1,   1, 128, 128,   0,
} };
extern const U8Table<8> s_HammerPowerByLevel = { {
    1, 2, 3, 4, 5, 8, 9, 0,
} };
extern const U8Table<8> s_ToolTiles_Hoe = { {
     1,  2,  3,  4,  6, 12, 18,  0,
} };
extern const U8Table<8> s_AxeStrength = { {
     1,  2,  3,  4,  8, 10, 10,  0,
} };
extern const U8Table<8> s_ToolTiles_WateringCan = { {
    1, 1, 1, 1, 1, 1, 1, 0,
} };
extern const U8Table<8> s_ToolTiles_Hammer = { {
      1,   1,   1,   1,   1, 116, 128,   0,
} };
u32 g_ToolAction[20];
u32 g_ToolUse_Start_0[2];
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
