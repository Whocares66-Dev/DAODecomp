#pragma strict_gs_check(on)
#define _interlockedbittestandset sdk_interlockedbittestandset
#define _interlockedbittestandreset sdk_interlockedbittestandreset
#include <windows.h>
#include <xstring>
#pragma push_macro("throw")
// Retain the linked out-of-line destructor and its original exception cleanup.
#define throw(...) ; void LegacyDestructorBody() __pragma(pop_macro("throw"))
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#undef throw
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include <intrin.h>
class String { public: std::wstring ToLowerAscii(); };
namespace ECBase {
struct AddInRecord { char pad0[0x1c]; String name; char pad1[0x150-0x1d]; int state150; char pad2[9]; char flag15d; char pad3[0x2a4-0x15e]; };
template<class T> class ECDynArray { public: char pad0[4]; T* first; T* last; unsigned GetCount(); static T s_default; __forceinline T& FirstAt(unsigned i) { if (first) { unsigned n=(unsigned)(last-first); if(i<n) { _WriteBarrier(); return first[i]; } } return s_default; } __forceinline T& operator[](unsigned i) { if (first) { unsigned n=(unsigned)(last-first); if (i<n) { _ReadWriteBarrier(); return first[i]; } } return s_default; } };
}
class AddInsManager { public: ECBase::ECDynArray<ECBase::AddInRecord> records0; bool IsModuleAddInEnabled(String* uid); };
#pragma inline_depth(0)
// FUNCTION: 0x005EF0B0
bool AddInsManager::IsModuleAddInEnabled(String* uid) {
 std::wstring lower = uid->ToLowerAscii();
 for (unsigned i=0; i<records0.GetCount(); ++i) {
   if (records0.FirstAt(i).flag15d && records0[i].state150 == 2 && (ECBase::ECString&)records0[i].name.ToLowerAscii() == (const ECBase::ECString&)lower) return true;
 }
 return false;
}





