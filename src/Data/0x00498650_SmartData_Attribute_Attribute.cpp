class AbilityInstance;
#include "SmartData/Attribute.h"

// FUNCTION: 0x00498650
template <>
SmartData::Attribute<AbilityInstance*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(AbilityInstance* const& value) : InternalStorage<AbilityInstance*>(value) {}
