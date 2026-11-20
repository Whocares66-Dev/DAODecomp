#include <windows.h>
namespace GMemory { void __stdcall Free(void*); }
class GRefCountBaseImpl { public: virtual ~GRefCountBaseImpl() throw(); };
struct Ref { int unk0; int unk4; volatile LONG unk8; };
struct Dispatch { void (__fastcall *unk0)(void*, int); void (__fastcall *unk4)(void*, int); };
struct Object { int unk0; int unk4; Dispatch* unk8; };
class GFxTask : public GRefCountBaseImpl {
public:
 int pad4[5]; Object* unk18; Ref* unk1C; Ref* unk20; Object* unk24;
 ~GFxTask() throw() {}
 void FUN_0094F9B0();
};
// Releases the task's referenced objects and base state.
// FUNCTION: 0x0094F9B0
void GFxTask::FUN_0094F9B0() {
 if (unk24) unk24->unk8->unk4(unk24, 0);
 Ref* p = unk20;
 if (InterlockedExchangeAdd(&p->unk8, -1) - 1 == 0) GMemory::Free(p);
 p = unk1C;
 if (InterlockedExchangeAdd(&p->unk8, -1) - 1 == 0) GMemory::Free(p);
 if (unk18) unk18->unk8->unk4(unk18, 0);
 this->GFxTask::~GFxTask();
}

