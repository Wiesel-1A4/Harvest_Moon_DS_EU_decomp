#include "types.h"
#include "game/TouchAnimalFx.h"

extern "C" {

extern const u16 s_TouchFx_SpritesReset_0[];  /* {x, y} pixel positions of the 18 sprites */
void SpriteAnim_Init(MapSpriteAnim *anim, void *data);
void SpriteAnim_Play(MapSpriteAnim *anim, int index, int a2);

/* Resets the animated sprites (TouchFx02098588, game/TouchAnimalFx.h). */
// 0x0209864c
void TouchFx_SpritesReset(TouchFx02098588 *self) {
    s16 i;
    self->count = 0;
    self->tick = 0;
    for (i = 0; i < 18; i++) {
        SpriteAnim_Init(&self->sprites[i].anim, self->data);
        self->sprites[i].anim.copyChars = 0;
        SpriteAnim_Play(&self->sprites[i].anim, 3, 0);
        self->sprites[i].anim.palette = 0;
        self->sprites[i].x = s_TouchFx_SpritesReset_0[i * 2] << 8;
        self->sprites[i].y = s_TouchFx_SpritesReset_0[i * 2 + 1] << 8;
        self->sprites[i].objPriority = 1;
        self->timers[i] = 0;
    }
}

}  // extern "C"

/* {x, y} pixel positions of the 18 sprites (defined after the function). */
extern "C" const u16 s_TouchFx_SpritesReset_0[] = {
    0x57, 0x3f, 0x67, 0x34, 0x77, 0x28, 0x92, 0x28, 0xae, 0x28, 0xbe, 0x3b,
    0xce, 0x4e, 0xc7, 0x60, 0xc0, 0x73, 0xb0, 0x80, 0xa0, 0x8c, 0x90, 0x99,
    0x78, 0xa4, 0x60, 0xaf, 0x48, 0xb6, 0x30, 0xb8, 0x18, 0xb6, 0x7, 0xaf,
};
