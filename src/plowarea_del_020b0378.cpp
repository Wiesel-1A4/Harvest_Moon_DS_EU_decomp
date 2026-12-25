#include "game/GameData.h"
#include "game/File.h"
#include "game/map_tile.h"

/*
 * Field tile setup at new game: clears the tile memory (GameData+0x18E4), gives every MapRect of
 * the ten field maps its tiles, then marks the rectangles listed in /map/plowarea_del.bin
 * (5-byte records {map, x0, y0, x1, y1}) as no-tile (-1).
 */

/* Record of /map/plowarea_del.bin. */
struct PlowAreaDel {
    u8 map;
    u8 x0;
    u8 y0;
    u8 x1;
    u8 y1;
};

extern "C" {

extern GameData *g_GameData;
extern u16 g_FieldRectOffsets[];          /* per field map: byte offset of its MapRect list */
void Field_SetupNewGame(void);
int Field_GetMapIndex(int mapId);
u32 FileObj_GetLength(FileObj *file);    /* file length */
void *_Znam(u32 size);
void _ZdaPv(void *p);
void MIi_CpuClear32(u32 value, void *dst, u32 size);

// 0x020b0378
void PlowArea_InitTiles(void) {
    MIi_CpuClear32(0, g_GameData->fieldTiles, 0x3570);
    MapTile *tiles = (MapTile *)g_GameData->fieldTiles;
    for (int i = 0; i < 10; i++) {
        MapRect *r = (MapRect *)((u8 *)g_FieldRectOffsets + g_FieldRectOffsets[i]);
        MapRect *end = (MapRect *)((u8 *)g_FieldRectOffsets + g_FieldRectOffsets[i + 1]);
        for (; r < end; r++) {
            r->tiles = tiles;
            tiles += (r->x1 - r->x0) * (r->y1 - r->y0);
        }
    }
    const char *path = "/map/plowarea_del.bin";
    FileObj file;
    file.Open(path);
    u32 size = FileObj_GetLength(&file);
    PlowAreaDel *buf = (PlowAreaDel *)_Znam(size);
    file.Read(size, buf);
    PlowAreaDel *p = buf;
    PlowAreaDel *end = (PlowAreaDel *)((u8 *)buf + size);
    while (p < end) {
        int x0, x1, y1, x, map, y;
        y = p->y0;
        y1 = p->y1;
        map = p->map;
        x0 = p->x0;
        x1 = p->x1;
        p++;
        for (; y < y1; y++) {
            for (x = x0; x < x1; x++) {
                Field_GetTile(Field_GetMapIndex(map), x, y)->raw = -1;
            }
        }
    }
    _ZdaPv(buf);
    Field_SetupNewGame();
}

}  // extern "C"
