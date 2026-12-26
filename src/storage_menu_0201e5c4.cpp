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

/* "It's not a rucksack item." in the message window, by language. */
// 0x0201e5c4
void StorageMenu_MsgNotRucksackItem(StorageMenu *self) {
    u8 lang = g_GameData->language;
    if (lang == 2) {
        ShowText(self->msgWindow, "Ce n'est pas un objet\npour sac \xbc dos.");
    } else if (lang == 3) {
        ShowText(self->msgWindow, "Dies ist kein \nRucksack-Objekt!");
    } else if (lang == 4) {
        ShowText(self->msgWindow, "Non \xc1 un oggetto dello \nzaino.");
    } else if (lang == 5) {
        ShowText(self->msgWindow, "No es un art\xc5" "culo para \nmochila.");
    } else if (lang == 1) {
        ShowText(self->msgWindow, "It's not a rucksack item.");
    }
}

}  // extern "C"
