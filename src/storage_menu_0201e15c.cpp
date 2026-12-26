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

/* "It's full." (to the state machine if `post`, else in the message window), by language. */
// 0x0201e15c
void StorageMenu_MsgFull(StorageMenu *self, BOOL post) {
    u8 lang = g_GameData->language;
    if (lang == 2) {
        PostOrShowText(self, post, "Il n'y a plus de place.");
    } else if (lang == 3) {
        PostOrShowText(self, post, "Ist voll!");
    } else if (lang == 4) {
        PostOrShowText(self, post, "Non c'\xc1 pi\xcd posto.");
    } else if (lang == 5) {
        PostOrShowText(self, post, "Est\xbd lleno(a).");
    } else if (lang == 1) {
        PostOrShowText(self, post, "It's full.");
    }
}

}  // extern "C"
