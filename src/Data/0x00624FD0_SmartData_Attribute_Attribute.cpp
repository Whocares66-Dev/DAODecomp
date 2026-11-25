#include "SmartData/Attribute.h"

// FUNCTION: 0x00624FD0
template <>
SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute& other) : InternalStorage<int>(other.value) {}
