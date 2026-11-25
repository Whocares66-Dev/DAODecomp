#include "VC8VectorAccess.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
namespace ECBase {
struct AddInRecord { char pad0[0x1c]; ECBase::ECString uid; char pad1[0x15d-0x38]; bool enabled; char pad2[0x2a4-0x15e]; };
}
class AddInsManager { public: ECBase::ECDynArray<ECBase::AddInRecord> records0; bool IsEnabled(ECBase::ECString* uid); };
// FUNCTION: 0x005EF260
bool AddInsManager::IsEnabled(ECBase::ECString* uid) {
 for (unsigned i=0; i<records0.GetCount(); ++i) {
  if (records0[i].uid.ToLowerAscii() == uid->ToLowerAscii()) { ECBase::AddInRecord* rec; if (VC8VectorFirst(records0) && i < (unsigned)(VC8VectorLast(records0)-VC8VectorFirst(records0))) { _ReadWriteBarrier(); rec=VC8VectorFirst(records0)+i; } else rec=&ECBase::ECDynArray<ECBase::AddInRecord>::s_default; return rec->enabled; }
 }
 return false;
}



