// Face graphics loader (/console/face.bin).

#include "game/file_stream.h"
#include "game/UiScreen.h"

/* A char array, not a literal: the literal is loaded early into a callee-saved register. */
static char s_FacePath[] = "/console/face.bin";

extern "C" {

void *_Znam(u32 size);
u8 *Pal_GetObj(BOOL mainScreen);
void Pal_MarkObjDirty(BOOL mainScreen);
u8 *Pal_GetObjBase(BOOL mainScreen);
u32 Map_ReadLZ(FileObj *file, u32 offset, u32 size, void *dst);
void Map_ReadAt(FileObj *file, u32 offset, u32 size, void *dst);
void Cells_ApplyTileOffset(void *cells, int tileSlot, int palSlot);
void MIi_CpuCopy32(const void *src, void *dst, u32 size);

/*
 * Loads face `face` of entry `index` of /console/face.bin: the entry's 0x40-byte palette into
 * OBJ palette slot `palSlot`, the face's LZ-compressed tiles into OBJ VRAM at tile `tileSlot` and
 * its cell data (kept in `data`).
 */
// 0x020264f8
void ConsObj_LoadFace(ConsObj *self, int index, int face, int tileSlot, int palSlot, BOOL mainScreen) {
    ConsObj_Free(self);
    FileStreamObj file(s_FacePath);
    Map_SeekRecord(&file, index);
    u8 *pal = Pal_GetObj(mainScreen) + palSlot * 32;
    u8 *palCopy = Pal_GetObjBase(mainScreen) + palSlot * 32;
    file.Read(0x40, pal);
    MIi_CpuCopy32(pal, palCopy, 0x40);
    Pal_MarkObjDirty(mainScreen);
    FileObj_Seek(&file, face * 12, 1);
    u32 hdr[3];
    file.Read(sizeof(hdr), hdr);
    u32 tileSize = Map_ReadLZ(&file, hdr[0], hdr[1] - hdr[0],
                                 (u8 *)(mainScreen ? 0x6400000 : 0x6600000) + tileSlot * 128);
    u32 size = hdr[2] - hdr[1];
    self->data = _Znam(size);
    Map_ReadAt(&file, hdr[1], size, self->data);
    Cells_ApplyTileOffset(self->data, tileSlot, palSlot);
    self->tileSlot = tileSlot;
    self->tileBlocks = tileSize >> 7;
}

}  // extern "C"
