#include "game/file_stream.h"
#include "game/GameData.h"
#include "game/UiScreen.h"

/* Section offsets at the start of a cons_obj / cons_bg entry. */
struct ConsGfxHeader {
    u32 cells;    /* 0x0: sprite cell data (cons_obj) / palette (cons_bg) */
    u32 palette;  /* 0x4 */
    u32 tiles;    /* 0x8 */
    u32 end;      /* 0xC */
};

extern "C" {
extern GameData *g_GameData;
extern const char s_Path_OpenConsObj_ES[];  /* "/console/cons_obj_E.bin" */
extern const char s_Path_OpenConsObj_FR[];  /* "/console/cons_obj_F.bin" */
extern const char s_Path_OpenConsObj_DE[];  /* "/console/cons_obj_G.bin" */
extern const char s_Path_OpenConsObj_IT[];  /* "/console/cons_obj_I.bin" */
extern const char s_Path_OpenConsObj_1_ES[];  /* "/console/cons_obj_S.bin" */
extern const char s_Path_OpenConsObj_0[];  /* "/console/cons_obj.bin" */
}

/* Opens the cons_obj file of the current language (Japanese file for language 0). */
static inline void OpenConsObj(FileStreamObj &file) {
    int lang = g_GameData->language;
    if (lang == 0) {
        file.Open(s_Path_OpenConsObj_0);
    } else if (lang == 2) {
        file.Open(s_Path_OpenConsObj_FR);
    } else if (lang == 3) {
        file.Open(s_Path_OpenConsObj_DE);
    } else if (lang == 4) {
        file.Open(s_Path_OpenConsObj_IT);
    } else if (lang == 5) {
        file.Open(s_Path_OpenConsObj_1_ES);
    } else {
        file.Open(s_Path_OpenConsObj_ES);
    }
}

/* OAM entry (GXOamAttr): attributes 0..2 and one parameter of an affine group. */
struct OamAttr {
    u16 attr0;
    u16 attr1;
    u16 attr2;
    s16 affineParam;
};

/* 2x2 fx32 matrix (MtxFx22). */
struct MtxFx22 {
    fx32 _00, _01, _10, _11;
};

/* G2_SetOBJAffine: the 4 parameters of an affine group are spread over 4 OAM entries. */
static inline void SetObjAffine(OamAttr *oam, const MtxFx22 *m) {
    oam[0].affineParam = (s16)(m->_00 >> 4);
    oam[1].affineParam = (s16)(m->_01 >> 4);
    oam[2].affineParam = (s16)(m->_10 >> 4);
    oam[3].affineParam = (s16)(m->_11 >> 4);
}

extern "C" {
void MTX_Scale22_(MtxFx22 *dst, fx32 x, fx32 y);
extern char vtbl_HeapArrayU32[];  /* HeapArray<u32> vtable */
void *_Znam(u32 size);
void Containers_EmptyDtor(void *self);  /* IArray destructor body */
}

/* Temporary HeapArray<u32> of `bytes` bytes (inline constructor/destructor). */
/* Same layout as HeapU32Buf, without the allocating constructor: BgChar_LoadSolid builds this and works on
   it through a cast reference, which keeps &buf in a callee-saved register across _Znam (ROM r4). */
struct HeapU32Buf2 {
    void *vtable;
    int count;
    u32 *data;
    HeapU32Buf2(u32 n) : vtable(vtbl_HeapArrayU32), count(n), data(NULL) {}
};

struct HeapU32Buf {
    void *vtable;  /* 0x0: vtbl_HeapArrayU32 */
    int count;     /* 0x4 */
    u32 *data;     /* 0x8 */

    HeapU32Buf(u32 bytes) : vtable(vtbl_HeapArrayU32), count(bytes / 4), data(NULL) {
        data = (u32 *)_Znam(count * 4);
    }
    HeapArray<u32> *Arr() { return (HeapArray<u32> *)this; }
    u32 *Data() { return &Arr()->At(0); }
    u32 Bytes() { return Arr()->Size() * 4; }
    u32 InitBytes(u32 bytes) { data = (u32 *)_Znam(bytes / 4 * 4); return Bytes(); }
    void Destroy() {
        vtable = vtbl_HeapArrayU32;
        if (!Arr()->Offset()) {
            _ZdaPv(data);
            count = 0;
        }
        Containers_EmptyDtor(this);
    }
};

extern "C" {

void *_Znam(u32 size);
void _ZdaPv(void *p);
u8 *Pal_GetObj(BOOL mainScreen);
void Pal_MarkObjDirty(BOOL mainScreen);
u8 *Pal_GetObjBase(BOOL mainScreen);
void Map_ReadAt(FileObj *file, u32 offset, u32 size, void *dst);
void Cells_ApplyTileOffset(void *cells, int tileSlot, int palSlot);
void DC_FlushRange(const void *p, u32 size);
void MIi_CpuCopy32(const void *src, void *dst, u32 size);
extern const char s_Path_ConsObj_LoadFarmBuilding_0[];
void ConsBg_Load(int index, void *tileDst, void *mapDst, int palSlot, u8 mainScreen);
void ConsObj_LoadTiles(int index, void *tileDst, int palSlot, BOOL mainScreen);
extern const char *s_ConsBg_Load_0[];
extern const char *s_ConsObj_LoadTiles_0[];
u8 *Pal_GetBg(u8 mainScreen);
u8 *Pal_GetBgBase(u8 mainScreen);
void Pal_MarkBgDirty(u8 mainScreen);
void Map_ReadLZ(FileObj *file, u32 offset, u32 size, void *dst);
void BgChar_LoadSolid(void (*load)(const void *src, u32 offset, u32 size), int slot, int blocks, int color);
void MIi_CpuClearFast(u32 data, void *dst, u32 size);
void Oam_SetDefaultAffine(OamAttr *oam);

/*
 * BG3 frame characters (0x460 bytes each). The ROM takes the size from an end symbol at 0x021928CC that
 * is a different relocation target than s_TabTiles_FR (two literal-pool words): written as
 * `s_TabPalette - 0x460` (same address, no new symbol needed).
 */
extern char s_TabTiles[];
extern char s_TabTiles_FR[];  /* BG3 frame characters, language 2 */
extern char s_TabPalette[];  /* frame palette (BG and OBJ) */
extern char s_TabScreen[];  /* end of the palette */
void Pal_LoadBg(const void *src, u32 offset, u32 size, BOOL mainScreen);
void Pal_LoadObj(const void *src, u32 offset, u32 size, BOOL mainScreen);
void GXS_LoadBG3Char(const void *src, u32 offset, u32 size);
void MI_DmaFill32(u32 dmaNo, void *dest, u32 data, u32 size);

}  // extern "C"

/* NitroSDK 2D register inlines (GX.h / GX_bgcnt.h / GX_g2.h). */
#define REG_GX_DISPCNT (*(volatile u32 *)0x04000000)
#define REG_GXS_DISPCNT (*(volatile u32 *)0x04001000)

static inline void CB_SetVisiblePlane(volatile u32 *dispcnt, int plane) {
    *dispcnt = (u32)((*dispcnt & ~0x1f00) | (plane << 8));
}
static inline void CB_SetOBJVRamModeChar(volatile u32 *dispcnt, int mode) {
    *dispcnt = (u32)(*dispcnt & ~(0x00300000 | 0x10) | mode);
}
static inline void CB_SetBGControl(volatile u16 *cnt, int screenSize, int colorMode, int screenBase, int charBase,
                                   int extPltt) {
    *cnt = (u16)((*cnt & (0x3 | 0x40)) | (screenSize << 14) | (colorMode << 7) | (screenBase << 8) | (charBase << 2) |
                 (extPltt << 13));
}
static inline void CB_SetBGControlText(volatile u16 *cnt, int screenSize, int colorMode, int screenBase, int charBase) {
    *cnt = (u16)((*cnt & (0x3 | 0x40)) | (screenSize << 14) | (colorMode << 7) | (screenBase << 8) | (charBase << 2));
}
static inline void CB_SetBGPriority(volatile u16 *cnt, int priority) {
    *cnt = (u16)((*cnt & ~0x3) | (priority << 0));
}
static inline void CB_SetBGOffset(volatile u32 *ofs, int h, int v) {
    *ofs = (u32)(((h << 0) & 0x1ff) | ((v << 16) & 0x1ff0000));
}

/* Common BG setup of both screens: BG0..3 text BGs, BG3 frame at the back, offsets 0. */
#define CB_SETUP_BGS(base)                                                    \
    do {                                                                      \
        CB_SetBGControl((volatile u16 *)((base) + 0x8), 0, 0, 0, 1, 0);       \
        CB_SetBGControl((volatile u16 *)((base) + 0xa), 0, 0, 2, 6, 0);       \
        CB_SetBGControlText((volatile u16 *)((base) + 0xc), 0, 0, 4, 4);      \
        CB_SetBGControlText((volatile u16 *)((base) + 0xe), 0, 0, 6, 1);      \
        CB_SetBGPriority((volatile u16 *)((base) + 0x8), 3);                  \
        CB_SetBGPriority((volatile u16 *)((base) + 0xa), 3);                  \
        CB_SetBGPriority((volatile u16 *)((base) + 0xc), 3);                  \
        CB_SetBGPriority((volatile u16 *)((base) + 0xe), 0);                  \
        CB_SetBGOffset((volatile u32 *)((base) + 0x10), 0, 0);                \
        CB_SetBGOffset((volatile u32 *)((base) + 0x14), 0, 0);                \
        CB_SetBGOffset((volatile u32 *)((base) + 0x18), 0, 0);                \
        CB_SetBGOffset((volatile u32 *)((base) + 0x1c), 0, 0);                \
    } while (0)

extern "C" {

/* Sub screen: all planes, no blending, 1D 64K OBJ, the BG layout above, BG3 frame + palettes. */
// 0x020255cc
void SubScreen_InitDisplay(void) {
    CB_SetVisiblePlane(&REG_GXS_DISPCNT, 0x1f);
    *(volatile u16 *)0x04001050 = 0;
    REG_GX_DISPCNT &= ~0xe000;
    CB_SetOBJVRamModeChar(&REG_GXS_DISPCNT, 0x00200010);
    CB_SETUP_BGS(0x04001000);
    MI_DmaFill32(3, (void *)0x06200000, 0, 0x20000);
    if (g_GameData->language == 2) {
        GXS_LoadBG3Char(s_TabTiles_FR, 0, (s_TabPalette - 0x460) - s_TabTiles);
    } else {
        GXS_LoadBG3Char(s_TabTiles, 0, (s_TabPalette - 0x460) - s_TabTiles);
    }
    u32 size = s_TabScreen - s_TabPalette;
    Pal_LoadBg(s_TabPalette, 0, size, FALSE);
    Pal_LoadObj(s_TabPalette, 0, size, FALSE);
}

/* Main screen: the same layout (BG and OBJ VRAM cleared, the BG offsets of DISPCNT reset). */
// 0x02025750
void MainScreen_InitDisplay(void) {
    CB_SetVisiblePlane(&REG_GX_DISPCNT, 0x1f);
    *(volatile u16 *)0x04000050 = 0;
    CB_SetOBJVRamModeChar(&REG_GX_DISPCNT, 0x00200010);
    REG_GX_DISPCNT = (u32)((REG_GX_DISPCNT & ~0x38000000) | (0 << 27));
    REG_GX_DISPCNT = (u32)((REG_GX_DISPCNT & ~0x07000000) | (0 << 24));
    CB_SETUP_BGS(0x04000000);
    DC_FlushRange((void *)0x06000000, 0x4000);
    MI_DmaFill32(3, (void *)0x06000000, 0, 0x4000);
    if (g_GameData->language == 2) {
        GXS_LoadBG3Char(s_TabTiles_FR, 0, (s_TabPalette - 0x460) - s_TabTiles);
    } else {
        GXS_LoadBG3Char(s_TabTiles, 0, (s_TabPalette - 0x460) - s_TabTiles);
    }
    u32 size = s_TabScreen - s_TabPalette;
    Pal_LoadBg(s_TabPalette, 0, size, TRUE);
    Pal_LoadObj(s_TabPalette, 0, size, TRUE);
}
/* Sets OBJ affine parameter groups 0 (identity) and 1 (scale 0x119A = 1.1) in an OAM buffer. */
// 0x020258f4
void Oam_SetDefaultAffine(OamAttr *oam) {
    MtxFx22 identity;
    MtxFx22 scale;
    MTX_Scale22_(&identity, 0x1000, 0x1000);
    MTX_Scale22_(&scale, 0x119A, 0x119A);
    SetObjAffine(&oam[0], &identity);
    SetObjAffine(&oam[4], &scale);
}

/* BgChar_LoadSolid: the cbret:: class-pointer return views add the pcodes that put mwcc's 100-pcode block split
   before the load() call, as in the ROM (scheduling.md [DR3]). */
}  // extern "C"
namespace cbret {
extern "C" HeapU32Buf *MIi_CpuClearFast(u32 data, void *dst, u32 size);
extern "C" HeapU32Buf *DC_FlushRange(const void *p, u32 size);
}
extern "C" {
// 0x0202598c
void BgChar_LoadSolid(void (*load)(const void *src, u32 offset, u32 size), int slot, int blocks, int color) {
    HeapU32Buf2 b2((u32)(blocks << 5) >> 2);
    HeapU32Buf &buf = *(HeapU32Buf *)&b2;
    u32 bytes = buf.InitBytes(blocks << 5);
    cbret::MIi_CpuClearFast(((color & 0xf) << 28) | ((color & 0xf) << 24) | ((color & 0xf) << 20) | ((color & 0xf) << 16) |
                         ((color & 0xf) << 12) | ((color & 0xf) << 8) | ((color & 0xf) << 4) | (color & 0xf),
                     ((HeapU32Buf *)&b2)->Data(), bytes);
    cbret::DC_FlushRange(((HeapU32Buf *)&b2)->Data(), ((HeapU32Buf *)&b2)->Bytes());
    load(((HeapU32Buf *)&b2)->Data(), slot << 5, ((HeapU32Buf *)&b2)->Bytes());
    ((HeapU32Buf *)&b2)->Destroy();
}

/*
 * Loads cons_bg entry `index` of the current language: palette into BG palette slot `palSlot`,
 * tiles to `tileDst` (LZ-compressed for entries < 0x19) and the screen map to `mapDst`.
 */
// 0x02025acc
void ConsBg_Load(int index, void *tileDst, void *mapDst, int palSlot, u8 mainScreen) {
    FileStreamObj file;
    file.Open(s_ConsBg_Load_0[g_GameData->language - 1]);
    Map_SeekRecord(&file, index);
    ConsGfxHeader hdr;
    file.Read(sizeof(hdr), &hdr);
    u32 palSize = hdr.palette - hdr.cells;
    if (palSize != 0) {
        u8 *pal = Pal_GetBg(mainScreen) + palSlot * 32;
        u8 *palCopy = Pal_GetBgBase(mainScreen) + palSlot * 32;
        Map_ReadAt(&file, hdr.cells, palSize, pal);
        MIi_CpuCopy32(pal, palCopy, palSize);
        Pal_MarkBgDirty(mainScreen);
    }
    u32 tileSize = hdr.tiles - hdr.palette;
    if (tileSize != 0) {
        if (index < 0x19) {
            Map_ReadLZ(&file, hdr.palette, tileSize, tileDst);
        } else {
            Map_ReadAt(&file, hdr.palette, tileSize, tileDst);
            DC_FlushRange(tileDst, tileSize);
        }
    }
    u32 mapSize = hdr.end - hdr.tiles;
    if (mapSize != 0) {
        Map_ReadLZ(&file, hdr.tiles, mapSize, mapDst);
    }
}

/*
 * Loads the palette (into OBJ palette slot `palSlot`) and the LZ-compressed tiles (to `tileDst`)
 * of entry `index` of the per-language cons_obj table s_ConsObj_LoadTiles_0.
 */
// 0x02025c14
void ConsObj_LoadTiles(int index, void *tileDst, int palSlot, BOOL mainScreen) {
    FileStreamObj file;
    file.Open(s_ConsObj_LoadTiles_0[g_GameData->language - 1]);
    Map_SeekRecord(&file, index);
    u32 hdr[3];
    file.Read(sizeof(hdr), hdr);
    u32 size = hdr[1] - hdr[0];
    if (size != 0) {
        u8 *pal = Pal_GetObj(mainScreen) + palSlot * 32;
        u8 *palCopy = Pal_GetObjBase(mainScreen) + palSlot * 32;
        Map_ReadAt(&file, hdr[0], size, pal);
        MIi_CpuCopy32(pal, palCopy, size);
        Pal_MarkObjDirty(mainScreen);
    }
    size = hdr[2] - hdr[1];
    if (size != 0) {
        Map_ReadLZ(&file, hdr[1], size, tileDst);
    }
}

/* ConsObj constructor (OBJ graphics loaded from cons_obj) */
// 0x02025d1c
void ConsObj_Construct(ConsObj *self) {
    self->vtable = vtbl_ConsObj;
    self->data = NULL;
    self->tileSlot = 0;
    self->tileBlocks = 0;
}

/* Frees the loaded cell data (also the destructor body). */
// 0x02025d3c
void ConsObj_Free(ConsObj *self) {
    _ZdaPv(self->data);
    self->data = NULL;
}

/*
 * Loads cons_obj entry `index`: cell data (kept in `data`), its palette into OBJ palette slot
 * `palSlot` (and the extended copy), the tiles into OBJ VRAM at tile `tileSlot`.
 */
// 0x02025d58
void ConsObj_Load(ConsObj *self, int index, int tileSlot, int palSlot, BOOL mainScreen) {
    ConsObj_Free(self);
    FileStreamObj file;
    OpenConsObj(file);
    Map_SeekRecord(&file, index);
    ConsGfxHeader hdr;
    file.Read(sizeof(hdr), &hdr);
    u32 size = hdr.palette - hdr.cells;
    self->data = _Znam(size);
    Map_ReadAt(&file, hdr.cells, size, self->data);
    Cells_ApplyTileOffset(self->data, tileSlot, palSlot);
    u8 *pal = Pal_GetObj(mainScreen) + palSlot * 32;
    u8 *palCopy = Pal_GetObjBase(mainScreen) + palSlot * 32;
    u32 palSize = hdr.tiles - hdr.palette;
    Map_ReadAt(&file, hdr.palette, palSize, pal);
    MIi_CpuCopy32(pal, palCopy, palSize);
    Pal_MarkObjDirty(mainScreen);
    u8 *tiles = (u8 *)(mainScreen ? 0x6400000 : 0x6600000) + tileSlot * 128;
    u32 tileSize = hdr.end - hdr.tiles;
    Map_ReadAt(&file, hdr.tiles, tileSize, tiles);
    DC_FlushRange(tiles, tileSize);
    self->tileSlot = tileSlot;
    self->tileBlocks = tileSize >> 7;
}

/*
 * Loads farm building `building` (variant `variant`) from /console/farm_build.bin for the sub
 * screen: cells, tiles at OBJ tile `tileSlot`, 3 palettes (0x60 bytes) into slot `palSlot`.
 */
// 0x02025f44
void ConsObj_LoadFarmBuilding(ConsObj *self, int building, int variant, u16 tileSlot, int palSlot) {
    int entry;
    int palIndex;
    ConsObj_Free(self);
    switch (building) {
    case 1:
        entry = 0;
        palIndex = 0;
        break;
    case 2:
        entry = 1;
        palIndex = 4;
        break;
    case 3:
        entry = 2;
        palIndex = 0;
        break;
    case 4:
        entry = 3;
        palIndex = 0;
        break;
    case 5:
        entry = 4;
        palIndex = 0;
        break;
    case 6:
        entry = 5;
        palIndex = 0;
        break;
    case 7:
        entry = 6;
        palIndex = 8;
        break;
    case 8:
        entry = 7;
        palIndex = 12;
        break;
    case 15:
        entry = 8;
        palIndex = 16;
        variant = 0;
        break;
    }
    FileObj file;
    file.Open(s_Path_ConsObj_LoadFarmBuilding_0);
    u32 buf[4];
    FileObj_Seek(&file, entry * 4, 0);
    file.Read(4, &buf[0]);
    FileObj_Seek(&file, buf[0] + variant * 8, 0);
    file.Read(12, &buf[1]);
    u32 size = buf[2] - buf[1];
    self->data = _Znam(size);
    FileObj_Seek(&file, buf[1], 0);
    file.Read(size, self->data);
    Cells_ApplyTileOffset(self->data, tileSlot, palSlot);
    u32 tileSize = buf[3] - buf[2];
    u8 *tiles = (u8 *)0x6600000 + tileSlot * 128;
    FileObj_Seek(&file, buf[2], 0);
    file.Read(tileSize, tiles);
    DC_FlushRange(tiles, tileSize);
    palIndex += variant;
    FileObj_Seek(&file, 0x24, 0);
    file.Read(12, &buf[0]);
    FileObj_Seek(&file, buf[0] + palIndex * 0x60, 0);
    u8 *pal = Pal_GetObj(FALSE) + palSlot * 32;
    u8 *palCopy = Pal_GetObjBase(FALSE) + palSlot * 32;
    file.Read(0x60, pal);
    MIi_CpuCopy32(pal, palCopy, 0x60);
    Pal_MarkObjDirty(FALSE);
    self->tileSlot = tileSlot;
    self->tileBlocks = tileSize >> 7;
}

/*
 * Loads cons_obj entry `index` for the sub screen with one 16-colour palette (number `palEntry`
 * of the entry) into OBJ palette slot `palSlot`.
 */
// 0x020261a4
void ConsObj_LoadSub(ConsObj *self, int index, int palEntry, u16 tileSlot, int palSlot) {
    ConsObj_Free(self);
    FileStreamObj file;
    OpenConsObj(file);
    Map_SeekRecord(&file, index);
    ConsGfxHeader hdr;
    file.Read(sizeof(hdr), &hdr);
    u32 size = hdr.palette - hdr.cells;
    self->data = _Znam(size);
    Map_ReadAt(&file, hdr.cells, size, self->data);
    Cells_ApplyTileOffset(self->data, tileSlot, palSlot);
    u8 *pal = Pal_GetObj(FALSE) + palSlot * 32;
    u8 *palCopy = Pal_GetObjBase(FALSE) + palSlot * 32;
    Map_ReadAt(&file, hdr.palette + palEntry * 64, 64, pal);
    MIi_CpuCopy32(pal, palCopy, 64);
    Pal_MarkObjDirty(FALSE);
    u8 *tiles = (u8 *)0x6600000 + tileSlot * 128;
    u32 tileSize = hdr.end - hdr.tiles;
    Map_ReadAt(&file, hdr.tiles, tileSize, tiles);
    DC_FlushRange(tiles, tileSize);
    self->tileSlot = tileSlot;
    self->tileBlocks = tileSize >> 7;
}

/* Loads only the cell data of part `part` of a multi-part cons_obj entry (entry 51). */
// 0x02026380
void ConsObj_LoadPartCells(ConsObj *self, int index, int part, u16 tileSlot) {
    ConsObj_Free(self);
    FileStreamObj file;
    OpenConsObj(file);
    Map_SeekRecord(&file, index);
    FileObj_Seek(&file, part * 4 + 8, 1);
    u32 range[2];
    file.Read(sizeof(range), range);
    u32 size = range[1] - range[0];
    self->data = _Znam(size);
    Map_ReadAt(&file, range[0], size, self->data);
    Cells_ApplyTileOffset(self->data, tileSlot, 0);
    self->tileSlot = tileSlot;
    self->tileBlocks = 0;
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void _ZN2vt12HeapArrayU32D1Ev(void);
void _ZN2vt12HeapArrayU32D0Ev(void);
void _ZN2vt12HeapArrayU325BeginEv(void);
void _ZNK2vt12HeapArrayU325BeginEv(void);
void _ZN2vt12HeapArrayU323EndEv(void);
void _ZNK2vt12HeapArrayU323EndEv(void);
void _ZNK2vt12HeapArrayU324SizeEv(void);
void _ZN2vt12HeapArrayU322AtEi(void);
void _ZNK2vt12HeapArrayU322AtEi(void);
void _ZNK2vt12HeapArrayU326OffsetEv(void);
void Vt0217963c_Dtor(void);
void Vt0217963c_DeletingDtor(void);
void _ZN2vt12ClosingFileBD1Ev(void);
void _ZN2vt12ClosingFileBD0Ev(void);
void _ZN11ClosingFileD1Ev(void);
void _ZN11ClosingFileD0Ev(void);
void ConsMsg_Dtor(void);
void ConsMsg_DeletingDtor(void);
void ConsObj_Dtor(void);
void ConsObj_DeletingDtor(void);
extern char s_Txt_ConsBg_Load_0_EN[];
extern char s_Txt_ConsBg_Load_0_FR[];
extern char s_Txt_ConsBg_Load_0_DE[];
extern char s_Txt_ConsBg_Load_0_IT[];
extern char s_Txt_ConsBg_Load_0_ES[];
extern char s_Path_OpenConsObj_ES[];
extern char s_Path_OpenConsObj_FR[];
extern char s_Path_OpenConsObj_DE[];
extern char s_Path_OpenConsObj_IT[];
extern char s_Path_OpenConsObj_1_ES[];
#pragma explicit_zero_data on
u32 data_02179590[] = {
    0xffff0000,
};
u16 s_IsTrue_0[] = {
    0, 0,
};
u32 s_Diary_InitGraphics_0 = 0;
u32 s_Diary_InitGraphics_1 = 0;
u32 g_MenuTextFirstChr[] = {
    0x00000000,
};
u32 s_HSprite_DaysScreenInit_0 = 0;
u32 s_CookConfirm_Redraw_0 = 0;
u32 g_VramFreeOffset[] = {
    0x00000000, 0x00000000,
};
u32 g_TextStyle[] = {
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
};
u32 g_TextStyle2[] = {
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
};
const char *s_ConsBg_Load_0[] = {
    s_Txt_ConsBg_Load_0_EN, s_Txt_ConsBg_Load_0_FR, s_Txt_ConsBg_Load_0_DE, s_Txt_ConsBg_Load_0_IT,
    s_Txt_ConsBg_Load_0_ES,
};
const char *s_ConsObj_LoadTiles_0[] = {
                           s_Path_OpenConsObj_ES,                        s_Path_OpenConsObj_FR,
                           s_Path_OpenConsObj_DE,                        s_Path_OpenConsObj_IT,
                         s_Path_OpenConsObj_1_ES,                                         NULL,
                                            NULL,       (const char *)_ZN2vt12HeapArrayU32D1Ev,
          (const char *)_ZN2vt12HeapArrayU32D0Ev,   (const char *)_ZN2vt12HeapArrayU325BeginEv,
     (const char *)_ZNK2vt12HeapArrayU325BeginEv,     (const char *)_ZN2vt12HeapArrayU323EndEv,
       (const char *)_ZNK2vt12HeapArrayU323EndEv,   (const char *)_ZNK2vt12HeapArrayU324SizeEv,
         (const char *)_ZN2vt12HeapArrayU322AtEi,     (const char *)_ZNK2vt12HeapArrayU322AtEi,
    (const char *)_ZNK2vt12HeapArrayU326OffsetEv,                                         NULL,
                                            NULL,                (const char *)Vt0217963c_Dtor,
           (const char *)Vt0217963c_DeletingDtor,                                         NULL,
                                            NULL,                                         NULL,
                                            NULL,                                         NULL,
                                            NULL,                                         NULL,
                                            NULL,                                         NULL,
                                            NULL,       (const char *)_ZN2vt12ClosingFileBD1Ev,
          (const char *)_ZN2vt12ClosingFileBD0Ev,                                         NULL,
                                            NULL,           (const char *)_ZN11ClosingFileD1Ev,
              (const char *)_ZN11ClosingFileD0Ev,                                         NULL,
                                            NULL,                   (const char *)ConsMsg_Dtor,
              (const char *)ConsMsg_DeletingDtor,                                         NULL,
                                            NULL,                   (const char *)ConsObj_Dtor,
              (const char *)ConsObj_DeletingDtor,
};
char s_Txt_ConsBg_Load_0_EN[] = "/console/cons_bg_E.bin";
char s_Txt_ConsBg_Load_0_FR[] = "/console/cons_bg_F.bin";
char s_Txt_ConsBg_Load_0_DE[] = "/console/cons_bg_G.bin";
char s_Txt_ConsBg_Load_0_IT[] = "/console/cons_bg_I.bin";
char s_Txt_ConsBg_Load_0_ES[] = "/console/cons_bg_S.bin";
char s_Path_OpenConsObj_ES[] = "/console/cons_obj_E.bin";
char s_Path_OpenConsObj_FR[] = "/console/cons_obj_F.bin";
char s_Path_OpenConsObj_DE[] = "/console/cons_obj_G.bin";
char s_Path_OpenConsObj_IT[] = "/console/cons_obj_I.bin";
char s_Path_OpenConsObj_1_ES[] = "/console/cons_obj_S.bin";
char s_Path_OpenConsObj_0[] = "/console/cons_obj.bin";
char s_Path_ConsObj_LoadFarmBuilding_0[] = "/console/farm_build.bin";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
