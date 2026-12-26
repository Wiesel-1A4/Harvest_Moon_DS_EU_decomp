#ifndef GAME_PLAYER_H
#define GAME_PLAYER_H

#include "types.h"
#include "game/GameData.h"
#include "game/human_npc.h"
#include "game/map.h"
#include "game/ScriptVM.h"
#include "game/Fishing.h"

/*
 * The player character (the boy, entity id 0; src/player_020fe49c.cpp). One instance lives in
 * the in-game scene at +0x5C4 (constructor Player_Init(self, scene), called by FieldScene_Construct;
 * reset Player_Reset when a map is entered; FieldScene_GetEntity(scene, 0)). Vtable vtbl_Player =
 * {D1 Player_Destroy, D0 Player_Delete, vfunc08 Player_Update (update: input, actions, tools),
 * vfunc0C Player_Animate (animate: Player_UpdateAction, the action step driven by the animation), vfunc10 Player_Draw
 * (draw), MovingEntity_ShowIcon, MovingEntity_HideIcon}. Graphics come from /chara/boy.bin
 * (src/boy_02127784.cpp). The sub-objects at 0x70, 0x98, 0xF0, 0x108, 0x340 and 0x370 are handled
 * by the functions of src/player_0210e904.cpp, the action / event helpers are in src/player_*.cpp
 * (0x0210E8B4..0x02117154).
 */

struct StateMachine;
class Player;

/* The player block of GameData (GameData+0x0C, Player::data = scene+0x7A0). */
struct PlayerData {
    u8 birthday;        /* 0x00 (GameData+0x0C) */
    u8 stamina;         /* 0x01 (+0x0D): 0 = exhausted */
    u8 maxStamina;      /* 0x02 (+0x0E): 100, H. Goddess Pendant 70..250 */
    u8 fatigue;         /* 0x03 (+0x0F): == maxFatigue: the player collapses (script 0x270) */
    u32 money;          /* 0x04 (+0x10) */
    u32 medals;         /* 0x08 (+0x14) */
    Item item18;        /* 0x0C (+0x18): equipped tool (Player_GetTool; Player_LoadToolAnims) */
    Item held;          /* 0x10 (+0x1C): item carried over the head / in hand (id -1 = none) */
    Item accessory;     /* 0x14 (+0x20): worn accessory (0x126 Pedometer .. 0x136 Time Ring; Player_ApplyAccessory) */
    int unk18;          /* 0x18 (+0x24): -1 = none */
    u8 item18Set : 1;   /* 0x1C (+0x28) bit 0 */
    u8 heldSet : 1;     /* 0x1C bit 1 */
    u8 accessorySet : 1; /* 0x1C bit 2 */
    u8 unk1C_3 : 5;
    u8 maxFatigue;      /* 0x1D (+0x29): 100, Kappa Pendant 70..250 */
};

/* The in-game (field) scene as seen by the player (only the parts used here). */
struct PlayerScene {
    u8 unk0[8];
    ScriptRunner runner;  /* 0x008 */
    u8 unk38C[0x38FA - 0x38C];
    u16 clockStepsPerFrame;          /* 0x38FA: 1, Time Ring: 2 / 0 (HumanNpcScene) */
    u16 unk38FC;          /* 0x38FC */
};

/* The field map as returned by FieldScene_GetMap(scene, 1) (only the size). */
struct FieldMapSize {
    u8 unk0[0x14];
    u16 width;          /* 0x14: in 8x8 tiles */
    u16 height;         /* 0x16 */
};

/*
 * Sprite drawn as a single OAM entry (mode 1 of SpriteMgr_Add; 0x18 bytes, MapSprite_SetItemIconOam):
 * MapSprite's position and flags with a MapSpriteOam in place of the cell animation.
 */
struct OamSprite {
    s32 x;              /* 0x00: 24.8 */
    s32 y;              /* 0x04 */
    int height;         /* 0x08: MapSprite::unk8 */
    u8 priority;        /* 0x0C */
    u8 unkD;            /* 0x0D */
    u8 flags;           /* 0x0E: bit 0 visible; 1 at construction */
    u8 unkF;            /* 0x0F */
    MapSpriteOam oam;   /* 0x10 */

    MapSprite *Sprite() { return (MapSprite *)this; }
};

/* Up/down bobbing of a carried object (two independent phases: kinds 0x24 and 0x22). */
struct CarryBob {
    u8 unk0;            /* 0x0 */
    u8 unk1;            /* 0x1 */
    s8 timerA;          /* 0x2: kind 0x24, 0..11 */
    s8 timerB;          /* 0x3: kind 0x22, 0..8 */
    s8 dirA;            /* 0x4: +1 / -1 */
    s8 dirB;            /* 0x5 */

    void Reset() {
        unk0 = 0;
        unk1 = 0;
        timerA = 0;
        dirA = -1;
        timerB = 0;
        dirB = -1;
    }
};

/* Player+0x70 (0x28 bytes): item icon, shown while PlayerData::item18 is set (Player_ShowToolIcon). */
struct PlayerItemIcon {
    Item *item;         /* 0x00 */
    OamSprite icon;     /* 0x04 */
    u8 unk1C[8];
    Player *owner;      /* 0x24 */
};

/* Player+0x98 (0x58 bytes): item held over the head (init Player_InitHeldItem, set Player_HoldItem). */
struct PlayerHeldItem {
    Item *item;         /* 0x00: NULL = none */
    OamSprite icon;     /* 0x04 */
    CarryBob bob;       /* 0x1C */
    u8 unk22[2];
    int speed;          /* 0x24: height speed while lifted (Player_LiftHeldItem) */
    MapSprite sprite;   /* 0x28: anim at 0x38 */
    Player *owner;      /* 0x54 */
};

/* Player+0xF0 (0x18 bytes): entity carried over the head (Player_InitCarry / Player_StartCarry). */
struct PlayerCarry {
    int unk0;           /* 0x00 */
    PlayerScene *scene; /* 0x04 */
    Entity *entity;     /* 0x08 */
    CarryBob bob;       /* 0x0C */
    u8 unk12[2];
    int throwZSpeed;          /* 0x14: height speed while thrown */
};

/* GameData::unkFBC (0x14 bytes): the item container of Player108 (items in GameData::items0B3C). */
struct GameDataFBC {
    u32 count;          /* 0x00: items in GameData::items0B3C (max 30) */
    int map;            /* 0x04: map it was put down on */
    u16 mineId;           /* 0x08: Mine_GetId() on the maps 0x3A..0x40 */
    u16 mineFloor;           /* 0x0A: Mine_GetFloor() there */
    s32 x;              /* 0x0C */
    s32 y;              /* 0x10 */
};

/* GameData::unk8E40 (0x18 bytes): the ball (item 0x187) lying on a map, see Player340. */
struct GameData8E40 {
    int map;            /* 0x00: entityPos[0].map when put down */
    u16 unk4;           /* 0x04 */
    u16 state;          /* 0x06: 0 / 2 / 3 */
    u16 mineId;           /* 0x08: Mine_GetId() on the maps 0x3A..0x40 */
    u16 mineFloor;           /* 0x0A: Mine_GetFloor() there */
    int unkC;           /* 0x0C */
    s32 x;              /* 0x10: -1 = none */
    s32 y;              /* 0x14 */
};

extern "C" GameData *g_GameData;
inline GameDataFBC *GameData_FBC() { return (GameDataFBC *)g_GameData->unkFBC; }
inline GameData8E40 *GameData_8E40() { return (GameData8E40 *)g_GameData->unk8E40; }

/* Player+0x108 (Player_InitBasket / Player_UpdateBasket). */
struct Player108 {
    MapSprite sprite;           /* 0x00 */
    ItemArray<30> items;        /* 0x2C: copy of GameData::items0B3C; vtable vtbl_ItemArray30 */
    GameDataFBC fbc;            /* 0xA8 */
    u8 spriteLayer;                   /* 0xBC: layer of the sprite */
    u8 unkBD;                   /* 0xBD */
    u8 unkBE;                   /* 0xBE */
    u8 unkBF;
    f32 scaleX;                  /* 0xC0 */
    f32 scaleY;                  /* 0xC4 */
    s32 putDownY;                  /* 0xC8: y when put down (Player_StartBasketBounce) */
};

/* Player+0x340 (0x30 bytes): sprite of the ball in GameData::unk8E40 (Player340_InitSprite). */
struct Player340 {
    MapSprite sprite;           /* 0x00 */
    int map;                    /* 0x2C */
};

class Player : public MovingEntity {
public:
    PlayerItemIcon itemIcon;    /* 0x070 */
    PlayerHeldItem held;        /* 0x098 */
    PlayerCarry carry;          /* 0x0F0 */
    Player108 unk108;           /* 0x108 */
    u8 unk1D4[4];
    int warp;                 /* 0x1D8 */
    PlayerData *data;           /* 0x1DC: GameData+0x0C */
    PlayerScene *scene;         /* 0x1E0 */
    u8 unk1E4[8];               /* 0x1E4 */
    void *unk1EC;               /* 0x1EC */
    u8 unk1F0[4];
    void *mineCreatures;               /* 0x1F4 */
    void *spriteWork;               /* 0x1F8: pet list? (SpriteWork_TryTalkTo) */
    void *humanNpcList;               /* 0x1FC: human NPC list (HumanNpcList_HaltNpc) */
    u8 *unk200;                 /* 0x200 */
    Map *map;                   /* 0x204 */
    u8 unk208[4];               /* 0x208 */
    StateMachine *sm;           /* 0x20C */
    u8 unk210[0x38];            /* 0x210 */
    Fishing fishing;            /* 0x248: Fishing_Init(obj, map), update Fishing_Animate, draw Fishing_Draw */
    u8 rucksackView[0xC];             /* 0x2D8: rucksack view (RucksackViewObj, RucksackView_Construct / _ZN18ScopedRucksackViewD1Ev) */
    u8 toolState[0x28];            /* 0x2E4 */
    MapShake shake30C;          /* 0x30C */
    u8 unk310[4];               /* 0x310 */
    MapShake shake314;          /* 0x314: MapShake_Update(shake, map) every frame */
    int warpMap;                 /* 0x318 */
    u8 unk31C;                  /* 0x31C */
    union {
        u8 flags31D[0x20];        /* 0x31D: flags, all cleared by Player_Reset */
        struct {
            u8 unk31D_0[6];
            u8 unk323;          /* 0x323 */
            u8 unk324;
            u8 unk325;          /* 0x325 */
            u8 unk326[5];
            u8 pending32B;      /* 0x32B: events to check, set elsewhere, handled by PlayerEvent_CheckPending */
            u8 unk32C[2];
            u8 pending32E;      /* 0x32E */
            u8 pending32F;      /* 0x32F */
            u8 pending330;      /* 0x330 */
            u8 pending331;      /* 0x331 */
            u8 pending332;      /* 0x332 */
            u8 pending333;      /* 0x333 */
            u8 pending334;      /* 0x334 */
            u8 unk335;          /* 0x335 */
            u8 unk336;          /* 0x336 */
            u8 unk337[6];
        };
    };
    u8 unk33D;                  /* 0x33D */
    u8 unk33E[2];
    Player340 unk340;           /* 0x340 */
    MapSprite sprites370[16];   /* 0x370: effect sprites (Player_InitEffects / Player_UpdateEffects) */
    int zVelocity;                 /* 0x630 */
    u8 unk634;                  /* 0x634 */
    u8 script365Due;                  /* 0x635: script 0x365 due (Player_FinishThrow) */
    u16 anim6Frames;                 /* 0x636: frames of anim 6 (Player_Update action 4) */
    u8 unk638;                  /* 0x638 */
    u8 unk639;                  /* 0x639 */
    s8 troughSlot;                  /* 0x63A */
    u8 unk63B;                  /* 0x63B */
    s8 unk63C;                  /* 0x63C */
    s8 unk63D;                  /* 0x63D */
    s8 litterPenaltyDue;                  /* 0x63E: set: the friendship penalty of Player_ApplyLitterPenalty is due */
    u8 unk63F;                  /* 0x63F */
    u8 lastFatigue;             /* 0x640: PlayerData::fatigue at the last check (Player_CheckFatigueLevel) */
    s8 riding;                  /* 0x641: 1 while riding / carrying a pet (entity ridingEntity) */
    s16 ridingEntity;                 /* 0x642: entity id (0x34..0x36) */
    u8 lastStamina;             /* 0x644: PlayerData::stamina at the last check (Player_CheckStaminaLevel) */
    u8 action;                  /* 0x645: current action (Player_SetAction sets it) */
    u8 unk646;                  /* 0x646 */
    u8 prevAction;                  /* 0x647: previous action */
    u8 unk648[8];
    int loadedAnim;                 /* 0x650: boy.bin animation loaded into slot 0x14/0x2C */
    u8 unk654;                  /* 0x654 */
    u8 unk655;                  /* 0x655 */
    u8 unk656;                  /* 0x656 */
    u8 unk657;                  /* 0x657 */
    s16 unk658;                 /* 0x658 */
    u8 unk65A;                  /* 0x65A */
    u8 unk65B;
    u16 unk65C;                 /* 0x65C */
    u16 unk65E;                 /* 0x65E */
    u8 unk660;                  /* 0x660 */
    u8 unk661[3];
    int unk664;                 /* 0x664 */
    int unk668;                 /* 0x668 */
    u8 unk66C;                  /* 0x66C */
    u8 unk66D[0x17];
    u16 drawLayer;                 /* 0x684: draw layer (3 after a reset) */
    u16 idleFrames;                 /* 0x686: idle frames (Player_Update: anim 0x29 after 900) */
    int unk688;                 /* 0x688 */
    int unk68C;                 /* 0x68C */
    s16 unk690;                 /* 0x690 */
    s16 unk692;                 /* 0x692 */
    s16 unk694;                 /* 0x694 */
    s16 unk696;                 /* 0x696 */
    s16 staminaKind;                 /* 0x698 */
    s16 fatigueKind;                 /* 0x69A */
    int unk69C;                 /* 0x69C */
    int unk6A0;                 /* 0x6A0 */
    int unk6A4;                 /* 0x6A4 */
    u8 unk6A8[2];
    s16 lastKeys;                 /* 0x6AA */
    u8 unk6AC[4];
    int animalId;                 /* 0x6B0 */
    int unk6B4;                 /* 0x6B4 */
    int unk6B8;                 /* 0x6B8 */
    int unk6BC;                 /* 0x6BC */
    s8 unk6C0;                  /* 0x6C0 */
};

#define PL_ASSERT_OFFSET(type, field, off) \
    typedef char __check_##type##_##field[((unsigned long)&((type *)0)->field == (off)) ? 1 : -1]
#define PL_ASSERT_SIZE(type, size) \
    typedef char __check_size_##type[(sizeof(type) == (size)) ? 1 : -1]

PL_ASSERT_OFFSET(PlayerData, item18, 0x0C);
PL_ASSERT_OFFSET(PlayerData, held, 0x10);
PL_ASSERT_OFFSET(PlayerData, accessory, 0x14);
PL_ASSERT_OFFSET(PlayerData, unk18, 0x18);
PL_ASSERT_OFFSET(PlayerData, maxFatigue, 0x1D);
PL_ASSERT_OFFSET(PlayerScene, runner, 0x8);
PL_ASSERT_OFFSET(PlayerScene, unk38FC, 0x38FC);
PL_ASSERT_SIZE(OamSprite, 0x18);
PL_ASSERT_OFFSET(PlayerItemIcon, owner, 0x24);
PL_ASSERT_OFFSET(PlayerHeldItem, bob, 0x1C);
PL_ASSERT_OFFSET(PlayerHeldItem, sprite, 0x28);
PL_ASSERT_OFFSET(PlayerHeldItem, owner, 0x54);
PL_ASSERT_OFFSET(PlayerCarry, bob, 0x0C);
PL_ASSERT_OFFSET(PlayerCarry, throwZSpeed, 0x14);
PL_ASSERT_OFFSET(Player108, items, 0x2C);
PL_ASSERT_OFFSET(Player108, fbc, 0xA8);
PL_ASSERT_OFFSET(Player108, spriteLayer, 0xBC);
PL_ASSERT_OFFSET(Player108, scaleY, 0xC4);
PL_ASSERT_OFFSET(Player, itemIcon, 0x70);
PL_ASSERT_OFFSET(Player, held, 0x98);
PL_ASSERT_OFFSET(Player, carry, 0xF0);
PL_ASSERT_OFFSET(Player, unk108, 0x108);
PL_ASSERT_OFFSET(Player, warp, 0x1D8);
PL_ASSERT_OFFSET(Player, data, 0x1DC);
PL_ASSERT_OFFSET(Player, mineCreatures, 0x1F4);
PL_ASSERT_OFFSET(Player, unk200, 0x200);
PL_ASSERT_OFFSET(Player, map, 0x204);
PL_ASSERT_OFFSET(Player, sm, 0x20C);
PL_ASSERT_OFFSET(Player, fishing, 0x248);
PL_ASSERT_OFFSET(Player, rucksackView, 0x2D8);
PL_ASSERT_OFFSET(Player, shake314, 0x314);
PL_ASSERT_OFFSET(Player, warpMap, 0x318);
PL_ASSERT_OFFSET(Player, unk323, 0x323);
PL_ASSERT_OFFSET(Player, unk325, 0x325);
PL_ASSERT_OFFSET(Player, pending32B, 0x32B);
PL_ASSERT_OFFSET(Player, pending334, 0x334);
PL_ASSERT_OFFSET(Player, unk336, 0x336);
PL_ASSERT_OFFSET(Player, unk33D, 0x33D);
PL_ASSERT_OFFSET(Player, unk340, 0x340);
PL_ASSERT_OFFSET(Player, sprites370, 0x370);
PL_ASSERT_OFFSET(Player, zVelocity, 0x630);
PL_ASSERT_OFFSET(Player, script365Due, 0x635);
PL_ASSERT_OFFSET(Player, unk63D, 0x63D);
PL_ASSERT_OFFSET(Player, lastFatigue, 0x640);
PL_ASSERT_OFFSET(Player, action, 0x645);
PL_ASSERT_OFFSET(Player, loadedAnim, 0x650);
PL_ASSERT_OFFSET(Player, unk657, 0x657);
PL_ASSERT_OFFSET(Player, unk65C, 0x65C);
PL_ASSERT_OFFSET(Player, unk664, 0x664);
PL_ASSERT_OFFSET(Player, drawLayer, 0x684);
PL_ASSERT_OFFSET(Player, unk688, 0x688);
PL_ASSERT_OFFSET(Player, unk690, 0x690);
PL_ASSERT_OFFSET(Player, fatigueKind, 0x69A);
PL_ASSERT_OFFSET(Player, lastKeys, 0x6AA);
PL_ASSERT_OFFSET(Player, unk6B8, 0x6B8);
PL_ASSERT_OFFSET(Player, unk6C0, 0x6C0);
PL_ASSERT_SIZE(Player, 0x6C4);

#endif
