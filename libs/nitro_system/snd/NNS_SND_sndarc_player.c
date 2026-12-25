// mwcc: 1.2/sp3 -lang c99
// NitroSystem SND sound archive player. mwcc 1.2 emits functions in reverse source order.
#include "nnsys/snd.h"

#define SND_PLAYER_NUM 32

static BOOL StartSeq(NNSSndHandle *handle, int playerNo, int bankNo, int playerPrio, const NNSSndArcSeqInfo *info,
                     int seqNo);

// 0x02134274
BOOL NNS_SndArcPlayerSetup(NNSSndHeapHandle heap) {
    int playerNo;
    const NNSSndArcPlayerInfo *info;
    int i;

    (void)NNS_SndArcGetCurrent();

    for (playerNo = 0; playerNo < SND_PLAYER_NUM; playerNo++) {
        info = NNS_SndArcGetPlayerInfo(playerNo);
        if (info == NULL) {
            continue;
        }
        NNS_SndPlayerSetPlayableSeqCount(playerNo, info->seqMax);
        NNS_SndPlayerSetAllocatableChannel(playerNo, info->allocChBitFlag);
        if (info->heapSize == 0) {
            continue;
        }
        if (heap == NULL) {
            continue;
        }
        for (i = 0; i < info->seqMax; i++) {
            if (!NNS_SndPlayerCreateHeap(playerNo, heap, info->heapSize)) {
                return FALSE;
            }
        }
    }
    return TRUE;
}

// 0x02134228
BOOL NNS_SndArcPlayerStartSeq(NNSSndHandle *handle, int seqNo) {
    const NNSSndArcSeqInfo *info = NNS_SndArcGetSeqInfo(seqNo);
    if (info == NULL) {
        return FALSE;
    }
    return StartSeq(handle, info->playerNo, info->bankNo, info->playerPrio, info, seqNo);
}

// 0x0213412c
static BOOL StartSeq(NNSSndHandle *handle, int playerNo, int bankNo, int playerPrio, const NNSSndArcSeqInfo *info,
                     int seqNo) {
    NNSSndSeqPlayer *seqPlayer;
    NNSSndHeapHandle heap;
    const NNSSndSeqData *seq;
    const struct SNDBankData *bank;

    seqPlayer = NNSi_SndPlayerAllocSeqPlayer(handle, playerNo, playerPrio);
    if (seqPlayer == NULL) {
        return FALSE;
    }
    heap = NNSi_SndPlayerAllocHeap(playerNo, seqPlayer);

    if (NNSi_SndArcLoadBank(bankNo, NNS_SND_ARC_LOAD_BANK | NNS_SND_ARC_LOAD_WAVE, heap, FALSE, &bank) != 0) {
        NNSi_SndPlayerFreeSeqPlayer(seqPlayer);
        return FALSE;
    }
    if (NNSi_SndArcLoadSeq(seqNo, NNS_SND_ARC_LOAD_SEQ, heap, FALSE, &seq) != 0) {
        NNSi_SndPlayerFreeSeqPlayer(seqPlayer);
        return FALSE;
    }

    NNSi_SndPlayerStartSeq(seqPlayer, (const u8 *)seq + seq->baseOffset, 0, bank);
    NNS_SndPlayerSetInitialVolume(handle, info->volume);
    NNS_SndPlayerSetChannelPriority(handle, info->channelPrio);
    NNS_SndPlayerSetSeqNo(handle, seqNo);
    return TRUE;
}
