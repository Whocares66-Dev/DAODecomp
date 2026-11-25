#include <vector>
#include "Messages/Observable.h"
#include "SmartData/IAttribute.h"
inline SmartData::IAttribute::~IAttribute() {}
// IAttribute has no hash_map members; suppress its unused legacy dependency,

class MapLocation;
#include "SmartData/Attribute.h"

// FUNCTION: 0x007C5590
template<>
SmartData::Attribute<MapLocation*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::~Attribute()
{
}
