#include "game/Scene.h"

extern "C" {

extern void *vtbl_SceneManager[];
extern char _ZTV13SingletonBase[];  /* vtable of the singleton base (src/unk/unk_02001588.cpp) */
extern SceneManager *g_SceneManager;  /* the scene manager instance */
int SceneManager_ChangeScene(SceneManager *self, int scene);
void SceneManager_CreateScene(SceneManager *self, int scene);
int SceneManager_DestroyScene(SceneManager *self);
void *SceneManagerBase_Dtor(void *self);
void _ZdlPv(void *p);
void _ZdaPv(void *p);
void FieldScene_Construct(void *buf);
void TitleScene_Construct(void *buf);

/* SceneManager D1 */
// 0x020013a0
SceneManager *SceneManager_Dtor(SceneManager *self) {
    *(void **)self = vtbl_SceneManager;
    SceneManager_DestroyScene(self);
    _ZdaPv(self->scene);
    SceneManagerBase_Dtor(self);
    return self;
}

/* SceneManager D0 */
// 0x020013d0
SceneManager *SceneManager_DeletingDtor(SceneManager *self) {
    *(void **)self = vtbl_SceneManager;
    SceneManager_DestroyScene(self);
    _ZdaPv(self->scene);
    SceneManagerBase_Dtor(self);
    _ZdlPv(self);
    return self;
}

// 0x02001408
void SceneManager_Update(SceneManager *self) {
    self->scene->vfunc08();
}

// 0x02001420
void SceneManager_VBlank(SceneManager *self) {
    self->scene->vfunc0C();
}

// 0x02001438
void SceneManager_PostVBlank(SceneManager *self) {
    self->scene->vfunc10();
}

/* Scene::vfunc10 (empty) */
// 0x02001450
void _ZN2vt5Scene7vfunc10Ev(Scene *self) {
}

/* Destroys the current scene and constructs scene `scene` in its place. */
// 0x02001454
int SceneManager_ChangeScene(SceneManager *self, int scene) {
    self->result = SceneManager_DestroyScene(self);
    SceneManager_CreateScene(self, scene);
    return self->result;
}

// 0x0200147c
void SceneManager_CreateScene(SceneManager *self, int scene) {
    switch (scene) {
    case 1:
        if (self->scene != NULL) {
            TitleScene_Construct(self->scene);
        }
        break;
    case 2:
        if (self->scene != NULL) {
            FieldScene_Construct(self->scene);
        }
        break;
    default:
        new (self->scene) EmptyScene;
        break;
    }
}

/* Destroys the current scene, returns its `next` value. */
// 0x020014e8
int SceneManager_DestroyScene(SceneManager *self) {
    Scene *scene = self->scene;
    int next = scene->next;
    scene->~Scene();
    return next;
}

/* Scene D1 (empty) */
// 0x02001504
Scene *_ZN2vt5SceneD1Ev(Scene *self) {
    return self;
}

// 0x02001508
int Scene_Change(int scene) {
    return SceneManager_ChangeScene(g_SceneManager, scene);
}

/* SceneManager base constructor: registers the instance */
// 0x02001524
void *SceneManagerBase_Construct(void *self) {
    *(void **)self = _ZTV13SingletonBase + 8;
    g_SceneManager = (SceneManager *)self;
    return self;
}

/* SceneManager base destructor */
// 0x02001540
void *SceneManagerBase_Dtor(void *self) {
    g_SceneManager = NULL;
    return self;
}

/* Scene D0 */
// 0x02001554
Scene *_ZN2vt5SceneD0Ev(Scene *self) {
    _ZdlPv(self);
    return self;
}

/* empty scene D1 */
// 0x02001568
Scene *EmptyScene_Dtor(Scene *self) {
    return self;
}

/* empty scene vfunc08 */
// 0x0200156c
void EmptyScene_Update(Scene *self) {
}

/* empty scene vfunc0C */
// 0x02001570
void EmptyScene_VBlank(Scene *self) {
}

/* empty scene D0 */
// 0x02001574
Scene *EmptyScene_DeletingDtor(Scene *self) {
    _ZdlPv(self);
    return self;
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void EmptyScene_Dtor(void);
void EmptyScene_DeletingDtor(void);
void EmptyScene_Update(void);
void EmptyScene_VBlank(void);
void _ZN2vt5Scene7vfunc10Ev(void);
void SceneManager_Dtor(void);
void SceneManager_DeletingDtor(void);
void _ZN2vt5SceneD1Ev(void);
void _ZN2vt5SceneD0Ev(void);
#pragma explicit_zero_data on
u32 data_021746d0[] = {
    0xffff0000, 0x00000000, 0x00000002, 0x00000004,
};
u32 _ZTV10EmptyScene[] = {
    0x00000000, 0x00000000,
};
void *data_021746e8[] = {
    (void *)EmptyScene_Dtor, (void *)EmptyScene_DeletingDtor, (void *)EmptyScene_Update,
    (void *)EmptyScene_VBlank, (void *)_ZN2vt5Scene7vfunc10Ev, NULL,
    NULL,
};
void *vtbl_SceneManager[] = {
    (void *)SceneManager_Dtor, (void *)SceneManager_DeletingDtor,
};
u32 _ZTV5Scene[] = {
    0x00000000, 0x00000000,
};
void *vtbl_Scene[] = {
    (void *)_ZN2vt5SceneD1Ev, (void *)_ZN2vt5SceneD0Ev, NULL,
    NULL, (void *)_ZN2vt5Scene7vfunc10Ev,
};
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
