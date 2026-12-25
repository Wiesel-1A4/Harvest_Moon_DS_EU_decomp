#ifndef GAME_CHARAGFX_H
#define GAME_CHARAGFX_H

#include "types.h"
#include "game/FileLoad.h"

/*
 * Graphics of the player character, sub-files of /chara/boy.bin (table s_BoyCharaPacks: PackEntry
 * per id; size 0 = built-in data at `offset`). Code: src/boy_021276fc.cpp, src/unk/unk_02127784.cpp.
 */

/* One loaded sub-file (0x18 bytes); streamed ones are read 0x800 bytes per frame (CharaGfx_StreamStep). */
struct CharaGfxSlot {
    CharaGfxSlot *next;  /* 0x00: pending-read list link */
    u8 *dst;             /* 0x04: next write position */
    u32 offset;          /* 0x08: next file offset */
    u16 remaining;       /* 0x0C: bytes still to read (0 = complete) */
    u16 size;            /* 0x0E */
    void *data;          /* 0x10: heap buffer */
    u16 id;              /* 0x14: index into s_BoyCharaPacks */
    u8 unk16[2];
};

/*
 * The loader state (g_CharaGfx, 0x44 bytes; reset by CharaGfx_Init), followed by the slot
 * arrays g_CharaGfxLoaded (loaded synchronously by CharaGfx_Load, 3 entries) and g_CharaGfxStreamed
 * (streamed, CharaGfx_Stream, at most 5 entries).
 */
struct CharaGfx {
    u16 numStreamed;            /* 0x00: used entries of g_CharaGfxStreamed (at most 5) */
    u16 numLoaded;              /* 0x02: used entries of g_CharaGfxLoaded */
    CharaGfxSlot *pending;      /* 0x04: slots still being streamed, first = current */
    void *current;              /* 0x08: last sub-file loaded on demand (CharaGfx_Get) */
    FSFileID file;              /* 0x0C: /chara/boy.bin */
    CharaGfxSlot slot14;        /* 0x14: CharaGfx_StreamSlot14 */
    CharaGfxSlot slot2C;        /* 0x2C: CharaGfx_StreamSlot2C */
};

typedef char __check_CharaGfx_size[(sizeof(CharaGfx) == 0x44) ? 1 : -1];

#endif
