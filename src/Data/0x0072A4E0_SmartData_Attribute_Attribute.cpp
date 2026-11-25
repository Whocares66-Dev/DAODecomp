class CCCreature;
#include "SmartData/Attribute.h"

// FUNCTION: 0x0072A4E0
template <>
SmartData::Attribute<CCCreature*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(CCCreature* const& value) : InternalStorage<CCCreature*>(value) {}
