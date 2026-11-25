#include "SmartData/Attribute.h"

// FUNCTION: 0x0048D190
template <>
SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute& other) : InternalStorage<ECBase::ECString>(other.value) {}
