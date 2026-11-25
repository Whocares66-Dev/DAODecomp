class ItemRepository;
#include "SmartData/Attribute.h"

// FUNCTION: 0x0074D3B0
template <>
SmartData::Attribute<ItemRepository*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(ItemRepository* const& value) : InternalStorage<ItemRepository*>(value) {}
