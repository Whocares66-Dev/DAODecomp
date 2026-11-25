#include "SmartData/Attribute.h"

// FUNCTION: 0x007B27C0
template <>
SmartData::Attribute<unsigned char, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute& other) : InternalStorage<unsigned char>(other.value) {}
