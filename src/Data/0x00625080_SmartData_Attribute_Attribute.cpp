#include "SmartData/Attribute.h"
#include "ECBase/ECString.h"

// FUNCTION: 0x00625080
template<>
SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute& other) : InternalStorage<ECBase::ECString>(other.value) {}
