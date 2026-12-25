#ifndef GAME_ARCHIVE_H
#define GAME_ARCHIVE_H

#include "types.h"
#include "game/File.h"
#include "game/StateMachine.h"

/*
 * Packed ROM files: a u32 count, then `count` u32 offsets (the last one is the end of the
 * data), then the entries. Entry i spans offsets [i, i + 1) (the count field shifts the table
 * by one word, so offset i is at byte (i + 1) * 4).
 *
 * Interface (code in src/sys/archive_020c0d50.cpp, 0x020C0D50..0x020C1568; vtable slots after D1/D0):
 *   0x08 IsEmpty, 0x0C Count, 0x10 GetSize(i), 0x14 Read(i, size, buf), 0x18 GetOffset(i),
 *   0x1C IsValid(i) (i < Count() - 1).
 * Implementations:
 *  - RomArchive (vtable vtbl_RomArchive, 0xC bytes): FSFileID; Read seeks to GetOffset(i) and reads
 *    min(size, GetSize(i)) bytes (_ZN2vt7Archive4ReadEijPv); the rest is pure.
 *  - ScriptArchive (vtable vtbl_ScriptArchive, 0x10, ScriptVM.h): RomArchive + count; offsets and sizes
 *    are read from the ROM each time (ctor ScriptArchive_Construct).
 *  - IndexedArchive (vtable vtbl_IndexedArchive, 0x18, ItemMsgArchive.h): RomArchive + the offset table
 *    in a HeapArray<u32> (ctor IndexedArchive_Construct).
 *  - MemArchive (vtable vtbl_MemArchive, 0x10): the whole file in a HeapArray<u8> (load
 *    MemArchive_Load); its D1 0x020BE0C4 is the inline copy emitted with the font code.
 * Everything is written with explicit vptr stores (the vtables are still delinked data).
 */
class IArchive {
public:
    virtual ~IArchive();
    virtual BOOL IsEmpty() const;                       /* 0x08 */
    virtual u32 Count() const;                          /* 0x0C */
    virtual u32 GetSize(int index) const;               /* 0x10 */
    virtual void Read(int index, u32 size, void *buf) const;  /* 0x14 */
    virtual u32 GetOffset(int index) const;             /* 0x18 */
    virtual BOOL IsValid(int index) const;              /* 0x1C */
};

struct RomArchive : IArchive {
    FSFileID file;  /* 0x04 */
};

/* Shape of the RomArchive constructor (0x020C0F30): vptr first, then the FSFileID
   copy-constructed from FS_ConvertPathToFileID's result (a block copy through a pointer). */
struct VtPtr {
    void *vtable;
    VtPtr(void *vt) : vtable(vt) {}
};

struct RomArchiveCtor : VtPtr {
    FSFileID file;
    RomArchiveCtor(const char *path);
};

struct ScriptArchiveObj : RomArchive {
    u32 count;      /* 0x0C */
};

struct IndexedArchive : RomArchive {
    HeapArray<u32> table;  /* 0x0C: count + offsets */
};

struct MemArchive : IArchive {
    HeapArray<u8> data;    /* 0x04 */
};

extern "C" {
extern char vtbl_RomArchive[];  /* RomArchive vtable + 8 */
extern char vtbl_ScriptArchive[];  /* ScriptArchive vtable + 8 */
extern char vtbl_IndexedArchive[];  /* IndexedArchive vtable + 8 */
extern char vtbl_MemArchive[];  /* MemArchive vtable + 8 */
extern char vtbl_HeapArrayU8[];  /* HeapArray<u8> vtable + 8 */
extern char vtbl_HeapArrayU32[];  /* HeapArray<u32> vtable + 8 */

void MemArchive_Load(MemArchive *self, const char *path);           /* load the whole file */
const void *MemArchive_GetData(const MemArchive *self, int index);      /* entry data */
RomArchive *_ZN14RomArchiveCtorC1EPKc(RomArchive *self, const char *path);    /* ctor */
}

#endif
