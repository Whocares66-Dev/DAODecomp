#include "SmartData/Attribute.h"

// FUNCTION: 0x00498680
template <>
SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(short const& value) : InternalStorage<short>(value) {}
