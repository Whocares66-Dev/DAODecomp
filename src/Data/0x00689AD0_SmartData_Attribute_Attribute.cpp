#include "SmartData/Attribute.h"

// FUNCTION: 0x00689AD0
template <>
SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute& other) : InternalStorage<unsigned int>(other.value) {}
