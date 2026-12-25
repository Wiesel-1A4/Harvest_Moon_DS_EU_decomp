#ifndef GAME_SPRITEGFX_H
#define GAME_SPRITEGFX_H

#include "types.h"
#include "game/map.h"
#include "game/FileLoad.h"

/*
 * OBJ graphics (src/effect_02124fdc.cpp): sprite graphics files, a cache of loaded sprite
 * blocks, and the OAM builder.
 */

/* Animation frames (MapSpriteAnim::frames): u16 pairs, or u8 pairs when byteFrames is set. */
struct SpriteAnimFrame {
    u16 duration;
    u16 cell;
};
struct SpriteAnimFrame8 {
    u8 duration;
    u8 cell;
};

/* OAM attributes 0-2 (s_ShadowOams: the 3 shadow sprites). */
struct SpriteOamAttr {
    u16 attr0;
    u16 attr1;
    u16 attr2;
};

/* Item icon offset (s_ItemIconPos, per item id; MapSprite_SetItemIconOam). */
struct SpriteIconPos {
    s8 x;
    u8 y;
};

/* Byte range in a ROM file (s_ExtraCharPalette: palette in /chara/extrachar.bin). */
struct SpriteFileRange {
    u32 offset;
    u32 size;
};

/* ROM files opened by SpriteGfx_OpenFiles (g_SpriteGfxFiles). */
struct SpriteGfxFiles {
    FSFileID character;  /* 0x00: /chara/character.bin */
    FSFileID item;       /* 0x08: /item/item.bin (icons, ItemIcon_Read) */
    FSFileID itemBreak;  /* 0x10: /item/break.bin */
    FSFileID animal;     /* 0x18: /chara/animal.bin */
    FSFileID enemy;      /* 0x20: /chara/enemy.bin */
    FSFileID extraChar;  /* 0x28: /chara/extrachar.bin */
};

/* Loaded sprite block (12 bytes), key = kind << 12 | id (kind 1..5 = file, see above). */
struct SpriteGfxEntry {
    u16 key;      /* 0x0: 0 = free */
    u8 refsA;     /* 0x2: references taken with flag != 0 */
    u8 refsB;     /* 0x3: references taken with flag == 0 */
    u8 sizeKB;    /* 0x4: size in KB, rounded up */
    u8 unk5[3];   /* 0x5 */
    void *data;   /* 0x8: heap block (PackEntry sub-file) */
};

/* Sprite block cache (g_SpriteGfxCache, 0x3C4 bytes). */
struct SpriteGfxCache {
    u32 unk0;                     /* 0x000 */
    SpriteGfxEntry entries[80];   /* 0x004 */
};

/* One queued sprite (12 bytes). */
struct SpriteNode {
    SpriteNode *next;    /* 0x0 */
    MapSprite *sprite;   /* 0x4 */
    u16 prio;            /* 0x8: list sorted by descending prio */
    u8 mode;             /* 0xA: 0 = cell animation, 1 = single OAM entry */
    u8 unkB;             /* 0xB */
};

/* Sorted list (0x14 bytes); the first 12 bytes are the sentinel node. */
struct SpriteList {
    SpriteNode head;     /* 0x00 */
    SpriteNode *mid;     /* 0x0C: search start for prio <= mid->prio */
    u16 nBefore;         /* 0x10: nodes in front of mid */
    u16 nAfter;          /* 0x12 */
};

/* OAM builder (g_SpriteMgr, 0x690 bytes): SpriteMgr_Add queues sprites, SpriteMgr_Flush writes OAM. */
struct SpriteMgr {
    u16 count;                 /* 0x000: used nodes */
    u8 unk2[2];                /* 0x002 */
    SpriteNode nodes[127];     /* 0x004 */
    SpriteList lists[4];       /* 0x5F8 */
    int originX;               /* 0x648: 24.8, SpriteMgr_SetMargins(margins) */
    int originY;               /* 0x64C */
    int width;                 /* 0x650 */
    int height;                /* 0x654 */
    int scrollX;               /* 0x658: pixels */
    int scrollY;               /* 0x65C */
    int clipL;                 /* 0x660: 24.8 */
    int clipT;                 /* 0x664 */
    int clipR;                 /* 0x668 */
    int clipB;                 /* 0x66C */
    u8 unk670[0x10];           /* 0x670 */
    u16 *oam;                  /* 0x680: next OAM entry */
    u32 oamLeft;               /* 0x684: free OAM entries */
    u8 *objVram;               /* 0x688: OBJ character base */
    u8 mainScreen;             /* 0x68C */
    u8 unk68D[3];              /* 0x68D */
};

#define SPRITEGFX_ASSERT_OFFSET(type, field, off) \
    typedef char __check_##type##_##field[((unsigned long)&((type *)0)->field == (off)) ? 1 : -1]

typedef char __check_SpriteGfxFiles_size[(sizeof(SpriteGfxFiles) == 0x30) ? 1 : -1];
typedef char __check_SpriteGfxEntry_size[(sizeof(SpriteGfxEntry) == 0xC) ? 1 : -1];
typedef char __check_SpriteGfxCache_size[(sizeof(SpriteGfxCache) == 0x3C4) ? 1 : -1];
typedef char __check_SpriteNode_size[(sizeof(SpriteNode) == 0xC) ? 1 : -1];
typedef char __check_SpriteList_size[(sizeof(SpriteList) == 0x14) ? 1 : -1];
SPRITEGFX_ASSERT_OFFSET(SpriteMgr, lists, 0x5F8);
SPRITEGFX_ASSERT_OFFSET(SpriteMgr, originX, 0x648);
SPRITEGFX_ASSERT_OFFSET(SpriteMgr, oam, 0x680);
typedef char __check_SpriteMgr_size[(sizeof(SpriteMgr) == 0x690) ? 1 : -1];

#endif
