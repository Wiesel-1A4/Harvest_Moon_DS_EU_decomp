// Shop state 0x49 (game/ShopState.h): constructor, destructors, update, draw, leaving, buying.

#include "game/ShopState.h"
#include "game/data_table.h"

/* State 0x49 (vtable vtbl_Shop49): meals (Stamina_Add / Fatigue_Add effects). */
struct Shop49 : TalkScreenState {
    u8 started;             /* 0x2510: first update done */
    u8 active;              /* 0x2511: set by every update until leaving */
    u8 fading;              /* 0x2512: fade-out started (vfunc18) */
    u8 pad2513;
    ConsObj cells2514;  /* 0x2514: cons_obj entry 0 */
    UiButton button2520;    /* 0x2520 */
    u8 leaving;             /* 0x2560 */
    u8 pad2561[3];
    UiButton cursor;        /* 0x2564 */
    ShopStock stock;        /* 0x25A4 */
    Array<u8, 92> buf;      /* 0x25C8: item name text (_Z12Item_GetNamePK4ItemPc) */
    IconSpriteView icons[3];   /* 0x2628: item icons of the entries */
    TextWindow window;      /* 0x267C */
    TextRenderer text;      /* 0x2C54 */
    int nextState;          /* 0x2C84: constructor argument */
    int leaveState;         /* 0x2C88 */
};

SHOP_ASSERT_OFFSET(Shop49, cells2514, 0x2514);
SHOP_ASSERT_OFFSET(Shop49, stock, 0x25A4);
SHOP_ASSERT_OFFSET(Shop49, icons, 0x2628);
SHOP_ASSERT_OFFSET(Shop49, window, 0x267C);
SHOP_ASSERT_OFFSET(Shop49, nextState, 0x2C84);

/* Static data of this TU (.rodata at s_Shop49_Construct_0): the goods table at +0xF4. */
struct Shop49Data {
    u8 unk0[0xF4];
    ShopEntry items[1];  /* 0xF4 (s_Goods_Thomas) */
};

extern "C" {
extern char data_021c0ccc[];
extern char data_021c0cd0[];
extern char data_021c0cd8[];

extern const Shop49Data s_Shop49_Construct_0;   /* .rodata of this TU */
extern const ShopEntry s_Goods_Thomas[];  /* = s_Shop49_Construct_0.items */
extern char _ZTV13UiTouchButton[];
extern char _ZTV13UiTouchButton[];
extern char vtbl_ArrayU8_92[];
extern char vtbl_Shop49[];        /* vtable */
extern const char s_Txt_Shop49_Construct_0[];  /* "%10dG" */
extern const char s_Txt_Shop49_Construct_1[];  /* "%6dG" */
extern ShopEntry g_Shop49EntriesShown[];   /* the entries shown (.bss) */
void TextWindow_Update(TextWindow *self, int a1);
void Shop49_Buy(Shop49 *self, ShopScene *scene, const ShopEntry *e);
void Fatigue_Add(int amount);
void Stamina_Add(int amount);

/*
 * Constructor: talk window (faces 0x2E), the meals of the goods table with their icons and
 * prices, cursor, close button; `next` is the state to change to when leaving.
 */
// 0x02081078
asm void Shop49_Construct(void) {
    nofralloc
    dcd 0xe92d4ff8  // push {r3, r4, r5, r6, r7, r8, sb, sl, fp, lr}
    dcd 0xe24dd038  // sub sp, sp, #0x38
    dcd 0xe3a0b000  // mov fp, #0
    dcd 0xe28d5014  // add r5, sp, #0x14
    dcd 0xe3a0902e  // mov sb, #0x2e
    dcd 0xe585b008  // str fp, [r5, #8]
    dcd 0xe585b000  // str fp, [r5]
    dcd 0xe3a08005  // mov r8, #5
    dcd 0xe585b004  // str fp, [r5, #4]
    dcd 0xe249302f  // sub r3, sb, #0x2f
    dcd 0xe1cd31b6  // strh r3, [sp, #0x16]
    dcd 0xe1cd31ba  // strh r3, [sp, #0x1a]
    dcd 0xe1dd71f6  // ldrsh r7, [sp, #0x16]
    dcd 0xe1dd61fa  // ldrsh r6, [sp, #0x1a]
    dcd 0xe1dd41df  // ldrsb r4, [sp, #0x1f]
    dcd 0xe3a03001  // mov r3, #1
    dcd 0xe585b00c  // str fp, [r5, #0xc]
    dcd 0xe58d3024  // str r3, [sp, #0x24]
    dcd 0xe1a05002  // mov r5, r2
    dcd 0xe5cd4033  // strb r4, [sp, #0x33]
    dcd 0xe5cd801e  // strb r8, [sp, #0x1e]
    dcd 0xe1cd92b8  // strh sb, [sp, #0x28]
    dcd 0xe28d3024  // add r3, sp, #0x24
    dcd 0xe1cd72ba  // strh r7, [sp, #0x2a]
    dcd 0xe1a0a000  // mov sl, r0
    dcd 0xe1cd92bc  // strh sb, [sp, #0x2c]
    dcd 0xe1cd91b4  // strh sb, [sp, #0x14]
    dcd 0xe1cd91b8  // strh sb, [sp, #0x18]
    dcd 0xe5cdb01c  // strb fp, [sp, #0x1c]
    dcd 0xe5cdb01d  // strb fp, [sp, #0x1d]
    dcd 0xe1cd62be  // strh r6, [sp, #0x2e]
    dcd 0xe5cdb030  // strb fp, [sp, #0x30]
    dcd 0xe5cdb031  // strb fp, [sp, #0x31]
    dcd 0xe5cd8032  // strb r8, [sp, #0x32]
    dcd 0xe58db034  // str fp, [sp, #0x34]
    dcd 0xe3a04003  // mov r4, #3
    dcd 0xe3a02049  // mov r2, #0x49
    dcd 0xe58d4000  // str r4, [sp]
    bl TalkScreenMain_Construct
    dcd 0xe28a0f45  // add r0, sl, #0x114
    dcd 0xe59f146c  // ldr r1, [pc, #0x46c]
    dcd 0xe2800b09  // add r0, r0, #0x2400
    dcd 0xe58a1000  // str r1, [sl]
    bl ConsObj_Construct
    dcd 0xe28a0e52  // add r0, sl, #0x520
    dcd 0xe2804a02  // add r4, r0, #0x2000
    dcd 0xe1a00004  // mov r0, r4
    bl UiButtonSprite_Construct
    dcd 0xe59f0450  // ldr r0, [pc, #0x450]
    dcd 0xe1a0100b  // mov r1, fp
    dcd 0xe5840030  // str r0, [r4, #0x30]
    dcd 0xe1c413b4  // strh r1, [r4, #0x34]
    dcd 0xe1c413b6  // strh r1, [r4, #0x36]
    dcd 0xe1c413b8  // strh r1, [r4, #0x38]
    dcd 0xe1c413ba  // strh r1, [r4, #0x3a]
    dcd 0xe59f2438  // ldr r2, [pc, #0x438]
    dcd 0xe584103c  // str r1, [r4, #0x3c]
    dcd 0xe28a0a02  // add r0, sl, #0x2000
    dcd 0xe5802520  // str r2, [r0, #0x520]
    dcd 0xe59f342c  // ldr r3, [pc, #0x42c]
    dcd 0xe59f242c  // ldr r2, [pc, #0x42c]
    dcd 0xe5843030  // str r3, [r4, #0x30]
    dcd 0xe5802520  // str r2, [r0, #0x520]
    dcd 0xe59f2424  // ldr r2, [pc, #0x424]
    dcd 0xe28a0f59  // add r0, sl, #0x164
    dcd 0xe5842030  // str r2, [r4, #0x30]
    dcd 0xe2804b09  // add r4, r0, #0x2400
    dcd 0xe58d1000  // str r1, [sp]
    dcd 0xe1a00004  // mov r0, r4
    dcd 0xe1a02001  // mov r2, r1
    dcd 0xe1a03001  // mov r3, r1
    dcd 0xe58d1004  // str r1, [sp, #4]
    bl UiButtonSprite_ConstructAt
    dcd 0xe59f03ec  // ldr r0, [pc, #0x3ec]
    dcd 0xe5840030  // str r0, [r4, #0x30]
    dcd 0xe3e0000f  // mvn r0, #0xf
    dcd 0xe1c403b4  // strh r0, [r4, #0x34]
    dcd 0xe280000c  // add r0, r0, #0xc
    dcd 0xe1c403b6  // strh r0, [r4, #0x36]
    dcd 0xe3a00010  // mov r0, #0x10
    dcd 0xe1c403b8  // strh r0, [r4, #0x38]
    dcd 0xe1c403ba  // strh r0, [r4, #0x3a]
    dcd 0xe1a0000b  // mov r0, fp
    dcd 0xe584003c  // str r0, [r4, #0x3c]
    dcd 0xe59f23c4  // ldr r2, [pc, #0x3c4]
    dcd 0xe59f03c4  // ldr r0, [pc, #0x3c4]
    dcd 0xe5842000  // str r2, [r4]
    dcd 0xe5840030  // str r0, [r4, #0x30]
    dcd 0xe59f23c4  // ldr r2, [pc, #0x3c4]
    dcd 0xe28a0a02  // add r0, sl, #0x2000
    dcd 0xe58025c8  // str r2, [r0, #0x5c8]
    dcd 0xe28a1f8a  // add r1, sl, #0x228
    dcd 0xe59f43b8  // ldr r4, [pc, #0x3b8]
    dcd 0xe2810b09  // add r0, r1, #0x2400
    dcd 0xe59f33b4  // ldr r3, [pc, #0x3b4]
    dcd 0xe3a01003  // mov r1, #3
    dcd 0xe3a0201c  // mov r2, #0x1c
    dcd 0xe58d4000  // str r4, [sp]
    bl __cxa_vec_ctor
    dcd 0xe28a0f9f  // add r0, sl, #0x27c
    dcd 0xe2800b09  // add r0, r0, #0x2400
    dcd 0xe3a01001  // mov r1, #1
    bl TextWindow_Construct
    dcd 0xe28a0054  // add r0, sl, #0x54
    dcd 0xe2800b0b  // add r0, r0, #0x2c00
    dcd 0xe3a01001  // mov r1, #1
    bl TextRenderer_Construct
    dcd 0xe28a0a02  // add r0, sl, #0x2000
    dcd 0xe5805c84  // str r5, [r0, #0xc84]
    dcd 0xe59f437c  // ldr r4, [pc, #0x37c]
    dcd 0xe28a0f9f  // add r0, sl, #0x27c
    dcd 0xe1d430b0  // ldrh r3, [r4]
    dcd 0xe3a02014  // mov r2, #0x14
    dcd 0xe3a01040  // mov r1, #0x40
    dcd 0xe3c33003  // bic r3, r3, #3
    dcd 0xe3833002  // orr r3, r3, #2
    dcd 0xe1c430b0  // strh r3, [r4]
    dcd 0xe58d2000  // str r2, [sp]
    dcd 0xe58d1004  // str r1, [sp, #4]
    dcd 0xe3a01004  // mov r1, #4
    dcd 0xe2800b09  // add r0, r0, #0x2400
    dcd 0xe1a02001  // mov r2, r1
    dcd 0xe3a0301c  // mov r3, #0x1c
    bl TextWindow_Setup
    dcd 0xe28a0fc3  // add r0, sl, #0x30c
    dcd 0xe2800b07  // add r0, r0, #0x1c00
    dcd 0xe5902000  // ldr r2, [r0]
    dcd 0xe1a0100b  // mov r1, fp
    dcd 0xe592201c  // ldr r2, [r2, #0x1c]
    dcd 0xe12fff32  // blx r2
    dcd 0xe1a01000  // mov r1, r0
    dcd 0xe28a0f9f  // add r0, sl, #0x27c
    dcd 0xe2800b09  // add r0, r0, #0x2400
    dcd 0xe3a02003  // mov r2, #3
    bl TextWindow_FillFrame
    dcd 0xe28a0f9f  // add r0, sl, #0x27c
    dcd 0xe2800b09  // add r0, r0, #0x2400
    dcd 0xe3a01010  // mov r1, #0x10
    dcd 0xe1a0200b  // mov r2, fp
    bl TextWindow_SetScrollSpeed
    dcd 0xe59f1304  // ldr r1, [pc, #0x304]
    dcd 0xe28a0054  // add r0, sl, #0x54
    dcd 0xe5911000  // ldr r1, [r1]
    dcd 0xe2800b0b  // add r0, r0, #0x2c00
    dcd 0xe1a042a1  // lsr r4, r1, #5
    dcd 0xe1a01804  // lsl r1, r4, #0x10
    dcd 0xe1a01821  // lsr r1, r1, #0x10
    bl TextRenderer_SetArea0Chr
    dcd 0xe28a0054  // add r0, sl, #0x54
    dcd 0xe2800b0b  // add r0, r0, #0x2c00
    bl TextRenderer_UseArea0
    dcd 0xe59f02dc  // ldr r0, [pc, #0x2dc]
    dcd 0xe5902000  // ldr r2, [r0]
    dcd 0xe2820902  // add r0, r2, #0x8000
    dcd 0xe5d00e60  // ldrb r0, [r0, #0xe60]
    dcd 0xe3500000  // cmp r0, #0
    dcd 0x0a000009  // beq #0x2081314
    dcd 0xe59f12c8  // ldr r1, [pc, #0x2c8]
    dcd 0xe28a0054  // add r0, sl, #0x54
    dcd 0xe58d1000  // str r1, [sp]
    dcd 0xe5925010  // ldr r5, [r2, #0x10]
    dcd 0xe2800b0b  // add r0, r0, #0x2c00
    dcd 0xe28a1c1f  // add r1, sl, #0x1f00
    dcd 0xe3a02012  // mov r2, #0x12
    dcd 0xe3a03001  // mov r3, #1
    dcd 0xe58d5004  // str r5, [sp, #4]
    bl TextRenderer_Print
    dcd 0xe28a0054  // add r0, sl, #0x54
    dcd 0xe1a01804  // lsl r1, r4, #0x10
    dcd 0xe2800b0b  // add r0, r0, #0x2c00
    dcd 0xe1a01821  // lsr r1, r1, #0x10
    bl TextRenderer_SetArea1Chr
    dcd 0xe28a0054  // add r0, sl, #0x54
    dcd 0xe2800b0b  // add r0, r0, #0x2c00
    bl TextRenderer_UseArea1
    dcd 0xe3a05000  // mov r5, #0
    dcd 0xe59f1280  // ldr r1, [pc, #0x280]
    dcd 0xe2450001  // sub r0, r5, #1
    dcd 0xe1d11ff4  // ldrsh r1, [r1, #0xf4]
    dcd 0xe1a0b005  // mov fp, r5
    dcd 0xe1a06005  // mov r6, r5
    dcd 0xe1a07005  // mov r7, r5
    dcd 0xe1510000  // cmp r1, r0
    dcd 0x0a000056  // beq #0x20814b4
    dcd 0xe28a0054  // add r0, sl, #0x54
    dcd 0xe58d000c  // str r0, [sp, #0xc]
    dcd 0xe28a0f9f  // add r0, sl, #0x27c
    dcd 0xe28a1f8a  // add r1, sl, #0x228
    dcd 0xe58d0008  // str r0, [sp, #8]
    dcd 0xe3e00000  // mvn r0, #0
    dcd 0xe2814b09  // add r4, r1, #0x2400
    dcd 0xe58d0010  // str r0, [sp, #0x10]
    dcd 0xe59f0244  // ldr r0, [pc, #0x244]
    dcd 0xe3a01018  // mov r1, #0x18
    dcd 0xe029019b  // mla sb, fp, r1, r0
    dcd 0xe5991004  // ldr r1, [sb, #4]
    dcd 0xe59d0010  // ldr r0, [sp, #0x10]
    dcd 0xe1510000  // cmp r1, r0
    dcd 0x0a000029  // beq #0x208143c
    dcd 0xe59f022c  // ldr r0, [pc, #0x22c]
    dcd 0xe3a02016  // mov r2, #0x16
    dcd 0xe58d0000  // str r0, [sp]
    dcd 0xe5991010  // ldr r1, [sb, #0x10]
    dcd 0xe59d000c  // ldr r0, [sp, #0xc]
    dcd 0xe58d1004  // str r1, [sp, #4]
    dcd 0xe59d1008  // ldr r1, [sp, #8]
    dcd 0xe2800b0b  // add r0, r0, #0x2c00
    dcd 0xe2811b09  // add r1, r1, #0x2400
    dcd 0xe1a03005  // mov r3, r5
    bl TextRenderer_Print
    dcd 0xe58d6000  // str r6, [sp]
    dcd 0xe3a00001  // mov r0, #1
    dcd 0xe58d0004  // str r0, [sp, #4]
    dcd 0xe3a0001c  // mov r0, #0x1c
    dcd 0xe0080096  // mul r8, r6, r0
    dcd 0xe1a03106  // lsl r3, r6, #2
    dcd 0xe5991004  // ldr r1, [sb, #4]
    dcd 0xe0840008  // add r0, r4, r8
    dcd 0xe3a02000  // mov r2, #0
    dcd 0xe2833020  // add r3, r3, #0x20
    bl Icon_LoadGraphic
    dcd 0xe08a0008  // add r0, sl, r8
    dcd 0xe2801a02  // add r1, r0, #0x2000
    dcd 0xe3a00a02  // mov r0, #0x2000
    dcd 0xe581062c  // str r0, [r1, #0x62c]
    dcd 0xe1a00185  // lsl r0, r5, #3
    dcd 0xe2800008  // add r0, r0, #8
    dcd 0xe1a00400  // lsl r0, r0, #8
    dcd 0xe5810630  // str r0, [r1, #0x630]
    dcd 0xe3a00003  // mov r0, #3
    dcd 0xe5c10638  // strb r0, [r1, #0x638]
    dcd 0xe0840008  // add r0, r4, r8
    dcd 0xe2800004  // add r0, r0, #4
    dcd 0xe3a01001  // mov r1, #1
    bl UiPos_SetVisible
    dcd 0xe59d0008  // ldr r0, [sp, #8]
    dcd 0xe0841008  // add r1, r4, r8
    dcd 0xe2800b09  // add r0, r0, #0x2400
    bl TextWindow_AddItem
    dcd 0xe2860001  // add r0, r6, #1
    dcd 0xe20060ff  // and r6, r0, #0xff
    dcd 0xe3a00018  // mov r0, #0x18
    dcd 0xe0000097  // mul r0, r7, r0
    dcd 0xe59f1180  // ldr r1, [pc, #0x180]
    dcd 0xe1d9c0f0  // ldrsh ip, [sb]
    dcd 0xe59f2178  // ldr r2, [pc, #0x178]
    dcd 0xe5998004  // ldr r8, [sb, #4]
    dcd 0xe182c0b0  // strh ip, [r2, r0]
    dcd 0xe0811000  // add r1, r1, r0
    dcd 0xe5993008  // ldr r3, [sb, #8]
    dcd 0xe5818004  // str r8, [r1, #4]
    dcd 0xe599200c  // ldr r2, [sb, #0xc]
    dcd 0xe5813008  // str r3, [r1, #8]
    dcd 0xe581200c  // str r2, [r1, #0xc]
    dcd 0xe5990010  // ldr r0, [sb, #0x10]
    dcd 0xe5992014  // ldr r2, [sb, #0x14]
    dcd 0xe5810010  // str r0, [r1, #0x10]
    dcd 0xe2870001  // add r0, r7, #1
    dcd 0xe20070ff  // and r7, r0, #0xff
    dcd 0xe2850002  // add r0, r5, #2
    dcd 0xe20050ff  // and r5, r0, #0xff
    dcd 0xe28b0001  // add r0, fp, #1
    dcd 0xe200b0ff  // and fp, r0, #0xff
    dcd 0xe3a00018  // mov r0, #0x18
    dcd 0xe5812014  // str r2, [r1, #0x14]
    dcd 0xe001009b  // mul r1, fp, r0
    dcd 0xe59f011c  // ldr r0, [pc, #0x11c]
    dcd 0xe19010f1  // ldrsh r1, [r0, r1]
    dcd 0xe59d0010  // ldr r0, [sp, #0x10]
    dcd 0xe1510000  // cmp r1, r0
    dcd 0x1affffb0  // bne #0x2081378
    dcd 0xe28a0f9f  // add r0, sl, #0x27c
    dcd 0xe2800b09  // add r0, r0, #0x2400
    dcd 0xe1a01087  // lsl r1, r7, #1
    bl TextWindow_SetRows
    dcd 0xe1a00c07  // lsl r0, r7, #0x18
    dcd 0xe28a1f69  // add r1, sl, #0x1a4
    dcd 0xe28a2f59  // add r2, sl, #0x164
    dcd 0xe1a04c40  // asr r4, r0, #0x18
    dcd 0xe2810b09  // add r0, r1, #0x2400
    dcd 0xe2821b09  // add r1, r2, #0x2400
    dcd 0xe3a02002  // mov r2, #2
    dcd 0xe3a03005  // mov r3, #5
    dcd 0xe58d4000  // str r4, [sp]
    bl ListCursor_Init
    dcd 0xe3a02001  // mov r2, #1
    dcd 0xe28a0f45  // add r0, sl, #0x114
    dcd 0xe1a03002  // mov r3, r2
    dcd 0xe2800b09  // add r0, r0, #0x2400
    dcd 0xe3a01000  // mov r1, #0
    dcd 0xe58d2000  // str r2, [sp]
    bl ConsObj_Load
    dcd 0xe28a0e52  // add r0, sl, #0x520
    dcd 0xe28a1f45  // add r1, sl, #0x114
    dcd 0xe2800a02  // add r0, r0, #0x2000
    dcd 0xe2811b09  // add r1, r1, #0x2400
    dcd 0xe3a02004  // mov r2, #4
    bl CellSprite_LoadCells
    dcd 0xe3a00a01  // mov r0, #0x1000
    dcd 0xe28a1a02  // add r1, sl, #0x2000
    dcd 0xe5810524  // str r0, [r1, #0x524]
    dcd 0xe5810528  // str r0, [r1, #0x528]
    dcd 0xe2602eff  // rsb r2, r0, #0xff0
    dcd 0xe28a0c25  // add r0, sl, #0x2500
    dcd 0xe1c025b4  // strh r2, [r0, #0x54]
    dcd 0xe3e0200b  // mvn r2, #0xb
    dcd 0xe1c025b6  // strh r2, [r0, #0x56]
    dcd 0xe3a02020  // mov r2, #0x20
    dcd 0xe1c025b8  // strh r2, [r0, #0x58]
    dcd 0xe3a02018  // mov r2, #0x18
    dcd 0xe1c025ba  // strh r2, [r0, #0x5a]
    dcd 0xe3a00000  // mov r0, #0
    dcd 0xe5c10560  // strb r0, [r1, #0x560]
    dcd 0xe5c10510  // strb r0, [r1, #0x510]
    dcd 0xe3a00001  // mov r0, #1
    dcd 0xe1a01000  // mov r1, r0
    dcd 0xe1a02000  // mov r2, r0
    bl Fade_Start
    dcd 0xe3a02000  // mov r2, #0
    dcd 0xe28a1a02  // add r1, sl, #0x2000
    dcd 0xe1a0000a  // mov r0, sl
    dcd 0xe5c12511  // strb r2, [r1, #0x511]
    dcd 0xe5c12512  // strb r2, [r1, #0x512]
    dcd 0xe28dd038  // add sp, sp, #0x38
    dcd 0xe8bd8ff8  // pop {r3, r4, r5, r6, r7, r8, sb, sl, fp, pc}
    dcd vtbl_Shop49
    dcd _ZTV11UiTouchBase+0x8
    dcd _ZTV12UiButtonBase+0x8
    dcd _ZTV12UiButtonBase+0x24
    dcd _ZTV13UiTouchButton+0x8
    dcd _ZTV13UiTouchButton+0x24
    dcd vtbl_ArrayU8_92
    dcd _ZN12UiIconSpriteD1Ev
    dcd UiIconSprite_Construct
    dcd 0x04000008  // streq r0, [r0], #-8
    dcd g_VramFreeOffset
    dcd g_GameData
    dcd s_Txt_Shop49_Construct_0
    dcd s_Shop49_Construct_0
    dcd s_Goods_Thomas
    dcd s_Txt_Shop49_Construct_1
    dcd g_Shop49EntriesShown
}

#if 0  /* [SH, SH2] real-class draft, 99.7 %: only the loop test multiply differs (ROM mul, here smulbb; unsolved.md "Shop constructors"). Needs s_Shop49_Construct_0 / s_Goods_Thomas declared non-const; rename to _ZN11ShopState49C1EP12StateMachinei */
}  // extern "C"
struct TalkArg49 : TalkArg {
    TalkArg49() {
        unk0 = 1;
        sub = TalkArgSub(0x2e, -1, 0x2e, -1, 0, 0, 5);
    }
};

struct ShopBase49 {
    void *vtable;
    u8 rest[0x250C];

    ShopBase49(StateMachine *owner, const TalkArg &arg) {
        TalkScreenMain_Construct((TalkScreenState *)this, owner, 0x49, (TalkArg *)&arg, 3);
        vtable = vtbl_Shop49;
    }
};

struct ShopCells {
    ConsObj obj;
    ShopCells() { ConsObj_Construct(&obj); }
};

struct ShopCloseButton {
    u8 raw[0x40];
    ShopCloseButton() {
        UiButton *p = (UiButton *)this;
        shopctor::UiButtonSprite_Construct(p);
        p->touch.vtable = (_ZTV11UiTouchBase + 0x8);
        p->touch.x = 0;
        p->touch.y = 0;
        p->touch.w = 0;
        p->touch.h = 0;
        p->touch.state = 0;
        *(void **)this = (_ZTV12UiButtonBase + 0x8);
        p->touch.vtable = (_ZTV12UiButtonBase + 0x24);
        *(void **)this = (_ZTV13UiTouchButton + 0x8);
        p->touch.vtable = (_ZTV13UiTouchButton + 0x24);
    }
};

struct ShopCursorButton {
    u8 raw[0x40];
    ShopCursorButton() {
        UiButton *p = (UiButton *)this;
        shopctor::UiButtonSprite_ConstructAt(p, 0, 0, 0, 0, 0);
        p->touch.vtable = (_ZTV11UiTouchBase + 0x8);
        p->touch.x = -16;
        p->touch.y = -4;
        p->touch.w = 16;
        p->touch.h = 16;
        p->touch.state = 0;
        *(void **)p = (_ZTV12UiButtonBase + 0x8);
        p->touch.vtable = (_ZTV12UiButtonBase + 0x24);
    }
};

struct ShopNameBuf {
    void *vtable;
    u8 rest[0x5C];
    ShopNameBuf() : vtable(vtbl_ArrayU8_92) {}
};

struct IconRaw49 { u32 raw[7]; };
struct ShopIcons3 {
    IconRaw49 icons[3];
    ~ShopIcons3() {}
    ShopIcons3() { __cxa_vec_ctor(icons, 3, 0x1c, (void *(*)(void *))UiIconSprite_Construct, _ZN12UiIconSpriteD1Ev); }
};

struct ShopWindow {
    u8 raw[0x5D8];
    ShopWindow() { TextWindow_Construct((TextWindow *)this, 1); }
};

struct ShopText {
    u8 raw[0x30];
    ShopText() { TextRenderer_Construct((TextRenderer *)this, 1); }
};

class ShopState49 : public ShopBase49 {
public:
    u8 started;
    u8 active;
    u8 fading;
    u8 pad2513;
    ShopCells cells2514;
    ShopCloseButton button2520;
    u8 leaving;
    u8 pad2561[3];
    ShopCursorButton cursor;
    ShopStock stock;
    ShopNameBuf buf;
    ShopIcons3 icons;
    ShopWindow window;
    ShopText text;
    int nextState;
    int leaveState;

    ShopState49(StateMachine *owner, int next);
};

SHOP_ASSERT_OFFSET(ShopState49, nextState, 0x2C84);
SHOP_ASSERT_OFFSET(ShopState49, icons, 0x2628);

/* address 0x02081078 */
ShopState49::ShopState49(StateMachine *owner, int next) : ShopBase49(owner, TalkArg49()), nextState(next) {
    Shop49 *self = (Shop49 *)this;
    REG_BG0CNT = (REG_BG0CNT & ~3) | 2;
    TextWindow_Setup(&self->window, 4, 4, 0x1c, 0x14, 0x40);
    TextWindow_FillFrame(&self->window, &self->screen.Arr()->At(0), 3);
    TextWindow_SetScrollSpeed(&self->window, 0x10, 0);
    u32 chr = g_VramFreeOffset >> 5;
    TextRenderer_SetArea0Chr(&self->text, chr);
    TextRenderer_UseArea0(&self->text);
    if (g_GameData->language) {
        TextRenderer_Print(&self->text, &self->screen, 0x12, 1, s_Txt_Shop49_Construct_0, g_GameData->money);
    }
    TextRenderer_SetArea1Chr(&self->text, chr);
    TextRenderer_UseArea1(&self->text);
    u8 y = 0;
    u8 i = 0;
    u8 icon = 0;
    u8 n = 0;
    if (s_Shop49_Construct_0.items[0].text != -1) {
        do {
            if (s_Goods_Thomas[i].icon.id != -1) {
                TextRenderer_Print(&self->text, &self->window, 0x16, y, s_Txt_Shop49_Construct_1, s_Goods_Thomas[i].price);
                Icon_LoadGraphic((IconSpriteView *)&icons.icons[icon], s_Goods_Thomas[i].icon.id, 0, icon * 4 + 0x20, icon, 1);
                self->icons[icon].pos.x = 0x2000;
                self->icons[icon].pos.y = (y * 8 + 8) << 8;
                self->icons[icon].pos.unkC = 3;
                ((IconSpriteView *)&icons.icons[icon])->SetVisible(1);
                TextWindow_AddItem(&self->window, (IconSpriteView *)&icons.icons[icon]);
                icon++;
            }
            g_Shop49EntriesShown[n] = s_Goods_Thomas[i];
            n++;
            y += 2;
            i++;
        } while (s_Goods_Thomas[i].text != -1);
    }
    TextWindow_SetRows(&self->window, n * 2);
    ListCursor_Init(&self->stock.cursor, &self->cursor, 2, 5, n);
    ConsObj_Load(&self->cells2514, 0, 1, 1, 1);
    CellSprite_LoadCells(&self->button2520, &self->cells2514, 4);
    self->button2520.pos.x = 0x1000;
    self->button2520.pos.y = 0x1000;
    self->button2520.touch.x = -16;
    self->button2520.touch.y = -12;
    self->button2520.touch.w = 0x20;
    self->button2520.touch.h = 0x18;
    self->leaving = 0;
    self->started = 0;
    Fade_Start(1, 1, 1);
    self->active = 0;
    self->fading = 0;
}
extern "C" {
#endif

/* Inline destructor body (members in reverse order, then the talk window base). */
static inline void Shop49_Destroy(Shop49 *self) {
    HeapArrayU8_Destroy(&self->text.buf);
    HeapArrayU16_Dtor2(&self->window.frame.arr);
    SizeBase_Dtor(&self->window.frame);
    HeapArrayU16_Dtor2(&self->window.screen.arr);
    SizeBase_Dtor(&self->window.screen);
    __cxa_vec_cleanup(self->icons, 3, sizeof(IconSpriteView), _ZN12UiIconSpriteD1Ev);
    self->cells2514.Destroy();
    TalkScreenMain_DtorBody(self);
}

/* Redraws the player's money (not in language 0). */
static inline void Shop49_DrawMoney(Shop49 *self) {
    TextRenderer_UseArea0(&self->text);
    if (g_GameData->language) {
        TextRenderer_PrintAt(&self->text, g_VramFreeOffset >> 5, &self->screen, 0x12, 1, s_Txt_Shop49_Construct_0,
                      g_GameData->money);
    }
    TextRenderer_UseArea1(&self->text);
}

/* D1 */
// 0x020815d0
Shop49 *Shop49_Dtor(Shop49 *self) {
    Shop49_Destroy(self);
    return self;
}

/* D0 */
// 0x02081694
Shop49 *Shop49_DeletingDtor(Shop49 *self) {
    Shop49_Destroy(self);
    _ZdlPv(self);
    return self;
}

/*
 * Update: shows the name of the entry under the cursor once, leaves (script 0x40D) when the
 * list returns -1, buys the chosen entry if the money suffices (else script 0x40E).
 */
// 0x02081760
int Shop49_Update(Shop49 *self, ShopScene *scene) {
    if (TalkScreenMain_Update(self, scene)) {
        return 1;
    }
    if (Fade_IsActive(0)) {
        return 0;
    }
    if (ScriptRunner_IsRunning(&scene->runner)) {
        return 0;
    }
    Shop49_DrawMoney(self);
    self->active = 1;
    if (!self->started) {
        self->started = 1;
        return 0;
    }
    TextWindow_Update(&self->window, 1);
    int idx;
    s8 sel = self->stock.cursor.selected;
    idx = ListCursor_Update(&self->stock.cursor, &self->window, 1);
    if (self->stock.cursor.unk18 == 0) {
        self->stock.cursor.unk18 = 1;
        int item = g_Shop49EntriesShown[idx].icon.id;
        if (item != -1) {
            Item it;
            it.id = item;
            it.variant = g_Shop49EntriesShown[idx].icon.variant;
            it.unk3 = 1;
            if (_Z12Item_GetNamePK4ItemPc(&it, &self->buf.At(0))) {
                StateMachine_Post(self->owner, 8, (u32)&self->buf.At(0), 0, 0, 0);
            }
        }
    }
    if (idx == -1) {
        self->leaveState = self->nextState;
        self->leaving = 1;
        self->active = 0;
        Shop_RunScript(scene, 0x40d);
        return 1;
    }
    if (sel != -1) {
        if (!Shop_CanAfford(&self->stock, g_Shop49EntriesShown[sel].price)) {
            Shop_RunScript(scene, 0x40e);
            self->stock.cursor.selected = -1;
        } else {
            Shop49_Buy(self, scene, &g_Shop49EntriesShown[sel]);
            Shop49_DrawMoney(self);
            self->stock.cursor.selected = -1;
        }
    }
    return 0;
}

/* Draw */
// 0x02081ad4
void Shop49_Draw(Shop49 *self) {
    TalkScreenMain_DrawMain(self);
    ListCursor_DrawSprite(&self->stock.cursor, &self->cursor);
    TextWindow_Draw(&self->window, 1);
}

/* vfunc14: VRAM loads */
// 0x02081b08
void Shop49_LoadVram(Shop49 *self) {
    TalkScreenMain_VBlank(self);
    TextWindow_LoadVram(&self->window);
}

/* vfunc18: once leaving, fades out and changes to the next state one call later. */
// 0x02081b24
void Shop49_Leave(Shop49 *self, ShopScene *scene) {
    if (Fade_IsActive(0)) {
        return;
    }
    if (self->leaving && self->active) {
        if (!self->fading) {
            Fade_Start(6, 1, 1);
            Fade_Start(6, 1, 0);
            self->fading = 1;
        } else {
            StateArg arg;
            arg.unk0 = 0;
            StateMachine_ChangeState(self->owner, self->leaveState, &arg, 0);
            return;
        }
    }
    TalkScreenMain_PostVBlank(self, scene);
}

/* Effect of eating meal `n`: (Stamina_Add amount, Fatigue_Add amount), script. */
#define SHOP49_MEAL(n, a, b, script)                                         \
    if (e->text == (n)) {                                                   \
        Stamina_Add(a);                                                   \
        Fatigue_Add(b);                                                   \
        Shop_RunScript(scene, script);                                      \
    }

/* Buys meal `e`: its effect, then pays and marks it bought. */
// 0x02081bd0
void Shop49_Buy(Shop49 *self, ShopScene *scene, const ShopEntry *e) {
    SHOP49_MEAL(0, 1, 0, 0x40b)
    SHOP49_MEAL(1, 5, -3, 0x40c)
    SHOP49_MEAL(2, 5, -20, 0x40b)
    AddMoney(-e->price);
    Shop_ApplyPurchase(&self->stock, e->item);
    self->stock.cursor.unk18 = 0;
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void Shop49_Dtor(void);
void Shop49_DeletingDtor(void);
void Shop49_Update(void);
void TalkScreenMain_Draw(void);
void Shop49_Draw(void);
void Shop49_LoadVram(void);
void Shop49_Leave(void);
void State_DefaultOnNewDay(void);
void State_DefaultVfunc20(void);
void State_DefaultVfunc24(void);
void TalkState_OnMessage(void);
void ArrayU8x92_Dtor(void);
void ArrayU8x92_DeletingDtor(void);
void _ZN5ArrayIhLi92EE5BeginEv(void);
void _ZNK5ArrayIhLi92EE5BeginEv(void);
void _ZN5ArrayIhLi92EE3EndEv(void);
void _ZNK5ArrayIhLi92EE3EndEv(void);
void _ZNK5ArrayIhLi92EE4SizeEv(void);
void _ZN5ArrayIhLi92EE2AtEi(void);
void _ZNK5ArrayIhLi92EE2AtEi(void);
void _ZNK5ArrayIhLi92EE6OffsetEv(void);
void StateMsg_Dtor(void);
void StateMsg_DeletingDtor(void);
void ConsObj_Dtor(void);
void ConsObj_DeletingDtor(void);
void _ZN12UiButtonBaseD1Ev(void);
void _ZN12UiButtonBaseD0Ev(void);
void _ZN12UiButtonBase4DrawEv(void);
void _ZN12UiButtonBase6UpdateEv(void);
void _ZN12UiButtonBase7VFunc10Ev(void);
void _ZThn48_N12UiButtonBaseD1Ev(void);
void _ZThn48_N12UiButtonBaseD0Ev(void);
void _ZN11UiTouchBaseD1Ev(void);
void _ZN11UiTouchBaseD0Ev(void);
void HeapArrayU8_Dtor(void);
void HeapArrayU8_DeletingDtor(void);
void HeapArrayU8_Begin(void);
void HeapArrayU8_BeginConst(void);
void HeapArrayU8_End(void);
void HeapArrayU8_EndConst(void);
void HeapArrayU8_Size(void);
void HeapArrayU8_At(void);
void HeapArrayU8_AtConst(void);
void HeapArrayU8_Offset(void);
void Vt02174868_Dtor(void);
void Vt02174868_DeletingDtor(void);
void HeapArrayU16_Dtor(void);
void HeapArrayU16_DeletingDtor(void);
void _ZN9HeapArrayItE5BeginEv(void);
void _ZNK9HeapArrayItE5BeginEv(void);
void _ZN9HeapArrayItE3EndEv(void);
void _ZNK9HeapArrayItE3EndEv(void);
void _ZNK9HeapArrayItE4SizeEv(void);
void _ZN9HeapArrayItE2AtEi(void);
void _ZNK9HeapArrayItE2AtEi(void);
void _ZNK9HeapArrayItE6OffsetEv(void);
#pragma explicit_zero_data on
extern const MenuTemplates s_Shop49_Construct_0 = { { { 0, 4 }, { 0, 3 }, { 0, 2 } }, { { 6 }, { 5 }, { 2 }, { 4 }, { 3 } } };
extern const ShopEntry s_Goods_Thomas[] = {
    {  0, { 345, 0 }, 0,   100, -1 },
    {  1, { 92, 0 },  0,  1000, -1 },
    {  2, { 338, 0 }, 0, 10000, -1 },
    { -1, { -1, 0 },  0,     0, -1 },
};
u32 data_02188488[] = {
    0xffff0000, 0x00000002, 0x00000000, 0x00000004, 0x00000000, 0x00000000,
};
void *vtbl_Shop49[] = {
    (void *)Shop49_Dtor, (void *)Shop49_DeletingDtor, (void *)Shop49_Update,
    (void *)TalkScreenMain_Draw, (void *)Shop49_Draw, (void *)Shop49_LoadVram,
    (void *)Shop49_Leave, (void *)State_DefaultOnNewDay, (void *)State_DefaultVfunc20,
    (void *)State_DefaultVfunc24, (void *)TalkState_OnMessage, NULL,
    NULL, (void *)ArrayU8x92_Dtor, (void *)ArrayU8x92_DeletingDtor,
    (void *)_ZN5ArrayIhLi92EE5BeginEv, (void *)_ZNK5ArrayIhLi92EE5BeginEv, (void *)_ZN5ArrayIhLi92EE3EndEv,
    (void *)_ZNK5ArrayIhLi92EE3EndEv, (void *)_ZNK5ArrayIhLi92EE4SizeEv, (void *)_ZN5ArrayIhLi92EE2AtEi,
    (void *)_ZNK5ArrayIhLi92EE2AtEi, (void *)_ZNK5ArrayIhLi92EE6OffsetEv, NULL,
    NULL, (void *)StateMsg_Dtor, (void *)StateMsg_DeletingDtor,
    NULL, NULL, (void *)ConsObj_Dtor,
    (void *)ConsObj_DeletingDtor, NULL, NULL,
    (void *)_ZN12UiButtonBaseD1Ev, (void *)_ZN12UiButtonBaseD0Ev, (void *)_ZN12UiButtonBase4DrawEv,
    (void *)_ZN12UiButtonBase6UpdateEv, (void *)_ZN12UiButtonBase7VFunc10Ev, NULL,
    NULL, (void *)_ZThn48_N12UiButtonBaseD1Ev, (void *)_ZThn48_N12UiButtonBaseD0Ev,
    NULL, NULL, (void *)_ZN11UiTouchBaseD1Ev,
    (void *)_ZN11UiTouchBaseD0Ev, NULL, NULL,
    (void *)HeapArrayU8_Dtor, (void *)HeapArrayU8_DeletingDtor, (void *)HeapArrayU8_Begin,
    (void *)HeapArrayU8_BeginConst, (void *)HeapArrayU8_End, (void *)HeapArrayU8_EndConst,
    (void *)HeapArrayU8_Size, (void *)HeapArrayU8_At, (void *)HeapArrayU8_AtConst,
    (void *)HeapArrayU8_Offset, NULL, NULL,
    (void *)Vt02174868_Dtor, (void *)Vt02174868_DeletingDtor, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    (void *)HeapArrayU16_Dtor, (void *)HeapArrayU16_DeletingDtor, (void *)_ZN9HeapArrayItE5BeginEv,
    (void *)_ZNK9HeapArrayItE5BeginEv, (void *)_ZN9HeapArrayItE3EndEv, (void *)_ZNK9HeapArrayItE3EndEv,
    (void *)_ZNK9HeapArrayItE4SizeEv, (void *)_ZN9HeapArrayItE2AtEi, (void *)_ZNK9HeapArrayItE2AtEi,
    (void *)_ZNK9HeapArrayItE6OffsetEv,
};
char s_Txt_Shop49_Construct_0[] = "%10dG";
char s_Txt_Shop49_Construct_1[] = "%6dG";
u32 g_Shop49EntriesShown[1];
u32 data_021c0ccc[1];
u32 data_021c0cd0[2];
u32 data_021c0cd8[14];
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
