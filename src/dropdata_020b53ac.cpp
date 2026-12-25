#include "game/map_tile.h"
#include "game/file_stream.h"
#include "game/data_table.h"

/*
 * Random field objects from /map/dropdata.bin: per field area (6) and map, 26 {min, max} pairs
 * give how many objects of each kind (s_ScatterKinds) to scatter over the area's tiles.
 */

extern "C" {

extern const DropDef g_DropDefs[];
extern const u8 s_ScatterKinds[];     /* 26 object kinds */
extern const char s_Path_Drop_ScatterObjects_0[];   /* "/map/dropdata.bin" */
extern const u16 g_FieldRectOffsets[];    /* per area: byte offset of its MapRect list (7 offsets) */
void Field_FellTree(MapTile *t, int map, int x, int y, int z);
void Field_UnshadeAround(int map, int x, int y);
void *_Znwm(u32 size);       /* allocate */
void _ZdlPv(void *p);
u32 Rand_Next32();                 /* random */
int Rand_UpTo(int n);            /* random below/up to n */
int Rand_Range(int min, int max); /* random in [min, max] */

void Drop_ScatterSmall(MapTile *tiles, int n, int kind, int count);
void Drop_ScatterLarge(int map, MapRect *begin, MapRect *end, int kind, int count);
BOOL Field_ClearObject(MapTile *t, int map, int x, int y);
void Drop_UntillRandom(MapTile *tiles, int n, int count);
void Drop_DecayLumber(MapTile *tiles, int n, u32 chance);
void Drop_FellTrees(int map, MapRect *begin, MapRect *end, u32 chance);

/* Places `count` 1x1 objects of `kind` on random empty (type 0) tiles. */
// 0x020b53ac
void Drop_ScatterSmall(MapTile *tiles, int n, int kind, int count) {
    while (count != 0) {
        count--;
        int i = Rand_UpTo(n - 1);
        if (tiles[i].raw != -1 && tiles[i].lo.type == 0) {
            tiles[i].raw = (kind << 8) + 3;
            tiles[i].raw += g_DropDefs[kind].hp << 15;
        }
    }
}

/* Places `count` 2x2 objects of `kind` at random free spots of random rects. */
/* Compiled with loop strength reduction off (the ROM recomputes the tile pointers t[j]). */
#pragma opt_strength_reduction off
// 0x020b541c
void Drop_ScatterLarge(int map, MapRect *begin, MapRect *end, int kind, int count) {
    int n = end - begin;
    while (count != 0) {
        MapRect *r = begin + Rand_UpTo(n - 1);
        int dx = Rand_UpTo(r->x1 - r->x0 - 2);
        int dy = Rand_UpTo(r->y1 - r->y0 - 2);
        int w = r->x1 - r->x0;
        int x0 = r->x0;
        MapTile *t[4];
        t[0] = r->tiles + dy * w + dx;
        t[1] = t[0] + 1;
        t[2] = t[0] + w;
        t[3] = t[2] + 1;
        for (int j = 0; j < 4; j++) {
            if (t[j]->raw == -1) {
                goto next;
            }
            if (t[j]->lo.type == 3) {
                u32 k = t[j]->a.kind;
                if (k == kind || k == 4 || k == 5) {
                    goto next;
                }
            } else if (t[j]->lo.type == 5) {
                goto next;
            }
        }
        {
            int hp = g_DropDefs[kind].hp;
            int x = x0 + dx;
            int y = r->y0 + dy;
            for (int j = 0; j < 4; j++) {
                Field_ClearObject(t[j], map, x, y);
                t[j]->raw = (kind << 8) + 3 + (j << 13) + (hp << 15);
                switch (j) {
                case 0:
                    x++;
                    break;
                case 1:
                    x--;
                    y++;
                    break;
                case 2:
                    x++;
                    break;
                }
            }
        }
    next:
        count--;
    }
}

#pragma opt_strength_reduction reset
/* Clears a tile (2x2 objects: all four tiles); TRUE for a 2x2 object. */
// 0x020b55e4
BOOL Field_ClearObject(MapTile *t, int map, int x, int y) {
    BOOL big = FALSE;
    if (t->lo.type == 2) {
        u32 c = t->b.corner;
        if (c & 1) {
            x--;
        }
        if (c >= 2) {
            y--;
        }
        Field_UnshadeAround(map, x, y);
        big = TRUE;
    } else if (t->lo.type == 3) {
        switch (t->a.kind) {
        case 3:
        case 4:
        case 5:
            big = TRUE;
            u32 c = t->a.corner;
            if (c & 1) {
                x--;
            }
            if (c >= 2) {
                y--;
            }
            break;
        }
    } else if (t->lo.type == 5) {
        u32 c = t->h.hi;
        big = TRUE;
        if (c & 1) {
            x--;
        }
        if (c >= 2) {
            y--;
        }
    }
    if (big) {
        Field_GetTile(map, x, y)->raw &= 0x48;
        Field_GetTile(map, x + 1, y)->raw &= 0x48;
        Field_GetTile(map, x, y + 1)->raw &= 0x48;
        Field_GetTile(map, x + 1, y + 1)->raw &= 0x48;
    } else {
        t->raw &= 0x48;
    }
    return big;
}

/* Clears flag 3 of `count` random empty tiles. */
// 0x020b5738
void Drop_UntillRandom(MapTile *tiles, int n, int count) {
    for (; count != 0; count--) {
        MapTile *t = &tiles[Rand_UpTo(n - 1)];
        if (t->raw != -1 && t->lo.type == 0 && t->lo.flag3) {
            t->lo.flag3 = 0;
        }
    }
}

/* Turns objects of kind 0x18 into kind 0x17 with probability chance/256. */
// 0x020b5790
void Drop_DecayLumber(MapTile *tiles, int n, u32 chance) {
    for (MapTile *end = tiles + n; tiles < end; tiles++) {
        if (tiles->raw != -1 && tiles->lo.type == 3 && tiles->a.kind == 0x18) {
            if ((u8)Rand_Next32() < chance) {
                tiles->raw = (0x17 << 8) + 3;
                tiles->raw += g_DropDefs[0x17].hp << 15;
            }
        }
    }
}

// 0x020b5818
void Drop_FellTrees(int map, MapRect *begin, MapRect *end, u32 chance) {
    for (MapRect *rect = begin; rect < end; rect++) {
        MapTile *t = rect->tiles;
        MapTile *tend = t + (rect->x1 - rect->x0) * (rect->y1 - rect->y0);
        for (; t < tend; t++) {
            if (t->raw != -1 && t->lo.type == 2 && t->b.corner == 0 && t->b.size != 0) {
                if ((u8)Rand_Next32() < chance) {
                    int i = t - rect->tiles;
                    int x0 = rect->x0;
                    int w = rect->x1 - x0;
                    Field_FellTree(t, map, x0 + i % w, rect->y0 + i / w, 0);
                }
            }
        }
    }
}

// 0x020b5940
void Drop_ScatterObjects(int map) {
    MapRect *begin;
    MapRect *end;
    int n;
    MapRect *r;
    u8 *p;
    int i;
    const u8 *kinds;
    int area;
    u8 *buf;
    int offset;
    FileStreamObj fs(s_Path_Drop_ScatterObjects_0);
    buf = (u8 *)_Znwm(0x34);
    offset = map * 0x34;
    for (area = 0; area < 6; area++) {
        begin = (MapRect *)((u8 *)g_FieldRectOffsets + g_FieldRectOffsets[area]);
        end = (MapRect *)((u8 *)g_FieldRectOffsets + g_FieldRectOffsets[area + 1]);
        n = 0;
        for (r = begin; r < end; r++) {
            n += (r->x1 - r->x0) * (r->y1 - r->y0);
        }
        if (n == 0) {
            continue;
        }
        Map_SeekRecord(&fs, area);
        FileObj_Seek(&fs, offset, 1);
        FileObj_Read(&fs, 0x34, buf);
        kinds = s_ScatterKinds;
        p = buf;
        for (i = 0; i < 0x1A; i++, kinds++, p += 2) {
            int count = Rand_Range(p[0], p[1]);
            int kind = *kinds;
            if (i < 3) {
                Drop_ScatterLarge(area, begin, end, kind, count);
            } else if (i < 0x17) {
                Drop_ScatterSmall(begin->tiles, n, kind, count);
            } else {
                switch (i) {
                case 0x17:
                    Drop_UntillRandom(begin->tiles, n, count);
                    break;
                case 0x18:
                    Drop_DecayLumber(begin->tiles, n, count);
                    break;
                case 0x19:
                    if (count != 0) {
                        Drop_FellTrees(area, begin, end, count);
                    }
                    break;
                }
            }
        }
    }
    _ZdlPv(buf);
}

// 0x020b5b24
int Crop_GetGrassPatch(int map, int x, int y, MapTile *t) {
    int id = 0x404;
    MapTile *up = Field_GetTile(map, x, y - 1);
    if (up != NULL && up->lo.type == 1 && up->a.kind == 0x14 && up->a.stage >= t->a.stage) {
        id += 3;
    }
    MapTile *down = Field_GetTile(map, x, y + 1);
    if (down != NULL && down->lo.type == 1 && down->a.kind == 0x14 && down->a.stage >= t->a.stage) {
        if (id == 0x404) {
            id = 0x404 + 1;
        } else {
            id = 0x404 + 2;
        }
    }
    return id + (t->a.stage - 2) * 4;
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
#pragma explicit_zero_data on
extern const U8Table<28> s_ScatterKinds = { {
      3,   4,   5,   6,   7,   8,   9,  10,  11,  12,  13,  14,  15,  16,  17,  18,
     19,  20,  21,  22,   2,   1,   0, 255,  23,   3,   0,   0,
} };
char s_Path_Drop_ScatterObjects_0[] = "/map/dropdata.bin";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
