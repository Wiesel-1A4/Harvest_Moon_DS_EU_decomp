#include "game/StateMachine.h"
#include "game/Containers.h"
#include "game/GameData.h"

extern "C" char vtbl_HeapArrayChar[];  /* HeapArray<char> vtable */
extern "C" void *_Znam(u32 size);
extern "C" void _ZdaPv(void *p);
extern "C" void IArrayChar_DtorBody(void *self);

/* Polymorphic base part of the local HeapArray (keeps its address in a register, see diary). */
struct NumTextBufBase {
    void *vtable;  /* 0x0 */
    ~NumTextBufBase() {}
};

/* Local HeapArray<char> (vtable vtbl_HeapArrayChar) with its inline constructor; Destroy() = dtor. */
struct NumTextBuf : NumTextBufBase {
    int count;   /* 0x4 */
    char *data;  /* 0x8 */

    HeapArray<char> *Arr() { return (HeapArray<char> *)this; }
    NumTextBuf(int n) {
        vtable = vtbl_HeapArrayChar;
        count = n;
        data = NULL;
        data = (char *)_Znam(n);
    }
    void Destroy() {
        vtable = vtbl_HeapArrayChar;
        if (!Arr()->Offset()) {
            _ZdaPv(data);
            count = 0;
        }
        IArrayChar_DtorBody(this);
    }
};

/* The state that owns this helper (caller SpriteMapScreen_Update). */
struct SpriteMapScreenView {
    void *vtable;           /* 0x0000 */
    int id;                 /* 0x0004 */
    StateMachine *owner;    /* 0x0008 */
    u8 unkC[0x3140 - 0xC];  /* 0x000C */
    s16 unk3140;            /* 0x3140 */
    u8 unk3142[0x2FE];      /* 0x3142 */
    u16 unk3440;            /* 0x3440 */
};

extern "C" {

extern GameData *g_GameData;
void Num_ToDec(HeapArray<char> *buf, int value);
int Field_CountCrops(int id);
int Field_CountDebris(int id);
int Field_CountHarvestable(int id);
void TextSlot_Set(int index, const char *text);

/*
 * Formats a number for the per-language message: unk3440 picks the id (1..9; other values just
 * post message 1), unk3140 (6, 3, 1) which lookup (Field_CountCrops / Field_CountHarvestable / Field_CountDebris)
 * gives the number for text slot 0.
 */
// 0x0206928c
void SpriteMapScreen_PostCountText(SpriteMapScreenView *self) {
    int id;
    switch (self->unk3440) {
    case 1:
        StateMachine_Post(self->owner, 1);
        return;
    case 2:
        id = 1;
        break;
    case 3:
        id = 9;
        break;
    case 4:
        id = 7;
        break;
    case 5:
        id = 2;
        break;
    case 6:
        StateMachine_Post(self->owner, 1);
        return;
    case 7:
        id = 3;
        break;
    case 8:
        id = 6;
        break;
    case 10:
        StateMachine_Post(self->owner, 1);
        return;
    default:
        StateMachine_Post(self->owner, 1);
        return;
    }
    switch (self->unk3140) {
    case 6: {
        NumTextBuf buf(0x1e);
        Num_ToDec(buf.Arr(), Field_CountCrops(id));
        TextSlot_Set(0, buf.data);
        if (g_GameData->language == 1) {
            StateMachine_PostText(self->owner, "There are \xff  square(s)\nto water on this map!", 0, 0, 0);
        } else if (g_GameData->language == 2) {
            StateMachine_PostText(self->owner, "Il y a \xff  carr\xc2(s) \xbc\narroser sur cette carte !", 0, 0, 0);
        } else if (g_GameData->language == 3) {
            StateMachine_PostText(self->owner, "Auf der Karte noch zu gie\xbb" "en:\n\xff  Quadrat(e)!", 0, 0, 0);
        } else if (g_GameData->language == 4) {
            StateMachine_PostText(self->owner, "In quest'area ci sono\n\xff  riquadri da annaffiare!", 0, 0, 0);
        } else if (g_GameData->language == 5) {
            StateMachine_PostText(self->owner, "\xd4" "En este mapa te podemos\nayudar en \xff  cuadrado(s)!", 0, 0, 0);
        }
        buf.Destroy();
        break;
    }
    case 3: {
        NumTextBuf buf(0x1e);
        Num_ToDec(buf.Arr(), Field_CountHarvestable(id));
        TextSlot_Set(0, buf.data);
        if (g_GameData->language == 1) {
            StateMachine_PostText(self->owner, "There are \xff  crop(s)\nto harvest on this map!", 0, 0, 0);
        } else if (g_GameData->language == 2) {
            StateMachine_PostText(self->owner, "Il y a \xff  r\xc2" "colte(s) \xbc\nr\xc2" "colter sur cette carte !", 0, 0, 0);
        } else if (g_GameData->language == 3) {
            StateMachine_PostText(self->owner, "Auf der Karte noch zu ernten:\n\xff  Objekt(e)!", 0, 0, 0);
        } else if (g_GameData->language == 4) {
            StateMachine_PostText(self->owner, "In questa mappa ci sono\n\xff  raccolti da mietere!", 0, 0, 0);
        } else if (g_GameData->language == 5) {
            StateMachine_PostText(self->owner, "\xd4" "En este mapa te podemos\nayudar en \xff  cuadrado(s)!", 0, 0, 0);
        }
        buf.Destroy();
        break;
    }
    case 1: {
        NumTextBuf buf(0x1e);
        Num_ToDec(buf.Arr(), Field_CountDebris(id));
        TextSlot_Set(0, buf.data);
        if (g_GameData->language == 1) {
            StateMachine_PostText(self->owner, "There are \xff  piece(s)\nof lumber to collect!", 0, 0, 0);
        } else if (g_GameData->language == 2) {
            StateMachine_PostText(self->owner, "Il y a \xff  pi\xc1" "ce(s)\n\xbc ramasser !", 0, 0, 0);
        } else if (g_GameData->language == 3) {
            StateMachine_PostText(self->owner, "Noch einzusammeln:\n\xff  St\xd0" "ck(e)!", 0, 0, 0);
        } else if (g_GameData->language == 4) {
            StateMachine_PostText(self->owner, "Quantit\xbc di materiale da\ncostruzione da raccogliere:\n\xff !", 0, 0, 0);
        } else if (g_GameData->language == 5) {
            StateMachine_PostText(self->owner, "\xd4" "En este mapa te podemos\nayudar en \xff  cuadrado(s)!", 0, 0, 0);
        }
        buf.Destroy();
        break;
    }
    }
}

}  // extern "C"
