#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"
#include <vector>

namespace ECBase { class ECString; }




typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrT;

// FUNCTION: 0x005E35D0 ECBase::ECDynArray<AttrT>::Clear
template void ECBase::ECDynArray<AttrT>::Clear(bool release);
