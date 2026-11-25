#include "SmartData/Attribute.h"

// FUNCTION: 0x005DDB90
template<>
SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(float const& value) : InternalStorage<float>(value) {}
