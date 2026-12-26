// State 0x7E (item list screen, game/ItemListMenu.h): update, draw, destructors.

#include "game/ItemPickMenu.h"
#include "game/ItemListMenu.h"

extern "C" {
extern const int s_CookConfirm_Update_0[];
extern CookSession g_CookSession;
extern char g_SpriteMgr[];
int MenuState_Update(void *self, void *scene);
void MenuState_Draw(void *self, int arg);
void SpriteMgr_AddDefault(UiPos *pos);
void RecipeScreen_DrawSlotFrames(ItemListMenu *self);
BOOL RecipeScreen_LoadIcon(ItemListMenu *self, int slot);
BOOL Recipe_IsCategoryKnown(int i);
void Fade_Start(int a0, int a1, int a2);
void Pal_MarkObjExtDirty(int a0);
void Pal_ApplyObjExtBlend(BOOL mainScreen);
int Sound_PlaySeq(int se, int a1);
void SpriteMgr_Add(void *a0, int a1, int a2, UiPos *pos, int a4);

extern char vtbl_ConsObj[];
extern char g_SpriteMgr[];

// 0x02048474
int CookConfirm_Update(CookConfirmScreen *self, void *scene) {
    BOOL ret = (MenuState_Update(self, scene) | Fade_IsActive(0)) ? TRUE : FALSE;
    self->btns[0].VCall3();
    self->btns[1].VCall3();
    self->btns[2].VCall3();
    self->btns[3].VCall3();
    if (self->btns[0].touch.state == 1) {
        if (self->nextState == self->id && g_CookSession.unk0 == 0) {
            int k = 0;
            for (int i = 0; i < 6; i++) {
                if (Recipe_IsCategoryKnown(i)) {
                    k = i;
                    break;
                }
            }
            self->nextState = s_CookConfirm_Update_0[k];
            Sound_PlaySeq(0x6d, 2);
        }
    } else if (self->btns[1].touch.state == 1) {
        if (self->nextState == self->id) {
            Sound_PlaySeq(0x6d, 2);
            self->nextState = g_CookSession.unk0 ? 0x7b : 0x7c;
            Fade_Start(6, 1, 0);
        }
    } else if (self->btns[2].touch.state == 1) {
        if (self->nextState == self->id) {
            Sound_PlaySeq(0x6d, 2);
            self->nextState = 0x7d;
            Fade_Start(6, 1, 0);
        }
    } else if (self->btns[3].touch.state == 1 && self->timer == 0x1e) {
        self->timer = 0;
        if (self->nextState == self->id) {
            Fade_Start(6, 1, 0);
            Sound_PlaySeq(0x6d, 2);
            self->nextState = 0x7f;
        }
    }
    return ret;
}

static inline void DrawIcon(IconSpriteView *icon) {
    SpriteMgr_Add(g_SpriteMgr, 0, 0, &icon->pos, 1);
}

// 0x0204865c
void CookConfirm_Draw(CookConfirmScreen *self, int arg) {
    if (self->timer < 0x1e) {
        self->timer++;
    }
    if (self->redraw) {
        ItemListVt(self)->Redraw();
        self->redraw = 0;
    }
    MenuState_Draw(self, arg);
    if (self->refreshSlots) {
        RecipeScreen_DrawSlotFrames(self);
        self->refreshSlots = 0;
    }
    BOOL any = FALSE;
    for (int i = 1; i < self->ingredientCount + 2; i++) {
        any = (any | RecipeScreen_LoadIcon(self, i)) ? TRUE : FALSE;
        if (i == 1 && self->tool == 5) {
            continue;
        }
        DrawIcon((IconSpriteView *)self->icons[i]);
    }
    if (any) {
        Pal_ApplyObjExtBlend(0);
        Pal_MarkObjExtDirty(0);
    }
    if (!g_CookSession.unk0) {
        self->btns[0].VCall2();
        SpriteMgr_AddDefault(&self->btns[0].pos);
    }
    self->btns[1].VCall2();
    SpriteMgr_AddDefault(&self->btns[1].pos);
    self->btns[2].VCall2();
    SpriteMgr_AddDefault(&self->btns[2].pos);
    self->btns[3].VCall2();
    SpriteMgr_AddDefault(&self->btns[3].pos);
}

// 0x02048818
CookConfirmScreen *CookConfirm_Dtor(CookConfirmScreen *self) {
    ItemListMenu_Destroy(self);
    return self;
}

// 0x02048880
CookConfirmScreen *CookConfirm_DeletingDtor(CookConfirmScreen *self) {
    ItemListMenu_Destroy(self);
    _ZdlPv(self);
    return self;
}

}  // extern "C"

/* .rodata of the TU, defined after the functions (an initialiser seen before a use is folded). */
extern "C" const int s_CookConfirm_Update_0[] = {
    0x74, 0x75, 0x76, 0x77, 0x78, 0x79, 0, 3, 0, 0, 0, 0,
    0, 0, 2, 0, 0, 0, 0, 0, 0, 4, 0, 0,
    0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 6,
    0, 0, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0,
    0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0,
};
