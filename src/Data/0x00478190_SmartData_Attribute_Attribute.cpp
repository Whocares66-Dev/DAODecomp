#include "SmartData/Attribute.h"

// FUNCTION: 0x00478190
template<>
SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(bool const& value) : InternalStorage<bool>(value) {}
