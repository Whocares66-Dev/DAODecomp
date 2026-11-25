class Backpack;
#include "SmartData/Attribute.h"

// FUNCTION: 0x0073F7F0
template <>
SmartData::Attribute<Backpack*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(Backpack* const& value) : InternalStorage<Backpack*>(value) {}
