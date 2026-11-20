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
    virtual ~GFxTask() throw() {}
};
namespace GMemory { void __stdcall Free(void* ptr); }
struct Owner;
struct OwnerVTable { void (__fastcall *unk0)(Owner*, int); void (__fastcall *release)(Owner*, int); };
struct Owner { int unk0, unk4; OwnerVTable* unk8; };
struct Ref { int unk0, unk4; LONG count; };
__forceinline LONG Dec(Ref* r) { return InterlockedExchangeAdd(&r->count, -1) - 1; }
class GFxLoadVarsTask : public GFxTask {
public:
    Owner* unk18; Ref* unk1C; Ref* unk20; Ref* unk24; int unk28, unk2C; bool unk30;
    virtual ~GFxLoadVarsTask() throw();
    void FUN_0094DFB0();
};
// Destroys a load-vars task: releases its three refcounted inputs and its owner.
// FUNCTION: 0x0094DFB0
void GFxLoadVarsTask::FUN_0094DFB0() {
    Ref* r = unk24;
    if (Dec(r) == 0) GMemory::Free(r);
    r = unk20;
    if (Dec(r) == 0) GMemory::Free(r);
    r = unk1C;
    if (Dec(r) == 0) GMemory::Free(r);
    if (unk18) unk18->unk8->release(unk18, 0);
    GFxTask::~GFxTask();
}
