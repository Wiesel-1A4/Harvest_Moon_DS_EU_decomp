#ifndef GAME_UNK020E5568_H
#define GAME_UNK020E5568_H

#include "types.h"
#include "game/map.h"

/*
 * Field action state passed to ToolUse_Update (src/unk/unk_020e50b4.cpp) and its per-kind
 * handlers ToolUse_UpdateAxe / ToolUse_UpdateHammer / ToolUse_UpdateHoe / ToolUse_UpdateSickle / ToolAction_Water
 * (kind byte g_ToolAction). Probably the use of a tool on the tile in front of the player:
 * the result item lands in GameData::item1C and its position in unk1C/unk20.
 */
struct ToolUseState {
    u8 unk0;         /* 0x00 */
    u8 level;        /* 0x01: sound effects 0x76 + level / 0x84 + level */
    u8 timer;        /* 0x02: counts down */
    u8 dir;         /* 0x03: direction 0..3 (y-1, x+1, y+1, x-1) */
    int x;           /* 0x04: current target tile (ToolAction_AxeTile) */
    int y;           /* 0x08 */
    int tileX;       /* 0x0C */
    int tileY;       /* 0x10 */
    u8 unk14[4];     /* 0x14 */
    int item;        /* 0x18 */
    fx32 fxTileX;      /* 0x1C: tileX << 12 */
    fx32 fxTileY;      /* 0x20: tileY << 12 */
    Map *map;        /* 0x24: shaken map (MapShake_Update), kept from the last call of ToolUse_Update */
    MapShake shake;  /* 0x28 */
    u8 unk2C;        /* 0x2C */
    u8 count;        /* 0x2D: 0..99 */
};

typedef char __check_Unk020e5568_count[((unsigned long)&((ToolUseState *)0)->count == 0x2D) ? 1 : -1];
typedef char __check_Unk020e5568_y[((unsigned long)&((ToolUseState *)0)->y == 0x08) ? 1 : -1];

/*
 * g_ToolAction: kind of the current field action (selects the handler of ToolUse_Update) and
 * the rectangle of a charged action (ToolUse_UpdateAxe: grows by 2 every 12 frames around x, y).
 */
struct ToolActionRect {
    u8 w;            /* 0x0 */
    u8 h;            /* 0x1 */
    u8 unk2[2];      /* 0x2 */
    int x;           /* 0x4 */
    int y;           /* 0x8 */
};

struct ToolActionState {
    u8 kind;         /* 0x0 */
    u8 w;            /* 0x1 */
    u8 h;            /* 0x2 */
    u8 unk3;         /* 0x3 */
    int x;           /* 0x4 */
    int y;           /* 0x8 */
    u8 w2;           /* 0x0C: second rectangle (ToolUse_UpdateHammer, same growth as w/h/x/y) */
    u8 h2;           /* 0x0D */
    u8 unkE[2];      /* 0x0E */
    int x2;          /* 0x10 */
    int y2;          /* 0x14 */
    /* 0x18..0x47: the four directional rectangles of ToolUse_UpdateHammer (unk3 = 0..3, level 5) */
    ToolActionRect dir[4];  /* 0x18 */
    /* 0x48..0x4E: spiral walk of ToolUse_UpdateSickle (level > 1): runs of lenX / lenY tiles, growing by 1 */
    u8 lenY;         /* 0x48 */
    u8 lenX;         /* 0x49 */
    u8 stepY;        /* 0x4A */
    u8 stepX;        /* 0x4B */
    u8 vertical;     /* 0x4C: 1 = walking along y */
    u8 incX;         /* 0x4D: 1 = x++, 0 = x-- */
    u8 incY;         /* 0x4E: 1 = y++, 0 = y-- */
};

typedef char __check_Unk022ba210_y[((unsigned long)&((ToolActionState *)0)->y == 0x08) ? 1 : -1];
typedef char __check_Unk022ba210_incY[((unsigned long)&((ToolActionState *)0)->incY == 0x4E) ? 1 : -1];

#endif
