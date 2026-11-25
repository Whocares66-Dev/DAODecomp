class CCCreatureStats;
#include "SmartData/Attribute.h"

// FUNCTION: 0x006A45C0
template <>
SmartData::Attribute<CCCreatureStats*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(CCCreatureStats* const& value) : InternalStorage<CCCreatureStats*>(value) {}
