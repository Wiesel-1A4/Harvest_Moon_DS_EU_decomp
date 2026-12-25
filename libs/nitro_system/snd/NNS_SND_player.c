// mwcc: 1.2/sp3 -lang c99
// NitroSystem SND sequence player. mwcc 1.2 emits functions in reverse source order.
#include "nnsys/snd.h"
#include "nitro/SND_command.h"
#include "nitro/SND_interface.h"
#include "nitro/SND_util.h"
#include "nitro/SND_work.h"

#define SEQ_PLAYER_NUM 16
#define PLAYER_NUM 32
#define VOLUME_DB_MIN (-723)

#define STATUS_FREE 0
#define STATUS_PLAY 1
#define STATUS_FADEOUT 2

typedef struct NNSSndPlayer {
    NNSFndList playerList;  // 0x00
    NNSFndList heapList;    // 0x0c
    u32 playableSeqCount;   // 0x18
    u32 allocChBitFlag;     // 0x1c
    u8 volume;              // 0x20
    u8 padding[3];
} NNSSndPlayer;

typedef struct NNSSndPlayerHeap {
    NNSFndLink link;               // 0x00
    NNSSndHeapHandle handle;       // 0x08
    NNSSndSeqPlayer *seqPlayer;    // 0x0c
    int playerNo;                  // 0x10
} NNSSndPlayerHeap;

struct NNSSndSeqPlayer {
    NNSSndHandle *handle;          // 0x00
    NNSSndPlayer *player;          // 0x04
    NNSSndPlayerHeap *heap;        // 0x08
    NNSFndLink playerLink;         // 0x0c
    NNSFndLink prioLink;           // 0x14
    NNSSndFader fader;             // 0x1c
    u8 status;                     // 0x2c
    u8 prepared;                   // 0x2d
    u8 pause;                      // 0x2e
    u8 startFlag;                  // 0x2f
    u32 commandTag;                // 0x30
    u16 seqType;                   // 0x34
    u16 padding36;                 // 0x36
    u16 seqNo;                     // 0x38
    u16 padding3a;                 // 0x3a
    u8 playerNo;                   // 0x3c
    u8 prio;                       // 0x3d
    s16 volume;                    // 0x3e
    u8 initVolume;                 // 0x40
    u8 extVolume;                  // 0x41
    u16 padding42;
};

extern NNSFndList data_022bd750;                          // free list
extern NNSFndList sPrioList;                          // priority list
extern NNSSndSeqPlayer data_022bd768[SEQ_PLAYER_NUM];     // sequence players
extern NNSSndPlayer sPlayer[PLAYER_NUM];            // players

static void InitPlayer(NNSSndSeqPlayer *seqPlayer);
static void InsertPlayerList(NNSSndPlayer *player, NNSSndSeqPlayer *seqPlayer);
static void InsertPrioList(NNSSndSeqPlayer *seqPlayer);
static void ForceStopSeq(NNSSndSeqPlayer *seqPlayer);
static NNSSndSeqPlayer *AllocSeqPlayer(int prio);
static void ShutdownPlayer(NNSSndSeqPlayer *seqPlayer);
static void PlayerHeapDisposeCallback(void *mem, u32 size, u32 data1, u32 data2);
static void SetPlayerPriority(NNSSndSeqPlayer *seqPlayer, int prio);

// 0x021322a8
void NNS_SndPlayerSetPlayableSeqCount(int playerNo, int seqCount) {
    sPlayer[playerNo].playableSeqCount = (u16)seqCount;
}

// 0x02132290
void NNS_SndPlayerSetAllocatableChannel(int playerNo, u32 chBitFlag) {
    sPlayer[playerNo].allocChBitFlag = chBitFlag;
}

// 0x021321fc
BOOL NNS_SndPlayerCreateHeap(int playerNo, NNSSndHeapHandle heap, u32 size) {
    NNSSndPlayerHeap *playerHeap;
    NNSSndHeapHandle handle;

    playerHeap = NNS_SndHeapAlloc(heap, sizeof(NNSSndPlayerHeap) + size, PlayerHeapDisposeCallback, 0, 0);
    if (playerHeap == NULL) {
        return FALSE;
    }
    playerHeap->seqPlayer = NULL;
    playerHeap->playerNo = playerNo;
    playerHeap->handle = NULL;

    handle = NNS_SndHeapCreate(playerHeap + 1, size);
    if (handle == NULL) {
        return FALSE;
    }
    playerHeap->handle = handle;
    NNS_FndAppendListObject(&sPlayer[playerNo].heapList, playerHeap);
    return TRUE;
}

// 0x021321ec
void NNS_SndPlayerStopSeq(NNSSndHandle *handle, int fadeFrame) {
    NNSi_SndPlayerStopSeq(handle->player, fadeFrame);
}

// 0x021321ac
void NNS_SndPlayerStopSeqAll(int fadeFrame) {
    int i;

    for (i = 0; i < SEQ_PLAYER_NUM; i++) {
        NNSSndSeqPlayer *seqPlayer = &data_022bd768[i];
        if (seqPlayer->status != STATUS_FREE) {
            NNSi_SndPlayerStopSeq(seqPlayer, fadeFrame);
        }
    }
}

// 0x021321a0
void NNS_SndHandleInit(NNSSndHandle *handle) {
    handle->player = NULL;
}

// 0x02132188
void NNS_SndHandleReleaseSeq(NNSSndHandle *handle) {
    if (handle->player == NULL) {
        return;
    }
    handle->player->handle = NULL;
    handle->player = NULL;
}

// 0x02132178
void NNS_SndPlayerSetInitialVolume(NNSSndHandle *handle, int volume) {
    if (handle->player == NULL) {
        return;
    }
    handle->player->initVolume = (u8)volume;
}

// 0x02132150
void NNS_SndPlayerSetChannelPriority(NNSSndHandle *handle, int prio) {
    if (handle->player == NULL) {
        return;
    }
    SND_SetPlayerChannelPriority(handle->player->playerNo, prio);
}

// 0x02132128
void NNS_SndPlayerSetTrackPitch(NNSSndHandle *handle, u32 trackBitMask, int pitch) {
    if (handle->player == NULL) {
        return;
    }
    SND_SetTrackPitch(handle->player->playerNo, trackBitMask, pitch);
}

// 0x0213210c
void NNS_SndPlayerSetSeqNo(NNSSndHandle *handle, int seqNo) {
    if (handle->player == NULL) {
        return;
    }
    handle->player->seqType = 1;
    handle->player->seqNo = (u16)seqNo;
}

// 0x02132058
void NNSi_SndPlayerInit(void) {
    int i;

    NNS_FndInitList(&sPrioList, 0x14);
    NNS_FndInitList(&data_022bd750, 0x14);

    for (i = 0; i < SEQ_PLAYER_NUM; i++) {
        NNSSndSeqPlayer *seqPlayer = &data_022bd768[i];
        seqPlayer->status = STATUS_FREE;
        seqPlayer->playerNo = (u8)i;
        NNS_FndAppendListObject(&data_022bd750, seqPlayer);
    }

    for (i = 0; i < PLAYER_NUM; i++) {
        NNSSndPlayer *player = &sPlayer[i];
        NNS_FndInitList(&player->playerList, 0xc);
        NNS_FndInitList(&player->heapList, 0);
        player->volume = 127;
        player->playableSeqCount = 1;
        player->allocChBitFlag = 0;
    }
}

// 0x02131ed8
void NNSi_SndPlayerMain(void) {
    NNSSndSeqPlayer *seqPlayer;
    NNSSndSeqPlayer *next;
    u32 status;
    int volume;

    status = SND_GetPlayerStatus();

    for (seqPlayer = NNS_FndGetNextListObject(&sPrioList, NULL); seqPlayer != NULL; seqPlayer = next) {
        next = NNS_FndGetNextListObject(&sPrioList, seqPlayer);

        if (!seqPlayer->prepared) {
            if (SND_IsFinishedCommandTag(seqPlayer->commandTag)) {
                seqPlayer->prepared = TRUE;
            }
        }
        if (seqPlayer->prepared && !(status & (1 << seqPlayer->playerNo))) {
            ShutdownPlayer(seqPlayer);
            continue;
        }

        NNSi_SndFaderUpdate(&seqPlayer->fader);

        {
            int extDb = SNDi_DecibelTable[seqPlayer->extVolume];
            int initDb = SNDi_DecibelTable[seqPlayer->initVolume];
            int playerDb = SNDi_DecibelTable[seqPlayer->player->volume];
            volume = SNDi_DecibelTable[NNSi_SndFaderGet(&seqPlayer->fader) >> 8];
            volume += initDb + extDb + playerDb;
        }
        if (volume < -0x8000) {
            volume = -0x8000;
        } else if (volume > 0x7fff) {
            volume = 0x7fff;
        }
        if (volume != seqPlayer->volume) {
            SND_SetPlayerVolume(seqPlayer->playerNo, volume);
            seqPlayer->volume = (s16)volume;
        }

        if (seqPlayer->status == STATUS_FADEOUT && NNSi_SndFaderIsFinished(&seqPlayer->fader)) {
            ForceStopSeq(seqPlayer);
        }
        if (seqPlayer->startFlag) {
            SND_StartPreparedSeq(seqPlayer->playerNo);
            seqPlayer->startFlag = FALSE;
        }
    }
}

// 0x02131e2c
NNSSndSeqPlayer *NNSi_SndPlayerAllocSeqPlayer(NNSSndHandle *handle, int playerNo, int prio) {
    NNSSndSeqPlayer *seqPlayer;
    NNSSndPlayer *player = &sPlayer[playerNo];

    if (handle->player != NULL) {
        NNS_SndHandleReleaseSeq(handle);
    }
    if (player->playerList.numObjects >= player->playableSeqCount) {
        NNSSndSeqPlayer *lowest = NNS_FndGetNextListObject(&player->playerList, NULL);
        if (lowest == NULL) {
            return NULL;
        }
        if (prio < lowest->prio) {
            return NULL;
        }
        ForceStopSeq(lowest);
    }
    seqPlayer = AllocSeqPlayer(prio);
    if (seqPlayer == NULL) {
        return NULL;
    }
    InsertPlayerList(player, seqPlayer);
    seqPlayer->handle = handle;
    handle->player = seqPlayer;
    return seqPlayer;
}

// 0x02131e20
void NNSi_SndPlayerFreeSeqPlayer(NNSSndSeqPlayer *seqPlayer) {
    ShutdownPlayer(seqPlayer);
}

// 0x02131dc8
void NNSi_SndPlayerStartSeq(NNSSndSeqPlayer *seqPlayer, const void *seqBase, u32 seqOffset,
                            const struct SNDBankData *bankData) {
    NNSSndPlayer *player = seqPlayer->player;

    SND_PrepareSeq(seqPlayer->playerNo, seqBase, seqOffset, (struct SNDBankData *)bankData);
    if (player->allocChBitFlag != 0) {
        SND_SetTrackAllocatableChannel(seqPlayer->playerNo, 0xffff, player->allocChBitFlag);
    }
    InitPlayer(seqPlayer);
    seqPlayer->commandTag = SND_GetCurrentCommandTag();
    seqPlayer->startFlag = TRUE;
    seqPlayer->status = STATUS_PLAY;
}

// 0x02131d78
void NNSi_SndPlayerStopSeq(NNSSndSeqPlayer *seqPlayer, int fadeFrame) {
    if (seqPlayer == NULL) {
        return;
    }
    if (seqPlayer->status == STATUS_FREE) {
        return;
    }
    if (fadeFrame == 0) {
        ForceStopSeq(seqPlayer);
        return;
    }
    NNSi_SndFaderSet(&seqPlayer->fader, 0, fadeFrame);
    SetPlayerPriority(seqPlayer, 0);
    seqPlayer->status = STATUS_FADEOUT;
}

// 0x02131d24
NNSSndHeapHandle NNSi_SndPlayerAllocHeap(int playerNo, NNSSndSeqPlayer *seqPlayer) {
    NNSSndPlayer *player = &sPlayer[playerNo];
    NNSSndPlayerHeap *heap;

    heap = NNS_FndGetNextListObject(&player->heapList, NULL);
    if (heap == NULL) {
        return NULL;
    }
    NNS_FndRemoveListObject(&player->heapList, heap);
    heap->seqPlayer = seqPlayer;
    seqPlayer->heap = heap;
    NNS_SndHeapClear(heap->handle);
    return heap->handle;
}

// 0x02131cdc
static void InitPlayer(NNSSndSeqPlayer *seqPlayer) {
    seqPlayer->pause = FALSE;
    seqPlayer->prepared = FALSE;
    seqPlayer->startFlag = FALSE;
    seqPlayer->seqType = 0;
    seqPlayer->volume = 0;
    seqPlayer->initVolume = 127;
    seqPlayer->extVolume = 127;
    NNSi_SndFaderInit(&seqPlayer->fader);
    NNSi_SndFaderSet(&seqPlayer->fader, 127 << 8, 1);
}

// 0x02131c84
static void InsertPlayerList(NNSSndPlayer *player, NNSSndSeqPlayer *seqPlayer) {
    NNSSndSeqPlayer *next = NULL;

    while ((next = NNS_FndGetNextListObject(&player->playerList, next)) != NULL) {
        if (seqPlayer->prio < next->prio) {
            break;
        }
    }
    NNS_FndInsertListObject(&player->playerList, next, seqPlayer);
    seqPlayer->player = player;
}

// 0x02131c28
static void InsertPrioList(NNSSndSeqPlayer *seqPlayer) {
    NNSSndSeqPlayer *next = NULL;

    while ((next = NNS_FndGetNextListObject(&sPrioList, next)) != NULL) {
        if (seqPlayer->prio < next->prio) {
            break;
        }
    }
    NNS_FndInsertListObject(&sPrioList, next, seqPlayer);
}

// 0x02131bf0
static void ForceStopSeq(NNSSndSeqPlayer *seqPlayer) {
    if (seqPlayer->status == STATUS_FADEOUT) {
        SND_SetPlayerVolume(seqPlayer->playerNo, VOLUME_DB_MIN);
    }
    SND_StopSeq(seqPlayer->playerNo);
    ShutdownPlayer(seqPlayer);
}

// 0x02131b7c
static NNSSndSeqPlayer *AllocSeqPlayer(int prio) {
    NNSSndSeqPlayer *seqPlayer = NNS_FndGetNextListObject(&data_022bd750, NULL);

    if (seqPlayer == NULL) {
        seqPlayer = NNS_FndGetNextListObject(&sPrioList, NULL);
        if (prio < seqPlayer->prio) {
            return NULL;
        }
        ForceStopSeq(seqPlayer);
    }
    NNS_FndRemoveListObject(&data_022bd750, seqPlayer);
    seqPlayer->prio = (u8)prio;
    InsertPrioList(seqPlayer);
    return seqPlayer;
}

// 0x02131af0
static void ShutdownPlayer(NNSSndSeqPlayer *seqPlayer) {
    NNSSndPlayer *player;

    if (seqPlayer->handle != NULL) {
        seqPlayer->handle->player = NULL;
        seqPlayer->handle = NULL;
    }
    player = seqPlayer->player;
    NNS_FndRemoveListObject(&player->playerList, seqPlayer);
    seqPlayer->player = NULL;
    if (seqPlayer->heap != NULL) {
        NNS_FndAppendListObject(&player->heapList, seqPlayer->heap);
        seqPlayer->heap->seqPlayer = NULL;
        seqPlayer->heap = NULL;
    }
    NNS_FndRemoveListObject(&sPrioList, seqPlayer);
    NNS_FndAppendListObject(&data_022bd750, seqPlayer);
    seqPlayer->status = STATUS_FREE;
}

// 0x02131aa0
static void PlayerHeapDisposeCallback(void *mem, u32 size, u32 data1, u32 data2) {
#pragma unused(size, data1, data2)
    NNSSndPlayerHeap *heap = (NNSSndPlayerHeap *)mem;

    if (heap->handle == NULL) {
        return;
    }
    NNS_SndHeapDestroy(heap->handle);
    if (heap->seqPlayer != NULL) {
        heap->seqPlayer->heap = NULL;
    } else {
        NNS_FndRemoveListObject(&sPlayer[heap->playerNo].heapList, heap);
    }
}

// 0x02131a40
static void SetPlayerPriority(NNSSndSeqPlayer *seqPlayer, int prio) {
    NNSSndPlayer *player = seqPlayer->player;

    if (player != NULL) {
        NNS_FndRemoveListObject(&player->playerList, seqPlayer);
        seqPlayer->player = NULL;
    }
    NNS_FndRemoveListObject(&sPrioList, seqPlayer);
    seqPlayer->prio = (u8)prio;
    if (player != NULL) {
        InsertPlayerList(player, seqPlayer);
    }
    InsertPrioList(seqPlayer);
}

/* .bss of the TU (definition order permuted so that mwcc emits them in address order) [DP2]. */
NNSFndList data_022bd750;
NNSFndList sPrioList;
NNSSndSeqPlayer data_022bd768[SEQ_PLAYER_NUM];
NNSSndPlayer sPlayer[PLAYER_NUM];
