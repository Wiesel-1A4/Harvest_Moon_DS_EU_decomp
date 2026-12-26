#include "game/StorageMenu.h"
#include "game/StateMachine.h"
#include "game/GameData.h"

/* Argument block {text, 0} of BottomWindow_ShowText (a StateMsgArg without flags). */
struct TextArg {
    u32 value;
    u32 flags;

    TextArg(u32 v) {
        u32 *p = (u32 *)this;
        p[0] = 0;
        p[1] = 0;
        value = v;
    }
};

extern "C" {

extern GameData *g_GameData;
void BottomWindow_ShowText(void *self, const TextArg &arg);

}  // extern "C"

/* Shows `text` through the state machine (message 8) or in the menu's message window. */
static inline void PostOrShowText(StorageMenu *self, BOOL post, const char *text) {
    u32 v = (u32)text;
    if (post) {
        StateMachine_Post(self->owner, 8, v, 0, 0, 0);
    } else {
        BottomWindow_ShowText(self->msgWindow, TextArg(v));
    }
}

extern "C" {

/* "It cannot be moved there." (to the state machine if `post`, else in the message window), by language. */
// 0x0201e6fc
void StorageMenu_MsgCannotMoveThere(StorageMenu *self, BOOL post) {
    u8 lang = g_GameData->language;
    if (lang == 2) {
        PostOrShowText(self, post, "Impossible \xbc d\xc2placer ici.");
    } else if (lang == 3) {
        PostOrShowText(self, post, "Es kann dort nicht platziert\nwerden!");
    } else if (lang == 4) {
        PostOrShowText(self, post, "Non puoi spostarlo l\xc4.");
    } else if (lang == 5) {
        PostOrShowText(self, post, "No se puede mover all\xc5.");
    } else if (lang == 1) {
        PostOrShowText(self, post, "It cannot be moved there.");
    }
}

}  // extern "C"
