#include "SmartData/Attribute.h"

// FUNCTION: 0x005E5350
template <>
SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute& other) : InternalStorage<float>(other.value) {}
