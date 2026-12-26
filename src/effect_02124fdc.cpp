#include "game/SpriteGfx.h"
#include "game/File.h"

/* SpriteGfx_OpenFiles schedules the file id stores like the ROM only with a declared size of at
   least 0x54 bytes (docs/MATCHING.md, "declared size of a global"): a view with a tail. */
struct SpriteGfxFilesView {
    SpriteGfxFiles files;
    u8 tail[0x28];
};
namespace viewfiles {
extern "C" SpriteGfxFilesView g_SpriteGfxFiles;
}

extern "C" {

extern const u16 s_ObjTileCounts[];  /* OBJ tile count by (attr0 >> 13) * 4 + (attr1 >> 14) */
extern const PackEntry s_ExtraCharPacks[];
extern const SpriteFileRange s_ExtraCharPalette[];
extern const SpriteOamAttr s_ShadowOams[];  /* shadows */
extern const PackEntry s_SpriteCharaPacks[];
extern const PackEntry s_EnemyPacks[];
extern const PackEntry s_ChildCharaPacks[];
extern const PackEntry s_ItemBreakPacks[];
extern const PackEntry s_AnimalPacks[];
extern const PackEntry s_CharaPacks[];
extern const SpriteIconPos s_ItemIconPos[];
extern const u16 *const s_ObjPalettePresets[];  /* OBJ palettes */
extern char data_02158972[];
extern char vtbl_ClosingFile[];
extern const char s_PathEffectBin[];  /* "/effect/effect.bin" */
extern const char s_PathCharacterBin[];  /* "/chara/character.bin" */
extern const char s_PathAnimalBin[];  /* "/chara/animal.bin" */
extern const char s_PathEnemyBin[];  /* "/chara/enemy.bin" */
extern const char s_PathItemBin[];  /* "/item/item.bin" */
extern const char s_PathBreakBin[];  /* "/item/break.bin" */
extern const char s_PathExtraCharBin[];  /* "/chara/extrachar.bin" */
extern u8 g_ItemIcon_LoadSmall_0[];  /* 0x200-byte character buffer */
extern SpriteGfxFiles g_SpriteGfxFiles;
extern char data_022bcb54[];
extern char data_022bcb5c[];
extern char g_PictureIcon_LoadAnimal_0[];
extern char g_PictureIcon_LoadEnemy_0[];
extern char data_022bcb74[];
extern SpriteGfxCache g_SpriteGfxCache;
extern char g_ObjCharSlotsMain[];
extern char g_ObjCharSlotsSub[];
int Child_Exists(void);
int Child_GetVariant(void);
int Child_GetStage(void);
FSFileID FileObj_PathToId(const char *path);


BOOL FileObj_OpenId(FileObj *file, const FSFileID *id);


void FileObj_Seek(FileObj *file, int offset, int whence);
void *_Znam(u32 size);
void _ZdaPv(void *p);
void Pal_LoadObjBlended(const void *src, u32 offset, u32 size, BOOL mainScreen);
void Pal_MarkObjDirty(BOOL mainScreen);
void Pal_MarkObjExtDirty(BOOL mainScreen);
u8 *Pal_GetObjBase(BOOL mainScreen);
u8 *Pal_GetObjExtBase(BOOL mainScreen);
void DmaQueue_Add(const void *src, void *dst, u32 size);
int ObjCharSlots_AllocKind(void *alloc, int id);
int ObjCharSlots_Alloc(void *alloc, int n);
void ObjCharSlots_MarkKind(void *alloc, int id, int tile);
void ObjCharSlots_Mark(void *alloc, int tile, int n);
u16 *SpriteGfx_AcquireCharacter(SpriteGfxCache *self, int id, BOOL mainScreen);
u16 *SpriteGfx_AcquireAnimal(SpriteGfxCache *self, int id, BOOL mainScreen);
u16 *SpriteGfx_AcquireEnemy(SpriteGfxCache *self, int id, BOOL mainScreen);
u16 *SpriteGfx_AcquireItemBreak(SpriteGfxCache *self, int id, BOOL mainScreen);
u16 *SpriteGfx_AcquireExtraChar(SpriteGfxCache *self, int id, BOOL mainScreen);
SpriteGfxEntry *SpriteGfx_FindEntry(SpriteGfxCache *self, int kind, int id);
void SpriteGfx_ExtractEntry(SpriteGfxCache *self, SpriteGfxEntry *e, int index);
void SpriteMgr_ClearLists(SpriteMgr *self);
u16 *SpriteMgr_AddCellOams(SpriteMgr *self, u16 *oam, MapSprite *spr);
u16 *SpriteMgr_AddSingleOam(SpriteMgr *self, u16 *oam, MapSprite *spr);
void ItemIcon_Read(int id, int variant, void *chars, void *palette);
void SpritePal_LoadPreset(int index, int slot, BOOL mainScreen);
void SpritePal_LoadChildPalette(BOOL mainScreen);
void SpriteAnim_Init(MapSpriteAnim *anim, u16 *data);
void SpriteAnim_Play(MapSpriteAnim *anim, u32 index, int frame);
void SpriteAnim_SetTile(MapSpriteAnim *anim, int tile);
void SpriteAnim_LoadFrame(MapSpriteAnim *anim);
u16 *Pack_ReadEntry(FSFileID id, const PackEntry *entry);
void Gfx_Copy4bppOffsetPalette(const u8 *src, u16 *dst, u32 palette, u32 count);
u32 SpriteGfx_RepackCells(void *data, int index, void *buf);
void *CharaGfx_Get(int id);
void GX_BeginLoadOBJExtPltt(void);
void GX_LoadOBJExtPltt(const void *src, u32 offset, u32 size);
void GX_EndLoadOBJExtPltt(void);
void GXS_BeginLoadOBJExtPltt(void);
void GXS_LoadOBJExtPltt(const void *src, u32 offset, u32 size);
void GXS_EndLoadOBJExtPltt(void);
void DC_FlushRange(const void *p, u32 size);
void MIi_CpuCopy32(const void *src, void *dst, u32 size);
extern const PackEntry s_BoyCharaPacks[];

// 0x02124fdc
u16 *SpriteGfx_AcquireCharacter(SpriteGfxCache *self, int id, BOOL mainScreen) {
    const PackEntry *entry;
    SpriteGfxEntry *e;
    if (id < 0x37) {
        switch (id) {
        case 1: {
            int a = Child_GetStage();
            entry = &s_ChildCharaPacks[a + Child_GetVariant() * 3];
            id += a << 8;
            break;
        }
        case 0xb: {
            int v = Child_Exists();
            entry = &s_ChildCharaPacks[v + 0xf];
            id += v << 8;
            break;
        }
        case 0xc: {
            int v = Child_Exists();
            entry = &s_ChildCharaPacks[v + 0x11];
            id += v << 8;
            break;
        }
        default:
            entry = &s_CharaPacks[id];
            break;
        }
    } else if (id >= 0x53) {
        if (id < 0xa7) {
            int r = (id - 0x53) % 12;
            entry = &s_SpriteCharaPacks[r == 0 ? 1 : 0];
            id = r == 0 ? 0x53 : 0x54;
        } else if (id < 0xaf) {
            entry = &s_SpriteCharaPacks[id - 0xa5];
        }
    }
    e = SpriteGfx_FindEntry(self, 1, id);
    if (mainScreen) {
        e->refsA++;
    } else {
        e->refsB++;
    }
    if (e->data == NULL) {
        e->data = Pack_ReadEntry(g_SpriteGfxFiles.character, entry);
        e->sizeKB = (entry->size + 0x3ff) / 0x400;
    }
    return (u16 *)e->data;
}

// 0x0212515c
u16 *SpriteGfx_AcquireAnimal(SpriteGfxCache *self, int id, BOOL mainScreen) {
    SpriteGfxEntry *e = SpriteGfx_FindEntry(self, 2, id);
    if (mainScreen) {
        if (e->refsA < 200) {
            e->refsA++;
        }
    } else {
        if (e->refsB < 200) {
            e->refsB++;
        }
    }
    if (e->data == NULL) {
        e->data = Pack_ReadEntry(g_SpriteGfxFiles.animal, &s_AnimalPacks[id]);
        e->sizeKB = (s_AnimalPacks[id].size + 0x3ff) / 0x400;
    }
    return (u16 *)e->data;
}

// 0x02125200
u16 *SpriteGfx_AcquireEnemy(SpriteGfxCache *self, int id, BOOL mainScreen) {
    SpriteGfxEntry *e = SpriteGfx_FindEntry(self, 3, id);
    if (mainScreen) {
        e->refsA++;
    } else {
        e->refsB++;
    }
    if (e->data == NULL) {
        e->data = Pack_ReadEntry(g_SpriteGfxFiles.enemy, &s_EnemyPacks[id]);
        e->sizeKB = (s_EnemyPacks[id].size + 0x3ff) / 0x400;
    }
    return (u16 *)e->data;
}

// 0x02125298
u16 *SpriteGfx_AcquireItemBreak(SpriteGfxCache *self, int id, BOOL mainScreen) {
    SpriteGfxEntry *e = SpriteGfx_FindEntry(self, 4, id);
    if (mainScreen) {
        e->refsA++;
    } else {
        e->refsB++;
    }
    if (e->data == NULL) {
        e->data = Pack_ReadEntry(g_SpriteGfxFiles.itemBreak, &s_ItemBreakPacks[id]);
        e->sizeKB = (s_ItemBreakPacks[id].size + 0x3ff) / 0x400;
    }
    return (u16 *)e->data;
}

// 0x02125330
u16 *SpriteGfx_AcquireExtraChar(SpriteGfxCache *self, int id, BOOL mainScreen) {
    SpriteGfxEntry *e = SpriteGfx_FindEntry(self, 5, id);
    if (mainScreen) {
        e->refsA++;
    } else {
        e->refsB++;
    }
    if (e->data == NULL) {
        e->data = Pack_ReadEntry(g_SpriteGfxFiles.extraChar, &s_ExtraCharPacks[id]);
        e->sizeKB = (s_ExtraCharPacks[id].size + 0x3ff) / 0x400;
    }
    return (u16 *)e->data;
}

// 0x021253c8
SpriteGfxEntry *SpriteGfx_FindEntry(SpriteGfxCache *self, int kind, int id) {
    int i;
    int j;
    u16 key = id + (kind << 12);
    for (i = 0; i < 80; i++) {
        if (key == self->entries[i].key) {
            return &self->entries[i];
        }
    }
    for (j = 0; j < 80; j++) {
        if (self->entries[j].key == 0) {
            self->entries[j].key = key;
            return &self->entries[j];
        }
    }
    return &self->entries[0];
}

// 0x0212544c
BOOL SpriteGfx_Release(SpriteGfxCache *self, int kind, int id, BOOL mainScreen) {
    u16 key = id + (kind << 12);
    SpriteGfxEntry *e = self->entries;
    int i;
    for (i = 0; i < 80; i++, e++) {
        if (e->key == key) {
            if (mainScreen) {
                if (e->refsA != 0) {
                    e->refsA--;
                }
            } else {
                if (e->refsB != 0) {
                    e->refsB--;
                }
            }
            if (e->refsA + e->refsB != 0) {
                return TRUE;
            }
            e->key = 0;
            _ZdaPv(e->data);
            e->data = NULL;
            return FALSE;
        }
    }
    return FALSE;
}

// 0x021254e0
u16 *SpriteGfx_ExtractCharacter(SpriteGfxCache *self, int id, int index) {
    SpriteGfxEntry *e;
    if (id < 0x37) {
        switch (id) {
        case 1:
            id += Child_GetStage() << 8;
            break;
        case 0xb:
            id += Child_Exists() << 8;
            break;
        case 0xc:
            id += Child_Exists() << 8;
            break;
        }
    } else if (id >= 0x53 && id < 0xa7) {
        id = (id - 0x53) % 12 == 0 ? 0x53 : 0x54;
    }
    e = SpriteGfx_FindEntry(self, 1, id);
    SpriteGfx_ExtractEntry(self, e, index);
    return (u16 *)e->data;
}

// 0x021255a0
u16 *SpriteGfx_ExtractAnimal(SpriteGfxCache *self, int id, int index) {
    SpriteGfxEntry *e = SpriteGfx_FindEntry(self, 2, id);
    SpriteGfx_ExtractEntry(self, e, index);
    return (u16 *)e->data;
}

// 0x021255d4
void SpriteGfx_ExtractEntry(SpriteGfxCache *self, SpriteGfxEntry *e, int index) {
    void *buf = _Znam(e->sizeKB << 10);
    u32 size = SpriteGfx_RepackCells(e->data, index, buf);
    _ZdaPv(e->data);
    e->data = _Znam(size);
    MIi_CpuCopy32(buf, e->data, size);
    DC_FlushRange(e->data, size);
    e->sizeKB = (size + 0x3ff) >> 10;
    _ZdaPv(buf);
}

// 0x02125650
void SpriteMgr_ClearLists(SpriteMgr *self) {
    int i;
    for (i = 0; i < 4; i++) {
        self->lists[i].head.prio = 0;
        self->lists[i].head.next = NULL;
        self->lists[i].mid = &self->lists[i].head;
        self->lists[i].nBefore = 0;
        self->lists[i].nAfter = 0;
    }
    self->count = 0;
}

// 0x0212569c
void SpriteMgr_SetMargins(SpriteMgr *self, int right, int left, int bottom, int top) {
    self->originX = (-1 - left) << 8;
    self->originY = (-1 - top) << 8;
    self->width = (right + 0x101 + left) << 8;
    self->height = (bottom + 0xc1 + top) << 8;
}

// 0x021256e8
void SpriteMgr_Begin(SpriteMgr *self, u16 *oam, u32 count, BOOL mainScreen) {
    self->oam = oam;
    self->oamLeft = count;
    self->objVram = mainScreen ? (u8 *)0x6400000 : (u8 *)0x6600000;
    self->mainScreen = mainScreen;
}

// 0x02125708
void SpriteMgr_SetScroll(SpriteMgr *self, int x, int y) {
    SpriteMgr_ClearLists(self);
    self->scrollX = x;
    self->scrollY = y;
    self->clipL = self->originX + (x << 8);
    self->clipT = self->originY + (y << 8);
    self->clipR = self->clipL + self->width;
    self->clipB = self->clipT + self->height;
}

// 0x02125760
void SpriteMgr_Add(SpriteMgr *self, int list, u16 prio, MapSprite *spr, u8 mode) {
    SpriteList *l = &self->lists[list];
    SpriteNode *node;
    SpriteNode *prev;
    SpriteNode *cur;
    int x;
    int y;
    int d;
    int total;
    int i;
    if (self->count >= 0x7f) {
        return;
    }
    if (!(spr->visFlags & 1)) {
        return;
    }
    x = spr->x;
    if (x <= self->clipL) {
        return;
    }
    y = spr->y - spr->height;
    if (!(y > self->clipT && self->clipR > x && self->clipB > y)) {
        return;
    }
    node = &self->nodes[self->count];
    node->sprite = spr;
    node->prio = prio;
    node->mode = mode;
    prev = l->mid;
    if (prio > prev->prio) {
        l->nBefore++;
        prev = &l->head;
    } else {
        l->nAfter++;
    }
    for (cur = prev->next; cur != NULL; cur = cur->next) {
        if (cur->prio < prio) {
            break;
        }
        prev = cur;
    }
    prev->next = node;
    node->next = cur;
    self->count++;
    d = l->nBefore - l->nAfter;
    if (d > 5 || -d > 5) {
        total = l->nBefore + l->nAfter;
        l->nBefore = total >> 1;
        l->nAfter = total - l->nBefore;
        cur = l->head.next;
        for (i = 0; i < l->nBefore; i++) {
            cur = cur->next;
        }
        l->mid = cur;
    }
}

// 0x021258a8
void SpriteMgr_Flush(SpriteMgr *self) {
    SpriteNode *node;
    int i;
    MapSprite *spr;
    int x;
    int y;
    for (i = 0; i < 4; i++) {
        for (node = self->lists[i].head.next; node != NULL && self->oamLeft != 0; node = node->next) {
            spr = node->sprite;
            switch (node->mode) {
            case 0:
                self->oam = SpriteMgr_AddCellOams(self, self->oam, spr);
                break;
            case 1:
                self->oam = SpriteMgr_AddSingleOam(self, self->oam, spr);
                break;
            }
        }
    }
    for (node = self->lists[3].head.next; node != NULL && self->oamLeft != 0; node = node->next) {
        spr = node->sprite;
        x = (spr->x >> 8) - self->scrollX;
        y = (spr->y >> 8) - self->scrollY;
        if (spr->shadow != 0) {
            self->oam[0] = (s_ShadowOams[spr->shadow - 1].attr0 & 0xff00) + ((y + s_ShadowOams[spr->shadow - 1].attr0) & 0xff);
            self->oam[1] = (s_ShadowOams[spr->shadow - 1].attr1 & 0xfe00) + ((x + s_ShadowOams[spr->shadow - 1].attr1) & 0x1ff);
            self->oam[2] = s_ShadowOams[spr->shadow - 1].attr2;
            self->oam += 4;
            self->oamLeft--;
        }
    }
}

// 0x021259f8
/* MATCH [FX]: head - `o = (u16 *)((u32)cells + off + 2);` (u32 arithmetic) makes the cell add a new value
   selected after the x/y/oamLeft loads instead of sharing the n load's `cells + off` (oamLeft r0 / cell r2);
   case 1 - `u32 h = (u32)a0 >> 13; h = (u32)(int)h;` right after the oam[0] store (a0 >> 13 r1). Earlier [DR3]:
   separate loop counters, int a2/prio, idx named before the if, `t2 = (a2 & ~0x3ff) + tile`. */
u16 *SpriteMgr_AddCellOams(SpriteMgr *self, u16 *oam, MapSprite *spr) {
    u16 *o;
    int tile;
    u32 size;
    int n;
    int flip;
    int mode;
    int prio;
    int i;
    int y;
    int x;
    int j;
    u16 *cells = spr->anim.cells;
    u32 off = cells[spr->anim.cell];
    n = *(u16 *)((u8 *)cells + off);
    x = (spr->x >> 8) - self->scrollX;
    y = ((spr->y - spr->height) >> 8) - self->scrollY;
    o = (u16 *)((u32)cells + off + 2);
    if (self->oamLeft < n) {
        return oam;
    }
    mode = ((spr->unkF & 0xc0) << 2) + ((spr->visFlags & 4) << 8);
    flip = spr->unkF << 27;
    prio = (spr->anim.palette << 12) + (spr->objPriority << 10);
    switch (spr->anim.copyChars) {
    case 0:
        for (j = 0; j < n; j++) {
            oam[0] = mode + ((o[0] & 0xff00) + ((y + o[0]) & 0xff));
            oam[1] = ((o[1] & 0xfe00) + ((x + o[1]) & 0x1ff)) + ((u32)flip >> 18);
            oam[2] = o[2] + prio;
            o += 3;
            oam += 4;
        }
        break;
    case 1: {
        tile = spr->anim.tile;
        for (i = 0; i < n; i++) {
            u16 a0 = o[0];
            oam[0] = mode + ((a0 & 0xff00) + ((y + a0) & 0xff));
            u32 h = (u32)a0 >> 13;
            h = (u32)(int)h;
            u16 a1 = o[1];
            oam[1] = ((a1 & 0xfe00) + ((x + a1) & 0x1ff)) + ((u32)flip >> 18);
            u32 idx = (h << 2) + ((u32)a1 >> 14);
            int a2 = o[2];
            if (spr->visFlags & 2) {
                u32 pr = (u16)((a2 & 0xc00) >> 10);
                if (pr == 1) {
                    a2 &= ~(pr << 10);
                }
            }
            size = s_ObjTileCounts[idx];
            o += 3;
            u32 ch = a2 & 0x3ff;
            int t2 = (a2 & ~0x3ff) + tile;
            oam[2] = t2 + prio;
            oam += 4;
            if (self->mainScreen ? spr->anim.dirtyMain : spr->anim.dirtySub) {
                DmaQueue_Add(spr->anim.chars + ch * 32, self->objVram + tile * 128, size << 5);
            }
            tile += (size + 3) >> 2;
        }
        if (self->mainScreen) {
            spr->anim.dirtyMain = 0;
        } else {
            spr->anim.dirtySub = 0;
        }
        break;
    }
    }
    self->oamLeft -= n;
    return oam;
}

// 0x02125c90
u16 *SpriteMgr_AddSingleOam(SpriteMgr *self, u16 *oam, MapSprite *spr) {
    int x;
    int y;
    int prio;
    int mode;
    if (self->oamLeft < 1) {
        return oam;
    }
    x = (spr->x >> 8) - self->scrollX;
    y = ((spr->y - spr->height) >> 8) - self->scrollY;
    prio = spr->objPriority << 10;
    mode = (spr->visFlags & 4) << 8;
    oam[0] = (spr->Oam().attr0 & 0xff00) + ((y + spr->Oam().attr0) & 0xff) + mode;
    oam[1] = (spr->Oam().attr1 & 0xfe00) + ((x + spr->Oam().attr1) & 0x1ff);
    oam[2] = spr->Oam().attr2 + prio;
    self->oamLeft--;
    return oam + 4;
}

// 0x02125d2c
void ItemIcon_LoadSmall(int id, int variant, int tile, int slot, u8 mainScreen) {
    u8 palette[0x20];
    u8 *dst = mainScreen ? (u8 *)0x6400000 : (u8 *)0x6600000;
    dst += tile << 7;
    ItemIcon_Read(id, variant, g_ItemIcon_LoadSmall_0, palette);
    Pal_LoadObjBlended(palette, slot << 5, 0x20, mainScreen);
    DmaQueue_Add(g_ItemIcon_LoadSmall_0, dst, 0x80);
}

// 0x02125d88
void ItemIcon_LoadLarge(int id, int variant, int tile, int slot, u8 mainScreen) {
    u8 palette[0x20];
    u8 *dst = mainScreen ? (u8 *)0x6400000 : (u8 *)0x6600000;
    dst += tile << 7;
    ItemIcon_Read(id, variant, g_ItemIcon_LoadSmall_0, palette);
    Pal_LoadObjBlended(palette, slot << 5, 0x20, mainScreen);
    DmaQueue_Add(g_ItemIcon_LoadSmall_0, dst, 0x200);
}

// 0x02125de4
void ItemIcon_LoadPalette(int id, int variant, int slot, BOOL mainScreen) {
    u8 palette[0x20];
    ItemIcon_Read(id, variant, NULL, palette);
    Pal_LoadObjBlended(palette, slot << 5, 0x20, mainScreen);
}

// 0x02125e1c
void MapSprite_SetItemIconOam(int id, int tile, int palette, MapSprite *spr) {
    int size;
    if (id >= 0x111 && id < 0x125) {
        size = 0x8000;
    } else {
        size = 0x4000;
    }
    spr->Oam().attr0 = s_ItemIconPos[id].y;
    spr->Oam().attr1 = (s_ItemIconPos[id].x & 0x1ff) + (u16)size;
    spr->Oam().attr2 = tile + (palette << 12);
}

// 0x02125e88
void ItemIcon_SetOam(int id, int tile, u32 palette, MapSprite *spr) {
    spr->Oam().attr0 = 0x20f8;
    spr->Oam().attr1 = 0x41f8;
    spr->Oam().attr2 = tile + ((palette >> 4) << 12);
}

// 0x02125eac
void ItemIcon_Load(int id, int variant, int tile, u32 slot, u8 mainScreen) {
    u8 chars[0x80];
    void *palette;
    if (slot < 0x80) {
        ItemIcon_Read(id, variant, chars, Pal_GetObjExtBase(mainScreen) + slot * 0x20);
    } else {
        palette = _Znam(0x20);
        ItemIcon_Read(id, variant, chars, palette);
        DC_FlushRange(palette, 0x20);
        if (mainScreen) {
            GX_BeginLoadOBJExtPltt();
            GX_LoadOBJExtPltt(palette, slot << 5, 0x20);
            GX_EndLoadOBJExtPltt();
        } else {
            GXS_BeginLoadOBJExtPltt();
            GXS_LoadOBJExtPltt(palette, slot << 5, 0x20);
            GXS_EndLoadOBJExtPltt();
        }
        _ZdaPv(palette);
    }
    Gfx_Copy4bppOffsetPalette(chars, (u16 *)((mainScreen ? (u8 *)0x6400000 : (u8 *)0x6600000) + tile * 0x80), (u16)slot, 4);
}

// 0x02125f94
void ItemIcon_Read(int id, int variant, void *chars, void *palette) {
    FileObj file;
    int palOffset;
    int charOffset;
    int charSize;
    FileObj_OpenId(&file, &g_SpriteGfxFiles.item);
    charOffset = id * 0xa0;
    charSize = 0x80;
    if (id >= 0x111) {
        if (id < 0x125) {
            charOffset += (id - 0x111) * 0x180;
            charSize = 0x200;
        } else {
            charOffset += 0x1e00;
        }
    }
    palOffset = charOffset + charSize;
    if (id == 0x196) {
        palOffset = charOffset;
    }
    if (variant > 0) {
        int v = variant - 1;
        if (id < 6) {
            switch (id) {
            case 0:
                palOffset = 0x11be0;
                break;
            case 1:
                palOffset = 0x11cc0;
                break;
            case 2:
                palOffset = 0x11da0;
                break;
            case 3:
                palOffset = 0x11e80;
                break;
            case 4:
                palOffset = 0x11f60;
                break;
            case 5:
                palOffset = 0x12040;
                break;
            }
            palOffset += v * 0x20;
        } else if (id < 0xd) {
        } else if (id < 0x51) {
            if (id == 0x21) {
                palOffset = v * 0x20 + 0x12120;
            }
        } else if (id < 0xc2) {
        } else if (id < 0xc7) {
        } else if (id < 0xe3) {
        } else if (id < 0x125) {
        } else if (id < 0x139) {
            switch (id) {
            case 0x129:
                charOffset = 0x127c0;
                palOffset = charOffset + 0x80;
                break;
            case 0x12f:
                palOffset = 0x12420;
                break;
            case 0x130:
                palOffset = 0x124e0;
                break;
            case 0x131:
                palOffset = 0x12540;
                break;
            case 0x132:
                palOffset = 0x125a0;
                break;
            case 0x133:
                palOffset = 0x125c0;
                break;
            case 0x134:
                palOffset = 0x12620;
                break;
            case 0x135:
                palOffset = 0x12680;
                break;
            case 0x136:
                palOffset = 0x126e0;
                break;
            case 0x137:
                palOffset = 0x12700;
                break;
            case 0x138:
                palOffset = 0x12760;
                break;
            }
            palOffset += v * 0x20;
        }
    }
    if (chars != NULL) {
        FileObj_Seek(&file, charOffset, 0);
        file.Read(charSize, chars);
    }
    if (palette != NULL) {
        FileObj_Seek(&file, palOffset, 0);
        file.Read(0x20, palette);
    }
}

// 0x02126234
void SpritePal_LoadPreset(int index, int slot, BOOL mainScreen) {
    if (index == 7) {
        return;
    }
    Pal_LoadObjBlended(s_ObjPalettePresets[index], slot << 5, 0x20, mainScreen);
}

// 0x02126260
void SpritePal_LoadFieldPalettes(BOOL mainScreen) {
    u8 *pal;
    u32 offset;
    FileObj file;
    FileObj_OpenId(&file, &g_SpriteGfxFiles.animal);
    FileObj_Seek(&file, 0x655c4, 0);
    file.Read(0x2c0, Pal_GetObjExtBase(mainScreen));
    FileObj_OpenId(&file, &g_SpriteGfxFiles.character);
    FileObj_Seek(&file, 0xf69b0, 0);
    file.Read(0x60, Pal_GetObjBase(mainScreen) + 0xe0);
    pal = Pal_GetObjExtBase(mainScreen);
    file.Read(0x20, pal + 0x3e0);
    file.Read(0x20, pal + 0x5e0);
    file.Read(0x20, pal + 0x7e0);
    file.Read(0x20, pal + 0x9e0);
    file.Read(0x20, pal + 0xbe0);
    file.Read(0x20, pal + 0xde0);
    file.Read(0x20, pal + 0xfe0);
    file.Read(0x20, pal + 0x3c0);
    file.Read(0x20, pal + 0x5c0);
    file.Read(0x20, pal + 0x7c0);
    file.Read(0x20, pal + 0x9c0);
    file.Read(0x20, pal + 0xbc0);
    file.Read(0x20, pal + 0xdc0);
    file.Read(0x20, pal + 0xfc0);
    file.Read(0x20, pal + 0x3a0);
    file.Read(0x140, Pal_GetObjExtBase(mainScreen) + 0x400);
    file.Read(0x1c0, Pal_GetObjExtBase(mainScreen) + 0x600);
    file.Read(0x1c0, Pal_GetObjExtBase(mainScreen) + 0x800);
    file.Read(0x1c0, Pal_GetObjExtBase(mainScreen) + 0xa00);
    FileObj_OpenId(&file, &g_SpriteGfxFiles.enemy);
    FileObj_Seek(&file, 0xd918, 0);
    file.Read(0x120, Pal_GetObjExtBase(mainScreen) + 0xc00);
    file.Read(0x20, Pal_GetObjBase(mainScreen) + 0x140);
    FileObj_OpenId(&file, &g_SpriteGfxFiles.itemBreak);
    FileObj_Seek(&file, 0xaa70, 0);
    file.Read(0x80, Pal_GetObjExtBase(mainScreen) + 0xea0);
    file.Open(s_PathEffectBin);
    FileObj_Seek(&file, 4, 0);
    file.Read(4, &offset);
    FileObj_Seek(&file, offset, 0);
    file.Read(0xa0, Pal_GetObjExtBase(mainScreen) + 0xe00);
    SpritePal_LoadChildPalette(mainScreen);
    Pal_MarkObjDirty(mainScreen);
    Pal_MarkObjExtDirty(mainScreen);
}

// 0x02126578
void SpritePal_LoadChildPalette(BOOL mainScreen) {
    int variant;
    int offset;
    FileObj file;
    FileObj_OpenId(&file, &g_SpriteGfxFiles.character);
    FileObj_Seek(&file, 0xf69b0, 0);
    variant = Child_GetStage();
    switch (Child_GetVariant()) {
    case 0:
        offset = 0xf72d0;
        break;
    case 1:
        offset = 0xf7330;
        break;
    case 2:
        offset = 0xf7270;
        break;
    case 3:
        offset = 0xf7390;
        break;
    case 4:
        offset = 0xf73f0;
        break;
    }
    FileObj_Seek(&file, offset + variant * 0x20, 0);
    file.Read(0x20, Pal_GetObjExtBase(mainScreen) + 0x540);
    FileObj_Seek(&file, Child_Exists() ? 0xf7470 : 0xf7450, 0);
    file.Read(0x20, Pal_GetObjExtBase(mainScreen) + 0x6a0);
    FileObj_Seek(&file, Child_Exists() ? 0xf74b0 : 0xf7490, 0);
    file.Read(0x20, Pal_GetObjExtBase(mainScreen) + 0x6c0);
    Pal_MarkObjExtDirty(mainScreen);
}

// 0x021266ec
void SpritePal_LoadCardListPalettes(void) {
    u8 *buf;
    FileObj file;
    SpritePal_LoadPreset(0, 0xb, FALSE);
    FileObj_OpenId(&file, &g_SpriteGfxFiles.character);
    FileObj_Seek(&file, 0xf69b0, 0);
    file.Read(0x60, Pal_GetObjBase(FALSE) + 0x180);
    buf = (u8 *)_Znam(0x200);
    FileObj_Seek(&file, 0xf72d0, 0);
    file.Read(0x60, buf);
    FileObj_Seek(&file, 0xf7330, 0);
    file.Read(0x60, buf + 0x60);
    FileObj_Seek(&file, 0xf7270, 0);
    file.Read(0x60, buf + 0xc0);
    FileObj_Seek(&file, 0xf7390, 0);
    file.Read(0x60, buf + 0x120);
    FileObj_Seek(&file, 0xf73f0, 0);
    file.Read(0x60, buf + 0x180);
    DC_FlushRange(buf, 0x1e0);
    GXS_BeginLoadOBJExtPltt();
    GXS_LoadOBJExtPltt(buf, 0x1400, 0x1e0);
    GXS_EndLoadOBJExtPltt();
    FileObj_Seek(&file, 0xf7450, 0);
    file.Read(0x40, buf);
    DC_FlushRange(buf, 0x40);
    GXS_BeginLoadOBJExtPltt();
    GXS_LoadOBJExtPltt(buf, 0x1200, 0x40);
    GXS_EndLoadOBJExtPltt();
    FileObj_Seek(&file, 0xf7490, 0);
    file.Read(0x40, buf);
    DC_FlushRange(buf, 0x40);
    GXS_BeginLoadOBJExtPltt();
    GXS_LoadOBJExtPltt(buf, 0x1000, 0x40);
    GXS_EndLoadOBJExtPltt();
    FileObj_Seek(&file, 0xf74d0, 0);
    file.Read(0xc0, buf);
    DC_FlushRange(buf, 0xc0);
    GXS_BeginLoadOBJExtPltt();
    GXS_LoadOBJExtPltt(buf, 0x1800, 0xc0);
    GXS_EndLoadOBJExtPltt();
    _ZdaPv(buf);
    FileObj_OpenId(&file, &g_SpriteGfxFiles.enemy);
    FileObj_Seek(&file, 0xda38, 0);
    file.Read(0x20, Pal_GetObjBase(FALSE) + 0x1e0);
}

// 0x0212696c
void SpriteAnim_Init(MapSpriteAnim *anim, u16 *data) {
    anim->cells = data + 2;
    anim->anims = (u16 *)((u8 *)data + data[0]);
    anim->chars = (u8 *)data + data[1];
    anim->timer = 0;
}

// 0x02126998
void SpriteAnim_Play(MapSpriteAnim *anim, u32 index, int frame) {
    u16 *anims = anim->anims;
    u16 *p;
    if (index >= (u32)anims[0] >> 1) {
        index = 0;
    }
    p = (u16 *)((u8 *)anims + anims[index]);
    anim->byteFrames = (*p & 0x8000) ? 1 : 0;
    anim->frameCount = *p++;
    anim->frames = p;
    anim->index = index;
    anim->frame = frame;
    if (anim->frame >= anim->frameCount) {
        anim->frame = anim->frameCount - 1;
    }
    SpriteAnim_LoadFrame(anim);
}

// 0x021269fc
void SpriteAnim_Change(MapSpriteAnim *anim, u32 index) {
    u8 timer = anim->timer;
    SpriteAnim_Play(anim, index, anim->frame);
    anim->timer = timer;
}

// 0x02126a18
void SpriteAnim_SetTile(MapSpriteAnim *anim, int tile) {
    anim->tile = tile;
    anim->dirtyMain = 1;
    anim->dirtySub = 1;
}

// 0x02126a38
void SpriteAnim_LoadFrame(MapSpriteAnim *anim) {
    if (anim->byteFrames) {
        anim->duration = ((SpriteAnimFrame8 *)anim->frames)[anim->frame].duration;
        anim->cell = ((SpriteAnimFrame8 *)anim->frames)[anim->frame].cell;
    } else {
        anim->duration = ((SpriteAnimFrame *)anim->frames)[anim->frame].duration;
        anim->cell = ((SpriteAnimFrame *)anim->frames)[anim->frame].cell;
    }
    anim->timer = anim->duration;
    anim->dirtyMain = 1;
    anim->dirtySub = 1;
}

// 0x02126aac
void SpriteAnim_TickOnce(MapSpriteAnim *anim) {
    if (anim->timer == 0) {
        return;
    }
    if (--anim->timer != 0) {
        return;
    }
    if (++anim->frame >= anim->frameCount) {
        anim->timer = 0;
        return;
    }
    SpriteAnim_LoadFrame(anim);
}

// 0x02126af8
void SpriteAnim_TickLoop(MapSpriteAnim *anim) {
    if (anim->timer == 0) {
        return;
    }
    if (--anim->timer != 0) {
        return;
    }
    if (++anim->frame >= anim->frameCount) {
        anim->frame = 0;
    }
    SpriteAnim_LoadFrame(anim);
}

// 0x02126b40
void SpriteGfx_OpenFiles(void) {
    viewfiles::g_SpriteGfxFiles.files.character = FileObj_PathToId(s_PathCharacterBin);
    viewfiles::g_SpriteGfxFiles.files.animal = FileObj_PathToId(s_PathAnimalBin);
    viewfiles::g_SpriteGfxFiles.files.enemy = FileObj_PathToId(s_PathEnemyBin);
    viewfiles::g_SpriteGfxFiles.files.item = FileObj_PathToId(s_PathItemBin);
    viewfiles::g_SpriteGfxFiles.files.itemBreak = FileObj_PathToId(s_PathBreakBin);
    viewfiles::g_SpriteGfxFiles.files.extraChar = FileObj_PathToId(s_PathExtraCharBin);
}

// 0x02126c2c
void CharaAnim_InitFixedTile(MapSpriteAnim *anim, int id, u32 index, BOOL mainScreen) {
    SpriteAnim_Init(anim, (u16 *)CharaGfx_Get(id));
    anim->copyChars = 1;
    SpriteAnim_SetTile(anim, 0xef);
    SpriteAnim_Play(anim, index, 0);
    anim->palette = 4;
    SpritePal_LoadPreset(0, 4, mainScreen);
}

// 0x02126c8c
void SpritePal_LoadCharaPreset(int id, BOOL mainScreen) {
    SpritePal_LoadPreset(s_BoyCharaPacks[id].palette, 6, mainScreen);
}

// 0x02126cac
void SpriteAnim_InitFromData(u16 *data, MapSpriteAnim *anim) {
    SpriteAnim_Init(anim, data);
    anim->copyChars = 0;
    SpriteAnim_Play(anim, 0, 0);
    anim->palette = 0;
}

// 0x02126ce4
void SpriteAnim_InitFromDataAt(u16 *data, int tile, MapSpriteAnim *anim) {
    SpriteAnim_Init(anim, data);
    anim->copyChars = 1;
    SpriteAnim_SetTile(anim, tile);
    SpriteAnim_Play(anim, 0, 0);
    anim->palette = 0;
}

// 0x02126d30
void SpriteAnim_InitCharacter(int id, MapSpriteAnim *anim, BOOL mainScreen) {
    int tile;
    SpriteAnim_Init(anim, SpriteGfx_AcquireCharacter(&g_SpriteGfxCache, id, mainScreen));
    anim->copyChars = 1;
    if (mainScreen) {
        tile = ObjCharSlots_AllocKind(g_ObjCharSlotsMain, id);
    } else {
        tile = ObjCharSlots_AllocKind(g_ObjCharSlotsSub, id);
    }
    SpriteAnim_SetTile(anim, tile);
    SpriteAnim_Play(anim, 0, 0);
    if (id < 0x37) {
        anim->palette = 0;
        return;
    }
    if (id < 0x53) {
        return;
    }
    if (id < 0xa7) {
        anim->palette = (id - 0x53) / 12;
        return;
    }
    if (id < 0xaf) {
        anim->palette = s_SpriteCharaPacks[id - 0xa5].objPalette;
    }
}

// 0x02126e0c
void SpriteGfx_ReuseCharacter(int id, MapSpriteAnim *anim, BOOL mainScreen) {
    SpriteGfx_AcquireCharacter(&g_SpriteGfxCache, id, mainScreen);
    if (mainScreen) {
        ObjCharSlots_MarkKind(g_ObjCharSlotsMain, id, anim->tile);
    } else {
        ObjCharSlots_MarkKind(g_ObjCharSlotsSub, id, anim->tile);
    }
}

// 0x02126e60
void SpriteAnim_InitAnimal(int id, MapSpriteAnim *anim, BOOL mainScreen) {
    int tile;
    SpriteAnim_Init(anim, SpriteGfx_AcquireAnimal(&g_SpriteGfxCache, id, mainScreen));
    anim->copyChars = 1;
    if (mainScreen) {
        tile = ObjCharSlots_Alloc(g_ObjCharSlotsMain, 8);
    } else {
        tile = ObjCharSlots_Alloc(g_ObjCharSlotsSub, 8);
    }
    SpriteAnim_SetTile(anim, tile);
    SpriteAnim_Play(anim, 0, 0);
    anim->palette = 0;
}

// 0x02126ee4
void SpriteGfx_ReuseAnimal(int id, MapSpriteAnim *anim, BOOL mainScreen) {
    SpriteGfx_AcquireAnimal(&g_SpriteGfxCache, id, mainScreen);
    if (mainScreen) {
        ObjCharSlots_Mark(g_ObjCharSlotsMain, anim->tile, 8);
    } else {
        ObjCharSlots_Mark(g_ObjCharSlotsSub, anim->tile, 8);
    }
}

// 0x02126f34
void SpriteAnim_InitAnimalOnScreens(int id, MapSpriteAnim *anim, BOOL mainScreen, BOOL subScreen) {
    u16 *data = NULL;
    if (mainScreen) {
        data = SpriteGfx_AcquireAnimal(&g_SpriteGfxCache, id, TRUE);
    }
    if (subScreen) {
        data = SpriteGfx_AcquireAnimal(&g_SpriteGfxCache, id, FALSE);
    }
    if (data == NULL) {
        return;
    }
    SpriteAnim_Init(anim, data);
    SpriteAnim_Play(anim, 0, 0);
}

// 0x02126fa8
void SpriteAnim_InitEnemy(int id, MapSpriteAnim *anim) {
    SpriteAnim_Init(anim, SpriteGfx_AcquireEnemy(&g_SpriteGfxCache, id, TRUE));
    anim->copyChars = 1;
    SpriteAnim_SetTile(anim, ObjCharSlots_Alloc(g_ObjCharSlotsMain, 8));
    SpriteAnim_Play(anim, 0, 0);
    anim->palette = 0;
}

// 0x02127014
void SpriteAnim_InitItemBreak(int id, MapSpriteAnim *anim, BOOL mainScreen) {
    SpriteAnim_Init(anim, SpriteGfx_AcquireItemBreak(&g_SpriteGfxCache, id, mainScreen));
    anim->copyChars = 1;
    SpriteAnim_SetTile(anim, 0x10b);
    SpriteAnim_Play(anim, 0, 0);
    anim->palette = 0;
}

// 0x0212706c
u16 *SpriteGfx_GetItemBreak(int id, BOOL mainScreen) {
    return SpriteGfx_AcquireItemBreak(&g_SpriteGfxCache, id, mainScreen);
}

// 0x0212708c
void SpriteAnim_InitExtraChar(int id, MapSpriteAnim *anim, BOOL mainScreen) {
    int tile;
    u32 size;
    void *buf;
    SpriteAnim_Init(anim, SpriteGfx_AcquireExtraChar(&g_SpriteGfxCache, id, mainScreen));
    anim->copyChars = 1;
    if (mainScreen) {
        tile = ObjCharSlots_Alloc(g_ObjCharSlotsMain, 0x18);
    } else {
        tile = ObjCharSlots_Alloc(g_ObjCharSlotsSub, 0x18);
    }
    SpriteAnim_SetTile(anim, tile);
    SpriteAnim_Play(anim, 0, 0);
    anim->palette = 0xc;
    size = s_ExtraCharPalette[id].size;
    buf = _Znam(size);
    FileObj file;
    FileObj_OpenId(&file, &g_SpriteGfxFiles.extraChar);
    FileObj_Seek(&file, s_ExtraCharPalette[id].offset, 0);
    file.Read(size, buf);
    Pal_LoadObjBlended(buf, 0x180, size, mainScreen);
    _ZdaPv(buf);
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
extern char s_HeadSign_0[];
extern char s_HeadSign_1[];
extern char s_HeadSign_2[];
extern char s_HeadSign_3[];
extern char s_HeadSign_4[];
extern char s_HeadSign_5[];
extern char s_HeadSign_6[];
extern char s_HeadSign_7[];
extern char s_HeadSign_8[];
extern char s_HeadSign_9[];
extern char s_HeadSign_10[];
extern char s_ObjPalette_0[];
extern char s_ObjPalette_1[];
extern char s_ObjPalette_2[];
extern char s_ObjPalette_3[];
extern char s_ObjPalette_4[];
extern char s_ObjPalette_5[];
#pragma explicit_zero_data on
extern const u16 s_ObjTileCounts[] = {
      1,   4,  16,  64,   2,   8,  32, 128,   2,   4,   8,  32,   4,   8,  16,  64,
      2,   4,   8,  32,   4,   8,  16,  64,
};
extern const u32 s_CharaIconPack[] = {
    0x000f659c, 0x00000414,
};
extern const PackEntry s_ExtraCharPacks[] = {
    { 0, 2892, 0, 0 },
};
extern const SpriteFileRange s_ExtraCharPalette[] = {
    { 2892, 64 },
};
extern const SpriteOamAttr s_ShadowOams[] = {
    { 23806,   504, 35984 },
    { 23805,   504, 35986 },
    { 23803, 33264, 35988 },
};
extern void *const s_HeadSignCells[] = {
    (void *)s_HeadSign_0, (void *)s_HeadSign_1, (void *)s_HeadSign_2,
    (void *)s_HeadSign_3, (void *)s_HeadSign_4, (void *)s_HeadSign_5,
    (void *)s_HeadSign_6, (void *)s_HeadSign_7, (void *)s_HeadSign_8,
    (void *)s_HeadSign_9, (void *)s_HeadSign_10,
};
extern const PackEntry s_SpriteCharaPacks[] = {
    { 621704, 23708, 8, 0 },
    { 645412, 24988, 8, 0 },
    { 670400, 10236, 5, 0 },
    { 680636, 10236, 5, 0 },
    { 680636, 10236, 5, 1 },
    { 680636, 10236, 5, 2 },
    { 680636, 10236, 5, 3 },
    { 690872, 10236, 5, 0 },
    { 690872, 10236, 5, 1 },
    { 701108,  3236, 4, 0 },
};
extern const PackEntry s_EnemyPacks[] = {
    {     0,   572, 1, 0 },
    {   572,  1084, 1, 0 },
    {  1656,   572, 1, 0 },
    {  2228,  1084, 1, 0 },
    {  3312,  2500, 2, 0 },
    {  5812,  4964, 3, 0 },
    { 10776,  4964, 3, 0 },
    { 15740, 14632, 3, 0 },
    { 30372, 13176, 3, 0 },
    { 43548, 12028, 3, 0 },
};
extern const PackEntry s_ChildCharaPacks[] = {
    { 757756, 17804, 6, 0 },
    { 775560, 17804, 6, 0 },
    { 793364, 17804, 6, 0 },
    { 811168, 17804, 6, 0 },
    { 828972, 17804, 6, 0 },
    { 846776, 17804, 6, 0 },
    { 704344, 17804, 6, 0 },
    { 722148, 17804, 6, 0 },
    { 739952, 17804, 6, 0 },
    { 864580, 17804, 6, 0 },
    { 882384, 17804, 6, 0 },
    { 900188, 17804, 6, 0 },
    { 917992, 17804, 6, 0 },
    { 935796, 17804, 6, 0 },
    { 953600, 17804, 6, 0 },
    { 971404,  9412, 2, 0 },
    { 980816,  9412, 2, 0 },
    { 990228,  9412, 2, 0 },
    { 999640,  9412, 2, 0 },
};
extern const PackEntry s_ItemBreakPacks[] = {
    {  1368,  684, 0, 0 },
    {     0,  684, 0, 0 },
    {   684,  684, 0, 0 },
    {     0,  684, 0, 0 },
    {  8704, 1020, 0, 0 },
    { 14912, 2344, 0, 0 },
    { 13680,  684, 0, 0 },
    {  6624, 2080, 0, 0 },
    { 10820, 2860, 0, 0 },
    {  2052, 4572, 0, 0 },
    { 17256, 5468, 0, 0 },
    { 10272,  548, 0, 0 },
    { 14364,  548, 0, 0 },
    {  9724,  548, 0, 0 },
    { 29376, 1016, 0, 0 },
    { 35820, 2344, 0, 0 },
    { 34596,  680, 0, 0 },
    { 27296, 2080, 0, 0 },
    { 31480, 3116, 0, 0 },
    { 22724, 4572, 0, 0 },
    { 38164, 5468, 0, 0 },
    { 30936,  544, 0, 0 },
    { 35276,  544, 0, 0 },
    { 30392,  544, 0, 0 },
};
extern const PackEntry s_AnimalPacks[] = {
    {  41272, 22676, 7, 0 },
    {  63948, 22676, 7, 0 },
    {  86624, 22676, 7, 0 },
    { 109300, 10628, 6, 0 },
    { 119928, 22676, 7, 0 },
    { 142604, 22676, 7, 0 },
    { 165280, 22676, 7, 0 },
    { 187956, 10628, 6, 0 },
    { 198584, 22676, 7, 0 },
    { 221260, 22676, 7, 0 },
    { 243936, 22676, 7, 0 },
    { 266612, 10628, 6, 0 },
    { 277240, 19524, 7, 0 },
    { 296764, 28228, 7, 0 },
    { 353220, 28228, 7, 0 },
    { 324992, 28228, 7, 0 },
    { 381448,  9568, 6, 0 },
    { 404044,  2268, 3, 0 },
    { 406312,  8860, 7, 0 },
    { 391016,  3892, 3, 0 },
    { 394908,  9136, 7, 0 },
    {      0,  1904, 1, 0 },
    {   4648,   564, 1, 0 },
    {   1904,   840, 1, 0 },
    {   5212,  1136, 1, 0 },
    {   2744,  1904, 1, 0 },
    {  12208,  2512, 2, 0 },
    {   7200,  1664, 1, 0 },
    {  14720,  3032, 2, 0 },
    {  17752,  2504, 2, 0 },
    {   6348,   852, 1, 0 },
    {  38248,  3024, 1, 0 },
    {  20256,  3576, 2, 0 },
    {  23832,  5852, 5, 0 },
    {   8864,  3344, 3, 0 },
    {  35520,  2728, 2, 0 },
    {  32184,   836, 1, 0 },
    {  29684,  2500, 2, 0 },
    {  33020,  2500, 2, 0 },
};
extern const PackEntry s_CharaPacks[] = {
    {      0,     0,  0, 0 },
    {      0,     0,  6, 0 },
    {      0, 17804,  5, 0 },
    {  17804, 17804,  5, 0 },
    {  35608, 17804,  5, 0 },
    {  53412,  9412,  3, 0 },
    {  62824,  9412,  3, 0 },
    {  72236, 17804,  5, 0 },
    {  90040,  9412,  3, 0 },
    {  99452,  9412,  3, 0 },
    { 108864,  9412,  3, 0 },
    {      0,     0,  2, 0 },
    {      0,     0,  2, 0 },
    { 118276,  9412,  3, 0 },
    { 127688, 17804,  5, 0 },
    { 145492,  9412,  3, 0 },
    { 154904, 12548,  3, 0 },
    { 167452, 12548,  3, 0 },
    { 180000, 12548,  3, 0 },
    { 192548,  9412,  3, 0 },
    { 201960,  9412,  3, 0 },
    { 211372,  9412,  3, 0 },
    { 220784,  9412,  3, 0 },
    { 230196,  9412,  2, 0 },
    { 239608, 12548,  3, 0 },
    { 252156,  9412,  3, 0 },
    { 261568, 12548,  3, 0 },
    { 274116,  9412,  2, 0 },
    { 283528,  9412,  2, 0 },
    { 292940,  9412,  3, 0 },
    { 302352,  9412,  3, 0 },
    { 311764,  9412,  2, 0 },
    { 321176,  9412,  3, 0 },
    { 330588,  9412,  2, 0 },
    { 340000,  9412,  2, 0 },
    { 349412, 12548,  3, 0 },
    { 361960, 12548,  3, 0 },
    { 374508, 12548,  3, 0 },
    { 387056, 12548,  3, 0 },
    { 399604, 12548,  3, 0 },
    { 412152, 12548,  3, 0 },
    { 424700, 12548,  3, 0 },
    { 437248, 12548,  3, 0 },
    { 449796, 12548,  3, 0 },
    { 462344, 12548,  3, 0 },
    { 474892, 13608,  4, 0 },
    { 488500, 12548,  3, 0 },
    { 501048, 20812,  4, 0 },
    { 521860, 12564,  3, 0 },
    { 534424, 13708,  4, 0 },
    { 548132, 21012,  9, 0 },
    { 569144, 16780,  6, 0 },
    { 585924, 23140,  8, 0 },
    { 609064,  8464, 14, 0 },
    { 617528,  4176,  6, 0 },
};
extern const SpriteIconPos s_ItemIconPos[] = {
    { -12, 245 },
    {  -4, 244 },
    { -11, 245 },
    { -12, 245 },
    { -11, 246 },
    { -11, 248 },
    {  -8, 249 },
    {  -8, 248 },
    {  -8, 244 },
    {  -8, 244 },
    { -11, 250 },
    {  -8, 247 },
    {  -8, 248 },
    {  -8, 246 },
    {  -8, 245 },
    {  -8, 245 },
    {  -8, 244 },
    {  -8, 245 },
    {  -8, 245 },
    {  -8, 244 },
    {  -8, 244 },
    {  -8, 244 },
    {  -8, 245 },
    {  -8, 245 },
    {  -8, 244 },
    {  -8, 245 },
    {  -8, 244 },
    {  -8, 244 },
    {  -8, 248 },
    {  -8, 248 },
    {  -8, 248 },
    {  -8, 245 },
    {  -8, 245 },
    {  -8, 245 },
    {  -8, 248 },
    {  -8, 248 },
    {  -8, 248 },
    {  -8, 248 },
    {  -8, 248 },
    {  -8, 248 },
    {  -8, 248 },
    {  -8, 248 },
    {  -8, 248 },
    {  -8, 244 },
    {  -8, 244 },
    {  -8, 244 },
    {  -8, 245 },
    {  -8, 245 },
    {  -8, 245 },
    {  -8, 246 },
    {  -8, 246 },
    {  -8, 246 },
    {  -8, 244 },
    {  -8, 244 },
    {  -8, 244 },
    {  -7, 247 },
    {  -7, 246 },
    {  -8, 244 },
    {  -8, 244 },
    {  -8, 244 },
    { -12, 244 },
    {  -8, 244 },
    {  -8, 244 },
    {  -8, 247 },
    {  -8, 247 },
    {  -7, 247 },
    {  -7, 247 },
    {  -7, 247 },
    {  -7, 247 },
    {  -7, 248 },
    {  -7, 248 },
    {  -7, 248 },
    {  -8, 246 },
    {  -8, 246 },
    {  -8, 244 },
    {  -8, 245 },
    {  -8, 246 },
    {  -8, 244 },
    {  -8, 244 },
    {  -7, 244 },
    {  -8, 244 },
    {  -8, 245 },
    {  -8, 245 },
    {  -8, 246 },
    {  -8, 244 },
    {  -8, 245 },
    {  -8, 245 },
    {  -8, 246 },
    {  -8, 245 },
    {  -8, 245 },
    {  -8, 244 },
    {  -8, 246 },
    {  -8, 245 },
    {  -8, 244 },
    {  -8, 244 },
    {  -8, 247 },
    {  -8, 247 },
    {  -8, 246 },
    {  -8, 248 },
    {  -8, 246 },
    {  -8, 246 },
    {  -8, 246 },
    {  -8, 246 },
    {  -8, 245 },
    {  -8, 247 },
    {  -8, 245 },
    {  -8, 247 },
    {  -8, 247 },
    {  -8, 247 },
    {  -8, 246 },
    {  -8, 247 },
    {  -8, 247 },
    {  -8, 246 },
    {  -8, 246 },
    {  -8, 246 },
    {  -8, 247 },
    {  -8, 246 },
    {  -8, 246 },
    {  -8, 244 },
    {  -8, 244 },
    {  -8, 244 },
    {  -8, 244 },
    {  -8, 245 },
    {  -8, 245 },
    {  -8, 246 },
    {  -8, 245 },
    {  -8, 245 },
    {  -8, 246 },
    {  -8, 245 },
    {  -8, 246 },
    {  -8, 245 },
    {  -7, 245 },
    {  -8, 244 },
    {  -8, 245 },
    {  -8, 244 },
    {  -8, 246 },
    {  -8, 245 },
    {  -8, 245 },
    {  -8, 245 },
    {  -8, 245 },
    {  -8, 245 },
    {  -8, 245 },
    {  -8, 244 },
    {  -8, 244 },
    {  -8, 246 },
    {  -8, 246 },
    {  -8, 246 },
    {  -8, 245 },
    {  -8, 246 },
    {  -8, 247 },
    {  -8, 245 },
    {  -8, 245 },
    {  -8, 246 },
    {  -8, 245 },
    {  -8, 245 },
    {  -8, 247 },
    {  -8, 247 },
    {  -8, 247 },
    {  -8, 244 },
    {  -8, 247 },
    {  -8, 247 },
    {  -8, 247 },
    {  -8, 248 },
    {  -8, 248 },
    {  -8, 248 },
    {  -8, 248 },
    {  -8, 248 },
    {  -8, 248 },
    {  -8, 248 },
    {  -8, 248 },
    {  -8, 248 },
    {  -8, 248 },
    {  -8, 247 },
    {  -8, 248 },
    {  -8, 245 },
    {  -8, 246 },
    {  -8, 247 },
    {  -8, 247 },
    {  -8, 247 },
    {  -8, 246 },
    {  -8, 246 },
    {  -8, 245 },
    {  -8, 245 },
    {  -8, 246 },
    {  -8, 246 },
    {  -8, 245 },
    {  -8, 246 },
    {  -8, 246 },
    {  -8, 247 },
    {  -8, 248 },
    {  -8, 245 },
    {  -8, 245 },
    {  -8, 247 },
    {  -8, 246 },
    {  -8, 248 },
    {  -8, 248 },
    {  -8, 248 },
    {  -8, 246 },
    {  -8, 244 },
    {  -8, 246 },
    {  -8, 246 },
    {  -8, 246 },
    {  -8, 246 },
    {  -8, 246 },
    {  -8, 246 },
    {  -8, 246 },
    {  -8, 246 },
    {  -8, 246 },
    {  -8, 246 },
    {  -8, 246 },
    {  -8, 246 },
    {  -8, 246 },
    {  -8, 246 },
    {  -8, 246 },
    {  -8, 246 },
    {  -8, 246 },
    {  -8, 246 },
    {  -8, 246 },
    {  -8, 246 },
    {  -8, 246 },
    {  -8, 246 },
    {  -8, 246 },
    {  -8, 246 },
    {  -8, 246 },
    {  -8, 246 },
    {  -8, 246 },
    {  -8, 246 },
    {  -8, 244 },
    {  -9, 246 },
    { -10, 244 },
    {  -8, 247 },
    {  -8, 247 },
    {  -8, 247 },
    {  -5, 245 },
    {  -7, 247 },
    {  -7, 246 },
    {  -9, 244 },
    {  -8, 244 },
    { -11, 244 },
    {  -9, 245 },
    { -10, 244 },
    {  -8, 245 },
    {  -9, 244 },
    {  -8, 245 },
    {  -8, 245 },
    { -11, 245 },
    { -11, 245 },
    {  -8, 245 },
    {  -8, 245 },
    {  -8, 245 },
    {  -8, 246 },
    {  -8, 244 },
    {  -8, 245 },
    {  -8, 245 },
    {  -8, 245 },
    {  -8, 246 },
    {  -8, 246 },
    {  -8, 246 },
    {  -7, 246 },
    {  -7, 246 },
    {  -7, 246 },
    {  -8, 245 },
    {  -8, 245 },
    {  -8, 245 },
    {  -8, 245 },
    {  -8, 245 },
    {  -8, 245 },
    {  -8, 245 },
    {  -8, 245 },
    {  -8, 245 },
    {  -8, 245 },
    {  -9, 244 },
    {  -8, 246 },
    { -16, 240 },
    { -16, 240 },
    { -16, 240 },
    { -16, 240 },
    { -16, 240 },
    { -16, 240 },
    { -16, 240 },
    { -16, 240 },
    { -16, 240 },
    { -16, 240 },
    { -16, 240 },
    { -16, 240 },
    { -16, 240 },
    { -16, 240 },
    { -16, 240 },
    { -16, 240 },
    { -16, 240 },
    { -16, 240 },
    { -16, 240 },
    { -16, 240 },
    {  -8, 244 },
    {  -8, 244 },
    {  -8, 244 },
    {  -8, 245 },
    {  -8, 244 },
    {  -8, 244 },
    {  -8, 244 },
    {  -8, 244 },
    {  -8, 244 },
    {  -8, 244 },
    {  -8, 244 },
    {  -8, 244 },
    {  -8, 247 },
    {  -8, 244 },
    {  -8, 245 },
    {  -8, 245 },
    {  -8, 244 },
    {  -8, 246 },
    {  -8, 244 },
    {  -8, 244 },
    {  -8, 249 },
    {  -8, 249 },
    {  -8, 244 },
    {  -8, 249 },
    {  -8, 249 },
    {  -8, 245 },
    {  -8, 249 },
    {  -8, 248 },
    {  -8, 246 },
    {   0,   0 },
    {   0,   0 },
    {   0,   0 },
    {   0,   0 },
    {   0,   0 },
    {   0,   0 },
    {  -8, 244 },
    {  -8, 244 },
    {  -8, 244 },
    {  -8, 246 },
    {  -8, 244 },
    {  -8, 244 },
    {  -8, 244 },
    {  -8, 244 },
    {  -8, 244 },
    {  -8, 244 },
    {  -8, 244 },
    {  -8, 244 },
    {  -8, 244 },
    {  -8, 244 },
    {  -8, 244 },
    {  -8, 244 },
    {  -8, 244 },
    {  -8, 244 },
    {  -8, 244 },
    {  -8, 244 },
    {  -8, 244 },
    {  -8, 244 },
    {  -8, 244 },
    {  -8, 244 },
    {  -8, 244 },
    {  -8, 245 },
    {  -8, 244 },
    {  -8, 244 },
    {  -8, 244 },
    {  -8, 244 },
    {  -8, 245 },
    {  -8, 245 },
    {  -8, 245 },
    {  -8, 244 },
    {  -8, 244 },
    {  -8, 244 },
    {  -8, 246 },
    {  -8, 246 },
    {  -8, 246 },
    {  -8, 244 },
    {  -8, 244 },
    {  -8, 244 },
    {  -8, 245 },
    {  -8, 245 },
    {  -8, 245 },
    {  -8, 245 },
    {  -8, 244 },
    {  -8, 244 },
    {  -8, 244 },
    {  -8, 245 },
    {  -8, 245 },
    {  -8, 247 },
    {  -8, 247 },
    {  -8, 245 },
    {  -8, 245 },
    {  -8, 244 },
    {  -8, 244 },
    {  -8, 244 },
    {  -7, 246 },
    {  -7, 246 },
    {  -7, 246 },
    {  -7, 246 },
    {  -7, 246 },
    {  -8, 248 },
    {  -8, 240 },
    {  -7, 240 },
    {  -8, 244 },
    {  -8, 246 },
    {  -8, 247 },
    {  -8, 245 },
    {  -8, 245 },
    {  -8, 245 },
    {  -8, 248 },
    {  -8, 248 },
    {  -8, 248 },
    {  -8, 248 },
    {  -8, 248 },
    {  -8, 248 },
};
extern const u16 *const s_ObjPalettePresets[] = {
    (const u16 *)s_ObjPalette_0, (const u16 *)s_ObjPalette_1, (const u16 *)s_ObjPalette_2,
    (const u16 *)s_ObjPalette_3, (const u16 *)s_ObjPalette_4, (const u16 *)s_ObjPalette_5,
};
char s_PathEffectBin[] = "/effect/effect.bin";
char s_PathCharacterBin[] = "/chara/character.bin";
char s_PathAnimalBin[] = "/chara/animal.bin";
char s_PathEnemyBin[] = "/chara/enemy.bin";
char s_PathItemBin[] = "/item/item.bin";
char s_PathBreakBin[] = "/item/break.bin";
char s_PathExtraCharBin[] = "/chara/extrachar.bin";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
