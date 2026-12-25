#include "game/PictureIcon.h"
#include "game/FileLoad.h"
#include "game/data_table.h"

extern "C" {

extern const u16 s_CardPictureSources[];         /* per id: bits 0-9 index, bits 10-15 variant */
extern const u16 s_ObjTileCounts[];         /* OBJ tile count by (attr0 >> 13) * 4 + (attr1 >> 14) */
extern const PackEntry s_CharaIconPack;
extern const PackEntry s_SpriteCharaPacks[];
extern const PackEntry s_EnemyPacks[];
extern const PackEntry s_ChildCharaPacks[];
extern const PackEntry s_AnimalPacks[];
extern const PackEntry s_CharaPacks[];
extern u16 s_BoyGfx_00[];               /* built-in cell data */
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
        PictureIcon_SetupCells(self, s_BoyGfx_00, self->unk806, tile, 0xb, -1, FALSE);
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

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
#pragma explicit_zero_data on
extern const u16 s_CardPictureSources[] = {
        0,     2,     3,     4,     7,    14,     5,     6,     8,     9,    10,    11,  1035,    12,
     1036,    13,    15,    16,    17,    18,    19,    20,    21,    22,    23,    24,    25,    26,
       27,    28,    29,    30,    31,    32,    33,    34,    35,    36,    37,    38,    39,    40,
       41,    42,    43,    44,    46,    47,    48,    49,    50,    51,    45,     1,  1025,  2049,
     3073,  4097,  5121,  6145,  7169,  8193,  9217, 10241, 11265, 12289, 13313, 14337,    17,    18,
       19,    20,     0,     1,     2,     3,     4,     5,     6,     7,     8,     9,    10,    11,
       12,    13,    15,    14,    16,    53,    54,    52,    33,    29,    32,    26,    28,    31,
       23,    22,    24,    25,    30,    27,    21,    37,    38,    34,    35,    36,     4,     3,
        0,     2,     5,     1,  1028,  1027,  1024,  1026,  1029,  1025,  2052,  2051,  2048,  2050,
     2053,  2049,  3076,  3075,  3072,  3074,  3077,  3073,  4100,  4099,  4096,  4098,  4101,  4097,
     5124,  5123,  5120,  5122,  5125,  5121,  6148,  6147,  6144,  6146,  6149,  6145,  7172,  7171,
     7168,  7170,  7173,  7169,    12,     7,     6,    10,     9,    29,    30,   199,   200,   201,
      202,   203,   204,   205,   206,   207,   208,   209,   210,   211,   212,   213,   218,   214,
      216,   217,   215,   219,   220,   221,   222,   223,   224,   226,   225,    11,     8,   227,
      228,   229,   230,   231,   232,   233,   234,   235,   236,   237,   238,   239,   240,   241,
      247,   248,   249,   250,   251,   370,   371,   372,   374,   375,   376,   373,   364,   365,
      366,   367,   368,   369,   358,   359,   360,   361,   362,   363,   271,   272,   252,   253,
      254,   258,   259,   260,   255,   256,   257,   263,   264,   267,   261,   262,   266,   265,
      269,   268,   333,   351,   332,   350,   353,   336,   181,    92,   384,   382,   380,   381,
      379,   385,   377,   183,   319,   320,   321,   161,   172,   175,   114,   174,   115,   125,
      155,   178,   176,   177,   112,    94,    96,   116,   156,   145,   146,   142,   103,   187,
      151,   188,   329,   330,   352,   127,   192,   129,   153,   105,   147,   356,   354,   355,
      357,   124,   138,   139,   140,   143,   141,   128,   137,   150,   131,   130,   126,   171,
      164,   165,   168,   162,   163,   167,   166,   170,   169,   189,   190,   191,   331,   113,
      182,   184,   106,    95,    98,    93,   180,   148,   149,   117,   107,   109,   108,   100,
      102,   101,    99,   340,   342,   346,   347,   348,   349,   341,   334,   335,   343,   344,
      338,   339,   383,   378,   154,   110,   111,    83,    86,    82,    89,    81,    90,    84,
       88,    85,    87,   120,   121,   185,   186,   193,   157,   158,   134,   132,   133,   160,
       97,   159,   144,   135,   119,   270,   152,   328,   123,   104,    91,   122,   242,   244,
      245,   246,   243,    46,    47,    48,    43,    44,    45,    22,    52,    53,    54,    57,
       58,    61,    62,   390,    71,    63,    64,    60,    69,    66,    67,    68,    70,    56,
       55,    65,   386,   387,   388,   389,    72,    77,    75,    73,   393,   395,   394,    25,
       20,   391,    59,    23,    21,    19,    17,    18,    78,    26,    24,    74,    76,    79,
       80,   397,   398,   399,    15,    28,    16,    31,    32,    36,    37,    40,    34,    35,
       39,    38,    42,    41,   303,  1327,  2351,  3375,  4399,  5423,  6447,   293,   294,   295,
      298,   299,   300,   301,  1328,  2352,  3376,  1329,  2353,  3377,   304,   305,  1330,   306,
      296,  1331,  2355,  3379,   307,  1321,   297,  1334,   310,  1332,  2356,  3380,   308,  1333,
     2357,  3381,   309,  1335,  2359,  3383,   311,  1336,  2360,  3384,   312,   302,   392,    13,
       14,   345,   179,   118,    27,    49,    50,    51,   195,   197,   194,   196,   198,     1,
        3,     0,     2,     4,     5,   317,   316,   318,   315,   313,   314,     0,     1,     2,
        3,     4,     5,     6,     7,     8,     9,    33,  1057,  2081,  3105,  4129,  5153,  6177,
     7201,  8225,  9249, 10273, 11297, 12321, 13345, 14369, 15393, 16417, 17441, 18465, 19489, 20513,
    21537, 22561, 23585, 24609,     0,     1,     2,     3,     4,     5,     7,     8,     9,    12,
       13,    14,    15,    16,    17,    18,
};
extern const MenuTemplates s_MenuTemplates_021480fc = { { { 0, 3 }, { 0, 2 }, { 0, 4 } }, { { 4 }, { 6 }, { 5 }, { 3 }, { 2 } } };
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
