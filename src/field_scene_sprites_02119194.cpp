// The 10 single-OAM sprites of the field scene (FieldScene::sprites at +0x3804): hide all, show
// one, visibility test, hide one, draw all. Split off src/field_scene_02117154.cpp [TH]: these
// functions follow that TU's compiler-generated thunks (which mwcc emits after all of a TU's
// functions), so they are a TU of their own.

#include "game/FieldScene.h"

extern "C" {

extern char g_SpriteMgr[];
void UiPos_SetVisible(void *pos, int show);
BOOL FsSprite_IsShown(OamSprite *s);
void FieldScene_HideSprite(FieldScene *scene, int i);
void SpriteMgr_Add(void *mgr, int layer, int prio, void *sprite, int flag);
void ItemSprite_Load(int index, int variant, void *obj, BOOL mainScreen);

// 0x02119194
void FieldScene_HideAllSprites(FieldScene *scene) {
    for (int i = 0; i < 10; i++) {
        FieldScene_HideSprite(scene, i);
    }
}

// 0x021191bc
void FieldScene_ShowSprite(FieldScene *scene, int i, int index, int variant, int x, int y) {
    OamSprite *s = &scene->sprites[i];
    if (FsSprite_IsShown(s)) {
        FieldScene_HideSprite(scene, i);
    }
    ItemSprite_Load(index, variant, s, 1);
    s->x = x << 8;
    s->y = y << 8;
    s->priority = 2;
    UiPos_SetVisible(s, 1);
}

// 0x02119240
BOOL FsSprite_IsShown(OamSprite *s) {
    return (s->flags & 1) ? TRUE : FALSE;
}

// 0x02119254
void FieldScene_HideSprite(FieldScene *scene, int i) {
    UiPos_SetVisible(&scene->sprites[i], 0);
}

// 0x02119274
void FieldScene_DrawSprites(FieldScene *scene) {
    OamSprite *s = scene->sprites;
    OamSprite *end = s + 10;
    for (; s != end; s++) {
        SpriteMgr_Add(g_SpriteMgr, 0, 0, s, 1);
    }
}

}  // extern "C"
