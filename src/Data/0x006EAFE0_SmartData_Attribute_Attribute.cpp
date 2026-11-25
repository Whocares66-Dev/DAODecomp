#include "SmartData/Attribute.h"

// FUNCTION: 0x006EAFE0
template <>
SmartData::Attribute<unsigned short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(unsigned short const& value) : InternalStorage<unsigned short>(value) {}
