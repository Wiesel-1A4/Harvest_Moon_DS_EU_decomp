/* List menu: recipes of a category (RecipeListMenu) - recipe list. */

#include "game/ListMenu.h"
#include "game/Containers.h"

extern "C" {

void RecipeListMenu_BuildLines(RecipeListMenu *self, int x, int unused);
int Recipe_GetCategoryStart(int category);
const char *Item_GetNameStr(const Item *item);

}  // extern "C"

bool Recipe_IsKnown(u32 recipe);
int Recipe_GetDish(int recipe);

extern "C" {

// 0x02035e4c
void RecipeListMenu_Refresh(RecipeListMenu *self) {
    RecipeListMenu_BuildLines(self, 1, 0);
}

/* One line per recipe of the category: dish icon and name, "???" while unknown. */
// 0x02035e60
void RecipeListMenu_BuildLines(RecipeListMenu *self, int x, int unused) {
    int end;
    int recipe = Recipe_GetCategoryStart(self->category);
    end = recipe + self->count;
    int y = 0;
    self->lineCount = 0;
    for (; recipe < end; recipe++, y += 2) {
        if (Recipe_IsKnown(recipe)) {
            Item dish;
            dish.id = Recipe_GetDish(recipe);
            ListMenuBase_AddGraphicIcon(self, x * 8 + 0x28, y * 8 + 8, &self->icons[self->iconCount++], dish.id, 0, 1);
            TextListMenu_AddLine(self, x + 2, y, "%s", Item_GetNameStr(&dish));
        } else {
            TextListMenu_AddLine(self, x, y, "???");
        }
    }
    TextListMenu_DrawLines(self);
}

}  // extern "C"
