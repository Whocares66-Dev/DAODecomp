#pragma strict_gs_check(on)
#include <xstring>
// Additional executable-specific wide-string operations.
#define replace(...) replace(__VA_ARGS__); basic_string operator+(const wchar_t*) const; basic_string& operator=(const basic_string&); bool FUN_004C0E80(const wchar_t*); basic_string* append(const wchar_t*)
#pragma push_macro("throw")
#define throw(...) ; void LegacyDestructorBody() __pragma(pop_macro("throw"))
#include "ECBase/ECString.h"
#undef throw
#undef replace
#undef Yield
namespace ECResMan {
class ResMan { public: bool IsRimRegistered(void*); int GetRimLoadState(void*); void LoadRim(void*,bool,int,int,int,int,int); };
ResMan* Manager(); void GpuRimName(void*);
}
namespace Multithreading { void Yield(); }
namespace EC { class CExteriorChunk { public:
 char pad0[0x298]; int poolIds[4]; char pad1[0x308-0x2a8]; ECBase::ECString names[2];
 bool LoadDetailRim(int detail,bool block); bool ReturnTrue_4(int);
}; }
__declspec(noinline) bool EC::CExteriorChunk::ReturnTrue_4(int) { return true; }
// FUNCTION: 0x005CC0D0
bool EC::CExteriorChunk::LoadDetailRim(int detail, bool block)
{
 ECBase::ECString& name = names[detail];
 std::wstring rim = name + L".rim";
 ECResMan::ResMan* mgr = ECResMan::Manager();
 std::wstring gpu = rim;
 ECResMan::GpuRimName(&gpu);
 bool gpuRegistered = mgr->IsRimRegistered(&gpu);
 if (!mgr->IsRimRegistered(&rim)) {
  if (gpu._Mysize && gpuRegistered) {
   unsigned length = names[detail]._Mysize;
   if (length < 4 || name.Right(4).FUN_004C0E80(L".gpu")) name.append(L".gpu");
   rim = name + L".rim";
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





