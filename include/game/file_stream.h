#ifndef GAME_FILE_STREAM_H
#define GAME_FILE_STREAM_H

#include "game/File.h"

/*
 * FileObj subclass with vtable data_021766a8 that opens its path in the (inline) constructor;
 * adds seeking (code in src/sys/file_020bde2c.cpp and 0x020F15F0). Built on the stack, e.g.
 * /map/dropdata.bin (Drop_ScatterObjects).
 */
extern "C" {

extern char data_021766a8[];

void FileObj_Seek(FileObj *file, int offset, int whence);  /* seek */
void Map_SeekRecord(FileObj *file, int index);               /* seek to sub-file `index` */

}  // extern "C"

struct FileStreamObj : FileObj {
    FileStreamObj() {
        vtable = data_021766a8;
    }
    FileStreamObj(const char *path) {
        vtable = data_021766a8;
        Open(path);
    }
};

#endif
