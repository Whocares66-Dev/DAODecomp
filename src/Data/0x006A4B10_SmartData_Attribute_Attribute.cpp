#include <vector>
#include "Messages/Observable.h"
#include "SmartData/IAttribute.h"
inline SmartData::IAttribute::~IAttribute() {}
// IAttribute does not use hash_map. Its legacy dependency conflicts with

class Inventory;
#include "SmartData/Attribute.h"

// FUNCTION: 0x006A4B10
template<>
SmartData::Attribute<Inventory*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::~Attribute()
{
}
