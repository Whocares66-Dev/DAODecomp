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
namespace GMemory { void __stdcall Free(void*); }
class GFxResource { public: void Release(); };
struct Ref { int unk0, unk4; union { LONG count; volatile LONG unk8; }; };
struct Callback { void (__fastcall *unk0)(void*, int); void (__fastcall *unk4)(void*, int); };
struct Object { int unk0, unk4; Callback* unk8; };
template<class T> class GRefCountBase : public GRefCountBaseImpl {};
class GFxTask : public GRefCountBase<GFxTask> {
public:
 int unk8, unkC; volatile int unk10; int unk14;
 __forceinline GFxTask() throw() { unk10 = 0x20001; _ReadWriteBarrier(); unk14 = 0; SetRefCountMode(1); }
 virtual ~GFxTask() throw() {}
 virtual void vf04() = 0;
 virtual void vf08();
 Object* unk18; Ref* unk1C; Ref* unk20; union { Ref* unk24; Object* unk24Object; }; Ref* unk28; GFxResource* unk2C;
 void FUN_0094DFB0();
 void FUN_0094F640();
 void FUN_0094F9B0();
};
struct Owner;
struct OwnerVTable { void (__fastcall *unk0)(Owner*, int); void (__fastcall *release)(Owner*, int); };
struct Owner { int unk0, unk4; OwnerVTable* unk8; };
__forceinline LONG Dec(Ref* r) { return InterlockedExchangeAdd(&r->count, -1) - 1; }
class GFxLoadVarsTask : public GFxTask {
public:
 Owner* unk18; Ref* unk1C; Ref* unk20; Ref* unk24; int unk28, unk2C; bool unk30;
 virtual ~GFxLoadVarsTask() throw();
 void FUN_0094DFB0();
};

