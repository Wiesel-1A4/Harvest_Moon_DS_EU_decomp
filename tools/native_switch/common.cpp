//@proto
#include "game/npc.h"

/* Virtual call through slot `off` (byte offset in the vtable) of a polymorphic object. */
#define VC0(T, obj, off) ((T (*)(void *))(*(void ***)(obj))[(off) / 4])(obj)
#define VC1(T, obj, off, a) ((T (*)(void *, int))(*(void ***)(obj))[(off) / 4])(obj, (a))
#define VC2(T, obj, off, a, b) ((T (*)(void *, int, int))(*(void ***)(obj))[(off) / 4])(obj, (a), (b))

/* Inner polymorphic object of the accessors (slots named by vtable byte offset). */
class RefData {
public:
    virtual ~RefData();
    virtual int v08();
    virtual int v0C();
    virtual int v10();
    virtual int v14(int);
    virtual int v18();
    virtual int v1C();
    virtual int v20();
    virtual int v24();
    virtual int v28();
    virtual int v2C();
    virtual int v30();
    virtual int v34();
    virtual int v38();
    virtual int v3C();
    virtual int v40();
    virtual int v44();
    virtual int v48();
    virtual int v4C(int);
    virtual int v50(int, int);
    virtual int v54();
    virtual int v58();
    virtual int v5C();
    virtual int v60();
    virtual int v64();
    virtual int v68();
    virtual int v6C();
    virtual int v70();
    virtual int v74();
    virtual int v78();
    virtual int v7C();
    virtual int v80();
    virtual int v84();
    virtual int v88();
    virtual int v8C();
    virtual int v90();
    virtual int v94();
    virtual int v98();
    virtual int v9C();
    virtual int vA0();
    virtual int vA4();
    virtual int vA8();
    virtual int vAC();
    virtual int vB0();
    virtual int vB4();
    virtual int vB8();
    virtual int vBC();
    virtual int vC0();
    virtual int vC4();
    virtual int vC8();
    virtual int vCC();
    virtual int vD0();
    virtual int vD4();
    virtual int vD8();
    virtual int vDC();
    virtual int vE0();
    virtual int vE4();
    virtual int vE8();
    virtual int vEC();
    virtual int vF0();
    virtual int vF4(int);
    virtual int vF8();
    virtual int vFC();
    virtual int v100();
    virtual int v104();
    virtual int v108(int);
    virtual int v10C();
    int id;
};

/* Polymorphic members of the event manager / its objects (slots named by vtable byte offset). */
class VObj {
public:
    virtual ~VObj();
    virtual int v08();
    virtual int v0C();
    virtual int v10();
    virtual int v14(int, int);
    virtual int v18();
    virtual int v1C();
    virtual int v20(int);
};

/* Entity accessor built on the stack by AnimalRef_Init / SpriteRef_Init: {vptr, {vptr, id}}. */
struct RefObj {
    void *vtable;      /* 0x0 */
    void *dataVtable;  /* 0x4: inner polymorphic object */
    int id;            /* 0x8 */

    RefData *Data() { return (RefData *)&dataVtable; }
};

extern "C" {
RefObj *AnimalRef_Init(RefObj *self, int id);
RefObj *AnimalRef_Destroy(RefObj *self);
int AnimalRef_GetKind(RefObj *self);
RefObj *SpriteRef_Init(RefObj *self, int id);
RefObj *SpriteRef_Destroy(RefObj *self);
int StateMachine_ChangeState(StateMachine *self, int id, StateArg *arg, int arg4);
void ScriptMgr_RunScript(ScriptRunner *self, int index, int a0, int a1, int a2, int a3, int a4, int a5, int a6);
int sprintf(char *buf, const char *fmt, ...);
void *memset(void *p, int c, u32 n);
void func_020063c8(void *msg);  /* StateMsg D1 (empty, out of line) */
}
void *operator new[](unsigned long size);
void operator delete[](void *p);
//@end
