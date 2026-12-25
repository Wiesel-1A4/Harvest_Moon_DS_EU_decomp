// Sound: wrappers of the NitroSystem sound library (.bss 0x021C6728, incl. the 960 KiB sound heap).

#include "types.h"

/* NitroSystem sound handles (opaque here). */
struct NNSSndHandle {
    void *player;
};
struct NNSSndStrmHandle {
    void *player;
};
struct NNSSndArc {
    u8 data[0x90];
};

/* Sound module state (.bss 0x021C6728). */
struct SoundState {
    const void *strmInfo;        /* 0x00 */
    const void *strmPlayerInfo;  /* 0x04 */
    int unk8;                    /* 0x08 */
    int bgm;                     /* 0x0C: sequence on player 0 / stream playing (0x21 = default) */
    NNSSndStrmHandle strm;       /* 0x10 */
    int heapLevel;               /* 0x14: NNS_SndHeapSaveState level */
    void *heap;                  /* 0x18 */
    NNSSndHandle handles[16];    /* 0x1C */
    NNSSndArc arc;               /* 0x5C */
    u8 heapMem[0xf0000];         /* 0xEC */
};

extern "C" {

extern SoundState g_SoundState;
void NNS_SndSetMasterVolume(int volume);
void NNS_SndMain(void);
void NNS_SndInit(void);
void NNS_SndPlayerSetTrackPitch(NNSSndHandle *handle, u32 trackBitMask, int pitch);
void NNS_SndHandleInit(NNSSndHandle *handle);
void NNS_SndPlayerStopSeqAll(int fadeFrame);
void NNS_SndPlayerStopSeq(NNSSndHandle *handle, int fadeFrame);
void NNS_SndPlayerSetPlayableSeqCount(int playerNo, int seqCount);
const void *NNS_SndArcGetStrmPlayerInfo(int playerNo);
const void *NNS_SndArcGetPlayerInfo(int playerNo);
const void *NNS_SndArcGetStrmInfo(int strmNo);
void NNS_SndArcInit(NNSSndArc *arc, const char *filePath, void *heap, BOOL symbolLoadFlag);
void NNS_SndHeapLoadState(void *heap, int level);
int NNS_SndHeapSaveState(void *heap);
void *NNS_SndHeapCreate(void *startAddress, u32 size);
BOOL NNS_SndArcLoadWaveArc(int waveArcNo, void *heap);
BOOL NNS_SndArcLoadGroup(int groupNo, void *heap);
BOOL NNS_SndArcPlayerStartSeq(NNSSndHandle *handle, int seqNo);
BOOL NNS_SndArcPlayerSetup(void *heap);
void NNS_SndStrmHandleInit(NNSSndStrmHandle *handle);
void NNS_SndArcStrmMoveVolume(NNSSndStrmHandle *handle, int targetVolume, int frames);
void NNS_SndArcStrmStop(NNSSndStrmHandle *handle, int fadeFrame);
BOOL NNS_SndArcStrmStart(NNSSndStrmHandle *handle, int strmNo, u32 startOffset);
void NNS_SndArcStrmInit(int threadPrio, void *heap);

// 0x020c0760
void Sound_Init(void) {
    NNS_SndInit();
    g_SoundState.heap = NNS_SndHeapCreate(g_SoundState.heapMem, sizeof(g_SoundState.heapMem));
    g_SoundState.heapLevel = 0;
    g_SoundState.bgm = 0;
}

// 0x020c0794
void Sound_Main(void) {
    NNS_SndMain();
}

// 0x020c07a0
BOOL Sound_LoadArchive(const char *path) {
    NNS_SndArcInit(&g_SoundState.arc, path, g_SoundState.heap, FALSE);
    if (!NNS_SndArcPlayerSetup(g_SoundState.heap)) {
        return FALSE;
    }
    NNS_SndArcGetPlayerInfo(0);
    NNS_SndArcGetPlayerInfo(1);
    return TRUE;
}

// 0x020c07f0
void Sound_InitHandles(void) {
    for (int i = 0; i < 16; i++) {
        NNS_SndHandleInit(&g_SoundState.handles[i]);
    }
}

// 0x020c081c
void Sound_SetMasterVolume(int volume) {
    NNS_SndSetMasterVolume(volume);
}

// 0x020c0828
BOOL Sound_LoadWaveArc(int waveArc) {
    return NNS_SndArcLoadWaveArc(waveArc, g_SoundState.heap) ? TRUE : FALSE;
}

// 0x020c084c
BOOL Sound_LoadGroup(int group) {
    return NNS_SndArcLoadGroup(group, g_SoundState.heap) ? TRUE : FALSE;
}

// 0x020c0870
BOOL Sound_PlaySeq(int seq, int player) {
    if (player >= 16) {
        return FALSE;
    }
    if (player == 0) {
        g_SoundState.bgm = seq;
    }
    if (!NNS_SndArcPlayerStartSeq(&g_SoundState.handles[player], seq)) {
        return FALSE;
    }
    return TRUE;
}

// 0x020c08b8
void Sound_StopSeq(int fadeFrames, int player) {
    if (player >= 16) {
        return;
    }
    if (player == 0) {
        g_SoundState.bgm = 0;
    }
    NNS_SndPlayerStopSeq(&g_SoundState.handles[player], fadeFrames);
}

// 0x020c08f4
void Sound_StopAllSeqs(int fadeFrames) {
    NNS_SndPlayerStopSeqAll(fadeFrames);
}

// 0x020c0900
void Sound_SaveHeapState(void) {
    g_SoundState.heapLevel = NNS_SndHeapSaveState(g_SoundState.heap);
}

// 0x020c0920
void Sound_RestoreHeapState(void) {
    if ((u32)(g_SoundState.heapLevel + 1) > 1) {
        NNS_SndHeapLoadState(g_SoundState.heap, g_SoundState.heapLevel);
    }
}

// 0x020c0948
void Sound_LoadHeapState(int level) {
    if ((u32)(g_SoundState.heapLevel + 1) > 1) {
        NNS_SndHeapLoadState(g_SoundState.heap, level);
        g_SoundState.heapLevel = level;
    }
}

// 0x020c0980
void Sound_SetPlayableSeqCount(int player, int count) {
    NNS_SndPlayerSetPlayableSeqCount(player, count);
}

// 0x020c098c
void Sound_InitStreams(void) {
    NNS_SndArcStrmInit(0, g_SoundState.heap);
}

// 0x020c09a8
void Sound_InitStreamHandle(void) {
    NNS_SndStrmHandleInit(&g_SoundState.strm);
}

// 0x020c09bc
BOOL Sound_PlayStream(int strm) {
    NNS_SndArcStrmMoveVolume(&g_SoundState.strm, 0x7f, 0);
    g_SoundState.strmInfo = NNS_SndArcGetStrmInfo(0);
    g_SoundState.strmPlayerInfo = NNS_SndArcGetStrmPlayerInfo(0);
    if (strm == 0) {
        g_SoundState.bgm = 0x21;
    } else {
        g_SoundState.bgm = strm;
    }
    BOOL ok = NNS_SndArcStrmStart(&g_SoundState.strm, strm, 1);
    if (ok) {
        ok = g_SoundState.strm.player != NULL ? TRUE : FALSE;
        if (ok) {
            return ok;
        }
    }
    return ok;
}

// 0x020c0a40
void Sound_StopStream(int fadeFrames) {
    g_SoundState.bgm = 0;
    NNS_SndArcStrmStop(&g_SoundState.strm, fadeFrames);
}

// 0x020c0a68
void MusicPlayer_SetUnk8(int value) {
    g_SoundState.unk8 = value;
}

// 0x020c0a78
void Sound_SetTrackPitch(int player, int pitch) {
    NNS_SndPlayerSetTrackPitch(&g_SoundState.handles[player], 0xff, pitch);
}

// 0x020c0a98
int MusicPlayer_GetUnk8(void) {
    return g_SoundState.unk8;
}

// 0x020c0aa8
int Sound_GetBgm(void) {
    return g_SoundState.bgm;
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
struct DpBytes2621 { u8 b[2621]; };  /* byte table outside a char-array section */
struct DpBytes4463 { u8 b[4463]; };  /* byte table outside a char-array section */
struct DpBytes10727 { u8 b[10727]; };  /* byte table outside a char-array section */
struct DpBytes27070 { u8 b[27070]; };  /* byte table outside a char-array section */
struct DpBytes30348 { u8 b[30348]; };  /* byte table outside a char-array section */
struct DpBytes54795 { u8 b[54795]; };  /* byte table outside a char-array section */
struct DpBytes69059 { u8 b[69059]; };  /* byte table outside a char-array section */
struct DpBytes170247 { u8 b[170247]; };  /* byte table outside a char-array section */
extern "C" {
#pragma explicit_zero_data on
u32 g_SoundState[4];
u32 data_021c6738[3];
u32 data_021c6744[16];
u32 data_021c6784[36];
DpBytes170247 data_021c6814;
DpBytes10727 data_021f011b;
u16 data_021f2b02[27303];
u32 data_02200050[43];
u32 data_022000fc[3];
u32 data_02200108[12];
u32 data_02200138[10];
u16 data_02200160[71];
u16 data_022001ee[49];
u16 data_02200250[2393];
u16 data_02201502[32109];
DpBytes2621 data_02210fdc;
DpBytes54795 data_02211a19;
u32 data_0221f024[66685];
DpBytes69059 data_02260218;
DpBytes27070 data_02270fdb;
DpBytes30348 data_02277999;
DpBytes4463 data_0227f025;
u32 data_02280194[53];
u32 data_02280268[16];
u32 data_022802a8[55643];
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
