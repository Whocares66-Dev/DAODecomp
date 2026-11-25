class Ability;
#include "SmartData/Attribute.h"

// FUNCTION: 0x0075A010
template <>
SmartData::Attribute<Ability*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(Ability* const& value) : InternalStorage<Ability*>(value) {}
