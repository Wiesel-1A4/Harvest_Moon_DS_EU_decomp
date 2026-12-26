#include "game/GameData.h"
#include "game/file_stream.h"
#include "game/GameClock.h"
#include "game/map.h"
#include "game/map_anim.h"
#include "game/data_table.h"

BOOL GetEventFlag(u32 id);

extern "C" {
void _Z12GetEventFlagj(void);

extern u16 s_TreePatches_Map0[];
extern u16 s_TreePatches_Map2[];
extern const u16 s_Map_SetupObjects_0[];
extern const MapPatchPair s_ShedPatches[];
extern const GroundGfxRec s_SeasonGroundGfx[];
extern const DoorRec s_DoorPatches[];
extern const MapObstacle s_MapObstacles[];
extern u8 s_TreeCells_Map0[];
extern u8 s_TreeCells_Map2[];
extern const s16 s_WaveTable[];
extern void *const s_HeadSignCells[];
extern char vtbl_ClosingFile[];
extern char vtbl_ClosingFileB[];
extern const char s_Path_Map_LoadSeason_0[];
extern const char s_Path_Map_LoadGfx_0[];
extern const char s_Path_Map_LoadGround_0[];
extern const char s_Path_MapTv_ReadFile_0[];
extern GameData *g_GameData;
extern char g_MapIcons[];
extern char g_SpriteMgr[];
extern char g_ObjCharSlotsMain[];
int GameVar_Get(int id);
BOOL Child_Exists(void);
BOOL House_HasFurniture(int id);
int Building_GetHouseLevel(void);
int Basement_CountRooms(void);
int Basement_GetSeasonStone(int index);
void Barn_DrawInterior(Map *map);
void Field_ApplyToMap(Map *map);
BOOL Field_IsFieldMap(int map);
BOOL GameFlag_Test(int id);
void GameFlag_Set(int id);
Unk75B0Rec *GameFlagRec_Get(int id);
int Weather_GetToday(void);
void *_Znam(u32 size);
void _ZdaPv(void *p);
void *Pal_GetObj(int slot);
void Pal_MarkObjDirty(int slot);
void *Pal_GetObjBase(int slot);
void Tint_SetTable(void *palettes, int mainScreen);
int Rand_Next32(void);
int Rand_UpTo(int n);
void Sound_PlaySeq(int se, int arg);
void MapIcons_Spawn(void *mgr, int map, int kind, f32 x, f32 y);
void Warp_MoveTo(int a, int b, int x, int y);
void MapAnim_Add(MapAnimList *self, Map *map, int index);
void MapAnim_Update(MapAnimList *self);
void MapAnim_Clear(MapAnimList *self);
void Map_Unload(Map *self);
void Map_ReleaseObjects(Map *self);
void Map_LoadSeason(Map *self, int id, int mainScreen, int season, u8 noObjects);
void Map_LoadGfx(Map *self);
void Map_LoadGround(Map *self);
void Map_CopyPalette(Map *self, u8 *src, int stride, int index, u32 size);
int Map_GetFileIndex(int id, int season);
void Map_SetupObjects(Map *self, int season);
void Map_SetScrollBounds(Map *self, int x, int y, int w, int h);
void Map_ResetScrollBounds(Map *self);
BOOL Map_IsOnScreen(Map *self, s32 x, s32 y, s32 margin);
void Map_SetAttrRect(Map *self, int x, int y, int w, int h, int add, int mask);
void Map_SetBuildingAttr2x2(Map *self, int x, int y);
u16 *Map_GetPatch(Map *self, u16 patch);
void Map_CopyPatch(Map *self, u16 *patch, u16 *dst);
void Map_ClearCells(Map *self, u16 *dst, u32 w, u32 h);
void Map_PutPatch(Map *self, int x, int y, int patch);
void Map_ErasePatch(Map *self, int x, int y, int patch);
void Map_DrawFarmBuilding(Map *self, int x, int y, int kind, int state, int flag);
void Map_PlaceFixture(Map *self, int index);
void Map_ApplyPatchSet(Map *self, u16 index);
void Map_PutPatchList(Map *self, int index, u16 *patches, u8 *list, int size);
void Map_PutTallPatchList(Map *self, int index, u16 *patches, u8 *list, int size);
void Map_PlaceObstacle(Map *self, int index);
void Map_DrawFieldTile(Map *self, int x, int y, int arg);
void Map_DrawFieldTileRect(Map *self, int x, int y, int w, int h, int arg);
void Map_AddAnim(Map *self, int index);
u16 *Map_GetCell(Map *self, int layer, int x, int y);
u32 Map_ReadLZ(FileObj *file, u32 offset, u32 size, void *dst);
int Map_ReadAt(FileObj *file, u32 offset, u32 size, void *buf);
void MapWeather_Init(MapWeather *self, s32 x, s32 y, int kind);
void MapWeather_Update(MapWeather *self, Map *map);
void MapWeather_Draw(MapWeather *self);
void MapTv_Draw(MapObj1C *self);
void *MapTv_ReadFile(int index, void *header);
void MapMarker_Init(MapMarker *self, Map *map, int mainScreen);
void MapMarker_Draw(MapMarker *self);
void MapExtra_Init(MapObj68 *self, int kind, int x, int y, u8 slot);
void MapExtra_Draw(MapObj68 *self);
void MapExtra_Load(MapObj68 *self, int index, int slot);
void Maker_DrawAll(Map *map);
void MineGrid_Setup(Map *map);
int Letter_CountNew(void);
int Newspaper_CountNew(void);
void ObjCharSlots_FreeOne(void *mgr, u16 slot);
u16 ObjCharSlots_Alloc(void *mgr, int n);
void SpriteMgr_Add(void *mgr, int layer, int prio, void *sprite, int flag);
void ItemIcon_LoadLarge(u16 gfx, int a, int b, int c, int mainScreen);
void MapSprite_SetItemIconOam(u16 gfx, int a, int b, void *sprite);
void SpriteAnim_Change(MapSpriteAnim *anim, BOOL flag);
void SpriteAnim_LoadFrame(MapSpriteAnim *anim);
void SpriteAnim_TickLoop(MapSpriteAnim *anim);
void SpriteAnim_InitFromData(void *data, MapSpriteAnim *anim);
void SpriteAnim_InitFromDataAt(void *data, int a, MapSpriteAnim *anim);
void G2x_SetBlendAlpha_(u32 *reg, int plane1, int plane2, int ev1, int ev2);
void DC_FlushRange(const void *p, u32 size);
void MI_DmaCopy32(u32 dmaNo, const void *src, void *dst, u32 size);
void MIi_CpuCopy32(const void *src, void *dst, u32 size);
void MIi_CpuCopyFast(const void *src, void *dst, u32 size);
void MI_UncompressLZ16(const void *src, void *dst);
void _fflt(void);

// 0x020ec63c
void Map_Unload(Map *self) {
    if (self->cells != NULL) {
        _ZdaPv(self->cells);
        self->cells = NULL;
        self->id = -1;
    }
    Map_ReleaseObjects(self);
}

// 0x020ec670
void Map_ReleaseObjects(Map *self) {
    MapAnim_Clear(&self->anims);
    self->marker.visible = 0;
    MapTv_Free(&self->unk1C);
    MapObj68_Free(&self->unk68);
    MapObj68_Free(&self->unk9C);
}

// 0x020ec6a4
void Map_Update(Map *self) {
    if (GameVar_Get(0x97) == 0 && self->id == 0x30) {
        Map_PutPatch(self, 0x13, 3, 8);
    }
    MapAnim_Update(&self->anims);
    if (self->weatherOn) {
        MapWeather_Update(&self->weather, self);
    }
    if (self->unk1C.data != NULL) {
        SpriteAnim_TickLoop(&self->unk1C.sprite.anim);
    }
    if (!self->unk68.released) {
        SpriteAnim_TickLoop(&self->unk68.sprite.anim);
    }
    if (!self->unk9C.released) {
        SpriteAnim_TickLoop(&self->unk9C.sprite.anim);
    }
    s32 x;
    s32 y = self->scrollY + self->shakeY;
    x = self->scrollX;
    if (y < self->minY) {
        y = self->minY;
    } else if (y > self->maxY) {
        y = self->maxY;
    }
    int px = x >> 8;
    self->hofs = px & 0xf;
    int py = y >> 8;
    self->vofs = py & 7;
    int ty = py >> 3;
    int tx = (px >> 4) * 2;
    self->rows[0] = self->cells + self->width * ty + tx;
    self->rows[1] = self->cells + self->width * self->height + self->width * ty + tx;
    self->rows[2] = self->cells + self->width * self->height * 2 + self->width * ty + tx;
    u16 *dst0 = self->screen[0];
    for (int i = 0; i < 3; i++) {
        u16 *src = self->rows[i];
        u16 *dst = dst0;
        for (int j = 0; j < 25; j++) {
            MIi_CpuCopyFast(src, dst, 0x40);
            src += self->width;
            dst += 0x20;
        }
        dst0 += 0x320;
    }
}

// 0x020ec840
void Map_UploadBg(Map *self) {
    if (self->mainScreen) {
        *(vu32 *)0x4000010 = (self->hofs & 0x1ff) | ((self->vofs << 16) & (0x1ff << 16));
        *(vu32 *)0x4000014 = (self->hofs & 0x1ff) | ((self->vofs << 16) & (0x1ff << 16));
        *(vu32 *)0x4000018 = (self->hofs & 0x1ff) | ((self->vofs << 16) & (0x1ff << 16));
    } else {
        *(vu32 *)0x4001010 = (self->hofs & 0x1ff) | ((self->vofs << 16) & (0x1ff << 16));
        *(vu32 *)0x4001014 = (self->hofs & 0x1ff) | ((self->vofs << 16) & (0x1ff << 16));
        *(vu32 *)0x4001018 = (self->hofs & 0x1ff) | ((self->vofs << 16) & (0x1ff << 16));
    }
    u16 *scr = self->screen[0];
    u32 *dst = (u32 *)self->bgVram;
    for (int i = 0; i < 3; i++) {
        MI_DmaCopy32(3, scr, dst, 0x640);
        scr += 0x320;
        u32 *src = (u32 *)(self->rows[i] + 0x20);
        dst += 0x200;
        for (int j = 0; j < 25; j++) {
            *dst = *src;
            dst += 0x10;
            src = (u32 *)((u16 *)src + self->width);
        }
        dst += 0x70;
    }
}

// 0x020ec988
void Map_Load(Map *self, int id, int mainScreen) {
    u32 season = GameClockObj()->GetSeason();
    BOOL prev = GameClockObj()->GetDay() == 0;
    if (prev) {
        prev = GameClockObj()->GetTime() / 1500 % 24 < 6;
    }
    if (prev) {
        season = (season + 3) % 4;
    }
    Map_LoadSeason(self, id, mainScreen, season, 0);
}

// 0x020ecaa0
void Map_LoadSeason(Map *self, int id, int mainScreen, int season, u8 noObjects) {
    MapHeader hdr;
    if (mainScreen) {
        G2x_SetBlendAlpha_((u32 *)0x4000050, 0, 0x23, 0, 0);
    } else {
        G2x_SetBlendAlpha_((u32 *)0x4001050, 0, 0x23, 0, 0);
    }
    Map_Unload(self);
    self->bgVram = mainScreen ? (u8 *)0x6000000 : (u8 *)0x6200000;
    self->mainScreen = mainScreen;
    self->season = season;
    FileStreamObj file(s_Path_Map_LoadSeason_0);
    Map_SeekRecord(&file, Map_GetFileIndex(id, season));
    FileObj_Read(&file, sizeof(hdr), &hdr);
    self->id = id;
    self->width = hdr.width;
    self->height = hdr.height;
    u32 cellsSize = (hdr.width * hdr.height * 6 + 3) & ~3;
    u32 attrSize = (hdr.width * hdr.height + 3) & ~3;
    u32 animSize = (hdr.animEnd - hdr.anim + 3) & ~3;
    u32 patchSize = 0x10;
    if (self->id >= 0x31 && self->id <= 0x33) {
        patchSize += 0x6be;
    } else if (season != 3) {
        patchSize += s_SeasonGroundGfx[season].patchSize;
        patchSize += 0x4b8;
    } else if (self->id == 0x2f) {
        patchSize += 0x642;
    } else {
        patchSize += 0x1c6;
    }
    for (u32 i = 0; i < hdr.nPatchSets; i++) {
        patchSize += hdr.patchSets[i + 1] - hdr.patchSets[i];
    }
    u8 *p = (u8 *)_Znam(((patchSize + 3) & ~3) + (animSize + (cellsSize + attrSize)));
    self->cells = (u16 *)p;
    self->attr = p + cellsSize;
    self->anim = self->attr + attrSize;
    self->patches = (u16 *)((u8 *)self->anim + animSize);
    Map_ReadLZ(&file, hdr.cells, hdr.attr - hdr.cells, self->cells);
    Map_ReadLZ(&file, hdr.attr, hdr.anim - hdr.attr, self->attr);
    Map_ReadAt(&file, hdr.anim, hdr.animEnd - hdr.anim, self->anim);
    DC_FlushRange(self->anim, animSize);
    u16 *patches = self->patches;
    patches[0] = 7;
    for (int i = 0; i < 7; i++) {
        patches[i + 1] = 0x10;
    }
    for (int i = 0; i < 4; i++) {
        u32 size = 0;
        if (i < hdr.nPatchSets) {
            size = hdr.patchSets[i + 1] - hdr.patchSets[i];
            Map_ReadAt(&file, hdr.patchSets[i], size, (u8 *)self->patches + patches[i + 1]);
        }
        patches[i + 2] = size + patches[i + 1];
    }
    Map_LoadGfx(self);
    Map_LoadGround(self);
    if (!noObjects) {
        Map_SetupObjects(self, season);
        MapMarker_Init(&self->marker, self, self->mainScreen);
        if (id == 0x35) {
            Maker_DrawAll(self);
        } else {
            Field_ApplyToMap(self);
        }
    }
    Tint_SetTable(self->palettes, self->mainScreen);
    self->rows[0] = self->cells;
    self->rows[1] = self->cells;
    self->rows[2] = self->cells;
    self->scrollX = self->scrollY = 0;
    self->shakeY = 0;
    Map_ResetScrollBounds(self);
    self->weatherOn = 0;
}

// 0x020ece10
void Map_LoadGfx(Map *self) {
    MapHeader hdr;
    if (self->mainScreen) {
        G2x_SetBlendAlpha_((u32 *)0x4000050, 0, 0x23, 0, 0);
    } else {
        G2x_SetBlendAlpha_((u32 *)0x4001050, 0, 0x23, 0, 0);
    }
    FileStreamObj file(s_Path_Map_LoadSeason_0);
    Map_SeekRecord(&file, Map_GetFileIndex(self->id, self->season));
    FileObj_Read(&file, sizeof(hdr), &hdr);
    Map_ReadLZ(&file, hdr.tiles, hdr.pal - hdr.tiles, self->bgVram + 0x8000);
    Map_ReadAt(&file, hdr.pal, hdr.cells - hdr.pal, self->palettes);
    file.Open(s_Path_Map_LoadGfx_0);
    if (self->season != 3) {
        int id = self->id;
        if (id == 0 || id == 1 || id == 2 || id == 3 || id == 6 || id == 7) {
            u8 *buf = (u8 *)_Znam(0x180);
            Map_SeekRecord(&file, 0);
            FileObj_Read(&file, 0x180, buf);
            u8 *pal = buf + self->season * 0x20;
            if (self->id == 0) {
                Map_CopyPalette(self, pal, 0x60, 0x50, 0x20);
            }
            Map_CopyPalette(self, pal, 0x60, 0x150, 0x20);
            _ZdaPv(buf);
        }
    }
    if (self->id >= 0x31 && self->id <= 0x33) {
        u8 *buf = (u8 *)_Znam(0x80);
        Map_SeekRecord(&file, 4);
        FileObj_Read(&file, 0x80, buf);
        u8 *pal = buf + g_GameData->unk61EC[Map_BuildingIndex(self->id) - 3].paletteVariant * 0x20;
        Map_CopyPalette(self, pal, 0, 0, 0x20);
        Map_CopyPalette(self, pal, 0, 0xe0, 0x20);
        _ZdaPv(buf);
    }
}

// 0x020ed06c
void Map_LoadGround(Map *self) {
    u16 *patches = self->patches;
    FileStreamObj file(s_Path_Map_LoadGround_0);
    int season = self->season;
    switch (self->id) {
    case 0x2f:
        if (season == 3) {
            season = 0;
        }
        break;
    case 0x31:
    case 0x32:
    case 0x33: {
        int v = Basement_GetSeasonStone(self->id - 0x30);
        if (v == -1 || v == 0x185) {
            v = 0x182;
        }
        season = v - 0x182;
        break;
    }
    }
    if (season != 3) {
        const GroundGfxRec *rec = &s_SeasonGroundGfx[season];
        if (Field_IsFieldMap(self->id)) {
            Map_ReadAt(&file, 0x55d0, 0xc2, (u8 *)self->patches + patches[5]);
            patches[6] = patches[5] + 0xc2;
            Map_ReadAt(&file, 0x5694, 0x3f6, (u8 *)self->patches + patches[6]);
            patches[7] = patches[6] + 0x3f6;
            Map_ReadLZ(&file, 0x3fc4, 0x45b, self->bgVram + 0xfb00);
            Map_ReadLZ(&file, 0x4420, 0xfae, self->bgVram + 0x1dac0);
            Map_ReadAt(&file, rec->patchOffset, rec->patchSize, (u8 *)self->patches + patches[7]);
            Map_ReadLZ(&file, rec->tilesOffset, rec->tilesSize, self->bgVram + 0x1b500);
            if (self->id < 10 && self->id != 1) {
                Map_ReadLZ(&file, rec->tiles2Offset, rec->tiles2Size, self->bgVram + 0x1af00);
            }
        }
        u8 *buf = (u8 *)_Znam(0x200);
        Map_ReadAt(&file, 0x53d0, 0x200, buf);
        Map_CopyPalette(self, buf, 0x80, 0xc0, 0x40);
        Map_CopyPalette(self, buf + 0x40, 0x80, 0x1c0, 0x40);
        _ZdaPv(buf);
        u8 *pal = (u8 *)_Znam(rec->palSize);
        Map_ReadAt(&file, rec->palOffset, rec->palSize, pal);
        Map_CopyPalette(self, pal + 0x20, 0xc0, 0x170, 0xa0);
        if (Field_IsFieldMap(self->id) && self->id < 10 && self->id != 1) {
            Map_CopyPalette(self, pal, 0xc0, 0x160, 0x20);
        }
        _ZdaPv(pal);
    } else {
        if (Field_IsFieldMap(self->id)) {
            patches[6] = patches[5];
            Map_ReadAt(&file, 0x6fdc, 0x1c6, (u8 *)self->patches + patches[6]);
            patches[7] = patches[6] + 0x1c6;
            Map_ReadLZ(&file, 0x5a8c, 0x12cf, self->bgVram + 0x1d8c0);
        }
        u8 *buf = (u8 *)_Znam(0x280);
        Map_ReadAt(&file, 0x6d5c, 0x280, buf);
        Map_CopyPalette(self, buf, 0xa0, 0x190, 0xa0);
        _ZdaPv(buf);
    }
}

// 0x020ed3f0
void Map_CopyPalette(Map *self, u8 *src, int stride, int index, u32 size) {
    if (self->id < 10) {
        for (int i = 0; i < 4; i++) {
            MIi_CpuCopy32(src, &self->palettes[i][index], size);
            src += stride;
        }
    } else {
        MIi_CpuCopy32(src + stride, &self->palettes[0][index], size);
    }
}

// 0x020ed45c
int Map_GetFileIndex(int id, int season) {
    if (id < 10) {
        if (season == 3) {
            id += 0x4f;
        }
    } else if (id == 0x30) {
        switch (Building_GetHouseLevel()) {
        case 0:
            id = 0x4a;
            break;
        case 1:
            id = 0x4b;
            break;
        case 2:
            id = 0x4c;
            break;
        }
    } else if (id >= 0x31 && id <= 0x33) {
        if (id - 0x30 < Basement_CountRooms()) {
            id = 0x4d;
        } else {
            id = 0x4e;
        }
    } else if (id >= 0x41 && id < 0x48) {
        if (((FarmBuildingRec *)g_GameData->farmBuildings)[id - 0x41].type == 1) {
            id = 0x48;
        } else {
            id = 0x49;
        }
    }
    return id;
}

// 0x020ed518
void Map_Reload(Map *self) {
    MapHeader hdr;
    Map_ReleaseObjects(self);
    if (self->mainScreen) {
        G2x_SetBlendAlpha_((u32 *)0x4000050, 0, 0x23, 0, 0);
    } else {
        G2x_SetBlendAlpha_((u32 *)0x4001050, 0, 0x23, 0, 0);
    }
    FileStreamObj file(s_Path_Map_LoadSeason_0);
    Map_SeekRecord(&file, Map_GetFileIndex(self->id, self->season));
    FileObj_Read(&file, sizeof(hdr), &hdr);
    Map_ReadLZ(&file, hdr.cells, hdr.attr - hdr.cells, self->cells);
    Map_ReadLZ(&file, hdr.attr, hdr.anim - hdr.attr, self->attr);
    Map_SetupObjects(self, self->season);
    MapMarker_Init(&self->marker, self, self->mainScreen);
    if (self->id == 0x35) {
        Maker_DrawAll(self);
    } else {
        Field_ApplyToMap(self);
    }
}

static inline void MapPlaceIfOwned(Map *self, int id) {
    if (House_HasFurniture(id)) {
        Map_PlaceFixture(self, id);
    }
}

/* 22 dead doubles (4 pcodes each at instruction selection, deleted before scheduling): move mwcc's
 * 100-pcode block split to the statement after the call, which pass 2 then schedules on its own
 * (scheduling.md [GY], [FX]). No code. */
static inline void Map_SplitBlock(void) {
    double d0 = 0.0, d1 = 0.0, d2 = 0.0, d3 = 0.0, d4 = 0.0, d5 = 0.0, d6 = 0.0, d7 = 0.0, d8 = 0.0,
           d9 = 0.0, d10 = 0.0, d11 = 0.0, d12 = 0.0, d13 = 0.0, d14 = 0.0, d15 = 0.0, d16 = 0.0,
           d17 = 0.0, d18 = 0.0, d19 = 0.0, d20 = 0.0, d21 = 0.0;
}

// 0x020ed640
void Map_SetupObjects(Map *self, int season) {
    int id = self->id;
    if (id == 0) {
        Map_AddAnim(self, 4);
        Map_AddAnim(self, 5);
        if (season == 3) {
            return;
        }
        Map_PutTallPatchList(self, season, s_TreePatches_Map0, s_TreeCells_Map0, 0x1e);
    } else if (id == 0xb) {
        if (season != 3) {
            return;
        }
        Map_AddAnim(self, 6);
    } else if (id == 0x10) {
        Map_AddAnim(self, 7);
    } else if (id == 1) {
        for (int i = 0x41; i < 0x48; i++) {
            FarmBuildingRec *b = &((FarmBuildingRec *)g_GameData->farmBuildings)[i - 0x41];
            if (b->type != 0xff) {
                Map_DrawFarmBuilding(self, b->x, b->y, b->type, b->state, 0);
            } else if (b->flag0) {
                Map_DrawFarmBuilding(self, b->x, b->y, b->flag1 ? 2 : 1, b->state, 1);
            }
        }
        for (int k = 3; k < 9; k++) {
            Unk61ECRec *r = &g_GameData->unk61EC[k - 3];
            if (r->flag || r->unk0_4) {
                Map_DrawFarmBuilding(self, r->pos.x, r->pos.y, k, r->paletteVariant, r->unk0_4 ? 1 : 0);
            }
        }
        Unk7808 &lv = g_GameData->sub7808;
        int level = (int)lv.unk0 < (int)lv.unk4 ? (int)lv.unk4 : (int)lv.unk0;
        Map_DrawFarmBuilding(self, 0, 0, 0, level,
                             lv.unk4 != 0 ? 1 : 0);
        Unk61ECRec *recs = g_GameData->unk61EC;
        if (recs[12].flag || recs[12].unk0_4) {
            Map_DrawFarmBuilding(self, recs[12].pos.x, recs[12].pos.y, 0xf, 0, recs[12].unk0_4 ? 1 : 0);
        }
        Map_AddAnim(self, 8);
        if (Newspaper_CountNew() > 0 || Letter_CountNew() > 0) {
            Map_PutPatch(self, 0x2b, 0x40, 0x1304);
        }
    } else if (id == 0x36) {
        for (int i = 0x11; i < 0x17; i++) {
            if (House_HasFurniture(i)) {
                Map_PlaceFixture(self, i);
            }
        }
    } else if (id >= 0x41 && id < 0x48) {
        Barn_DrawInterior(self);
    } else if (id == 0x30) {
        Unk7808 &lv = g_GameData->sub7808;
        int a = lv.unk0;
        int b = lv.unk4;
        switch (a < b ? b : a) {
        case 2: {
            Unk61ECRec *recs7 = g_GameData->unk61EC;
            if (recs7[7].flag || recs7[7].unk0_4) {
                Map_DrawFarmBuilding(self, 0, 0, 0xa, recs7[7].paletteVariant, recs7[7].unk0_4 ? 1 : 0);
            }
            Unk61ECRec *recs8 = g_GameData->unk61EC;
            if (recs8[8].flag || recs8[8].unk0_4) {
                Map_DrawFarmBuilding(self, 0, 0, 0xb, recs8[8].paletteVariant, recs8[8].unk0_4 ? 1 : 0);
            }
            Unk61ECRec *recs9 = g_GameData->unk61EC;
            if (recs9[9].flag || recs9[9].unk0_4) {
                Map_DrawFarmBuilding(self, 0, 0, 0xc, 0, recs9[9].unk0_4 ? 1 : 0);
            }
            MapPlaceIfOwned(self, 0xf);
        }
        case 1:
            MapPlaceIfOwned(self, 7);
            MapPlaceIfOwned(self, 8);
            MapPlaceIfOwned(self, 9);
            MapPlaceIfOwned(self, 0xa);
            MapPlaceIfOwned(self, 0xb);
            MapPlaceIfOwned(self, 0xc);
            MapPlaceIfOwned(self, 0xd);
            MapPlaceIfOwned(self, 0xe);
        case 0:
            MapPlaceIfOwned(self, 0);
            MapPlaceIfOwned(self, 1);
            MapPlaceIfOwned(self, 2);
            MapPlaceIfOwned(self, 3);
            MapPlaceIfOwned(self, 4);
            MapPlaceIfOwned(self, 5);
            MapPlaceIfOwned(self, 6);
            break;
        }
    } else if (id >= 0x31 && id <= 0x33) {
        Map_ApplyPatchSet(self, 0xe);
    } else if (id == 0x37) {
        MapExtra_Init(&self->unk68, 1, 0x30, 0x60, self->mainScreen);
    } else if (id == 2) {
        Map_AddAnim(self, 0);
        Map_AddAnim(self, 0xb);
        Map_AddAnim(self, 0xc);
        if (season == 3) {
            return;
        }
        Map_PutPatchList(self, season, (u16 *)s_TreePatches_Map2, s_TreeCells_Map2, 0x78);
        Map_SplitBlock();
        MapExtra_Init(&self->unk68, 4, 0x322, 0x6c, self->mainScreen);
    } else if (id == 0x1c) {
        MapExtra_Init(&self->unk68, 2, 0xf0, 0xb8, self->mainScreen);
    } else if (id == 0x14) {
        MapExtra_Init(&self->unk68, 2, 0xe8, 0x78, self->mainScreen);
    } else if (id == 3) {
        Map_AddAnim(self, 0);
        Map_AddAnim(self, 1);
        Map_AddAnim(self, 0xd);
        Map_AddAnim(self, 0xe);
    } else if (id == 4) {
        Map_AddAnim(self, 2);
        Map_AddAnim(self, 0x13);
        Map_AddAnim(self, 0x14);
    } else if (id == 5) {
        Map_AddAnim(self, 2);
        Map_AddAnim(self, 0x15);
        Unk61ECRec *recs6 = g_GameData->unk61EC;
        if (recs6[6].flag || recs6[6].unk0_4) {
            Map_DrawFarmBuilding(self, 0, 0, 9, recs6[6].paletteVariant, recs6[6].unk0_4 ? 1 : 0);
            if (recs6[6].flag) {
                MapExtra_Init(&self->unk68, 4, 0xa9, 0xa, self->mainScreen);
            }
        }
    } else if (id == 6) {
        Map_AddAnim(self, 0);
        Map_AddAnim(self, 0x1f);
        if (GetEventFlag(0xdb) || Child_Exists()) {
            Map_ApplyPatchSet(self, 0x14);
            Map_AddAnim(self, 0x16);
            MapExtra_Init(&self->unk68, 5, 0x550, 0x80, self->mainScreen);
            MapExtra_Init(&self->unk9C, 5, 0x570, 0x88, self->mainScreen);
        }
        if (Child_Exists()) {
            Map_ApplyPatchSet(self, 0x15);
            Map_AddAnim(self, 0x17);
            Map_AddAnim(self, 0x18);
            Map_AddAnim(self, 0x19);
            Map_AddAnim(self, 0x1a);
            Map_AddAnim(self, 0x1b);
            Map_AddAnim(self, 0x1c);
            Map_AddAnim(self, 0x1d);
            Map_AddAnim(self, 0x1e);
        }
        for (int i = 0; i < 3; i++) {
            Map_PlaceObstacle(self, i);
        }
    } else if (id == 7) {
        Map_AddAnim(self, 0);
        Map_AddAnim(self, 0x20);
        Map_AddAnim(self, 0x21);
        Map_AddAnim(self, 0x22);
        Map_AddAnim(self, 0x23);
        Map_AddAnim(self, 0x24);
        Map_AddAnim(self, 0x25);
        Map_AddAnim(self, 0x26);
        Map_AddAnim(self, 0x27);
        Map_AddAnim(self, 0x28);
        Map_AddAnim(self, 0x29);
        Map_AddAnim(self, 0x2a);
        Map_AddAnim(self, 0x2b);
        Map_AddAnim(self, 0x2c);
        Map_AddAnim(self, 0x2d);
        Map_AddAnim(self, 0x2e);
        Map_AddAnim(self, 0x2f);
        for (int i = 3; i < 10; i++) {
            Map_PlaceObstacle(self, i);
        }
        if (GetEventFlag(0x284)) {
            Map_ApplyPatchSet(self, 0x16);
        }
    } else if (id >= 0x39 && id < 0x41) {
        MineGrid_Setup(self);
    } else if (id == 8) {
        Map_AddAnim(self, 0);
        Map_AddAnim(self, 0x30);
        Map_AddAnim(self, 0x31);
        Map_AddAnim(self, 0x32);
        if (season == 3) {
            return;
        }
        u16 tile = s_Map_SetupObjects_0[season];
        Map_DrawFieldTileRect(self, 0x14, 3, 6, 6, tile);
        Map_DrawFieldTileRect(self, 0xc, 0x17, 0xb, 4, tile);
        Map_DrawFieldTileRect(self, 0x18, 0x17, 0xb, 4, tile);
        Map_DrawFieldTileRect(self, 0x24, 0x17, 0xb, 4, tile);
        Map_DrawFieldTileRect(self, 0xc, 0x1d, 0xb, 4, tile);
        Map_DrawFieldTileRect(self, 0x18, 0x1d, 0xb, 4, tile);
        Map_DrawFieldTileRect(self, 0x24, 0x1d, 0xb, 4, tile);
    } else if (id == 0x28) {
        MapExtra_Init(&self->unk68, 2, 0x80, 0x78, self->mainScreen);
    } else if (id == 9) {
        Map_AddAnim(self, 0);
        Map_AddAnim(self, 1);
        if (GetEventFlag(0x282)) {
            Map_ApplyPatchSet(self, 0x1b);
            Map_AddAnim(self, 0x33);
            MapExtra_Init(&self->unk68, 5, 0x1a0, 0x118, self->mainScreen);
            MapExtra_Init(&self->unk9C, 5, 0x1c0, 0x120, self->mainScreen);
        }
        if (GetEventFlag(0x283)) {
            Map_ApplyPatchSet(self, 0x1c);
        }
    } else if (id == 0x2d) {
        if (GameFlag_Test(0x6be)) {
            Map_ApplyPatchSet(self, 0x1d);
        }
        Map_ApplyPatchSet(self, 0x1f);
        Map_ApplyPatchSet(self, 0x21);
        Map_ApplyPatchSet(self, 0x23);
        Map_ApplyPatchSet(self, 0x25);
        Map_ApplyPatchSet(self, 0x27);
        Map_ApplyPatchSet(self, 0x29);
        Map_ApplyPatchSet(self, 0x2b);
        if (GameFlag_Test(0x6bf)) {
            Map_ApplyPatchSet(self, 0x2d);
            Map_ApplyPatchSet(self, 0x1e);
        }
        MapExtra_Init(&self->unk68, 3, 0x38, 0x48, self->mainScreen);
    } else if (id == 0x2e) {
        Map_AddAnim(self, 0x34);
    }
}


// 0x020ee44c
void Map_SetScrollBounds(Map *self, int x, int y, int w, int h) {
    self->minX = x << 8;
    self->minY = y << 8;
    self->maxX = (x + w - 0x100) << 8;
    self->maxY = (y + h - 0xc0) << 8;
}

// 0x020ee488
void Map_ResetScrollBounds(Map *self) {
    Map_SetScrollBounds(self, 0, 0, self->width << 3, self->height << 3);
}

// 0x020ee4b0
void Map_CenterOn(Map *self, s32 x, s32 y) {
    x -= 0x8000;
    y -= 0x6000;
    if (x < self->minX) {
        x = self->minX;
    } else if (self->maxX < x) {
        x = self->maxX;
    }
    self->scrollX = x;
    if (y < self->minY) {
        y = self->minY;
    } else if (self->maxY < y) {
        y = self->maxY;
    }
    self->scrollY = y;
}

// 0x020ee4fc
BOOL Map_IsOnScreen(Map *self, s32 x, s32 y, s32 margin) {
    if ((u32)(x - (self->scrollX - margin)) < (u32)(margin + 0x10000) &&
        (u32)(y - (self->scrollY - margin)) < (u32)(margin + 0xc000)) {
        return TRUE;
    }
    return FALSE;
}

// 0x020ee53c
u8 Map_GetAttr(Map *self, u32 x, u32 y) {
    if (x < self->width && y < self->height) {
        return (self->attr + self->width * y)[x];
    }
    return 0;
}

// 0x020ee564
u8 Map_GetAttrNoBlock3x(Map *self, u32 x, u32 y) {
    if (x < self->width && y < self->height) {
        u8 a = (self->attr + self->width * y)[x];
        if ((a & 0xf0) == 0x30) {
            a &= ~1;
        }
        return a;
    }
    return 0;
}

// 0x020ee5a0
void Map_SetAttrRect(Map *self, int x, int y, int w, int h, int add, int mask) {
    u8 *p = self->attr + self->width * y + x;
    mask = (u8)~mask;
    for (int j = 0; j < h; j++) {
        for (int i = 0; i < w; i++) {
            *p &= mask;
            *p += add;
            p++;
        }
        p += self->width - w;
    }
}

// 0x020ee624
void Map_SetBuildingAttr2x2(Map *self, int x, int y) {
    Map_SetAttrRect(self, x, y, 2, 2, 0x42, 0xf2);
}

// 0x020ee650
u16 *Map_GetPatch(Map *self, u16 patch) {
    PatchIndex *blk = (PatchIndex *)self->patches;
    PatchIndex *set = (PatchIndex *)((u8 *)blk + blk->offsets[(patch >> 8) & 0xf]);
    return (u16 *)((u8 *)set + set->offsets[patch & 0xff]);
}

// 0x020ee67c
void Map_CopyPatch(Map *self, u16 *patch, u16 *dst) {
    u16 hdr = *patch++;
    u32 w = hdr & 0xff;
    u32 h = hdr >> 8;
    for (u32 j = 0; j < h; j++) {
        for (u32 i = 0; i < w; i++) {
            *dst++ = *patch++;
        }
        dst += self->width - w;
    }
}

// 0x020ee6d4
void Map_ClearCells(Map *self, u16 *dst, u32 w, u32 h) {
    for (u32 j = 0; j < h; j++) {
        for (u32 i = 0; i < w; i++) {
            *dst++ = 0;
        }
        dst += self->width - w;
    }
}

// 0x020ee724
void Map_PutPatch(Map *self, int x, int y, int patch) {
    u16 *src = Map_GetPatch(self, patch);
    Map_CopyPatch(self, src, Map_GetCell(self, patch >> 12, x, y));
}

// 0x020ee770
void Map_ErasePatch(Map *self, int x, int y, int patch) {
    u16 hdr = *Map_GetPatch(self, patch);
    Map_ClearCells(self, Map_GetCell(self, patch >> 12, x, y), hdr & 0xff, hdr >> 8);
}

// 0x020ee7c0
void Map_DrawFarmBuilding(Map *self, int x, int y, int kind, int state, int flag) {
    int tx = x * 2;
    int ty = y * 2;
    switch (kind) {
    case 0:
        switch (state) {
        case 0:
            return;
        case 1:
            Map_PutPatch(self, 0x2d, 0x37, 0x2300);
            Map_PutPatch(self, 0x2d, 0x3c, 0x1301);
            Map_PutPatch(self, 0x2d, 0x39, 8);
            Map_SetAttrRect(self, 0x2d, 0x3b, 0x10, 7, 2, 0xf);
            break;
        case 2:
            Map_ClearCells(self, Map_GetCell(self, 2, 0x3e, 0x36), 7, 9);
            Map_PutPatch(self, 0x2d, 0x36, 0x2302);
            Map_PutPatch(self, 0x2d, 0x3c, 0x1303);
            Map_PutPatch(self, 0x2d, 0x39, 9);
            Map_SetAttrRect(self, 0x2d, 0x3b, 0x18, 7, 2, 0xf);
            break;
        }
        break;
    case 3:
        Map_PutPatch(self, tx + 1, ty - 2, state + 0x2100);
        Map_PutPatch(self, tx + 1, ty + 3, state + 0x1104);
        Map_PutPatch(self, tx, ty, 10);
        Map_SetAttrRect(self, tx, ty, 8, 10, 0, 0xff);
        Map_SetAttrRect(self, tx + 1, ty + 2, 6, 6, 2, 0xff);
        Map_SetBuildingAttr2x2(self, tx + 1, ty + 8);
        break;
    case 1:
        Map_PutPatch(self, tx + 1, ty - 2, state + 0x2210);
        Map_PutPatch(self, tx + 1, ty + 3, state + 0x1214);
        Map_PutPatch(self, tx, ty, 0xd);
        Map_SetAttrRect(self, tx, ty, 0xc, 0xc, 0, 0xff);
        Map_SetAttrRect(self, tx + 1, ty + 2, 10, 8, 2, 0xff);
        Map_SetBuildingAttr2x2(self, tx + 1, ty + 10);
        Map_PutPatch(self, tx + 4, ty + 6, 0x1c);
        if (flag) {
            return;
        }
        Map_SetAttrRect(self, tx + 4, ty + 8, 4, 1, 0x10, 0xf0);
        Map_SetAttrRect(self, tx + 4, ty + 10, 4, 1, 0x20, 0xf0);
        break;
    case 2:
        Map_PutPatch(self, tx + 1, ty - 2, state + 0x2108);
        Map_PutPatch(self, tx + 1, ty + 5, state + 0x110c);
        Map_PutPatch(self, tx, ty, 0xb);
        Map_SetAttrRect(self, tx, ty, 10, 0xc, 0, 0xff);
        Map_SetAttrRect(self, tx + 1, ty + 2, 8, 8, 2, 0xff);
        Map_SetBuildingAttr2x2(self, tx + 1, ty + 10);
        Map_PutPatch(self, tx + 3, ty + 6, 0x16);
        if (flag) {
            return;
        }
        Map_SetAttrRect(self, tx + 4, ty + 8, 2, 1, 0x10, 0xf0);
        Map_SetAttrRect(self, tx + 4, ty + 10, 2, 1, 0x20, 0xf0);
        break;
    case 4:
    case 5:
    case 6: {
        int i = kind - 4;
        Map_PutPatch(self, tx + 1, ty - 2, state + s_ShedPatches[i].a);
        Map_PutPatch(self, tx + 1, ty + 3, state + s_ShedPatches[i].b);
        Map_PutPatch(self, tx, ty, 0xc);
        Map_SetAttrRect(self, tx, ty, 8, 10, 0, 0xff);
        Map_SetAttrRect(self, tx + 1, ty + 2, 6, 6, 2, 0xff);
        Map_SetBuildingAttr2x2(self, tx + 1, ty + 8);
        if (flag) {
            return;
        }
        Map_SetAttrRect(self, tx + 3, ty + 6, 2, 2, 0x40, 0xf0);
        break;
    }
    case 7:
        Map_PutPatch(self, tx + 1, ty - 2, state + 0x2200);
        Map_PutPatch(self, tx + 1, ty + 4, state + 0x1204);
        Map_PutPatch(self, tx, ty, 0xc);
        Map_SetAttrRect(self, tx, ty, 8, 10, 0, 0xff);
        Map_SetAttrRect(self, tx + 1, ty + 2, 6, 6, 2, 0xff);
        Map_SetBuildingAttr2x2(self, tx + 1, ty + 8);
        Map_PutPatch(self, tx + 2, ty + 4, 0x18);
        if (flag) {
            return;
        }
        Map_SetAttrRect(self, tx + 3, ty + 6, 2, 1, 0x10, 0xf0);
        Map_SetAttrRect(self, tx + 3, ty + 8, 2, 1, 0x20, 0xf0);
        break;
    case 8:
        Map_PutPatch(self, tx + 1, ty - 2, state + 0x2208);
        Map_PutPatch(self, tx + 1, ty + 3, state + 0x120c);
        Map_PutPatch(self, tx, ty, 0xc);
        Map_SetAttrRect(self, tx, ty, 8, 10, 0, 0xff);
        Map_SetAttrRect(self, tx + 1, ty + 2, 6, 6, 2, 0xff);
        Map_SetBuildingAttr2x2(self, tx + 1, ty + 8);
        Map_PutPatch(self, tx + 2, ty + 4, 0x1a);
        if (flag) {
            return;
        }
        Map_SetAttrRect(self, tx + 3, ty + 6, 2, 1, 0x10, 0xf0);
        Map_SetAttrRect(self, tx + 3, ty + 8, 2, 1, 0x20, 0xf0);
        break;
    case 9:
        Map_PutPatch(self, 0x10, 0, state + 0x2100);
        Map_PutPatch(self, 0x11, 7, state + 0x1104);
        Map_PutPatch(self, 0x10, 8, 0);
        Map_SetAttrRect(self, 0x11, 7, 8, 6, 2, 0xf);
        if (flag) {
            return;
        }
        Map_SetAttrRect(self, 0x14, 0xb, 2, 1, 0x10, 0xf0);
        Map_SetAttrRect(self, 0x14, 0xd, 2, 1, 0x20, 0xf0);
        break;
    case 10:
        Map_PutPatch(self, 0x2a, 0, 0x18);
        Map_SetAttrRect(self, 0x2b, 7, 7, 4, 2, 0xf);
        Map_PutPatch(self, 0x2c, 0xb, 0x1119);
        Map_PutPatch(self, 0x2d, 6, state + 0x1b);
        Map_PutPatch(self, 0x2d, 6, 0x1116);
        if (flag) {
            return;
        }
        Map_SetAttrRect(self, 0x2d, 8, 3, 3, 0x40, 0xf0);
        break;
    case 11: {
        Map_PutPatch(self, 0x30, 0, 0x19);
        Map_SetAttrRect(self, 0x31, 7, 7, 4, 2, 0xf);
        Map_PutPatch(self, 0x32, 0xb, 0x111a);
        Map_PutPatch(self, 0x33, 6, state + 0x1b);
        Map_PutPatch(self, 0x33, 6, 0x1116);
        if (!flag) {
            Map_SetAttrRect(self, 0x33, 8, 3, 3, 0x40, 0xf0);
        }
        Unk61ECRec *recs = g_GameData->unk61EC;
        if (recs[7].flag || recs[7].unk0_4) {
            Map_PutPatch(self, 0x30, 0, 0x1a);
        }
        break;
    }
    case 12:
    case 13:
    case 14:
        Map_PutPatch(self, 0x35, 0xf, 0x23);
        Map_PutPatch(self, 0x36, 0xd, 0x111b);
        Map_PutPatch(self, 0x35, 0xd, 0x211c);
        Map_SetAttrRect(self, 0x35, 0xf, 6, 7, 2, 0xf);
        Map_SetAttrRect(self, 0x36, 0xf, 4, 5, 0, 0xf);
        if (flag) {
            return;
        }
        Map_SetAttrRect(self, 0x36, 0x13, 4, 1, 0x10, 0xf0);
        break;
    case 15:
        Map_AddAnim(self, 10);
        Map_SetAttrRect(self, tx, ty, 6, 8, 0, 0xff);
        if (!flag) {
            Map_SetAttrRect(self, tx, ty, 6, 8, 0x40, 0xff);
        }
        Map_SetAttrRect(self, tx + 1, ty + 1, 4, 6, 0x71, 0xff);
        break;
    }
}

// 0x020ef368
void Map_PlaceFixture(Map *self, int index) {
    int level = Building_GetHouseLevel();
    switch (index) {
    case 0:
        Map_PutPatch(self, 0x16, 0x12, 1);
        Map_PutPatch(self, 0x17, 0x12, 0x1100);
        Map_PutPatch(self, 0x17, 0x11, 0x2101);
        Map_SetAttrRect(self, 0x17, 0x12, 3, 4, 0x42, 0xff);
        break;
    case 1:
        Map_PutPatch(self, 0x1a, 0x12, 2);
        Map_PutPatch(self, 0x1b, 0x12, 0x1103);
        Map_PutPatch(self, 0x1b, 0x11, 0x2104);
        Map_SetAttrRect(self, 0x1b, 0x12, 3, 4, 0x42, 0xff);
        if (House_HasFurniture(0)) {
            Map_PutPatch(self, 0x1a, 0x12, 3);
            Map_SetAttrRect(self, 0x1a, 0x12, 1, 4, 2, 2);
        }
        if (level == 0) {
            Map_SetAttrRect(self, 0x1e, 0x12, 1, 4, 2, 2);
        } else {
            Map_PutPatch(self, 0x1e, 0x12, 10);
        }
        break;
    case 2:
        if (level == 0) {
            Map_PutPatch(self, 0xe, 0xc, 0x2106);
            Map_PutPatch(self, 0xe, 0xd, 0x1107);
            Map_PutPatch(self, 0xe, 0xd, 4);
            Map_SetAttrRect(self, 0xe, 0xd, 4, 3, 0x42, 0xff);
        }
        break;
    case 3:
        Map_PutPatch(self, 0xf, 4, 5);
        Map_PutPatch(self, 0xf, 7, 6);
        Map_SetAttrRect(self, 0xf, 7, 4, 1, 0x42, 0xff);
        break;
    case 4:
        Map_PutPatch(self, 0xf, 3, 0x1108);
        break;
    case 5:
        Map_PutPatch(self, 0x17, 3, 0x1109);
        Map_PutPatch(self, 0x16, 7, 7);
        Map_SetAttrRect(self, 0x17, 7, 2, 1, 0x42, 0xff);
        break;
    case 6:
        if (GameVar_Get(0x97) == 0) {
            Map_PutPatch(self, 0x13, 3, 8);
        } else {
            Map_PutPatch(self, 0x13, 3, 9);
        }
        break;
    case 7:
        Map_PutPatch(self, 0x19, 7, 0xb);
        Map_PutPatch(self, 0x1b, 7, 0xc);
        Map_PutPatch(self, 0x1c, 7, 0xd);
        Map_PutPatch(self, 0x19, 2, 0x110a);
        Map_SetAttrRect(self, 0x19, 7, 4, 1, 0x42, 0xff);
        if (House_HasFurniture(5)) {
            Map_PutPatch(self, 0x19, 7, 0xe);
        }
        break;
    case 8:
        Map_PutPatch(self, 0x1c, 7, 0x10);
        Map_PutPatch(self, 0x1e, 7, 0x11);
        Map_PutPatch(self, 0x20, 7, 0x12);
        Map_PutPatch(self, 0x1d, 3, 0x110c);
        Map_SetAttrRect(self, 0x1d, 7, 4, 1, 0x42, 0xff);
        if (House_HasFurniture(7)) {
            Map_PutPatch(self, 0x1c, 7, 0xf);
        }
        break;
    case 9:
        Map_PutPatch(self, 0x20, 5, 0x14);
        Map_PutPatch(self, 0x23, 1, 0x110e);
        Map_PutPatch(self, 0x23, 5, 0x111d);
        Map_PutPatch(self, 0x21, 9, 0x111e);
        Map_PutPatch(self, 0x25, 5, 0x111f);
        Map_PutPatch(self, 0x27, 9, 0x1120);
        Map_PutPatch(self, 0x27, 0xb, 0x1121);
        Map_SetAttrRect(self, 0x21, 7, 2, 6, 0x42, 0xff);
        Map_SetAttrRect(self, 0x23, 7, 4, 2, 0x42, 0xff);
        Map_SetAttrRect(self, 0x27, 7, 2, 8, 0x42, 0xff);
        if (House_HasFurniture(8)) {
            Map_PutPatch(self, 0x20, 7, 0x13);
        }
        if (level == 2) {
            Map_PutPatch(self, 0x29, 5, 0x15);
        }
        break;
    case 10:
        Map_PutPatch(self, 0x23, 5, 0x110f);
        break;
    case 11:
        Map_PutPatch(self, 0x21, 9, 0x1110);
        break;
    case 12:
        Map_PutPatch(self, 0x25, 5, 0x1111);
        break;
    case 13:
        Map_PutPatch(self, 0x27, 9, 0x1112);
        break;
    case 14:
        Map_PutPatch(self, 0x27, 0xb, 0x1113);
        break;
    case 15:
        Map_PutPatch(self, 1, 6, 0x16);
        Map_PutPatch(self, 1, 5, 0x1114);
        Map_SetAttrRect(self, 1, 7, 6, 5, 0x42, 0xff);
        break;
    case 16:
        break;
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22: {
        int i = index - 0x11;
        Map_PutPatch(self, i * 4 + 4, 7, 1);
        Map_PutPatch(self, i * 4 + 4, 6, i + 0x1100);
        Map_SetAttrRect(self, i * 4 + 4, 9, 4, 2, 0x40, 0xf0);
        break;
    }
    }
}

// 0x020efb34
void Map_ApplyPatchSet(Map *self, u16 index) {
    switch (index) {
    case 0:
    case 1: {
        int patch = index == 0 ? 0 : 0x24;
        Map_PutPatch(self, Building_GetHouseLevel() != 2 ? 1 : 7, 7, patch);
        break;
    }
    case 2:
        Map_ErasePatch(self, 0x1a, 0xf, 0x2102);
        Map_PutPatch(self, 0x17, 0x11, 0x2101);
        break;
    case 3:
        Map_ErasePatch(self, 0x17, 0x11, 0x2101);
        Map_PutPatch(self, 0x1a, 0xf, 0x2102);
        break;
    case 4:
        Map_ErasePatch(self, 0x1e, 0xf, 0x2105);
        Map_PutPatch(self, 0x1b, 0x11, 0x2104);
        break;
    case 5:
        Map_ErasePatch(self, 0x1b, 0x11, 0x2104);
        Map_PutPatch(self, 0x1e, 0xf, 0x2105);
        break;
    case 6:
        Map_PutPatch(self, 0x19, 2, 0x110a);
        break;
    case 7:
        Map_PutPatch(self, 0x19, 2, 0x110b);
        break;
    case 8:
        Map_PutPatch(self, 0x1d, 3, 0x110c);
        break;
    case 9:
        Map_PutPatch(self, 0x1d, 3, 0x110d);
        break;
    case 10: {
        int v = g_GameData->unk61EC[7].paletteVariant;
        Map_PutPatch(self, 0x2d, 6, 0x1116);
        Map_PutPatch(self, 0x2d, 6, v + 0x1b);
        break;
    }
    case 11: {
        int v = g_GameData->unk61EC[7].paletteVariant;
        Map_PutPatch(self, 0x2d, 6, 0x1117);
        Map_PutPatch(self, 0x2d, 6, v + 0x1f);
        break;
    }
    case 12: {
        int v = g_GameData->unk61EC[8].paletteVariant;
        Map_PutPatch(self, 0x33, 6, 0x1116);
        Map_PutPatch(self, 0x33, 6, v + 0x1b);
        break;
    }
    case 13: {
        int v = g_GameData->unk61EC[8].paletteVariant;
        Map_PutPatch(self, 0x33, 6, 0x1118);
        Map_PutPatch(self, 0x33, 6, v + 0x1f);
        break;
    }
    case 14: {
        int v = Basement_GetSeasonStone(self->id - 0x30);
        if (v != -1) {
            Map_PutPatch(self, 0x17, 8, v + 0xe7e);
        } else {
            Map_ErasePatch(self, 0x17, 8, 0x1000);
        }
        break;
    }
    case 15:
        Map_PutPatch(self, 0x1e, 0x25, 0);
        Map_PutPatch(self, 0x1e, 0x25, 0x1100);
        Map_SetAttrRect(self, 0x1e, 0x25, 4, 4, 2, 2);
    case 18:
    case 19:
        Map_PutPatch(self, 0x15, 0x1c, 1);
        Map_PutPatch(self, 0x15, 0x1c, 0x1101);
        Map_SetAttrRect(self, 0x16, 0x1c, 0x14, 4, 2, 2);
        if (index == 0x12) {
            return;
        }
        Map_SetAttrRect(self, 0x16, 0x1e, 0x14, 2, 0x40, 0xf0);
        break;
    case 16:
        Map_PutPatch(self, 0xb, 0x18, 2);
        Map_PutPatch(self, 0xb, 0x18, 0x1102);
        Map_SetAttrRect(self, 0xc, 0x18, 6, 3, 2, 2);
        break;
    case 17:
        Map_PutPatch(self, 0x19, 0x1e, 3);
        Map_PutPatch(self, 0x1a, 0x1c, 0x1113);
        Map_SetAttrRect(self, 0x1b, 0x1b, 0xa, 6, 2, 2);
        Map_SetAttrRect(self, 0x1a, 0x21, 0xc, 2, 2, 2);
        Map_SetAttrRect(self, 0x1f, 0x23, 2, 1, 2, 2);
        break;
    case 20:
        Map_PutPatch(self, 0xa1, 0xd, 4);
        Map_PutPatch(self, 0xa1, 0xa, 0x2100);
        Map_PutPatch(self, 0xa1, 0xa, 0x1101);
        Map_SetAttrRect(self, 0xa3, 0xe, 0xa, 1, 2, 2);
        Map_SetAttrRect(self, 0xa3, 0xf, 4, 0xb, 2, 2);
        Map_SetAttrRect(self, 0xa7, 0xf, 0xb, 0xa, 2, 2);
        Map_SetAttrRect(self, 0xb0, 0xe, 2, 2, 0x42, 0xf2);
        Map_SetAttrRect(self, 0xa1, 0x18, 2, 2, 0x42, 0xf2);
        Map_SetAttrRect(self, 0xa4, 0x1a, 2, 1, 0x20, 0xf0);
        Map_SetAttrRect(self, 0xa4, 0x18, 2, 1, 0xc0, 0xf0);
        Map_SetAttrRect(self, 0xa8, 0xf, 8, 5, 1, 3);
        Map_SetAttrRect(self, 0xa9, 0x11, 6, 4, 0x71, 0xf3);
        Map_SetAttrRect(self, 0xac, 0xf, 4, 2, 0x40, 0xf0);
        break;
    case 21:
        Map_PutPatch(self, 0x72, 0x19, 8);
        Map_PutPatch(self, 0x7a, 0x19, 9);
        Map_PutPatch(self, 0x7e, 0x1b, 0x2102);
        Map_PutPatch(self, 0x83, 0x26, 0x2103);
        Map_PutPatch(self, 0x7b, 0x22, 0x1104);
        Map_SetAttrRect(self, 0x77, 0x1c, 3, 5, 2, 2);
        Map_SetAttrRect(self, 0x76, 0x1d, 5, 3, 2, 2);
        Map_SetAttrRect(self, 0x92, 0x1c, 3, 5, 2, 2);
        Map_SetAttrRect(self, 0x91, 0x1d, 5, 3, 2, 2);
        Map_SetAttrRect(self, 0x75, 0x2d, 3, 5, 2, 2);
        Map_SetAttrRect(self, 0x74, 0x2e, 5, 3, 2, 2);
        Map_SetAttrRect(self, 0x94, 0x2d, 3, 5, 2, 2);
        Map_SetAttrRect(self, 0x93, 0x2e, 5, 3, 2, 2);
        Map_SetAttrRect(self, 0x82, 0x1f, 8, 1, 2, 2);
        Map_SetAttrRect(self, 0x81, 0x20, 0xa, 1, 2, 2);
        Map_SetAttrRect(self, 0x7f, 0x21, 0xe, 1, 2, 2);
        Map_SetAttrRect(self, 0x7c, 0x22, 0x14, 5, 2, 2);
        Map_SetAttrRect(self, 0x7b, 0x27, 0x16, 2, 2, 2);
        Map_SetAttrRect(self, 0x7d, 0x29, 0x12, 5, 2, 2);
        Map_SetAttrRect(self, 0x82, 0x2e, 8, 3, 2, 2);
        Map_SetAttrRect(self, 0x85, 0x2d, 2, 2, 0, 3);
        Map_SetAttrRect(self, 0x83, 0x2f, 6, 2, 0, 3);
        Map_SetAttrRect(self, 0x85, 0x2d, 2, 1, 0x10, 0xf0);
        Warp_MoveTo(6, 3, 0x85, 0x2d);
        break;
    case 22:
        Map_ClearCells(self, Map_GetCell(self, 1, 0x18, 0xf), 6, 6);
        Map_SetAttrRect(self, 0x18, 0xf, 6, 6, 0, 0xf2);
        break;
    case 23:
        Map_PutPatch(self, 2, 2, 0x1005);
        Map_SetAttrRect(self, 3, 4, 2, 4, 0, 3);
        break;
    case 24:
        Map_PutPatch(self, 0xa, 2, 0x1005);
        Map_SetAttrRect(self, 0xb, 4, 2, 4, 0, 3);
        break;
    case 25:
        Map_PutPatch(self, 0x12, 2, 0x1005);
        Map_SetAttrRect(self, 0x13, 4, 2, 4, 0, 3);
        break;
    case 26:
        Map_PutPatch(self, 0x1a, 2, 0x1005);
        Map_SetAttrRect(self, 0x1b, 4, 2, 4, 0, 3);
        break;
    case 27:
        Map_PutPatch(self, 0x2b, 0x20, 4);
        Map_PutPatch(self, 0x2c, 0x1d, 0x2101);
        Map_PutPatch(self, 0x2b, 0x20, 0x1100);
        Map_SetAttrRect(self, 0x2d, 0x21, 9, 1, 2, 2);
        Map_SetAttrRect(self, 0x2d, 0x22, 4, 0xb, 2, 2);
        Map_SetAttrRect(self, 0x31, 0x22, 0xb, 0xa, 2, 2);
        Map_SetAttrRect(self, 0x3a, 0x21, 2, 2, 0x42, 0xf2);
        Map_SetAttrRect(self, 0x2b, 0x2b, 2, 2, 0x42, 0xf2);
        Map_SetAttrRect(self, 0x2e, 0x2d, 2, 1, 0x20, 0xf0);
        Map_SetAttrRect(self, 0x2e, 0x2b, 2, 1, 0xc0, 0xf0);
        Map_SetAttrRect(self, 0x32, 0x22, 8, 5, 1, 3);
        Map_SetAttrRect(self, 0x33, 0x24, 6, 4, 0x71, 0xf3);
        Map_SetAttrRect(self, 0x36, 0x22, 4, 2, 0x40, 0xf0);
        break;
    case 28:
        Map_ClearCells(self, Map_GetCell(self, 1, 0x57, 0xf), 6, 6);
        Map_SetAttrRect(self, 0x57, 0xf, 6, 6, 0, 0xf2);
        break;
    case 29:
        Map_PutPatch(self, 0x14, 0, 0);
        Map_PutPatch(self, 0x13, 3, 0x1104);
        Map_PutPatch(self, 0x14, 0, 0x2105);
        break;
    case 30:
        Map_PutPatch(self, 0x23, 0, 1);
        Map_PutPatch(self, 0x24, 0, 0x2106);
        Map_SetAttrRect(self, 0x25, 5, 5, 3, 0, 3);
        break;
    case 31:
    case 32:
    case 33:
    case 34:
    case 35:
    case 36: {
        int i = index - 0x1f;
        Map_PutPatch(self, 0xe, (i & 0xfe) * 2 + 8, i + 2);
        Map_PutPatch(self, 0xe, (i & 0xfe) * 2 + 8, 0x1100);
        break;
    }
    case 37:
    case 38:
    case 39:
    case 40:
    case 41:
    case 42:
    case 43:
    case 44: {
        int i = index - 0x25;
        Map_PutPatch(self, 0x1e, (i & 0xfe) * 2 + 8, i + 8);
        Map_PutPatch(self, 0x1e, (i & 0xfe) * 2 + 8, 0x1102);
        break;
    }
    case 45:
        Map_PutPatch(self, 0xe, 0x14, 0x10);
        break;
    }
}

// 0x020f0a74
void Map_PutPatchList(Map *self, int index, u16 *patches, u8 *list, int size) {
    u16 p0 = patches[index * 2];
    u16 p1 = patches[index * 2 + 1];
    for (int i = 0; i < size; i += 3) {
        u8 y = list[i + 1];
        u8 x = list[i];
        u8 kind = list[i + 2];
        Map_PutPatch(self, x, y, p0);
        if (kind == 2) {
            Map_PutPatch(self, x, y, p1);
        }
    }
}

// 0x020f0afc
void Map_PutTallPatchList(Map *self, int index, u16 *patches, u8 *list, int size) {
    int p0 = patches[index * 2];
    int p1 = patches[index * 2 + 1];
    for (int i = 0; i < size; i += 3) {
        u8 y = list[i + 1];
        u8 x = list[i];
        Map_PutPatch(self, x, y, p1);
        Map_PutPatch(self, x, y + 1, p0);
    }
}

// 0x020f0b74
void Map_SetDoor(Map *self, int door, int open) {
    int x;
    int y;
    int patch;
    if ((u32)door >= 0x54) {
        return;
    }
    int index = door >> 1;
    const DoorRec *rec = &s_DoorPatches[index];
    int side = door & 1;
    if (side == 0) {
        if (rec->map[0] != self->id) {
            return;
        }
    } else if (rec->map[1] != self->id) {
        return;
    }
    x = rec->x;
    y = rec->y;
    patch = rec->patch;
    if (x == 2) {
        Map_ApplyPatchSet(self, patch + (open != 0));
        Sound_PlaySeq(open ? 0xc1 : 0xc2, 2);
        return;
    }
    if (x == 1) {
        if (index == 0xb) {
            Unk61ECRec *recs = g_GameData->unk61EC;
            x = recs[4].pos.x * 2 + 2;
            y = recs[4].pos.y * 2 + 4;
        } else if (index == 0xc) {
            Unk61ECRec *recs = g_GameData->unk61EC;
            x = recs[5].pos.x * 2 + 2;
            y = recs[5].pos.y * 2 + 4;
        } else {
            FarmBuildingRec *b = &((FarmBuildingRec *)g_GameData->farmBuildings)[(u32)(index + 0x34) - 0x41];
            int bx = b->x * 2;
            int by = b->y * 2;
            if (b->type == 1) {
                x = bx + 4;
                y = by + 6;
                patch = 0x1c;
            } else {
                x = bx + 3;
                y = by + 6;
                patch = 0x16;
            }
        }
    }
    if (side != 0 || Map_IsOnScreen(self, (x + 2) << 11, (y + 2) << 11, 0x800)) {
        Sound_PlaySeq(open ? 0xc1 : 0xc2, 2);
    }
    if (side == 0) {
        Map_PutPatch(self, x, y, (u16)(patch + (open != 0)));
    }
}

// 0x020f0d4c
void Map_PlaceObstacle(Map *self, int index) {
    if (GameFlag_Test(index)) {
        return;
    }
    const MapObstacle *rec = &s_MapObstacles[index];
    Map_PutPatch(self, rec->x, rec->y, rec->patch);
    u16 hdr = *Map_GetPatch(self, rec->patch);
    Map_SetAttrRect(self, rec->x, rec->y, hdr & 0xff, hdr >> 8, 0x41, 0xf3);
}

// 0x020f0dd4
void Map_RemoveObstacle(Map *self, int index) {
    GameFlag_Set(index);
    const MapObstacle *rec = &s_MapObstacles[index];
    Map_ErasePatch(self, rec->x, rec->y, rec->patch);
    u16 hdr = *Map_GetPatch(self, rec->patch);
    Map_SetAttrRect(self, rec->x, rec->y, hdr & 0xff, hdr >> 8, 0, 0xf3);
    switch (index) {
    case 0:
    case 1:
        MapIcons_Spawn(g_MapIcons, self->id, 7, (rec->x << 11) + 0x1000, (rec->y << 11) + 0x2000);
        break;
    case 3:
    case 4:
    case 5:
        MapIcons_Spawn(g_MapIcons, self->id, 8, (rec->x << 11) + 0x1000, (rec->y << 11) + 0x2000);
        break;
    case 2:
    case 6:
    case 7:
    case 8:
    case 9:
        MapIcons_Spawn(g_MapIcons, self->id, 9, (rec->x << 11) + 0x1000, (rec->y << 11) + 0x2000);
        break;
    }
}

// 0x020f0f4c
void Map_DrawFieldTile(Map *self, int x, int y, int patch) {
    int tx = x * 2;
    int ty = y * 2;
    u16 *src = Map_GetPatch(self, patch);
    u32 kind = patch >> 12;
    if (kind < 3) {
        Map_CopyPatch(self, src, Map_GetCell(self, kind, tx, ty));
    } else if (kind == 3) {
        u16 *dst = Map_GetCell(self, 2, tx, ty - 1);
        dst[0] = src[1];
        dst[1] = src[2];
        dst = dst + self->width - self->width * self->height;
        dst[0] = src[3];
        dst[1] = src[4];
        dst += self->width;
        dst[0] = src[5];
        dst[1] = src[6];
        Map_SetAttrRect(self, tx, ty, 2, 2, 0x31, 0xf1);
    } else if (kind == 4) {
        Map_CopyPatch(self, src, Map_GetCell(self, 2, tx - 1, ty - 4));
        src = Map_GetPatch(self, 0xb50a);
        Map_CopyPatch(self, src, Map_GetCell(self, 1, tx, ty));
        Map_SetAttrRect(self, tx, ty, 4, 4, 0x31, 0xf1);
    } else if (kind == 5) {
        Map_CopyPatch(self, src, Map_GetCell(self, 2, tx - 1, ty - 4));
        src = Map_GetPatch(self, 0xb50b);
        Map_CopyPatch(self, src, Map_GetCell(self, 1, tx, ty));
        Map_SetAttrRect(self, tx, ty, 4, 4, 0x31, 0xf1);
    } else if (kind == 6) {
        u16 *dst = Map_GetCell(self, 2, tx, ty - 1);
        dst[0] = 0;
        dst[1] = 0;
        dst = dst + self->width - self->width * self->height;
        dst[0] = 0;
        dst[1] = 0;
        dst += self->width;
        dst[0] = 0;
        dst[1] = 0;
        Map_SetAttrRect(self, tx, ty, 2, 2, 0, 0xf1);
    } else if (kind == 7) {
        u16 hdr = src[0];
        int w = hdr & 0xff;
        int h = hdr >> 8;
        Map_ClearCells(self, Map_GetCell(self, 1, tx, ty), w, h);
        Map_SetAttrRect(self, tx, ty, w, h, 0, 0xf1);
    } else if (kind == 8) {
        if (patch == 0x8502) {
            Map_ClearCells(self, Map_GetCell(self, 1, tx, ty), 4, 4);
            Map_CopyPatch(self, src, Map_GetCell(self, 1, tx + 2, ty));
            Map_CopyPatch(self, src, Map_GetCell(self, 1, tx, ty + 2));
            Map_SetAttrRect(self, tx, ty, 2, 2, 0, 0xf1);
            Map_SetAttrRect(self, tx + 2, ty + 2, 2, 2, 0, 0xf1);
        } else {
            Map_CopyPatch(self, src, Map_GetCell(self, 1, tx, ty));
            Map_ClearCells(self, Map_GetCell(self, 2, tx - 1, ty - 4), 6, 6);
        }
    } else if (kind <= 10) {
        if (kind == 9) {
            ty -= 1;
        } else {
            tx += 2;
            ty -= 3;
        }
        Map_CopyPatch(self, src, Map_GetCell(self, 2, tx, ty));
    } else if (kind == 11) {
        u16 hdr = src[0];
        Map_CopyPatch(self, src, Map_GetCell(self, 1, tx, ty));
        Map_SetAttrRect(self, tx, ty, hdr & 0xff, hdr >> 8, 0x31, 0xf1);
    }
}

// 0x020f1424
void Map_DrawFieldTileRect(Map *self, int x, int y, int w, int h, int arg) {
    int xEnd = x + w;
    int yEnd = y + h;
    for (int j = y; j < yEnd; j++) {
        for (int i = x; i < xEnd; i++) {
            Map_DrawFieldTile(self, i, j, arg);
        }
    }
}

// 0x020f1488
void Map_AddAnim(Map *self, int index) {
    MapAnim_Add(&self->anims, self, index);
}

// 0x020f14a0
void Map_StartWeather(Map *self) {
    if (self->id >= 10) {
        return;
    }
    int p = Weather_GetToday();
    if (p == 0) {
        return;
    }
    MapWeather_Init(&self->weather, self->scrollX, self->scrollY, p);
    self->weatherOn = 1;
}

// 0x020f14dc
void Map_DrawObjects(Map *self) {
    if (self->weatherOn) {
        MapWeather_Draw(&self->weather);
    }
    MapTv_Draw(&self->unk1C);
    MapMarker_Draw(&self->marker);
    MapExtra_Draw(&self->unk68);
    MapExtra_Draw(&self->unk9C);
}

// 0x020f151c
u16 *Map_GetCell(Map *self, int layer, int x, int y) {
    return self->cells + layer * (self->width * self->height) + self->width * y + x;
}

// 0x020f1548
u32 Map_ReadLZ(FileObj *file, u32 offset, u32 size, void *dst) {
    u32 *buf = (u32 *)_Znam(size);
    Map_ReadAt(file, offset, size, buf);
    u32 len = *buf >> 8;
    MI_UncompressLZ16(buf, dst);
    _ZdaPv(buf);
    return len;
}

// 0x020f15a0
u32 Map_ReadLZFlush(FileObj *file, u32 offset, u32 size, void *dst) {
    u32 len = Map_ReadLZ(file, offset, size, dst);
    DC_FlushRange(dst, len);
    return len;
}

// 0x020f15c4
int Map_ReadAt(FileObj *file, u32 offset, u32 size, void *buf) {
    FileObj_Seek(file, offset, 0);
    return FileObj_Read(file, size, buf);
}

// 0x020f15f0
void Map_SeekRecord(FileObj *file, int index) {
    u32 offset;
    Map_ReadAt(file, index * 4, 4, &offset);
    FileObj_Seek(file, offset, 0);
}

// 0x020f1624
void MapShake_Update(MapShake *self, Map *map) {
    if (!self->active) {
        return;
    }
    if (self->timer != 0) {
        self->timer--;
        int a = self->amount;
        if (a < 0) {
            map->shakeY = (a + Rand_UpTo(-a / 2)) << 5;
        } else {
            map->shakeY = (a - Rand_UpTo(a / 2)) << 5;
        }
    } else {
        map->shakeY = self->amount << 5;
        if (self->amount > 0) {
            self->amount--;
        } else if (self->amount < 0) {
            self->amount++;
        } else {
            self->active = 0;
        }
    }
    self->amount *= -1;
    if (self->amount == 0) {
        self->active = 0;
    }
}

// 0x020f16ec
void MapWeather_Init(MapWeather *self, s32 x, s32 y, int kind) {
    self->kind = kind;
    switch (kind) {
    case 1:
    case 3: {
        self->count = 11;
        self->speed = self->kind == 3 ? 0x400 : 0x120;
        for (int i = 0; i < self->count; i++) {
            MapSprite *s = &self->sprites[i];
            SpriteAnim_InitFromData(s_HeadSignCells[2], &s->anim);
            SpriteAnim_Change(&s->anim, self->kind == 3);
            s->x = x + (u16)(Rand_Next32() << 8);
            s->objPriority = 1;
            self->phase[i] = i * 0x11;
        }
        break;
    }
    case 2:
    case 4: {
        self->count = 16;
        self->speed = self->kind == 4 ? 0x700 : 0x40;
        for (int i = 0; i < self->count; i++) {
            MapSprite *s = &self->sprites[i];
            int r = Rand_Next32();
            SpriteAnim_InitFromData(s_HeadSignCells[3], &s->anim);
            s->anim.timer = ((r << 4) & 0xf0) + 0xf;
            s->x = x + ((u32)(r << 24) >> 16);
            s->y = y + ((i * 12) << 8);
            s->objPriority = 1;
            self->phase[i] = r >> 8;
        }
        break;
    }
    }
}

// 0x020f1868
void MapWeather_Update(MapWeather *self, Map *map) {
    switch (self->kind) {
    case 1:
    case 3:
        for (int i = 0; i < 11; i++) {
            MapSprite *s = &self->sprites[i];
            if (self->phase[i] > 200) {
                s->x = map->scrollX + (u16)(Rand_Next32() << 8);
                self->phase[i] = 0;
            }
            s->x -= self->speed;
            self->phase[i] += (self->speed >> 8) + 4;
            s->y = map->scrollY + (self->phase[i] << 8);
            if (s->x - map->scrollX < -0x400) {
                s->x += 0x10800;
            } else if (s->x - map->scrollX > 0x10400) {
                s->x -= 0x10800;
            }
        }
        break;
    case 2:
    case 4: {
        self->angle += 0x80;
        int base = s_WaveTable[(u32)(u16)(((self->angle << 8) >> 16) << 8) >> 8];
        for (int i = 0; i < 16; i++) {
            MapSprite *s = &self->sprites[i];
            if (--s->anim.timer == 0) {
                if (++s->anim.frame >= s->anim.frameCount - 1) {
                    int r = Rand_Next32();
                    s->anim.frame = 0;
                    SpriteAnim_LoadFrame(&s->anim);
                    s->anim.timer = (r & 0x3f) + 0x78;
                    s->x = map->scrollX + (u16)(r << 8);
                    s->y = map->scrollY;
                    self->phase[i] = r >> 8;
                } else {
                    SpriteAnim_LoadFrame(&s->anim);
                }
            }
            s16 v = s_WaveTable[(u32)(u16)(++self->phase[i] << 8) >> 8];
            s->x += self->speed + ((v - base) >> 2);
            s->y += (v >> 2) + 0x100;
            if (s->x - map->scrollX < -0x400) {
                s->x += 0x10800;
            } else if (s->x - map->scrollX > 0x10400) {
                s->x -= 0x10800;
            }
            if (s->y - map->scrollY < -0x400) {
                s->y = map->scrollY + 0xc000;
            } else if (s->y - map->scrollY > 0xc400) {
                s->y = map->scrollY;
            }
        }
        break;
    }
    }
}

// 0x020f1abc
void MapWeather_Draw(MapWeather *self) {
    for (int i = 0; i < self->count; i++) {
        SpriteMgr_Add(g_SpriteMgr, 0, 0, &self->sprites[i], 0);
    }
}

// 0x020f1b20
void MapTv_Load(MapObj1C *self, int index) {
    u8 pal[0x60];
    self->data = MapTv_ReadFile(index, pal);
    MIi_CpuCopy32(pal, (u8 *)Pal_GetObj(1) + 0x180, 0x60);
    MIi_CpuCopy32(pal, (u8 *)Pal_GetObjBase(1) + 0x180, 0x60);
    Pal_MarkObjDirty(1);
    self->slot = ObjCharSlots_Alloc(g_ObjCharSlotsMain, 2);
    SpriteAnim_InitFromDataAt(self->data, self->slot, &self->sprite.anim);
    self->sprite.x = 0x7700;
    self->sprite.y = 0x2800;
    self->sprite.objPriority = 3;
    self->sprite.anim.palette = 0xc;
}

// 0x020f1bc4
void MapTv_Release(MapObj1C *self) {
    if (self->data != NULL) {
        MapTv_Free(self);
    }
}

// 0x020f1bdc
void MapTv_Draw(MapObj1C *self) {
    if (self->data != NULL) {
        SpriteMgr_Add(g_SpriteMgr, 3, 0x28, &self->sprite, 0);
    }
}

// 0x020f1c10
void *MapTv_ReadFile(int index, void *header) {
    FileObj file;
    u32 range[2];
    file.Open(s_Path_MapTv_ReadFile_0);
    FileObj_Seek(&file, index * 4 + 4, 0);
    FileObj_Read(&file, sizeof(range), range);
    FileObj_Seek(&file, range[0], 0);
    FileObj_Read(&file, 0x60, header);
    u32 size = range[1] - range[0] - 0x60;
    void *data = _Znam(size);
    FileObj_Read(&file, size, data);
    return data;
}

// 0x020f1cd0
void MapTv_Free(MapObj1C *self) {
    if (self->data == NULL) {
        return;
    }
    _ZdaPv(self->data);
    self->data = NULL;
    ObjCharSlots_FreeOne(g_ObjCharSlotsMain, self->slot);
}

// 0x020f1d04
void MapMarker_Init(MapMarker *self, Map *map, int mainScreen) {
    self->visible = 0;
    switch (map->id) {
    case 1:
    case 2:
    case 3:
    case 6:
    case 7:
    case 9:
        break;
    default:
        return;
    }
    Unk75B0Rec *spot = GameFlagRec_Get(map->id);
    u16 gfx = spot->unk2;
    if (gfx == 0) {
        return;
    }
    ItemIcon_LoadLarge(gfx, 0, 0x120, 0xf, mainScreen);
    MapSprite_SetItemIconOam(gfx, 0x120, 0xf, self);
    self->x = (spot->unk0 + 1) << 12;
    self->y = (spot->unk1 + 1) << 12;
    self->unkC = 3;
    self->visible = 1;
    Map_SetAttrRect(map, spot->unk0 * 2 + 1, spot->unk1 * 2 + 1, 2, 2, 1, 1);
}

// 0x020f1e0c
void MapMarker_Draw(MapMarker *self) {
    if (self->visible) {
        SpriteMgr_Add(g_SpriteMgr, 3, (u16)(self->y >> 8), self, 1);
    }
}

// 0x020f1e48
void MapMarker_Hide(MapMarker *self, Map *map) {
    self->visible = 0;
    Unk75B0Rec *spot = GameFlagRec_Get(map->id);
    Map_SetAttrRect(map, spot->unk0 * 2 + 1, spot->unk1 * 2 + 1, 2, 2, 0, 0xff);
}

// 0x020f1ea4
void MapExtra_Init(MapObj68 *self, int kind, int x, int y, u8 slot) {
    switch (kind) {
    case 1:
    case 2:
    case 3:
        MapExtra_Load(self, kind, slot);
        SpriteAnim_InitFromDataAt(self->data, 0x120, &self->sprite.anim);
        self->sprite.anim.palette = 0xf;
        self->sprite.objPriority = 3;
        break;
    case 4:
        SpriteAnim_InitFromData(s_HeadSignCells[5], &self->sprite.anim);
        self->sprite.objPriority = 1;
        break;
    case 5:
        SpriteAnim_InitFromData(s_HeadSignCells[6], &self->sprite.anim);
        self->sprite.objPriority = 3;
        break;
    }
    self->sprite.x = x << 8;
    self->sprite.y = y << 8;
    self->released = 0;
}

// 0x020f1f58
void MapExtra_Draw(MapObj68 *self) {
    if (!self->released) {
        SpriteMgr_Add(g_SpriteMgr, 3, (u16)(self->sprite.y >> 8), &self->sprite, 0);
    }
}

// 0x020f1f94
void MapExtra_Load(MapObj68 *self, int index, int slot) {
    FileObj file;
    u32 range[2];
    file.Open(s_Path_Map_LoadGfx_0);
    FileObj_Seek(&file, index * 4, 0);
    FileObj_Read(&file, sizeof(range), range);
    FileObj_Seek(&file, range[0], 0);
    u8 *pal = (u8 *)Pal_GetObj(slot);
    u8 *pal2 = (u8 *)Pal_GetObjBase(slot);
    FileObj_Read(&file, 0x20, pal + 0x1e0);
    MIi_CpuCopy32(pal + 0x1e0, pal2 + 0x1e0, 0x20);
    Pal_MarkObjDirty(slot);
    u32 size = range[1] - range[0] - 0x20;
    self->data = _Znam(size);
    FileObj_Read(&file, size, self->data);
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
extern const u16 s_MapAnimSteps_02156244[];
extern const u16 s_MapAnimSteps_02156250[];
extern const u16 s_MapAnimSteps_02156264[];
extern const u16 s_MapAnimSteps_02156278[];
extern const u16 s_MapAnimSteps_02156284[];
extern const u16 s_MapAnimSteps_02156298[];
extern const u16 s_MapAnimSteps_021562a0[];
extern const u16 s_MapAnimSteps_021562b0[];
extern const u16 s_MapAnimSteps_021562c4[];
extern const u16 s_MapAnimSteps_021562d8[];
extern const u16 s_MapAnimSteps_021564b8[];
extern const u16 s_MapAnimSteps_021564c4[];
extern const u16 s_MapAnimSteps_021564d0[];
extern const u16 s_MapAnimSteps_021564e4[];
#pragma explicit_zero_data on
extern const u16 s_MapAnimSteps_02156244[] = {
    4096, 4097, 4098, 4099,  242,    0,
};
extern const u16 s_MapAnimSteps_02156250[] = {
    4096, 4097, 4098, 4099, 4100, 4101, 4102, 4103,  242,    0,
};
extern const u16 s_MapAnimSteps_02156264[] = {
    1024, 1025, 1026, 1027, 1028, 1029, 1030, 1031,  242,    0,
};
extern const u16 s_MapAnimSteps_02156278[] = {
    2048, 2049, 2050, 2051,  242,    0,
};
extern const u16 s_MapAnimSteps_02156284[] = {
    1024, 1025, 1026, 1027, 1028, 1029, 1030, 1031,  242,    0,
};
extern const u16 s_MapAnimSteps_02156298[] = {
    4096, 4097, 4098,  242,
};
extern const u16 s_MapAnimSteps_021562a0[] = {
    3072, 3073, 3074, 3075, 3076, 3077,  242,    0,
};
extern const u16 s_MapAnimSteps_021562b0[] = {
    4608, 3073, 3074, 3587, 3332, 3589, 3334, 4103,  242,    0,
};
extern const u16 s_MapAnimSteps_021562c4[] = {
    4608, 3073, 3074, 3587, 3332, 3589, 3334, 4103,  242,    0,
};
extern const u16 s_MapAnimSteps_021562d8[] = {
    43507,  2560,  2561,   256,   241,     0,
};
extern const MapTileAnimDef s_MapAnimTiles_021562e4[] = {
    { 0, 0x7BC, 128, (u16 *)s_MapAnimSteps_02156250 },
};
extern const MapTileAnimDef s_MapAnimTiles_021562f0[] = {
    { 32, 0x7B8, 128, (u16 *)s_MapAnimSteps_02156244 },
};
extern const MapTileAnimDef s_MapAnimTiles_021562fc[] = {
    { 0, 0x7B8, 256, (u16 *)s_MapAnimSteps_021562a0 },
};
extern const MapTileAnimDef s_MapAnimTiles_02156308[] = {
    { 0, 0xBEE, 576, (u16 *)s_MapAnimSteps_021562d8 },
};
extern const MapPatchAnimDef s_MapAnimPatches_02156314[] = {
    { 21, 63, 0, (u16 *)s_MapAnimSteps_02156244 },
};
extern const MapPatchAnimDef s_MapAnimPatches_0215631c[] = {
    { 78, 63, 0x0E, (u16 *)s_MapAnimSteps_021562d8 },
};
extern const MapPatchAnimDef s_MapAnimPatches_02156324[] = {
    { 0, 0, 4, (u16 *)s_MapAnimSteps_02156244 },
};
extern const MapTileAnimDef s_MapAnimTiles_0215632c[] = {
    { 0, 0x7BC, 128, (u16 *)s_MapAnimSteps_02156244 },
};
extern const MapPatchAnimDef s_MapAnimPatches_02156338[] = {
    { 29, 27, 0x2106, (u16 *)s_MapAnimSteps_021564b8 },
};
extern const MapPatchAnimDef s_MapAnimPatches_02156340[] = {
    { 11, 8, 0, (u16 *)s_MapAnimSteps_02156278 },
};
extern const MapPatchAnimDef s_MapAnimPatches_02156348[] = {
    { 14, 10, 0x1000, (u16 *)s_MapAnimSteps_02156244 },
};
extern const MapPatchAnimDef s_MapAnimPatches_02156350[] = {
    { 186, 40, 0x0A, (u16 *)s_MapAnimSteps_02156250 },
};
extern const MapPatchAnimDef s_MapAnimPatches_02156358[] = {
    { 190, 40, 0x12, (u16 *)s_MapAnimSteps_02156250 },
};
extern const MapPatchAnimDef s_MapAnimPatches_02156360[] = {
    { 100, 2, 0x2100, (u16 *)s_MapAnimSteps_02156284 },
};
extern const MapPatchAnimDef s_MapAnimPatches_02156368[] = {
    { 101, 5, 0x2108, (u16 *)s_MapAnimSteps_02156284 },
};
extern const MapPatchAnimDef s_MapAnimPatches_02156370[] = {
    { 26, 24, 0x2103, (u16 *)s_MapAnimSteps_02156244 },
};
extern const MapPatchAnimDef s_MapAnimPatches_02156378[] = {
    { 28, 33, 0x1107, (u16 *)s_MapAnimSteps_02156278 },
};
extern const MapPatchAnimDef s_MapAnimPatches_02156380[] = {
    { 35, 33, 0x110B, (u16 *)s_MapAnimSteps_02156278 },
};
extern const MapPatchAnimDef s_MapAnimPatches_02156388[] = {
    { 31, 34, 0x110F, (u16 *)s_MapAnimSteps_02156278 },
};
extern const MapTileAnimDef s_MapAnimTiles_02156390[] = {
    { 48, 0x795, 1120, (u16 *)s_MapAnimSteps_021562b0 },
};
extern const MapTileAnimDef s_MapAnimTiles_0215639c[] = {
    { 328, 0x789, 384, (u16 *)s_MapAnimSteps_021562c4 },
};
extern const MapTileAnimDef s_MapAnimTiles_021563a8[] = {
    { 48, 0x7AC, 384, (u16 *)s_MapAnimSteps_021562c4 },
};
extern const MapPatchAnimDef s_MapAnimPatches_021563b4[] = {
    { 168, 15, 5, (u16 *)s_MapAnimSteps_02156298 },
};
extern const MapPatchAnimDef s_MapAnimPatches_021563bc[] = {
    { 118, 27, 0x2105, (u16 *)s_MapAnimSteps_021564c4 },
};
extern const MapPatchAnimDef s_MapAnimPatches_021563c4[] = {
    { 145, 27, 0x2105, (u16 *)s_MapAnimSteps_021564c4 },
};
extern const MapPatchAnimDef s_MapAnimPatches_021563cc[] = {
    { 116, 44, 0x2105, (u16 *)s_MapAnimSteps_021564c4 },
};
extern const MapPatchAnimDef s_MapAnimPatches_021563d4[] = {
    { 147, 44, 0x2105, (u16 *)s_MapAnimSteps_021564c4 },
};
extern const MapPatchAnimDef s_MapAnimPatches_021563dc[] = {
    { 118, 28, 0x1106, (u16 *)s_MapAnimSteps_021564c4 },
};
extern const MapPatchAnimDef s_MapAnimPatches_021563e4[] = {
    { 145, 28, 0x1106, (u16 *)s_MapAnimSteps_021564c4 },
};
extern const MapPatchAnimDef s_MapAnimPatches_021563ec[] = {
    { 116, 45, 0x1106, (u16 *)s_MapAnimSteps_021564c4 },
};
extern const MapPatchAnimDef s_MapAnimPatches_021563f4[] = {
    { 147, 45, 0x1106, (u16 *)s_MapAnimSteps_021564c4 },
};
extern const MapTileAnimDef s_MapAnimTiles_021563fc[] = {
    { 32, 0x7B0, 384, (u16 *)s_MapAnimSteps_021562c4 },
};
extern const MapPatchAnimDef s_MapAnimPatches_02156408[] = {
    { 2, 25, 0, (u16 *)s_MapAnimSteps_02156264 },
};
extern const MapPatchAnimDef s_MapAnimPatches_02156410[] = {
    { 3, 0, 0x1100, (u16 *)s_MapAnimSteps_02156264 },
};
extern const MapPatchAnimDef s_MapAnimPatches_02156418[] = {
    { 12, 0, 0x1100, (u16 *)s_MapAnimSteps_02156264 },
};
extern const MapPatchAnimDef s_MapAnimPatches_02156420[] = {
    { 3, 1, 0x2108, (u16 *)s_MapAnimSteps_02156264 },
};
extern const MapPatchAnimDef s_MapAnimPatches_02156428[] = {
    { 3, 5, 0x2108, (u16 *)s_MapAnimSteps_02156264 },
};
extern const MapPatchAnimDef s_MapAnimPatches_02156430[] = {
    { 3, 9, 0x2108, (u16 *)s_MapAnimSteps_02156264 },
};
extern const MapPatchAnimDef s_MapAnimPatches_02156438[] = {
    { 3, 13, 0x2108, (u16 *)s_MapAnimSteps_02156264 },
};
extern const MapPatchAnimDef s_MapAnimPatches_02156440[] = {
    { 3, 17, 0x2108, (u16 *)s_MapAnimSteps_02156264 },
};
extern const MapPatchAnimDef s_MapAnimPatches_02156448[] = {
    { 3, 21, 0x2108, (u16 *)s_MapAnimSteps_02156264 },
};
extern const MapPatchAnimDef s_MapAnimPatches_02156450[] = {
    { 12, 1, 0x2108, (u16 *)s_MapAnimSteps_02156264 },
};
extern const MapPatchAnimDef s_MapAnimPatches_02156458[] = {
    { 12, 5, 0x2108, (u16 *)s_MapAnimSteps_02156264 },
};
extern const MapPatchAnimDef s_MapAnimPatches_02156460[] = {
    { 12, 9, 0x2108, (u16 *)s_MapAnimSteps_02156264 },
};
extern const MapPatchAnimDef s_MapAnimPatches_02156468[] = {
    { 12, 13, 0x2108, (u16 *)s_MapAnimSteps_02156264 },
};
extern const MapPatchAnimDef s_MapAnimPatches_02156470[] = {
    { 12, 17, 0x2108, (u16 *)s_MapAnimSteps_02156264 },
};
extern const MapPatchAnimDef s_MapAnimPatches_02156478[] = {
    { 12, 21, 0x2108, (u16 *)s_MapAnimSteps_02156264 },
};
extern const MapPatchAnimDef s_MapAnimPatches_02156480[] = {
    { 40, 16, 0x1110, (u16 *)s_MapAnimSteps_02156278 },
};
extern const MapTileAnimDef s_MapAnimTiles_02156488[] = {
    { 32, 0xCEA, 4544, (u16 *)s_MapAnimSteps_021564d0 },
};
extern const MapPatchAnimDef s_MapAnimPatches_02156494[] = {
    { 0, 40, 4, (u16 *)s_MapAnimSteps_02156250 },
};
extern const MapPatchAnimDef s_MapAnimPatches_0215649c[] = {
    { 3, 40, 0x0C, (u16 *)s_MapAnimSteps_02156250 },
};
extern const MapPatchAnimDef s_MapAnimPatches_021564a4[] = {
    { 50, 34, 5, (u16 *)s_MapAnimSteps_02156298 },
};
extern const MapPalAnimDef s_MapAnimColours_021564ac[] = {
    { 0, 32, 1, 0, (u16 *)s_MapAnimSteps_021564e4 },
};
extern const u16 s_MapAnimSteps_021564b8[] = {
    2304, 2049, 2050, 2307,  242,    0,
};
extern const u16 s_MapAnimSteps_021564c4[] = {
    2048, 2050, 2052, 2054, 2056,  242,
};
extern const u16 s_MapAnimSteps_021564d0[] = {
    1536, 1537, 1538, 1539, 1540, 1541, 1542, 1543,  242,    0,
};
extern const u16 s_MapAnimSteps_021564e4[] = {
    4096, 1025, 1026, 1027, 1028, 1029, 1030, 4103, 1030, 1029, 1028, 1027, 1026, 1025, 2048, 2055,
    2048, 2055, 2048, 2055,  242,    0,
};
extern const u16 s_TreePatches_Map0[] = {
    4353, 8448, 4355, 8450, 4357, 8452,
};
extern const u16 s_TreePatches_Map2[] = {
    4353, 8448, 4355, 8450, 4357, 8452,
};
extern const u16 s_Map_SetupObjects_0[] = {
    12544, 12545, 12546,
};
extern const MapPatchPair s_ShedPatches[] = {
    { 8464, 4372 },
    { 8472, 4380 },
    { 8472, 4384 },
};
extern const GroundGfxRec s_SeasonGroundGfx[] = {
    {     0, 3783,  3784, 661,  4448, 768,  5216, 394 },
    {  5612, 3572,  9184, 729,  9916, 768, 10684, 518 },
    { 11204, 3220, 14424, 656, 15080, 768, 15848, 474 },
};
extern const DoorRec s_DoorPatches[] = {
    {  30, 20, 0x0000, { 0x00, 0x0A } },
    {  21, 17, 0x1000, { 0x0A, 0x0B } },
    {  39,  4, 0x1000, { 0x0A, 0x0C } },
    {   3,  4, 0x1000, { 0x0A, 0x0D } },
    {  21,  3, 0x1000, { 0x0E, 0x0F } },
    {   7, 12, 0x0002, { 0x00, 0x10 } },
    {  49, 62, 0x0010, { 0x01, 0x30 } },
    {   2,  0, 0x000A, { 0x30, 0x30 } },
    {   2,  0, 0x000C, { 0x30, 0x30 } },
    {  83, 62, 0x0012, { 0x01, 0x34 } },
    {  34, 62, 0x0014, { 0x01, 0x37 } },
    {   1,  0, 0x0018, { 0x01, 0x35 } },
    {   1,  0, 0x001A, { 0x01, 0x36 } },
    {   1,  0, 0x0000, { 0x01, 0x41 } },
    {   1,  0, 0x0000, { 0x01, 0x42 } },
    {   1,  0, 0x0000, { 0x01, 0x43 } },
    {   1,  0, 0x0000, { 0x01, 0x44 } },
    {   1,  0, 0x0000, { 0x01, 0x45 } },
    {   1,  0, 0x0000, { 0x01, 0x46 } },
    {   1,  0, 0x0000, { 0x01, 0x47 } },
    {  59, 20, 0x0000, { 0x02, 0x11 } },
    {  80, 20, 0x0002, { 0x02, 0x13 } },
    { 102, 20, 0x0004, { 0x02, 0x15 } },
    {  80, 51, 0x0006, { 0x02, 0x16 } },
    {  26,  2, 0x1000, { 0x16, 0x17 } },
    { 123, 55, 0x0008, { 0x02, 0x19 } },
    {  11,  2, 0x1000, { 0x19, 0x1A } },
    {  33,  2, 0x1000, { 0x19, 0x1B } },
    {   8, 10, 0x1000, { 0x1C, 0x1E } },
    {   8, 27, 0x1000, { 0x1C, 0x1F } },
    {  32, 10, 0x1000, { 0x1D, 0x20 } },
    {  11, 10, 0x1000, { 0x1D, 0x21 } },
    {  66, 58, 0x0000, { 0x03, 0x23 } },
    { 105, 12, 0x0002, { 0x03, 0x24 } },
    { 168, 26, 0x0004, { 0x03, 0x26 } },
    {  20,  9, 0x0001, { 0x05, 0x38 } },
    {  63, 26, 0x0000, { 0x06, 0x2A } },
    { 163, 22, 0x0002, { 0x06, 0x06 } },
    {  74, 23, 0x0002, { 0x08, 0x27 } },
    {  60, 23, 0x0000, { 0x08, 0x29 } },
    {  16, 42, 0x0000, { 0x09, 0x2D } },
    {  45, 41, 0x0002, { 0x09, 0x09 } },
};
extern const MapObstacle s_MapObstacles[] = {
    { 152, 12, 0x1506 },
    { 174, 26, 0x1506 },
    { 156, 14, 0x110F },
    {  70, 18, 0x1507 },
    {  74, 20, 0x1507 },
    {  86, 22, 0x1507 },
    {  82, 18, 0x1115 },
    {  80, 48, 0x1115 },
    {  74, 50, 0x1115 },
    {  78, 54, 0x1115 },
    {  99,  3, 0x036B },
    { 216,  3, 0x02BC },
    { 212,  2, 0x0000 },
    { 128,  0, 0x0000 },
    { 128,  1, 0x0000 },
};
extern const U8Table<32> s_TreeCells_Map0 = { {
    17, 28,  2, 17, 30,  2, 19, 31,  2, 21, 32,  2, 23, 32,  2, 45,
    28,  2, 45, 30,  2, 43, 31,  2, 41, 32,  2, 39, 32,  2,  0,  0,
} };
extern const U8Table<120> s_TreeCells_Map2 = { {
     17,  13,   1,  19,  13,   1,  21,  13,   1,  41,  13,   1,  43,  13,   1,  45,
     13,   1,  64,  23,   1,  68,  23,   1,  74,  13,   2,  74,  15,   1,  74,  17,
      1,  74,  19,   1,  74,  21,   1,  76,  23,   1,  78,  23,   1,  84,  23,   1,
     86,  23,   1,  88,  13,   2,  88,  15,   1,  88,  17,   1,  88,  19,   1,  88,
     21,   1,  94,  15,   2,  94,  17,   1,  94,  19,   1,  94,  21,   1,  96,  23,
      1,  98,  23,   1, 100,  23,   1, 106,  23,   1, 109,  15,   2, 109,  17,   1,
    109,  19,   1, 111,  50,   2, 111,  52,   1, 111,  54,   1, 129,  58,   1, 133,
     52,   2, 133,  54,   1, 133,  56,   1,
} };
char s_Path_Map_LoadSeason_0[] = "/map/map.bin";
char s_Path_Map_LoadGfx_0[] = "/map/mapextra.bin";
char s_Path_Map_LoadGround_0[] = "/map/ground.bin";
char s_Path_MapTv_ReadFile_0[] = "/console/television.bin";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
