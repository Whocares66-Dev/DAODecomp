#include <intrin.h>
namespace std { class wstring { int pad[7]; public: ~wstring(); }; }
namespace ECBase { class ECString: public std::wstring { public: bool operator==(const ECString& other); }; }
class String { public: ECBase::ECString ToLowerAscii(); };
namespace ECBase {
struct AddInRecord { char pad0[0x1c]; String uid; char pad1[0x15d-0x1d]; bool enabled; char pad2[0x2a4-0x15e]; };
template<class T> class ECDynArray { public: int unk0; T* first; T* last; unsigned int GetCount(); static T s_default; __forceinline T& operator[](unsigned i) { if (first) { unsigned n=(unsigned)(last-first); if (i<n) return ((T* volatile&)first)[i]; } return s_default; } };
}
class AddInsManager { public: ECBase::ECDynArray<ECBase::AddInRecord> records0; bool IsEnabled(String* uid); };
// FUNCTION: 0x005EF260
bool AddInsManager::IsEnabled(String* uid) {
 for (unsigned i=0; i<records0.GetCount(); ++i) {
  if (records0[i].uid.ToLowerAscii() == uid->ToLowerAscii()) { ECBase::AddInRecord* rec; if (records0.first && i < (unsigned)(records0.last-records0.first)) { _ReadWriteBarrier(); rec=records0.first+i; } else rec=&ECBase::ECDynArray<ECBase::AddInRecord>::s_default; return rec->enabled; }
 }
 return false;
}



