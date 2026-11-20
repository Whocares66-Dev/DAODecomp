#include <windows.h>
class GFxResource { public: void Release(); };
class GMemory { public: static void __stdcall Free(void*); };
class GRefCountBaseImpl { public: virtual ~GRefCountBaseImpl() throw(); char pad[0x14]; };
struct Ref { int unk0, unk4; LONG count; };
struct Callback { void (__fastcall *unk0)(void*, int); void (__fastcall *unk4)(void*, int); };
struct Object { int unk0, unk4; Callback* unk8; };
class GFxTask : public GRefCountBaseImpl { public:
 Object* unk18; int unk1C; Ref* unk20; Ref* unk24; Ref* unk28; GFxResource* unk2C;
 virtual ~GFxTask() throw() {};
 void FUN_0094F640();
};
// Releases owned references and destroys the task.
// FUNCTION: 0x0094F640
void GFxTask::FUN_0094F640() {
 if (unk2C) unk2C->Release();
 Ref* p = unk28; if (!(InterlockedExchangeAdd(&p->count, -1) - 1)) GMemory::Free(p);
 p = unk24; if (!(InterlockedExchangeAdd(&p->count, -1) - 1)) GMemory::Free(p);
 p = unk20; if (!(InterlockedExchangeAdd(&p->count, -1) - 1)) GMemory::Free(p);
 if (unk18) unk18->unk8->unk4(unk18, 0);
 GFxTask::~GFxTask();
}
