#include "game/PictureIcon.h"
#include "game/FileLoad.h"

extern "C" {

extern const u16 s_CardPictureSources[];         /* per id: bits 0-9 index, bits 10-15 variant */
extern const u16 s_ObjTileCounts[];         /* OBJ tile count by (attr0 >> 13) * 4 + (attr1 >> 14) */
extern const PackEntry s_CharaIconPack;
extern const PackEntry s_SpriteCharaPacks[];
extern const PackEntry s_EnemyPacks[];
extern const PackEntry s_ChildCharaPacks[];
extern const PackEntry s_AnimalPacks[];
extern const PackEntry s_CharaPacks[];
extern u16 s_CharaGfx_ReadEntry_0[];               /* built-in cell data */
extern FSFileID g_SpriteGfxFiles;
extern FSFileID g_PictureIcon_LoadAnimal_0;
extern FSFileID g_PictureIcon_LoadEnemy_0;
void PictureIcon_LoadCharacter(PictureIcon *self, int index, int variant, int tile);
void PictureIcon_LoadAnimal(PictureIcon *self, int index, int tile);
void PictureIcon_LoadEnemy(PictureIcon *self, int index, int tile);
void PictureIcon_LoadItem(PictureIcon *self, int index, int variant, int tile, int arg);
void PictureIcon_LoadCharacterEntry(PictureIcon *self, int index, int tile);
void PictureIcon_LoadTv(PictureIcon *self, int index, int tile, int slot);
void PictureIcon_SetupCells(PictureIcon *self, u16 *data, int cell, int tile, int palette, int palOffset, BOOL extPalette);
void PictureIcon_CopyRemapped(PictureIcon *self, const u16 *src, u16 *dst, u32 size, int palOffset);
void *_Znam(u32 size);
void _ZdaPv(void *p);
u16 *MapTv_ReadFile(int index, void *palette);
void ItemIcon_Load(int index, int variant, int tile, int arg, int);
u16 *Pack_ReadEntry(FSFileID file, const PackEntry *entry);
void Gfx_Copy4bppOffsetPalette(const void *src, void *dst, u16 palOffset, int);
void GXS_BeginLoadOBJExtPltt(void);
void GXS_LoadOBJExtPltt(const void *src, u32 offset, u32 size);
void GXS_EndLoadOBJExtPltt(void);
void DC_FlushRange(const void *p, u32 size);
void MIi_CpuCopy32(const void *src, void *dst, u32 size);
void MIi_CpuCopyFast(const void *src, void *dst, u32 size);

#define HW_DB_OBJ_VRAM 0x06600000

// 0x020015dc
void PictureIcon_Load(PictureIcon *self, int id, int tile, int arg) {
    self->unk804 = tile;
    self->unk808 = 0;
    self->unk80c = 0;
    u16 v = s_CardPictureSources[id];
    if (id < 0x44) {
        PictureIcon_LoadCharacter(self, v & 0x3ff, v >> 10, tile);
        return;
    }
    if (id < 0x59) {
        PictureIcon_LoadAnimal(self, v, tile);
        return;
    }
    if (id < 0x5c) {
        PictureIcon_LoadCharacter(self, v & 0x3ff, v >> 10, tile);
        return;
    }
    if (id < 0x6e) {
        PictureIcon_LoadAnimal(self, v, tile);
        return;
    }
    if (id < 0x221) {
        PictureIcon_LoadItem(self, v & 0x3ff, v >> 10, tile, arg);
        return;
    }
    if (id < 0x227) {
        PictureIcon_LoadCharacterEntry(self, v, tile);
        return;
    }
    if (id < 0x22d) {
        PictureIcon_LoadItem(self, v & 0x3ff, v >> 10, tile, arg);
        return;
    }
    if (id < 0x237) {
        PictureIcon_LoadEnemy(self, v, tile);
        return;
    }
    if (id < 0x250) {
        PictureIcon_LoadItem(self, v & 0x3ff, v >> 10, tile, arg);
        return;
    }
    PictureIcon_LoadTv(self, v, tile, arg);
}

// 0x02001750
void PictureIcon_LoadCharacter(PictureIcon *self, int index, int variant, int tile) {
    if (index == 0) {
        self->unk806 = 2;
        PictureIcon_SetupCells(self, s_CharaGfx_ReadEntry_0, self->unk806, tile, 0xb, -1, FALSE);
        return;
    }
    const PackEntry *entry = &s_CharaPacks[index];
    int palette = -1;
    int palOffset = -1;
    self->unk806 = 2;
    if (index < 0x37) {
        switch (index) {
        case 1:
            entry = &s_ChildCharaPacks[variant];
            palOffset = variant;
            palette = 10;
            break;
        case 0xb:
            entry = &s_ChildCharaPacks[variant + 0xf];
            palOffset = variant;
            palette = 9;
            break;
        case 0xc:
            entry = &s_ChildCharaPacks[variant + 0x11];
            palOffset = variant;
            palette = 8;
            break;
        case 0x34:
            self->unk806 = 3;
            self->unk808 = 4;
            self->unk80c = 1;
            palette = 0xc;
            break;
        case 0x35:
            self->unk806 = 3;
            self->unk808 = 2;
            self->unk80c = -3;
            palette = 0xd;
            break;
        case 0x36:
            self->unk806 = 3;
            self->unk80c = -3;
            palette = 0xe;
            break;
        }
    } else if (index >= 0x53) {
        if (index < 0xa7) {
            entry = &s_SpriteCharaPacks[(index - 0x53) % 12 == 0 ? 1 : 0];
        } else if (index < 0xaf) {
            entry = &s_SpriteCharaPacks[index - 0xa5];
        }
    }
    u16 *data = Pack_ReadEntry(g_SpriteGfxFiles, entry);
    PictureIcon_SetupCells(self, data, self->unk806, tile, palette, palOffset, FALSE);
    _ZdaPv(data);
}

// 0x02001970
void PictureIcon_LoadAnimal(PictureIcon *self, int index, int tile) {
    self->unk806 = 3;
    switch (index) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
        self->unk808 = 3;
        self->unk80c = -2;
        break;
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
        self->unk808 = 1;
        self->unk80c = -2;
        break;
    case 17:
    case 18:
    case 19:
    case 20:
        self->unk80c = -3;
        break;
    case 21:
    case 23:
    case 24:
    case 25:
    case 27:
    case 30:
        self->unk806 = 0;
        self->unk80c = -8;
        break;
    case 22:
        self->unk806 = 0;
        self->unk80c = -12;
        break;
    case 26:
    case 33:
    case 36:
    case 37:
        self->unk808 = 2;
        self->unk80c = -3;
        break;
    case 28:
    case 29:
    case 32:
    case 34:
    case 35:
    case 38:
        self->unk80c = -3;
        break;
    case 31:
        self->unk80c = -6;
        break;
    }
    u16 *data = Pack_ReadEntry(g_PictureIcon_LoadAnimal_0, &s_AnimalPacks[index]);
    PictureIcon_SetupCells(self, data, self->unk806, tile, -1, -1, FALSE);
    _ZdaPv(data);
}

// 0x02001b14
void PictureIcon_LoadEnemy(PictureIcon *self, int index, int tile) {
    self->unk806 = 2;
    int palette = -1;
    switch (index) {
    case 0:
    case 1:
    case 2:
    case 3:
        self->unk806 = 0;
        self->unk80c = -8;
        break;
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        self->unk80c = -4;
        break;
    case 9:
        palette = 0xf;
        break;
    }
    u16 *data = Pack_ReadEntry(g_PictureIcon_LoadEnemy_0, &s_EnemyPacks[index]);
    PictureIcon_SetupCells(self, data, self->unk806, tile, palette, -1, FALSE);
    _ZdaPv(data);
}

// 0x02001bec
void PictureIcon_LoadItem(PictureIcon *self, int index, int variant, int tile, int arg) {
    self->unk806 = 0;
    self->unk808 = 0;
    self->unk80c = -9;
    ItemIcon_Load(index, variant, tile, arg + 0xb0, 0);
    self->cells[0] = 0xe;
    self->cells[1] = 0;
    self->cells[2] = 2;
    self->cells[3] = 1;
    self->cells[4] = 0x20f8;
    self->cells[5] = 0x41f8;
    self->cells[6] = tile + 0xb000;
    self->cells[7] = 2;
    self->cells[8] = 0x8001;
    self->cells[9] = 0xf0;
}

// 0x02001c80
void PictureIcon_LoadCharacterEntry(PictureIcon *self, int index, int tile) {
    self->unk806 = 0;
    self->unk80c = -10;
    u16 *data = Pack_ReadEntry(g_SpriteGfxFiles, &s_CharaIconPack);
    PictureIcon_SetupCells(self, data, self->unk806, tile, 0xc, index, FALSE);
    _ZdaPv(data);
}

/* MapTv icon: palette of file `index` to OBJ ext palette (slot / 5 + 13, slot % 5 * 3). */
// 0x02001cfc
void PictureIcon_LoadTv(PictureIcon *self, int index, int tile, int slot) {
    u16 *data;
    u8 *pal;
    int row;
    int col;
    self->unk806 = 0;
    self->unk808 = -0x10;
    self->unk80c = -0x14;
    row = slot / 5 + 0xd;
    col = slot % 5 * 3;
    pal = (u8 *)_Znam(0x60);
    data = MapTv_ReadFile(index, pal);
    DC_FlushRange(pal, 0x60);
    GXS_BeginLoadOBJExtPltt();
    GXS_LoadOBJExtPltt(pal, row * 0x200 + col * 0x20, 0x60);
    GXS_EndLoadOBJExtPltt();
    PictureIcon_SetupCells(self, data, self->unk806, tile, row, col, TRUE);
    _ZdaPv(pal);
    _ZdaPv(data);
}

// 0x02001de0
void PictureIcon_SetupCells(PictureIcon *self, u16 *data, int cell, int tile, int palette, int palOffset, BOOL extPalette) {
    u8 *bank;
    u16 size = data[1];
    bank = (u8 *)self->cells;
    MIi_CpuCopy32(data, bank, size);
    u8 *base = bank + 4;
    u8 *cellTable = bank + self->cells[0];
    u16 cellOffs = *(u16 *)(cellTable + cell * 2);
    u8 *chars = (u8 *)data + size;
    int idx = *(u16 *)(cellTable + cellOffs + 2) >> 8;
    u16 offs = *(u16 *)(base + idx * 2);
    int count = *(u16 *)(base + offs);
    u16 *oam = (u16 *)(base + offs + 2);
    for (int i = 0; i < count; i++) {
        u16 attr0 = oam[0];
        u32 index = (u32)attr0 >> 13;  /* shape and color mode */
        if (extPalette) {
            oam[0] = attr0 | 0x2000;
        }
        u16 attr1 = oam[1];
        u16 attr2 = oam[2];
        index = (index << 2) + ((u32)attr1 >> 14);  /* + size */
        u32 name = attr2 & 0x3ff;
        if (palette >= 0) {
            oam[2] = tile + ((attr2 & ~0xf3ff) + (palette << 12));
        } else {
            oam[2] = (attr2 & ~0x3ff) + tile;
        }
        u32 tiles = s_ObjTileCounts[index];
        oam += 3;
        u8 *src = chars + name * 0x20;
        u32 dst = tile << 7;
        if (palOffset < 0) {
            MIi_CpuCopyFast(src, (void *)(HW_DB_OBJ_VRAM + dst), tiles << 5);
        } else if (extPalette) {
            Gfx_Copy4bppOffsetPalette(src, (void *)(HW_DB_OBJ_VRAM + dst), palOffset, 8);
        } else {
            PictureIcon_CopyRemapped(self, (u16 *)src, (u16 *)(HW_DB_OBJ_VRAM + dst), tiles << 5, palOffset);
        }
        tile += (tiles + 3) >> 2;
    }
}

/* Copies 4bpp character data, moving every non-zero pixel to 16-color palette `palOffset`.
 * The loop-invariant `palOffset << 4` must not be hoisted (keeps palOffset a register parameter). */
#pragma push
#pragma opt_loop_invariants off
// 0x02001f74
void PictureIcon_CopyRemapped(PictureIcon *self, const u16 *src, u16 *dst, u32 size, int palOffset) {
    u32 i;
    u8 hi;
    u8 lo;
    u16 v;
    for (i = 0; i < size; i += 2) {
        v = *src++;
        hi = v >> 8;
        lo = v;
        if (hi != 0) {
            hi = (hi & 0xf) + (palOffset << 4);
        }
        if (lo != 0) {
            lo = (lo & 0xf) + (palOffset << 4);
        }
        *dst++ = lo | (hi << 8);
    }
}
#pragma pop

}  // extern "C"
