// mwcc: 2.0/base -lang c99
// Based on pret/pokediamond's NitroSDK decompilation
#include "nitro/SND_work.h"
#include "nitro/SND_alarm.h"
#include "nitro/SND_main.h"
#include "nitro/OS_cache.h"
#include "nitro/types.h"

extern struct SNDSharedWork *SNDi_SharedWork;

// 0x0213af70
u32 SND_GetPlayerStatus(void) {
    DC_InvalidateRange(&SNDi_SharedWork->playerStatus, 4);
    return SNDi_SharedWork->playerStatus;
}

// 0x0213af9c
//s16 SND_GetPlayerLocalVariable(u32 playerId, u32 var) {
//    DC_InvalidateRange(&SNDi_SharedWork->players[playerId].localVars[var], 2);
//    return SNDi_SharedWork->players[playerId].localVars[var];
//}
//
//s16 SND_GetPlayerLocalVariable(u32 var) {
//    DC_InvalidateRange(&SNDi_SharedWork->globalVars[var], 2);
//    return SNDi_SharedWork->globalVars[var];
//}
//
//BOOL SND_ReadChannelInfo(const SNDDriverInfo *driverInfo, s32 chnId, SNDChannelInfo *chnInfo) {
//    // T O D O, implement if it's actually used
//}
//
//BOOL SND_ReadPlayerInfo(const SNDDriverInfo *driverInfo, s32 playerId, SNDPlayerInfo *playerInfo) {
//    if (playerId < 0 || playerId >= SND_PLAYER_COUNT)
//        return FALSE;
//    SNDPlayer *player = &driverInfo->work.players[playerId];
//    playerInfo->trackBitMask = 0;
//    for (s32 i = 0; i < SND_TRACK_COUNT; i++) {
//        if (player->tracks[i] != SND_INVALID_TRACK_INDEX) {
//            playerInfo->trackBitMask |= (1 << i);
//        }
//    }
//    playerInfo->flags.active = player->flags.active;
//    playerInfo->flags.paused = player->flags.paused;
//    playerInfo->tempo = player->tempo;
//    playerInfo->volume = player->volume;
//    return TRUE;
//}
//
//
//BOOL SND_ReadTrackInfo(const SNDDriverInfo *driverInfo s32 playerId, s32 trackId, SNDTrackInfo *trackInfo) {
//    if (playerId < 0 || playerId >= SND_PLAYER_COUNT)
//        return FALSE;
//    if (trackId < 0 || trackId >= SND_TRACK_COUNT)
//        return FALSE;
//    SNDPlayer *player = &driverInfo->work.players[playerId];
//    if (player->tracks[trackId] == SND_INVALID_TRACK_INDEX)
//        return FALSE;
//    SNDTrack *track = &driverInfo->work.tracks[trackId];
//    trackInfo->program = track->program;
//    trackInfo->volume = track->volume;
//    trackInfo->expression = track->expression;
//    trackInfo->pitchBend = track->pitchBend;
//    trackInfo->bendRange = track->bendRange;
//    trackInfo->pan = track->pan + 0x40; // 0x40 == MIDI center pan
//    trackInfo->transpose = track->transpose;
//    trackInfo->chnCount = 0;
//
//    //#define LL_READ_PTR(ptr, basePtr, base) (ptr ? ((typeof(ptr))(s32)(ptr) - (s32)(basePtr) + (s32)&(base)) : NULL)
//    //for (SNDExChannel *exChn = LL_READ_PTR(track->channelLLHead, driverInfo->workPtr, driverInfo->work);
//    //        exChn != NULL; exChn = LL_READ_PTR(exChn->channelLLNext, driverInfo->workPtr, driverInfo->work))
//    //{
//    //    trackInfo->channel[trackInfo->chnCount] = exChn->id;
//    //    trackInfo->chnCount++;
//    //}
//    //#undef LL_READ_PTR
//
//    return TRUE;
//}

u32 SNDi_GetFinishedCommandTag(void) {
    DC_InvalidateRange(&SNDi_SharedWork->finishedCommandTag, 4);
    return SNDi_SharedWork->finishedCommandTag;
}

// 0x0213afc4
void SNDi_InitSharedWork(struct SNDSharedWork *sw) {
    sw->playerStatus = 0;
    sw->channelStatus = 0;
    sw->captureStatus = 0;
    sw->finishedCommandTag = 0;

    for (s32 i = 0; i < SND_PLAYER_COUNT; i++) {
        sw->players[i].tickCounter = 0;
        for (s32 j = 0; j < 16; j++) {
            sw->players[i].localVars[j] = -1;
        }
    }

    for (s32 i = 0; i < 16; i++) {
        sw->globalVars[i] = -1;
    }

    DC_FlushRange(sw, sizeof(*sw));
}

/* .bss of the TU, in address order [DP2]. */
struct SNDSharedWork *SNDi_SharedWork;
