#ifndef GAME_FIELDSCENE_H
#define GAME_FIELDSCENE_H

#include "types.h"
#include "game/Player.h"
#include "game/StateMachine.h"
#include "game/CartWatch.h"
#include "game/Mover.h"

/*
 * The field scene (scene 2 of the scene manager SceneManager_CreateScene, 0x3904 = SCENE_BUFFER_SIZE bytes,
 * src/field_scene_02117154.cpp). Multiple inheritance: Scene at +0 (vtable _ZTVN2vt10FieldSceneE+0x8 =
 * {D1 _ZN2vt10FieldSceneD1Ev, D0 _ZN2vt10FieldSceneD0Ev, vfunc08 _ZN2vt10FieldScene7vfunc08Ev (update), vfunc0C _ZN2vt10FieldScene7vfunc0CEv
 * (after VBlank), vfunc10 _ZN2vt10FieldScene7vfunc10Ev, OnLoad _ZN2vt10FieldScene6OnLoadEv, OnUpdate _ZN2vt10FieldScene8OnUpdateEv, CallNative
 * _ZN2vt10FieldScene10CallNativeEi}) and the event manager's ScriptRunner at +8 (vtable _ZTVN2vt10FieldSceneE+0x30: this-adjusting
 * thunks _ZThn8_N2vt10FieldSceneD1Ev / 02119144 / 02119174 / 02119164 / 02119154 + _ZN8ScriptVM3RunEv).
 * Constructor FieldScene_Construct.
 */

/*
 * One scripted movement (0x20 bytes; constructor FsMoveEntry_Construct, destructor FsMoveEntry_Dtor (empty)).
 * The Mover's first word is its vptr: _ZTVN2vt5MoverE+0x8 = {D1 _ZN2vt5MoverD1Ev (empty), D0 _ZN2vt5MoverD0Ev}.
 */
struct FsMoveEntry {
    int type;      /* 0x00: 0 free, 1 map scroll, 2 entity (src/move_list_02120d74.cpp) */
    int which;     /* 0x04 */
    Mover mover;   /* 0x08: mover.unk0 = vptr */
};

/*
 * Scripted movement list (0x144 bytes at scene+0x36C0, vtable _ZTVN2vt10FsMoveListE+0x8 = {D1 _ZN2vt10FsMoveListD1Ev,
 * D0 _ZN2vt10FsMoveListD0Ev}); OnLoad FsMoveList_Reset, OnUpdate FsMoveList_Update.
 */
struct FsMoveList {
    void *vtable;              /* 0x000 */
    FsMoveEntry entries[10];   /* 0x004 */
};

/* Entity interface used by the scene for its sub-objects with a vptr (virtual calls only). */
class FsEntity {
public:
    virtual ~FsEntity();
    virtual void Update(void *scene);   /* slot 2 (0x08) */
    virtual void Animate(void *scene);  /* slot 3 (0x0C) */
    virtual void Draw(void *map);       /* slot 4 (0x10) */
};

/* The current state of the scene's state machine (StateMachine::buf), as seen by the scene. */
class FsState {
public:
    virtual ~FsState();
    virtual int vfunc08(int);
    virtual void vfunc0C(int);
    virtual void vfunc10(int);
    virtual void vfunc14();
    virtual void vfunc18(int);
    virtual void vfunc1C(int);
    virtual Map *GetMap1() const;  /* slot 8 (0x20): map object 0 for FieldScene_GetMapConst */
    virtual Map *GetMap0();        /* slot 9 (0x24): map object 0 for FieldScene_GetMap */

    int id;  /* 0x4: State::id */
};

/* Interface of the state machine's buffer (IArray<u8> vtable layout). */
class FsStateBuf {
public:
    virtual ~FsStateBuf();
    virtual u8 *Begin();
    virtual const u8 *Begin() const;
    virtual u8 *End();
    virtual const u8 *End() const;
    virtual int Size() const;
    virtual FsState &At(int i);              /* slot 7 (0x1C) */
    virtual const FsState &At(int i) const;  /* slot 8 (0x20) */
};

/* Callbacks at g_FsHooks + 4/8/C (set to the empty FieldScene_NopHook by the constructor). */
typedef void (*FsHook)(void *scene);
struct FsHooks {
    u8 unk0;       /* 0x0: pedometer block (src/pedometer_020bb5cc.cpp) */
    u8 unk1[3];
    FsHook hook4;  /* 0x4: called after the entity updates */
    FsHook hook8;  /* 0x8: called after VBlank */
    FsHook hookC;  /* 0xC: called after drawing */
};

/* Scene+0x3240 (0xD4 bytes): the human NPCs 1..0x33, indexed by entity id. */
struct FsNpcs {
    Entity *list[0x35];  /* 0x00 */
};

/* Scene+0x3314 (0x160 bytes, SpriteWorkMgr in game/SpriteWork.h): entities 0x53..0xA6. */
struct FsWorkers {
    Entity *list[84];    /* 0x000: entity 0x53 + i */
    void *job;           /* 0x150: &GameData::unk5A34 */
    void *animals;       /* 0x154: scene + 0x35C8 */
    StateMachine *sm;    /* 0x158: scene + 0x3680 */
    u8 unk15C[4];        /* 0x15C */
};

/* Scene+0x3474 (0x154 bytes, StaticEntityList in game/FieldEntity.h): entities 0xA7..0xAE. */
struct FsEnts3474 {
    Entity *list[8];     /* 0x000 */
    u8 unk20[0x130];     /* 0x020 */
    u8 paused;           /* 0x150 */
    u8 unk151[3];
};

/*
 * Embedded objects without a type here are byte arrays (their code takes `this` as void *); the
 * player at 0x5C4 is a Player (game/Player.h, FS_PLAYER() in the .cpp): the constructor
 * links it to the other parts (player+0x1EC animals, +0x1F0 ent35F4, +0x1F4 ents3674, +0x1F8
 * workers, +0x1FC npcs, +0x200 ent34, +0x204 map, +0x208 = 0, +0x20C sm). Entities 0x34..0x36
 * get the state machine at +0x74, entity 0x35 the 0xAF entity at +0x78, entity 0xAF the animals
 * at +0x70.
 */
struct FieldScene {
    void *vtable;                /* 0x0000: _ZTVN2vt10FieldSceneE+0x8 (Scene base vtable data_02174714 first) */
    int next;                    /* 0x0004: Scene::next, 2 */
    ScriptRunner runner;         /* 0x0008: vtable _ZTVN2vt10FieldSceneE+0x30; runner.context != 0 stops the clock */
    u8 ent34[0xAC];              /* 0x038C: entity 0x34 (ctor Pets_Construct(this, scene)) */
    u8 ent35[0xDC];              /* 0x0438: entity 0x35 (Pet35_Place) */
    u8 ent36[0xB0];              /* 0x0514: entity 0x36 (Pet36_Place) */
    u8 player[0x6C4];            /* 0x05C4: Player (ctor Player_Init(this, scene)) */
    u8 playerFrozen;                   /* 0x0C88: set: the player is not updated / animated */
    u8 playerFrozen2;                   /* 0x0C89: same */
    u8 freezeAll;                   /* 0x0C8A: set: Input_Clear every frame, entities and scripts paused */
    u8 script446Running;                   /* 0x0C8B: set: script 0x446 runs (also at 6:00) */
    u8 unkC8C;                   /* 0x0C8C: 1 for 60 frames from 5:58 on */
    u8 unkC8D;
    u16 unkC8E;                  /* 0x0C8E: frame counter of unkC8C */
    Map map;                     /* 0x0C90: current map (FieldScene_GetMap(scene, 1)) */
    FsNpcs npcs;                 /* 0x3240: human NPCs (HumanNpcList_Init(this, scene)) */
    FsWorkers workers;           /* 0x3314: SpriteWorkMgr (SpriteWork_Init) */
    FsEnts3474 ents3474;         /* 0x3474: StaticEntityList, entities 0xA7..0xAE */
    u8 animals[0x24];            /* 0x35C8: FarmAnimalList (FarmAnimal_ListInit), entities 0x37..0x52 */
    u8 ents35EC[8];              /* 0x35EC: WildAnimalList, entities 0xB0..0xB2 */
    u8 ent35F4[0x80];            /* 0x35F4: entity 0xAF (Prowler_Init; virtual Update/Animate/Draw) */
    u8 ents3674[8];              /* 0x3674: MineCreatureList, entities 0xB3..0xC2 */
    MapShake shake;              /* 0x367C: MapShake_Update */
    StateMachine sm;             /* 0x3680: sm.unk28 set: only the state is updated and drawn */
    CartWatch cartWatch;         /* 0x36B8 */
    FsMoveList moves;            /* 0x36C0 */
    OamSprite sprites[10];       /* 0x3804: shown by script natives (FieldScene_ShowSprite) */
    u8 paused;                   /* 0x38F4: START toggles it (screen darkened, nothing updated) */
    u8 noPause;                  /* 0x38F5: set: START does nothing */
    u16 blend[2];                /* 0x38F6: BLDCNT main / sub saved while paused */
    u16 clockStepsPerFrame;                 /* 0x38FA: clock steps per frame; 0 = one step every second frame */
    u16 clockParity;                 /* 0x38FC: frame parity for unk38FA == 0 */
    u16 unk38FE;
    int nextScene;               /* 0x3900: scene to switch to (Scene_Change), 3 = none */
};

#define FS_ASSERT_OFFSET(field, off) \
    typedef char __check_FieldScene_##field[((unsigned long)&((FieldScene *)0)->field == (off)) ? 1 : -1]
FS_ASSERT_OFFSET(player, 0x5C4);
FS_ASSERT_OFFSET(map, 0xC90);
FS_ASSERT_OFFSET(npcs, 0x3240);
FS_ASSERT_OFFSET(ents3674, 0x3674);
FS_ASSERT_OFFSET(sm, 0x3680);
FS_ASSERT_OFFSET(moves, 0x36C0);
FS_ASSERT_OFFSET(sprites, 0x3804);
FS_ASSERT_OFFSET(nextScene, 0x3900);
typedef char __check_FieldScene_size[(sizeof(FieldScene) == 0x3904) ? 1 : -1];

#endif
