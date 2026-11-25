// No hash containers are used in this translation unit.
class PortraitProperties;
#include "SmartData/Attribute.h"

// FUNCTION: 0x006A4520
template <>
SmartData::Attribute<PortraitProperties*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(PortraitProperties* const& value) : InternalStorage<PortraitProperties*>(value) {}
