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

/* "Equipped items cannot be exchanged." in the message window, by language. */
// 0x0201ea2c
void StorageMenu_MsgEquippedItem(StorageMenu *self) {
    u8 lang = g_GameData->language;
    if (lang == 2) {
        ShowText(self->msgWindow, "Les objets \xc2quip\xc2s ne peuvent\npas \xc3tre \xc2" "chang\xc2s.");
    } else if (lang == 3) {
        ShowText(self->msgWindow, "Ausger\xd0stete Objekte sind\nnicht tauschbar!");
    } else if (lang == 4) {
        ShowText(self->msgWindow, "Gli oggetti caricati non\npossono essere scambiati.");
    } else if (lang == 5) {
        ShowText(self->msgWindow, "Los art\xc5" "culos equipados no se\npueden intercambiar.");
    } else if (lang == 1) {
        ShowText(self->msgWindow, "Equipped items cannot be\nexchanged.");
    }
}

}  // extern "C"
