class MapLocation;
#include "SmartData/Attribute.h"

// FUNCTION: 0x007C5550
template <>
SmartData::Attribute<MapLocation*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(MapLocation* const& value) : InternalStorage<MapLocation*>(value) {}
