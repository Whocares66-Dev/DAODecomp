#include "SmartData/Attribute.h"

class Inventory;

// FUNCTION: 0x006A4720
template <>
SmartData::Attribute<Inventory*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(Inventory* const& value) : InternalStorage<Inventory*>(value)
{
}