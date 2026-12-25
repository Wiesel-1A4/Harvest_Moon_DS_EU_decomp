// ROM files: FileObj, a thin wrapper of the NitroSDK FS file API.

#include "game/File.h"

inline BOOL FS_IsFile(FSFile *file) {
    return (file->stat & FS_FILE_STATUS_IS_FILE) ? TRUE : FALSE;
}

extern "C" {

void FS_InitFile(FSFile *file);
BOOL FS_ConvertPathToFileID(FSFileID *id, const char *path);
BOOL FS_OpenFileFast(FSFile *file, FSFileID id);
BOOL FS_OpenFile(FSFile *file, const char *path);
BOOL FS_CloseFile(FSFile *file);
s32 FS_ReadFile(FSFile *file, void *dst, s32 len);
BOOL FS_SeekFile(FSFile *file, s32 offset, int origin);

// 0x020bde2c
FSFileID FileObj_PathToId(const char *path) {
    FSFileID id;
    FS_ConvertPathToFileID(&id, path);
    return id;
}

// 0x020bde58
BOOL FileObj_IsClosed(FileObj *file) {
    return !FS_IsFile(&file->fsFile);
}

// 0x020bde78
void FileObj_Init(FileObj *file) {
    FS_InitFile(&file->fsFile);
}

// 0x020bde88
BOOL FileObj_Open(FileObj *file, const char *path) {
    if (!FileObj_IsClosed(file)) {
        FileObj_Close(file);
    }
    return FS_OpenFile(&file->fsFile, path) ? TRUE : FALSE;
}

// 0x020bdec4
BOOL FileObj_OpenId(FileObj *file, const FSFileID *id) {
    if (!FileObj_IsClosed(file)) {
        FileObj_Close(file);
    }
    return FS_OpenFileFast(&file->fsFile, *id) ? TRUE : FALSE;
}

// 0x020bdf00
BOOL FileObj_Close(FileObj *file) {
    if (!FileObj_IsClosed(file)) {
        BOOL ok = FS_CloseFile(&file->fsFile) ? TRUE : FALSE;
        FileObj_Init(file);
        return ok;
    }
    return FALSE;
}

// 0x020bdf40
u32 FileObj_GetLength(FileObj *file) {
    return file->fsFile.bottom - file->fsFile.top;
}

// 0x020bdf50
BOOL FileObj_ReadWith(FileObj *file, u32 size, void *buf, s32 (*io)(FSFile *, void *, s32)) {
    if (!FileObj_IsClosed(file)) {
        s32 n = io(&file->fsFile, buf, size);
        if (n >= 0 && n <= size) {
            return TRUE;
        }
        return FALSE;
    }
    return FALSE;
}

// 0x020bdfa4
BOOL FileObj_Read(FileObj *file, u32 size, void *buf) {
    return FileObj_ReadWith(file, size, buf, FS_ReadFile);
}

// 0x020bdfb8
BOOL FileObj_Seek(FileObj *file, int offset, int whence) {
    return FS_SeekFile(&file->fsFile, offset, whence) ? TRUE : FALSE;
}

}  // extern "C"
