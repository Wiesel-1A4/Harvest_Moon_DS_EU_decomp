#ifndef GAME_SCENE_H
#define GAME_SCENE_H

#include "types.h"
#include "game/PlacementNew.h"

/*
 * Top-level game mode ("scene"): the scene manager constructs one at a time with placement new
 * into its 0x3904-byte buffer (SceneManager_CreateScene: 1 = title screen TitleScene_Construct, 2 = FieldScene_Construct,
 * otherwise an empty scene) and the main loop calls three of its virtual functions per frame.
 * Base vtable vtbl_Scene = {D1 _ZN2vt5SceneD1Ev, D0 _ZN2vt5SceneD0Ev, pure, pure, _ZN2vt5Scene7vfunc10Ev};
 * empty scene vtable data_021746e8 = {D1 EmptyScene_Dtor, D0 EmptyScene_DeletingDtor, EmptyScene_Update,
 * EmptyScene_VBlank, _ZN2vt5Scene7vfunc10Ev}.
 */
class Scene {
public:
    Scene() { next = 0; }
    virtual ~Scene();
    virtual void vfunc08() = 0;  /* slot 2: every frame before waiting for VBlank */
    virtual void vfunc0C() = 0;  /* slot 3: every frame after VBlank */
    virtual void vfunc10();      /* slot 4: every frame after vfunc0C */

    int next;  /* 0x04: returned when the scene is destroyed (SceneManager_DestroyScene) */
};

/* The scene used when no other scene is requested (vtable data_021746e8). */
class EmptyScene : public Scene {
public:
    EmptyScene() {}
    virtual ~EmptyScene();
    virtual void vfunc08();
    virtual void vfunc0C();
};

#define SCENE_BUFFER_SIZE 0x3904

/*
 * Owner of the current scene (0xC bytes, created by main), vtable vtbl_SceneManager = {D1 SceneManager_Dtor,
 * D0 SceneManager_DeletingDtor}. Its base class SingletonBase (src/unk/unk_02001588.cpp, vtable _ZTV13SingletonBase),
 * ctor SceneManagerBase_Construct) registers the instance in g_SceneManager.
 */
class SceneManager {
public:
    virtual ~SceneManager();

    Scene *scene;  /* 0x04: SCENE_BUFFER_SIZE bytes from new[] */
    int result;    /* 0x08: `next` of the last destroyed scene */
};

#endif
