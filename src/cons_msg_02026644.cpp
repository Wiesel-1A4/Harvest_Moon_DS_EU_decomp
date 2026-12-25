// Message file accessor: blocks of /console/cons_msg<lang>.bin (see include/game/cons_msg.h).

#include "game/cons_msg.h"
#include "game/file_stream.h"
#include "game/GameData.h"

extern "C" {

extern GameData *g_GameData;
void *_Znam(u32 size);
void _ZdaPv(void *p);
void Map_ReadAt(FileObj *file, u32 offset, u32 size, void *dst);
void MI_UncompressLZ8(const void *src, void *dst);

/* Constructor. */
// 0x02026644
void ConsMsg_Init(ConsMsgObj *self) {
    self->vtable = data_02174f6c;
    self->data = NULL;
}

/* Frees the loaded block (also the destructor body). */
// 0x0202665c
void ConsMsg_Free(ConsMsgObj *self) {
    _ZdaPv(self->data);
    self->data = NULL;
}

/*
 * Loads block `block` of section `group` of the message file of the current language and
 * LZ10-decompresses it into `data`.
 */
// 0x02026678
void ConsMsg_LoadBlock(ConsMsgObj *self, int group, int block) {
    ConsMsg_Free(self);
    FileStreamObj file;
    int lang = g_GameData->language;
    if (lang == 1) {
        file.Open("/console/cons_msgE.bin");
    } else if (lang == 2) {
        file.Open("/console/cons_msgF.bin");
    } else if (lang == 3) {
        file.Open("/console/cons_msgG.bin");
    } else if (lang == 4) {
        file.Open("/console/cons_msgI.bin");
    } else if (lang == 5) {
        file.Open("/console/cons_msgS.bin");
    } else {
        file.Open("/console/cons_msg.bin");
    }
    Map_SeekRecord(&file, group);
    FileObj_Seek(&file, block * 4, 1);
    u32 range[2];
    file.Read(sizeof(range), range);
    u32 size = range[1] - range[0];
    void *packed = _Znam(size);
    Map_ReadAt(&file, range[0], size, packed);
    self->data = _Znam(((*(u32 *)packed >> 8) + 3) & ~3);
    MI_UncompressLZ8(packed, self->data);
    _ZdaPv(packed);
}

}  // extern "C"
