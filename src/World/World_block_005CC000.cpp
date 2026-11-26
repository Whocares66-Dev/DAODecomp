#include <xstring>
#include "ECBase/ECString.h"

#undef Yield

// Keep the pool-string copy constructor out of line, as at the call site.
__declspec(noinline) ECBase::ECString::ECString(const ECString& other) : PoolString(other) {}
// These are uninitialized object storage, not a string representation. The
// element types preserve VC8 /GS placement of persistent and temporary buffers.
struct __declspec(align(4)) PersistentRimStorage { wchar_t bytes[sizeof(ECBase::ECString) / sizeof(wchar_t)]; };
struct TemporaryRimStorage { int words[sizeof(ECBase::ECString) / sizeof(int)]; };
// Concatenation uses the pool allocator, but LTCG passes its left operand in
// ecx and its result buffer explicitly on the stack. Own that constructed
// ECString here so its ordinary destructor also runs on exception paths.
template<class Storage> class RimName {
 Storage storage;
public:
 __forceinline ~RimName() { value().~ECString(); }
 __forceinline ECBase::ECString& value() { return *reinterpret_cast<ECBase::ECString*>(&storage); }
 __forceinline RimName(const ECBase::ECString& lhs, const wchar_t* rhs, ECBase::ECString*& result) {
  typedef ECBase::PoolString (*StandardConcat)(const ECBase::PoolString&, const wchar_t*);
  typedef ECBase::ECString* (__thiscall *ExecutableConcat)(const ECBase::ECString&, ECBase::ECString*, const wchar_t*);
  result = ((ExecutableConcat)static_cast<StandardConcat>(&std::operator+))(lhs, &value(), rhs);
 }
};
namespace ECResMan {
class ResMan { public: bool IsRimRegistered(const ECBase::ECString*); int GetRimLoadState(const ECBase::ECString*); void LoadRim(const ECBase::ECString*,bool,int,int,int,int,int); };
ResMan* Manager(); void GpuRimName(ECBase::ECString*);
}
namespace Multithreading { void Yield(); }
namespace EC { class CExteriorChunk { public:
 char pad0[0x298]; int poolIds[4]; char pad1[0x308-0x2a8]; ECBase::ECString names[2];
 bool LoadDetailRim(int detail,bool block); bool ReturnTrue_4(int);
}; }
__declspec(noinline) bool EC::CExteriorChunk::ReturnTrue_4(int) { return true; }

class IRoomLayout {
public:
    char pad0[0x60];
    float unk60;
    float GetFogMaxDistance();
};

extern char g_emptyString;

namespace EC {
class ChunkManager {
public:
    void* GetTreeController(int index);
    char pad0[0x80];
    char* unk80;
    int unk84;
};
}

// From src/World/0x005CC0D0_EC_CExteriorChunk_LoadDetailRim.cpp
// FUNCTION: 0x005CC0D0
bool EC::CExteriorChunk::LoadDetailRim(int detail, bool block)
{
 ECBase::ECString& name = names[detail];
 ECBase::ECString* result;
 RimName<PersistentRimStorage> rimStorage(name, L".rim", result);
 ECBase::ECString& rim = rimStorage.value();
 ECResMan::ResMan* mgr = ECResMan::Manager();
 ECBase::ECString gpu = rim;
 ECResMan::GpuRimName(&gpu);
 bool gpuRegistered = mgr->IsRimRegistered(&gpu);
 if (!mgr->IsRimRegistered(&rim)) {
  if (gpu.size() && gpuRegistered) {
   unsigned length = names[detail].size();
   if (length < 4 || (name.Right(4) != L".gpu")) name.append(L".gpu");
   { RimName<TemporaryRimStorage> updated(name, L".rim", result); rim = *result; }
  } else return true;
 }
 int state = mgr->GetRimLoadState(&rim);
 int gpuState = 2;
 if (gpuRegistered) gpuState = mgr->GetRimLoadState(&gpu);
 if (detail == 1) return true;
 if (block == true) {
  switch (state) {
  case 2: {
   if (gpuRegistered) while (gpuState == 1 || gpuState == 0) gpuState = mgr->GetRimLoadState(&gpu);
   return gpuState == 2;
  }
  case 1: {
   do { state = mgr->GetRimLoadState(&rim); } while (state == 1);
   if (gpuRegistered) while (gpuState == 1 || gpuState == 0) gpuState = mgr->GetRimLoadState(&gpu);
   return state == 2 && gpuState == 2;
  }
  case 3: {
   do { state = mgr->GetRimLoadState(&rim); Multithreading::Yield(); } while (state == 3);
   if (gpuRegistered) while (gpuState == 3) { gpuState = mgr->GetRimLoadState(&gpu); Multithreading::Yield(); }
  }
  default:
  if (poolIds[detail] != -1 || ReturnTrue_4(detail)) {
   mgr->LoadRim(&rim,false,0,0,-1,poolIds[detail],poolIds[detail+2]); return true;
  }
  return false;
  }
 }
 switch (state) {
 case 2: return gpuState != 1 && gpuState != 0;
 case 0: if (poolIds[detail] != -1 || ReturnTrue_4(detail)) mgr->LoadRim(&rim,true,0,0,-1,poolIds[detail],poolIds[detail+2]); return false;
 case 1: return false;
 case 3: return false;
 default: return false;
 }
}

// From src/World/0x005CE2F0_IRoomLayout_GetFogMaxDistance.cpp
// FUNCTION: 0x005CE2F0
float IRoomLayout::GetFogMaxDistance()
{
    return unk60;
}

// From src/World/0x005CF920_EC_ChunkManager_GetTreeController.cpp
// FUNCTION: 0x005CF920
void* __thiscall EC::ChunkManager::GetTreeController(int index)
{
    if (index <= unk84 && unk80 != 0) {
        return unk80 + index * 0x1c;
    }
    return &g_emptyString;
}
