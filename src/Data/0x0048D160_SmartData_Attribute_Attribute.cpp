#include "SmartData/Attribute.h"

// FUNCTION: 0x0048D160
template <>
SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute& other) : InternalStorage<bool>(other.value) {}
