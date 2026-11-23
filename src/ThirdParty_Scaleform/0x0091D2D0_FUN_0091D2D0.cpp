#define _interlockedbittestandset vc8_interlockedbittestandset
#define _interlockedbittestandreset vc8_interlockedbittestandreset
#include <intrin.h>
#undef _interlockedbittestandreset
#undef _interlockedbittestandset
namespace GMemory { void* __stdcall Alloc(unsigned); }
__forceinline void* __cdecl operator new(unsigned, void* p) { return p; }
#include "GFxResource.h"
class __declspec(novtable) GFxTimelineDef : public GFxResource {
public:
 volatile int unkC;
 GFxTimelineDef() throw() { _ReadWriteBarrier(); unkC=0x40000; }
};
class GFxMovieDataDef : public GFxTimelineDef {
public:
 virtual ~GFxMovieDataDef() throw();
 virtual void vfunction2(void*);
 virtual int vf08();
 class LoadTaskData;
 struct ResourceKey {
  struct Interface { virtual void vf0(); virtual void AddRef(int); } *unk0;
  int unk4;
  ResourceKey(const ResourceKey& x) { if (x.unk0) x.unk0->AddRef(x.unk4); unk0=x.unk0; unk4=x.unk4; }
 };
 ResourceKey unk10;
 int unk18;
 LoadTaskData* unk1C;
 GFxMovieDataDef(const ResourceKey&, int, int) throw();
};
class GFxMovieDataDef::LoadTaskData {
public:
 struct VTable { void* unk0; void (__fastcall *release)(LoadTaskData*, int); }; int unk0, unk4; VTable* unk8;
 LoadTaskData(GFxMovieDataDef*, int);
};
// Constructs a movie data definition and its load task.
// FUNCTION: 0x0091D2D0
GFxMovieDataDef::GFxMovieDataDef(const ResourceKey& key, int a, int b) throw() : unk10(key), unk18(a) {
 _ReadWriteBarrier();
 unk1C = 0;
 void* p = GMemory::Alloc(0x11c);
 LoadTaskData* task;
 if (p) {
  ((LoadTaskData*)p)->unk4 = 0x56471e89;
  ((LoadTaskData*)p)->unk8 = (LoadTaskData::VTable*)0x9fe1234a;
  task = new(p) LoadTaskData(this, b);
 } else task = 0;
 LoadTaskData* old = *(LoadTaskData* volatile*)&unk1C;
 if (old) old->unk8->release(old, 0);
 unk1C = task;
}











