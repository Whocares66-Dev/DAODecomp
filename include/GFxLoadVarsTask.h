#pragma once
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
template<class T> class GRefCountBase : public GRefCountBaseImpl { public: __forceinline GRefCountBase() throw() {} };
class GFxTask : public GRefCountBase<GFxTask> {
public:
    int unk8, unkC; volatile int unk10; int unk14;
    __forceinline GFxTask() throw() { unk10 = 0x20001; _ReadWriteBarrier(); unk14 = 0; SetRefCountMode(1); }
    virtual ~GFxTask() throw();
    virtual void FUN_00952330() = 0;
    virtual void vf08(int) {}
};
struct Owner;
struct OwnerVTable { void (__thiscall *addRef)(Owner*); };
struct Owner { int unk0, unk4; OwnerVTable* unk8; };
struct Ref { int unk0, unk4; LONG count; char data[1]; };
class GFxLoader;
class GFxLoadVarsTask : public GFxTask {
public:
    union { Owner* unk18; GFxLoader* loader; };
    Ref* unk1C; Ref* unk20; int* unk24; int unk28; LONG unk2C; bool unk30;
    GFxLoadVarsTask(Owner*, Ref**, Ref**) throw();
    virtual ~GFxLoadVarsTask() throw();
    virtual void FUN_00952330();
};




