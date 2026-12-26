#include "game/StorageMenu.h"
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

/*
 * Shows `text` in a message window. The text goes through a local with two uses (constructor and
 * explicit set): with a single use mwcc allocates the text register before the zero (r2/r3 swapped).
 */
static inline void ShowText(void *box, const char *text) {
    u32 v = (u32)text;
    TextArg arg(v);
    arg.value = v;
    BottomWindow_ShowText(box, arg);
}

extern "C" {

/* "Cursed items cannot be moved." in the message window, by language. */
// 0x0201e48c
void StorageMenu_MsgCursedItem(StorageMenu *self) {
    u8 lang = g_GameData->language;
    if (lang == 2) {
        ShowText(self->msgWindow, "Les obets damn\xc2s ne peuvent\npas \xc3tre d\xc2plac\xc2s.");
    } else if (lang == 3) {
        ShowText(self->msgWindow, "Verfluchte Objekte k\xccnnen \nnicht verschoben werden!");
    } else if (lang == 4) {
        ShowText(self->msgWindow, "Gli oggetti maledetti non\npossono essere spostati.");
    } else if (lang == 5) {
        ShowText(self->msgWindow, "Los art\xc5" "culos malditos no se\npueden mover.");
    } else if (lang == 1) {
        ShowText(self->msgWindow, "Cursed items cannot be\nmoved.");
    }
}

}  // extern "C"
