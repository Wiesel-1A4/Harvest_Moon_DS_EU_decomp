// Resource archives: MemArchive, RomArchive, ScriptArchive, IndexedArchive (vtables 0x0218AC8C..).

#include "game/File.h"
#include "game/Archive.h"

extern "C" {

extern char vtbl_HeapArrayU32[];
extern char vtbl_HeapArrayU8[];
extern char vtbl_ScriptArchive[];
extern char vtbl_IndexedArchive[];
extern char vtbl_RomArchive[];
void DC_FlushRange(const void *start, u32 size);
void *memmove(void *dst, const void *src, u32 n);
BOOL FileObj_Seek(FileObj *file, int offset, int whence);

}  // extern "C"

/* HeapArray<T>: free the old buffer (unless Offset()) and allocate `n` elements. */
template <class T> inline void HeapArray_Alloc(HeapArray<T> *a, u32 n) {
    if (!a->Offset()) {
        operator delete[](a->data);
        a->count = 0;
    }
    a->count = n;
    a->data = (T *)operator new[](n * sizeof(T));
}

extern "C" {

// 0x020c0d50
void MemArchive_Load(MemArchive *self, const char *path) {
    FileObj file;
    file.Open(path);
    u32 size = FileObj_GetLength(&file);
    HeapArray<u8> *data = &self->data;
    HeapArray_Alloc(data, size);
    file.Read(data->Size(), &data->At(0));
    u32 bytes = data->Size();
    DC_FlushRange(&data->At(0), bytes);
}

// 0x020c0e44
u32 MemArchive_GetSize(const MemArchive *self, int index) {
    u32 start = self->GetOffset(index);
    return self->GetOffset(index + 1) - start;
}

// 0x020c0e7c
u32 MemArchive_GetOffset(const MemArchive *self, int index) {
    return *(const u32 *)&self->data.At((index + 1) * 4);
}

// 0x020c0e9c
void MemArchive_Read(const MemArchive *self, int index, u32 size, void *buf) {
    const u8 *src = ((HeapArray<u8> *)&self->data)->Begin() + self->GetOffset(index);
    const u8 *end = src + self->GetSize(index);
    memmove(buf, src, end - src);
}

// 0x020c0f04
const void *MemArchive_GetData(const MemArchive *self, int index) {
    return &self->data.At(self->GetOffset(index));
}

}  // extern "C"

// 0x020c0f30
RomArchiveCtor::RomArchiveCtor(const char *path) : VtPtr(vtbl_RomArchive), file(FileObj_PathToId(path)) {
}

extern "C" {

// 0x020c0f70
void _ZN2vt7Archive4ReadEijPv(const RomArchive *self, int index, u32 size, void *buf) {
    FileObj file;
    FileObj_OpenId(&file, &self->file);
    FileObj_Seek(&file, self->GetOffset(index), 0);
    u32 n = self->GetSize(index);
    if (size <= n) {
        n = size;
    }
    file.Read(n, buf);
    DC_FlushRange(buf, n);
}

// 0x020c1020
u32 _ZN2vt11ItemArchive6vfunc4Ev(const IndexedArchive *self, int index) {
    return self->table.At(index + 1) - self->table.At(index);
}

// 0x020c1068
u32 _ZN2vt11ItemArchive6vfunc6Ev(const IndexedArchive *self, int index) {
    return self->table.At(index);
}

// 0x020c1080
BOOL _ZN2vt11ItemArchive6vfunc7Ev(const IndexedArchive *self, int index) {
    if (!self->IsEmpty() && (u32)index < self->table.Size() - 1) {
        return TRUE;
    }
    return FALSE;
}

// 0x020c10c8
IndexedArchive *IndexedArchive_Construct(IndexedArchive *self, const char *path) {
    _ZN14RomArchiveCtorC1EPKc(self, path);
    *(void **)self = vtbl_IndexedArchive;
    HeapArray<u32> *table = &self->table;
    *(void **)table = vtbl_HeapArrayU32;
    table->count = 0;
    table->data = NULL;
    FileObj file;
    FileObj_OpenId(&file, &self->file);
    u32 count = 0;
    file.Read(4, &count);
    HeapArray_Alloc(table, count);
    FileObj_Seek(&file, 4, 0);
    file.Read(table->Size() * 4, &table->At(0));
    u32 bytes = table->Size() * 4;
    DC_FlushRange(&table->At(0), bytes);
    return self;
}

// 0x020c1204
ScriptArchiveObj *ScriptArchive_Construct(ScriptArchiveObj *self, const char *path) {
    _ZN14RomArchiveCtorC1EPKc(self, path);
    *(void **)self = vtbl_ScriptArchive;
    self->count = 0;
    FileObj file;
    FileObj_OpenId(&file, &self->file);
    file.Read(4, &self->count);
    DC_FlushRange(&self->count, 4);
    return self;
}

// 0x020c1280
u32 ScriptArchive_GetSize(const ScriptArchiveObj *self, int index) {
    u32 range[2];
    FileObj file;
    FileObj_OpenId(&file, &self->file);
    FileObj_Seek(&file, (index + 1) * 4, 0);
    file.Read(8, range);
    DC_FlushRange(range, 8);
    return range[1] - range[0];
}

// 0x020c1308
u32 ScriptArchive_GetOffset(const ScriptArchiveObj *self, int index) {
    u32 offset;
    FileObj file;
    FileObj_OpenId(&file, &self->file);
    FileObj_Seek(&file, (index + 1) * 4, 0);
    file.Read(4, &offset);
    DC_FlushRange(&offset, 4);
    return offset;
}

// 0x020c1388
BOOL ScriptArchive_IsValid(const ScriptArchiveObj *self, int index) {
    return (u32)index < self->count - 1;
}

// 0x020c13a0
ScriptArchiveObj *ScriptArchive_DeletingDtor(ScriptArchiveObj *self) {
    operator delete(self);
    return self;
}

// 0x020c13b4
ScriptArchiveObj *ScriptArchive_Dtor(ScriptArchiveObj *self) {
    return self;
}

// 0x020c13b8
IndexedArchive *IndexedArchive_DeletingDtor(IndexedArchive *self) {
    HeapArray<u32> *table = &self->table;
    *(void **)table = vtbl_HeapArrayU32;
    if (!table->Offset()) {
        operator delete[](table->data);
        table->count = 0;
    }
    operator delete(self);
    return self;
}

// 0x020c1404
IndexedArchive *IndexedArchive_Dtor(IndexedArchive *self) {
    HeapArray<u32> *table = &self->table;
    *(void **)table = vtbl_HeapArrayU32;
    if (!table->Offset()) {
        operator delete[](table->data);
        table->count = 0;
    }
    return self;
}

// 0x020c1448
RomArchive *RomArchive_DeletingDtor(RomArchive *self) {
    operator delete(self);
    return self;
}

// 0x020c145c
RomArchive *RomArchive_Dtor(RomArchive *self) {
    return self;
}

// 0x020c1460
BOOL MemArchive_IsEmpty(const MemArchive *self) {
    BOOL empty = TRUE;
    if (!self->data.Offset() && self->data.Size() != 0) {
        empty = FALSE;
    }
    return empty;
}

// 0x020c14a4
u32 MemArchive_Count(const MemArchive *self) {
    if (self->IsEmpty()) {
        return 0;
    }
    return *(const u32 *)&self->data.At(0);
}

// 0x020c14e0
BOOL MemArchive_IsValid(const MemArchive *self, int index) {
    return (u32)index < self->Count() - 1;
}

// 0x020c1508
MemArchive *MemArchive_DeletingDtor(MemArchive *self) {
    HeapArray<u8> *data = &self->data;
    *(void **)data = vtbl_HeapArrayU8;
    if (!data->Offset()) {
        operator delete[](data->data);
        data->count = 0;
    }
    operator delete(self);
    return self;
}

// 0x020c1554
BOOL ScriptArchive_IsEmpty(const ScriptArchiveObj *self) {
    return self->count == 0;
}

// 0x020c1568
u32 ScriptArchive_Count(const ScriptArchiveObj *self) {
    return self->count;
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void ScriptArchive_Dtor(void);
void ScriptArchive_DeletingDtor(void);
void ScriptArchive_IsEmpty(void);
void ScriptArchive_Count(void);
void ScriptArchive_GetSize(void);
void _ZN2vt7Archive4ReadEijPv(void);
void ScriptArchive_GetOffset(void);
void ScriptArchive_IsValid(void);
void IndexedArchive_Dtor(void);
void IndexedArchive_DeletingDtor(void);
void _ZN2vt14ItemMsgArchive6vfunc2Ev(void);
void _ZN2vt14ItemMsgArchive6vfunc3Ev(void);
void _ZN2vt11ItemArchive6vfunc4Ev(void);
void _ZN2vt11ItemArchive6vfunc6Ev(void);
void _ZN2vt11ItemArchive6vfunc7Ev(void);
void _ZN2vt12HeapArrayU32D1Ev(void);
void _ZN2vt12HeapArrayU32D0Ev(void);
void _ZN2vt12HeapArrayU325BeginEv(void);
void _ZNK2vt12HeapArrayU325BeginEv(void);
void _ZN2vt12HeapArrayU323EndEv(void);
void _ZNK2vt12HeapArrayU323EndEv(void);
void _ZNK2vt12HeapArrayU324SizeEv(void);
void _ZN2vt12HeapArrayU322AtEi(void);
void _ZNK2vt12HeapArrayU322AtEi(void);
void _ZNK2vt12HeapArrayU326OffsetEv(void);
void Vt0217963c_Dtor(void);
void Vt0217963c_DeletingDtor(void);
void RomArchive_Dtor(void);
void RomArchive_DeletingDtor(void);
void MemArchive_Dtor(void);
void MemArchive_DeletingDtor(void);
void MemArchive_IsEmpty(void);
void MemArchive_Count(void);
void MemArchive_GetSize(void);
void MemArchive_Read(void);
void MemArchive_GetOffset(void);
void MemArchive_IsValid(void);
void HeapArrayU8_Dtor(void);
void HeapArrayU8_DeletingDtor(void);
void HeapArrayU8_Begin(void);
void HeapArrayU8_BeginConst(void);
void HeapArrayU8_End(void);
void HeapArrayU8_EndConst(void);
void HeapArrayU8_Size(void);
void HeapArrayU8_At(void);
void HeapArrayU8_AtConst(void);
void HeapArrayU8_Offset(void);
void Vt02174868_Dtor(void);
void Vt02174868_DeletingDtor(void);
void Vt0218ab78_Dtor(void);
void Vt0218ab78_DeletingDtor(void);
void _ZN11ClosingFileD1Ev(void);
void _ZN11ClosingFileD0Ev(void);
#pragma explicit_zero_data on
u32 data_0218ac8c[] = {
    0x00000000, 0x00000000,
};
void *vtbl_ScriptArchive[] = {
    (void *)ScriptArchive_Dtor, (void *)ScriptArchive_DeletingDtor, (void *)ScriptArchive_IsEmpty,
    (void *)ScriptArchive_Count, (void *)ScriptArchive_GetSize, (void *)_ZN2vt7Archive4ReadEijPv,
    (void *)ScriptArchive_GetOffset, (void *)ScriptArchive_IsValid, NULL,
    NULL,
};
void *vtbl_IndexedArchive[] = {
    (void *)IndexedArchive_Dtor, (void *)IndexedArchive_DeletingDtor, (void *)_ZN2vt14ItemMsgArchive6vfunc2Ev,
    (void *)_ZN2vt14ItemMsgArchive6vfunc3Ev, (void *)_ZN2vt11ItemArchive6vfunc4Ev, (void *)_ZN2vt7Archive4ReadEijPv,
    (void *)_ZN2vt11ItemArchive6vfunc6Ev, (void *)_ZN2vt11ItemArchive6vfunc7Ev, NULL,
    NULL, (void *)_ZN2vt12HeapArrayU32D1Ev, (void *)_ZN2vt12HeapArrayU32D0Ev,
    (void *)_ZN2vt12HeapArrayU325BeginEv, (void *)_ZNK2vt12HeapArrayU325BeginEv, (void *)_ZN2vt12HeapArrayU323EndEv,
    (void *)_ZNK2vt12HeapArrayU323EndEv, (void *)_ZNK2vt12HeapArrayU324SizeEv, (void *)_ZN2vt12HeapArrayU322AtEi,
    (void *)_ZNK2vt12HeapArrayU322AtEi, (void *)_ZNK2vt12HeapArrayU326OffsetEv, NULL,
    NULL, (void *)Vt0217963c_Dtor, (void *)Vt0217963c_DeletingDtor,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL,
};
void *vtbl_RomArchive[] = {
    (void *)RomArchive_Dtor, (void *)RomArchive_DeletingDtor, NULL,
    NULL, NULL, (void *)_ZN2vt7Archive4ReadEijPv,
    NULL, NULL, NULL,
    NULL,
};
void *vtbl_MemArchive[] = {
    (void *)MemArchive_Dtor, (void *)MemArchive_DeletingDtor, (void *)MemArchive_IsEmpty,
    (void *)MemArchive_Count, (void *)MemArchive_GetSize, (void *)MemArchive_Read,
    (void *)MemArchive_GetOffset, (void *)MemArchive_IsValid, NULL,
    NULL, (void *)HeapArrayU8_Dtor, (void *)HeapArrayU8_DeletingDtor,
    (void *)HeapArrayU8_Begin, (void *)HeapArrayU8_BeginConst, (void *)HeapArrayU8_End,
    (void *)HeapArrayU8_EndConst, (void *)HeapArrayU8_Size, (void *)HeapArrayU8_At,
    (void *)HeapArrayU8_AtConst, (void *)HeapArrayU8_Offset, NULL,
    NULL, (void *)Vt02174868_Dtor, (void *)Vt02174868_DeletingDtor,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, (void *)Vt0218ab78_Dtor, (void *)Vt0218ab78_DeletingDtor,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL, (void *)_ZN11ClosingFileD1Ev,
    (void *)_ZN11ClosingFileD0Ev,
};
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
