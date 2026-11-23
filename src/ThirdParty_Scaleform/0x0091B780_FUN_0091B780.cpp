#include <windows.h>
#include "GRefCountBaseImpl.h"
namespace GMemory { void __stdcall Free(void*); }
class GLock { public: void Lock(); void Unlock(); ~GLock() throw(); int pad[5]; };
class GMutex { public: ~GMutex() throw(); int pad[7]; };
class GWaitCondition { public: ~GWaitCondition() throw(); int pad; };
struct Table;
void __fastcall FUN_00918BE0(Table**);
void __fastcall FUN_00918E70(Table**);
void __fastcall FUN_00918EF0(Table**);
void __fastcall FUN_00918B90(Table**);
struct State { int pad[9]; void FUN_0091B6B0(); ~State() throw() { FUN_0091B6B0(); } };
struct FUN_009171F0_Class { int pad[2]; void* unk08; void Clear(); ~FUN_009171F0_Class() throw() { Clear(); } };
struct Ref { int pad[2]; LONG count; };
struct RefPtr { Ref* ptr; ~RefPtr() throw() { Ref* p=ptr; if(InterlockedExchangeAdd(&p->count,-1)-1==0) GMemory::Free(p); } };
struct Resource { void FUN_00944880(); };
struct Array { int a,b; };
void __fastcall FUN_0095BA00(Array*);
struct ArrayStorage {
 Array* data; unsigned size; unsigned capacity;
 ~ArrayStorage() throw() { Clear(); }
 __forceinline void Clear() {
  size=0;
  unsigned flags=capacity>>30;
  if (!flags || ((!((unsigned char)(flags>>1)&1) || (capacity&0x3fffffff)<=0u) && !(flags&1))) {
   capacity &= 0xc0000000;
   if(data) GMemory::Free(data);
   data=0;
  }
  if(data) GMemory::Free(data);
 }
};
template<int N> struct TablePtr { Table* ptr; ~TablePtr() throw() { if(N==0) FUN_00918B90(&ptr); if(N==1) FUN_00918E70(&ptr); if(N==2) FUN_00918BE0(&ptr); if(N==3) FUN_00918EF0(&ptr); } };
class GFxMovieDataDef { public: class LoadTaskData : public GRefCountBaseImpl { public:
 FUN_009171F0_Class unk10; Resource* unk1C; RefPtr unk20; int pad24[14]; RefPtr unk5C; RefPtr unk60; int unk64; void* unk68; int unk6C; int unk70; int pad74[3]; GMutex unk80; GWaitCondition unk9C; State unkA0; GLock unkC4; TablePtr<0> unkD8; TablePtr<1> unkDC; TablePtr<2> unkE0; GLock unkE4; ArrayStorage unkF8; ArrayStorage unk104; int unk110; TablePtr<3> unk114;
 virtual ~LoadTaskData() throw();
}; };
// Destroys load task arrays and releases their resources and synchronization objects.
// FUNCTION: 0x0091B780
GFxMovieDataDef::LoadTaskData::~LoadTaskData() throw() {
 LoadTaskData* locked=0;
 if(unk70<2) { locked=this; unkC4.Lock(); }
 for(unsigned i=0;i<unkF8.size;++i) FUN_0095BA00(&unkF8.data[i]);
 for(unsigned i=0;i<unk104.size;++i) FUN_0095BA00(&unk104.data[i]);
 Resource* resource=unk1C;
 if(resource) { resource->FUN_00944880(); GMemory::Free(resource); }
 if(unk68) { GMemory::Free(unk68); unk68=0; }
 if(locked) locked->unkC4.Unlock();
}
