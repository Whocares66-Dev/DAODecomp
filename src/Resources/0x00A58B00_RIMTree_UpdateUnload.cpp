#include "RIMTreeManager.h"  // verified class header (tools/adopt.py)
namespace ECResMan {
class ResMan { public: bool IsRimRegistered(void*); int GetRimLoadState(void*); bool ReleaseSource(void*); bool ReleaseRim(void*); };
ResMan* __cdecl Manager();
}
namespace {
struct RimPathMethods : RIMTree {
 std::wstring GetRimPath(const std::wstring&);
};
struct VectorAccess {
 template<class T> T* VectorAtOrEmpty(unsigned);
};
}
__forceinline const std::wstring& ElemName(std::vector<std::wstring>* names, unsigned i, int off) {
 unsigned n=names->first ? names->last-names->first : 0;
 if (i < n) return *(std::wstring*)((char*)*(std::wstring* volatile*)&names->first+off);
 return ECBase::ECDynArray<ECBase::ECString>::s_default;
}
// FUNCTION: 0x00A58B00
bool RIMTree::UpdateUnload() {
 bool result = true;
 std::vector<std::wstring>* names = reinterpret_cast<std::vector<std::wstring>*>(reinterpret_cast<char*>(this) + 0x48);
 unsigned count;
 if (names->first == 0) count = 0;
 else count = (unsigned)(((int)((char*)names->last - (char*)names->first)) / 28);
 unsigned i = 0;
 if (count > 0) {
  do {
   std::wstring name = MakeRimFileName(ElemName(names, i, i * 28));
   if (ECResMan::Manager()->IsRimRegistered(&name) == true) {
    int state = ECResMan::Manager()->GetRimLoadState(&name);
    if (state == 2 || state == 1) {
     (*reinterpret_cast<RIMTreeManager**>(pad5C))->SendRimUnloaded(ElemName(names, i, i * 28));
     ECResMan::Manager()->ReleaseRim(&name);
     result = false;
    } else if (state == 3) result = false;
    else if (state == 0) {
     std::wstring path = static_cast<RimPathMethods*>(this)->GetRimPath(*reinterpret_cast<VectorAccess*>(names)->VectorAtOrEmpty<std::wstring>(i));
     ECResMan::Manager()->ReleaseSource(&path);
    }
   } else {
    std::wstring path = static_cast<RimPathMethods*>(this)->GetRimPath(ElemName(names, i, i * 28));
    ECResMan::Manager()->ReleaseSource(&path);
   }
  } while (++i < count);
 }
 return result;
}
