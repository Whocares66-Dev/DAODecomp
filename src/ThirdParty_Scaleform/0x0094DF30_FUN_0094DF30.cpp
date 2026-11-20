#include <windows.h>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
class GRefCountBaseImpl {
public:
    GRefCountBaseImpl() throw();
    virtual ~GRefCountBaseImpl() throw();
    bool SetRefCountMode(unsigned int);
    int unk4;
};
class GFxTask : public GRefCountBaseImpl {
public:
    int unk8, unkC; volatile int unk10; int unk14;
    __forceinline GFxTask() throw() { unk10 = 0x20001; _ReadWriteBarrier(); unk14 = 0; SetRefCountMode(1); }
    virtual ~GFxTask() throw();
};
struct Owner;
struct OwnerVTable { void (__thiscall *addRef)(Owner*); };
struct Owner { int unk0, unk4; OwnerVTable* unk8; };
struct Ref { int unk0, unk4; LONG count; };
int** __fastcall FUN_0090F280(int**);
class GFxLoadVarsTask : public GFxTask {
public:
    Owner* unk18; Ref* unk1C; Ref* unk20; int* unk24; int unk28, unk2C; bool unk30;
    GFxLoadVarsTask(Owner*, Ref**, Ref**) throw();
    virtual ~GFxLoadVarsTask() throw();
};
// Initializes a load-vars task and retains its three inputs.
// FUNCTION: 0x0094DF30
GFxLoadVarsTask::GFxLoadVarsTask(Owner* owner, Ref** a, Ref** b) throw() {
    if (owner) owner->unk8->addRef(owner);
    unk18 = owner;
    unk1C = *a;
    InterlockedExchangeAdd(&unk1C->count, 1);
    unk20 = *b;
    InterlockedExchangeAdd(&unk20->count, 1);
    FUN_0090F280(&unk24);
    unk28 = 0; _ReadWriteBarrier();
    unk2C = 0;
    unk30 = false;
}




