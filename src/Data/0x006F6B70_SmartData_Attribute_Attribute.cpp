#include "SmartData/Attribute.h"

// FUNCTION: 0x006F6B70
template <>
SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute& other) : InternalStorage<int>(other.value) {}
