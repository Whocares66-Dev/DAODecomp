#include <vector>
#include "Messages/Observable.h"
#include "SmartData/IAttribute.h"
inline SmartData::IAttribute::~IAttribute() {}
// pulled in by IAttribute's hash_map include.

class ItemRepository;
#include "SmartData/Attribute.h"

// FUNCTION: 0x0074D4B0
template<>
SmartData::Attribute<ItemRepository*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::~Attribute()
{
}
