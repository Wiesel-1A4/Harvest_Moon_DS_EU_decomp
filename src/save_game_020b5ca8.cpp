#include "game/GameData.h"

/*
 * Save data on the 2-Mbit flash (docs/systems/game-data.md): 16-byte header at 0, slot 0 at 0x200,
 * slot 1 at 0x8E00 (0x8C00 bytes each), serialized by GameData::Serialize through the stream
 * objects below.
 */

#define OS_LOCK_ID_ERROR (-3)

extern "C" {

extern char vtbl_HeapArrayU8[];  /* vtable of the save buffer (an IArray<u8> with heap storage) */
extern char vtbl_SaveReader[];
extern char vtbl_SaveWriter[];
extern char vtbl_SaveStream[];
extern GameData *g_GameData;

u16 SVC_GetCRC16(u32 start, const void *data, u32 size);
void Base_EmptyDtor(void *array);  /* IArray<u8> base destructor */
void _ZN8GameData9SerializeEP10SaveStream(void);
int Field_GetMapIndex(void);
void *_Znam(u32 size);
void _ZdlPv(void *p);
void _ZdaPv(void *p);      /* free */
s32 OS_GetLockID(void);
void OS_ReleaseLockID(u16 id);
void DC_FlushRange(const void *start, u32 size);
void MI_DmaFill32(u32 dmaNo, void *dest, u32 data, u32 size);
void MI_DmaFill16(u32 dmaNo, void *dest, u16 data, u32 size);
void MI_CpuCopy8(const void *src, void *dst, u32 size);
BOOL CARD_IsAvailable(void);
void CARD_LockBackup(u16 id);
void CARD_UnlockBackup(u16 id);
BOOL CARDi_RequestStreamCommand(u32 src, u32 dst, u32 len, void *callback, void *arg, BOOL is_async,
                                int req_type, int req_retry, int req_mode);
u32 CARD_GetCurrentBackupType(void);
BOOL CARD_IdentifyBackup(u32 type);

}  // extern "C"

static inline BOOL CARD_ReadFlash(u32 src, void *dst, u32 len) {
    return CARDi_RequestStreamCommand(src, (u32)dst, len, NULL, NULL, FALSE, 6, 1, 0);
}

/* NitroSDK CARD_WriteAndVerifyFlash (request 7, 10 retries, send+verify mode). */
static inline BOOL CARD_WriteAndVerifyFlash(u32 dst, const void *src, u32 len) {
    return CARDi_RequestStreamCommand((u32)src, dst, len, NULL, NULL, FALSE, 7, 10, 1);
}

/* Locks the card backup for the lifetime of the object. */
struct BackupLock {
    s32 id;

    BackupLock() {
        id = OS_LOCK_ID_ERROR;
        if (CARD_IsAvailable()) {
            CARD_IdentifyBackup(0x1202);
            id = OS_GetLockID();
            if (id != OS_LOCK_ID_ERROR) {
                CARD_LockBackup((u16)id);
            }
        }
    }
    ~BackupLock() {
        if (id != OS_LOCK_ID_ERROR) {
            CARD_UnlockBackup((u16)id);
            OS_ReleaseLockID((u16)id);
        }
    }
};

/* Flash header (offset 0, 16 bytes). */
struct SaveHeader {
    u16 used[2];     /* 0x0 */
    u16 slotCrc[2];  /* 0x4: CRC16 of slot 0 / 1 */
    u16 magic;       /* 0x8: 0x424B "KB" */
    u16 headerCrc;   /* 0xA: CRC16 of bytes 0..7 */
    u16 unkC[2];     /* 0xC */

    SaveHeader() {
        magic = 0x424B;
        used[0] = 0;
        used[1] = 0;
        slotCrc[0] = 0;
        slotCrc[1] = 0;
        headerCrc = 0;
        unkC[0] = 0;
        unkC[1] = 0;
    }
};

struct SaveSlotInfo {
    u32 unk0;        /* 0x00 */
    u8 unk4;
    u8 unk5;         /* 0x05 */
    u8 unk6[0xF];
    u8 unk15;        /* 0x15 */
};

/* Heap byte buffer (IArray<u8> implementation, vtable vtbl_HeapArrayU8). */
struct SaveBufferObj {
    void *vtable;    /* 0x0 */
    u32 size;        /* 0x4 */
    void *data;      /* 0x8 */

    IArray<u8> *Array() { return (IArray<u8> *)this; }
};

/* SaveStream implementations: {vptr, position, buffer}. */
struct SaveStreamObj {
    void *vtable;        /* 0x0: vtbl_SaveWriter (writer), vtbl_SaveReader (reader), vtbl_SaveStream (base) */
    u32 pos;             /* 0x4 */
    SaveBufferObj buf;   /* 0x8 */
};

/*
 * A save stream on the stack: base part (vtable vtbl_SaveStream, pos 0, 0x8C00-byte zeroed heap buffer),
 * then the implementation's vtable; the destructor is the body of SaveReader_Dtor. The empty
 * destructor of the vptr base keeps `this` in a register in the inline constructors.
 */
struct SaveVtBase {
    void *vtable;    /* 0x0 */
    SaveVtBase(void *v) : vtable(v) {}
    ~SaveVtBase() {}
};

struct SaveHeapBuf : SaveVtBase {
    u32 size;        /* 0x4 */
    void *data;      /* 0x8 */

    SaveHeapBuf(u32 n) : SaveVtBase(vtbl_HeapArrayU8) {
        size = n;
        data = NULL;
        data = _Znam(n);
    }
    IArray<u8> *Array() { return (IArray<u8> *)this; }
    const IArray<u8> *Array() const { return (const IArray<u8> *)this; }
};

struct SaveStreamBase : SaveVtBase {
    u32 pos;             /* 0x4 */
    SaveHeapBuf buf;     /* 0x8 */

    SaveStreamBase() : SaveVtBase(vtbl_SaveStream), pos(0), buf(0x8C00) {
        MI_DmaFill16(3, &buf.Array()->At(0), 0, 0x8C00);
    }
};

struct SaveStreamLocal : SaveStreamBase {
    SaveStreamLocal(void *vt) {
        vtable = vt;
    }
    ~SaveStreamLocal() {
        buf.vtable = vtbl_HeapArrayU8;
        if (buf.Array()->Offset() == 0) {
            _ZdaPv(buf.data);
            buf.size = 0;
        }
        Base_EmptyDtor(&buf);
    }
    SaveStream *Stream() { return (SaveStream *)this; }
    const u8 *CData() const { return &buf.Array()->At(0); }
};

extern "C" {

// 0x020b5ca8
BOOL Field_IsFieldMap() {
    return Field_GetMapIndex() != 0xB;
}

// 0x020b5cc0
BOOL Save_IsSlotEmpty(const SaveSlotInfo *info) {
    return info->unk0 == 0 && info->unk5 == 0 && info->unk15 == 0;
}

// 0x020b5ce4
BOOL Save_WriteSlot(int slot) {
    BackupLock lock;
    BOOL error = TRUE;
    if (lock.id != OS_LOCK_ID_ERROR && ((u8)CARD_GetCurrentBackupType() == 2 ? TRUE : FALSE) == TRUE) {
        error = FALSE;
    }
    if (!error) {
        SaveHeader header;
        if (CARD_ReadFlash(0, &header, sizeof(header)) == TRUE) {
            BOOL valid = FALSE;
            if (header.magic == 0x424B) {
                u16 crc = SVC_GetCRC16(0x24102410, &header, 8);
                if (header.headerCrc == crc) {
                    valid = TRUE;
                }
            }
            if (!valid) {
                header.used[0] = 0;
                header.used[1] = 0;
                header.slotCrc[0] = 0;
                header.slotCrc[1] = 0;
                header.magic = 0x424B;
                header.headerCrc = SVC_GetCRC16(0x24102410, &header, 8);
                header.unkC[0] = 0;
                header.unkC[1] = 0;
            }
            if (slot == 0) {
                header.used[0] = 0;
                header.slotCrc[0] = 0;
                header.headerCrc = SVC_GetCRC16(0x24102410, &header, 8);
                if (CARD_WriteAndVerifyFlash(0, &header, sizeof(header)) != TRUE) {
                    return FALSE;
                }
            }
            if (slot == 1) {
                header.used[1] = 0;
                header.slotCrc[1] = 0;
                header.headerCrc = SVC_GetCRC16(0x24102410, &header, 8);
                if (CARD_WriteAndVerifyFlash(0, &header, sizeof(header)) != TRUE) {
                    return FALSE;
                }
            }
            SaveStreamLocal stream(vtbl_SaveWriter);
            g_GameData->Serialize(stream.Stream());
            if (slot == 0) {
                header.used[0] = 1;
                header.unkC[0] = 1;
                header.slotCrc[0] = SVC_GetCRC16(0x24102410, stream.CData(), 0x8C00);
                header.headerCrc = SVC_GetCRC16(0x24102410, &header, 8);
                for (int i = 0; i < 3; i++) {
                    if (CARD_WriteAndVerifyFlash(0x200, &stream.buf.Array()->At(0), 0x8C00) == TRUE) {
                        BOOL ok = TRUE;
                        if (CARD_WriteAndVerifyFlash(0, &header, sizeof(header)) != TRUE) {
                            ok = FALSE;
                        }
                        return ok;
                    }
                }
            }
            if (slot == 1) {
                header.used[1] = 1;
                header.unkC[1] = 1;
                header.slotCrc[1] = SVC_GetCRC16(0x24102410, stream.CData(), 0x8C00);
                header.headerCrc = SVC_GetCRC16(0x24102410, &header, 8);
                for (int i = 0; i < 3; i++) {
                    if (CARD_WriteAndVerifyFlash(0x8E00, &stream.buf.Array()->At(0), 0x8C00) == TRUE) {
                        BOOL ok = TRUE;
                        if (CARD_WriteAndVerifyFlash(0, &header, sizeof(header)) != TRUE) {
                            ok = FALSE;
                        }
                        return ok;
                    }
                }
            }
        }
    }
    return FALSE;
}

// 0x020b6334
SaveStreamObj *SaveWriter_Dtor(SaveStreamObj *self) {
    self->buf.vtable = vtbl_HeapArrayU8;
    if (self->buf.Array()->Offset() == 0) {
        _ZdaPv(self->buf.data);
        self->buf.size = 0;
    }
    Base_EmptyDtor(&self->buf);
    return self;
}

// 0x020b6380
BOOL Save_LoadSlot(int slot) {
    SaveStreamLocal stream(vtbl_SaveReader);
    BackupLock lock;
    BOOL error = TRUE;
    if (lock.id != OS_LOCK_ID_ERROR && ((u8)CARD_GetCurrentBackupType() == 2 ? TRUE : FALSE) == TRUE) {
        error = FALSE;
    }
    if (!error) {
        SaveHeader header;
        if (CARD_ReadFlash(0, &header, sizeof(header)) == TRUE) {
            int i;
            if (slot == 0) {
                for (i = 0; i < 3; i++) {
                    if (CARD_ReadFlash(0x200, &stream.buf.Array()->At(0), 0x8C00) == TRUE &&
                        SVC_GetCRC16(0x24102410, stream.CData(), 0x8C00) == header.slotCrc[0]) {
                        g_GameData->Serialize(stream.Stream());
                        return TRUE;
                    }
                }
            }
            if (slot == 1) {
                for (i = 0; i < 3; i++) {
                    if (CARD_ReadFlash(0x8E00, &stream.buf.Array()->At(0), 0x8C00) == TRUE &&
                        SVC_GetCRC16(0x24102410, stream.CData(), 0x8C00) == header.slotCrc[1]) {
                        g_GameData->Serialize(stream.Stream());
                        return TRUE;
                    }
                }
            }
        }
    }
    return FALSE;
}

// 0x020b67a0
SaveStreamObj *SaveReader_Dtor(SaveStreamObj *self) {
    self->buf.vtable = vtbl_HeapArrayU8;
    if (self->buf.Array()->Offset() == 0) {
        _ZdaPv(self->buf.data);
        self->buf.size = 0;
    }
    Base_EmptyDtor(&self->buf);
    return self;
}

// 0x020b67ec
/* Draft of 0x020b67ec (MID-B): 94.8 % aligned (adiff 18 of 346 lines, one instruction short): the ROM initialises error and the loop counters i by reloading the spilled used0 / found slots (ldr r4, [sp, #0x2c]; ldr sl, [sp, #0x1c]) and materialises a fresh mov #1 for the backup-type ternary; here a constant temp is copied (mov r4, r0; mov sl, r0) */
BOOL Save_ReadSlotInfos(void *out) {
    MI_DmaFill32(3, out, 0, 0x50);
    BackupLock lock;
    u8 used0 = TRUE;
    u8 used1 = TRUE;
    u8 error = TRUE;
    if (lock.id != OS_LOCK_ID_ERROR && ((u8)CARD_GetCurrentBackupType() == 2 ? TRUE : FALSE) == TRUE) {
        error = FALSE;
    }
    if (!error) {
        SaveHeader header;
        if (CARD_ReadFlash(0, &header, sizeof(header)) == TRUE) {
            BOOL valid = FALSE;
            if (header.magic == 0x424B) {
                u16 crc = SVC_GetCRC16(0x24102410, &header, 8);
                if (header.headerCrc == crc) {
                    valid = TRUE;
                }
            }
            if (valid) {
                BOOL ok0 = TRUE;
                BOOL ok1 = TRUE;
                if (header.used[0] != 0) {
                    SaveStreamLocal stream(vtbl_SaveReader);
                    u8 found = FALSE;
                    for (int i = 0; i < 3; i++) {
                        CARD_ReadFlash(0x200, &stream.buf.Array()->At(0), 0x8C00);
                        if (SVC_GetCRC16(0x24102410, stream.CData(), 0x8C00) == header.slotCrc[0]) {
                            MI_CpuCopy8(&stream.buf.Array()->At(0), out, 0x28);
                            DC_FlushRange(out, 0x28);
                            found = TRUE;
                            break;
                        }
                    }
                    if (!found) {
                        ok0 = FALSE;
                    }
                } else {
                    used0 = FALSE;
                }
                if (header.used[1] != 0) {
                    SaveStreamLocal stream(vtbl_SaveReader);
                    u8 found = FALSE;
                    for (int i = 0; i < 3; i++) {
                        CARD_ReadFlash(0x8E00, &stream.buf.Array()->At(0), 0x8C00);
                        if (SVC_GetCRC16(0x24102410, stream.CData(), 0x8C00) == header.slotCrc[1]) {
                            MI_CpuCopy8(&stream.buf.Array()->At(0), (u8 *)out + 0x28, 0x28);
                            DC_FlushRange((u8 *)out + 0x28, 0x28);
                            found = TRUE;
                            break;
                        }
                    }
                    if (!found) {
                        ok1 = FALSE;
                    }
                } else {
                    used1 = FALSE;
                }
                if (!used0 && !used1) {
                    return FALSE;
                }
                BOOL ret = FALSE;
                if (ok0 && ok1) {
                    ret = TRUE;
                }
                return ret;
            }
        }
    }
    return FALSE;
}

// 0x020b6d54
BOOL Save_ReadHeader() {
    BackupLock lock;
    BOOL error = TRUE;
    if (lock.id != OS_LOCK_ID_ERROR && ((u8)CARD_GetCurrentBackupType() == 2 ? TRUE : FALSE) == TRUE) {
        error = FALSE;
    }
    if (!error) {
        SaveHeader header;
        BOOL ok = CARD_ReadFlash(0, &header, sizeof(header)) == TRUE ? TRUE : FALSE;
        return ok;
    }
    return FALSE;
}

// 0x020b6ea8
BOOL Save_ClearStaleSlotFlags(int slot) {
    BackupLock lock;
    BOOL error = TRUE;
    if (lock.id != OS_LOCK_ID_ERROR && ((u8)CARD_GetCurrentBackupType() == 2 ? TRUE : FALSE) == TRUE) {
        error = FALSE;
    }
    if (!error) {
        SaveHeader header;
        if (CARD_ReadFlash(0, &header, sizeof(header)) == TRUE) {
            if (header.headerCrc != 0 && header.magic == 0x424B) {
                if (header.used[0] == 0 && header.slotCrc[0] == 0 && header.unkC[0] == 1) {
                    header.unkC[0] = 0;
                    if (CARD_WriteAndVerifyFlash(0, &header, sizeof(header)) != TRUE) {
                        return 1;
                    }
                    return 2;
                }
                if (header.used[1] == 0 && header.slotCrc[1] == 0 && header.unkC[1] == 1) {
                    header.unkC[1] = 0;
                    if (CARD_WriteAndVerifyFlash(0, &header, sizeof(header)) != TRUE) {
                        return 1;
                    }
                    return 2;
                }
            } else {
                return 3;
            }
        }
    }
    return 0;
}

// 0x020b71ac
SaveStreamObj *SaveReader_DeletingDtor(SaveStreamObj *self) {
    self->buf.vtable = vtbl_HeapArrayU8;
    if (self->buf.Array()->Offset() == 0) {
        _ZdaPv(self->buf.data);
        self->buf.size = 0;
    }
    _ZdlPv(self);
    return self;
}

// 0x020b71f8
SaveStreamObj *SaveWriter_DeletingDtor(SaveStreamObj *self) {
    self->buf.vtable = vtbl_HeapArrayU8;
    if (self->buf.Array()->Offset() == 0) {
        _ZdaPv(self->buf.data);
        self->buf.size = 0;
    }
    _ZdlPv(self);
    return self;
}

// 0x020b7244
SaveStreamObj *SaveStream_DeletingDtor(SaveStreamObj *self) {
    self->buf.vtable = vtbl_HeapArrayU8;
    if (self->buf.Array()->Offset() == 0) {
        _ZdaPv(self->buf.data);
        self->buf.size = 0;
    }
    _ZdlPv(self);
    return self;
}

// 0x020b7290
SaveStreamObj *SaveStream_Dtor(SaveStreamObj *self) {
    self->buf.vtable = vtbl_HeapArrayU8;
    if (self->buf.Array()->Offset() == 0) {
        _ZdaPv(self->buf.data);
        self->buf.size = 0;
    }
    return self;
}

// 0x020b72d4
void SaveVt2b0_Dtor(void *self) {
}

// 0x020b72d8
void *SaveVt2b0_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

// 0x020b72ec
void SaveWriter_Transfer(SaveStreamObj *self, const void *src, u32 size) {  // writer: src -> buffer
    MI_CpuCopy8(src, &self->buf.Array()->At(self->pos), size);
    self->pos += size;
}

// 0x020b7330
void SaveReader_Transfer(SaveStreamObj *self, void *dst, u32 size) {  // reader: buffer -> dst
    MI_CpuCopy8(&self->buf.Array()->At(self->pos), dst, size);
    self->pos += size;
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void SaveReader_Dtor(void);
void SaveReader_DeletingDtor(void);
void SaveReader_Transfer(void);
void SaveWriter_Dtor(void);
void SaveWriter_DeletingDtor(void);
void SaveWriter_Transfer(void);
void SaveStream_Dtor(void);
void SaveStream_DeletingDtor(void);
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
void SaveVt2b0_Dtor(void);
void SaveVt2b0_DeletingDtor(void);
void Vt02174868_Dtor(void);
void Vt02174868_DeletingDtor(void);
#pragma explicit_zero_data on
u32 data_0218a234[] = {
    0xffff0000, 0x00000000, 0x00000000, 0x00000000,
};
void *vtbl_SaveReader[] = {
    (void *)SaveReader_Dtor, (void *)SaveReader_DeletingDtor, (void *)SaveReader_Transfer,
    NULL, NULL,
};
void *vtbl_SaveWriter[] = {
    (void *)SaveWriter_Dtor, (void *)SaveWriter_DeletingDtor, (void *)SaveWriter_Transfer,
    NULL, NULL,
};
void *vtbl_SaveStream[] = {
    (void *)SaveStream_Dtor, (void *)SaveStream_DeletingDtor, NULL,
    NULL, NULL, (void *)HeapArrayU8_Dtor,
    (void *)HeapArrayU8_DeletingDtor, (void *)HeapArrayU8_Begin, (void *)HeapArrayU8_BeginConst,
    (void *)HeapArrayU8_End, (void *)HeapArrayU8_EndConst, (void *)HeapArrayU8_Size,
    (void *)HeapArrayU8_At, (void *)HeapArrayU8_AtConst, (void *)HeapArrayU8_Offset,
    NULL, NULL, (void *)SaveVt2b0_Dtor,
    (void *)SaveVt2b0_DeletingDtor, NULL, NULL,
    NULL, (void *)Vt02174868_Dtor, (void *)Vt02174868_DeletingDtor,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL,
};
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
