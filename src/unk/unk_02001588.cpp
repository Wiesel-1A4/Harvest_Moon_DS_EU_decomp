#include "game/Scene.h"
#include "game/PictureIcon.h"

extern "C" {
extern char _ZTV11PictureIcon[];  /* vtable (src/unk/unk_02001fcc.cpp) */
extern SceneManager *g_SceneManager;
}

/*
 * Base class of singletons that register themselves in a global pointer (here the scene manager,
 * g_SceneManager): the constructor (SceneManagerBase_Construct) stores the instance, the destructor clears it.
 * Defining the destructor here makes this file emit the class's vtable (0x02174728).
 */
class SingletonBase {
public:
    virtual ~SingletonBase();
};

// 0x02001588
SingletonBase::~SingletonBase() {
    g_SceneManager = NULL;
}

extern "C" {

/* PictureIcon constructor */
// 0x020015c0
PictureIcon *PictureIcon_Construct(PictureIcon *self) {
    *(void **)self = _ZTV11PictureIcon + 8;
    self->unk804 = 0;
    return self;
}

}  // extern "C"
