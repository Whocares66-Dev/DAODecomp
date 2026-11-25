#include "SmartData/Attribute.h"

// FUNCTION: 0x0069FB40
template <>
SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute& other) : InternalStorage<short>(other.value) {}
