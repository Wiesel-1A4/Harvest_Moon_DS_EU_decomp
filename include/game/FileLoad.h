#ifndef GAME_FILELOAD_H
#define GAME_FILELOAD_H

#include "types.h"

/* NITRO-SDK file id (archive + file index), passed by value to FS_OpenFileFast. */
struct FSFileID {
    void *arc;
    u32 file_id;
};

/* Sub-file of a packed file: byte offset and size (tables read by Pack_ReadEntry). */
struct PackEntry {
    u32 offset;  /* 0x0 */
    u16 size;    /* 0x4 */
    u8 palette;     /* 0x6: palette (s_BoyCharaPacks, SpritePal_LoadCharaPreset) */
    u8 objPalette;     /* 0x7: OBJ palette (s_SpriteCharaPacks, SpriteAnim_InitCharacter) */
};

typedef char __check_PackEntry_size[(sizeof(PackEntry) == 8) ? 1 : -1];

#endif
