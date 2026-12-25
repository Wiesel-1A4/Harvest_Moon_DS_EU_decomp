#include "game/GameData.h"
#include "game/map.h"

/*
 * Map animations (MapAnimList, Map+0x104) and the Map constructor.
 *
 * MapAnim_Add(list, map, kind) adds the animation `kind` (0..0x34) of the definition table
 * data_0218be78: tile animations (frames copied from the map's anim block to BG VRAM),
 * patch animations (map patches drawn with Map_PutPatch) and palette animations.
 * Every node steps through a u16 script: low byte = frame, high byte = frames to show it;
 * commands 0xF1 = end (node removed), 0xF2 = restart, 0xF3 = sound effect (high byte).
 */

typedef BOOL (*MapAnimUpdate)(MapAnimNode *node);

/* Tile animation definition (MapAnim_AddTile). */
struct MapTileAnimDef {
    u32 frames;     /* 0x0: in 32-byte tiles from the anim block */
    u16 tile;       /* 0x4: destination tile in BG VRAM */
    u16 size;       /* 0x6: bytes per frame */
    u16 *script;    /* 0x8 */
};

/* Patch animation definition (MapAnim_AddPatch). */
struct MapPatchAnimDef {
    u8 x;           /* 0x0: in 8x8 tiles */
    u8 y;           /* 0x1 */
    u16 patch;      /* 0x2: first patch; frame n draws patch + n */
    u16 *script;    /* 0x4 */
};

/* Palette animation definition (MapAnim_AddPal). */
struct MapPalAnimDef {
    u32 frames;     /* 0x0: byte offset in the anim block */
    u8 size;        /* 0x4: bytes per frame */
    u8 enabled;     /* 0x5: 1 = copy the frames */
    u16 offset;     /* 0x6: in palette RAM */
    u16 *script;    /* 0x8 */
};

struct MapTileAnim : MapAnimNode {
    u8 *frames;     /* 0x08 */
    u8 *dst;        /* 0x0C */
    u16 *script;    /* 0x10 */
    u16 size;       /* 0x14 */
    s8 timer;       /* 0x16 */
    u8 pos;         /* 0x17: script position */
};

struct MapPatchAnim : MapAnimNode {
    Map *map;       /* 0x08 */
    u16 *script;    /* 0x0C */
    u8 x;           /* 0x10 */
    u8 y;           /* 0x11 */
    u16 patch;      /* 0x12 */
    s8 timer;       /* 0x14 */
    u8 pos;         /* 0x15 */
    u8 unk16[2];    /* 0x16 */
};

struct MapPalAnim : MapAnimNode {
    u8 *frames;     /* 0x08 */
    u16 *script;    /* 0x0C */
    u16 size;       /* 0x10 */
    s8 timer;       /* 0x12 */
    u8 pos;         /* 0x13 */
    u8 mainScreen;  /* 0x14 */
    u8 enabled;     /* 0x15 */
    u16 offset;     /* 0x16 */
};

typedef char __check_MapTileAnim_size[(sizeof(MapTileAnim) == 0x18) ? 1 : -1];
typedef char __check_MapPatchAnim_size[(sizeof(MapPatchAnim) == 0x18) ? 1 : -1];
typedef char __check_MapPalAnim_size[(sizeof(MapPalAnim) == 0x18) ? 1 : -1];

extern "C" {

extern void *data_0218be78[];
extern GameData *g_GameData;
void *_Znwm(u32 size);
void Pal_LoadBgExt(const void *src, u32 offset, u32 size, int mainScreen);
void Sound_PlaySeq(int se, int arg);
void DmaQueue_Add(const void *src, void *dst, u32 size);
void MapAnim_Append(MapAnimList *self, MapAnimUpdate update, MapAnimNode *node);
void MapAnim_Clear(MapAnimList *self);
void MapAnim_AddTile(MapAnimList *self, Map *map, MapTileAnimDef *def);
BOOL MapAnim_StepTile(MapTileAnim *self);
void MapAnim_AddPatch(MapAnimList *self, Map *map, MapPatchAnimDef *def);
BOOL MapAnim_StepPatch(MapPatchAnim *self);
void MapAnim_AddPal(MapAnimList *self, Map *map, MapPalAnimDef *def);
BOOL MapAnim_StepPal(MapPalAnim *self);
void Map_PutPatch(Map *self, int x, int y, int patch);
void _ZdlPv(void *p);

}  // extern "C"

// 0x020ebe58
MapAnimList::MapAnimList() : head(NULL), tail((MapAnimNode *)&head) {
}

extern "C" {

/*
 * MapAnimList's destructors. The class's key function is its destructor, so defining it as
 * C++ here would emit the vtable (_ZTV11MapAnimList, 0x0218BF4C) as data; until this file's
 * data pass owns it, D1/D0 are written as extern "C" functions with the mangled names.
 */
extern char _ZTV11MapAnimList[];

// 0x020ebe78
MapAnimList *_ZN11MapAnimListD1Ev(MapAnimList *self) {  // MapAnimList::~MapAnimList()
    *(void **)self = _ZTV11MapAnimList + 8;
    MapAnim_Clear(self);
    return self;
}

// 0x020ebe98
MapAnimList *_ZN11MapAnimListD0Ev(MapAnimList *self) {  // deleting destructor
    *(void **)self = _ZTV11MapAnimList + 8;
    MapAnim_Clear(self);
    _ZdlPv(self);
    return self;
}

// 0x020ebec0
void MapAnim_Add(MapAnimList *self, Map *map, int kind) {
    void *def = data_0218be78[kind];

    switch (kind) {
    case 0:
    case 1:
    case 2:
    case 3:
        MapAnim_AddTile(self, map, (MapTileAnimDef *)def);
        break;
    case 4:
        MapAnim_AddTile(self, map, (MapTileAnimDef *)def);
        break;
    case 5:
        MapAnim_AddPatch(self, map, (MapPatchAnimDef *)def);
        break;
    case 6:
        MapAnim_AddPatch(self, map, (MapPatchAnimDef *)def);
        break;
    case 7:
        MapAnim_AddPatch(self, map, (MapPatchAnimDef *)def);
        break;
    case 8:
        MapAnim_AddPatch(self, map, (MapPatchAnimDef *)def);
        break;
    case 9:
        MapAnim_AddPatch(self, map, (MapPatchAnimDef *)def);
        break;
    case 10: {
        Unk61ECRec *recs = g_GameData->unk61EC;
        ((MapPatchAnimDef *)def)->x = recs[12].pos.x << 1;
        ((MapPatchAnimDef *)def)->y = recs[12].pos.y << 1;
        MapAnim_AddPatch(self, map, (MapPatchAnimDef *)def);
        break;
    }
    case 11:
    case 12:
        MapAnim_AddPatch(self, map, (MapPatchAnimDef *)def);
        break;
    case 13:
    case 14:
        MapAnim_AddPatch(self, map, (MapPatchAnimDef *)def);
        break;
    case 15:
    case 16:
    case 17:
    case 18:
        MapAnim_AddPatch(self, map, (MapPatchAnimDef *)def);
        break;
    case 19:
    case 20:
        MapAnim_AddTile(self, map, (MapTileAnimDef *)def);
        break;
    case 21:
        MapAnim_AddTile(self, map, (MapTileAnimDef *)def);
        break;
    case 22:
    case 23:
    case 24:
    case 25:
    case 26:
    case 27:
    case 28:
    case 29:
    case 30:
        MapAnim_AddPatch(self, map, (MapPatchAnimDef *)def);
        break;
    case 31:
        MapAnim_AddTile(self, map, (MapTileAnimDef *)def);
        break;
    case 32:
    case 33:
    case 34:
    case 35:
    case 36:
    case 37:
    case 38:
    case 39:
    case 40:
    case 41:
    case 42:
    case 43:
    case 44:
    case 45:
    case 46:
    case 47:
        MapAnim_AddPatch(self, map, (MapPatchAnimDef *)def);
        break;
    case 48:
        MapAnim_AddTile(self, map, (MapTileAnimDef *)def);
        break;
    case 49:
    case 50:
        MapAnim_AddPatch(self, map, (MapPatchAnimDef *)def);
        break;
    case 51:
        MapAnim_AddPatch(self, map, (MapPatchAnimDef *)def);
        break;
    case 52:
        MapAnim_AddPal(self, map, (MapPalAnimDef *)def);
        break;
    }
}

// 0x020ec0cc
void MapAnim_Append(MapAnimList *self, MapAnimUpdate update, MapAnimNode *node) {
    node->update = update;
    node->next = NULL;
    self->tail->next = node;
    self->tail = node;
}

// 0x020ec0e8
void MapAnim_Update(MapAnimList *self) {
    MapAnimNode *prev = (MapAnimNode *)&self->head;
    MapAnimNode *node = self->head;

    while (node != NULL) {
        if (node->update(node)) {
            prev = node;
        } else {
            prev->next = node->next;
            delete node;
        }
        node = prev->next;
    }
    self->tail = prev;
}

// 0x020ec13c
void MapAnim_Clear(MapAnimList *self) {
    MapAnimNode *node = self->head;

    while (node != NULL) {
        MapAnimNode *cur = node;
        node = node->next;
        delete cur;
    }
    self->head = NULL;
    self->tail = (MapAnimNode *)&self->head;
}

// 0x020ec178
void MapAnim_AddTile(MapAnimList *self, Map *map, MapTileAnimDef *def) {
    MapTileAnim *node = (MapTileAnim *)_Znwm(sizeof(MapTileAnim));

    node->frames = (u8 *)map->anim + def->frames * 0x20;
    node->dst = map->bgVram + def->tile * 0x20;
    node->size = def->size;
    node->script = def->script;
    node->timer = 1;
    node->pos = 0;
    MapAnim_Append(self, (MapAnimUpdate)MapAnim_StepTile, node);
}

// 0x020ec1e8
BOOL MapAnim_StepTile(MapTileAnim *self) {
    u16 *p;
    u32 frame;
    int arg;

    if (--self->timer != 0) {
        return TRUE;
    }
    p = self->script + self->pos;
    do {
        int v = *p++;
        frame = v & 0xff;
        arg = v >> 8;
        switch (frame) {
        case 0xf1:
            return FALSE;
        case 0xf2:
            p = self->script;
            break;
        case 0xf3:
            Sound_PlaySeq(arg, 2);
            break;
        }
    } while (frame >= 0xf0);
    self->timer = arg;
    self->pos = p - self->script;
    DmaQueue_Add(self->frames + self->size * frame, self->dst, self->size);
    return TRUE;
}

// 0x020ec29c
void MapAnim_AddPatch(MapAnimList *self, Map *map, MapPatchAnimDef *def) {
    MapPatchAnim *node = (MapPatchAnim *)_Znwm(sizeof(MapPatchAnim));

    node->map = map;
    node->script = def->script;
    node->x = def->x;
    node->y = def->y;
    node->patch = def->patch;
    node->timer = 1;
    node->pos = 0;
    MapAnim_Append(self, (MapAnimUpdate)MapAnim_StepPatch, node);
}

// 0x020ec300
BOOL MapAnim_StepPatch(MapPatchAnim *self) {
    u16 *p;
    u32 frame;
    int arg;

    if (--self->timer != 0) {
        return TRUE;
    }
    p = self->script + self->pos;
    do {
        int v = *p++;
        frame = v & 0xff;
        arg = v >> 8;
        switch (frame) {
        case 0xf1:
            return FALSE;
        case 0xf2:
            p = self->script;
            break;
        case 0xf3:
            Sound_PlaySeq(arg, 2);
            break;
        }
    } while (frame >= 0xf0);
    self->timer = arg;
    self->pos = p - self->script;
    Map_PutPatch(self->map, self->x, self->y, self->patch + frame);
    return TRUE;
}

// 0x020ec3b8
void MapAnim_AddPal(MapAnimList *self, Map *map, MapPalAnimDef *def) {
    MapPalAnim *node = (MapPalAnim *)_Znwm(sizeof(MapPalAnim));

    node->frames = (u8 *)map->anim + def->frames;
    node->script = def->script;
    node->size = def->size;
    node->timer = 1;
    node->pos = 0;
    node->offset = def->offset;
    node->enabled = def->enabled;
    node->mainScreen = map->mainScreen;
    MapAnim_Append(self, (MapAnimUpdate)MapAnim_StepPal, node);
}

// 0x020ec430
BOOL MapAnim_StepPal(MapPalAnim *self) {
    u16 *p;
    u32 frame;
    int arg;

    if (--self->timer != 0) {
        return TRUE;
    }
    p = self->script + self->pos;
    do {
        int v = *p++;
        frame = v & 0xff;
        arg = v >> 8;
        switch (frame) {
        case 0xf1:
            return FALSE;
        case 0xf2:
            p = self->script;
            break;
        case 0xf3:
            break;
        }
    } while (frame >= 0xf0);
    self->timer = arg;
    self->pos = p - self->script;
    {
        u16 size = self->size;
        u8 *frames = self->frames;
        u32 off = size * frame;
        if (self->enabled == 1) {
            Pal_LoadBgExt(frames + off, self->offset, size, self->mainScreen);
        }
    }
    return TRUE;
}

}  // extern "C"

// 0x020ec4dc
Map::Map() : id(-1), cells(NULL) {
}

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void _ZN11MapAnimListD1Ev(void);
void _ZN11MapAnimListD0Ev(void);
extern char data_021562e4[];
extern char data_021562f0[];
extern char data_021562fc[];
extern char data_02156308[];
extern char data_0215632c[];
extern char data_02156338[];
extern char data_02156340[];
extern char data_02156348[];
extern char data_02156314[];
extern char data_0215631c[];
extern char data_02156324[];
extern char data_02156350[];
extern char data_02156358[];
extern char data_02156360[];
extern char data_02156368[];
extern char data_02156370[];
extern char data_02156378[];
extern char data_02156380[];
extern char data_02156388[];
extern char data_02156390[];
extern char data_0215639c[];
extern char data_021563a8[];
extern char data_021563b4[];
extern char data_021563bc[];
extern char data_021563c4[];
extern char data_021563cc[];
extern char data_021563d4[];
extern char data_021563dc[];
extern char data_021563e4[];
extern char data_021563ec[];
extern char data_021563f4[];
extern char data_021563fc[];
extern char data_02156408[];
extern char data_02156410[];
extern char data_02156418[];
extern char data_02156420[];
extern char data_02156428[];
extern char data_02156430[];
extern char data_02156438[];
extern char data_02156440[];
extern char data_02156448[];
extern char data_02156450[];
extern char data_02156458[];
extern char data_02156460[];
extern char data_02156468[];
extern char data_02156470[];
extern char data_02156478[];
extern char data_02156480[];
extern char data_02156488[];
extern char data_02156494[];
extern char data_0215649c[];
extern char data_021564a4[];
extern char data_021564ac[];
#pragma explicit_zero_data on
u32 data_0218be70[] = {
    0xffff0000, 0x00000000,
};
void *data_0218be78[] = {
    (void *)data_021562e4, (void *)data_021562f0, (void *)data_021562fc,
    (void *)data_02156308, (void *)data_0215632c, (void *)data_02156338,
    (void *)data_02156340, (void *)data_02156348, (void *)data_02156314,
    (void *)data_0215631c, (void *)data_02156324, (void *)data_02156350,
    (void *)data_02156358, (void *)data_02156360, (void *)data_02156368,
    (void *)data_02156370, (void *)data_02156378, (void *)data_02156380,
    (void *)data_02156388, (void *)data_02156390, (void *)data_0215639c,
    (void *)data_021563a8, (void *)data_021563b4, (void *)data_021563bc,
    (void *)data_021563c4, (void *)data_021563cc, (void *)data_021563d4,
    (void *)data_021563dc, (void *)data_021563e4, (void *)data_021563ec,
    (void *)data_021563f4, (void *)data_021563fc, (void *)data_02156408,
    (void *)data_02156410, (void *)data_02156418, (void *)data_02156420,
    (void *)data_02156428, (void *)data_02156430, (void *)data_02156438,
    (void *)data_02156440, (void *)data_02156448, (void *)data_02156450,
    (void *)data_02156458, (void *)data_02156460, (void *)data_02156468,
    (void *)data_02156470, (void *)data_02156478, (void *)data_02156480,
    (void *)data_02156488, (void *)data_02156494, (void *)data_0215649c,
    (void *)data_021564a4, (void *)data_021564ac,
};
u32 _ZTV11MapAnimList[] = {
    0x00000000, 0x00000000,
};
void *data_0218bf54[] = {
    (void *)_ZN11MapAnimListD1Ev, (void *)_ZN11MapAnimListD0Ev,
};
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
