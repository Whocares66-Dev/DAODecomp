#define _interlockedbittestandset sdk_interlockedbittestandset
#define _interlockedbittestandreset sdk_interlockedbittestandreset
#include <windows.h>
#include <xstring>
// Retain the linked out-of-line destructor and its original exception cleanup.
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include <intrin.h>
namespace ECBase {
struct AddInRecord { char pad0[0x1c]; ECBase::ECString name; char pad1[0x150-0x38]; int state150; char pad2[9]; char flag15d; char pad3[0x2a4-0x15e]; };
template<class T> class ECDynArray { public: char pad0[4]; T* first; T* last; unsigned GetCount(); static T s_default; __forceinline T& FirstAt(unsigned i) { if (first) { unsigned n=(unsigned)(last-first); if(i<n) { _WriteBarrier(); return first[i]; } } return s_default; } __forceinline T& operator[](unsigned i) { if (first) { unsigned n=(unsigned)(last-first); if (i<n) { _ReadWriteBarrier(); return first[i]; } } return s_default; } };
}
class AddInsManager { public: ECBase::ECDynArray<ECBase::AddInRecord> records0; bool IsModuleAddInEnabled(ECBase::ECString* uid); };
#pragma inline_depth(0)
// FUNCTION: 0x005EF0B0
bool AddInsManager::IsModuleAddInEnabled(ECBase::ECString* uid) {
 ECBase::ECString lower = uid->ToLowerAscii();
 for (unsigned i=0; i<records0.GetCount(); ++i) {
   if (records0.FirstAt(i).flag15d && records0[i].state150 == 2 && (ECBase::ECString&)records0[i].name.ToLowerAscii() == (const ECBase::ECString&)lower) return true;
 }
 return false;
}





