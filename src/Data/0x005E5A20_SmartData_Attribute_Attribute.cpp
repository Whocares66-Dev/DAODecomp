#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "SmartData/Attribute.h"

// FUNCTION: 0x005E5A20
template<>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute& other) : InternalStorage<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >>(other.value) {}
