#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"
#include "SmartData/Attribute.h"

// FUNCTION: 0x00403280
template<>
SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(ECBase::ECString const& value) : InternalStorage<ECBase::ECString>(value) {}
