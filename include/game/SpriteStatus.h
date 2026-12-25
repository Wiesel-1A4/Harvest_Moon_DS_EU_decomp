#ifndef GAME_SPRITESTATUS_H
#define GAME_SPRITESTATUS_H

#include "types.h"

/*
 * Status records behind the entity status accessor (SpriteRef, game/ListMenu.h,
 * src/harvest_sprite_020a0344.cpp); the entities 0x53..0xA6 are the Harvest Sprite workers
 * (SpriteWorker, game/SpriteWork.h), 0xA7..0xAE are also map entities (Entity0218b310,
 * game/FieldEntity.h).
 */

/*
 * Record of a Harvest Sprite (entity 0x53..0xA6) at GameData+0x5A54 (0xC bytes): read by the
 * entity status accessor (SpriteRef, src/harvest_sprite_020a0344.cpp) and the workers
 * (SpriteWorker, game/SpriteWork.h).
 */
struct SpriteRec {
    u8 rescued : 1;   /* 0x0 bit 0: sprite available (HSprite_IsRescued; set by HSprite_SetRescued / HSprite_SetRescuedFlags) */
    u8 bit1 : 1;      /* 0x0 bit 1 */
    u8 bit2 : 1;      /* 0x0 bit 2: shipped / found an item today (SpriteWork_WorkerJobHarvest/SpriteWork_WorkerJobFish/SpriteWork_WorkerInstantFish); cleared every day */
    u8 bit3 : 1;      /* 0x0 bit 3: HSprite_GetBit3; set by HSprite_SetRescuedFlags; cleared every day; while bit3 or bit4 is set, count5 restarts */
    u8 bit4 : 1;      /* 0x0 bit 4: HSprite_GetBit4; set by HSprite_SetRescued / HSprite_SetRescuedFlags (argument); cleared every day (SpriteWork_WorkerNewDay) */
    u8 count5 : 2;    /* 0x0 bits 5-6: days without bit3/bit4 (max 2); at 2 value2 drops by 1 (10%/day) */
    u8 bit7 : 1;      /* 0x0 bit 7: cleared every day; team 3 then calls SpriteWork_WorkerIdle, fixed speed/steps */
    u8 team;          /* 0x1: team 0..6 = kind of work (row of the u16[5] tables s_SpriteWork_WorkFrames/s_SpriteWork_OffscreenFrames);
                         teams 0..4 work with SpriteWork_WorkerJobProducts/dca04/dcf58/dd83c/ddd24 (SpriteWork_WorkerWork) */
    u8 value2;        /* 0x2: 0..255 */
    u8 value3;        /* 0x3: 0..255 */
    s16 unk4;         /* 0x4: countdown while bit7 is set (reset from s_SpriteWork_RestFrames[team][level]) */
    s16 unk6;         /* 0x6: countdown while bit7 is clear; s_SpriteWork_WorkFrames[team][level] (every day) */
    s16 unk8;         /* 0x8: s_SpriteWork_OffscreenFrames[team][level] (at the rescue; every day for teams 0/2); countdown */
    u8 workState;          /* 0xA: work state (0, 5, 0xA, 0xB, 0xC, 0x10, 0x12; SpriteWork_WorkerWork); on map 0x2D the spot index */
    s8 unkB;          /* 0xB: per-map value of team 4 (s_SpriteFishWater_Forest.. [slot / 2], SpriteWork_WorkerSetWorkSpot) */
};

/* Record of an entity 0xA7..0xAE at GameData+0x5E44 (4 bytes). */
struct StatusRecB {
    u32 flag0 : 1;   /* bit 0: HSprite_ExtraIsRescued; set by HSprite_ExtraSetRescued / HSprite_ExtraSetRescuedFlags */
    u32 flag1 : 1;   /* bit 1: HSprite_ExtraGetFlag1; set by HSprite_ExtraSetRescuedFlags */
    u32 flag2 : 1;   /* bit 2: HSprite_ExtraGetFlag2; set by HSprite_ExtraSetRescuedFlags (argument) */
    u32 unk0_3 : 5;
    u32 value : 8;   /* bits 8-15: 0..255 */
    u32 flag16 : 1;  /* bit 16: HSprite_ExtraGetFlag16; set by HSprite_ExtraSetRescuedFlags, cleared by HSprite_ExtraClearFlag16All */
    u32 unk0_17 : 15;
};

typedef char __check_SpriteRec_unkB[((unsigned long)&((SpriteRec *)0)->unkB == 0xB) ? 1 : -1];
typedef char __check_SpriteRec_size[(sizeof(SpriteRec) == 0xC) ? 1 : -1];
typedef char __check_StatusRecB_size[(sizeof(StatusRecB) == 4) ? 1 : -1];

#endif
