// NitroSystem SND (reconstructed from the HMDS binary; layouts are what the code uses).
#ifndef NNSYS_SND_H
#define NNSYS_SND_H

#include "nitro/nitro.h"
#include "nitro/SPI_pm.h"
#include "nitro/FS_file.h"
#include "nitro/SND_main.h"
#include "nnsys/fnd.h"

struct SNDBankData;
struct SNDWaveArc;

// ---- fader.c
typedef struct NNSSndFader {
    int origin;
    int target;
    int counter;
    int frame;
} NNSSndFader;

void NNSi_SndFaderInit(NNSSndFader *fader);
void NNSi_SndFaderSet(NNSSndFader *fader, int target, int frame);
int NNSi_SndFaderGet(const NNSSndFader *fader);
void NNSi_SndFaderUpdate(NNSSndFader *fader);
BOOL NNSi_SndFaderIsFinished(const NNSSndFader *fader);

// ---- heap.c
typedef void (*NNSSndHeapDisposeCallback)(void *mem, u32 size, u32 data1, u32 data2);

typedef struct NNSSndHeap {
    NNSFndHeapHandle handle;
    NNSFndList sectionList;
} NNSSndHeap;

typedef NNSSndHeap *NNSSndHeapHandle;

#define NNS_SND_HEAP_INVALID_HANDLE NULL

NNSSndHeapHandle NNS_SndHeapCreate(void *startAddress, u32 size);
void NNS_SndHeapDestroy(NNSSndHeapHandle heap);
void NNS_SndHeapClear(NNSSndHeapHandle heap);
void *NNS_SndHeapAlloc(NNSSndHeapHandle heap, u32 size, NNSSndHeapDisposeCallback callback, u32 data1, u32 data2);
int NNS_SndHeapSaveState(NNSSndHeapHandle heap);
void NNS_SndHeapLoadState(NNSSndHeapHandle heap, int level);

// ---- stream.c
typedef enum NNSSndStrmFormat {
    NNS_SND_STRM_FORMAT_PCM8 = 0,
    NNS_SND_STRM_FORMAT_PCM16 = 1
} NNSSndStrmFormat;

typedef enum NNSSndStrmCallbackStatus {
    NNS_SND_STRM_CALLBACK_SETUP = 0,
    NNS_SND_STRM_CALLBACK_INTERVAL = 1
} NNSSndStrmCallbackStatus;

typedef void (*NNSSndStrmCallback)(NNSSndStrmCallbackStatus status, int numChannels, void *buffer[], u32 len,
                                   NNSSndStrmFormat format, void *arg);

typedef struct NNSSndStrm {
    NNSFndLink link;                      // 0x00
    PMSleepCallbackInfo preSleepInfo;     // 0x08
    PMSleepCallbackInfo postSleepInfo;    // 0x14
    NNSSndStrmFormat format;              // 0x20
    BOOL active : 1;                      // 0x24
    BOOL started : 1;
    u32 bufSize;                          // 0x28
    int bufPage;                          // 0x2c
    NNSSndStrmCallback callback;          // 0x30
    void *arg;                            // 0x34
    int curBufPage;                       // 0x38
    int volume;                           // 0x3c
    int alarmNo;                          // 0x40
    u32 chBitMask;                        // 0x44
    int chNum;                            // 0x48
    u8 chNoList[16];                      // 0x4c
} NNSSndStrm;

void NNS_SndStrmInit(NNSSndStrm *stream);
BOOL NNS_SndStrmAllocChannel(NNSSndStrm *stream, int chNum, const u8 chNoList[]);
void NNS_SndStrmFreeChannel(NNSSndStrm *stream);
BOOL NNS_SndStrmSetup(NNSSndStrm *stream, NNSSndStrmFormat format, void *buffer, u32 bufSize, int timer,
                      int interval, NNSSndStrmCallback callback, void *arg);
void NNS_SndStrmStart(NNSSndStrm *stream);
void NNS_SndStrmStop(NNSSndStrm *stream);
void NNS_SndStrmSetVolume(NNSSndStrm *stream, int volume);
void NNS_SndStrmSetChannelPan(NNSSndStrm *stream, int chIndex, int pan);

// ---- sndarc.c
typedef struct NNSSndArcHeader {
    struct SNDBinaryFileHeader fileHeader;
    u32 symbolDataOffset;
    u32 symbolDataSize;
    u32 infoOffset;
    u32 infoSize;
    u32 fatOffset;
    u32 fatSize;
    u32 fileImageOffset;
    u32 fileImageSize;
} NNSSndArcHeader;

typedef struct NNSSndArcFileInfo {
    u32 offset;
    u32 size;
    void *mem;
    u32 reserved;
} NNSSndArcFileInfo;

typedef struct NNSSndArcFat {
    struct SNDBinaryBlockHeader blockHeader;
    u32 count;
    NNSSndArcFileInfo files[0];
} NNSSndArcFat;

typedef struct NNSSndArcOffsetTable {
    u32 count;
    u32 offset[0];
} NNSSndArcOffsetTable;

typedef struct NNSSndArcInfo {
    struct SNDBinaryBlockHeader blockHeader;
    u32 seqOffset;
    u32 seqArcOffset;
    u32 bankOffset;
    u32 waveArcOffset;
    u32 playerOffset;
    u32 groupOffset;
    u32 strmPlayerOffset;
    u32 strmOffset;
} NNSSndArcInfo;

typedef struct NNSSndArc {
    NNSSndArcHeader header;  // 0x00
    BOOL file_open;          // 0x30
    FSFile file;             // 0x34
    FSFileID fileId;         // 0x7c
    NNSSndArcFat *fat;       // 0x84
    void *symbol;            // 0x88
    NNSSndArcInfo *info;     // 0x8c
} NNSSndArc;

typedef struct NNSSndArcSeqInfo NNSSndArcSeqInfo;
typedef struct NNSSndArcSeqArcInfo NNSSndArcSeqArcInfo;
typedef struct NNSSndArcBankInfo NNSSndArcBankInfo;
typedef struct NNSSndArcWaveArcInfo NNSSndArcWaveArcInfo;
typedef struct NNSSndArcStrmInfo NNSSndArcStrmInfo;
typedef struct NNSSndArcPlayerInfo NNSSndArcPlayerInfo;
typedef struct NNSSndArcStrmPlayerInfo NNSSndArcStrmPlayerInfo;
typedef struct NNSSndArcGroupInfo NNSSndArcGroupInfo;

void NNS_SndArcInit(NNSSndArc *arc, const char *filePath, NNSSndHeapHandle heap, BOOL symbolLoadFlag);
BOOL NNS_SndArcSetup(NNSSndArc *arc, NNSSndHeapHandle heap, BOOL symbolLoadFlag);
NNSSndArc *NNS_SndArcSetCurrent(NNSSndArc *arc);
NNSSndArc *NNS_SndArcGetCurrent(void);
const NNSSndArcSeqInfo *NNS_SndArcGetSeqInfo(int seqNo);
const NNSSndArcSeqArcInfo *NNS_SndArcGetSeqArcInfo(int seqArcNo);
const NNSSndArcBankInfo *NNS_SndArcGetBankInfo(int bankNo);
const NNSSndArcWaveArcInfo *NNS_SndArcGetWaveArcInfo(int waveArcNo);
const NNSSndArcStrmInfo *NNS_SndArcGetStrmInfo(int strmNo);
const NNSSndArcPlayerInfo *NNS_SndArcGetPlayerInfo(int playerNo);
const NNSSndArcStrmPlayerInfo *NNS_SndArcGetStrmPlayerInfo(int playerNo);
const NNSSndArcGroupInfo *NNS_SndArcGetGroupInfo(int groupNo);
u32 NNS_SndArcGetFileOffset(u32 fileId);
u32 NNS_SndArcGetFileSize(u32 fileId);
s32 NNS_SndArcReadFile(u32 fileId, void *buffer, s32 size, s32 offset);
void NNS_SndArcGetFileID(FSFileID *fileId);
const void *NNS_SndArcGetFileAddress(u32 fileId);
void NNS_SndArcSetFileAddress(u32 fileId, const void *address);

// ---- main.c
void NNS_SndInit(void);
void NNS_SndMain(void);
void NNS_SndSetMasterVolume(int volume);

// ---- resource_mgr.c
void NNSi_SndInitResourceMgr(void);
BOOL NNS_SndLockChannel(u32 chBitFlag);
void NNS_SndUnlockChannel(u32 chBitFlag);
void NNS_SndUnlockCapture(u32 capBitFlag);
int NNS_SndAllocAlarm(void);
void NNS_SndFreeAlarm(int alarmNo);

// ---- capture.c
void NNSi_SndCaptureInit(void);
void NNSi_SndCaptureMain(void);
void NNSi_SndCaptureStop(void);
void NNSi_SndCaptureBeginSleep(void);
void NNSi_SndCaptureEndSleep(void);

// ---- player.c
typedef struct NNSSndSeqPlayer NNSSndSeqPlayer;

typedef struct NNSSndHandle {
    NNSSndSeqPlayer *player;
} NNSSndHandle;

void NNSi_SndPlayerInit(void);
void NNSi_SndPlayerMain(void);
NNSSndSeqPlayer *NNSi_SndPlayerAllocSeqPlayer(NNSSndHandle *handle, int playerNo, int prio);
void NNSi_SndPlayerFreeSeqPlayer(NNSSndSeqPlayer *seqPlayer);
NNSSndHeapHandle NNSi_SndPlayerAllocHeap(int playerNo, NNSSndSeqPlayer *seqPlayer);
void NNSi_SndPlayerStartSeq(NNSSndSeqPlayer *seqPlayer, const void *seqBase, u32 seqOffset,
                            const struct SNDBankData *bankData);
void NNSi_SndPlayerStopSeq(NNSSndSeqPlayer *seqPlayer, int fadeFrame);
void NNS_SndPlayerSetPlayableSeqCount(int playerNo, int seqCount);
void NNS_SndPlayerSetAllocatableChannel(int playerNo, u32 chBitFlag);
BOOL NNS_SndPlayerCreateHeap(int playerNo, NNSSndHeapHandle heap, u32 size);
void NNS_SndPlayerStopSeq(NNSSndHandle *handle, int fadeFrame);
void NNS_SndPlayerStopSeqAll(int fadeFrame);
void NNS_SndHandleInit(NNSSndHandle *handle);
void NNS_SndHandleReleaseSeq(NNSSndHandle *handle);
void NNS_SndPlayerSetInitialVolume(NNSSndHandle *handle, int volume);
void NNS_SndPlayerSetChannelPriority(NNSSndHandle *handle, int prio);
void NNS_SndPlayerSetTrackPitch(NNSSndHandle *handle, u32 trackBitMask, int pitch);
void NNS_SndPlayerSetSeqNo(NNSSndHandle *handle, int seqNo);

// ---- sndarc_loader.c
typedef struct NNSSndSeqData {
    struct SNDBinaryFileHeader fileHeader;
    struct SNDBinaryBlockHeader blockHeader;
    u32 baseOffset;
} NNSSndSeqData;

#define NNS_SND_ARC_LOAD_SEQ (1 << 0)
#define NNS_SND_ARC_LOAD_BANK (1 << 1)
#define NNS_SND_ARC_LOAD_WAVE (1 << 2)

int NNSi_SndArcLoadSeq(int seqNo, u32 loadFlag, NNSSndHeapHandle heap, BOOL bSetAddr, const NNSSndSeqData **pData);
int NNSi_SndArcLoadBank(int bankNo, u32 loadFlag, NNSSndHeapHandle heap, BOOL bSetAddr,
                        const struct SNDBankData **pData);
BOOL NNS_SndArcLoadGroup(int groupNo, NNSSndHeapHandle heap);
BOOL NNS_SndArcLoadWaveArc(int waveArcNo, NNSSndHeapHandle heap);

int NNSi_SndArcLoadSeqArc(int seqArcNo, u32 loadFlag, NNSSndHeapHandle heap, BOOL bSetAddr, const void **pData);
int NNSi_SndArcLoadWaveArc(int waveArcNo, u32 loadFlag, NNSSndHeapHandle heap, BOOL bSetAddr,
                           struct SNDWaveArc **pData);
int NNSi_SndArcLoadGroup(int groupNo, NNSSndHeapHandle heap);
void *NNSi_SndArcLoadFile(u32 fileId, NNSSndHeapDisposeCallback callback, u32 data1, u32 data2,
                          NNSSndHeapHandle heap);

struct NNSSndArcSeqArcInfo {
    u32 fileId;
};

struct NNSSndArcBankInfo {
    u32 fileId;
    u16 waveArcNo[4];
};

struct NNSSndArcWaveArcInfo {
    u32 fileId : 24;
    u32 flags : 8;
};

#define NNS_SND_ARC_WAVEARC_SINGLE_LOAD (1 << 0)

typedef struct NNSSndArcGroupItem {
    u8 type;
    u8 loadFlag;
    u16 padding;
    u32 index;
} NNSSndArcGroupItem;

struct NNSSndArcGroupInfo {
    u32 count;
    NNSSndArcGroupItem item[0];
};

// ---- sndarc_player.c
struct NNSSndArcSeqInfo {
    u32 fileId;
    u16 bankNo;
    u8 volume;
    u8 channelPrio;
    u8 playerPrio;
    u8 playerNo;
    u16 reserved;
};

struct NNSSndArcPlayerInfo {
    u8 seqMax;
    u8 padding;
    u16 allocChBitFlag;
    u32 heapSize;
};

BOOL NNS_SndArcPlayerSetup(NNSSndHeapHandle heap);
BOOL NNS_SndArcPlayerStartSeq(NNSSndHandle *handle, int seqNo);

// ---- sndarc_stream.c
struct NNSSndArcStrmInfo {
    u32 fileId;
    u8 volume;
    u8 playerPrio;
    u8 playerNo;
    u8 flags;  // bit 0: play as stereo
};

struct NNSSndArcStrmPlayerInfo {
    u8 numChannels;
    u8 chNoList[1];
};

struct NNSSndArcStrmPlayer;

typedef struct NNSSndStrmHandle {
    struct NNSSndArcStrmPlayer *player;
} NNSSndStrmHandle;

typedef enum NNSSndArcStrmCallbackStatus {
    NNS_SND_ARC_STRM_CALLBACK_DATA_END = 0
} NNSSndArcStrmCallbackStatus;

typedef struct NNSSndArcStrmCallbackInfo {
    int playerNo;
    int strmNo;
} NNSSndArcStrmCallbackInfo;

typedef struct NNSSndArcStrmCallbackParam {
    int strmNo;
    u32 offset;
} NNSSndArcStrmCallbackParam;

typedef BOOL (*NNSSndArcStrmCallback)(NNSSndArcStrmCallbackStatus status, const NNSSndArcStrmCallbackInfo *info,
                                      NNSSndArcStrmCallbackParam *param, void *arg);
typedef void (*NNSSndArcStrmDataCallback)(NNSSndStrmCallbackStatus status, int numChannels, void *buffer[],
                                          u32 len, NNSSndStrmFormat format, void *arg);

void NNS_SndArcStrmInit(u32 threadPrio, NNSSndHeapHandle heap);
BOOL NNS_SndArcStrmSetupPlayer(NNSSndHeapHandle heap);
BOOL NNS_SndArcStrmPrepare(NNSSndStrmHandle *handle, int strmNo, u32 offset);
void NNS_SndArcStrmStartPrepared(NNSSndStrmHandle *handle);
BOOL NNS_SndArcStrmStart(NNSSndStrmHandle *handle, int strmNo, u32 offset);
void NNS_SndArcStrmStop(NNSSndStrmHandle *handle, int fadeFrame);
void NNS_SndArcStrmMoveVolume(NNSSndStrmHandle *handle, int targetVolume, int frames);
void NNS_SndStrmHandleInit(NNSSndStrmHandle *handle);
void NNS_SndStrmHandleRelease(NNSSndStrmHandle *handle);
void NNSi_SndArcStrmMain(void);

#endif  // NNSYS_SND_H

