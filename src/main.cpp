#include "game/GameData.h"
#include "game/Scene.h"
#include "game/ItemMsgArchive.h"

/* NITRO-SDK types used here. */
struct RTCTime {
    u32 hour;
    u32 minute;
    u32 second;
};

struct OSOwnerInfo {
    u8 language;          /* 0x00 */
    u8 favoriteColor;     /* 0x01 */
    u8 birthMonth;        /* 0x02 */
    u8 birthDay;          /* 0x03 */
    u16 nickName[10];     /* 0x04 */
    u16 nickNameLength;   /* 0x18 */
    u16 comment[26];      /* 0x1A */
    u16 commentLength;    /* 0x4E */
};

/* Save header slot as filled by Save_ReadSlotInfos (two of them, 0x28 bytes each). */
struct SaveSlotInfo {
    u8 unk0[4];
    u8 language;          /* 0x04 */
    u8 unk5[0x23];
};

/*
 * Simple best-fit heap (the game's operator new/delete, see Mem_InitHeap / Mem_Alloc):
 * header at the first 4-aligned address after the arena start, blocks carved from the top.
 */
struct HeapBlock {
    u32 size;         /* 0x0: including this header */
    HeapBlock *next;  /* 0x4 */
};

struct Heap {
    u32 size;         /* 0x0: bytes not yet carved off (data follows the header) */
    HeapBlock *used;  /* 0x4 */
    HeapBlock *free;  /* 0x8 */
};

/* Any object deleted through its virtual destructor. */
class Deletable {
public:
    virtual ~Deletable();
};

extern "C" {

extern void *vtbl_HeapArrayU32[];
extern const char s_Path_main_0[];  /* "sound/sound_data.sdat" */
extern void *vtbl_SceneManager[];
extern GameData *g_GameData;
extern ItemMsgArchive *g_ItemMsgArchive;
extern Deletable *g_FontManager;
extern u8 data_027e0000[];  /* DTCM */
HeapBlock *Heap_AllocBlock(Heap *heap, u32 size);
HeapBlock *Heap_FindBestFit(Heap *heap, u32 size);
HeapBlock *Heap_CarveTop(Heap *heap, u32 size);
void Heap_Unlink(HeapBlock *prev, HeapBlock *block);
HeapBlock *Heap_MergeWithNext(Heap *heap, HeapBlock *block);
int Heap_FreeBlock(Heap *heap, void *ptr);
void Main_VBlankIntr(void);
void Containers_EmptyDtor(void *self);
void *Singleton020ac9a0_Dtor(void *self);
SceneManager *SceneManager_Construct(SceneManager *self);
void SceneManager_Update(SceneManager *self);
void SceneManager_VBlank(SceneManager *self);
void SceneManager_PostVBlank(SceneManager *self);
void SceneManager_CreateScene(SceneManager *self, int scene);
void Scene_Change(int scene);
void SceneManagerBase_Construct(void *self);
GameData *GameData_Init(GameData *self);
BOOL Save_IsSlotEmpty(SaveSlotInfo *slot);
BOOL Save_ReadSlotInfos(SaveSlotInfo *slots);
void Fade_Init(void);
void Fade_Update(void);
void FileSys_Init(int);
void FileSys_Exit(void);
void Input_InitTouch(void);
void Input_StartTouchSampling(void);
void Input_Update(void);
void Mem_InitHeap(void);
void Mem_Exit(void);
void *_Znwm(u32 size);
void *_Znam(u32 size);
void _ZdlPv(void *p);
void _ZdaPv(void *p);
void Pal_Init(void);
void Pal_FlushBg(void);
void Pal_FlushObj(void);
void Pal_FlushBgExt(void);
void Pal_FlushObjExt(void);
void Rand_SetSeed(u32 seed);
void Rand_Next32(void);
void Sound_Init(void);
void Sound_Main(void);
void Sound_LoadArchive(const char *path);
void Sound_InitHandles(void);
void Sound_SetMasterVolume(int);
void Sound_InitStreams(void);
void Sound_InitStreamHandle(void);
void SpriteGfx_OpenFiles(void);
void CharaGfx_Init(void);
void GX_Init(void);
void GX_VBlankIntr(BOOL enable);
void GX_DispOff(void);
void GX_DispOn(void);
void OS_SetIrqFunction(u32 mask, void (*func)(void));
u32 OS_EnableIrqMask(u32 mask);
void OS_Init(void);
void OS_WaitVBlankIntr(void);
void OS_GetOwnerInfo(OSOwnerInfo *info);
void OS_Halt(void);
void PM_GoSleepMode(int trigger, int, int);
void RTC_Init(void);
int RTC_GetTime(RTCTime *time);
BOOL CARD_IsPulledOut(void);
void CARD_TerminateForPulledOut(void);

#define REG_IME (*(vu16 *)0x04000208)
#define REG_POWCNT1 (*(vu16 *)0x04000304)
#define HW_BUTTON_XY_BUF (*(vu16 *)0x027fffa8)

// 0x02000bb4
void main(void) {
    RTCTime time;
    OSOwnerInfo owner;
    SaveSlotInfo slots[2];

    OS_Init();
    RTC_Init();
    Mem_InitHeap();
    Input_InitTouch();
    GX_Init();
    GX_DispOff();
    REG_POWCNT1 = (u16)((REG_POWCNT1 & ~0x20E) | 0x202);  /* GX_SetPower(GX_POWER_2D) */
    OS_SetIrqFunction(1, Main_VBlankIntr);
    OS_EnableIrqMask(1);
    u16 ime = REG_IME;  /* OS_EnableIrq() */
    REG_IME = 1;
    GX_VBlankIntr(TRUE);
    OS_WaitVBlankIntr();
    FileSys_Init(3);
    SpriteGfx_OpenFiles();
    Fade_Init();
    Pal_Init();
    CharaGfx_Init();
    Sound_Init();
    Sound_LoadArchive(s_Path_main_0);
    Sound_InitHandles();
    Sound_SetMasterVolume(0x7f);
    Sound_InitStreams();
    Sound_InitStreamHandle();

    GameData *gameData = (GameData *)_Znwm(sizeof(GameData));
    if (gameData) {
        gameData = GameData_Init(gameData);
    }
    SceneManager *sceneManager = (SceneManager *)_Znwm(sizeof(SceneManager));
    if (sceneManager) {
        sceneManager = SceneManager_Construct(sceneManager);
    }

    RTC_GetTime(&time);
    Rand_SetSeed(time.hour * time.minute * time.second);
    GX_DispOn();
    OS_GetOwnerInfo(&owner);
    if (owner.language > 1 && owner.language < 6) {
        g_GameData->language = owner.language;
    } else if (Save_ReadSlotInfos(slots)) {
        if (Save_IsSlotEmpty(&slots[0])) {
            if (Save_IsSlotEmpty(&slots[1])) {
                g_GameData->language = slots[0].language;
            } else {
                g_GameData->language = 1;
            }
        } else {
            g_GameData->language = slots[0].language;
        }
    } else {
        g_GameData->language = 1;
    }

    Scene_Change(1);
    Input_StartTouchSampling();
    while (!CARD_IsPulledOut()) {
        if ((HW_BUTTON_XY_BUF & 0x8000) >> 15) {  /* PAD_DetectFold() */
            PM_GoSleepMode(0xc, 0, 0);
        }
        Input_Update();
        SceneManager_Update(sceneManager);
        Sound_Main();
        Fade_Update();
        OS_WaitVBlankIntr();
        Pal_FlushBg();
        Pal_FlushObj();
        Pal_FlushBgExt();
        Pal_FlushObjExt();
        SceneManager_VBlank(sceneManager);
        SceneManager_PostVBlank(sceneManager);
        Rand_Next32();
    }
    delete g_ItemMsgArchive;
    delete sceneManager;
    delete (Deletable *)gameData;
    delete g_FontManager;
    FileSys_Exit();
    Mem_Exit();
    CARD_TerminateForPulledOut();
    OS_Halt();
}

// 0x02000e94
int Heap_Init(void *mem, u32 size) {
    if (mem == NULL) {
        return 1;
    }
    u32 pad = 4 - ((u32)mem & 3);
    size -= pad;
    if (size < sizeof(Heap)) {
        return 2;
    }
    Heap *heap = (Heap *)((u8 *)mem + pad);
    heap->size = (size - sizeof(Heap)) & ~3;
    heap->used = NULL;
    heap->free = NULL;
    return 0;
}

// 0x02000ed8
void *Heap_Alloc(void *mem, u32 size) {
    HeapBlock *block = Heap_AllocBlock((Heap *)((u8 *)mem + (4 - ((u32)mem & 3))), size);
    if (block) {
        return block + 1;
    }
    return NULL;
}

// 0x02000efc
int Heap_Free(void *mem, void *ptr) {
    return Heap_FreeBlock((Heap *)((u8 *)mem + (4 - ((u32)mem & 3))), ptr);
}

// 0x02000f14
HeapBlock *Heap_AllocBlock(Heap *heap, u32 size) {
    if (heap != NULL) {
        size = (size + 3) & ~3;
        HeapBlock *block = Heap_FindBestFit(heap, size + sizeof(HeapBlock));
        if (block == NULL) {
            block = Heap_CarveTop(heap, size + sizeof(HeapBlock));
        }
        if (block != NULL) {
            block->next = NULL;
            block->next = heap->used;
            heap->used = block;
            return block;
        }
    }
    return NULL;
}

// 0x02000f6c
HeapBlock *Heap_FindBestFit(Heap *heap, u32 size) {
    HeapBlock *b = heap->free;
    HeapBlock *best = NULL;
    HeapBlock *bestPrev = NULL;
    HeapBlock *prev = NULL;
    for (; b != NULL; b = b->next) {
        if (b->size >= size) {
            if (best != NULL) {
                if (best->size > b->size) {
                    best = b;
                    bestPrev = prev;
                }
            } else {
                best = b;
                bestPrev = prev;
            }
        }
        prev = b;
    }
    if (best != NULL) {
        if (bestPrev == NULL) {
            heap->free = best->next;
        } else {
            Heap_Unlink(bestPrev, best);
        }
        best->next = NULL;
        if (best->size >= size + sizeof(HeapBlock)) {
            HeapBlock *rest = (HeapBlock *)((u8 *)best + size);
            rest->next = NULL;
            rest->size = best->size - size;
            rest->next = heap->free;
            heap->free = rest;
            best->size = size;
        }
    }
    return best;
}

// 0x02001034
HeapBlock *Heap_CarveTop(Heap *heap, u32 size) {
    if (heap->size < size) {
        return NULL;
    }
    heap->size -= size;
    HeapBlock *block = (HeapBlock *)((u8 *)(heap + 1) + heap->size);
    block->size = size;
    return block;
}

// 0x02001058
void Heap_Unlink(HeapBlock *prev, HeapBlock *block) {
    prev->next = block->next;
    block->next = NULL;
}

// 0x0200106c
HeapBlock *Heap_MergeWithNext(Heap *heap, HeapBlock *block) {
    HeapBlock *end = (HeapBlock *)((u8 *)block + block->size);
    HeapBlock *b = heap->free;
    HeapBlock *prev = NULL;
    for (; b != NULL; b = b->next) {
        if (b == end) {
            if (prev == NULL) {
                heap->free = b->next;
            } else {
                Heap_Unlink(prev, b);
            }
            b->next = NULL;
            block->size += b->size;
            break;
        }
        prev = b;
    }
    for (b = heap->free; b != NULL; b = b->next) {
        if ((HeapBlock *)((u8 *)b + b->size) == block) {
            b->size += block->size;
            return NULL;
        }
    }
    return block;
}

// 0x02001120
int Heap_FreeBlock(Heap *heap, void *ptr) {
    if (heap != NULL) {
        if (ptr != NULL) {
            HeapBlock *prev = NULL;
            for (HeapBlock *b = heap->used; b != NULL; b = b->next) {
                if (b + 1 == ptr) {
                    if (prev == NULL) {
                        heap->used = b->next;
                    } else {
                        Heap_Unlink(prev, b);
                    }
                    b->next = NULL;
                    HeapBlock *merged = Heap_MergeWithNext(heap, b);
                    if (merged != NULL) {
                        if ((HeapBlock *)((u8 *)(heap + 1) + heap->size) == merged) {
                            heap->size += merged->size;
                        } else {
                            merged->next = heap->free;
                            heap->free = merged;
                        }
                    }
                    return 0;
                }
                prev = b;
            }
            return 4;
        }
        return 3;
    }
    return 1;
}

/* VBlank interrupt handler: OS_SetIrqCheckFlag(OS_IE_V_BLANK) */
// 0x020011e0
void Main_VBlankIntr(void) {
    *(vu32 *)((u32)data_027e0000 + 0x3ff8) |= 1;
}

/* ItemMsgArchive deleting destructor (D0) */
// 0x020011fc
ItemMsgArchive *_ZN2vt14ItemMsgArchiveD0Ev(ItemMsgArchive *self) {
    Singleton020ac9a0_Dtor(&self->singletonVtable);
    *(void **)&self->m0c = vtbl_HeapArrayU32;
    if (!self->m0c.vfunc9()) {
        _ZdaPv(self->m0c.buf);
        self->m0c.unk4 = 0;
    }
    Containers_EmptyDtor(&self->m0c);
    _ZdlPv(self);
    return self;
}

// 0x02001258
BOOL _ZNK2vt12HeapArrayU326OffsetEv(HeapArrayU32Member *self) {
    return self->buf == NULL;
}

// 0x0200126c
u32 *_ZN2vt12HeapArrayU325BeginEv(HeapArrayU32Member *self) {
    return self->buf;
}

// 0x02001274
const u32 *_ZNK2vt12HeapArrayU325BeginEv(const HeapArrayU32Member *self) {
    return self->buf;
}

// 0x0200127c
u32 *_ZN2vt12HeapArrayU323EndEv(HeapArrayU32Member *self) {
    return self->buf + self->unk4;
}

// 0x0200128c
const u32 *_ZNK2vt12HeapArrayU323EndEv(const HeapArrayU32Member *self) {
    return self->buf + self->unk4;
}

// 0x0200129c
u32 *_ZN2vt12HeapArrayU322AtEi(HeapArrayU32Member *self, int i) {
    return &self->buf[i];
}

// 0x020012a8
const u32 *_ZNK2vt12HeapArrayU322AtEi(const HeapArrayU32Member *self, int i) {
    return &self->buf[i];
}

/* empty base-class destructor shared by the containers */
// 0x020012b4
void Containers_EmptyDtor(void *self) {
}

/* Singleton<ItemMsgArchive>::~Singleton() */
// 0x020012b8
void *Singleton020ac9a0_Dtor(void *self) {
    g_ItemMsgArchive = NULL;
    return self;
}

/* HeapArrayU32Member D0 */
// 0x020012cc
HeapArrayU32Member *_ZN2vt12HeapArrayU32D0Ev(HeapArrayU32Member *self) {
    *(void **)self = vtbl_HeapArrayU32;
    if (!self->vfunc9()) {
        _ZdaPv(self->buf);
        self->unk4 = 0;
    }
    _ZdlPv(self);
    return self;
}

// 0x02001314
int _ZNK2vt12HeapArrayU324SizeEv(const HeapArrayU32Member *self) {
    return self->unk4;
}

/* HeapArrayU32Member D1 */
// 0x0200131c
HeapArrayU32Member *_ZN2vt12HeapArrayU32D1Ev(HeapArrayU32Member *self) {
    *(void **)self = vtbl_HeapArrayU32;
    if (!self->vfunc9()) {
        _ZdaPv(self->buf);
        self->unk4 = 0;
    }
    return self;
}

/* SceneManager constructor */
// 0x0200135c
SceneManager *SceneManager_Construct(SceneManager *self) {
    SceneManagerBase_Construct(self);
    *(void **)self = vtbl_SceneManager;
    self->scene = NULL;
    self->result = 0;
    self->scene = (Scene *)_Znam(SCENE_BUFFER_SIZE);
    SceneManager_CreateScene(self, 0);
    return self;
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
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
#pragma explicit_zero_data on
u32 data_02174680[] = {
    0xffff0000, 0x00000000, 0x00000000, 0x00000000,
};
void *vtbl_HeapArrayU32[] = {
    (void *)_ZN2vt12HeapArrayU32D1Ev, (void *)_ZN2vt12HeapArrayU32D0Ev, (void *)_ZN2vt12HeapArrayU325BeginEv,
    (void *)_ZNK2vt12HeapArrayU325BeginEv, (void *)_ZN2vt12HeapArrayU323EndEv, (void *)_ZNK2vt12HeapArrayU323EndEv,
    (void *)_ZNK2vt12HeapArrayU324SizeEv, (void *)_ZN2vt12HeapArrayU322AtEi, (void *)_ZNK2vt12HeapArrayU322AtEi,
    (void *)_ZNK2vt12HeapArrayU326OffsetEv,
};
char s_Path_main_0[] = "sound/sound_data.sdat";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
