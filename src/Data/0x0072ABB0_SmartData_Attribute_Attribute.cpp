class MapObject;
#include "SmartData/Attribute.h"

// FUNCTION: 0x0072ABB0
template <>
SmartData::Attribute<MapObject*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute& other) : InternalStorage<MapObject*>(other.value) {}
