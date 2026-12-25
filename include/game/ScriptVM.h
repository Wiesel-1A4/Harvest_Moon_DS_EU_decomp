#ifndef GAME_SCRIPTVM_H
#define GAME_SCRIPTVM_H

#include "types.h"
#include "game/FileLoad.h"

/*
 * Event-script VM (bytecode format: docs/systems/scripts-events.md). Classes:
 *   ScriptVM      base (vtable vtbl_ScriptVM = {D1 ScriptVM_Dtor, D0 ScriptVM_DeletingDtor, Run _ZN8ScriptVM3RunEv,
 *                 CallNative pure}), ctor ScriptVM_Construct, D2 ScriptVM_BaseDtor; code in
 *                 src/script_vm_0212bd20.cpp (RIFF parser, run loop, opcode interpreter).
 *   ScriptRunner  loads scripts from script/Script<lang>.bin (vtable vtbl_ScriptRunner = {D1 ScriptRunner_Dtor,
 *                 D0 ScriptRunner_DeletingDtor, Run _ZN8ScriptVM3RunEv, CallNative ScriptRunner::CallNative (0x02128100,
 *                 src/scriptvm_021280a0.cpp: the common natives 2..0x12, 0x3B..0x3D, 0x44, 0x54..0x66,
 *                 0x7C..0x99, 0xA0..0xAE, 0xCB, 0xCC, 0x12A, 0x132), OnLoad _ZN12ScriptRunner6OnLoadEv,
 *                 OnUpdate _ZN12ScriptRunner8OnUpdateEv}), ctor ScriptRunner_Construct, D2 ScriptRunner_BaseDtor.
 *   The field scene (src/field_scene_02117154.cpp, game/FieldScene.h) derives from Scene and
 *   ScriptRunner (at +8, vtable _ZTVN2vt10FieldSceneE+0x30 = this-adjusting thunks); its natives _ZN2vt10FieldScene10CallNativeEi
 *   handle the scene natives and forward the others to ScriptRunner::CallNative.
 * Natives pop their arguments with ScriptVM_PopInt / ScriptVM_PopString (last pushed first) and push
 * results with ScriptVM_Push; CallNative returns 0 = continue, 1 = yield (unknown ids return 0).
 * The vtables are still the original data objects: the classes only declare their virtual functions
 * (for the virtual calls); constructors/destructors are free functions with explicit vptr stores.
 */

#define SCRIPT_STACK_SIZE 100
#define SCRIPT_NUM_VARS 100
#define SCRIPT_NUM_ARGS 7

/* Operand stack (0x198 bytes at ScriptVM+0x28), vtable vtbl_ScriptStack = {D1 ScriptStack_Dtor, D0 ScriptStack_DeletingDtor}. */
struct ScriptStack {
    void *vtable;                    /* 0x000 */
    s32 data[SCRIPT_STACK_SIZE];     /* 0x004 */
    u32 sp;                          /* 0x194: number of values; push is ignored when full */

    s32 Pop() {
        s32 v = data[sp - 1];
        if (sp != 0) {
            sp--;
        }
        return v;
    }
    void Drop() {
        if (sp != 0) {
            sp--;
        }
    }
    void Push(const s32 &v) {
        if (sp < SCRIPT_STACK_SIZE) {
            data[sp++] = v;
        }
    }
s32 &Top() {
    s32 *d = data;
    return d[sp - 1];
}
};

/* One case of a `switch` jump table (JUMP chunk), sorted by value. */
struct ScriptCase {
    s32 value;   /* 0x0 */
    u32 target;  /* 0x4: code offset */
};

/* `switch` jump table: count, default target (<= 0: none), cases. */
struct ScriptJumpTable {
    u32 count;            /* 0x0 */
    s32 defaultTarget;    /* 0x4 */
    ScriptCase cases[1];  /* 0x8 */
};

/* Base VM (0x354 bytes). */
class ScriptVM {
public:
    virtual ~ScriptVM();
    virtual int Run();                 /* slot 2 (0x08): _ZN8ScriptVM3RunEv, returns the new state */
    virtual int CallNative(int id) = 0;  /* slot 3 (0x0C): 0 = continue, 1 = yield, < 0 = error */

    int state;                        /* 0x004: 1 = running, 0 = stopped */
    const u8 *code;                   /* 0x008: CODE chunk */
    u32 pc;                           /* 0x00C: byte offset into code */
    u32 codeSize;                     /* 0x010 */
    u32 numStrings;                   /* 0x014: STR chunk */
    const u32 *strOffsets;            /* 0x018 */
    const char *strData;              /* 0x01C */
    u32 numJumpTables;                /* 0x020: JUMP chunk */
    const u32 *jumpTables;            /* 0x024: offsets of the ScriptJumpTables, relative to here */
    ScriptStack stack;                /* 0x028 */
    s32 vars[SCRIPT_NUM_VARS];        /* 0x1C0: locals, cleared on load */
    s32 frameBase;                    /* 0x350: added to operands with opcode bit 7 */
};

/*
 * Counted archive of script files (0x10 bytes, vtable vtbl_ScriptArchive, ctor ScriptArchive_Construct(self, path)),
 * created with operator new (_Znwm).
 */
class ScriptArchive {
public:
    virtual ~ScriptArchive();
    virtual void vfunc08();
    virtual void vfunc0C();
    virtual void vfunc10();
    virtual int Read(int index, u32 size, void *buf);  /* slot 5 (0x14): _ZN2vt7Archive4ReadEijPv */

    FSFileID file;  /* 0x4 */
    u32 count;      /* 0xC */
};

/* VM that loads its scripts from script/Script<lang>.bin (0x384 bytes). */
class ScriptRunner : public ScriptVM {
public:
    virtual ~ScriptRunner();
    virtual int CallNative(int id);   /* slot 3: 0x02128100 (the common natives) */
    virtual void OnLoad();            /* slot 4 (0x10): before parsing a loaded script */
    virtual void OnUpdate();          /* slot 5 (0x14): every frame */

    int waitCount;                    /* 0x354: frames waited */
    int waitFrames;                   /* 0x358: -1 = not waiting (native wait) */
    u8 language;                      /* 0x35C: language of `archive` */
    int context;                      /* 0x360: get_ctx/set_ctx register */
    ScriptArchive *archive;           /* 0x364 */
    int args[SCRIPT_NUM_ARGS];        /* 0x368: get_arg */
};

#define SCRIPT_ASSERT_OFFSET(type, field, off) \
    typedef char __check_##type##_##field[((unsigned long)&((type *)0)->field == (off)) ? 1 : -1]
SCRIPT_ASSERT_OFFSET(ScriptVM, stack, 0x28);
SCRIPT_ASSERT_OFFSET(ScriptVM, vars, 0x1C0);
SCRIPT_ASSERT_OFFSET(ScriptVM, frameBase, 0x350);
SCRIPT_ASSERT_OFFSET(ScriptRunner, waitCount, 0x354);
SCRIPT_ASSERT_OFFSET(ScriptRunner, waitFrames, 0x358);
SCRIPT_ASSERT_OFFSET(ScriptRunner, context, 0x360);
SCRIPT_ASSERT_OFFSET(ScriptRunner, args, 0x368);
typedef char __check_ScriptRunner_size[(sizeof(ScriptRunner) == 0x384) ? 1 : -1];

#define SCRIPT_BUFFER ((u8 *)0x06880000)  /* VRAM bank E in LCDC mode (ScriptRunner_Construct): the loaded script file */

#endif
