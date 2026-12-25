#ifndef GAME_FILE_H
#define GAME_FILE_H

#include "types.h"
#include "game/FileLoad.h"

/* NITRO-SDK FSFile (0x48 bytes); only the fields the game reads are named. */
struct FSFile {
    u32 link[2];   /* 0x00 */
    void *arc;     /* 0x08 */
    u32 stat;      /* 0x0C: FS_FILE_STATUS_* */
    u32 command;   /* 0x10 */
    int error;     /* 0x14 */
    u32 queue[2];  /* 0x18 */
    u32 own_id;    /* 0x20 */
    u32 top;       /* 0x24: file image start in the archive */
    u32 bottom;    /* 0x28: file image end */
    u32 pos;       /* 0x2C */
    u32 arg[6];    /* 0x30 */
};

typedef char __check_FSFile_size[(sizeof(FSFile) == 0x48) ? 1 : -1];

#define FS_FILE_STATUS_IS_FILE 0x10

/*
 * ROM file wrapper (0x4C bytes): vtable vtbl_ClosingFile + FSFile. Methods (src/sys/file_020bde2c.cpp):
 * Init 0x020BDE78 (FS_InitFile), Open 0x020BDE88 (FS_OpenFile by path), OpenFast 0x020BDEC4
 * (by FSFileID), Close 0x020BDF00, GetLength 0x020BDF40, Read 0x020BDFA4 (size, buffer),
 * Seek 0x020BDFB8. Usually a stack object; the constructor/destructor are inline (vptr store +
 * Init / vptr store + Close).
 */
extern "C" char vtbl_ClosingFile[];

struct FileObj;
extern "C" {
FSFileID FileObj_PathToId(const char *path);                       /* FS_ConvertPathToFileID */
BOOL FileObj_IsClosed(FileObj *file);                              /* not open */
void FileObj_Init(FileObj *file);                              /* Init */
BOOL FileObj_Open(FileObj *file, const char *path);            /* Open */
BOOL FileObj_OpenId(FileObj *file, const FSFileID *id);          /* OpenFast */
BOOL FileObj_Close(FileObj *file);                              /* Close */
u32 FileObj_GetLength(FileObj *file);                               /* GetLength */
BOOL FileObj_ReadWith(FileObj *file, u32 size, void *buf, s32 (*io)(FSFile *, void *, s32));
BOOL FileObj_Read(FileObj *file, u32 size, void *buf);         /* Read */
/* Seek: FileObj_Seek(file, offset, whence), declared by its users (void/BOOL return types
   schedule the callers differently). */
}

struct FileObj {
    void *vtable;    /* 0x00 */
    FSFile fsFile;   /* 0x04 */

    FileObj() {
        vtable = vtbl_ClosingFile;
        FileObj_Init(this);
    }
    ~FileObj() {
        vtable = vtbl_ClosingFile;
        FileObj_Close(this);
    }
    BOOL Open(const char *path) { return FileObj_Open(this, path); }
    BOOL Read(u32 size, void *buf) { return FileObj_Read(this, size, buf); }
};

#endif
