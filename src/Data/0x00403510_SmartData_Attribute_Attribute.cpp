#include "SmartData/Attribute.h"

// FUNCTION: 0x00403510
template <>
SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(int const& value) : InternalStorage<int>(value) {}
