#include "game/StateMachine.h"
#include "game/GameData.h"

extern "C" {

extern GameData *g_GameData;

// 0x020463ec
void IngredientMenu_ShowEnoughText(State *self) {
    if (g_GameData->language == 2) {
        StateMachine_PostText(self->owner, "Il y a assez d'ingr\xc2" "dients.", 0, 0, 0);
    } else if (g_GameData->language == 3) {
        StateMachine_PostText(self->owner, "Das sind genug Zutaten!", 0, 0, 0);
    } else if (g_GameData->language == 4) {
        StateMachine_PostText(self->owner, "Ingredienti sufficienti.", 0, 0, 0);
    } else if (g_GameData->language == 5) {
        StateMachine_PostText(self->owner, "Son suficientes ingredientes.", 0, 0, 0);
    } else if (g_GameData->language == 1) {
        StateMachine_PostText(self->owner, "That's enough ingredients.", 0, 0, 0);
    }
}

}  // extern "C"
