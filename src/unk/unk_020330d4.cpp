// Card list screen (Screen02032e24): pages of 6 cards of one collection category.

#include "game/CollectionList.h"
#include "game/GameData.h"
#include "game/data_table.h"

/* Card position (in 8-pixel tiles) of each of the 6 cards of a page. */
struct CardPos {
    int x;
    int y;
};

/* Entry id range of a category. */
struct CategoryRange {
    int start;
    int end;
};

struct CategoryRanges {
    CategoryRange r[5];
};

bool Collection_HasFlag(u32 index);

extern "C" {

extern const CardPos s_CardSlotPos[6];
extern const CategoryRanges s_CardCategoryRanges;
extern char s_Txt_CardListMenu_DrawTitle_FR[];
extern char s_Txt_CardListMenu_DrawTitle_DE[];
extern char s_Txt_CardListMenu_DrawTitle_IT[];
extern char s_Txt_CardListMenu_DrawTitle_ES[];
extern char s_Txt_CardListMenu_DrawTitle_EN[];
extern char s_Txt_CardListMenu_DrawPage_0[];
extern GameData *g_GameData;
extern volatile u8 g_TouchFlags;
extern volatile u16 g_TouchY;
extern volatile u16 g_TouchX;
extern u8 g_SpriteMgr[];
void PictureIcon_Load(PictureIcon *self, int id, int tile, int arg);
BOOL TouchArea_IsPressedRepeat(UiTouchArea *self);
void CellSprite_LoadCellsFrom(UiDrawable *self, PictureIcon *src);
void CardElem_Dtor(CardElem *self);
void CardListMenu_DrawPage(Screen02032e24 *self, int a1, int a2);
void CardList_CountCollected(int category, int *count, int *total);
void CardList_GetCategoryRange(int category, int *start, int *end);
void CardListMenu_SetElem(Screen02032e24 *self, int x, int y, int slot, int category, int id);
int CardListMenu_IndexInCategory(Screen02032e24 *self, int id);
const char *FlagListMenu_ShowEntryName(int index);
void _Z18Collection_HasFlagj(void);
void Pal_SetObjBlend(int a0, int a1, int a2);
void Pal_ApplyObjExtBlend(int a0);
void Sound_PlaySeq(int se, int a1);
void SpriteMgr_Add(void *a0, int a1, int a2, UiPos *pos, int a4);
void SpritePal_LoadFieldPalettes(int a0);
void SpritePal_LoadCardListPalettes(void);
void __cxa_vec_cleanup(void *array, int count, int size, void (*dtor)(CardElem *));

/* Draws a sprite (its position block) on the sub screen. */
static inline void DrawSprite(UiDrawable *obj) {
    SpriteMgr_Add(g_SpriteMgr, 0, 0, &obj->pos, 0);
}

/*
 * C draft of CardListMenu_Update (Update of the card list screen), DIFF 97.1%: everything matches except
 * the name message in the touch loop. The original copies b4 of the argument block with an ldrsb
 * reload and b6 with `and rX, zero, #0xff` (b5 is a plain constant): a/c look like values that are
 * not compile-time constants for mwcc but end up in the zero register. Constant args (and every
 * local/const/reference/field form tried) give `mov r2, r2` / `mov r1, r1` instead.
 * Building the StateMsgArg as a named local before `StateMsg msg(8); msg.arg = tmp;` gives the
 * ldrsb but moves the vptr/type stores after the temporary and still lacks the `and`.
 */
#if 0
int CardListMenu_Update(Screen02032e24 *self, int arg) {
    if (Fade_IsActive(0) || Fade_IsActive(1)) {
        return 0;
    }
    if (ListMenuBase_Update(self, arg)) {
        return 1;
    }
    if (self->lastPage > 0) {
        if (!self->showing) {
            self->prevButton.VCall3();
            self->nextButton.VCall3();
        }
        if (TouchArea_IsPressedRepeat(&self->prevButton.touch)) {
            if (!self->sePlayed) {
                self->sePlayed = 1;
                Sound_PlaySeq(0x6d, 2);
            }
            int page;
            if (self->page <= 0) {
                page = self->lastPage;
            } else {
                page = self->page - 1;
            }
            self->page = page;
            CardListMenu_DrawPage(self, 0, 0);
            self->selCol = -1;
            StateMachine_Post(self->sm, 1);
            self->showing = 0;
            self->windowEnabled = 1;
            return 1;
        }
        if (TouchArea_IsPressedRepeat(&self->nextButton.touch)) {
            if (!self->sePlayed) {
                self->sePlayed = 1;
                Sound_PlaySeq(0x6d, 2);
            }
            int page;
            if (self->lastPage <= self->page) {
                page = 0;
            } else {
                page = self->page + 1;
            }
            self->page = page;
            CardListMenu_DrawPage(self, 0, 0);
            self->selCol = -1;
            StateMachine_Post(self->sm, 1);
            self->showing = 0;
            self->windowEnabled = 1;
            return 1;
        }
        if (self->prevButton.touch.state == 1 || self->nextButton.touch.state == 1) {
            self->sePlayed = 0;
        }
    }
    if (g_TouchFlags & 8) {
        int x = g_TouchX >> 3;
        BOOL found = FALSE;
        u32 i;
        int y = g_TouchY >> 3;
        for (i = 0; i < 6; i++) {
            if (self->elems[i].enabled) {
                /* table read directly (cx/cy locals give the wrong callee-saved order) */
                if (s_CardSlotPos[i].x <= x && x < s_CardSlotPos[i].x + 6) {
                    if (s_CardSlotPos[i].y <= y && y < s_CardSlotPos[i].y + 8) {
                        u32 col = i % 3;
                        u32 row = i / 3;
                        if (self->selCol != col || self->selRow != row) {
                            self->selCol = col;
                            self->selRow = row;
                            CellSprite_LoadCells(&self->cursor, &self->frameRes, 5);
                            self->cursor.pos.x = s_CardSlotPos[i].x << 11;
                            self->cursor.pos.y = s_CardSlotPos[i].y << 11;
                            self->cursor.pos.unkC = 3;
                            StateMachine_Post(self->sm, 8, (u32)FlagListMenu_ShowEntryName(CardListMenu_IndexInCategory(self, self->elems[i].id)), 0, 0, 0);
                            self->showing = 1;
                            self->windowEnabled = 0;
                            found = TRUE;
                        }
                    }
                }
            }
        }
        if (!found) {
            self->selCol = -1;
            StateMachine_Post(self->sm, 1);
            self->showing = 0;
            self->windowEnabled = 1;
        }
    }
    return 0;
}
#endif

// 0x020330d4
asm void CardListMenu_Update(void) {
    nofralloc
    dcd 0xe92d4ff8  // push {r3, r4, r5, r6, r7, r8, sb, sl, fp, lr}
    dcd 0xe24dd0b8  // sub sp, sp, #0xb8
    dcd 0xe1a0a000  // mov sl, r0
    dcd 0xe3a00000  // mov r0, #0
    dcd 0xe1a04001  // mov r4, r1
    bl Fade_IsActive
    dcd 0xe3500000  // cmp r0, #0
    dcd 0x1a000003  // bne #0x2033104
    dcd 0xe3a00001  // mov r0, #1
    bl Fade_IsActive
    dcd 0xe3500000  // cmp r0, #0
    dcd 0x0a000002  // beq #0x2033110
    dcd 0xe28dd0b8  // add sp, sp, #0xb8
    dcd 0xe3a00000  // mov r0, #0
    dcd 0xe8bd8ff8  // pop {r3, r4, r5, r6, r7, r8, sb, sl, fp, pc}
    dcd 0xe1a0000a  // mov r0, sl
    dcd 0xe1a01004  // mov r1, r4
    bl ListMenuBase_Update
    dcd 0xe3500000  // cmp r0, #0
    dcd 0x128dd0b8  // addne sp, sp, #0xb8
    dcd 0x13a00001  // movne r0, #1
    dcd 0x18bd8ff8  // popne {r3, r4, r5, r6, r7, r8, sb, sl, fp, pc}
    dcd 0xe28a0a03  // add r0, sl, #0x3000
    dcd 0xe59008c8  // ldr r0, [r0, #0x8c8]
    dcd 0xe3500000  // cmp r0, #0
    dcd 0xda00006e  // ble #0x20332f8
    dcd 0xe28a0a06  // add r0, sl, #0x6000
    dcd 0xe5d00f4c  // ldrb r0, [r0, #0xf4c]
    dcd 0xe3500000  // cmp r0, #0
    dcd 0x1a000009  // bne #0x2033174
    dcd 0xe28a0e83  // add r0, sl, #0x830
    dcd 0xe2800a03  // add r0, r0, #0x3000
    dcd 0xe5901000  // ldr r1, [r0]
    dcd 0xe591100c  // ldr r1, [r1, #0xc]
    dcd 0xe12fff31  // blx r1
    dcd 0xe28a0074  // add r0, sl, #0x74
    dcd 0xe2800b0e  // add r0, r0, #0x3800
    dcd 0xe5901000  // ldr r1, [r0]
    dcd 0xe591100c  // ldr r1, [r1, #0xc]
    dcd 0xe12fff31  // blx r1
    dcd 0xe28a0e86  // add r0, sl, #0x860
    dcd 0xe2800a03  // add r0, r0, #0x3000
    bl TouchArea_IsPressedRepeat
    dcd 0xe3500000  // cmp r0, #0
    dcd 0x0a000026  // beq #0x2033224
    dcd 0xe28a2a03  // add r2, sl, #0x3000
    dcd 0xe5d208b8  // ldrb r0, [r2, #0x8b8]
    dcd 0xe3500000  // cmp r0, #0
    dcd 0x1a000004  // bne #0x20331ac
    dcd 0xe3a03001  // mov r3, #1
    dcd 0xe3a0006d  // mov r0, #0x6d
    dcd 0xe3a01002  // mov r1, #2
    dcd 0xe5c238b8  // strb r3, [r2, #0x8b8]
    bl Sound_PlaySeq
    dcd 0xe28a0a03  // add r0, sl, #0x3000
    dcd 0xe59018c4  // ldr r1, [r0, #0x8c4]
    dcd 0xe28a3a03  // add r3, sl, #0x3000
    dcd 0xe3510000  // cmp r1, #0
    dcd 0xd59048c8  // ldrle r4, [r0, #0x8c8]
    dcd 0xe1a0000a  // mov r0, sl
    dcd 0xc2414001  // subgt r4, r1, #1
    dcd 0xe3a01000  // mov r1, #0
    dcd 0xe1a02001  // mov r2, r1
    dcd 0xe58348c4  // str r4, [r3, #0x8c4]
    bl CardListMenu_DrawPage
    dcd 0xe28a0a06  // add r0, sl, #0x6000
    dcd 0xe3e01000  // mvn r1, #0
    dcd 0xe5801f44  // str r1, [r0, #0xf44]
    dcd 0xe28a0a03  // add r0, sl, #0x3000
    dcd 0xe59008bc  // ldr r0, [r0, #0x8bc]
    dcd 0xe59f3324  // ldr r3, [pc, #0x324]
    dcd 0xe3a02001  // mov r2, #1
    dcd 0xe28d1090  // add r1, sp, #0x90
    dcd 0xe58d3090  // str r3, [sp, #0x90]
    dcd 0xe58d2094  // str r2, [sp, #0x94]
    bl StateMachine_Message
    dcd 0xe28a0a06  // add r0, sl, #0x6000
    dcd 0xe3a01000  // mov r1, #0
    dcd 0xe5c01f4c  // strb r1, [r0, #0xf4c]
    dcd 0xe28a1a02  // add r1, sl, #0x2000
    dcd 0xe3a00001  // mov r0, #1
    dcd 0xe5c105dc  // strb r0, [r1, #0x5dc]
    dcd 0xe28dd0b8  // add sp, sp, #0xb8
    dcd 0xe8bd8ff8  // pop {r3, r4, r5, r6, r7, r8, sb, sl, fp, pc}
    dcd 0xe28a00a4  // add r0, sl, #0xa4
    dcd 0xe2800b0e  // add r0, r0, #0x3800
    bl TouchArea_IsPressedRepeat
    dcd 0xe3500000  // cmp r0, #0
    dcd 0x0a000027  // beq #0x20332d8
    dcd 0xe28a2a03  // add r2, sl, #0x3000
    dcd 0xe5d208b8  // ldrb r0, [r2, #0x8b8]
    dcd 0xe3500000  // cmp r0, #0
    dcd 0x1a000004  // bne #0x203325c
    dcd 0xe3a03001  // mov r3, #1
    dcd 0xe3a0006d  // mov r0, #0x6d
    dcd 0xe3a01002  // mov r1, #2
    dcd 0xe5c238b8  // strb r3, [r2, #0x8b8]
    bl Sound_PlaySeq
    dcd 0xe28a0a03  // add r0, sl, #0x3000
    dcd 0xe59018c4  // ldr r1, [r0, #0x8c4]
    dcd 0xe59008c8  // ldr r0, [r0, #0x8c8]
    dcd 0xe28a3a03  // add r3, sl, #0x3000
    dcd 0xe1500001  // cmp r0, r1
    dcd 0xd3a04000  // movle r4, #0
    dcd 0xc2814001  // addgt r4, r1, #1
    dcd 0xe3a01000  // mov r1, #0
    dcd 0xe1a0000a  // mov r0, sl
    dcd 0xe1a02001  // mov r2, r1
    dcd 0xe58348c4  // str r4, [r3, #0x8c4]
    bl CardListMenu_DrawPage
    dcd 0xe28a0a06  // add r0, sl, #0x6000
    dcd 0xe3e01000  // mvn r1, #0
    dcd 0xe5801f44  // str r1, [r0, #0xf44]
    dcd 0xe28a0a03  // add r0, sl, #0x3000
    dcd 0xe59008bc  // ldr r0, [r0, #0x8bc]
    dcd 0xe59f3270  // ldr r3, [pc, #0x270]
    dcd 0xe3a02001  // mov r2, #1
    dcd 0xe28d1068  // add r1, sp, #0x68
    dcd 0xe58d3068  // str r3, [sp, #0x68]
    dcd 0xe58d206c  // str r2, [sp, #0x6c]
    bl StateMachine_Message
    dcd 0xe28a0a06  // add r0, sl, #0x6000
    dcd 0xe3a01000  // mov r1, #0
    dcd 0xe5c01f4c  // strb r1, [r0, #0xf4c]
    dcd 0xe28a1a02  // add r1, sl, #0x2000
    dcd 0xe3a00001  // mov r0, #1
    dcd 0xe5c105dc  // strb r0, [r1, #0x5dc]
    dcd 0xe28dd0b8  // add sp, sp, #0xb8
    dcd 0xe8bd8ff8  // pop {r3, r4, r5, r6, r7, r8, sb, sl, fp, pc}
    dcd 0xe28a0a03  // add r0, sl, #0x3000
    dcd 0xe590186c  // ldr r1, [r0, #0x86c]
    dcd 0xe3510001  // cmp r1, #1
    dcd 0x159008b0  // ldrne r0, [r0, #0x8b0]
    dcd 0x13500001  // cmpne r0, #1
    dcd 0x028a0a03  // addeq r0, sl, #0x3000
    dcd 0x03a01000  // moveq r1, #0
    dcd 0x05c018b8  // strbeq r1, [r0, #0x8b8]
    dcd 0xe59f021c  // ldr r0, [pc, #0x21c]
    dcd 0xe5d00000  // ldrb r0, [r0]
    dcd 0xe3100008  // tst r0, #8
    dcd 0x0a000080  // beq #0x203350c
    dcd 0xe59f1210  // ldr r1, [pc, #0x210]
    dcd 0xe59f0210  // ldr r0, [pc, #0x210]
    dcd 0xe1d120b0  // ldrh r2, [r1]
    dcd 0xe1d010b0  // ldrh r1, [r0]
    dcd 0xe3a00000  // mov r0, #0
    dcd 0xe1a05000  // mov r5, r0
    dcd 0xe1a061c1  // asr r6, r1, #3
    dcd 0xe28a1fc5  // add r1, sl, #0x314
    dcd 0xe58d1004  // str r1, [sp, #4]
    dcd 0xe28a10d8  // add r1, sl, #0xd8
    dcd 0xe58d1000  // str r1, [sp]
    dcd 0xe28a1a03  // add r1, sl, #0x3000
    dcd 0xe58d100c  // str r1, [sp, #0xc]
    dcd 0xe28a1a02  // add r1, sl, #0x2000
    dcd 0xe1a0700a  // mov r7, sl
    dcd 0xe1a0b1c2  // asr fp, r2, #3
    dcd 0xe28a4a06  // add r4, sl, #0x6000
    dcd 0xe58d1008  // str r1, [sp, #8]
    dcd 0xe2871a03  // add r1, r7, #0x3000
    dcd 0xe5d118e8  // ldrb r1, [r1, #0x8e8]
    dcd 0xe3510000  // cmp r1, #0
    dcd 0x0a000052  // beq #0x20334ac
    dcd 0xe59f11c0  // ldr r1, [pc, #0x1c0]
    dcd 0xe7918185  // ldr r8, [r1, r5, lsl #3]
    dcd 0xe158000b  // cmp r8, fp
    dcd 0xca00004e  // bgt #0x20334ac
    dcd 0xe2881006  // add r1, r8, #6
    dcd 0xe15b0001  // cmp fp, r1
    dcd 0xaa00004b  // bge #0x20334ac
    dcd 0xe59f11a4  // ldr r1, [pc, #0x1a4]
    dcd 0xe0811185  // add r1, r1, r5, lsl #3
    dcd 0xe5919004  // ldr sb, [r1, #4]
    dcd 0xe1590006  // cmp sb, r6
    dcd 0xca000046  // bgt #0x20334ac
    dcd 0xe2891008  // add r1, sb, #8
    dcd 0xe1560001  // cmp r6, r1
    dcd 0xaa000043  // bge #0x20334ac
    dcd 0xe59f1188  // ldr r1, [pc, #0x188]
    dcd 0xe0812195  // umull r2, r1, r5, r1
    dcd 0xe1a010a1  // lsr r1, r1, #1
    dcd 0xe3a02003  // mov r2, #3
    dcd 0xe0831192  // umull r1, r3, r2, r1
    dcd 0xe59f2174  // ldr r2, [pc, #0x174]
    dcd 0xe0451001  // sub r1, r5, r1
    dcd 0xe0823295  // umull r3, r2, r5, r2
    dcd 0xe5943f44  // ldr r3, [r4, #0xf44]
    dcd 0xe1a020a2  // lsr r2, r2, #1
    dcd 0xe1530001  // cmp r3, r1
    dcd 0x05943f48  // ldreq r3, [r4, #0xf48]
    dcd 0x01530002  // cmpeq r3, r2
    dcd 0x0a000035  // beq #0x20334ac
    dcd 0xe5841f44  // str r1, [r4, #0xf44]
    dcd 0xe59d0004  // ldr r0, [sp, #4]
    dcd 0xe59d1000  // ldr r1, [sp]
    dcd 0xe5842f48  // str r2, [r4, #0xf48]
    dcd 0xe2800b1b  // add r0, r0, #0x6c00
    dcd 0xe2811b0e  // add r1, r1, #0x3800
    dcd 0xe3a02005  // mov r2, #5
    bl CellSprite_LoadCells
    dcd 0xe1a00588  // lsl r0, r8, #0xb
    dcd 0xe5840f18  // str r0, [r4, #0xf18]
    dcd 0xe1a00589  // lsl r0, sb, #0xb
    dcd 0xe5840f1c  // str r0, [r4, #0xf1c]
    dcd 0xe3a00003  // mov r0, #3
    dcd 0xe5c40f24  // strb r0, [r4, #0xf24]
    dcd 0xe2871a03  // add r1, r7, #0x3000
    dcd 0xe59118e4  // ldr r1, [r1, #0x8e4]
    dcd 0xe1a0000a  // mov r0, sl
    bl CardListMenu_IndexInCategory
    bl FlagListMenu_ShowEntryName
    dcd 0xe59d100c  // ldr r1, [sp, #0xc]
    dcd 0xe3a02000  // mov r2, #0
    dcd 0xe59118bc  // ldr r1, [r1, #0x8bc]
    dcd 0xe1a02002  // mov r2, r2
    dcd 0xe5cd204d  // strb r2, [sp, #0x4d]
    dcd 0xe59f20dc  // ldr r2, [pc, #0xdc]
    dcd 0xe3a03000  // mov r3, #0
    dcd 0xe58d2040  // str r2, [sp, #0x40]
    dcd 0xe3a02008  // mov r2, #8
    dcd 0xe58d2044  // str r2, [sp, #0x44]
    dcd 0xe28d2010  // add r2, sp, #0x10
    dcd 0xe5823000  // str r3, [r2]
    dcd 0xe5823004  // str r3, [r2, #4]
    dcd 0xe1a02003  // mov r2, r3
    dcd 0xe5cd2014  // strb r2, [sp, #0x14]
    dcd 0xe5cd2015  // strb r2, [sp, #0x15]
    dcd 0xe5cd2016  // strb r2, [sp, #0x16]
    dcd 0xe1dd21d4  // ldrsb r2, [sp, #0x14]
    dcd 0xe58d0010  // str r0, [sp, #0x10]
    dcd 0xe58d0048  // str r0, [sp, #0x48]
    dcd 0xe1a00001  // mov r0, r1
    dcd 0xe1a01003  // mov r1, r3
    dcd 0xe5cd204c  // strb r2, [sp, #0x4c]
    dcd 0xe5dd2017  // ldrb r2, [sp, #0x17]
    dcd 0xe20110ff  // and r1, r1, #0xff
    dcd 0xe5cd104e  // strb r1, [sp, #0x4e]
    dcd 0xe28d1040  // add r1, sp, #0x40
    dcd 0xe5cd204f  // strb r2, [sp, #0x4f]
    bl StateMachine_Message
    dcd 0xe3a00001  // mov r0, #1
    dcd 0xe5c40f4c  // strb r0, [r4, #0xf4c]
    dcd 0xe59d0008  // ldr r0, [sp, #8]
    dcd 0xe3a01000  // mov r1, #0
    dcd 0xe5c015dc  // strb r1, [r0, #0x5dc]
    dcd 0xe3a00001  // mov r0, #1
    dcd 0xe2871f42  // add r1, r7, #0x108
    dcd 0xe2817b02  // add r7, r1, #0x800
    dcd 0xe2855001  // add r5, r5, #1
    dcd 0xe3550006  // cmp r5, #6
    dcd 0x3affffa3  // blo #0x2033350
    dcd 0xe3500000  // cmp r0, #0
    dcd 0x1a000010  // bne #0x203350c
    dcd 0xe28a0a06  // add r0, sl, #0x6000
    dcd 0xe3e01000  // mvn r1, #0
    dcd 0xe5801f44  // str r1, [r0, #0xf44]
    dcd 0xe28a0a03  // add r0, sl, #0x3000
    dcd 0xe59008bc  // ldr r0, [r0, #0x8bc]
    dcd 0xe59f3034  // ldr r3, [pc, #0x34]
    dcd 0xe3a02001  // mov r2, #1
    dcd 0xe28d1018  // add r1, sp, #0x18
    dcd 0xe58d3018  // str r3, [sp, #0x18]
    dcd 0xe58d201c  // str r2, [sp, #0x1c]
    bl StateMachine_Message
    dcd 0xe28a0a06  // add r0, sl, #0x6000
    dcd 0xe3a01000  // mov r1, #0
    dcd 0xe5c01f4c  // strb r1, [r0, #0xf4c]
    dcd 0xe28a0a02  // add r0, sl, #0x2000
    dcd 0xe3a01001  // mov r1, #1
    dcd 0xe5c015dc  // strb r1, [r0, #0x5dc]
    dcd 0xe3a00000  // mov r0, #0
    dcd 0xe28dd0b8  // add sp, sp, #0xb8
    dcd 0xe8bd8ff8  // pop {r3, r4, r5, r6, r7, r8, sb, sl, fp, pc}
    dcd vtbl_StateMsg
    dcd g_TouchFlags
    dcd g_TouchX
    dcd g_TouchY
    dcd s_CardSlotPos
    dcd 0xaaaaaaab  // bge #0xaddfe0
}

// 0x02033530
void CardListMenu_Draw(Screen02032e24 *self, int arg) {
    ListMenuBase_Draw(self, arg);
    if (self->lastPage > 0 && !self->showing) {
        self->prevButton.VCall2();
        self->nextButton.VCall2();
    }
    if (self->selCol != -1) {
        SpriteMgr_Add(g_SpriteMgr, 0, 0, &self->cursor.pos, 0);
    }
    for (int i = 0; i < 6; i++) {
        if (self->elems[i].enabled) {
            for (int j = 0; j < 3; j++) {
                DrawSprite(&self->elems[i].digits[j]);
            }
            DrawSprite(&self->elems[i].icon);
            DrawSprite(&self->elems[i].frame);
        }
    }
}

// 0x02033698
void CardListMenu_InitCommands(Screen02032e24 *self) {
    self->cmdButtons[6].pos.unkC = 1;
    self->cmdButtons[5].pos.unkC = 1;
    self->cmdButtons[4].pos.unkC = 1;
    self->cmdButtons[3].pos.unkC = 1;
    self->cmdButtons[2].pos.unkC = 1;
    self->cmdButtons[1].pos.unkC = 1;
    self->cmdButtons[0].pos.unkC = 1;
    ListMenuBase_LoadCommandCells(self, 0x11);
    ListMenuBase_AddCommand(self, 6, 5);
    ListMenuBase_AddCommand(self, 5, 0x28);
    int count;
    CardList_CountCollected(4, &count, 0);
    if (count) {
        ListMenuBase_AddCommand(self, 4, 0x27);
    }
    CardList_CountCollected(3, &count, 0);
    if (count) {
        ListMenuBase_AddCommand(self, 3, 0x26);
    }
    CardList_CountCollected(2, &count, 0);
    if (count) {
        ListMenuBase_AddCommand(self, 2, 0x25);
    }
    CardList_CountCollected(1, &count, 0);
    if (count) {
        ListMenuBase_AddCommand(self, 1, 0x24);
    }
    CardList_CountCollected(0, &count, 0);
    if (count) {
        ListMenuBase_AddCommand(self, 0, 0x23);
    }
}

// 0x020337d8
void CardListMenu_DrawTitle(Screen02032e24 *self) {
    u8 lang = g_GameData->language;
    if (lang == 2) {
        TextRenderer_Print(&self->text, &self->screen, 6, 1, s_Txt_CardListMenu_DrawTitle_FR);
    } else if (lang == 3) {
        TextRenderer_Print(&self->text, &self->screen, 6, 1, s_Txt_CardListMenu_DrawTitle_DE);
    } else if (lang == 4) {
        TextRenderer_Print(&self->text, &self->screen, 6, 1, s_Txt_CardListMenu_DrawTitle_IT);
    } else if (lang == 5) {
        TextRenderer_Print(&self->text, &self->screen, 6, 1, s_Txt_CardListMenu_DrawTitle_ES);
    } else if (lang == 1) {
        TextRenderer_Print(&self->text, &self->screen, 6, 1, s_Txt_CardListMenu_DrawTitle_EN);
    }
}

// 0x020338f4
void CardListMenu_Refresh(Screen02032e24 *self) {
    SpritePal_LoadFieldPalettes(0);
    ConsObj_Load(&self->digitRes, 0x2D, self->cmdCells.NextTileSlot(), 4, 0);
    ConsObj_Load(&self->frameRes, 0x2C, self->digitRes.NextTileSlot(), 5, 0);
    SpritePal_LoadCardListPalettes();
    Pal_SetObjBlend(0, 0, 0);
    Pal_ApplyObjExtBlend(0);
    int count;
    CardList_CountCollected(self->category, &count, 0);
    self->lastPage = count / 6;
    if (count % 6 == 0) {
        self->lastPage--;
    }
    CardListMenu_DrawPage(self, 0, 0);
}

// 0x020339f8
void CardListMenu_DrawPage(Screen02032e24 *self, int a1, int y) {
    int count;
    int total;
    CardList_CountCollected(self->category, &count, &total);
    TextRenderer_PrintAt(&self->text, self->firstChr, &self->window, 0x18, y, s_Txt_CardListMenu_DrawPage_0, count, total);
    for (int i = 0; i < 6; i++) {
        self->elems[i].enabled = 0;
    }
    int start;
    int end;
    CardList_GetCategoryRange(self->category, &start, &end);
    int skip = self->page * 6;
    int id;
    int slot = 0;
    for (id = start; id < end; id++) {
        if (Collection_HasFlag(id)) {
            if (skip > 0) {
                skip--;
                continue;
            }
            CardListMenu_SetElem(self, s_CardSlotPos[slot].x, s_CardSlotPos[slot].y, slot, self->category, id);
            slot++;
        }
        if (slot >= 6) {
            return;
        }
    }
}

// 0x02033b28
void CardList_CountCollected(int category, int *count, int *total) {
    int start;
    int end;
    CardList_GetCategoryRange(category, &start, &end);
    int n = 0;
    int all = 0;
    for (int i = start; i < end; i++) {
        if (Collection_HasFlag(i)) {
            n++;
        }
        all++;
    }
    if (count) {
        *count = n;
    }
    if (total) {
        *total = all;
    }
}

// 0x02033b98
void CardList_GetCategoryRange(int category, int *start, int *end) {
    CategoryRanges ranges = s_CardCategoryRanges;
    *start = ranges.r[category].start;
    *end = ranges.r[category].end;
}

// 0x02033bf0
void CardListMenu_SetElem(Screen02032e24 *self, int x, int y, int slot, int category, int id) {
    self->elems[slot].id = id;
    self->elems[slot].enabled = 1;
    int index = id % 0x260;
    x *= 8;
    y *= 8;
    CellSprite_LoadCells(&self->elems[slot].frame, &self->frameRes, category);
    self->elems[slot].frame.pos.x = x << 8;
    self->elems[slot].frame.pos.y = y << 8;
    self->elems[slot].frame.pos.unkC = 3;
    int tile = slot * 0x3C + 200;
    int pal = slot;
    if (tile == self->elems[slot].gfx.unk804) {
        tile += 0x1E;
        pal += 6;
    }
    PictureIcon_Load(&self->elems[slot].gfx, index, tile, pal);
    int ix = x + 0x18 + self->elems[slot].gfx.unk808;
    int iy = y + 0x30 + self->elems[slot].gfx.unk80c;
    CellSprite_LoadCellsFrom(&self->elems[slot].icon, &self->elems[slot].gfx);
    self->elems[slot].icon.pos.x = ix << 8;
    self->elems[slot].icon.pos.y = iy << 8;
    self->elems[slot].icon.pos.unkC = 2;
    int num = index + 1;
    CellSprite_LoadCells(&self->elems[slot].digits[0], &self->digitRes, num / 100);
    int dy = (y + 8) << 8;
    self->elems[slot].digits[0].pos.x = (x + 8) << 8;
    self->elems[slot].digits[0].pos.y = dy;
    self->elems[slot].digits[0].pos.unkC = 3;
    int rest = num % 100;
    CellSprite_LoadCells(&self->elems[slot].digits[1], &self->digitRes, rest / 10);
    self->elems[slot].digits[1].pos.x = (x + 0x10) << 8;
    self->elems[slot].digits[1].pos.y = dy;
    self->elems[slot].digits[1].pos.unkC = 3;
    CellSprite_LoadCells(&self->elems[slot].digits[2], &self->digitRes, rest % 10);
    self->elems[slot].digits[2].pos.x = (x + 0x18) << 8;
    self->elems[slot].digits[2].pos.y = dy;
    self->elems[slot].digits[2].pos.unkC = 3;
}

// 0x02033e2c
int CardListMenu_IndexInCategory(Screen02032e24 *self, int id) {
    int index = id;
    switch (self->category) {
    case 0:
        index = id;
        break;
    case 1:
        index = id - 0x260;
        break;
    case 2:
        index = id - 0x4C0;
        break;
    case 3:
        index = id - 0x720;
        break;
    case 4:
        index = id - 0x980;
        break;
    }
    return index;
}

// 0x02033e7c
const char *FlagListMenu_ShowEntryName(int index) {
    ConsMsgObj msg;
    ConsMsg_LoadBlock(&msg, 0, 10);
    return ConsMsg_Get(&msg, index);
}

// 0x02033ed0
Screen02032e24 *CardListMenu_Dtor(Screen02032e24 *self) {
    __cxa_vec_cleanup(self->elems, 6, sizeof(CardElem), CardElem_Dtor);
    self->frameRes.Destroy();
    self->digitRes.Destroy();
    ListMenuBase_DtorBody(self);
    return self;
}

// 0x02033f3c
Screen02032e24 *CardListMenu_DeletingDtor(Screen02032e24 *self) {
    __cxa_vec_cleanup(self->elems, 6, sizeof(CardElem), CardElem_Dtor);
    self->frameRes.Destroy();
    self->digitRes.Destroy();
    ListMenuBase_DtorBody(self);
    _ZdlPv(self);
    return self;
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
#pragma explicit_zero_data on
extern const CardPos s_CardSlotPos[] = {
    {  6,  6 },
    { 14,  6 },
    { 22,  6 },
    {  6, 15 },
    { 14, 15 },
    { 22, 15 },
};
/* Five {first, end} ranges of card numbers, one per category; the last pair is not read. */
extern const u32 s_CardCategoryRanges[] = {
       0,  608,  608, 1216, 1216, 1824, 1824, 2432, 2432, 3040,   30,  200,
};
extern const MenuTemplates s_MenuTemplates_0214aadc = { { { 0, 4 }, { 0, 3 }, { 0, 2 } }, { { 3 }, { 2 }, { 6 }, { 5 }, { 4 } } };
char s_Txt_CardListMenu_DrawTitle_FR[] = "Liste des cartes";
char s_Txt_CardListMenu_DrawTitle_DE[] = "Kartenliste";
char s_Txt_CardListMenu_DrawTitle_IT[] = "Elenco carte";
char s_Txt_CardListMenu_DrawTitle_ES[] = "Lista de cartas";
char s_Txt_CardListMenu_DrawTitle_EN[] = "Card List";
char s_Txt_CardListMenu_DrawPage_0[] = "%03d/%03d";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
