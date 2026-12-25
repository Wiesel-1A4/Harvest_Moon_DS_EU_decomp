// mwcc: 2.0/base -lang c99
// Based on pret/pokediamond's NitroSDK decompilation; _start (dsd: Entry) differs in SDK 3.0 and was
// written from the binary.
#include "nitro/nitro.h"
#include "nitro/MI_uncompress.h"

// dsd's names for crt0 symbols (dsd finds them by name, so they keep these names):
//   Entry = _start, AutoloadCallback = _start_AutoloadDoneCallback, main = NitroMain,
//   BuildInfo (0x02000b78, data) = _start_ModuleParams
extern void main(void);
extern void SDK_IRQ_STACKSIZE(void);
extern void OS_IrqHandler(void);
extern void __call_static_initializers(void);
extern void _fp_init(void);

void AutoloadCallback(void *argv[]);
static void init_cp15(void);
static void do_autoload(void);
static void INITi_CpuClear32(register u32 data, register void *destp, register u32 size);
void NitroStartUp(void);

// _start_ModuleParams (dsd: BuildInfo) is referenced by its address: the ROM has no relocation for it
#define OSi_MODULE_PARAMS 0x02000b78

// 0x02000800
asm void Entry(void)
{
    // disable interrupts (IME = 0)
    mov r12, #HW_IOREG
    str r12, [r12, #0x208]      // REG_IME

    bl init_cp15

    // SVC mode stack
    mov r0, #OS_PROCMODE_SVC
    msr cpsr_c, r0
    ldr r0, =SDK_AUTOLOAD_DTCM_START
    add r0, r0, #0x3fc0
    mov sp, r0

    // IRQ mode stack
    mov r0, #OS_PROCMODE_IRQ
    msr cpsr_c, r0
    ldr r0, =SDK_AUTOLOAD_DTCM_START
    add r0, r0, #0x3fc0
    sub r0, r0, #HW_SVC_STACK_SIZE
    sub sp, r0, #4
    ldr r1, =SDK_IRQ_STACKSIZE
    sub r1, r0, r1

    // system mode stack
    mov r0, #OS_PROCMODE_SYS
    msr cpsr_fsxc, r0
    sub sp, r1, #4

    // clear DTCM, palettes and OAM
    mov r0, #0
    ldr r1, =SDK_AUTOLOAD_DTCM_START
    mov r2, #HW_DTCM_SIZE
    bl INITi_CpuClear32

    mov r0, #0
    ldr r1, =HW_PLTT
    mov r2, #HW_PLTT_SIZE
    bl INITi_CpuClear32

    mov r0, #0x0200
    ldr r1, =HW_OAM
    mov r2, #HW_OAM_SIZE
    bl INITi_CpuClear32

    // decompress the static module, then load the autoload blocks
    ldr r1, =OSi_MODULE_PARAMS
    ldr r0, [r1, #20]
    bl MIi_UncompressBackward
    bl do_autoload

    // clear the static .bss (bounds from the module parameters)
    ldr r0, =OSi_MODULE_PARAMS
    ldr r1, [r0, #12]
    ldr r2, [r0, #16]
    mov r3, r1
    mov r0, #0
@clear_bss:
    cmp r1, r2
    strcc r0, [r1], #4
    bcc @clear_bss

    bic r1, r3, #HW_CACHE_LINE_SIZE - 1
@flush_bss:
    mcr p15, 0, r0, c7, c10, 4  // drain write buffer
    mcr p15, 0, r1, c7, c5, 1   // invalidate instruction cache line
    mcr p15, 0, r1, c7, c14, 1  // clean and invalidate data cache line
    add r1, r1, #HW_CACHE_LINE_SIZE
    cmp r1, r2
    blt @flush_bss

    ldr r1, =HW_COMPONENT_PARAM
    str r0, [r1]

    // IRQ handler vector in DTCM
    ldr r1, =SDK_AUTOLOAD_DTCM_START
    add r1, r1, #0x3fc0
    add r1, r1, #HW_DTCM_SYSRV_OFS_INTR_VECTOR
    ldr r0, =OS_IrqHandler
    str r0, [r1]

    bl _fp_init
    bl NitroStartUp
    bl __call_static_initializers

    ldr r1, =main
    ldr lr, =HW_RESET_VECTOR
    bx r1
}

// 0x02000928
static asm void INITi_CpuClear32(register u32 data, register void *destp, register u32 size)
{
    add r12, r1, r2
@L2000940:
    cmp r1, r12
    stmltia r1!, {r0}
    blt @L2000940
    bx lr
}

// 0x02000940
asm void MIi_UncompressBackward(register void *bottom)
{
    cmp r0, #0
    beq @L20009F8
    stmfd sp!, {r4-r7}
    ldmdb r0, {r1-r2}
    add r2, r0, r2
    sub r3, r0, r1, lsr #24
    bic r1, r1, #0xff000000
    sub r1, r0, r1
    mov r4, r2
@L2000974:
    cmp r3, r1
    ble @L20009D4
    ldrb r5, [r3, #-1]!
    mov r6, #8
@L2000984:
    subs r6, r6, #1
    blt @L2000974
    tst r5, #0x80
    bne @L20009A0

    ldrb r0, [r3, #-1]!
    strb r0, [r2, #-1]!
    b @L20009C8
@L20009A0:
    ldrb r12, [r3, #-1]!
    ldrb r7, [r3, #-1]!
    orr r7, r7, r12, lsl #8
    bic r7, r7, #0xf000
    add r7, r7, #0x0002
    add r12, r12, #0x0020
@L20009B8:
    ldrb r0, [r2, r7]
    strb r0, [r2, #-1]!
    subs r12, r12, #0x0010
    bge @L20009B8
@L20009C8:
    cmp r3, r1
    mov r5, r5, lsl #1
    bgt @L2000984
@L20009D4:
    mov r0, #0
    bic r3, r1, #HW_CACHE_LINE_SIZE - 1
@L20009DC:
    mcr p15, 0, r0, c7, c10, 4 //Drain Write Buffer
    mcr p15, 0, r3, c7, c5, 1 //Invalidate Instruction Cache Line VA
    mcr p15, 0, r3, c7, c14, 1 //Clean and Invalidate Data Cache Line VA
    add r3, r3, #HW_CACHE_LINE_SIZE
    cmp r3, r4
    blt @L20009DC

    ldmfd sp!, {r4-r7}
@L20009F8:
    bx lr
}

// 0x020009fc
static asm void do_autoload(void)
{
    ldr r0, =OSi_MODULE_PARAMS
    ldr r1, [r0, #0]
    ldr r2, [r0, #4]
    ldr r3, [r0, #8]

@L2000A0C:
    cmp r1, r2
    beq @L2000A6C

    ldr r5, [r1], #4
    ldr r7, [r1], #4
    add r6, r5, r7
    mov r4, r5
@L2000A24:
    cmp r4, r6
    ldrmi r7, [r3], #4
    strmi r7, [r4], #4
    bmi @L2000A24

    //fill bss with 0
    ldr r7, [r1], #4
    add r6, r4, r7
    mov r7, #0
@L2000A40:
    cmp r4, r6
    strcc r7, [r4], #4
    bcc @L2000A40

    bic r4, r5, #HW_CACHE_LINE_SIZE - 1
@L2000A50:
    mcr p15, 0, r7, c7, c10, 4 //Drain Write Buffer
    mcr p15, 0, r4, c7, c5, 1 //Invalidate Instruction Cache Line VA
    mcr p15, 0, r4, c7, c14, 1 //Clean and Invalidate Data Cache Line VA
    add r4, r4, #HW_CACHE_LINE_SIZE
    cmp r4, r6
    blt @L2000A50

    b @L2000A0C

@L2000A6C:
    b AutoloadCallback
}

// 0x02000a84
asm void AutoloadCallback(void *argv[])
{
    bx lr
}

#define SET_PROTECTION_A(id, addr, size)        ldr r0, =(addr|HW_C6_PR_##size|HW_C6_PR_ENABLE)
#define SET_PROTECTION_B(id, addr, size)        mcr p15, 0, r0, c6, id, 0
#define REGION_BIT(a,b,c,d,e,f,g,h)     (((a)<<0)|((b)<<1)|((c)<<2)|((d)<<3)|((e)<<4)|((f)<<5)|((g)<<6)|((h)<<7))
#define REGION_ACC(a,b,c,d,e,f,g,h)     (((a)<<0)|((b)<<4)|((c)<<8)|((d)<<12)|((e)<<16)|((f)<<20)|((g)<<24)|((h)<<28))
// 0x02000a88
static asm void init_cp15(void)
{
    //Disable TCM/Cache/Protection Unit
    mrc p15, 0, r0, c1, c0, 0 //Save Control Register

    /*
     * The following bits are disabled
     * * Instruction Cache
     * * Data/Unified Cache
     * * ITCM
     * * DTCM
     * * ITCM Load Mode
     * * DTCM Load Mode
     * * LD Interwork Disable
     * * Protection Unit Enable
     */
    ldr r1, =0x000f9005
    bic r0, r0, r1
    mcr p15, 0, r0, c1, c0, 0 //Set Control Register

    //Disable Cache
    mov r0, #0
    mcr p15, 0, r0, c7, c5, 0 //Invalidate Entire Instruction Cache
    mcr p15, 0, r0, c7, c6, 0 //Invalidate Entire Data Cache

    mcr p15, 0, r0, c7, c10, 4 //Drain Write Buffer

    SET_PROTECTION_A(c0, HW_IOREG, 64MB) //Protection Unit Unified Region
    SET_PROTECTION_B(c0, HW_IOREG, 64MB)

    SET_PROTECTION_A(c1, HW_MAIN_MEM, 8MB)
    SET_PROTECTION_B(c1, HW_MAIN_MEM, 8MB)

    SET_PROTECTION_A(c2, HW_MAIN_MEM_SUB, 128KB)
    SET_PROTECTION_B(c2, HW_MAIN_MEM_SUB, 128KB)

    SET_PROTECTION_A(c3, HW_CTRDG_ROM, 128MB)
    SET_PROTECTION_B(c3, HW_CTRDG_ROM, 128MB)

    ldr r0, =SDK_AUTOLOAD_DTCM_START
    orr r0, r0, #0x1a
    orr r0, r0, #1
    SET_PROTECTION_B(c4, HW_DTCM, 16KB)

    SET_PROTECTION_A(c5, HW_ITCM_IMAGE, 16MB)
    SET_PROTECTION_B(c5, HW_ITCM_IMAGE, 16MB)

    SET_PROTECTION_A(c6, HW_BIOS, 32KB)
    SET_PROTECTION_B(c6, HW_BIOS, 32KB)

    SET_PROTECTION_A(c7, HW_MAIN_MEM_SHARED, 4KB)
    SET_PROTECTION_B(c7, HW_MAIN_MEM_SHARED, 4KB)

    mov r0, #HW_C9_TCMR_32MB
    mcr p15, 0, r0, c9, c1, 1 //ITCM Size/Base

    ldr r0, =SDK_AUTOLOAD_DTCM_START
    orr r0, r0, #HW_C9_TCMR_16KB
    mcr p15, 0, r0, c9, c1, 0 //DTCM Size/Base

    mov r0, #REGION_BIT(0,1,0,0,0,0,1,0)
    mcr p15, 0, r0, c2, c0, 1 //Cache Bits for Instruction Protection Region

    mov r0, #REGION_BIT(0,1,0,0,0,0,1,0)
    mcr p15, 0, r0, c2, c0, 0 //Cache Bits for Data Protection Region

    mov r0, #REGION_BIT(0,1,0,0,0,0,0,0)
    mcr p15, 0, r0, c3, c0, 0 //Cache Write Buffer Bits for Data Protection Region

    ldr r0, =REGION_ACC(1,1,0,0,0,1,5,0)
    mcr p15, 0, r0, c5, c0, 3 //Extended Access Permission Instruction Protection Region

    ldr r0, =REGION_ACC(1,1,0,1,1,1,5,1)
    mcr p15, 0, r0, c5, c0, 2 //Extended Access Permission Data Protection Region

    mrc p15, 0, r0, c1, c0, 0 //Save Control Register

    /*
     * The following bits are enabled
     * * Instruction Cache
     * * Data Cache
     * * Cache Replacement - Round Robin
     * * ITCM
     * * DTCM
     * * SB1 Bit Set
     * * Exception Vectors
     * * Protection Unit
     */
    ldr r1, =0x0005707D
    orr r0, r0, r1
    mcr p15, 0, r0, c1, c0, 0 //Set Control Register

    bx lr
}
#undef SET_PROTECTION_A
#undef SET_PROTECTION_B
#undef REGION_BIT
#undef REGION_ACC

// 0x02000b70
void NitroStartUp(void)
{
}

// 0x02000b74
void OSi_ReferSymbol(void *symbol)
{
#pragma unused(symbol)
}

// _start_ModuleParams: autoload list/start, static .bss bounds, compressed end, SDK version, checkers.
// (data; kept as raw words until the data pass)
extern char g_SceneManager[];
extern char data_021bfc40[];
extern char data_021bfc58[];
extern char ARM9_BSS_END[];  /* linker-defined end of the static .bss */
// 0x02000b78  (not a function: dsd analysis gap)
asm void BuildInfo(void) {
    nofralloc
    dcd data_021bfc40
    dcd data_021bfc58
    dcd g_SceneManager
    dcd g_SceneManager
    dcd ARM9_BSS_END  // static .bss end (0x022c2080)
    dcd 0x00000000  // andeq r0, r0, r0
    dcd 0x03007532  // movweq r7, #0x532
    dcd 0xdec00621  // cdple p6, #0xc, c0, c0, c1, #1
    dcd 0x2106c0de  // ldrdhs ip, sp, [r6, -lr]
    dcd 0x4b44535b  // blmi #0x3115910
    dcd 0x4e494e2b  // cdpmi p14, #4, c4, c9, c11, #1
    dcd 0x444e4554  // strbmi r4, [lr], #-0x554
    dcd 0x41423a4f  // ?
    dcd 0x50554b43  // subspl r4, r5, r3, asr #22
    dcd 0x0000005d  // andeq r0, r0, sp, asr r0
}
