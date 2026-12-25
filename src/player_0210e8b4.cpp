#include "game/item.h"

/*
 * Part of the player code (the original TU continues src/unk/unk_020fe49c.cpp: the item template
 * below sits at its .rodata start s_Player_OnNewDay_0 + 0xFE).
 */

/* .rodata of the original player TU (starts at s_Player_OnNewDay_0); +0xFE: item template {?, 0, 1}. */
struct PlayerRodata021575b8 {
    u8 unk0[0xFE];
    Item heldTmpl;  /* 0xFE */
};

struct Player0210e8b4 {
    u8 unk0[0x98];
    Item *unk98;  /* 0x98: item looked at / held (NULL: none) */
};

extern "C" {

extern const PlayerRodata021575b8 s_Player_OnNewDay_0;
BOOL Item_IsFood(const Item *item);

/* Whether the item of unk98 is in the item class of Item_IsFood (FALSE without an item). */
// 0x0210e8b4
BOOL PlayerHeld_IsFood(Player0210e8b4 *self) {
    if (self->unk98 == NULL) {
        return FALSE;
    }
    Item item = s_Player_OnNewDay_0.heldTmpl;
    item.id = self->unk98->id;
    return Item_IsFood(&item);
}

}  // extern "C"
