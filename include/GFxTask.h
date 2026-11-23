#pragma once
#include "GFxResource.h"
#include "GRefCountBase.h"
#include <windows.h>
#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadWriteBarrier)
// The verified load-vars header carries its own smaller GFxTask declaration.
// Keep that declaration scoped separately from this consolidated owner.
namespace LoadVarsHeader {
#include "GFxLoadVarsTask.h"
}
using LoadVarsHeader::GFxLoadVarsTask;
namespace GMemory { void __stdcall Free(void*); }

struct Ref { int unk0, unk4; union { LONG count; volatile LONG unk8; }; };
struct Callback { void (__fastcall *unk0)(void*, int); void (__fastcall *unk4)(void*, int); };
struct Object { int unk0, unk4; Callback* unk8; };
class GFxTask : public GRefCountBase<GFxTask> {
public:
 volatile int unk10; int unk14;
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


