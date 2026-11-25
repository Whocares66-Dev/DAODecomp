class MapObject;
#include "SmartData/Attribute.h"

// FUNCTION: 0x007004F0
template <>
SmartData::Attribute<MapObject*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(MapObject* const& value) : InternalStorage<MapObject*>(value) {}
