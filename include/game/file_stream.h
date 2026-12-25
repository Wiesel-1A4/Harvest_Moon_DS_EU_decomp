#ifndef GAME_FILE_STREAM_H
#define GAME_FILE_STREAM_H

#include "game/File.h"

/*
 * FileObj subclass with vtable vtbl_ClosingFileB that opens its path in the (inline) constructor;
 * adds seeking (code in src/sys/file_020bde2c.cpp and 0x020F15F0). Built on the stack, e.g.
 * /map/dropdata.bin (Drop_ScatterObjects).
 */
extern "C" {

extern char vtbl_ClosingFileB[];

void FileObj_Seek(FileObj *file, int offset, int whence);  /* seek */
void Map_SeekRecord(FileObj *file, int index);               /* seek to sub-file `index` */

}  // extern "C"

struct FileStreamObj : FileObj {
    FileStreamObj() {
        vtable = vtbl_ClosingFileB;
    }
    FileStreamObj(const char *path) {
        vtable = vtbl_ClosingFileB;
        Open(path);
    }
};

#endif
