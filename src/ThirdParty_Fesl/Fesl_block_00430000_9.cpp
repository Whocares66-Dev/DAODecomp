// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/ListenerList.h"
#include "Fesl/ServiceRegistrar.h"
#include "Fesl/DebugImpl.h"
struct FeslContext;
struct FeslListener
{
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void Notify(void *, FeslContext *);
};
struct FeslContext
{
    char pad0[0x33c0];
    FeslListener *listener;
};

struct FeslTarget
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void Forward(int arg);
};
struct FeslInner
{
    char pad[0x24];
    FeslTarget *target;
};
struct FeslHolder
{
    int unk0;
    FeslInner *inner;
    void FUN_00432530(int arg);
};

typedef void(__thiscall *Callback)(void *);
void __fastcall FUN_0041E430(char *);
void __fastcall FUN_00432060(void *);
void __fastcall FUN_00437B60(void *);
namespace DirtySDK
{
int NetConnDisconnect();
}
struct V1
{
    void *slots[14];
    Fesl::ServiceRegistrar *(__thiscall *get)(void *);
};
struct V2
{
    void *slots[39];
    void(__thiscall *f)(void *);
};
struct Global1
{
    V1 *v;
};
struct Global2
{
    V2 *v;
    char pad[0x44];
    Fesl::ListenerList list;
};
extern Global1 *DAT_00C1DA08;
extern Global2 *DAT_00C1DA20;

// From src/ThirdParty_Fesl/0x00432530_FUN_00432530.cpp
// Forwards an argument to the target's virtual slot 10 when the inner object
// exists.
// FUNCTION: 0x00432530
void FeslHolder::FUN_00432530(int arg)
{
    FeslInner *i = inner;
    if (i != 0)
        i->target->Forward(arg);
}

